# Progress: app-settings

Branch `app-settings`, worktree `worktrees/app-settings`, made from main at `8f7ac26` on 2026-12-26.

## Goal
The owner's words: "there are various settings you can change via the app, like tilt angle, calibration, colors, etc... add new
feature/worktree to implement those settings as another widget". So: a panel in the 3D page (`sim/web/`) with the settings KingSong's
app offers. Each one sends the app's own Bluetooth command to KingSong's program in the simulated controller, and shows what the program answers.

## Plan
1. Read the exact bytes of each command in the app 1.3.9 (`ConstantBle`) and in controller 2.55 (`08010350`).
2. A pure part with tests first (`sim/web/settings.js`): build the commands, read the answers.
3. The worker passes them on the Bluetooth line and posts the answers; the panel in `index.html`, `app.js`, `style.css`.
4. Tests against the real program, a look in Chrome, `docs/simulator.md`, the full `verify.py`.

## Being done now (2026-12-26 18:19 PST)
- Step 1.

## Open or not checked
- Nothing yet.
