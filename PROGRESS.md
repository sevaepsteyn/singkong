# Progress: 3d-models, riding with the keys, after the merge

**Goal.** The rider's own balance, stopping and switching off are in main. What is left: two things the coordinator saw in Chrome.

## Being done now (2026-12-27)
The tests of this batch, then `verify.py --changed`.

## Done
- One press of the forward key no longer carries the wheel up and down through tilt-back: a lean that is only kept gives way (`heed` in `POISE`). The key held leans on.
- Pedals still back after a stop out of tilt-back: likely the program's own, left as it is. Both are in `docs/simulator.md`, "Wheel and rider".

## Not checked, open
- Nothing was tested on a wheel; the rider's behaviour is made up.
- 2.37 to 2.53 swing their pedals at speed under the heavy rider.
- `sim/bluetooth/live.mjs` still leans from the shell: waits for the owner's answer. The dirt road with this balance is the dirt branch's.
