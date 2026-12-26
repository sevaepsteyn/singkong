# Progress: architecture

Branch `architecture`, worktree `worktrees/architecture`, made from main at `e835a38` on 2026-12-26.

## Goal
An "Architecture" panel in the 3D page (`sim/web/`): the parts the simulator is made of, each marked as KingSong's own
program, our model, or a made-up or fixed input; the links between them; and the links that carry something right now lit
up, from counts taken in the running simulator.

## Plan
1. Read the engine and the worker to find what really exists and how it is joined.
2. Pure modules with tests first (`sim/web/test/`): the parts and links, the counting in the worker, the fading, the lines' paths.
   A test that every part and link names something that exists in the engine.
3. The panel: an SVG drawing in the page's glass style, drawn only while open, written only on a change.
4. Measure the cost of the counters (`node sim/bench.mjs 255 20`, and the page's own cost reading).
5. Look at it in Chrome; write it up in `docs/simulator.md`; full `verify.py`.

## Done
- Nothing yet.

## Being done now (2026-12-26 15:45 PST)
- Step 1: reading `sim/engine/` and `sim/web/worker.js`.

## Next
- Steps 2 to 5.

## Open or not checked
- Everything.

## Where things are
- The page: `sim/web/index.html`, `app.js`, `worker.js`, `style.css`; tests in `sim/web/test/`.
- Last `verify.py` result on this branch: not run yet.
