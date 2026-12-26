# Progress: second-opinion

## Goal
A second opinion on the simulator's interrupt rules, from other people's emulators, and notes on Unicorn's fault with hooks.

## Where it stands
This work was done by another session in the main folder and left there uncommitted. It was moved here on 2026-12-26, as it
was, so that main holds only committed work. Nobody finished or reviewed it after the move.

- **Done:** eleven small programs run on rp2040js 1.4.3 and saved (`sim/rp2040js_reference.mjs`, `sim/engine/test/rp2040js.json`);
  `sim/engine/test/rp2040js.test.js` runs them on our machine and passed here on 2026-12-26. Docs: the section "A second opinion on
  the interrupt rules" and "Other emulators" in `docs/simulator.md`, sources [33] to [38], a row in `docs/tools.md`, a new test in
  `sim/tests/test_probe.py`, and a paragraph on beeps in `docs/controller/tilt-back.md`.
- **Not checked:** `tools/verify.py` was not run on this branch. `sim/tests/test_probe.py` was not run after the move.
- **Open:** two gaps in our machine that this work found and did not fix: a part that still holds its interrupt line up is
  not asked again, and a supervisor call while interrupts are masked runs its handler.

## Next
Run `tools/verify.py`, read the docs once more, and merge into main if it passes.
