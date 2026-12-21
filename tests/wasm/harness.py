"""Compile decompiled C and run the original GYQE01 functions for comparison."""

import hashlib
import os
from pathlib import Path
import re
import struct
import subprocess

from unicorn import Uc, UC_ARCH_PPC, UC_MODE_BIG_ENDIAN, UC_MODE_PPC32
from unicorn.ppc_const import (
    UC_PPC_REG_1, UC_PPC_REG_2, UC_PPC_REG_3, UC_PPC_REG_13, UC_PPC_REG_FPR1,
    UC_PPC_REG_LR, UC_PPC_REG_MSR, UC_PPC_REG_PC,
)


ROOT = Path(__file__).resolve().parents[2]
CONFIG = ROOT / "config/GYQE01"
RETURN_PC = 0x80002000


def compile_wasm(work, sources, exports, *, imports=False):
    clang = os.getenv("CLANG", "clang")
    linker = os.getenv("WASM_LD", "wasm-ld")
    ld = [linker]
    if Path(linker).stem == "zig":
        ld.append("wasm-ld")

    objects = []
    for i, source in enumerate(sources):
        obj = work / f"unit{i}.o"
        if isinstance(source, tuple):
            # Group files that share the SDK's tentative definitions into one translation unit.
            unit = work / f"unit{i}.c"
            unit.write_text("".join(f'#include "{name}.c"\n' for name in source))
        else:
            unit = f"src/static/{source}.c"
        subprocess.run([
            clang, "--target=wasm32-unknown-unknown", "-O2", "-std=gnu11", "-ffreestanding",
            "-ffunction-sections", "-fdata-sections", "-Wno-nonportable-include-path",
            "-Wno-visibility", "-Wno-switch", "-Iinclude", "-Iinclude/stl", "-Isrc/static",
            "-c", unit, "-o", obj,
        ], check=True, cwd=ROOT)
        objects.append(obj)

    module = work / "test.wasm"
    if imports:
        ld.append("--import-undefined")
    subprocess.run([*ld, "--no-entry", "--gc-sections", "--export-memory",
                    *("--export=" + name for name in exports), *objects, "-o", module],
                   check=True, cwd=ROOT)
    return module


class GameCube:
    """Run original routines in isolation with no console devices."""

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

    def call(self, name, *args, floating=False):
        for i, value in enumerate(args):
            self.cpu.reg_write(UC_PPC_REG_3 + i, value)
        self.cpu.reg_write(UC_PPC_REG_LR, RETURN_PC)
        self.cpu.emu_start(self.address[name], RETURN_PC, count=200000)
        if self.cpu.reg_read(UC_PPC_REG_PC) != RETURN_PC:
            raise RuntimeError(f"{name} did not return")
        if floating:
            value = self.cpu.reg_read(UC_PPC_REG_FPR1)
            return struct.unpack(">d", struct.pack(">Q", value))[0]
        return self.cpu.reg_read(UC_PPC_REG_3)
