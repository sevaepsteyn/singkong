# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 16:31)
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
- **Being done now (26 December 2026, 16:31):** the last of the breaking-on-purpose runs (`displaychip.js`), then the
  docs' last numbers, `verify.py --changed`, the full `verify.py`, and the report to the coordinator. After that this branch
  stops: the display stages are the end of what was asked for.

## Open, or not checked
- **The full `tools/verify.py` is owed** before this branch is merged, by the project's rule.
- No user manual for the BAT32G157 was found; only its register list, header, driver code and datasheet.
- What the page still lacks for the real display is listed in `docs/real-parts-plan.md`, "What the page still needs".
- `tools/boot_display.py` gives the display program no timer 2 interrupt. It was left as it is.
- Last check: `verify.py --changed` on this branch after the merge of main: all 67 checks passed, in 15.3 min (every check ran,
  because `.gitignore` changed). The pages were changed after it started; the quick checks, with the documentation links, passed after that.
