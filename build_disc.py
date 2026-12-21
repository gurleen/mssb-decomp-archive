#!/usr/bin/env python3
"""Rebuild the GYQE01 binaries and verify a separate full disc image."""

import argparse
import hashlib
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

from compress import pack_rels
from decompress import KNOWN_AAAA_FILES, US_INPUT_FILE, decompress

ORIG = Path("orig/GYQE01")
BUILD = Path("build/GYQE01")
IMAGE = BUILD / "GYQE01.iso"
DISC_SHA1 = "f6debe1b3be4ddff875fdfee5eba34b666aeeaee"
# These extents apply only to the full, hash-verified USA Rev 0 image.
DOL = (0x20300, 0x116500)
ARCHIVE = (0x32358000, 0x177800)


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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc", type=Path, help="full USA Rev 0 disc (default: look in orig/GYQE01)")
    args = parser.parse_args()
    source = args.disc.resolve() if args.disc else None
    os.chdir(Path(__file__).resolve().parent)
    try:
        stage(source or find_disc(ORIG), IMAGE)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(f"Could not rebuild GYQE01. {error}")


if __name__ == "__main__":
    main()
