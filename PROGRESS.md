# Progress: suspension

**Now (2026-12-27, 01:35):** the owner, on main's page: "the rider always crashes on jumps now". Riding as the page does, with a lean from the keys that is kept, at 10 to 30 km/h, over the
10 and 22 cm jumps and bumps, to find what throws the rider or drops the wheel. Then a failing test in the worker, and the mend. Main is merged in at `a6a1a58`.

## Done
- `sim/engine/track.js` (the shape), `sim/engine/dirt.js` (slopes, flight, landing), `sim/web/dirtroad.js` (mounds and signs),
  `sim/web/obstacle.js` (rows of the Suspension panel).
- Small hooks in `sim/engine/wheel.js`, `sim/engine/suspension.js`, `sim/web/worker.js`, `scene.js`, `app.js`, `index.html`, `screen.js`.
- Written up in `docs/simulator.md`, "The dirt road", with the figures behind the sizes: 10 to 70 cm, too big at 58 cm.
- Seen in Chrome with the knees: 10 to 46 cm ridden, thrown off at 58 cm, "Stand it up" works afterwards.
- `sim/engine/knees.js`, `sim/web/crouch.js`: the knees in the ride and in the picture.

## Checked
- `verify.py --changed` with main (`f4207db`) merged in: 22 of 23 passed. 3D view `riding` ran into its 45 s limit at a load of 64, and passed when run again by its name.
- Not looked at in Chrome since the weightless feet.

## Open
- Not tried: other versions than 2.55 and other riders on the dirt road.
- Whoever merges: `worker.js` steps the suspension only for what is left of the 20 ms after `dirt.time`; `wheel.terrain = dirt` is set where the wheel is made.

## Stage 2 of the suspension
Not part of this job: the tyre as a spring, bumpers and friction wait for the owner's answers. See `docs/suspension-plan.md`.
