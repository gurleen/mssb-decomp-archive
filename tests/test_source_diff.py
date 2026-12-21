"""Exercise REL comparisons without game files or a compiler."""

import struct
import unittest

from tools.source_diff import relocation_changes


def module():
    data = bytearray(0xC0)
    struct.pack_into(">II", data, 0x0C, 2, 0x50)
    struct.pack_into(">II", data, 0x58, 0x61, 0x20)  # Executable section at 0x60.
    struct.pack_into(">III", data, 0x24, 0x88, 0x80, 8)
    struct.pack_into(">II", data, 0x80, 3, 0x88)
    for i, record in enumerate([
        (0, 202, 1, 0), (2, 6, 1, 16), (8, 4, 1, 16), (0, 203, 0, 0),
    ]):
        struct.pack_into(">HBBI", data, 0x88 + 8 * i, *record)
    return data


class Relocations(unittest.TestCase):
    def test_compensating_delta(self):
        trial = module()
        trial[0x91] += 4
        trial[0x99] -= 4
        self.assertEqual(list(relocation_changes(module(), trial)), [(0x62, "site 0x62 -> 0x66")])

    def test_target_change(self):
        trial = module()
        trial[0x9F] -= 4
        self.assertEqual(list(relocation_changes(module(), trial)),
                         [(0x6A, "module 3 target 1+0x10 -> 1+0xC")])

    def test_incompatible_layouts(self):
        for offset in (0x58, 0x87, 0x8A, 0xA2):
            trial = module()
            trial[0x9F] -= 4
            trial[offset] ^= 1
            self.assertEqual(list(relocation_changes(module(), trial)), [])
        self.assertEqual(list(relocation_changes(module(), module()[:-1])), [])


if __name__ == "__main__":
    unittest.main()
