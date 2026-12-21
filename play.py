#!/usr/bin/env python3
"""Build GYQE01, put it on a private copy of the disc and run it locally."""

import argparse
import errno
import hashlib
import http.client
import json
import os
import secrets
import shutil
import subprocess
import sys
import tempfile
import webbrowser
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit

from compress import pack_rels
from decompress import KNOWN_AAAA_FILES, US_INPUT_FILE, decompress

ORIG = Path("orig/GYQE01")
BUILD = Path("build/GYQE01")
CACHE = Path("build/browser")
IMAGE = CACHE / "GYQE01.iso"
DISC_SHA1 = "f6debe1b3be4ddff875fdfee5eba34b666aeeaee"
# These extents apply only to the full, hash-verified USA Rev 0 image.
DOL = (0x20300, 0x116500)
ARCHIVE = (0x32358000, 0x177800)

ENGINE = "https://github.com/alishobeiri/gamecube-webgpu.git"
REVISION = "833644c0581bdfa31dde738074c3b977d511468f"
RUNTIME = (
    "web/dolphin.js", "web/dolphin.wasm", "web/host-worker.js",
    "web/gpu.js", "web/shaders.js", "web/shared.js", "web/memory-card.js",
    "web/state-files.js", "audio/audio.js", "audio/audio-worklet.js", "LICENSE",
)
PLAYER = ("index.html", "style.css", "player.js", "controls.js", "ballpark.svg")
ROLLBACK = Path("build/rollback")
NETPLAY = ("peer.css", "peer.js", "netplay.js", "rollback.js", "rollback-worker.js")


