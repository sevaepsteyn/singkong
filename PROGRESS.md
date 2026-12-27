# Progress: sim-performance

Branch `sim-performance`, brought up to main at `6d62d4e` (2026-12-26). Where the work stands; findings are in `docs/simulator.md`.

## Goal
1. The page keeps the made chip (its flash after the factory step) in the browser, so that a ride is ready almost at once.
2. Find out why the page's worker is slower in a Chrome window than in Node, and fix what is ours.

## Done (2026-12-26 23:05)
- `sim/web/chips.js` and its test; the worker uses it; a line and a button in the Performance panel. Ready in 0.04 to 0.06 s after the first time.
- The slow tab: Chrome runs a page that is out of sight at background priority. In front it keeps real time.
- A ride no longer races to make up lost time (`Beat` in `sim/web/pace.js`).
- Written up: "In a Chrome window" and "The kept chip" in `docs/simulator.md`.
- Tests run one file at a time, all passed: in `sim/web/test/` chips, pace, park, stand, worker, worker-settings, architecture, choices,
  microphone; in `sim/bluetooth/test/` worker-link. `node sim/bench.mjs 255 20` ends as before.

## Doing
- Nothing: ready to merge. Whoever merges runs `verify.py --changed`.

## Open, not checked
- The owner's own window in front; KingSong's display program in a window; Firefox and Safari.
