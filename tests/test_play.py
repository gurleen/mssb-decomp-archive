"""Test the launcher with a miniature disc and a loopback-only server."""

import argparse
import errno
import hashlib
import os
import threading
import unittest
from http.client import HTTPConnection
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

import play


class DiscTests(unittest.TestCase):
    def setUp(self):
        folder = TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = Path(folder.name)
        self.source = self.root / "original.gcm"
        self.disc = b"header-DOL-archive-padding"
        self.source.write_bytes(self.disc)
        self.output = self.root / "browser/GYQE01.iso"
        constants = patch.multiple(play, DISC_SHA1=hashlib.sha1(self.disc).hexdigest(),
                                   DOL=(7, 3), ARCHIVE=(11, 7))
        constants.start()
        self.addCleanup(constants.stop)
        # Never run a project build from these tests.
        build = patch.object(play, "build_game", return_value=(b"DOL", b"archive"))
        self.build = build.start()
        self.addCleanup(build.stop)

    def test_find_disc_requires_one_candidate(self):
        self.assertEqual(play.find_disc(self.root), self.source)
        (self.root / "another.RVZ").touch()
        with self.assertRaises(ValueError):
            play.find_disc(self.root)

    def test_verified_copy_is_separate_and_reusable(self):
        play.stage(self.source, self.output)
        self.assertEqual(self.output.read_bytes(), self.disc)
        self.assertFalse(self.output.samefile(self.source))
        original_copy = self.output.stat()
        play.stage(self.source, self.output)
        self.assertTrue(os.path.samestat(original_copy, self.output.stat()))
        self.assertEqual(self.source.read_bytes(), self.disc)
        self.assertEqual(self.build.call_count, 2)

    def test_refuse_original_and_aliases(self):
        self.output.parent.mkdir()
        with self.assertRaises(ValueError):
            play.stage(self.source, self.source)
        os.link(self.source, self.output)
        with self.assertRaises(ValueError):
            play.stage(self.source, self.output)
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
            play.stage(self.source, self.output)
        self.assertTrue(self.output.is_symlink())
        self.assertFalse(other.exists())
        self.build.assert_not_called()

    def test_refuse_unrelated_existing_image(self):
        self.output.parent.mkdir()
        self.output.write_bytes(b"z" * len(self.disc))
        with self.assertRaisesRegex(ValueError, "Refusing to replace"):
            play.stage(self.source, self.output)
        self.assertEqual(self.output.read_bytes(), b"z" * len(self.disc))
        self.build.assert_not_called()

    def test_refuse_file_created_during_build(self):
        def build(_):
            self.output.write_bytes(b"unrelated")
            return b"DOL", b"archive"

        self.build.side_effect = build
        with self.assertRaises(FileExistsError):
            play.stage(self.source, self.output)
        self.assertEqual(self.output.read_bytes(), b"unrelated")
        self.assertEqual(self.source.read_bytes(), self.disc)

    def test_invalid_original_and_mismatched_build_publish_nothing(self):
        self.source.write_bytes(b"invalid")
        with self.assertRaisesRegex(ValueError, "Check your dump"):
            play.stage(self.source, self.output)
        self.build.assert_not_called()
        self.source.write_bytes(self.disc)
        self.build.return_value = b"DOL", b"changed"
        with self.assertRaisesRegex(ValueError, "Rebuild differs"):
            play.stage(self.source, self.output)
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
            play.ensure_original(rel, b"my file")
            with patch.multiple(play, ORIG=root, DOL=(0, 3), ARCHIVE=(3, 7),
                                KNOWN_AAAA_FILES=entries, US_INPUT_FILE=archive), \
                    patch.object(play, "decompress", return_value=b"decoded"), \
                    patch.object(play.subprocess, "run") as run:
                with self.assertRaisesRegex(ValueError, "game.rel differs"):
                    play.build_game(source)
                run.assert_not_called()
            self.assertEqual(rel.read_bytes(), b"my file")
            self.assertEqual((root / "sys/main.dol").read_bytes(), b"DOL")
            self.assertEqual(Path(archive).read_bytes(), b"archive")