def sha1(path):
    digest = hashlib.sha1()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(4 * 1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def find_disc(directory):
    options = [p for p in directory.iterdir()
               if p.is_file() and p.suffix.lower() in {".iso", ".gcm", ".rvz"}]
    if len(options) != 1:
        raise ValueError(f"Place one USA Rev 0 .rvz, .iso or .gcm in {directory} or use --disc PATH.")
    return options[0]


def unpack_disc(source, target):
    if source.suffix.lower() == ".rvz":
        dtk = Path("build/tools") / ("dtk.exe" if os.name == "nt" else "dtk")
        if not dtk.is_file():
            subprocess.run([sys.executable, "tools/download_tool.py", "dtk", dtk,
                            "--tag", "v1.7.1"], check=True)
        subprocess.run([dtk, "disc", "convert", source, target], check=True)
    else:
        shutil.copyfile(source, target)
    if sha1(target) != DISC_SHA1:
        raise ValueError("Expected an unmodified, full GYQE01 USA Rev 0 disc. Check your dump.")


def ensure_original(path, data):
    """Only create missing build inputs. Never replace existing user files."""
    if path.exists() or path.is_symlink():
        if not path.is_file() or path.read_bytes() != data:
            raise ValueError(f"{path} differs from your disc. Check your extracted files.")
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("xb") as f:
        f.write(data)


def read_extent(f, extent):
    offset, size = extent
    f.seek(offset)
    return f.read(size)


def build_game(disc):
    with disc.open("rb") as f:
        ensure_original(ORIG / "sys/main.dol", read_extent(f, DOL))
        archive = read_extent(f, ARCHIVE)
        ensure_original(Path(US_INPUT_FILE), archive)
    for entry in KNOWN_AAAA_FILES:
        if entry["Input"] == US_INPUT_FILE:
            ensure_original(Path(entry["Output"]), decompress(entry))

    if not Path("build.ninja").exists():
        subprocess.run([sys.executable, "configure.py", "--version", "GYQE01"], check=True)
    # Build and verify the four files without generating the developer report.
    subprocess.run(["ninja", (BUILD / "ok").as_posix()], check=True)
    for line in Path("config/GYQE01/build.sha1").read_text().splitlines():
        expected, path = line.split()
        if sha1(Path(path)) != expected:
            raise ValueError(f"Hash mismatch for {path}. Build the matching GYQE01 configuration.")
    print("Repacking menus, game and challenge…", flush=True)
    return (BUILD / "main.dol").read_bytes(), pack_rels(BUILD, archive)


def stage(source, output):
    cached = output.lstat() if output.exists() else None
    if output.is_symlink() or source.resolve() == output.resolve() or (cached and output.samefile(source)):
        raise ValueError("The build output must be separate from your original disc.")
    if cached and (not output.is_file() or sha1(output) != DISC_SHA1):
        raise ValueError(f"Refusing to replace {output}. Move it aside before trying again.")
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        disc = Path(tmp) / "game.iso"
        unpack_disc(source, disc)
        dol, archive = build_game(disc)
        with disc.open("r+b") as f:
            for extent, payload in [(DOL, dol), (ARCHIVE, archive)]:
                if read_extent(f, extent) != payload:
                    raise ValueError(f"Rebuild differs from the disc at {extent[0]:#x}")
                f.seek(extent[0])
                f.write(payload)
        if sha1(disc) != DISC_SHA1:
            raise ValueError("Final disc verification failed.")
        if cached:
            # A verified copy is already identical. Leave its inode and any links alone.
            current = output.lstat()
            if (not os.path.samestat(current, cached) or current.st_size != cached.st_size
                    or current.st_mtime_ns != cached.st_mtime_ns):
                raise ValueError(f"{output} changed while preparing the game. Please retry.")
        else:
            # Publish the completed file without overwriting a late arrival.
            disc.chmod(0o600)
            os.link(disc, output)
    print(f"Verified {output} (USA Rev 0)", flush=True)


def rollback_version():
    # Reject a cached single-player binary or one built against an older ABI.
    digest = hashlib.sha256(REVISION.encode("ascii"))
    for name in ("engine.patch", "dolphin.patch", "CheckpointStore.h"):
        digest.update((Path(__file__).resolve().parent / "browser/runtime" / name).read_bytes())
    return digest.hexdigest()


def player_assets(rollback=False, matchmaking=False):
    # Read only the pinned runtime's blobs. No upstream site, games or analytics.
    if rollback:
        stamp = ROLLBACK / "ready"
        if not stamp.is_file() or stamp.read_text().strip() != rollback_version():
            raise ValueError("Build the rollback runtime first with python3 tools/build_rollback.py")
    repo = CACHE / "engine"
    if not repo.exists():
        subprocess.run(["git", "init", "--quiet", "--bare", repo], check=True)
    git = ["git", "-C", repo]
    if subprocess.run([*git, "cat-file", "-e", REVISION + "^{commit}"],
                      stderr=subprocess.DEVNULL).returncode:
        print(f"Fetching the browser runtime from {ENGINE}", flush=True)
        subprocess.run([*git, "fetch", "--depth=1", "--no-tags", ENGINE, REVISION], check=True)
    assets = {"/" + name: subprocess.check_output([*git, "cat-file", "blob", f"{REVISION}:{name}"])
              for name in RUNTIME}
    for name in PLAYER + (NETPLAY if rollback else ()):
        assets["/" + name] = (Path("browser") / name).read_bytes()
    if rollback:
        for name in ("web/host-worker.js", "web/dolphin.js", "web/dolphin.wasm"):
            assets["/" + name] = (ROLLBACK / "engine" / name).read_bytes()
        assets["/index.html"] = assets["/index.html"].replace(
            b'<html lang="en">', b'<html lang="en" data-rollback>'
        ).replace(b'</head>', b'  <link rel="stylesheet" href="peer.css">\n</head>')
        if matchmaking:
            assets["/matchmaking.js"] = Path("browser/matchmaking.js").read_bytes()
            assets["/index.html"] = assets["/index.html"].replace(
                b"data-rollback>", b"data-rollback data-matchmaking>")
    assets["/"] = assets["/index.html"]
    return assets


MATCH_LIMIT = 48 * 1024


def matchmaker_url(url):
    target = urlsplit(url)
    loopback = target.hostname in ("127.0.0.1", "localhost", "::1")
    if (not target.hostname or target.username is not None or target.password is not None
            or target.query or target.fragment or target.port == 0
            or not (target.scheme == "https" or (target.scheme == "http" and loopback))):
        raise argparse.ArgumentTypeError("use an HTTPS server URL or local http://127.0.0.1:18788")
    return target


class PlayerHandler(BaseHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", "same-origin")
        self.send_header("Cross-Origin-Embedder-Policy", "require-corp")
        self.send_header("Cross-Origin-Resource-Policy", "same-origin")
        self.send_header("Content-Security-Policy", "default-src 'self'; script-src 'self' 'wasm-unsafe-eval'; "
                         "worker-src 'self' blob:; frame-ancestors 'none'; base-uri 'none'")
        self.send_header("Referrer-Policy", "no-referrer")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def valid_host(self):
        if self.headers.get_all("Host") != [f"127.0.0.1:{self.server.server_port}"]:
            self.send_error(403)
            return False
        return True

    def authorized(self):
        keys = self.headers.get_all("X-Player-Key", [])
        if len(keys) != 1 or not keys[0].isascii() or not secrets.compare_digest(keys[0], self.server.key):
            self.send_error(403)
            return False
        return True

    def do_POST(self):
        target = self.server.matchmaker
        if self.path != "/match" or not target:
            self.send_error(404)
            return
        if not self.valid_host() or not self.authorized():
            return
        lengths = self.headers.get_all("Content-Length", [])
        if (self.headers.get_content_type() != "application/json" or "Transfer-Encoding" in self.headers
                or len(lengths) != 1 or not lengths[0].isascii() or not lengths[0].isdigit()
                or len(lengths[0]) > 5 or not 0 < int(lengths[0]) <= MATCH_LIMIT):
            self.send_error(400)
            return
        body = self.rfile.read(int(lengths[0]))
        try:
            request = json.loads(body)
        except (ValueError, RecursionError):
            request = None
        if (len(body) != int(lengths[0]) or not isinstance(request, dict) or self.server.key.encode() in body or
                request.keys() - {"protocol", "action", "token", "generation", "room", "code"}):
            self.send_error(400)
            return
        # Only the configured service can receive signaling messages. Build a
        # fresh request without forwarding local headers, cookies or redirects.
        connection = http.client.HTTPSConnection if target.scheme == "https" else http.client.HTTPConnection
        client = connection(target.hostname, target.port, timeout=5)
        try:
            client.request("POST", target.path.rstrip("/") + "/match", body, {"Content-Type": "application/json"})
            response = client.getresponse()
            data = response.read(MATCH_LIMIT + 1)
            if (response.status // 100 not in (2, 4) or len(data) > MATCH_LIMIT or
                    response.headers.get_content_type() != "application/json"):
                self.send_error(502)
                return
            self.start_response("application/json", len(data), response.status)
            self.wfile.write(data)
        except (OSError, http.client.HTTPException, ValueError):
            self.send_error(502)
        finally:
            client.close()

    def do_GET(self):
        if not self.valid_host():
            return
        if self.path == "/disc":
            if not self.authorized():
                return
            with self.server.image.open("rb") as disc:
                self.start_response("application/octet-stream", os.fstat(disc.fileno()).st_size)
                try:
                    shutil.copyfileobj(disc, self.wfile, 1024 * 1024)
                except (BrokenPipeError, ConnectionResetError):
                    pass  # The player cancelled loading.
            return
        data = self.server.assets.get(self.path)
        if data is None:
            self.send_error(404)
            return
        media_types = {".wasm": "application/wasm", ".js": "text/javascript",
                       ".css": "text/css", ".svg": "image/svg+xml", "": "text/plain",
                       ".html": "text/html; charset=utf-8"}
        suffix = Path(self.path if self.path != "/" else "index.html").suffix
        self.start_response(media_types[suffix], len(data))
        self.wfile.write(data)

    def start_response(self, media_type, size, status=200):
        self.send_response(status)
        self.send_header("Content-Type", media_type)
        self.send_header("Content-Length", str(size))
        self.end_headers()

    def log_message(self, fmt, *args):
        pass


def make_server(port, assets, image, matchmaker=None):
    server = ThreadingHTTPServer(("127.0.0.1", port), PlayerHandler)
    server.key = secrets.token_urlsafe(24)
    server.assets = assets
    server.image = image
    server.matchmaker = matchmaker
    return server


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc", type=Path, help="full USA Rev 0 disc (default: look in orig/GYQE01)")
    parser.add_argument("--port", type=int, default=18787, help="local port (default: %(default)s)")
    parser.add_argument("--no-open", action="store_true", help="print the URL without opening a tab")
    parser.add_argument("--rollback", action="store_true", help="use the experimental two-player runtime")
    parser.add_argument("--matchmaker", type=matchmaker_url, metavar="URL",
                        help="enable automatic pairing with this signaling service in rollback mode")
    parser.add_argument("--prepare-only", action="store_true", help="build and verify without starting a server")
    args = parser.parse_args()
    if args.matchmaker and not args.rollback:
        parser.error("--matchmaker requires --rollback")
    if not 0 <= args.port <= 65535:
        parser.error("--port must be between 0 and 65535")
    source = args.disc.resolve() if args.disc else None
    os.chdir(Path(__file__).resolve().parent)
    try:
        stage(source or find_disc(ORIG), IMAGE)
        assets = player_assets(rollback=args.rollback, matchmaking=bool(args.matchmaker))
        if args.prepare_only:
            return
        with make_server(args.port, assets, IMAGE, args.matchmaker) as server:
            url = f"http://127.0.0.1:{server.server_port}/#{server.key}"
            print(f"Open in Chrome or Edge (Ctrl+C to stop)\n{url}", flush=True)
            if not args.no_open:
                webbrowser.open(url)
            server.serve_forever()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        if isinstance(error, OSError) and error.errno == errno.EADDRINUSE:
            sys.exit(f"Port {args.port} is busy. Stop the previous launcher or select another "
                     "port with --port. Each port has separate saves.")
        sys.exit(f"Could not launch GYQE01. {error}")
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()
