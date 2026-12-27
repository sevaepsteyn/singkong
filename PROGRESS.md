# Progress: suspension

**Now (2026-12-27, 01:35):** the dirt road ridden with the page's rider (`POISE`) and the knees. Our model's fault found and mended in `sim/engine/dirt.js`: in the air the
motor turned the stiff rider with the shell, and raced the wheel. Sizes stay: 58 cm is still the first that is too big. Next: merge main, `verify.py --changed`.

## Done
- `sim/engine/track.js` (the shape), `sim/engine/dirt.js` (slopes, flight, landing), `sim/web/dirtroad.js` (mounds and signs),
  `sim/web/obstacle.js` (rows of the Suspension panel).
- Small hooks in `sim/engine/wheel.js`, `sim/engine/suspension.js`, `sim/web/worker.js`, `scene.js`, `app.js`, `index.html`, `screen.js`.
- Written up in `docs/simulator.md`, "The dirt road", with the figures behind the sizes: 10 to 70 cm, too big at 58 cm.
- Seen in Chrome with the knees: 10 to 46 cm ridden, thrown off at 58 cm, "Stand it up" works afterwards.
- `sim/engine/knees.js`, `sim/web/crouch.js`: the knees in the ride and in the picture.

## Checked
- `dirt` and `dirtride` pass. The rest: see the last `verify.py --changed` line here.

## Open
- Not tried: other versions than 2.55 and other riders on the dirt road.
- Whoever merges: `worker.js` steps the suspension only for what is left of the 20 ms after `dirt.time`; `wheel.terrain = dirt` is set where the wheel is made.

## Stage 2 of the suspension
Not part of this job: the tyre as a spring, bumpers and friction wait for the owner's answers. See `docs/suspension-plan.md`.
