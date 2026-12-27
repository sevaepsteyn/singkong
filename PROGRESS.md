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

## More work, asked on 2026-12-26 after the first piece was merged
The first piece is merged into main; main (`ed3526b`) was merged back here as `27954bf`, with the real display's choice
and its chip in the drawing.

**A. Panels that pop out.** The owner's words: "allow architecture panel and actuall all panels to be pop-out-able".
1. Choose the mechanism: move a panel's own elements into a window opened from the click, with the page's style sheet,
   so that the opener's code goes on handling them; rebuild only what cannot move.
2. Pure parts with tests first (`sim/web/test/`): which panels are out, where, what is remembered; the window's size.
3. A pop-out control on every `.panel`'s heading, made by one piece of code for all panels: none named one by one.
4. Keys in a popped-out window, "draw only while open", closing with the main page, a blocked pop-up said in the page,
   a "restore windows" control.

**B. The firmware choices on the drawing.** The owner's words: "move the firmware selectors into the architecture diagram".
1. Pure part with tests first: which box carries which choice, what a box shows for each state, the no-firmware case.
2. The Firmware panel's selects are moved, not rewritten (same ids), to the words under the drawing, shown for the box
   they belong to; the box shows the choice as text. With no controller file the Architecture panel opens at the
   controller's box. Then the Firmware panel and its pill go.
3. Data-driven by box, so that other branches (microphone, charger, a real battery) add a control the same way.

Then Chrome, `docs/simulator.md`, the full `verify.py`.

## Being done now (2026-12-26 18:09 PST)
- Reading the merged `app.js`, `index.html`, `drawing.js`, `architecture.js`.

## Next
- A, then B.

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
