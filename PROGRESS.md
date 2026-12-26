# Progress: bluetooth

This file is about the branch `bluetooth` only (worktree `worktrees/bluetooth`).

## Goal
A feasibility study, not an implementation: could the simulated wheel speak real Bluetooth, so that a real phone app
(KingSong's own, or WheelLog, EUC World, DarknessBot) connects to it as if it were a wheel?

## Being done now (2026-12-26 14:45)
The owner reports that an iPhone app connected to the helper (2026-12-26; which app and what it showed is to follow). Now
building the live link: a Node program (`sim/bluetooth/live.mjs`) that runs controller 2.55 in real time and passes bytes
between the simulated wheel's Bluetooth line and the Swift helper (`--pipe`), with the bridge logic in
`sim/bluetooth/bridge.js` and its tests written first. Then a way to ride from the keyboard, and a design note for the page.

## Done
- The study: `docs/bluetooth-feasibility.md`, sections 1 to 5. Answer: feasible, but not from the web page alone.
- Found on the way, and written into `docs/controller/reference.md`: controller 2.55 asks a separate Bluetooth module for its
  name and sets it to `KSN-S16P-`. `sim/bluetooth_line.mjs` repeats those runs.
- The first experiment, approved by the owner, in `sim/bluetooth/`: `record.mjs` and `recording.json` (a 14 s simulated ride's
  messages), `Replay.swift` with 47 checks in `test/main.swift` (written first), `helper/main.swift` (the Bluetooth device),
  `run.sh`. Section 6 of the page has what was run and the owner's steps.
- Run on this Mac: tests 47 of 47; the helper started once for 15 s, published `FFE0`, said "Advertising as KSN-S16P-SIM",
  and stopped by itself. macOS's permission went from "not asked yet" to "allowed" during that start; I answered no prompt.
- Sources 41 to 53; README link; rows in `docs/tools.md`; the document-link check gives no broken links.

## Next
1. The owner's test with an iPhone (section 6): a scanner app first, then a wheel app. Report the name seen, the full list of
   services, the packet size in the helper's log, and what each app did.
2. If an app accepts it: the live simulator in Node behind the helper (a WebSocket), then the page's worker.
3. If a Mac does not pass as a wheel: an ESP32 as the radio.

## Open or not checked
- `tools/verify.py` and the whole engine test folder were NOT run on this branch: full runs were on hold. Only the link check
  and `sim/bluetooth_line.mjs` were run. The branch adds no engine code and changes no test.
- `sim/bluetooth_line.mjs` is not in `verify.py` yet (about four minutes; `verify.py` is being reworked on another branch).
- Source numbers 41 to 53 may clash with numbers taken on other branches; renumber at merge if so.
- No phone has connected to the helper: whether it is really on the air, and everything a phone would show, is unchecked.
- Nothing was installed, KingSong's servers were not contacted.
- The "Not known" list on the page.

## Where things are
- `sim/bluetooth/` (`run.sh test`, `run.sh start`; the built program goes to `sim/bluetooth/build/`, ignored by git).
- `docs/bluetooth-feasibility.md`, `sim/bluetooth_line.mjs`, `docs/sources.md` ("Bluetooth, for the feasibility study").
- One ignored file was copied in from the main folder to run the script: `firmware/controller/KS-S16Pt_v255-decrypted.bin`.
- Not pushed, not merged.
