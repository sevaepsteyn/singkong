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

## Being done now (2026-12-26 14:06)
Writing `docs/bluetooth-feasibility.md` from the notes below, then the sources, the README link and the link check.

## Done
- Step 1. Read this repository's pages and both versions of KingSong's app (service `FFE0`, characteristic `FFE1`, the name
  filter, what is sent on connecting). Ran controller 2.55 in the simulator in Node and watched serial line 1: the controller
  asks a separate Bluetooth module for its name and sets it to `KSN-S16P-`; status messages start only after a phone's command;
  about 375 bytes a second; a command must arrive whole.
- Steps 2 and 3. Opened the Web Bluetooth specification, MDN, Chrome's page, Apple's CoreBluetooth pages, WheelLog's source,
  bless, bleno, Bumble, NimBLE. A web page cannot be a Bluetooth device; a helper program or a radio board is needed.
  WheelLog wants an exact list of services, which a Mac may not be able to show.

## Next
Steps 2 to 5, then the page, the sources, a link from the README, and the document-link check.

## Open or not checked
- Nothing is built or run on this branch. No Bluetooth is used, no package is installed, KingSong's servers are not contacted.
- `tools/verify.py` and the whole engine test folder are not run here: full runs are on hold on this computer.

## Where things are
- The page: `docs/bluetooth-feasibility.md` (not written yet).
- Last `verify.py` result on this branch: none (see above).
