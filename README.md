# mssb-decomp

An independent continuation of [roeming/mssb-dtk](https://github.com/roeming/mssb-dtk), preserving its history, existing contributions, and CC0 license. AI-assisted contributions are welcome when disclosed, reviewed, and validated against the original game.

For the US release `GYQE01` Rev 0, all **6,472 PowerPC functions** and **7,508,482 bytes of data** match. All 462 units link from source, including PowerPC assembly and the [MusyX audio DSP program](src/Musyx/dsp_slave.s). The main executable and all three REL modules rebuild byte for byte. You still need your own disc for game assets and verification.

After [setup](CONTRIBUTING.md), run `ninja progress` for local counts and `python3 tools/source_diff.py --functions` to check an independent link against the verified build. The badges below track the upstream project. See [code and data coverage](docs/backlog.md#code-and-data-coverage) for what the counts include and the [contribution guide](CONTRIBUTING.md) for the limits of CI.

## Play in your browser

Install Git, Python 3, Ninja and the [build prerequisites](#dependencies). Put your full USA Rev 0 disc image (`.rvz`, `.iso` or `.gcm`) in `orig/GYQE01/`, then run this from the repository root.

```sh
python3 play.py
```

On macOS you can also double-click [Play.command](Play.command) in Finder. The launcher rebuilds the game, checks the four binaries and the complete disc, then opens a private local page. Use the printed link in Chrome or Edge with WebGPU enabled.

Choose **Play ball**. Press **Enter** for Start, **X** to confirm, pitch or swing, and **Z** to go back. Use the arrow keys to aim. Click **Stop** before closing the tab to finish saving.

The player runs the rebuilt PowerPC game through Dolphin WebGPU and supports one local player. See [browser setup and controls](docs/browser.md) for gamepad mappings and troubleshooting. The [input and replay notes](docs/input-and-replay.md#first-gameplay-determinism-check) cover the work still needed for rollback multiplayer.

---

Mario Superstar Baseball
[![Build Status]][actions] [![Code Progress]][progress] [![Game Code Progress]][progress] [![Data Progress]][progress]
<!--
[![Build Status]][actions] ![Progress] ![DOL Progress] ![RELs Progress] [![Discord Badge]][discord]
-->
=============

[Build Status]: https://github.com/roeming/mssb-dtk/actions/workflows/build.yml/badge.svg
[actions]: https://github.com/roeming/mssb-dtk/actions/workflows/build.yml
<!--
decomp.dev progress badges
See https://decomp.dev/api for an API overview.
-->
[Code Progress]: https://decomp.dev/roeming/mssb-dtk.svg?mode=shield&measure=code&label=Total%20Code
[Data Progress]: https://decomp.dev/roeming/mssb-dtk.svg?mode=shield&measure=data&label=Data
[progress]: https://decomp.dev/roeming/mssb-dtk
[Game Code Progress]: https://decomp.dev/roeming/mssb-dtk.svg?mode=shield&measure=code&category=game&label=Game%20Code
[progress]: https://decomp.dev/roeming/mssb-dtk
<!---
DOL progress URL:
https://progress.decomp.club/data/[project]/[version]/dol/?mode=shield&measure=code
URL encoded then appended to: https://img.shields.io/endpoint?label=DOL&url=
[DOL Progress]: https://img.shields.io/endpoint?label=DOL&url=https%3A%2F%2Fprogress.decomp.club%2Fdata%2Ftww%2FGZLE01%2Fdol%2F%3Fmode%3Dshield%26measure%3Dcode
-->
<!--
REL progress URL:
https://progress.decomp.club/data/[project]/[version]/modules/?mode=shield&measure=code
URL encoded then appended to: https://img.shields.io/endpoint?label=RELs&url=
[RELs Progress]: https://img.shields.io/endpoint?label=RELs&url=https%3A%2F%2Fprogress.decomp.club%2Fdata%2Ftww%2FGZLE01%2Fmodules%2F%3Fmode%3Dshield%26measure%3Dcode
-->
<!--
Replace with your Discord server's ID and invite URL.
[Discord Badge]: https://img.shields.io/discord/727908905392275526?color=%237289DA&logo=discord&logoColor=%23FFFFFF
[discord]: https://discord.gg/hKx3FJJgrV
-->

This repository contains source code, including platform-specific PowerPC assembly. You need your own copy of the game to supply the original binaries and assets.

Supported versions:

- `GYQE01`: Rev 0 (USA)

Dependencies
============

Windows:
--------

On Windows, it's **highly recommended** to use native tooling. WSL or msys2 are **not** required.  
When running under WSL, [objdiff](#diffing) is unable to get filesystem notifications for automatic rebuilds.

- Install [Python](https://www.python.org/downloads/) and add it to `%PATH%`.
  - Also available from the [Windows Store](https://apps.microsoft.com/store/detail/python-311/9NRWMJP3717K).
- Download [ninja](https://github.com/ninja-build/ninja/releases) and add it to `%PATH%`.
  - Quick install via pip: `pip install ninja`

macOS:
------
- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages):
  ```
  brew install ninja
  ```
- Wine is not needed. The build downloads [WiBo](https://github.com/decompals/WiBo), a minimal 32-bit Windows binary wrapper, and uses it to run the compiler.
  - WiBo's macOS build is x86_64, so Apple Silicon Macs need Rosetta 2:
    ```
    softwareupdate --install-rosetta --agree-to-license
    ```

Linux:
------
- Install [ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages).
- For non-x86(_64) platforms: Install wine from your package manager.
  - For x86(_64), [WiBo](https://github.com/decompals/WiBo), a minimal 32-bit Windows binary wrapper, will be automatically downloaded and used.

Building
========

- For a code-only build, use [Dolphin Emulator](https://dolphin-emu.org/) to extract your game to `orig/GYQE01`. The [browser launcher](#play-in-your-browser) handles extraction automatically.
![](assets/dolphin-extract.png)
  - A code-only build needs these two files. Keep the full image for browser play.
    - `sys/main.dol`
    - `files/aaaa.dat`
- Decompress:
  MSSB's rels are compressed, to decompress them, run `decompress.py`. This only has to be done once.
- Configure:
  ```
  python configure.py
  ```
- Build:
  ```
  ninja
  ```

Visual Studio Code
==================

If desired, use the recommended Visual Studio Code settings by renaming the `.vscode.example` directory to `.vscode`.

Diffing
=======

Once the initial build succeeds, an `objdiff.json` should exist in the project root. 

Download the latest release from [encounter/objdiff](https://github.com/encounter/objdiff). Under project settings, set `Project directory`. The configuration should be loaded automatically. 

Select an object from the left sidebar to begin diffing. Changes to the project will rebuild automatically: changes to source files, headers, `configure.py`, `splits.txt` or `symbols.txt`.

![](assets/objdiff.png)
