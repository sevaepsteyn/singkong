# Progress: verify-speed

Branch `verify-speed`, worktree `worktrees/verify-speed`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Make `tools/verify.py` cheaper to run: only the checks a change calls for, no repeat of a check whose files are the same,
a limit on the processors it keeps busy, and never two full runs on the computer at once.

## Being done now (26 December 2026, 14:21)
- The second and last full run, with `--no-cache --jobs 8`, of the final script. It also fills the shared list of passes.

## Done
- Timed each Python check on its own (CPU time, wall time, load). The table will be in `docs/tools.md`.
- `tools/verify_lib.py`, written test-first, with `tools/verify_tests.py` (36 tests pass): which files a check reads,
  which checks a change calls for, the key for re-using a pass, the limit on processes, the lock.
- `tools/verify.py`: `--changed`, names, `--list`, `--full`, `--jobs`, `--no-cache`, `--no-wait`; one check for each
  JavaScript test file; times at the end, slowest first; a lock file in the shared git folder for heavy runs.
- The lock tried with two real runs: the second waited and named the first; `--no-wait` stopped with exit code 2.
- Pages: the rule in `AGENTS.md`, and "Checking" in `docs/tools.md` with the table of where the time goes.
- Main merged in (to `8598f63`).
- `sim/engine/test/versions.js`: the number of worker threads follows the `KS_JOBS` setting that `verify.py` gives.

- **First full run of the new script, cache off, default 5 of 10 processors: all 64 checks passed in 19.6 minutes**
  (13:57 to 14:17, load 11 to 15, commit `1c1182b`). The old script took about 8 minutes with some 30 threads busy.
  The same run again took 1 second, as every pass was remembered.
- After that run: passes are shared between worktrees (in git's own folder), one file for each check; a change to `verify.py`
  outside a check's own functions no longer starts every check again. `.gitignore` is left as it is on main.

## Next
- Put the full run's times in `docs/tools.md` and here, then report.

## Open, or not checked
- When this branch meets the move of the app's folder: set `APP` near the top of `verify.py` to the new folder.
- Questions for the owner are in the report: the default number of processors, and whether a merge needs `--no-cache`.

## Where things are
- Run the tests of the choosing: `.venv/bin/python tools/verify_tests.py`
- List the checks: `.venv/bin/python tools/verify.py --list`
- Last `verify.py` result: single checks only (quick checks, `Display model`): passed.
