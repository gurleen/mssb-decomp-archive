# Play locally in a browser

[play.py](../play.py) rebuilds the USA Rev 0 game (`GYQE01`) and runs the PowerPC code in [Dolphin WebGPU](https://github.com/alishobeiri/gamecube-webgpu/tree/833644c0581bdfa31dde738074c3b977d511468f). The default player supports one local controller. An optional developer build adds two-player rollback over WebRTC.

## First launch

1. Install Git, Python 3, Ninja and the [platform build prerequisites](../README.md#dependencies). Use Chrome or Edge with hardware acceleration and WebGPU. The first build downloads tools and the pinned emulator runtime.
2. Put one full, unmodified USA Rev 0 image (`.iso`, `.gcm` or `.rvz`) in `orig/GYQE01/`. Allow about 3 GB for the cached ISO and temporary copy, plus tools and build outputs.
3. Run `python3 play.py` from the repository root. For an image elsewhere, use `python3 play.py --disc "/path/to/game.rvz"`.
4. Click **Play ball**. Press **Enter** for Start and **X** to confirm. Keep the terminal running.

Use `--no-open` to print the link without opening a tab, `--port 18788` to change the default port of 18787, or `--prepare-only` to build, verify and fetch the runtime without starting the server.

## Two-player rollback

Both players need the same project revision and the prerequisites above, including a local copy of the disc. The runtime builder targets macOS and Linux with Bash, Make, Git and Python with venv and pip. The first run downloads the pinned source, Emscripten 7.0.1 and CMake 3.31.10 under `build/rollback/`. Allow several GB of extra disk space and time for a C++ build. Use `--jobs 4` on the build command to reduce parallel work.

```sh
python3 tools/build_rollback.py
python3 play.py --rollback
```

Reuse the build for later sessions. Rebuild if the runtime patches change. If the builder finds unexpected edits in the old checkout, move `build/rollback/engine/` aside before rebuilding. The normal launcher and `Play.command` still use the single-player runtime.

### Pair over a trusted LAN

1. Player one chooses **Host** and sends the offer code privately to player two.
2. Player two chooses **Join**, pastes the offer and clicks **Create answer**. Send the resulting answer code back to player one.
3. Player one pastes the answer and clicks **Connect**. Once connected, both players click **Play ball**. Leave both pages visible and the local launchers running.
4. Player one uses **Enter** for Start and **X** to confirm prompts and choose **Exhibition Game**. At player entry, both players press **X** to join and choose their teams. Each keyboard or local standard gamepad controls its assigned port.
5. **Stop** ends the session for both players. Reload and pair again after a disconnect or a state mismatch.

Only exchange pairing codes with someone you trust. They can disclose network addresses. Never send the launcher URL or its private key. Each browser loads the disc from its own loopback server. The data channel exchanges readiness, controller inputs and state checksums. Manual pairing uses direct local connections. Networks that block peer traffic can prevent pairing.

### Pair with a matchmaker

Use the [self-hosted service](matchmaking.md) to create a private room or find another player in a public queue. Each launcher needs `--rollback --matchmaker` followed by the same service URL. The service operator can configure STUN and TURN for players on different networks. After pairing, both players click **Play ball** and follow steps 4 and 5 above.

### During the game

The toolbar counts local corrections and shows the most recent verified field. Both players start with a fresh 59-block card that is discarded on disconnect. Single-player saves stay in their original browser storage. Audio follows confirmed inputs. A delayed input can pause the sound or lower the frame rate, especially during replay. If the connection drops, keep the tabs open for up to 30 seconds while WebRTC tries to reconnect. A closed channel or failed state check ends the game. See [verification and limits](input-and-replay.md#browser-rollback).

## Controls and saves

Click the game screen to focus it. Press a button on a connected gamepad so the browser can detect it. The keyboard and the first controller with a standard browser mapping both feed the local player.

| GameCube control                  | Keyboard                             | Standard gamepad          |
| --------------------------------- | ------------------------------------ | ------------------------- |
| Main stick                        | Arrow keys, hold Shift for half tilt | Left stick                |
| A, swing, pitch or confirm        | X                                    | Bottom face button        |
| B, bunt or back                   | Z                                    | Right face button         |
| Start or pause                    | Enter                                | Start or Options          |
| X and Y                           | S and A                              | Left and top face buttons |
| Z                                 | D                                    | Either bumper             |
| L and R                           | Q and W                              | Left and right triggers   |
| D-pad, up / left / down / right   | T / F / G / H                        | D-pad                     |
| C-stick, up / left / down / right | I / J / K / L                        | Right stick               |

In single-player mode, save in the game, then click **Stop** and wait for **Ready to play** before closing the tab. Press Ctrl+C in the terminal to stop the server. The virtual memory card lives in the browser's IndexedDB. Return with the same browser profile and port. Clearing site data or ending a private browsing session can erase saves. Only one tab at a time can use that card.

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

Run these from the repository root with Python, Node.js and a C++20 compiler. They work without a disc. Python also verifies the archive when a local build is available.

```sh
python3 -m unittest discover -s tests
node --test tests/browser/controls.mjs tests/browser/player.mjs tests/browser/rollback.mjs tests/browser/netplay.mjs
node --test tests/browser/checkpoint-store.mjs tests/browser/rollback-audio.mjs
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

Run `node --test tests/browser/peer.mjs` with the same Chrome and Playwright installation for a disc-free pairing check. To exercise the rollback runtime, build it first, start the launcher with the extra flag and run the second command in another terminal.

```sh
(umask 077 && python3 play.py --rollback --no-open --port 0 > build/browser/lan-player.log 2>&1)
node tests/browser/exhibition.mjs --rollback --server-log build/browser/lan-player.log
```

The live test opens two independent Chrome processes, exchanges pairing codes and delays each player's first button transition by 180 ms. During the at-bat it delays another press by 300 ms. It checks the two team assignments, a new rollback on each side, a pitch in both games, matching state after the pitch and non-silent audio at both players. Chrome runs muted during the test. It then disconnects one peer and checks that the other stops.

For a full one-inning game, start a second rollback launcher on another local port and supply both logs. Add the same [matchmaker](matchmaking.md) URL to each launcher to test private room pairing. Without it this test uses manual LAN pairing.

```sh
(umask 077 && python3 play.py --rollback --no-open --port 0 > build/browser/guest-player.log 2>&1)
# Run in another terminal with both launchers still running.
node tests/browser/exhibition.mjs --full-game --server-log build/browser/lan-player.log --guest-server-log build/browser/guest-player.log
```

The script sets one inning on the game options screen, pitches three strikeouts, changes sides and throws inside until the winning run scores. Both emulators must report the same 1–0 walk-off after another state check. Allow up to 15 minutes. The two launchers and both browsers run on one machine.

To test recovery with a configured TURN server, add `--relay` to either two-player test command. It forces both browsers through the relay, checks their selected routes, buffers game traffic and simulates a disconnect. Chrome must negotiate new ICE credentials and resume verified play on the original channel before the test continues.
