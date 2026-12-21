"""Run both sides of a delayed pre-pitch exchange against the original DOL and REL."""

import json
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory

from unicorn import UC_HOOK_CODE
from unicorn.ppc_const import UC_PPC_REG_3, UC_PPC_REG_4, UC_PPC_REG_LR, UC_PPC_REG_PC

from harness import GameCube, compile_wasm


# Only the first three floats of g_Ball and the current replay pair are touched.
# Swap all live multibyte fields into the wasm32 byte order for exact comparisons.
REGIONS = {
    "lbl_80110080": "I12s",             # read mask and pad configuration
    "lbl_803C77B8": "4H16sI4s" * 4,    # including edge, repeat and motor history
    "g_Controls": "5H6s" * 4,
    "g_Stats": "36sI28s",               # frame counter and team mapping
    "g_ReplayLogic": "3H2s" * 2,
    "g_Pitcher": "70I19H58s",
    "g_Runners": "340s" * 4,            # only byte fields are active
    "g_Ball": "3I",
}


def pad(buttons=0, x=0, y=0, cx=0, cy=0, left=0, right=0):
    return struct.pack("<H4b2B", buttons, x, y, cx, cy, left, right)


def inputs():
    # Hold Y beyond the repeat delay, then request steals in the other directions.
    batting = [pad()] * 32
    batting[2:18] = [pad(0x800, y=96)] * 16
    batting[19] = pad(0x800, x=-96)
    batting[21] = pad(0x800, y=-96)
    batting[23] = pad(0x1000)
    # Move to the limit, cross the L threshold, recenter, move back and charge.
    fielding = [pad()] * 32
    fielding[1:8] = [pad(x=110, cx=-90)] * 7
    fielding[8:11] = [pad(left=149), pad(left=150), pad(0x40, left=151)]
    fielding[13:17] = [pad(x=-80, y=64)] * 4
    fielding[19:22] = [pad(right=149), pad(right=150), pad(0x20, right=255)]
    # Leave eight polls from the start of the windup through the final field.
    fielding[24:28] = [pad(0x100)] * 4
    return zip(batting, fielding, strict=True)


def trace(game):
    cpu, addr = game.cpu, game.address
    # Unicorn lacks paired-single spills. Keep each adjacent scalar FPR save and restore.
    for name, restore, slot, count in (("fn_3_6D304", 0x16C, 0x38, 2),
                                       ("fn_3_6CD88", 0x550, 0x58, 2),
                                       ("fn_3_74AC4", 0x224, 0x28, 1)):
        for i in range(count):
            for offset, opcode in ((0x10, 0xF3E10000), (restore, 0xE3E10000)):
                pc = addr[name] + offset + 8 * i
                assert cpu.mem_read(pc, 4) == struct.pack(">I", opcode + slot - i * 0x200010)
                cpu.mem_write(pc, bytes.fromhex("60000000"))

    def device(cpu, address, size, name):
        arg = cpu.reg_read(UC_PPC_REG_3)
        if name == "PADRead":
            # Convert the button mask to big endian and leave ports 3/4 unplugged.
            status = b"".join(p[:2][::-1] + p[2:] + bytes(4) for p in ports)
            cpu.mem_write(arg, status + (bytes(10) + b"\xff\0") * 2)
            cpu.reg_write(UC_PPC_REG_3, 0xC0000000)
        elif name == "PADControlMotor":
            effects.append([arg, cpu.reg_read(UC_PPC_REG_4)])
        else:
            effects.append([arg])
            cpu.reg_write(UC_PPC_REG_3, 1)
        cpu.reg_write(UC_PPC_REG_PC, cpu.reg_read(UC_PPC_REG_LR))

    for name in ("PADRead", "PADReset", "PADControlMotor"):
        pc = addr[name]
        cpu.hook_add(UC_HOOK_CODE, device, name, begin=pc, end=pc)

    # Two human teams, bases loaded, replay recording active.
    game.call("fn_3_6D4A0")
    cpu.mem_write(addr["g_d_GameSettings"] + 0x10, b"\x01")
    cpu.mem_write(addr["g_d_GameSettings"] + 0x50, bytes([0, 1]))
    cpu.mem_write(addr["g_GameLogic"] + 8, struct.pack(">I", 1))
    cpu.mem_write(addr["g_GameLogic"] + 0xEC, struct.pack(">II", 0, 1))
    cpu.mem_write(addr["g_Stats"] + 0x37, b"\x01")
    cpu.mem_write(addr["g_Stats"] + 0x3F, bytes([0, 1]))
    for i in range(1, 4):
        cpu.mem_write(addr["g_Runners"] + 0x154 * i + 0x123, b"\x01")
    game.call("fn_3_75090")
    game.call("fn_800A97EC", 1, 4, 1)

    for tick, ports in enumerate(inputs()):
        effects = []
        game.call("fn_800A9520")
        game.call("fn_3_6D304")
        game.call("fn_3_7D2E0")
        state = cpu.mem_read(addr["g_Pitcher"] + 0x13E, 1)[0]
        game.call({1: "fn_3_74D0C", 2: "fn_3_74128"}[state])
        game.call("fn_3_7EA68")
        expected = {}
        for name, fmt in REGIONS.items():
            size = struct.calcsize(">" + fmt)
            at = addr[name] + (tick * size if name == "g_ReplayLogic" else 0)
            fields = struct.unpack(">" + fmt, cpu.mem_read(at, size))
            expected[name] = struct.pack("<" + fmt, *fields).hex()
        yield {"pads": [p.hex() for p in ports], "expected": expected, "effects": effects}


def main():
    game = GameCube()
    game.load_game()
    frames = list(trace(game))
    sources = [Path(__file__).with_suffix(".c"), "game_defaults", "../Dolphin/MSL_C/MSL_Common/float"]
    exports = ["setup", "step", "__data_end", *REGIONS]
    with TemporaryDirectory() as folder:
        module = compile_wasm(Path(folder), sources, exports, imports=True)
        subprocess.run(["node", Path(__file__).with_suffix(".mjs"), module],
                       input=json.dumps(frames), text=True, check=True)


if __name__ == "__main__":
    main()
