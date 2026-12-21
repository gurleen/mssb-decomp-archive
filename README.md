# Mario Superstar Baseball

This repository rebuilds the USA Rev 0 game (`GYQE01`) from source. The main executable and all three REL modules match byte for byte. All **6,472 PowerPC functions** and **7,508,482 data bytes** match, and all **462 units** link from source. The data count includes zero-initialized storage and the [MusyX DSP program](src/Musyx/dsp_slave.s).

You need your own disc image or extracted original files. The browser player and multiplayer tools are maintained separately.

## Dependencies

Install Git, [Python 3](https://www.python.org/downloads/) and [Ninja](https://ninja-build.org/). The first build downloads the pinned toolchain.

- **macOS** — Install Ninja with `brew install ninja`. Apple Silicon Macs need Rosetta 2 to run the Intel build of WiBo.
- **Windows** — Put Git, Python and Ninja on your PATH. Use `python` in place of `python3` if needed.
- **Linux** — Install Ninja from your package manager. The build uses WiBo on supported architectures and falls back to Wine elsewhere.

## Build and verify

### From a full disc

Put one unmodified USA Rev 0 image (`.rvz`, `.iso` or `.gcm`) in `orig/GYQE01/` and run these commands from the repository root.

```sh
python3 build_disc.py
python3 tools/verify.py
```

To use an image elsewhere, run `python3 build_disc.py --disc "/path/to/game.rvz"`. The [builder](build_disc.py) checks the disc, extracts the required inputs, compiles the game and repacks the modules. It verifies the full image before publishing `build/GYQE01/GYQE01.iso` and leaves the original untouched. Allow about 3 GB of working space on a filesystem that supports hard links, plus space for the toolchain and build outputs.

### From extracted files

Use [Dolphin’s extraction feature](assets/dolphin-extract.png) to put `sys/main.dol` and `files/aaaa.dat` under `orig/GYQE01/`. Then run the following commands.

```sh
python3 decompress.py
python3 configure.py --version GYQE01
ninja
python3 tools/verify.py
```

Both workflows use [the verifier](tools/verify.py) to check the four binary hashes, all linked objects and exact code and data coverage. See [contributing](CONTRIBUTING.md) for tests and [the build layout](docs/splits.md) for how the sources map to the executable and modules.

This project continues [roeming/mssb-dtk](https://github.com/roeming/mssb-dtk) and preserves its history, contributions and [CC0 license](LICENSE).
