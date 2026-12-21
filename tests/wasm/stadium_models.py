"""Compare stadium model loads and draw assignments against the original game REL."""

from itertools import product
import json
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory

from unicorn import UC_HOOK_CODE
from unicorn.ppc_const import UC_PPC_REG_3, UC_PPC_REG_LR, UC_PPC_REG_PC

from harness import GameCube, compile_wasm


def cases(game):
    cpu, addr = game.cpu, game.address
    files, indices, table = 0x81600000, 0x81601000, 0x81602000
    draw, scratch, work, texture = 0x81604000, 0x81606000, 0x81608000, 0x81609000
    regions = [indices, draw, scratch, work]
    cpu.mem_write(files, struct.pack(">54I", *(0x100000 + 32 * i for i in range(54))))
    events = []

    # F30 and F31 also have scalar stores and loads. Skip the redundant
    # paired-single copies after checking the exact instructions.
    for name, restore, slot in (("fn_3_F6FDC", 0x1444, 0x88), ("fn_3_F66C8", 0x24C, 0xC8)):
        for i in range(2):
            for offset, opcode in ((0x10, 0xF3E10000), (restore, 0xE3E10000)):
                pc = addr[name] + offset + 8 * i
                assert cpu.mem_read(pc, 4) == struct.pack(">I", opcode + slot - i * 0x200010)
                cpu.mem_write(pc, bytes.fromhex("60000000"))

    def model(ptr):
        if ptr == 0:
            return -1
        index, remainder = divmod(ptr - table - 0x34, 0x90)
        assert remainder == 0 and 0 <= index < count
        return index

    def hook(cpu, address, size, name):
        nonlocal allocated, count, random_calls
        r3, r4, r5, r6, r7, r8 = (cpu.reg_read(UC_PPC_REG_3 + j) for j in range(6))
        if name == "_OSAllocFromHeap":
            events.append(["alloc", r3, r4])
            cpu.reg_write(UC_PPC_REG_3, regions[allocated])
            allocated += 1
        elif name == "fn_3_B9D68":
            assert (r4, r5, r6) == (18, files, indices)
            events.append(["index", cpu.mem_read(r3, 18).hex()])
            cpu.mem_write(r6, struct.pack(">18I", *order))
        elif name == "ActorObjectInitTable":
            count = r3
            events.append(["table", count])
            cpu.mem_write(table, bytes(0x34 + 0x90 * count))
            cpu.reg_write(UC_PPC_REG_3, table)
        elif name == "fn_800BDC88":
            assert r3 == table
            events.append(["load", r4, r5, r6, r7, r8])
        elif name in ("fn_3_B97DC", "fn_3_B98E8", "fn_800BD548"):
            events.append([name, model(r3), 0 if name == "fn_3_B98E8" else r4])
        elif name == "fn_80025C58":
            events.append(["anim", r3, model(r4)])
        elif name == "fn_800B0A5C_insertQueue":
            events.append(["queue", r4])
        elif name == "fn_3_B9534":
            assert (r3, r4) == (16, 16)
            cpu.reg_write(UC_PPC_REG_3, texture)
        elif name == "fn_800247E4":
            assert (r5, r6) == (16, 2)
            cpu.reg_write(UC_PPC_REG_3, (r4 * r5 + r3) * r6)
        elif name == "rand":
            random_calls += 1
            cpu.reg_write(UC_PPC_REG_3, (random_calls * 73) & 0x7FFF)
        elif name == "memset":
            cpu.mem_write(r3, bytes([r4]) * r5)
        cpu.reg_write(UC_PPC_REG_PC, cpu.reg_read(UC_PPC_REG_LR))

    stubs = (
        "fn_3_B97C8", "_OSAllocFromHeap", "fn_3_B9D68", "ActorObjectInitTable", "fn_800BDC88",
        "fn_3_B97DC", "fn_800B4AFC", "fn_3_B98E8", "fn_800BD548", "fn_80025DDC", "fn_80025C58",
        "fn_80025FFC", "fn_80025EEC", "memset", "CTRLSetTranslation", "CTRLSetRotation",
        "CTRLSetScale", "fn_800B0A5C_insertQueue", "CTRLBuildMatrix", "fn_3_B8574", "fn_3_B8464",
        "fn_3_B8414", "GXSetIndTexMtx", "fn_3_B9534", "fn_800247E4", "rand",
    )
    for name in stubs:
        cpu.hook_add(UC_HOOK_CODE, hook, name, begin=addr[name], end=addr[name])

    state = addr["lbl_3_common_bss_350E4"]
    # Three obstacle bounds are defined. Every ball needs a corresponding
    # pitcher outside mode 7. Each file group has a model and two companions.
    for mode, pitchers, obstacles, shift in product((0, 7), range(6), range(4), (0, 7)):
        for balls in range(pitchers + 1):
            events.clear()
            count = allocated = random_calls = 0
            order = [3 * ((i * 5 + shift) % 18) for i in range(18)]
            cpu.mem_write(state, bytes(0x70))
            cpu.mem_write(addr["lbl_3_bss_B218"], bytes(9))
            cpu.mem_write(addr["g_d_GameSettings"] + 7, bytes([mode]))
            for i in range(6):
                cpu.mem_write(addr["lbl_3_data_1B8FC"] + 20 * i + 16, bytes([0 if i < pitchers else 6]))
                cpu.mem_write(addr["lbl_3_data_1B884"] + 20 * i + 16, bytes([1 if i < balls else 6]))
                row = addr["lbl_3_data_1B9A4"] + 24 * i
                cpu.mem_write(row + 16, bytes([2 if i < obstacles else 6]))
                cpu.mem_write(row + 18, b"\x01")
            game.call("fn_3_F6FDC", files)
            assert random_calls == 512
            counters = cpu.mem_read(addr["lbl_3_bss_B218"], 9) + cpu.mem_read(state + 0x6D, 1)
            flags = [cpu.mem_read(table + 0x34 + 0x90 * i + 0x58, 4).hex() for i in range(count)]
            slots = []
            for i in range(25):
                row = cpu.mem_read(draw + i * 0xE8, 0xE8)
                ptr, file = struct.unpack_from(">II", row, 0x74)
                link = 0
                if row[0x9D] in (0, 1):
                    offset = 0xBC if row[0x9D] == 0 else 0xA0
                    link, = struct.unpack_from(">I", row, offset)
                slots.append([model(ptr), file, row[0x9C:0x9E].hex(), row[0xC0:0xC8].hex(),
                              link - draw if link else None])
            yield [[mode, pitchers, balls, obstacles], order, events.copy(), counters.hex(), flags,
                   slots, cpu.mem_read(texture, 512).hex()]


def main():
    game = GameCube()
    game.load_game()
    samples = list(cases(game))
    with TemporaryDirectory() as folder:
        unit = Path(__file__).with_suffix(".c").resolve()
        module = compile_wasm(Path(folder), [unit], ["fn_3_F6FDC", "setup", "result"], imports=True)
        subprocess.run(["node", unit.with_suffix(".mjs"), module],
                       input=json.dumps(samples), text=True, check=True)


if __name__ == "__main__":
    main()
