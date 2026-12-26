# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 15:40)
The owner answered the plan's eight questions: display first; public chip documents may be fetched; battery 2.19 on a DVC1124
pack first; a real pack may cut power; one real pack and one model; battery starts at its program; slow motion with a notice;
the page may use the computer's microphone (music tracks, streaming and Bluetooth audio are future notes only).

- **Done:** the plan, [docs/real-parts-plan.md](docs/real-parts-plan.md). Worktree set up (firmware copied, `.venv` linked).
- **Done, D1 (code and tests; the docs follow):** `python -m sim.probe --part display` runs all 11 display files through one
  message of each kind (`sim/display.py`, `sim/tests/test_display_probe.py`); `python -m sim.display_boot` writes
  `sim/engine/test/display-boot.json` (`sim/tests/test_display_boot.py`).
- **Done, D3 first half:** `sim/engine/leds.js` with `test/leds.test.js`: the LED driver chips, the screen's wiring and the
  strip decoder, against the datasheets and the recording. Broken on purpose in 34 places; every break is caught.
- **Chip documents opened** (kept in `scratch/`, which git ignores): TM1640 and TM1629A (LED drivers), WS2812B, and the
  maker's files for the BAT32G157. **The battery's chip is likely a BAT32G157, not a BAT32G139**: to be written up.
- **Being done now (15:40):** the chip parts in their own files: SPI as a slave, timer 6, a compare value fed by a transfer.
- **Next:** the docs for all of the above (display reference, plan, sources, battery chips page), then stop and report.
- **Waiting:** S0, S1, D2, D4, D5 wait for main to carry `sim-performance`. Until then `sim/engine/core.js`, `machine.js`,
  `system.js` and `clock.js` are not to be edited on this branch.

## Open, or not checked
- The battery's microcontroller is not confirmed and its manual was not opened yet.
- `tools/verify.py` and the whole `sim/engine/test/` folder are not run on this branch (full runs are on hold on this machine).
  Single test files and single checks are run instead. **The full verify is owed.**
