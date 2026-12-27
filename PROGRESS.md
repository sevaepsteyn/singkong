# Progress: bluetooth

**Goal:** remove the old replay mode of the Bluetooth helper (`run.sh start`) and make the commands and the page's help hard
to get wrong. The owner read the page's help, ran `start`, got no key and was confused.

**State** (2026-12-26 21:30): done, waiting for the coordinator's `verify.py --changed` and merge. Nothing in hand.

## Done
- Removed: `start`, `replay.mjs`, `record.mjs`, `recording.json`, `test/replay.test.js`, and the replay in `Replay.swift`.
  Kept as `Pipe.swift`: the lines of the pipe, the cutting into pieces, the queue. `live` and `page` use them.
- `run.sh` prints a help for no command, `help`, and removed or unknown words; `test/run.test.js` checks it.
- The page's phone link gives steps with the command to copy, takes the key or the whole address, and says what to do about a
  missing, cut or refused key (`sim/web/radio.js`, two texts in `sim/bluetooth/link.js`, `app.js` says if there is no ride).
- Docs: `docs/bluetooth-feasibility.md` (the iPhone finding kept as history), `docs/tools.md`, `docs/simulator.md`.

## Checks
- One file at a time, by the owner's new rule; no `verify.py` run. Swift tests 23 of 23. run 2, page 1, live 2, link 4, worker-link 1,
  audit 18, websocket 4, bridge 13, radio 4: all pass at the end. The first test of `live` failed once and then passed three times
  in a row. Likely the busy computer (it must keep up with the clock); the message was not kept.
- In Chrome: the steps, a missing, a cut and a wrong key.

## Open
- The changed Swift helper was built but not started on the real radio: the owner's own `run.sh page` was on the air.
- Neither `live` nor `page` has been tried with a real phone.
