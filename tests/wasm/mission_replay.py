"""Compare Challenge Mode code built for wasm32 against the original GYQE01 DOL."""

import base64
import hashlib
import itertools
import json
import os
from pathlib import Path
import re
import struct
import subprocess
from tempfile import TemporaryDirectory

from unicorn import Uc, UC_ARCH_PPC, UC_MODE_BIG_ENDIAN, UC_MODE_PPC32
from unicorn.ppc_const import (
    UC_PPC_REG_1, UC_PPC_REG_2, UC_PPC_REG_3, UC_PPC_REG_13, UC_PPC_REG_FPR1,
    UC_PPC_REG_LR, UC_PPC_REG_MSR, UC_PPC_REG_PC,
)


ROOT = Path(__file__).resolve().parents[2]
CONFIG = ROOT / "config/GYQE01"
SOURCES = ("game_defaults", "mission_tables", "save_state", "team_setup", "static_8006C48C", "sub")
UPDATES = ("fn_8006C9D8", "starMissionRelated2", "challengeDrawStarsOnMissionMenu")
COUNTS = ("fn_8006C6C4", "fn_8006C5CC", "fn_8006CA9C")
BY_CHARACTER = ("fn_8006C79C", "fn_8006CDC0", "challengeRelated",
                "determineIfMissionDescriptionIsShown", "starMissionMenu")
GLOBALS = ("starMissionCompletionTracker", "g_d_GameSettings", "lbl_8034E9A0", "lbl_801094E4")
RETURN_PC = 0x80002000


def compile_wasm(work):
    clang = os.getenv("CLANG", "clang")
    linker = os.getenv("WASM_LD", "wasm-ld")
    ld = [linker]
    if Path(linker).stem == "zig":
        ld.append("wasm-ld")

    objects = []
    for name in SOURCES:
        obj = work / (name + ".o")
        subprocess.run([
            clang, "--target=wasm32-unknown-unknown", "-O2", "-std=gnu11", "-ffreestanding",
            "-ffunction-sections", "-fdata-sections", "-Wno-nonportable-include-path",
            "-Wno-visibility", "-Wno-switch", "-Iinclude", "-Iinclude/stl", "-c",
            f"src/static/{name}.c", "-o", obj,
        ], check=True, cwd=ROOT)
        objects.append(obj)

    module = work / "missions.wasm"
    exports = GLOBALS + UPDATES + COUNTS + BY_CHARACTER + ("challengeStarRelatedInd",)
    subprocess.run([*ld, "--no-entry", "--gc-sections", "--export-memory",
                    *("--export=" + name for name in exports), *objects, "-o", module],
                   check=True, cwd=ROOT)
    return module


class GameCube:
    """Run the original mission routines in isolation with no console devices."""

    def __init__(self):
        dol = (ROOT / "orig/GYQE01/sys/main.dol").read_bytes()
        checksum = next(line.split()[0] for line in (CONFIG / "build.sha1").read_text().splitlines()
                        if line.endswith("/main.dol"))
        if hashlib.sha1(dol).hexdigest() != checksum:
            raise ValueError("Expected the unmodified GYQE01 main.dol")
        symbols = re.findall(r"^(\w+) = \.\w+:(0x[0-9a-fA-F]+);",
                             (CONFIG / "symbols.txt").read_text(), re.MULTILINE)
        self.address = {name: int(value, 16) for name, value in symbols}

        self.cpu = Uc(UC_ARCH_PPC, UC_MODE_PPC32 | UC_MODE_BIG_ENDIAN)
        self.cpu.mem_map(0x80000000, 0x1800000)
        offsets, addresses, lengths = (struct.unpack_from(">18I", dol, i) for i in (0, 0x48, 0x90))
        for offset, address, length in zip(offsets, addresses, lengths):
            if length:
                self.cpu.mem_write(address, dol[offset:offset + length])
        self.cpu.reg_write(UC_PPC_REG_1, 0x817FFF40)   # stack
        self.cpu.reg_write(UC_PPC_REG_2, 0x803D4400)   # .sdata2
        self.cpu.reg_write(UC_PPC_REG_13, 0x803D3740)  # .sdata
        self.cpu.reg_write(UC_PPC_REG_MSR, 0x2040)     # enable floating point

    def call(self, name, *args):
        for i, value in enumerate(args):
            self.cpu.reg_write(UC_PPC_REG_3 + i, value)
        self.cpu.reg_write(UC_PPC_REG_LR, RETURN_PC)
        self.cpu.emu_start(self.address[name], RETURN_PC, count=200000)
        if self.cpu.reg_read(UC_PPC_REG_PC) != RETURN_PC:
            raise RuntimeError(f"{name} did not return")
        if name in ("starMissionMenu", "fn_8006CA9C"):
            value = self.cpu.reg_read(UC_PPC_REG_FPR1)
            return struct.unpack(">d", struct.pack(">Q", value))[0]
        return self.cpu.reg_read(UC_PPC_REG_3)


