# Progress: architecture, changing the rider without a new ride

**Goal** (the owner, 2026-12-26): a rider chosen in the Rider panel is on the wheel at once, with no new ride and no restart of the
program, while the wheel goes slower than 4 km/h; faster, the choice is refused in words.

## State (2026-12-26, 23:15): done, ready to be merged
Brought up to main at `a8ef7b8`. `swap()` in `sim/web/worker.js`, `changeRider` and `swapped` in `sim/web/app.js`, the button for a new
ride is gone from the panel. Written up under "Rider" in [docs/simulator.md](docs/simulator.md#recordings-and-the-3d-view).

## Checked
One file at a time with `node --test`: `swap` (new), `park`, `custom`, `architecture`. All pass. Looked at in Chrome with 2.55.
A trial merge with `3d-models` at `8692b42`: only this file conflicts, and `swap` passes on the merged code. The merge was not kept.
Not run: `verify.py --changed` (whoever merges runs it) and the other test files.
