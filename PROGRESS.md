# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`. Main at `3fd777a` is merged in.
The coordinator merges; nothing is merged into main or pushed from here.

## Goal
Six faults found by a code review, each confirmed first, then fixed with a test:
1. Ride keys and the wheel's buttons stick when the window loses focus; browser shortcuts press them.
2. A controller file chosen by hand is dropped at the next restart; without a local list "Start a new ride" does nothing.
3. App settings stays on "Reading the settings…" while the wheel is off.
4. A refused controller file is reported only in the closed Controls panel.
5. The README and other pages give 2.55's tilt-back on faults as if for all versions.
6. `tools/check_serial.py`: full-width digits, and the exit code with no serial.

## Being done now (2026-12-26)
- Confirming the six.

## Next
- The fixes, in the order 6, 5, 1, 2, 4, 3.

## Open or not checked
- Nothing yet.
