# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`. Main at `3fd777a` is merged in.
The coordinator merges; nothing is merged into main or pushed from here.

## Goal
Six faults found by a code review, each confirmed first, then fixed with a test.

## Being done now (2026-12-26)
- Nothing. Ready to merge. `verify.py --changed` was not run: that is for whoever merges.

## Done
1. **Stuck keys, shortcuts:** `sim/web/held.js`; the keydown and keyup part of `app.js`; `windows.js` passes Cmd, Ctrl and Alt on.
2. **A file chosen by hand stays chosen:** `sim/web/programs.js`; it is an entry of the version list.
3. **App settings on a parked wheel:** one condition in `worker.js`; the panel shows what flash holds, greyed out.
4. **A refused file is said** at the file chooser's box and in the bar: `sim/web/banner.js`. The bar did show it already, but then lost the ride's words.
5. **Tilt-back on faults, by version:** `tools/fault_tiltback.py` (new, in `verify.py`), a table in `docs/controller/reference.md`, and the pages that repeated 2.55's.
6. **`tools/check_serial.py`:** wide digits are read, look-alikes refused, exit code 3 for a wrong start.

## Open or not checked
- The browser's own file chooser and real key presses with Cmd: a script stood in for both.
- The "asks once" finding for 2.51 to 2.54 was run on single functions, not on a simulated ride.
