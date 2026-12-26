# Progress: real-parts

Branch `real-parts`, worktree `worktrees/real-parts`. Rules for these notes: [AGENTS.md](AGENTS.md#worktrees-and-progress).

## Goal
Run KingSong's own battery and display programs in the simulator, each on its own simulated chip, next to the controller's
program, so that the page can offer "our model" or "KingSong's program" for each.

## Where it stands (26 December 2026, 16:40)
The owner answered the plan's eight questions (they are in the plan with the answers). Main was merged in at `8362a5a` (the new
`verify.py`); `sim-performance` is not in main yet.

- **Done, D1:** `python -m sim.probe --part display` runs all 11 display files through one message of each kind
  (`sim/display.py`, `sim/tests/test_display_probe.py`); `python -m sim.display_boot` writes
  `sim/engine/test/display-boot.json` (`sim/tests/test_display_boot.py`). The wiring table is in `docs/display/reference.md`.
- **Done, D3 first half:** `sim/engine/leds.js` with `test/leds.test.js`: the LED driver chips, the screen's wiring and the
  strip decoder, against the datasheets and the recording.
- **Done, chip parts for D2:** SPI as a slave (`spi.js`), compare matches that ask for transfers and the burst address
  (`timer.js`), joined in `test/display-parts.test.js`. Timer 6 needed nothing new.
- **Done, B0's reading:** chip documents opened and recorded in `docs/sources.md` [57] to [62]; the files are in `scratch/`,
  which git ignores. The battery's chip is likely a BAT32G157, not a BAT32G139 (`docs/bms/chips.md`). The LED driver fits the
  TM1629A, not the TM1640. The strips' times fit the WS2812B datasheet only in part.
- **Being done now:** nothing. The work has stopped here and waits, as the next line says.
- **Waiting:** S0, S1, D2, the second half of D3, D4, D5 wait for main to carry `sim-performance`. Until then
  `sim/engine/core.js`, `machine.js`, `system.js` and `clock.js` are not to be edited on this branch. When it is in main: merge
  main (do not rebase) and start with S0.

## Open, or not checked
- **The full `tools/verify.py` is owed** before this branch is merged, by the project's rule.
- No user manual for the BAT32G157 was found; only its register list, header, driver code and datasheet.
- The second half of D3 (the display program driving `leds.js` on the JavaScript machine) is not done.
- `tools/boot_display.py` gives the display program no timer 2 interrupt. It was left as it is.
- Last check: `verify.py --changed` on this branch after the merge of main: all 67 checks passed, in 15.3 min (every check ran,
  because `.gitignore` changed). The pages were changed after it started; the quick checks, with the documentation links, passed after that.
