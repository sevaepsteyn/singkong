# Progress: found-fixes

**Goal:** repair the faults that the TLA+ models found in our own code (branch `state-machines`, [docs/state-machines.md](docs/state-machines.md)).
Test first for each. Worktree `worktrees/found-fixes`, made from main at `43da415` on 2026-12-27.

## Being done now (2026-12-27 01:34)
Nothing: ready to merge.

## Done
- `state-machines` merged.
- Repaired, each with a test that failed first: 1 (worker.js, corner.js), 2 and 5 (newest.js, app.js, worker.js), 4 (remote.js),
  7 (verify_lib.py), the music light box (microphone.js, app.js). 3 and 6 were repaired on main already.
- The models describe the code as it is; `Old = TRUE` is the code before the repairs. `tla_check.py`: 44 of 44.

- The page tried in Chrome: faults 2, 5 and the music light.
- Main merged in (at `66dc437`), `verify.py --changed` run once: 147 of 148 passed. "Bluetooth, live", which runs in real
  time, failed with a load of over 100, and passed alone afterwards. It reads nothing that this branch changed.

## Open
- The music-light box does not follow the setting when the App settings panel or a phone changes it.
- Not tried: two real runs of `verify.py` at once with the new lock; the Reset button after a stopped chip, in a browser.
