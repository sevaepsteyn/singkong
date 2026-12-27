# Progress: 3d-models, riding with the keys

**Goal.** The owner tried the page: two taps forward speed the wheel up, then it slows, the pedals tilt, Space does not quite
bring it upright. Find the fault, fix it, and ride, park, and ride again in Chrome until it all works. Keep the lean remembered
after the key is let go (the owner likes it).

## Being done now (2026-12-26 22:50)
Main merged in. Reproducing the fault in Node through the page's worker, before any change.
Suspected: in `sim/engine/wheel.js` the rider's lean is counted from the shell, so tilting pedals drag the rider's weight with them.

## Next
1. A failing test of what a rider at the keyboard can count on (`sim/web/test/riding.test.js`).
2. The fix, tried on several versions; `node sim/bench.mjs 255 20` must end as before.
3. A ride in Chrome; help text, `docs/simulator.md`.

## Checks
Only the tests of the touched files, one at a time, by the owner's word; no `--changed`, no full run.

## Not checked, open
Nothing was tested on a wheel.
