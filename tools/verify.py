#!/usr/bin/env python3
"""Build the USA Rev 0 game and check the outputs, linked objects and report."""

import hashlib
import json
from pathlib import Path
import shlex
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
VERSION = "GYQE01"
REPORT = ROOT / "build" / VERSION / "report.json"


def check_report(report, units):
    """Use exact counts. The aggregate fuzzy score is subject to rounding."""
    measures = report["measures"]
    expected = {"functions": 6472, "code": 3204868, "data": 7508482, "units": len(units)}
    for field, count in expected.items():
        keys = ["total"]
        if field != "units":
            keys.append("matched")
        if field != "functions":
            keys.append("complete")
        for key in keys:
            name = f"{key}_{field}"
            actual = int(measures.get(name, 0))
            if actual != count:
                raise ValueError(f"{name} is {actual}, expected {count}")
    if sorted(u["name"] for u in report["units"]) != sorted(u["name"] for u in units):
        raise ValueError("Report and configured units differ")


def check_link(units, commands):
    """Reject extracted objects even if the resulting binaries have the right hashes."""
    sources = set()
    for unit in units:
        if not unit.get("base_path") or not unit["metadata"].get("complete"):
            raise ValueError(f"Missing source object for {unit['name']}")
        sources.add(Path(unit["base_path"]))

    # Ninja expands the linker's response files with compdb -x.
    linked = {Path(arg) for step in commands
              for arg in shlex.split(step["command"].replace("\\", "/")) if arg.endswith(".o")}
    if linked - sources:
        raise ValueError(f"Unexpected link input {min(linked - sources)}")
    if sources - linked:
        raise ValueError(f"Missing link input {min(sources - linked)}")


def verify():
    subprocess.run(["ninja", "progress"], cwd=ROOT, check=True)
    # Recheck the files even if Ninja considered its hash stamp up to date.
    for line in (ROOT / "config" / VERSION / "build.sha1").read_text().splitlines():
        digest, path = line.split()
        if hashlib.sha1((ROOT / path).read_bytes()).hexdigest() != digest:
            raise ValueError(f"Hash mismatch for {path}")

    units = json.loads((ROOT / "objdiff.json").read_bytes())["units"]
    check_report(json.loads(REPORT.read_bytes()), units)
    commands = json.loads(subprocess.check_output(["ninja", "-t", "compdb", "-x", "link"], cwd=ROOT))
    check_link(units, commands)
    print(f"Verified {VERSION} binaries and all {len(units)} source objects")
    return REPORT


if __name__ == "__main__":
    try:
        verify()
    except (OSError, ValueError, KeyError, subprocess.CalledProcessError) as error:
        sys.exit(f"Verification failed. {error}")
