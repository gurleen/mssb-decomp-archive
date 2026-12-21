# Contributing

Start with the [build instructions](README.md#build-and-verify). Keep original game files, disc images, game assets, proprietary compilers, credentials and generated output out of Git. Credit upstream work and disclose substantial AI assistance in pull requests.

## Choose the checks for your change

Run the following checks from the repository root. They work without game files.

```sh
python3 -m unittest discover -s tests
python3 tools/check_symbols.py
python3 tools/check_prototypes.py
node --test tests/browser/controls.mjs tests/browser/player.mjs tests/browser/rollback.mjs tests/browser/netplay.mjs
node --test tests/browser/checkpoint-store.mjs tests/browser/rollback-audio.mjs
node tests/browser/exhibition.mjs --self-test
```

- **Game and build changes** — Run `python3 tools/verify.py` on a configured USA Rev 0 checkout. It verifies all four [hashes](config/GYQE01/build.sha1), checks exact coverage in the build report and compares Ninja’s link inputs with the source objects. This also catches a fallback to an extracted object that produces identical bytes.
- **Launcher and browser changes** — Run `python3 play.py --prepare-only` to verify the rebuilt disc. Use the [browser tests](docs/browser.md#repeatable-checks) to exercise the player and a live Exhibition game.
- **Input, simulation and replay changes** — Run the relevant [WebAssembly comparisons against PowerPC](docs/input-and-replay.md#checking-webassembly-against-the-original-game). Preserve input order and check state after replaying corrected inputs.

To run the source checks and verify a configured build before each push, set `git config core.hooksPath tools/hooks`. GitHub’s runners have no game files. Include local results and any untested behavior in your pull request.

## Working with the game

The [section ranges](docs/splits.md) and [symbol tables](docs/symbols.md) control how the build lays out objects. The [common BSS notes](docs/common_bss.md) explain which storage exists to reproduce the original layout. A byte match leaves room to improve names, types and comments.

Keep the default GYQE01 build reproducible. For experimental changes that alter the PowerPC binaries, configure with `python3 configure.py --non-matching`. The browser launcher still requires the verified original layout. Restore the default configuration with `python3 configure.py --version GYQE01`.

## Publishing a build report

For a pull request ready to merge into `main`, run `python3 tools/publish_report.py --dry-run` on the clean final commit. Maintainers can run it again without `--dry-run` to upload the verified JSON to the `reports` release. The filename identifies the Git tree, so ensure the branch includes current `main` first.

On a push to `main`, the [Report workflow](.github/workflows/report.yml) downloads the JSON for that tree and publishes the `GYQE01_report` artifact for decomp.dev. If a report was missing, publishing from the same tree retries the failed workflow.
