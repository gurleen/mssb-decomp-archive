# Mario Superstar Baseball

Build the USA Rev 0 game (`GYQE01`) from source and play locally in Chrome or Edge. You need your own disc image for the game assets and verification.

## Play in your browser

Install the [dependencies](#dependencies) and enable WebGPU in your browser. Put one full USA Rev 0 disc image (`.rvz`, `.iso` or `.gcm`) in `orig/GYQE01/` and run this from the repository root.

```sh
python3 play.py
```

On macOS you can also double-click [Play.command](Play.command) in Finder. The launcher rebuilds the game, verifies the binaries and complete disc, then opens a private local page.

Choose **Play ball**. Press **Enter** for Start, **X** to confirm, pitch or swing, and **Z** to go back. Use the arrow keys to aim. Click **Stop** before closing the tab to finish saving.

The default player runs the PowerPC game through Dolphin WebGPU with one local controller and persistent saves. See [browser setup and controls](docs/browser.md) for gamepad mappings and troubleshooting.

### Experimental two-player rollback

Two players can try Exhibition over WebRTC. Each player needs their own verified disc and the same project revision. On each computer, run the following from the repository root.

```sh
python3 tools/build_rollback.py
python3 play.py --rollback
```

Use [manual LAN pairing](docs/browser.md#two-player-rollback) or [run a matchmaker](docs/matchmaking.md) for private room codes and a public queue. No hosted service is included. Both players use a temporary memory card. The game predicts up to eight fields and plays audio once the corresponding inputs are confirmed. Rewinds can slow play. See [tests and limits](docs/input-and-replay.md#browser-rollback).

## Dependencies

Install Git, [Python 3](https://www.python.org/downloads/) and [Ninja](https://ninja-build.org/). The first build downloads the pinned toolchain. Browser play also downloads the emulator runtime.

- **macOS** — Install Ninja with `brew install ninja`. Apple Silicon Macs need Rosetta 2 to run the Intel build of WiBo.
- **Windows** — Put Git, Python and Ninja on your PATH. Use `python` in place of `python3` if needed.
- **Linux** — Install Ninja from your package manager. The build uses WiBo on supported architectures and falls back to Wine elsewhere.

## Build and verify

The main executable and all three REL modules rebuild byte for byte. All **6,472 PowerPC functions** and **7,508,482 data bytes** match, and all **462 units** link from source. The data count includes zero-initialized storage and the [MusyX DSP program](src/Musyx/dsp_slave.s).

With a full image, run `python3 play.py --prepare-only` to prepare the browser version without opening a tab. Run `python3 tools/verify.py` to check the four binary hashes, all linked objects and the exact code and data counts.

For a build without a full image, use [Dolphin’s extraction feature](assets/dolphin-extract.png) to put `sys/main.dol` and `files/aaaa.dat` under `orig/GYQE01/`. Then run the following commands.

```sh
python3 decompress.py
python3 configure.py --version GYQE01
ninja
python3 tools/verify.py
```

See [contributing](CONTRIBUTING.md) for tests and [the build layout](docs/splits.md) for how the sources map to the executable and modules.

This project continues [roeming/mssb-dtk](https://github.com/roeming/mssb-dtk) and preserves its history, contributions and [CC0 license](LICENSE).
