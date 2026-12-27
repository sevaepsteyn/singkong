# Progress: architecture

The Architecture panel, after the owner's review of it at a window of 1363 x 732 (2026-12-26). Main is merged in at `7d21802`.

## State (2026-12-27)
**Done, ready to merge:** the owner's "wheel settings is in RAM/flash? maybe move that info and lines to there?" The panel reads RAM while the wheel is on and flash while it
is off (`store.js`), and writes only the odometer, into flash (`odometer.js`). So: `remembered` starts at the RAM box, a new line `kept` joins the panel and the Flash
box (read one way, odometer the other), and the two cards say which settings lie there. Seen in Chrome (2.55, display 1.13).

The owner's review and the independent cards are merged. The Memory cards are merged too, and so are their two halves: a Flash and a RAM
part on each emulated chip, each with its own box and card (`sim/web/memory.js` reads, `memoryview.js` draws). The box "Memory chip" is now called "External flash"; branch `external-flash` takes that part over (ids `memory` and `memoryBus`). How it works now: [docs/simulator.md](docs/simulator.md#the-architecture-panel), and
[Where panels lie](docs/simulator.md#where-panels-lie) for all the panels.

1. Every panel's heading stays and only the body scrolls; panels open below the header's real height; notices are in a strip at the bottom.
2. The drawing keeps its size; choice and words are in cards at the boxes; the display's chip is beside the controller's; zoom and drag.
3. A real button on each box with a choice, reached by the keyboard; the lists are written out in the card.
4. Chips drawn as packages, pins named from the docs only.
5. Live numbers on boxes and lines; each way lit by itself, with dashes that run faster for more.

## Checked
`node --test`, all pass: `memory`, `cards`, `architecture`, `counters`, `store`, `viewport`, `choices`, `worker-settings`. `verify.py --changed`: all 33 checks passed (2026-12-27), on `8a33015`, with main at `7d21802`. Main has moved on since; it merges without a conflict but for this file, not run together.

## Open
- Not checked: Firefox, Safari, a phone, touch, a screen reader; how the panel's own window looks; frame rate on a quiet computer.
- At a phone's width the whole drawing is too small to read without zooming in.

## Where things are
`sim/web/`: `architecture.js` (data, pins, ways, numbers), `drawing.js`, `cards.js`, `viewport.js`, `panels.js`, `choices.js`, `activity.js`,
`windows.js` (puts each panel's body in its own element), the `#built` section and `#notes` of `index.html`, `style.css`.
