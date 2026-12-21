import os
import random
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from compress import compress, main, pack_rels
from decompress import ArchiveDecompressor, US_INPUT_FILE


class CompressionTests(unittest.TestCase):
    def test_literals_and_word_boundary(self):
        # The fourth literal has four bits left in the first word.
        self.assertEqual(compress(b""), b"")
        self.assertEqual(compress(b"A"), bytes.fromhex("00000083"))
        self.assertEqual(compress(b"ABCD"), bytes.fromhex("4a1d0a83 00000004"))
        self.assertEqual(len(compress(bytes(range(32)))), 9 * 4)

    def test_overlapping_copy(self):
        # One literal, then the maximum 17-byte copy from distance 1.
        self.assertEqual(compress(b"A" * 18), bytes.fromhex("01e00083"))

    def test_match_selection(self):
        data = b"abc12abc34abc"
        decoder = ArchiveDecompressor(compress(data), 11, 4, len(data))
        copies = [t for t in decoder.get_compression_instructions() if t.is_repeated_data()]
        self.assertEqual([(t.look_back + 1, t.length) for t in copies], [(5, 3), (10, 3)])

    def test_window_edge(self):
        for filler, copied in [(6, True), (7, False)]:
            data = b"ab" + b"x" * filler + b"ab"
            decoder = ArchiveDecompressor(compress(data, 3, 4), 3, 4, len(data))
            self.assertEqual(decoder.get_compression_instructions()[-1].is_repeated_data(), copied)

    def test_round_trip_through_game_decoder(self):
        rng = random.Random(1729)
        for bits, repeat in [(1, 1), (4, 2), (11, 4)]:
            for alphabet in (1, 4, 32, 256):
                data = bytes(rng.randrange(alphabet) for _ in range(10001))
                encoded = compress(data, bits, repeat)
                self.assertEqual(len(encoded) % 4, 0)
                decoder = ArchiveDecompressor(encoded, bits, repeat, len(data))
                self.assertEqual(decoder.decompress(), data)

    @unittest.skipUnless(Path(US_INPUT_FILE).is_file() and Path("build/GYQE01/game/game.rel").is_file(),
                         "requires a local GYQE01 build")
    def test_rebuilt_archive(self):
        template = Path(US_INPUT_FILE).read_bytes()
        self.assertEqual(pack_rels(Path("build/GYQE01"), template), template)


class ArchiveOutputTests(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.addCleanup(os.chdir, os.getcwd())
        os.chdir(folder.name)
        self.original = Path(US_INPUT_FILE)
        self.original.parent.mkdir(parents=True)
        self.original.write_bytes(b"original")
        self.output = Path("build/GYQE01/aaaa.dat")
        self.output.parent.mkdir(parents=True)
        packer = patch("compress.pack_rels", return_value=b"new archive")
        packer.start()
        self.addCleanup(packer.stop)

    def test_refuse_original_hard_link(self):
        os.link(self.original, self.output)
        with self.assertRaisesRegex(ValueError, "original archive"):
            main()
        self.assertTrue(self.output.samefile(self.original))
        self.assertEqual(self.original.read_bytes(), b"original")

    def test_replace_link_without_writing_to_target(self):
        target = Path("previous.dat")
        target.write_bytes(b"previous")
        os.link(target, self.output)
        main()
        self.assertEqual(self.output.read_bytes(), b"new archive")
        self.assertEqual(target.read_bytes(), b"previous")
        self.assertFalse(self.output.samefile(target))
        self.output.unlink()
        try:
            self.output.symlink_to(target.resolve())
        except OSError as error:
            self.skipTest(str(error))
        main()
        self.assertFalse(self.output.is_symlink())
        self.assertEqual(self.output.read_bytes(), b"new archive")
        self.assertEqual(target.read_bytes(), b"previous")

    def test_failed_write_preserves_previous_archive(self):
        self.output.write_bytes(b"previous")
        with patch.object(Path, "write_bytes", side_effect=OSError("disk full")):
            with self.assertRaisesRegex(OSError, "disk full"):
                main()
        self.assertEqual(self.output.read_bytes(), b"previous")
        self.assertEqual(list(self.output.parent.iterdir()), [self.output])


if __name__ == "__main__":
    unittest.main()
