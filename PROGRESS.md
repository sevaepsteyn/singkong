# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 17:22)
The owner answered the plan's eight questions (they are in the plan with the answers). Main is merged in at `794d674`
(`sim-performance`, Bluetooth, the 3D models). The battery stages are not to be started without word from the coordinator.

- **Done, D1:** `python -m sim.probe --part display` runs all 11 display files through one message of each kind
  (`sim/display.py`, `sim/tests/test_display_probe.py`); `python -m sim.display_boot` writes
  `sim/engine/test/display-boot.json` (`sim/tests/test_display_boot.py`). The wiring table is in `docs/display/reference.md`.
- **Done, S0:** a machine has its own speed (`new Machine({ cycles, hz, sleeps })`) and can sleep at "wait for interrupt"
  (`machine.js`, `system.js` `wakes()`, `core.js` `wait`; `test/machine.test.js`).
- **Done, S1:** `sim/engine/rig.js`: `Rig`, `SpiWire`, `SerialWire` (`test/rig.test.js`, with the small assembler `test/thumb.js`).
- **Done, D2:** `sim/engine/displaychip.js`: the display program on its own machine, no made-up answers
  (`test/displaychip.test.js`, jobs in `test/display-jobs.js`); lock-step of 1.13's first 50 million instructions with
  Unicorn (`python -m sim.trace display`, `test/lockstep.test.js`).
- **Done, D3:** 1.13 told the story of `tools/boot_display.py` shows the recorded pictures and strip colours (same test file).
- **Done, D4:** controller and display, each running its own program, joined in a rig (`test/realdisplay.test.js`): all 20
  controllers with 1.13, all 11 displays with 2.55.
- **Done, chip parts and B0's reading:** as before: `spi.js` slave, `timer.js` transfers, sources [57] to [62], `scratch/`.
- **Done, D5:** the page's Display choice "KingSong's program" (`sim/web/worker.js`, `app.js`, `real.js`, `firmware.js`;
  `sim/web/test/real.test.js`); `node sim/bench.mjs 255 20 wall 113` measures a ride with the display's chip.
- **Done:** the new code broken on purpose in 80 places, tests added until every break that can show is caught; the docs
  (`docs/real-parts-plan.md` "Where the work stands", `docs/simulator.md` "The display on its own chip",
  `docs/display/reference.md` "When the reply goes out", `docs/tools.md`).
- **Being done now (26 December 2026, 17:22):** nothing. The display stages are finished and reported to the coordinator.
  **The battery stages (B0's probe run to B7) are not to be started without the coordinator's word.**

## Open, or not checked
- No user manual for the BAT32G157 was found; only its register list, header, driver code and datasheet.
- What the page still lacks for the real display is listed in `docs/real-parts-plan.md`, "What the page still needs".
- `tools/boot_display.py` gives the display program no timer 2 interrupt. It was left as it is.
- Last check, 26 December 2026, 17:15, at `528a469`: `verify.py --changed` ran 76 of the 78 checks in 12.4 min, all passed;
  the full `verify.py` straight after: all 78 passed, 71 of them taken from that run with the same files.
  `node sim/bench.mjs 255 20`: 5.47 s, ending at 3.909044 km/h as before the work.
- Main has moved on since it was merged in here at `794d674`; it is not merged in again.
- Next, if asked: the strip timers worked out only when needed, for speed; the microphone; the battery stages.
