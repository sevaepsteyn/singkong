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
- Faults 6 and 7 in a real run of `verify.py`; fault 3 with real key presses; the music-light box.

## Last check (2026-12-27)
- Main merged in (`58ad28b`), then `verify.py --changed`: all 144 checks passed (19 run, 125 remembered), 2.5 minutes.
  "3D view, stand" passed in 67 s, so its earlier failure at the 180 s limit was the load on the computer.
- The faults and where everything is were handed to the Orchestrator session to repair, at the owner's word.
