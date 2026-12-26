# Progress: verify-speed

Branch `verify-speed`, worktree `worktrees/verify-speed`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Make `tools/verify.py` cheaper to run: only the checks a change calls for, no repeat of a check whose files are the same,
a limit on the processors it keeps busy, and never two full runs on the computer at once.

## Being done now (26 December 2026, 13:55)
- Timing each JavaScript test file on its own, one at a time, to see where the time goes. No full run is in progress.
- Writing the pages: `AGENTS.md`, `docs/tools.md`.

## Done
- Timed each Python check on its own (CPU time, wall time, load). The table will be in `docs/tools.md`.
- `tools/verify_lib.py`, written test-first, with `tools/verify_tests.py` (36 tests pass): which files a check reads,
  which checks a change calls for, the key for re-using a pass, the limit on processes, the lock.
- `tools/verify.py`: `--changed`, names, `--list`, `--full`, `--jobs`, `--no-cache`, `--no-wait`; one check for each
  JavaScript test file; times at the end, slowest first; a lock file in the shared git folder for heavy runs.
- `sim/engine/test/versions.js`: the number of worker threads follows the `KS_JOBS` setting that `verify.py` gives.

## Next
- Try the lock with two real runs, and `--changed` on this branch.
- The pages, then commit.

## Open, or not checked
- **The full run of the new `verify.py` is still owed.** The owner has asked that nobody starts a full run for now.
  So far only single checks and single test files were run with it.
- Passes are remembered in `.verify-cache/` in each worktree, so a new worktree starts with none. Sharing them between
  worktrees is possible (`KS_VERIFY_CACHE`); whether that should be the default is a question for the owner.

## Where things are
- Run the tests of the choosing: `.venv/bin/python tools/verify_tests.py`
- List the checks: `.venv/bin/python tools/verify.py --list`
- Last `verify.py` result: single checks only (quick checks, `Display model`): passed.
