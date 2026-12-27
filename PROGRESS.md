# Progress: battery-firmware

Branch `battery-firmware`, worktree `worktrees/battery-firmware`, made from main at `66dc437` on 2026-12-27.

**Goal:** run KingSong's battery program (2.19 first) in the JavaScript simulator on its own emulated chip, so that in the
end the page can offer "Battery firmware" in place of the small emulated pack. Plan: [docs/real-parts-plan.md](docs/real-parts-plan.md), stages B2 to B7.

## State (2026-12-27 02:53)
- **B2 done and merged into main** (`916fc80`).
- **B3 and B4 done on this branch:** cells, the DVC1124, the two-wire bus, a whole pack, and that pack on controller 2.55's line. Written up in docs/simulator.md, "A real pack";
  findings in docs/bms/ (chips, overview, reference) and one line in the README.
- Ready to merge. Nothing is being done until the next word.
- Next: B5 (two packs that feed the wheel, their current from the motor, the output switch cuts the supply, start through the bootloader), then B6 (the page's choice).
  The older nine battery files later (B7).
- Not wired into the page.

## Open or not checked
- Nothing was tested on a battery or a board. The registers' places in the DVC1124 come from the program, so the model cannot show the program's own mistakes there.
- The current in a pack is set by hand, the motor does not draw it yet. The controller was run with one real pack and one small pack; two real packs only in the benchmark.
- Speed on a quiet computer and in a browser. On the busy one: two packs 1.2 to 2.4 s of processor time in 20 s; with the display program too the ride just kept up in Node.
- `lockstep`'s speed limit has not passed on this busy computer; the coordinator runs it when it is quieter.

## Where things are
- Engine: `sim/engine/realpack.js`, `dvc1124.js`, `cells.js`, `i2c.js`, `batterychip.js`, `bat32-*.js`. Shared files touched: `machine.js` (`spin`), `rig.js` (`from`), `sim/bench.js`, `sim/bench.mjs` (`packs`).
- Tests: `sim/engine/test/` `dvc1124` (22), `realpack` (19), `bat32` (29), `batterychip` (9), `rig` (18).
- `node sim/bench.mjs 255 20` ends as before: 3.885876 km/h, 35.944176 m, pitch -0.013271735. With `cpu none packs`: 3.879617 km/h, 35.938786 m.
- Last `verify.py --changed` (02:40 to 02:47, load 54 to 60, main at `97eca3f` merged in): 71 of 72 pass. `riding` was stopped by its 300 s limit; run again by name it passed in 201 s (02:51), with main at `7d21802` merged in.
  After that second merge `realpack`, `batterychip`, `rig` and the benchmark were run by hand too, and pass; `--changed` was not run again.
