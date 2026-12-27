# Progress: battery-firmware

Branch `battery-firmware`, worktree `worktrees/battery-firmware`, made from main at `66dc437` on 2026-12-27.

**Goal:** run KingSong's battery program (2.19 first) in the JavaScript simulator on its own emulated chip, so that in the
end the page can offer "Battery firmware" in place of the small emulated pack. Plan: [docs/real-parts-plan.md](docs/real-parts-plan.md), stages B2 to B7.

## State (2026-12-27, 04:21)
- **B2 to B5 are done and merged into main** (B5: `d8e8e74`).
- **B6 is done; reported, waiting to be merged.** Main at `c8670ce` is merged in here. The page's choice "Battery firmware" at the packs of the Architecture drawing, off when the page opens; eight programs.
  In Chrome, with display 1.13, it kept up with real time in four rides. See [docs/simulator.md](docs/simulator.md#in-the-page).
- Next, if asked for: B7, the 12 battery programs for other battery chips. Not built from the plan's B6: controls that cause a fault in a pack, the fault light.

## Open or not checked
- Nothing was tested on a wheel, a battery or a board. How the two batteries and the switches are wired is mostly made up.
- Speed on a slower computer, or in a browser with a window.
- A pack left alone stays awake here because pins PA03 and PC10 are low; what they are wired to is not known. The sleep itself uses a part that is not modelled (`INTM`).
- A pack that the controller has stopped asking does not hear that the wheel is in use; riding on with such a pack was not run.

## Where things are
- Engine: `sim/engine/supply.js`, `realpack.js`, `dvc1124.js`, `cells.js`, `i2c.js`, `batterychip.js`, `bat32-*.js`.
- Page: `sim/web/worker.js`, `firmware.js`, `counters.js`, `app.js`, `choices.js`, `architecture.js` (`runs`), `drawing.js` (`programs`), `index.html`, `bench.html?…&packs=1`.
- Tests: `sim/engine/test/` `supply` (19), `realpack` (24), `rig` (21), `packs` (9); `sim/web/test/` `batteries` (4; all eight programs with `KS_VERSIONS=all`), `firmware`, `choices`, `architecture`.
- `node sim/bench.mjs 255 20` ends as before: 3.885876 km/h, 35.944176 m, pitch -0.013271735.
- Last `verify.py --changed` (04:18 to 04:20, `c8670ce` merged in): all 52 pass. Only this file changed after it.
