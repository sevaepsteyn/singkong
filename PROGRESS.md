# Progress: suspension

**Now (2026-12-27, 04:05):** left of the paved road, a strip of level grass (to 12 m), then hills with moguls, real ground (the owner's words: "to the left of the road is a bit of grass and then it goes into hills and moguls").
- Done: `sim/engine/hills.js` (the shape, the grass's hold), `track.js`, `sim/web/land.js` and `scene.js` (one more sheet), tests `hills.test.js`, `land.test.js`.
- Being done: a look in Chrome, day and night.
- Next: docs ("The hills" in `docs/simulator.md`), the page's help line, `verify.py --changed`, report.

The soft patches are ready to merge at 7a7493b (coordinator told).

The desert and the grass are merged into main (bc29682).

## Done
- `sim/engine/track.js` (the shape), `sim/engine/dirt.js` (slopes, flight, landing), `sim/web/dirtroad.js` (mounds and signs),
  `sim/web/obstacle.js` (rows of the Suspension panel).
- Small hooks in `sim/engine/wheel.js`, `sim/engine/suspension.js`, `sim/web/worker.js`, `scene.js`, `app.js`, `index.html`, `screen.js`.
- Written up in `docs/simulator.md`, "The dirt road", with the figures behind the sizes: 10 to 70 cm, too big at 58 cm.
- Seen in Chrome with the knees: 10 to 46 cm ridden, thrown off at 58 cm, "Stand it up" works afterwards.
- `sim/engine/knees.js`, `sim/web/crouch.js`: the knees in the ride and in the picture.

## Checked
- The soft patches: `verify.py --changed` with main (`bb0dd28`) merged in: all 64 checks passed.
- The desert and the grass: `verify.py --changed` with main (`7d21802`) merged in: all 34 checks passed.
- `verify.py --changed` with main (`bb5b94e`) merged in: all 27 checks passed.
- In Chrome, before that merge: a kept lean of three taps, 10 to 34 cm at 22 to 28 km/h ridden over, thrown off at 46 cm.

## Open
- Not tried: other versions than 2.55 and other riders on the dirt road.
- Whoever merges: `worker.js` steps the suspension only for what is left of the 20 ms after `dirt.time`; `wheel.terrain = dirt` is set where the wheel is made.

## Stage 2 of the suspension
Not part of this job: the tyre as a spring, bumpers and friction wait for the owner's answers. See `docs/suspension-plan.md`.
