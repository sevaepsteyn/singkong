# Progress: 3d-models, riding with the keys, stopping, switching off

**Goal.** The owner tried the page: two taps forward speed the wheel up, then it slows, the pedals tilt, Space does not bring it upright;
switched off, it falls over. Make riding, stopping, parking and riding again work from the keyboard.

## Being done now (2026-12-27 00:00)
Nothing in hand: built, checked file by file, ridden in Chrome, ready to merge (main merged in at 00:05). No `verify.py` in any form until the owner says so.

## Done
- The rider keeps their own balance: `poise` in `sim/engine/wheel.js`, `POISE` in `rider.js`, used by the page's worker only.
- Space held stops the wheel; every key press counts; the page says when the program tilts the pedals back.
- Switched off at a standstill: the rider steps off, the wheel goes onto its stand. A calibration stays upright.
- Tests: `sim/web/test/riding.test.js` (new), `park`, `worker-settings`, `keys`, engine `wheel`. Docs: `docs/simulator.md`.

## Not checked, open
- Nothing was tested on a wheel; the rider's behaviour is made up.
- 2.37 to 2.53 still swing their pedals at speed under the heavy rider.
- `sim/bluetooth/live.mjs` still leans the rider from the shell, so it has the old fault.
- Main's `3e158a8` ("Stand it up" leaves a riding wheel alone) left two tests waiting for ever, `stand` and `worker`: mended here.
- No `verify.py`. After the last merge the riding test ran with 2.55 only, and the page was not looked at in Chrome.