def encode(state):
    return base64.b64encode(state).decode("ascii")


def scenario(game, level, team, seed):
    """Vary the opponent, eligibility flags, recruitment and mission statuses."""
    addr = game.address
    cpu = game.cpu
    captains = cpu.mem_read(addr["lbl_803CB8F0"], 6)
    scouts = cpu.mem_read(addr["lbl_801094E4"], 54 * 28)
    opponent = (team + 1 + seed % 5) % 6
    rival = 19 if seed & 1 else captains[opponent]
    captain = 9 if seed & 2 else rival
    mode = 0 if seed == 15 else 5
    cpu.mem_write(addr["g_d_GameSettings"] + 7, bytes([mode]))
    cpu.mem_write(addr["g_d_GameSettings"] + 0x37, bytes([level]))
    cpu.mem_write(addr["lbl_8034E9A0"] + 0x46E4, struct.pack(">I", captain))

    state = bytearray(0x4508)
    state[0x4415] = level
    state[0x441C:0x4420] = bytes([team, captains[team], opponent, rival])
    state[0x4422] = seed % 7
    state[0x44EF:0x44F1] = bytes([seed >> 2 & 1, seed >> 3 & 1])
    for i in range(54):
        slot, row = i * 0x34, i * 28
        flags = scouts[row + 4 + level * 6 + team]
        struct.pack_into(">I", state, slot, addr["lbl_801094E4"] + row)
        state[slot + 4:slot + 6] = scouts[row:row + 2]
        state[slot + 6] = flags if (i + seed) % 3 else 0
        state[slot + 49] = 1 if seed == 14 else (i + seed) % 3
        for j in range(10):
            status = [0, 255, 254, 1, (i + j) % 12][(i * 7 + j * 3 + seed) % 5]
            state[slot + 9 + 2 * j] = status

    ptr = addr["starMissionCompletionTracker"]
    cpu.mem_write(ptr, bytes(state))
    for name in UPDATES:
        game.call(name)
    expected = cpu.mem_read(ptr, len(state))
    counts = [game.call(name) for name in COUNTS]
    values = [[game.call(name, i) for name in BY_CHARACTER] for i in range(54)]
    stars = [[game.call("challengeStarRelatedInd", i, j) for j in range(10)] for i in range(54)]
    if cpu.mem_read(ptr, len(state)) != expected:
        raise RuntimeError("A PowerPC query changed the mission state")
    return dict(level=level, team=team, seed=seed, mode=mode, captain=captain,
                input=encode(state), expected=encode(expected),
                counts=counts, values=values, stars=stars)


def main():
    with TemporaryDirectory() as tmp:
        work = Path(tmp)
        module = compile_wasm(work)
        game = GameCube()
        cases = work / "cases.jsonl"
        with cases.open("w") as out:
            print(json.dumps(dict(scouts=game.address["lbl_801094E4"], updates=UPDATES,
                                  counts=COUNTS, functions=BY_CHARACTER)), file=out)
            for args in itertools.product(range(4), range(6), range(16)):
                print(json.dumps(scenario(game, *args)), file=out)
        subprocess.run(["node", Path(__file__).with_suffix(".mjs"), module, cases], check=True)


if __name__ == "__main__":
    main()
