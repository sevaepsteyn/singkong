# Progress: suspension

**Now (2026-12-27, 00:20):** on top of the dirt road: the kerb question answered, the rider's knees, and being thrown off by a landing that is too hard. The series is
10 to 70 cm now. Built and written up; one test hangs, on main too: see Checked. Main was merged in at `6863c1f`.

## Done
- `sim/engine/track.js` (the shape), `sim/engine/dirt.js` (slopes, flight, landing), `sim/web/dirtroad.js` (mounds and signs),
  `sim/web/obstacle.js` (rows of the Suspension panel).
- Small hooks in `sim/engine/wheel.js`, `sim/engine/suspension.js`, `sim/web/worker.js`, `scene.js`, `app.js`, `index.html`, `screen.js`.
- Written up in `docs/simulator.md`, "The dirt road", with the figures behind the sizes: 10 to 70 cm, too big at 58 cm.
- Seen in Chrome with the knees: 10 to 46 cm ridden, thrown off at 58 cm, "Stand it up" works afterwards.
- `sim/engine/knees.js`, `sim/web/crouch.js`: the knees in the ride and in the picture.

## Checked
- Pass with the knees: `dirt`, `dirtride`, `wheel`, `suspension`, `linkage` in `sim/engine/test/`; `scene`, `view`, `model`, `obstacle` in `sim/web/test/`;
  the documentation links. `node sim/bench.mjs 255 20` ends as before (3.909044 km/h). `sideways`, `rider`, `park` were run before the knees only.
- **`sim/web/test/worker.test.js`: its first ride hangs until its time limit; the second passes.** Main (`d84e48b`) stops at the same place, seen by sending the same
  messages to main's worker. The test counts on "Stand it up" to stop a rolling wheel, and the page leaves a riding wheel alone (`3e158a8`). So the lift switch
  never parks it. Not mended here; what the ride checks after that point (charger, closing the panel, the softer spring) was not run with the knees.
- No `verify.py` for now, by the owner's order.

## Open
- Whoever merges `3d-models` (its `poise`): try the dirt road again. A rider who keeps their weight over a point ahead of the vertical, tried in a script with the stiff rider, tipped much more on a 12 cm bump.
- Not tried: other versions than 2.55 and other riders on the dirt road.
- Whoever merges: `worker.js` steps the suspension only for what is left of the 20 ms after `dirt.time`; `wheel.terrain = dirt` is set where the wheel is made.

## Stage 2 of the suspension
Not part of this job: the tyre as a spring, bumpers and friction wait for the owner's answers. See `docs/suspension-plan.md`.
