# Progress: architecture, changing the rider without a new ride

**Goal** (the owner, 2026-12-26): a rider chosen in the Rider panel is on the wheel at once, with no new ride and no restart of the
program, while the wheel goes slower than 4 km/h; faster, the choice is refused in words. Brought up to main at `a8ef7b8`.

## Now (2026-12-26, late evening)
Being built: a test in Node first (`sim/web/test/swap.test.js`), then `swap()` in `worker.js` in one place, then the panel.

## Stay out of
The lean and the parking (`keys.js`, `mount`, `handle`, `stand` in `worker.js`, `engine/wheel.js`): branch `3d-models` is changing them.
