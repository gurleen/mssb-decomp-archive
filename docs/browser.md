# Play locally in a browser

[play.py](../play.py) rebuilds the USA Rev 0 game (`GYQE01`) and runs the PowerPC code in [Dolphin WebGPU](https://github.com/alishobeiri/gamecube-webgpu/tree/833644c0581bdfa31dde738074c3b977d511468f). The player supports one local controller. A native browser port and online rollback multiplayer are still future work.

## First launch

1. Install Git, Python 3, Ninja and the [platform build prerequisites](../README.md#dependencies). Use Chrome or Edge with hardware acceleration and WebGPU. The first build downloads tools and the pinned emulator runtime.
2. Put one full, unmodified USA Rev 0 image (`.iso`, `.gcm` or `.rvz`) in `orig/GYQE01/`. Allow about 3 GB for the cached ISO and temporary copy, plus tools and build outputs.
3. Run `python3 play.py` from the repository root. For an image elsewhere, use `python3 play.py --disc "/path/to/game.rvz"`.
4. Click **Play ball**. Press **Enter** for Start and **X** to confirm. Keep the terminal running.

Use `--no-open` to print the link without opening a tab, `--port 18788` to change the default port of 18787, or `--prepare-only` to build, verify and fetch the runtime without starting the server.

## Controls and saves

Click the game screen to focus it. Press a button on a connected gamepad so the browser can detect it. The keyboard and the first controller with a standard browser mapping both feed player one.

| GameCube control | Keyboard | Standard gamepad |
| --- | --- | --- |
| Main stick | Arrow keys, hold Shift for half tilt | Left stick |
| A, swing, pitch or confirm | X | Bottom face button |
| B, bunt or back | Z | Right face button |
| Start or pause | Enter | Start or Options |
| X and Y | S and A | Left and top face buttons |
| Z | D | Either bumper |
| L and R | Q and W | Left and right triggers |
| D-pad, up / left / down / right | T / F / G / H | D-pad |
| C-stick, up / left / down / right | I / J / K / L | Right stick |

Save in the game, then click **Stop** and wait for **Ready to play** before closing the tab. Press Ctrl+C in the terminal to stop the server. The virtual memory card lives in the browser's IndexedDB. Return with the same browser profile and port. Clearing site data or ending a private browsing session can erase saves. Only one tab at a time can use that card.

## Build and cache

The launcher copies ISO and GCM images or converts RVZ with DTK. It verifies the full 1,459,978,240-byte image against SHA-1 `f6debe1b3be4ddff875fdfee5eba34b666aeeaee`. Extracted build files alone lack the disc assets needed for play.

Under `orig/GYQE01/`, the launcher extracts or verifies `sys/main.dol`, `files/aaaa.dat` and all three RELs in `files/`. It configures a fresh checkout, runs Ninja, checks the [four build hashes](../config/GYQE01/build.sha1), repacks the modules and verifies the finished disc on every launch. The cache holds the runtime in `build/browser/engine/` and a verified ISO at `build/browser/GYQE01.iso`. Creating that ISO requires a filesystem with hard links.

The server binds to `127.0.0.1`. The key after `#` in the launch URL grants local disc access and changes on restart. Keep the URL and launcher logs private. Keep game files and test evidence out of version control.

## Troubleshooting

- **Disc or extracted file mismatch** — Check the release and dump. Move conflicting files aside after backing them up. The launcher preserves existing originals and refuses to replace an unrelated cached ISO.
- **Build hash mismatch** — Restore a matching checkout, then run `python3 configure.py --version GYQE01` and `ninja` from the repository root.
- **Disc access denied** — Open the complete link from the current launch, including its key. Keep the printed host and port. Opening the HTML file directly also bypasses the required isolation headers.
- **No video** — Check WebGPU and hardware acceleration, restart the browser and try again. The browser loads the full disc and needs memory for the emulator and graphics.

## Repeatable checks

Run these from the repository root with Python and Node.js. They work without a disc. Python also verifies the archive when a local build is available.

```sh
python3 -m unittest discover -s tests
node --test tests/browser/controls.mjs tests/browser/player.mjs
node tests/browser/exhibition.mjs --self-test
```

The live Exhibition test needs a full disc, installed Chrome, Node.js 20 or later and `playwright-core`. To reproduce the local setup, use Node.js 24.14.1 and run these commands in a shell.

```sh
mkdir -p build/browser
npm install --prefix build/browser --no-save --no-package-lock playwright-core@1.66.1
(umask 077 && python3 play.py --no-open --port 0 > build/browser/match-player.log 2>&1)
```

If the image is outside `orig/GYQE01/`, add `--disc` and its path before the redirection. Once the log contains the launch URL, run the test in another terminal.

```sh
node tests/browser/exhibition.mjs --server-log build/browser/match-player.log
```

Add `--headed` to watch. The test uses keyboard input in a disposable Chrome profile. It checks an Exhibition at-bat, an A press and release, a pitch in flight and at least 45 game frames of progress. It writes `pitch.png` and `evidence.json` under `build/browser/exhibition-*/`, then stops the game and waits for the card to close.
