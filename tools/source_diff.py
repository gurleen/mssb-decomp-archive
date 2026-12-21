#!/usr/bin/env python3
"""Link every available source object separately and compare with the verified build."""

import argparse
import hashlib
import json
from pathlib import Path
import shlex
import struct
import subprocess
import sys


ROOT = Path(__file__).resolve().parents[1]
BUILD = Path("build/GYQE01")
TRIAL = BUILD / "source-link"


def differences(reference, candidate):
    changed = sum(a != b for a, b in zip(reference, candidate))
    return changed + abs(len(reference) - len(candidate))


def reference_ranges(path, data, units):
    """Map objdiff's original function addresses to offsets in the verified file."""
    if path.suffix == ".dol":
        # The DOL has up to seven text sections. Each header array has 18 slots.
        sections = zip(*(struct.unpack_from(">7I", data, start) for start in (0, 0x48, 0x90)))
        sections = [(offset, address, size) for offset, address, size in sections if size]
    else:
        # These three RELs have one executable section, with section-relative symbols.
        count, table = struct.unpack_from(">II", data, 0x0C)
        sections = []
        for i in range(count):
            offset, size = struct.unpack_from(">II", data, table + 8 * i)
            if offset & 1:
                sections.append((offset & ~1, 0, size))
        if len(sections) != 1:
            raise ValueError(f"Expected one text section in {path}")
        relocations, = struct.unpack_from(">I", data, 0x24)
        if relocations:
            yield relocations, len(data), "REL relocation stream"

    for unit in units:
        if not unit["name"].startswith(path.stem + "/"):
            continue
        for fn in unit.get("functions", []):
            address = int(fn["metadata"]["virtual_address"])
            end = address + int(fn["size"])
            for offset, base, size in sections:
                if base <= address and end <= base + size:
                    yield offset + address - base, offset + end - base, fn["name"]
                    break
            else:
                raise ValueError(f"Address outside {path} text for {fn['name']}")


def relocation_changes(reference, candidate):
    """Compare the decoded patch locations and targets when REL layouts agree."""
    # Match entries by file offset only if the sections and import streams line up.
    start, = struct.unpack_from(">I", reference, 0x24)
    if (len(reference) != len(candidate) or reference[:0x40] != candidate[:0x40]
            or reference[start:] == candidate[start:]):
        return
    count, table = struct.unpack_from(">II", reference, 0x0C)
    imports, size = struct.unpack_from(">II", reference, 0x28)
    for offset, length in ((table, count * 8), (imports, size)):
        if reference[offset:offset + length] != candidate[offset:offset + length]:
            return
    # A section change, skipped distance or end marker must pair with the same
    # marker on the other side. Do this before reporting any changed entries.
    for offset in range(start, len(reference) - 7, 8):
        a, b = reference[offset + 2], candidate[offset + 2]
        if a != b and max(a, b) >= 201:
            return
    for owner, cursor in struct.iter_unpack(">II", reference[imports:imports + size]):
        site = trial_site = 0
        while True:
            delta, kind, section, value = struct.unpack_from(">HBBI", reference, cursor)
            step, op, dest, target = struct.unpack_from(">HBBI", candidate, cursor)
            cursor += 8
            if kind == 203:  # R_DOLPHIN_END
                break
            if kind == 202:  # R_DOLPHIN_SECTION
                site = struct.unpack_from(">I", reference, table + 8 * section)[0] & ~1
                trial_site = struct.unpack_from(">I", candidate, table + 8 * dest)[0] & ~1
                continue
            site += delta
            trial_site += step
            if kind == 201:  # R_DOLPHIN_NOP extends the delta to the next patch.
                continue
            changes = []
            if site != trial_site:
                changes.append(f"site 0x{site:X} -> 0x{trial_site:X}")
            if kind != op:
                changes.append(f"type {kind} -> {op}")
            if (section, value) != (dest, target):
                changes.append(f"module {owner} target {section}+0x{value:X} -> {dest}+0x{target:X}")
            if changes:
                yield site, ", ".join(changes)


def print_breakdown(path, reference, candidate, units, total):
    # Use the verified layout even if the trial moved a function or changed file size.
    remaining = total
    last = 0
    ranges = sorted(reference_ranges(path, reference, units))
    for start, end, name in ranges:
        if start < last or end > len(reference):
            raise ValueError(f"Invalid reference range for {name} in {path}")
        last = end
        count = differences(reference[start:end], candidate[start:end])
        if count:
            print(f"  {count:>8,}  {name} (file offset 0x{start:X})")
            remaining -= count
    if remaining:
        print(f"  {remaining:>8,}  outside reported ranges")
    if path.suffix == ".rel":
        for i, (site, change) in enumerate(relocation_changes(reference, candidate)):
            if i == 12:
                print("            ... additional changed relocations omitted")
                break
            label = next((f"{name}+0x{site - start:X}" for start, end, name in ranges
                          if start <= site < end), f"offset 0x{site:X}")
            print(f"            {label}  {change}")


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
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--functions", action="store_true",
                        help="Group differing bytes by function in the verified layout")
    options = parser.parse_args()
    targets = ["all_source", (BUILD / "ok").as_posix()]
    report = BUILD / "report.json"
    if options.functions:
        targets.append(report.as_posix())
    subprocess.run(["ninja", *targets], cwd=ROOT, check=True)
    report_units = json.loads((ROOT / report).read_text())["units"] if options.functions else []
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
        if options.functions and count:
            print_breakdown(path, reference, candidate, report_units, count)
    print(f"{TRIAL}: {total:,} differing bytes in {len(references)} files")
    return int(total != 0)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f"source_diff: {error}", file=sys.stderr)
        sys.exit(2)
