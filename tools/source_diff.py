#!/usr/bin/env python3
"""Link every available source object separately and compare with the verified build."""

import argparse
import hashlib
import json
from pathlib import Path
import shlex
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[1]
BUILD = Path("build/GYQE01")
TRIAL = BUILD / "source-link"


def differences(reference, candidate):
    changed = sum(a != b for a, b in zip(reference, candidate))
    return changed + abs(len(reference) - len(candidate))


def source_commands(units, commands):
    """Reuse Ninja's current linker flags, ordering, scripts and module dependencies."""
    objects = {Path(u["target_path"]): Path(u["base_path"]) for u in units if u.get("base_path")}
    remaining = set(objects.values())
    for entry in commands:
        # Ninja expands the linker's response file with compdb -x.
        args = shlex.split(entry["command"].replace("\\", "/"))
        output = Path(entry["output"])
        if output.suffix not in (".elf", ".preplf", ".plf", ".dol", ".rel"):
            raise ValueError(f"Unexpected link output {output}")
        if output.suffix != ".rel" and output.as_posix() not in args:
            raise ValueError(f"Missing output argument for {output}")
        for i, arg in enumerate(args):
            path = Path(arg)
            if path.suffix == ".o":
                # Data-only splits without a source file retain their extracted object.
                obj = objects.get(path, path)
                args[i] = obj.as_posix()
                if output.suffix != ".preplf":
                    remaining.discard(obj)
            elif path.suffix in (".elf", ".preplf", ".plf", ".map", ".dol", ".rel"):
                # dtk writes each REL next to the corresponding PLF.
                args[i] = (TRIAL / path.relative_to(BUILD)).as_posix()
        yield args
    if remaining:
        raise ValueError(f"Source object missing from link commands: {min(remaining)}")


def main():
    argparse.ArgumentParser(description=__doc__).parse_args()
    subprocess.run(["ninja", "all_source", (BUILD / "ok").as_posix()], cwd=ROOT, check=True)
    references = {}
    for line in (ROOT / "config/GYQE01/build.sha1").read_text().splitlines():
        digest, name = line.split()
        data = (ROOT / name).read_bytes()
        if hashlib.sha1(data).hexdigest() != digest:
            raise ValueError(f"Normal build failed its hash check for {name}")
        references[Path(name).relative_to(BUILD)] = data

    units = json.loads((ROOT / "objdiff.json").read_text())["units"]
    commands = json.loads(subprocess.check_output(
        ["ninja", "-t", "compdb", "-x", "link", "elf2dol", "makerel"], cwd=ROOT))
    steps = list(source_commands(units, commands))
    for path in references:
        dest = ROOT / TRIAL / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        if dest.exists():
            dest.unlink()
    log = TRIAL / "link.log"
    print(f"Linker diagnostics in {log}", flush=True)
    with (ROOT / log).open("wb") as output:
        for args in steps:
            result = subprocess.run(args, cwd=ROOT, stdout=output, stderr=subprocess.STDOUT)
            if result.returncode:
                raise ValueError(f"{args[0]} exited with {result.returncode}, see {log}")

    total = 0
    for path, reference in references.items():
        candidate = (ROOT / TRIAL / path).read_bytes()
        count = differences(reference, candidate)
        total += count
        delta = len(candidate) - len(reference)
        note = f", size changed by {delta:+,} bytes" if delta else ""
        print(f"{path.name}: {count:,} differing bytes{note}")
    print(f"{TRIAL}: {total:,} differing bytes in {len(references)} files")
    return int(total != 0)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f"source_diff: {error}", file=sys.stderr)
        sys.exit(2)
