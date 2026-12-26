# Progress: web-performance

**Goal:** small, safe gains in the speed of the simulator's browser page, `sim/web/`, without touching the engine
(`sim/engine/`, which the branch `sim-performance` works on) and without changing how the page looks or behaves.

**State:** done, not merged, not pushed. `tools/verify.py` was not run on this branch (the task said not to).
`node --test sim/web/test/` passes: 32 tests.

## Done
What changed, how it was measured and what was not measured: "Work the page saves" in
[docs/simulator.md](docs/simulator.md#recordings-and-the-3d-view).

- `sim/web/worker.js`, `sim/web/pace.js`: a state for every step; no 4 ms timer wait between turns when behind; sleeps
  until the next step is due when in step with the clock.
- `sim/web/scene.js`: a repeated shape, colour or glow is not sent to WebGL again (1532 → 598 calls a picture).
- `sim/web/app.js`: panel cells, the Display panel's dots and strips, and the rider's lean are written or sent only on a change.
- `sim/web/style.css`: no second blur for buttons inside panels (24 → 14 blurred pieces).
- Tests: `sim/web/test/pace.test.js`, `sim/web/test/scene.test.js`.

## Open, not checked
- The old and new worker loops were not compared in a browser, in front, on a quiet computer. Expected gain when the
  ride is behind: about 5 % in speed, and a picture that moves three times as often.
- Not tried in Firefox or Safari. `pace.js` relies on a message channel's messages taking their turn with the page's
  messages to the worker; in Chrome a lean from the keys did get through while the ride was behind.
- Ideas left alone because they change the look or are larger: a lower sharpness for the 3D canvas, a cap on pictures
  a second, the panels' own blur, the charts drawn once and kept.
- Merging: the branch was rebased onto main at 17f826d on 2026-12-26 (one clash, in the imports of `sim/web/app.js`).
  `PROGRESS.md` clashes with main's by design: keep main's when merging.

## Where things are
- Run the tests: `node --test sim/web/test/`
- The measuring scripts were throw-away and are not kept; the numbers are in `docs/simulator.md`.
