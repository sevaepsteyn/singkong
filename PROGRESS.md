# Progress: battery-firmware

Branch `battery-firmware`, worktree `worktrees/battery-firmware`, made from main at `66dc437` on 2026-12-27.

**Goal:** run KingSong's battery program (2.19 first) in the JavaScript simulator on its own emulated chip, so that in the
end the page can offer "Battery firmware" in place of the small emulated pack. Plan: [docs/real-parts-plan.md](docs/real-parts-plan.md), stages B2 to B7.

## State (2026-12-27, 03:51)
- **B2, B3 and B4 are done and merged into main** (`916fc80`, `3e0bb1d`).
- **B5 is done, with the owner's two batteries in it.** Main at `829043c` is merged in here. 
- What B5 has: `supply.js` (two batteries, each behind its pack; either can be out), for small and for real packs; the packs' switches cut the wheel's power;
  real packs start through the bootloader; the page's worker takes `{ battery: { line, fitted } }` and gives `batteries` in its state.
- B5 is merged into main (`d8e8e74`), and main is merged back here. Being done since 03:54: B6, the page's choice "Battery firmware", off by default until measured with the display firmware in a browser. The older nine battery files later (B7).

## Open or not checked
- Nothing was tested on a wheel, a battery or a board. How the two batteries and the switches are wired is mostly made up: see [docs/simulator.md](docs/simulator.md#the-wheels-two-batteries).
- Real packs are not wired into the page. Speed in a browser is not measured. The real packs must run about 15 s before the wheel is switched on.
- The Architecture drawing's texts (`sim/web/architecture.js`) still speak of one battery: the Architecture agent's work.
- A pack left alone did not go to sleep in 400 s; not traced.

## Where things are
- Engine: `sim/engine/supply.js`, `realpack.js`, `dvc1124.js`, `cells.js`, `i2c.js`, `batterychip.js`, `bat32-*.js`. Shared files touched: `drive.js`, `board.js`, `rig.js`, `pack.js`, `sim/bench.js`, `sim/bench.mjs` (`packs`), `sim/web/worker.js`, `sim/web/charging.js`.
- Tests: `sim/engine/test/` `supply` (17), `realpack` (23), `rig` (21), `packs` (8), `dvc1124`; `sim/web/test/` `batteries` (1), `charging` (6).
- `node sim/bench.mjs 255 20` ends as before: 3.885876 km/h, 35.944176 m, pitch -0.013271735. With `packs`: 3.881570 km/h, 35.939453 m.
- Last `verify.py --changed` (03:46 to 03:50, main at `829043c` merged in): 74 of 75 pass. The one that failed, `architecture`, looked for the worker's old line about the packs;
  the test was brought up to date and passes by name. `supply` was run again after its last change. `--changed` was not run a second time.
