#!/usr/bin/env python3
"""Build the experimental rollback browser runtime locally on macOS or Linux."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from play import ENGINE, REVISION, rollback_version

CACHE = ROOT / "build/rollback"
SOURCE = CACHE / "engine"
DOLPHIN = SOURCE / "vendor/dolphin"
PATCHES = ROOT / "browser/runtime"
# First published cache format. Only replace a byte-identical previous patch.
LAN_REVISION = "d93c7eb510ea22f5651873b505075649f8bbc7fb"
SDK = CACHE / "emsdk"
SDK_VERSION = "7.0.1"
SDK_REVISION = "a7c808831a666cc903fedb906c171a718cd97341"
TOOLS = CACHE / "buildtools"
CMAKE_VERSION = "3.31.10"
OUTPUTS = ("web/dolphin.js", "web/dolphin.wasm")

# Only the headless POSIX dependencies of the pinned Dolphin checkout.
EXTERNALS = """
libusb/libusb spirv_cross/SPIRV-Cross zlib-ng/zlib-ng libspng/libspng
VulkanMemoryAllocator implot/implot rcheevos/rcheevos curl/curl fmt/fmt
lz4/lz4 xxhash/xxHash enet/enet hidapi/hidapi-src tinygltf/tinygltf
minizip-ng/minizip-ng Vulkan-Headers watcher/watcher SFML/SFML zstd/zstd
miniupnpc/miniupnp glslang/glslang pugixml/pugixml cpp-ipc/cpp-ipc
cpp-optparse/cpp-optparse bzip2/bzip2 imgui/imgui
""".split()


def checkout(repo, url, revision):
    if not repo.exists():
        # A failed download should leave the cache ready for a retry.
        with tempfile.TemporaryDirectory(dir=CACHE) as tmp:
            clone = Path(tmp) / "repo"
            subprocess.run(["git", "init", "-q", clone], check=True)
            subprocess.run(["git", "fetch", "--depth=1", "--no-tags", url, revision],
                           cwd=clone, check=True)
            subprocess.run(["git", "checkout", "-q", "--detach", revision], cwd=clone, check=True)
            clone.rename(repo)
    top, head = subprocess.check_output(
        ["git", "rev-parse", "--show-toplevel", "HEAD"], cwd=repo, text=True).splitlines()
    if Path(top) != repo or head != revision:
        raise ValueError(f"Expected {revision} in {repo}. Move the unexpected checkout aside.")


def pending(repo, patches, outputs=()):
    # Compare the worktree with each exact prefix of the patch series. The
    # private index also catches changed or missing files added by a patch.
    # Never reset, clean or stage changes in the user's checkout.
    with tempfile.TemporaryDirectory() as tmp:
        env = dict(os.environ, GIT_INDEX_FILE=str(Path(tmp) / "index"))
        subprocess.run(["git", "read-tree", "HEAD"], cwd=repo, env=env, check=True)
        submodules = "dirty" if repo == SOURCE else "none"
        diff = ["git", "diff", "--quiet", "--ignore-submodules=" + submodules, "--", "."]
        diff.extend(":(exclude)" + name for name in outputs)
        start = None
        for i in range(len(patches) + 1):
            if i:
                subprocess.run(["git", "apply", "--cached", patches[i - 1]],
                               cwd=repo, env=env, check=True)
            if subprocess.run(diff, cwd=repo, env=env).returncode == 0 and not subprocess.check_output(
                    ["git", "ls-files", "--others", "--exclude-standard"], cwd=repo, env=env):
                start = i
        if start is None:
            raise ValueError(f"Unexpected files or edits in {repo}. Move it aside before rebuilding.")
        return patches[start:]


def submodules(repo, paths, jobs):
    subprocess.run(["git", "submodule", "update", "--init", "--checkout", "--depth=1",
                    "--jobs", str(jobs), "--", *paths], cwd=repo, check=True)


def patch_plan(repo, upstream, patch, tmp, outputs=()):
    try:
        return [[path] for path in pending(repo, [*upstream, patch], outputs)]
    except ValueError:
        # An existing LAN build already has the upstream and v1 patches.
        # Verify the entire tree before reversing anything. A shallow clone
        # without the old patch must follow the usual move-aside path.
        old = subprocess.run(["git", "show", f"{LAN_REVISION}:browser/runtime/{patch.name}"],
                             cwd=ROOT, capture_output=True)
        if old.returncode:
            raise
        previous = tmp / patch.name
        previous.write_bytes(old.stdout)
        if pending(repo, [*upstream, previous], outputs):
            raise
        return [["--reverse", previous], [patch]]


def prepare_sources(jobs):
    engine_patch = PATCHES / "engine.patch"
    dolphin_patch = PATCHES / "dolphin.patch"
    if not engine_patch.is_file() or not dolphin_patch.is_file():
        raise ValueError(f"Expected engine.patch and dolphin.patch in {PATCHES}")
    checkout(SOURCE, ENGINE, REVISION)
    with tempfile.TemporaryDirectory() as tmp:
        outer = patch_plan(SOURCE, [], engine_patch, Path(tmp), OUTPUTS)
        submodules(SOURCE, ["vendor/dolphin"], jobs)
        upstream = sorted((SOURCE / "patches").glob("*.patch"))
        inner = patch_plan(DOLPHIN, upstream, dolphin_patch, Path(tmp))
        submodules(DOLPHIN, ["Externals/" + path for path in EXTERNALS], jobs)
        for repo, steps in ((DOLPHIN, inner), (SOURCE, outer)):
            for step in steps:
                subprocess.run(["git", "apply", *step], cwd=repo, check=True)


def toolchain():
    checkout(SDK, "https://github.com/emscripten-core/emsdk.git", SDK_REVISION)
    pending(SDK, [])
    for command in ("install", "activate"):
        subprocess.run([SDK / "emsdk", command, SDK_VERSION], cwd=SDK, check=True)

    env = dict(os.environ, EMSDK_DIR=str(SDK))
    cmake = shutil.which("cmake")
    expected = "cmake version " + CMAKE_VERSION
    if cmake and subprocess.check_output([cmake, "--version"], text=True).splitlines()[0] == expected:
        return env
    if not TOOLS.exists():
        subprocess.run([sys.executable, "-m", "venv", TOOLS], check=True)
    if not (TOOLS / "pyvenv.cfg").is_file():
        raise ValueError(f"Expected a Python virtual environment in {TOOLS}")
    subprocess.run([TOOLS / "bin/python", "-m", "pip", "install", f"cmake=={CMAKE_VERSION}"],
                   check=True)
    env["PATH"] = str(TOOLS / "bin") + os.pathsep + env["PATH"]
    return env


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1),
                        help="parallel build jobs (default: %(default)s)")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if os.name != "posix":
        parser.error("The upstream build requires a POSIX shell and Bash.")
    try:
        ready = CACHE / "ready"
        for path in (CACHE, ready, SOURCE, DOLPHIN, SDK, TOOLS, SOURCE / "build", SOURCE / "web",
                     *(SOURCE / name for name in OUTPUTS)):
            if path.is_symlink():
                raise ValueError(f"Refusing to build through a symlink at {path}")
        CACHE.mkdir(parents=True, exist_ok=True)
        ready.unlink(missing_ok=True)
        prepare_sources(args.jobs)
        env = toolchain()
        include = SOURCE / "build/Source/Core"
        include.mkdir(parents=True, exist_ok=True)
        source = PATCHES / "CheckpointStore.h"
        target = include / source.name
        if not target.exists() or source.read_bytes() != target.read_bytes():
            shutil.copyfile(source, target)
        # Run only the runtime target. Upstream build.sh also rewrites test ROMs.
        subprocess.run(["./configure.sh"], cwd=SOURCE, env=env, check=True)
        subprocess.run(["bash", "-ec", 'source "$EMSDK_DIR/emsdk_env.sh" >/dev/null 2>&1\n'
                        'cmake --build build --target gcweb --parallel "$1"', "build", str(args.jobs)],
                       cwd=SOURCE, env=env, check=True)
        for name in OUTPUTS:
            if not (SOURCE / name).stat().st_size:
                raise ValueError(f"Empty build output at {SOURCE / name}")
        # The pinned checkout ships with a single-player binary already in place.
        original = subprocess.check_output(["git", "rev-parse", "HEAD:web/dolphin.wasm"], cwd=SOURCE)
        built = subprocess.check_output(["git", "hash-object", "web/dolphin.wasm"], cwd=SOURCE)
        if built == original:
            raise ValueError("The build left the single-player WebAssembly binary in place.")
        with ready.open("x") as stamp:
            stamp.write(rollback_version())
        print(f"Built rollback runtime in {SOURCE / 'web'}")
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(f"Could not build the rollback runtime. {error}")


if __name__ == "__main__":
    main()