class RollbackTests(unittest.TestCase):
    def test_only_rollback_serves_patched_runtime_and_pairing(self):
        with TemporaryDirectory() as folder, patch.object(play, "ROLLBACK", Path(folder)), \
                patch.object(play, "CACHE", Path(folder)), patch.object(play.subprocess, "run"), \
                patch.object(play.subprocess, "check_output", return_value=b"pinned"):
            (Path(folder) / "engine/web").mkdir(parents=True)
            solo = play.player_assets()
            self.assertNotIn(b"data-rollback", solo["/"])
            self.assertNotIn("/peer.js", solo)
            self.assertEqual(solo["/web/dolphin.wasm"], b"pinned")
            for stamp in (None, "old"):
                if stamp:
                    (play.ROLLBACK / "ready").write_text(stamp)
                with self.assertRaisesRegex(ValueError, "build_rollback.py"):
                    play.player_assets(rollback=True)
            for name in ("host-worker.js", "dolphin.js", "dolphin.wasm"):
                (play.ROLLBACK / "engine/web" / name).write_bytes(b"local")
            (play.ROLLBACK / "ready").write_text(play.rollback_version())
            multi = play.player_assets(rollback=True)
            self.assertIn(b"data-rollback", multi["/"])
            self.assertIn(b"peer.css", multi["/index.html"])
            self.assertEqual(multi["/web/dolphin.wasm"], b"local")
            self.assertEqual(multi["/web/gpu.js"], b"pinned")
            self.assertEqual(multi.keys() - solo.keys(), {"/" + file for file in play.NETPLAY})
            online = play.player_assets(rollback=True, matchmaking=True)
            self.assertEqual(online.keys() - multi.keys(), {"/matchmaking.js"})
            self.assertIn(b"data-matchmaking", online["/"])
            self.assertNotIn(b"data-matchmaking", multi["/"])


class PlayerTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        folder = TemporaryDirectory()
        cls.addClassCleanup(folder.cleanup)
        image = Path(folder.name) / "game.iso"
        image.write_bytes(b"private disc")
        cls.server = play.make_server(0, {"/": b"home", "/web/dolphin.wasm": b"wasm"}, image)
        cls.addClassCleanup(cls.server.server_close)
        cls.port = cls.server.server_port
        cls.host = f"127.0.0.1:{cls.port}"
        worker = threading.Thread(target=cls.server.serve_forever, daemon=True)
        worker.start()
        cls.addClassCleanup(worker.join)
        cls.addClassCleanup(cls.server.shutdown)

    def request(self, path, *, hosts=None, keys=(), body=None):
        connection = HTTPConnection("127.0.0.1", self.port, timeout=5)
        try:
            connection.putrequest("GET" if body is None else "POST", path, skip_host=True)
            for host in [self.host] if hosts is None else hosts:
                connection.putheader("Host", host)
            for key in keys:
                connection.putheader("X-Player-Key", key)
            if body is not None:
                connection.putheader("Content-Type", "application/json")
                connection.putheader("Content-Length", len(body))
                connection.putheader("Cookie", "private")
            connection.endheaders(body)
            response = connection.getresponse()
            return response.status, response.headers, response.read()
        finally:
            connection.close()

    def test_disc_requires_one_valid_key(self):
        key = self.server.key
        for keys in [[], ["wrong"], ["é"], [key, "wrong"], [key, key]]:
            with self.subTest(keys=keys):
                status, _, data = self.request("/disc", keys=keys)
                self.assertEqual(status, 403)
                self.assertNotIn(b"private disc", data)
        status, headers, data = self.request("/disc", keys=[key])
        self.assertEqual((status, data), (200, b"private disc"))
        self.assertEqual(headers["Content-Length"], str(len(data)))
        self.assertEqual(headers["Cache-Control"], "no-store")
        self.assertEqual(headers["Cross-Origin-Resource-Policy"], "same-origin")

    def test_matchmaker_urls(self):
        for url in ["http://127.0.0.1:18788", "http://[::1]", "https://example.org/pair/"]:
            self.assertEqual(play.matchmaker_url(url).geturl(), url)
        for url in ["http://example.org", "file:///tmp", "https://user:x@example.org",
                    "http://localhost:0", "https://example.org?key=test", "https://example.org/#fragment"]:
            with self.subTest(url=url), self.assertRaises(argparse.ArgumentTypeError):
                play.matchmaker_url(url)

    def test_matchmaking_is_opt_in_and_authenticated(self):
        key = self.server.key
        valid = b'{"action":"queue","protocol":"mssb-rollback-v2"}'
        self.assertEqual(self.request("/match", keys=[key], body=valid)[0], 404)
        service = play.matchmaker_url("https://example.org/pair/")
        with patch.object(self.server, "matchmaker", service), patch("play.http.client.HTTPSConnection") as client:
            self.assertEqual(self.request("/match", body=valid)[0], 403)
            self.assertEqual(self.request("/match", keys=[key, key], body=valid)[0], 403)
            self.assertEqual(self.request("/match", hosts=["example.org"], keys=[key], body=valid)[0], 403)
            for body in [b'{"disc":1}', b"null", b"{", b" " * (play.MATCH_LIMIT + 1),
                         b'{"token":"' + key.encode() + b'"}']:
                with self.subTest(size=len(body)):
                    self.assertEqual(self.request("/match", keys=[key], body=body)[0], 400)
            client.assert_not_called()
            response = client.return_value.getresponse.return_value
            response.status = 200
            response.headers.get_content_type.return_value = "application/json"
            response.read.return_value = b'{"paired":false}'
            status, headers, data = self.request("/match", keys=[key], body=valid)
            self.assertEqual((status, data), (200, b'{"paired":false}'))
            self.assertEqual(headers["Cache-Control"], "no-store")
            client.assert_called_once_with("example.org", None, timeout=5)
            client.return_value.request.assert_called_once_with(
                "POST", "/pair/match", valid, {"Content-Type": "application/json"})
            client.return_value.close.assert_called_once()
            for status, size in [(302, 0), (200, play.MATCH_LIMIT + 1)]:
                response.status = status
                response.read.return_value = b"x" * size
                self.assertEqual(self.request("/match", keys=[key], body=valid)[0], 502)

    def test_host_must_match_bound_address_once(self):
        self.assertEqual(self.server.server_address, ("127.0.0.1", self.port))
        for hosts in [[], ["example.com"], ["127.0.0.1"], [self.host, "example.com"]]:
            for path in ["/", "/disc"]:
                with self.subTest(hosts=hosts, path=path):
                    status, _, _ = self.request(path, hosts=hosts, keys=[self.server.key])
                    self.assertEqual(status, 403)

    def test_busy_port_does_not_silently_switch_save_locations(self):
        args = ["play.py", "--disc", "test.iso", "--port", str(self.port)]
        with patch("sys.argv", args), patch.object(play.os, "chdir"), \
                patch.object(play, "stage"), patch.object(play, "player_assets", return_value={}), \
                patch.object(play, "make_server", side_effect=OSError(errno.EADDRINUSE, "busy")), \
                patch.object(play.webbrowser, "open") as launch:
            with self.assertRaisesRegex(SystemExit, f"Port {self.port} is busy"):
                play.main()
            launch.assert_not_called()

    def test_only_explicit_player_routes_are_public(self):
        status, headers, data = self.request("/")
        self.assertEqual((status, data), (200, b"home"))
        self.assertEqual(headers["Cross-Origin-Opener-Policy"], "same-origin")
        self.assertEqual(headers["Cross-Origin-Embedder-Policy"], "require-corp")
        self.assertEqual(self.request("/web/dolphin.wasm")[1]["Content-Type"], "application/wasm")
        for path in ["/disc?key=" + self.server.key, "/game.iso", "/../play.py"]:
            self.assertEqual(self.request(path)[0], 404)


if __name__ == "__main__":
    unittest.main()
