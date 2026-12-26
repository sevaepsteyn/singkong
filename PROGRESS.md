# Progress: bluetooth

This file is about the branch `bluetooth` only (worktree `worktrees/bluetooth`).

## Goal
A feasibility study, not an implementation: could the simulated wheel speak real Bluetooth, so that a real phone app
(KingSong's own, or WheelLog, EUC World, DarknessBot) connects to it as if it were a wheel?

## Being done now (2026-12-26 14:31)
The owner approved the first experiment ("start the swift helper") and has an iPhone to test from. Building it in
`sim/bluetooth/`: a recording of the wheel's messages made by the simulator, the replay logic with its test (no radio needed),
then the Swift helper that advertises `KSN-S16P-SIM` with `FFE0`/`FFE1`. Then: build it, start it once to see that it
advertises, stop it, and write the owner's steps for an iPhone.

## Done
- The page: [docs/bluetooth-feasibility.md](docs/bluetooth-feasibility.md), commit `14f717d`. Answer: feasible, but not from the
  web page alone; a helper program on the Mac or a radio board must be the radio.
- Found on the way, and written into `docs/controller/reference.md`: controller 2.55 asks a separate Bluetooth module for its
  name and sets it to `KSN-S16P-`.
- `sim/bluetooth_line.mjs` repeats the simulator runs and checks them against the page. Last run: passed, 2026-12-26 14:23.
- Sources 41 to 51 in `docs/sources.md`; a link in the README; a row in `docs/tools.md`.
- The document-link check (`verify.doc_links()`) gives no broken links.

## Next (each needs the owner's word first: see the page, section 5)
1. The smallest experiment: a Swift helper that advertises `KSN-S16P-SIM` with `FFE0`/`FFE1` and replays recorded messages;
   look at it with a Bluetooth scanner app, then a wheel app.
2. If an app accepts it: the live simulator in Node behind the helper, then the page's worker.
3. If a Mac does not pass as a wheel: an ESP32 as the radio.

## Open or not checked
- `tools/verify.py` and the whole engine test folder were NOT run on this branch: full runs were on hold. Only the link check
  and `sim/bluetooth_line.mjs` were run. The branch adds no engine code and changes no test.
- `sim/bluetooth_line.mjs` is not in `verify.py` yet (about four minutes; `verify.py` is being reworked on another branch).
- Source numbers 41 to 51 may clash with numbers taken on other branches; renumber at merge if so.
- No Bluetooth was used, nothing was installed, KingSong's servers were not contacted.
- The "Not known" list on the page.

## Where things are
- `docs/bluetooth-feasibility.md`, `sim/bluetooth_line.mjs`, `docs/sources.md` ("Bluetooth, for the feasibility study").
- One ignored file was copied in from the main folder to run the script: `firmware/controller/KS-S16Pt_v255-decrypted.bin`.
- Not pushed, not merged.
