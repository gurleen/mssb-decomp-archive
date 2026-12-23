#!/usr/bin/env python3

###
# Compiles the game's own code with Clang, to show that it does not depend on
# MWCC or PowerPC. Needs no game files.
#
# The Dolphin SDK and MusyX are outside the check. A port replaces them
# (see PORTING.md), so only their headers have to compile.
#
# Usage:
#   python3 tools/check_portable.py [--link] [--target TRIPLE] [file.c ...]
#
# --link also links every unit into one WebAssembly module with wasm-ld and
# fails if two units declare a function differently or define a symbol twice.
# Unresolved SDK functions are expected; --imports lists them.
# CLANG and WASM_LD override the tools. WASM_LD may be the zig executable.
###

import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
DIRECTORIES = ("game", "static", "menus", "challenge", "C3", "charPipeline", "HVQM4")
FLAGS = [
    "-std=gnu11", "-ffreestanding", "-fno-strict-aliasing", "-ffunction-sections", "-fdata-sections", "-w",
    *("-Werror=" + name for name in (
        "implicit-function-declaration", "implicit-int", "incompatible-pointer-types",
        "incompatible-function-pointer-types", "int-conversion", "return-type", "visibility")),
    "-ferror-limit=0", "-Iinclude", "-Iinclude/stl", "-Isrc/static",
]
# Every REL module has its own entry points. The linked check renames them.
MODULES = ("game", "menus", "challenge")


def sources():
    return [p.relative_to(ROOT) for d in DIRECTORIES for p in sorted((ROOT / "src" / d).rglob("*.c"))]


def compile_unit(source, target, output):
    flags = list(FLAGS)
    if source.parts[1] in MODULES:
        flags += [f"-D{name}={source.parts[1]}{name}" for name in ("_prolog", "_epilog", "_unresolved")]
    action = ["-O1", "-c", "-o", str(output)] if output else ["-fsyntax-only"]
    result = subprocess.run([os.getenv("CLANG", "clang"), f"--target={target}", *flags, *action, str(source)],
                            cwd=ROOT, capture_output=True, text=True)
    return source, result.returncode, result.stderr


def link(objects, module, show_imports):
    linker = os.getenv("WASM_LD", "wasm-ld")
    command = [linker, "wasm-ld"] if Path(linker).stem == "zig" else [linker]
    result = subprocess.run([*command, "--no-entry", "--export-all", "--error-limit=0", "--import-undefined",
                             "-o", str(module), *map(str, objects)], capture_output=True, text=True)
    problems = sorted(set(re.findall(r"(?:function signature mismatch|duplicate symbol): \S+", result.stderr)))
    if result.returncode and not problems:
        problems = [result.stderr.strip()[-2000:]]
    if show_imports and module.exists():
        for name in sorted(imports(module.read_bytes())):
            print(name)
    return problems, result.stderr


def imports(data):
    """List the functions and globals a module imports."""
    def number(at):
        value = shift = 0
        while True:
            byte = data[at]
            at += 1
            value |= (byte & 0x7F) << shift
            shift += 7
            if not byte & 0x80:
                return value, at

    at, names = 8, set()
    while at < len(data):
        section = data[at]
        size, at = number(at + 1)
        end = at + size
        if section == 2:
            count, at = number(at)
            for _ in range(count):
                for part in range(2):
                    length, at = number(at)
                    text = data[at:at + length].decode()
                    at += length
                names.add(text)
                kind = data[at]
                at += 1
                if kind == 0:
                    _, at = number(at)
                elif kind == 3:
                    at += 2
                else:
                    raise ValueError(f"Unexpected import kind {kind} for {text}")
            break
        at = end
    return names


def main():
    parser = argparse.ArgumentParser(description="Compile the game's own code with Clang.")
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--target", default="wasm32-unknown-unknown")
    parser.add_argument("--link", action="store_true", help="link the units with wasm-ld")
    parser.add_argument("--imports", action="store_true", help="link and list what a platform layer has to supply")
    args = parser.parse_args()
    linking = args.link or args.imports
    if linking and (args.files or not args.target.startswith("wasm32")):
        parser.error("--link needs every file and a wasm32 target")

    files = [Path(os.path.relpath(f.resolve(), ROOT)) for f in args.files] or sources()
    with TemporaryDirectory() as work:
        objects = [Path(work) / f"{i}.o" if linking else None for i in range(len(files))]
        with ThreadPoolExecutor(os.cpu_count()) as pool:
            results = list(pool.map(lambda job: compile_unit(job[0], args.target, job[1]), zip(files, objects)))
        failed = [r for r in results if r[1]]
        for source, _, errors in failed:
            print("\n".join(re.findall(r"^.*error: .*$", errors, re.M)[:20]) or f"{source}: {errors[-500:]}",
                  file=sys.stderr)
        print(f"Clang ({args.target}): {len(files) - len(failed)}/{len(files)} files compile", file=sys.stderr)
        if failed or not linking:
            return bool(failed)
        problems, log = link(objects, Path(work) / "game.wasm", args.imports)
        for i, source in enumerate(files):
            log = log.replace(str(objects[i]), str(source))
        if problems:
            for problem in problems:
                at = log.index(problem) if problem in log else 0
                print("\n".join(log[at:].split("\n")[:3]), file=sys.stderr)
            print(f"Linking: {len(problems)} problems", file=sys.stderr)
        else:
            print("Linking: OK", file=sys.stderr)
        return bool(problems)


if __name__ == "__main__":
    sys.exit(main())
