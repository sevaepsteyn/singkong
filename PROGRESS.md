# Progress: state-machines

Find the state machines that our own code holds without saying so (the page, its worker, the phone link, `verify.py`),
write down their states and transitions, and check a TLA+ model of each with TLC to find faults. KingSong's firmware is
not part of this: only the simulator and the tools.

## Plan
1. Read the code and list the machines. **Done.**
2. A TLA+ model of each in `tla/`, checked with TLC (`tools/tla_check.py`).
3. Show each fault that TLC finds in the real code, with a test that fails for it.
4. Write the map and the findings in `docs/state-machines.md`; add the tool to `docs/tools.md` and `docs/sources.md`.

No fault is fixed here: the owner decides which to fix.

## State (2026-12-26 23:25)
Being done now: step 2, the models. TLC (tla2tools 1.7.4) is in `.tools/tla/`, run with the Java in `.tools/`.

Suspected from reading, not yet checked by a model or a test:
- worker: after "The chip stopped", "Stand it up" restarts the chip but the ride's loop has ended.
- page: two rider changes on their way, the first refused and the second taken, leave the list on the wrong rider.
- page: a key still down when the main window loses the keyboard is never let go (pop-out windows handle this).
- App settings: a setting sent with the value the wheel already has is called refused.
- page: two choices of a program made quickly can start the ride with the older one.
- `verify.py`: a pass is remembered under the hash taken before the wait for the lock; main's place ahead of the queue has a gap.

## Where things are
Nothing committed yet but this file.
