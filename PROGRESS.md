# Progress: architecture

Branch `architecture`, worktree `worktrees/architecture`, made from main at `e835a38` on 2026-12-26.

## Goal
An "Architecture" panel in the 3D page (`sim/web/`): the parts the simulator is made of, each marked as KingSong's own
program, our model, or a made-up or fixed input; the links between them; and the links that carry something right now lit
up, from counts taken in the running simulator.

## Done
- **Counters in the worker** (`sim/web/counters.js`): stand in front of calls the engine makes anyway and read counts it
  keeps. No engine file changed. Posted ten times a second of the wheel's time, only while the panel is open.
- **The drawing's data** (`sim/web/architecture.js`): 37 boxes, 23 lines, four kinds, the words and the live numbers.
- **Light and rates** (`sim/web/activity.js`), **the SVG** (`sim/web/drawing.js`), the panel in `index.html`, `app.js`, `style.css`.
- **Tests, written first** in `sim/web/test/`: `counters`, `activity`, `architecture` (sound drawing; honest against the
  engine and the worker), `worker` (the whole worker with 2.55 in a thread; `host.js` is its helper).
- **Cost measured:** none that shows, in Node (seven runs each way, same end state) or in Chrome. Figures in the doc.
- **Looked at in Chrome** with 2.55 on port 8137: drawing, key, pointing, clicking, lean, lift, power; no page errors.
- **Written up:** `docs/simulator.md`, "The Architecture panel"; a finding on converter 2 in
  `docs/controller/reference.md`, "Board wiring" and "Not known"; a line in `README.md`.

## Being done now (2026-12-26 16:13 PST)
- Nothing: the work is finished and reported. The branch waits for the owner.

## Next
- Nothing planned. For the owner to decide: see the open points.

## Open or not checked
- Not tried: Firefox, Safari, a phone, a narrow or short window, touch. One window size in Chrome (1339 x 783).
- The beeper's line was not seen lit in Chrome (no beep while watched); its count is tested.
- Lines the program uses all the time (converter inputs, SPI) are always lit: true, but they tell little. The owner may
  want them dimmer, or lit by a change of rate.
- The panel opens in the middle and covers the ride; it can be dragged. Where it should sit is the owner's choice.
- In Chrome the ride ran at 0.74 to 0.86 of real time with and without this work: the computer was busy.
- The converter 2 finding rests on the model's rule for starting a list; the program's code was not read for it.

## Where things are
- Code: `sim/web/counters.js`, `activity.js`, `architecture.js`, `drawing.js`; the worker's part in `worker.js`; the page's in `app.js`.
- Tests: `node --test sim/web/test/` (about 10 s; `worker.test.js` needs the controller files).
- Last `verify.py` result: the full run with `--jobs 8` passed on 2026-12-26: all 76 checks, 11 run and 65 passed before with the same files.
