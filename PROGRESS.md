# Progress: battery-firmware

Branch `battery-firmware`, worktree `worktrees/battery-firmware`, made from main at `66dc437` on 2026-12-27.

**Goal:** run KingSong's battery program (2.19 first) in the JavaScript simulator on its own emulated chip, so that in the
end the page can offer "Battery firmware" in place of the small emulated pack. Plan: [docs/real-parts-plan.md](docs/real-parts-plan.md), stages B2 to B7.

## State (2026-12-27 01:30)
- Being done: B2, reading the plan, the probe and the engine; then the chip's parts, one at a time.
- Done: nothing on this branch yet. B0 and B1 were done before it.
- Next: B3 (battery chip and cells), B4 (one real pack on a controller line).

## Open or not checked
- Nothing was tested on a battery. The chip is likely a BAT32G157; its user manual was not found.

## Where things are
- Probe: `sim/battery.py`, `sim/tests/test_battery_probe.py`. Engine: `sim/engine/`.
- Last `verify.py`: not run on this branch.
