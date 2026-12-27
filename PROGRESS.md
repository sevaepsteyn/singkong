# Progress: suspension

**Now (2026-12-26):** a dirt road beside the paved one, with bumps and jumps that grow until they are too big.
The owner's words: "also add a parallel dirt road with bumps and jumps of increasing size, until it's too big and then
repeat in this pattern". Main was merged in at `a8ef7b8` first.

## Plan
1. `sim/engine/track.js`: the shape of the dirt road and its series. `sim/engine/dirt.js`: riding on it, leaving the ground, landing.
2. Small hooks in `sim/engine/wheel.js`, `suspension.js` and `sim/web/worker.js` (other branches are changing the worker, `keys.js` and `app.js`).
3. Tests against sums worked by hand; runs of 2.55 to find the size that is too big.
4. The drawing with signs, the readings in the Suspension panel, the help text, docs.
5. A look in Chrome.

## Done
Nothing yet.

## Being done
Steps 1 and 2.

## Stage 2 of the suspension
Not part of this job: the tyre as a spring, bumpers and friction wait for the owner's answers. See `docs/suspension-plan.md`.
