# Progress: state-machines

Find the state machines that our own code holds without saying so (the page, its worker, the phone link, `verify.py`),
write down their states and transitions, and check a TLA+ model of each with TLC to find faults. KingSong's firmware is
not part of this: only the simulator and the tools.

## Plan
1. Read the code and list the machines. **Done.**
2. A TLA+ model of each in `tla/`, checked with TLC (`tools/tla_check.py`). **Done:** seven models.
3. Show each fault that TLC finds in the real code. **Done** for faults 1 to 5; 6 and 7 (`verify.py`) are read only.
4. Write the map and the findings in `docs/state-machines.md`; add the tool to `docs/tools.md` and `docs/sources.md`. **Done.**

No fault is repaired here: the owner decides which to repair. Each model already holds its repair (`Fix = TRUE`), and
TLC finds no fault with it.

## State (2026-12-27 00:15)
Being done now: nothing. The work is finished unless the owner wants the repairs. Verify was stopped at the owner's word.

## Found
Seven faults in our own code, in [docs/state-machines.md](docs/state-machines.md): the ride's loop is not started
again after "The chip stopped"; a race in changing the rider; keys that stay down when the window loses the keyboard;
a false "The wheel did not take this" in App settings; the ride started with the program chosen first of two; a pass of
`verify.py` remembered for bytes it did not check; three gaps in main's place ahead of the queue for the lock.
Two more by reading only (the music-light box; `waiting` after a failed `begin()`).

## Next, if wanted
- Repair faults 1 to 6: take the `todo` mark off the two tests in `sim/web/test/found.test.js`, write tests for the
  page's faults (they need the page's logic out of `app.js`, as `remote.js` and `keys.js` already are), and change the
  verdicts in `tools/tla_check.py` (`MODELS`) and the table in the page.
- Models of the machines that were only read: the phone link, the line's queue, kept chips, pop-out windows.

## Not checked
- **`sim/web/test/stand.test.js` failed** in the one run through `verify.py` (11.2 minutes, the computer busy at its start):
  at least its last test, '"Stand it up" pressed while the wheel is up', ran into its 180 s limit. Not looked into, as the
  owner said to skip verify: it may be the load, the test as it is on main, or this branch's change to `test/host.js`
  (which should do nothing without `breakable`). Run it on main and here before a merge. In the same run "TLA+ models",
  "3D view, swap" and "3D view, found" passed.
- Faults 6 and 7 in a real run of `verify.py`; fault 3 with real key presses; the music-light box.
- `verify.py --changed` was not run: by the loosened rules that is for whoever merges.

## Where things are
- `tla/*.tla`: Ride, Hold, Swap, Keys, Remote, Choices, VerifyLock. `tools/tla_check.py` runs them; `verify.py` has it as "TLA+ models".
- TLC: `.tools/tla/tla2tools.jar` (1.7.4), in the main folder's `.tools`, which this worktree links to. Not in git.
- `sim/web/test/found.test.js`: faults 1 and 4 as `todo` tests, and that 2.55 does not ride off without its rider.
  `sim/web/test/host.js` can stop the chip for a test (`{ breakable: true }`), `riding.js` passes that on.
- Seen in Chrome on 2026-12-26 with `python3 tools/serve.py 8237` from this worktree: faults 2, 3 and 5.
- Run on 2026-12-26: `python3 tools/tla_check.py` (43 of 43 as expected), `node --test sim/web/test/found.test.js`
  (2 pass, 2 todo), `tools/verify_tests.py` (41 pass).
