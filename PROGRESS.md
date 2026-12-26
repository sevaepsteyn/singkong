# Progress: bluetooth

This file is about the branch `bluetooth` only (worktree `worktrees/bluetooth`).

## Goal
A feasibility study, not an implementation: could the simulated wheel speak real Bluetooth, so that a real phone app
(KingSong's own, or WheelLog, EUC World, DarknessBot) connects to it as if it were a wheel? The result is a page,
`docs/bluetooth-feasibility.md`, with its sources in `docs/sources.md`.

## Plan
1. What the real wheel looks like over Bluetooth: this repository's pages, the simulator's serial line 1, KingSong's app as decompiled.
2. Whether a web page can be a Bluetooth device at all: the Web Bluetooth specification and browser documents.
3. The ways to do it: a helper on the Mac, the simulator in Node, a separate radio board, others. What macOS allows.
4. Timing: what a simulator slower than real time does to a live link.
5. A recommendation, the smallest experiment, what needs the owner's approval, what is not known.

## Being done now (2026-12-26 13:57)
Step 1: reading KingSong's two app versions (decompiled, in the main folder, read only) for the service, the name filter,
the packet size and what the app does on connecting. Steps 2 and 3 (the web) come next.

## Done
- Read `docs/app.md`, `docs/updates.md`, the Bluetooth parts of `docs/controller/reference.md` and `docs/simulator.md`,
  and `sim/engine/serial.js` and `board.js`.

## Next
Steps 2 to 5, then the page, the sources, a link from the README, and the document-link check.

## Open or not checked
- Nothing is built or run on this branch. No Bluetooth is used, no package is installed, KingSong's servers are not contacted.
- `tools/verify.py` and the whole engine test folder are not run here: full runs are on hold on this computer.

## Where things are
- The page: `docs/bluetooth-feasibility.md` (not written yet).
- Last `verify.py` result on this branch: none (see above).
