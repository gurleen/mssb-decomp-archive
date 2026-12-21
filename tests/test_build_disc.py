"""Exercise the builder and its original-file protections with a miniature disc."""

import hashlib
import os
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

import build_disc


class DiscTests(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.source = self.root / "original.gcm"
        self.disc = b"header-DOL-archive-padding"
        self.source.write_bytes(self.disc)
        self.output = self.root / "build/GYQE01.iso"
        constants = patch.multiple(build_disc, DISC_SHA1=hashlib.sha1(self.disc).hexdigest(),
                                   DOL=(7, 3), ARCHIVE=(11, 7))
        constants.start()
        self.addCleanup(constants.stop)
        # Never run a project build from these tests.
        build = patch.object(build_disc, "build_game", return_value=(b"DOL", b"archive"))
        self.build = build.start()
        self.addCleanup(build.stop)

    def test_find_disc_requires_one_candidate(self):
        self.assertEqual(build_disc.find_disc(self.root), self.source)
        (self.root / "another.RVZ").touch()
        with self.assertRaises(ValueError):
            build_disc.find_disc(self.root)

    def test_verified_copy_is_separate_and_reusable(self):
        build_disc.stage(self.source, self.output)
        self.assertEqual(self.output.read_bytes(), self.disc)
        self.assertFalse(self.output.samefile(self.source))
        original_copy = self.output.stat()
        build_disc.stage(self.source, self.output)
        self.assertTrue(os.path.samestat(original_copy, self.output.stat()))
        self.assertEqual(self.source.read_bytes(), self.disc)
        self.assertEqual(self.build.call_count, 2)

    def test_refuse_original_and_aliases(self):
        self.output.parent.mkdir()
        with self.assertRaises(ValueError):
            build_disc.stage(self.source, self.source)
        os.link(self.source, self.output)
        with self.assertRaises(ValueError):
            build_disc.stage(self.source, self.output)
        self.assertTrue(self.output.samefile(self.source))
        self.assertEqual(self.source.read_bytes(), self.disc)
        self.build.assert_not_called()

    def test_refuse_output_symlink(self):
        self.output.parent.mkdir()
        other = self.root / "other"
        try:
            self.output.symlink_to(other)
        except OSError as error:
            self.skipTest(str(error))
        with self.assertRaises(ValueError):
            build_disc.stage(self.source, self.output)
        self.assertTrue(self.output.is_symlink())
        self.assertFalse(other.exists())
        self.build.assert_not_called()

    def test_refuse_unrelated_existing_image(self):
        self.output.parent.mkdir()
        self.output.write_bytes(b"z" * len(self.disc))
        with self.assertRaisesRegex(ValueError, "Refusing to replace"):
            build_disc.stage(self.source, self.output)
        self.assertEqual(self.output.read_bytes(), b"z" * len(self.disc))
        self.build.assert_not_called()

    def test_refuse_file_created_during_build(self):
        def build(_):
            self.output.write_bytes(b"unrelated")
            return b"DOL", b"archive"

        self.build.side_effect = build
        with self.assertRaises(FileExistsError):
            build_disc.stage(self.source, self.output)
        self.assertEqual(self.output.read_bytes(), b"unrelated")
        self.assertEqual(self.source.read_bytes(), self.disc)

    def test_invalid_original_and_mismatched_build_publish_nothing(self):
        self.source.write_bytes(b"invalid")
        with self.assertRaisesRegex(ValueError, "Check your dump"):
            build_disc.stage(self.source, self.output)
        self.build.assert_not_called()
        self.source.write_bytes(self.disc)
        self.build.return_value = b"DOL", b"changed"
        with self.assertRaisesRegex(ValueError, "Rebuild differs"):
            build_disc.stage(self.source, self.output)
        self.assertFalse(self.output.exists())
        self.assertEqual(self.source.read_bytes(), self.disc)


class OriginalTests(unittest.TestCase):
    def test_existing_rel_checked_before_build(self):
        with TemporaryDirectory() as tmp:
            root = Path(tmp)
            archive = str(root / "files/aaaa.dat")
            rel = root / "files/game.rel"
            entries = [{"Input": archive, "Output": str(rel)}]
            source = root / "game.iso"
            source.write_bytes(b"DOLarchive")
            build_disc.ensure_original(rel, b"my file")
            with patch.multiple(build_disc, ORIG=root, DOL=(0, 3), ARCHIVE=(3, 7),
                                KNOWN_AAAA_FILES=entries, US_INPUT_FILE=archive), \
                    patch.object(build_disc, "decompress", return_value=b"decoded"), \
                    patch.object(build_disc.subprocess, "run") as run:
                with self.assertRaisesRegex(ValueError, "game.rel differs"):
                    build_disc.build_game(source)
                run.assert_not_called()
            self.assertEqual(rel.read_bytes(), b"my file")
            self.assertEqual((root / "sys/main.dol").read_bytes(), b"DOL")
            self.assertEqual(Path(archive).read_bytes(), b"archive")


if __name__ == "__main__":
    unittest.main()
