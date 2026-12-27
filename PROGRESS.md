# Progress: suspension

**Now (2026-12-26, 23:40):** the dirt road is built, checked and looked at in Chrome. Nothing in hand; ready to merge.
The owner's words: "also add a parallel dirt road with bumps and jumps of increasing size, until it's too big and then
repeat in this pattern". Main was merged in at `a8ef7b8` first.

## Done
- `sim/engine/track.js` (the shape), `sim/engine/dirt.js` (slopes, flight, landing), `sim/web/dirtroad.js` (mounds and signs),
  `sim/web/obstacle.js` (rows of the Suspension panel).
- Small hooks in `sim/engine/wheel.js`, `sim/engine/suspension.js`, `sim/web/worker.js`, `scene.js`, `app.js`, `index.html`, `screen.js`.
- Written up in `docs/simulator.md`, "The dirt road", with the figures behind the sizes: 6 to 26 cm, too big at 22 cm.
- Seen in Chrome: a whole series at about 15 km/h with 2.55.

## Checked, one file at a time
All pass: `dirt`, `dirtride` (through `verify.py`), `wheel`, `sideways`, `suspension`, `linkage`, `rider` in `sim/engine/test/`; `scene`, `view`,
`model`, `obstacle`, `park`, `worker` in `sim/web/test/`; the documentation links. `node sim/bench.mjs 255 20` ends as before. `--changed` is for whoever merges.

## Open
- For the owner: should a hard landing throw the rider off, and from what on? Should the rider's knees take part of a landing?
- Not tried: other versions than 2.55 and other riders on the dirt road.
- Whoever merges: `worker.js` steps the suspension only for what is left of the 20 ms after `dirt.time`; `wheel.terrain = dirt` is set where the wheel is made.

## Stage 2 of the suspension
Not part of this job: the tyre as a spring, bumpers and friction wait for the owner's answers. See `docs/suspension-plan.md`.
