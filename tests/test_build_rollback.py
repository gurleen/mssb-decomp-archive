"""Check runtime patch upgrades in local, disposable checkouts."""

import subprocess
import unittest
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

from tools import build_rollback as builder


class PatchPlanTests(unittest.TestCase):
    def setUp(self):
        directory = TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.repo = self.root / "engine"
        self.repo.mkdir()
        self.source = self.repo / "state.cpp"
        self.source.write_text("base\n")
        self.git("init", "-q")
        self.git("add", "state.cpp")
        self.git("-c", "user.name=Test", "-c", "user.email=test@example.org", "commit", "-qm", "base")
        self.patch = self.root / "engine.patch"
        self.source.write_text("new\n")
        self.patch.write_bytes(self.git("diff"))
        self.source.write_text("old\n")
        # The published v1 patch normally lives in the parent project's history.
        previous = self.repo / "browser/runtime/engine.patch"
        previous.parent.mkdir(parents=True)
        previous.write_bytes(self.git("diff"))
        self.git("add", "browser")
        self.git("-c", "user.name=Test", "-c", "user.email=test@example.org", "commit", "-qm", "old patch")

    def git(self, *args):
        return subprocess.check_output(["git", *args], cwd=self.repo)

    def plan(self):
        with patch.object(builder, "ROOT", self.repo), patch.object(builder, "LAN_REVISION", "HEAD"):
            return builder.patch_plan(self.repo, [], self.patch, self.root / "previous")

    def test_upgrade_preserves_index_and_is_repeatable(self):
        (self.root / "previous").mkdir()
        index = self.git("write-tree")
        steps = self.plan()
        self.assertEqual(steps[0][0], "--reverse")
        for step in steps:
            self.git("apply", *step)
        self.assertEqual(self.source.read_text(), "new\n")
        self.assertEqual(self.git("write-tree"), index)
        self.assertEqual(self.plan(), [])
        self.source.write_text("base\n")
        self.assertEqual(self.plan(), [[self.patch]])

    def test_unknown_edits_are_never_reversed(self):
        (self.root / "previous").mkdir()
        self.source.write_text("local edits\n")
        with self.assertRaisesRegex(ValueError, "Unexpected files or edits"):
            self.plan()
        self.assertEqual(self.source.read_text(), "local edits\n")
