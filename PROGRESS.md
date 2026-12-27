# Progress: battery-firmware

Branch `battery-firmware`, worktree `worktrees/battery-firmware`, made from main at `66dc437` on 2026-12-27.

**Goal:** run KingSong's battery program (2.19 first) in the JavaScript simulator on its own emulated chip, so that in the
end the page can offer "Battery firmware" in place of the small emulated pack. Plan: [docs/real-parts-plan.md](docs/real-parts-plan.md), stages B2 to B7.

## State (2026-12-27 01:55)
- **Found:** the maker's user manual for the sister chips BAT32A239/A279 (Rev 1.00, 1,149 pages). The parts battery 2.19 uses
  sit at the same addresses with the same names as in the BAT32G157's register list, and the manual gives times. So B2 need not be guesswork.
- Being done: B2, the chip's parts: interrupts, flash, watchdog, pins, serial units, transfers, converter, timer.
- Done: nothing on this branch yet. B0 and B1 were done before it.
- Next: B3 (battery chip and cells), B4 (one real pack on a controller line).

## Open or not checked
- Nothing was tested on a battery. The chip is likely a BAT32G157; its own user manual was not found, only the sister chips'.

## Where things are
- Probe: `sim/battery.py`, `sim/tests/test_battery_probe.py`. Engine: `sim/engine/`.
- Last `verify.py`: not run on this branch.
