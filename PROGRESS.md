# Progress: app-settings, the odometer and the "Wheel settings" panel

**Goal** (the owner, 2026-12-27): the panel is called "Wheel settings"; it shows the odometer and lets the owner change it, so that the
speed limits can be raised; a list of what the wheel knows that the page does not use.

**State on 2026-12-27 01:15:** main merged in. Being done now: reading in controller 2.55 where the total distance is kept and what it unlocks.

## Plan
1. Find the total distance: RAM, flash, units, when saved, who reports it, what it unlocks, whether a command sets it.
2. Rename the panel, show and change the odometer, trip and other counters.
3. A table of unused information in docs.
4. Tests of the touched files; main merged in; `verify.py --changed` once.

## Done
- main merged in.
