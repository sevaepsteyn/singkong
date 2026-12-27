# Progress: found-fixes

**Goal:** repair the faults that the TLA+ models found in our own code (branch `state-machines`, [docs/state-machines.md](docs/state-machines.md)).
Test first for each. Worktree `worktrees/found-fixes`, made from main at `43da415` on 2026-12-27.

## Being done now (2026-12-27 01:08)
Merging `state-machines`, then checking each fault against the code as it is now.

## Plan
1. Merge `state-machines`.
2. Faults 1 to 5 (worker.js, app.js, held.js, remote.js), 6 and 7 (verify.py, verify_lib.py), and the Music light box.
3. Models' verdicts in `tools/tla_check.py`, the page `docs/state-machines.md`.
4. Merge main, `verify.py --changed` once.

## Done
Nothing yet.
