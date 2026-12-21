# Contributing to mssb-decomp

This is an independent continuation of roeming's Mario Superstar Baseball decompilation. The upstream repository is https://github.com/roeming/mssb-dtk. Existing work and its CC0 license stay intact. Credit upstream work and other contributors accurately.

AI-assisted contributions are welcome. Disclose substantial AI assistance in the pull request and review the output yourself. Acceptance depends on evidence and source quality, not the tool used to write it.

## Get a working baseline

The initial target is the USA Rev 0 release, `GYQE01`. Supply your own game files; this repository does not distribute them. Use Dolphin's extraction feature and place these files in the ignored local directory:

```text
orig/GYQE01/sys/main.dol
orig/GYQE01/files/aaaa.dat
```

Install Python and Ninja. Follow the upstream README for your operating system and compiler-wrapper requirements. Then, from the repository root:

```bash
python3 decompress.py
python3 configure.py --version GYQE01
ninja
ninja all_source progress build/GYQE01/report.json
```

Do not begin matching work until the untouched baseline builds and passes its configured hash checks. If it fails, record the exact command and error before changing code or tool versions.

Then enable the pre-push checks once per clone: `git config core.hooksPath tools/hooks`. Each push runs `tools/check_symbols.py` and `tools/regress.py`.

## Pick a contribution

Start with one unmatched function in objdiff, preferably a small game-code function with understood inputs and outputs. `docs/backlog.md` lists follow-ups, untouched units and open questions. Avoid racing someone else's claimed work. Until GitHub issues are available, agree on a function and file in chat before starting.

1. Create a branch for the function or a small related group.
2. Inspect its target assembly and existing types. Use related matched functions as references.
3. Write or refine C, then run `python3 tools/match.py <unit> <function>` to rebuild the object and diff it against the target, or inspect it in objdiff. For remaining register-allocation differences, `python3 tools/permute.py <unit> <function>` sets up decomp-permuter. In REL units (`game`, `menus`, `challenge`), list functions from the highest address down, because they build with `-inline deferred` and MWCC generates functions last to first; `python3 tools/reverse_functions.py <file>` converts a file.
4. Require an exact match including relocations before marking it matching. `tools/match.py` reports this as `match`. The 100% in objdiff's progress report is not enough on its own, because the report ignores relocation targets.
5. Run `python3 tools/regress.py`. It builds, checks the hashes and compares every function with the base commit. It flags a lower function score, a lost strict match or a loss of matched or source-linked data coverage.
6. Review names, comments, types and undefined-behavior risks. A matching function does not prove that every guessed name or explanation is correct.

To work on several units at once, give each its own worktree: `python3 tools/worktree.py <branch>` creates and builds one. Claude Code agents follow `.claude/skills/match-functions/SKILL.md`, the same procedure with a time box per function. `/run-batch` (`.claude/skills/run-batch/SKILL.md`) runs several such agents in parallel; `tools/integrate.py` merges each one's branch, and `tools/link_trial.py` links the units that match.

Keep matching work separate from gameplay changes, ports and experiments. Those belong on explicitly non-matching branches. Do not alter compiler flags, target objects, matching thresholds or report denominators just to make a score increase.

### Check the combined source build

After configuring the default GYQE01 build, run `python3 tools/source_diff.py` to check every available source object together. The tool verifies the normal build, then runs the same linker commands against the compiled objects in a separate directory. All 462 units now have source, including the [DSP program](src/Musyx/dsp_slave.s). The trial files and linker diagnostics are in `build/GYQE01/source-link/`. This leaves `configure.py`, the normal outputs and the progress calculation unchanged.

The tool compares bytes at the same file offsets, including relocation tables. A size change can shift thousands of later bytes. Check the size first, then use `tools/match.py` to investigate individual functions. The exit status is 0 for identical outputs, 1 for differences and 2 for a build or verification failure.

Use `python3 tools/source_diff.py --functions` to group differences by function in the verified build and see each function's starting file offset. The report counts REL relocation bytes separately. When the section and import layouts agree, it also shows the first 12 changed relocations per module. A changed site means the instruction or data word receiving the patch moved. A changed target means it points to a different address. The tool accumulates the encoded distances, so a single moved site can account for multiple changed bytes. All offsets use the original layout to identify functions. Any bytes outside those ranges appear on their own line.

## Pull requests

Include the function/object names, what changed, commands you actually ran, object-match evidence, the whole-build result, and any uncertainty. The summary from `tools/regress.py` covers the evidence and the whole-build result. Explain substantial AI assistance briefly. State clearly if validation is blocked. Unverified work can be discussed, but must not be described as a verified match.

Never commit game images, extracted binaries, assets, proprietary compiler binaries, credentials or generated build output. Use human-readable source and honest attribution; assembly wrappers are not new C decompilation progress.

## Continuous integration

The inherited workflow depended on `ghcr.io/roeming/mssb-dtk-build:main`, a private upstream build container. Its original definition is preserved under `.github/upstream/` for reference and is not an active workflow here.

Our automated checks cover Python syntax, configuration, symbols, prototypes, matching notes and whitespace. They also run the Python unit tests and the [offline browser checks](docs/browser.md#repeatable-checks). The runners have no disc image. A passing run cannot verify a game build or a live Exhibition match.

GitHub's runners have no game files, so the progress report decomp.dev reads is built locally. `python3 tools/publish_report.py` builds the checked-out commit, checks its hashes, generates `build/GYQE01/report.json` for the whole target and attaches it to the `reports` release, named after the commit's source tree. On each push to main, `.github/workflows/report.yml` downloads the report for its tree and uploads it as the `GYQE01_report` artifact; it uploads nothing else. Run the script on a pull request's last commit before merging it, since the merge keeps that tree when the branch already contains main. If a Report run on main fails for lack of a report, run the script on main; it re-runs the job. `tools/upload_progress.py` posts to Frogress, a different tracker, and is not part of this route.
