# Progress: architecture, the Rider panel

**Goal** (the owner, 2026-12-26): the Rider panel offers Average female (the default), Average male, Custom, No rider, in that
order. Custom has a height, a weight and a build. The 3D rider is better drawn, in a female and a male build, and scaled.

## Now (2026-12-26, evening)
Being built. The branch was brought up to main at `6d62d4e` first.

## Plan
1. The list, its order and default (`sim/engine/rider.js`); the custom rider's limits, units and memory (`sim/web/custom.js`). Tests first.
2. The panel (`index.html`, `app.js`).
3. The figure (`sim/web/rider.js`), with the feet flat on the pedals while the rider leans.
4. A look in Chrome at every choice; docs/simulator.md, docs/sources.md.

## Stay out of
How the keys lean the rider (`keys.js`, the steer part of `app.js`, `worker.js`, `engine/wheel.js`): branch `3d-models` is changing it.
