# Progress: battery-firmware

Branch `battery-firmware`, worktree `worktrees/battery-firmware`, made from main at `66dc437` on 2026-12-27.

**Goal:** run KingSong's battery program (2.19 first) in the JavaScript simulator on its own emulated chip, so that in the
end the page can offer "Battery firmware" in place of the small emulated pack. Plan: [docs/real-parts-plan.md](docs/real-parts-plan.md), stages B2 to B7.

## State (2026-12-27 01:58)
- **B2 is done.** Battery 2.19 runs from power-on on its own chip in the engine (`sim/engine/batterychip.js`, `bat32-*.js`), and answers the
  controller's four requests byte for byte as in the boot probe. The parts follow the user manual of two sister chips, found on this
  branch ([140] in docs/sources.md). What is made up: docs/simulator.md, "The battery's chip".
- B2 is merged into main (`916fc80`), and main is merged back here.
- Being done: B3. First: the datasheet of the battery chip, how 2.19 reads it, and what an idle pack costs in processor time.
- Next: B3 (`dvc1124.js` on PD05 clock and PD06 data, address 40/41, PD04 low; `cells.js`), then B4 (one real pack on a controller line).
- Not wired into the page.

## Open or not checked
- Nothing was tested on a battery. The chip is likely a BAT32G157; its own user manual was not found, only the sister chips'.
- How a program asks for a transfer itself is made up from KingSong's use. The older nine battery files need parts not modelled.
- Speed with a controller and two packs was not tried.

## Where things are
- Engine: `sim/engine/batterychip.js`, `bat32-*.js`. Tests: `sim/engine/test/bat32.test.js` (24), `batterychip.test.js` (8).
- Probe recording: `sim/battery_boot.py`, `sim/engine/test/battery-boot.json`, `sim/tests/test_battery_boot.py`.
- Run by hand, all pass: those two, `system`, `machine`, `core`. `node sim/bench.mjs 255 20` ends as before: 3.885876 km/h, 35.944176 m, pitch -0.013271735.
- Last `verify.py --changed` (01:47 to 01:53, main at `57f7fdf` merged in, load about 30): 72 of 73 pass. `lockstep` failed on its speed
  limit only: every state matched, but the core did 35 million instructions a second where 36 is asked. Run again by name, four times in
  turn with main's own copy: main 27 to 33, this branch 26 to 34, so the busy computer and not this branch. **It has not passed since; run it again on a quieter computer before merging.**
