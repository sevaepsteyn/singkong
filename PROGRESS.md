# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 14:35)
The owner answered the plan's eight questions: display first; public chip documents may be fetched; battery 2.19 on a DVC1124
pack first; a real pack may cut power; one real pack and one model; battery starts at its program; slow motion with a notice;
the page may use the computer's microphone (music tracks, streaming and Bluetooth audio are future notes only).

- **Done:** the plan, [docs/real-parts-plan.md](docs/real-parts-plan.md). Worktree set up (firmware copied, `.venv` linked).
- **Being done now (14:35):** stage D1: the Unicorn reference recording `display-boot.json` and the register probe of the 11
  display files.
- **Next, in this order:** D3 `leds.js` (LED driver and strip decoders); the chip parts in their own files (SPI slave, timer 6,
  a compare value fed by a transfer); opening the chip documents (battery microcontroller, TM1640, WS2812) and correcting the
  plan's "Not known" list. Then stop and report.
- **Waiting:** S0, S1, D2, D4, D5 wait for main to carry `sim-performance`. Until then `sim/engine/core.js`, `machine.js`,
  `system.js` and `clock.js` are not to be edited on this branch.

## Open, or not checked
- The battery's microcontroller is not confirmed and its manual was not opened yet.
- `tools/verify.py` and the whole `sim/engine/test/` folder are not run on this branch (full runs are on hold on this machine).
  Single test files and single checks are run instead. **The full verify is owed.**
