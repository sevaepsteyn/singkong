# Progress: architecture

The Architecture panel, after the owner's review of it at a window of 1363 x 732 (2026-12-26). Main is merged in at `0d8a4d4`.

## State (2026-12-27)
**Merged at `88017ce` (2026-12-27): the voice chip as a live part,** the owner's words: "could we wire it in, add info pop up, S16P doesn't have "FindMy"". A stand-in on pins A0
and A1 of the display's chip reads the number off the pulses (`sim/engine/voicechip.js`); its box is live with either display, with a card (`sim/web/voiceview.js`); the page's voice says what
was counted there; Find My is out of the box. How it works: [docs/simulator.md](docs/simulator.md#the-voice-chip). Main is merged in at `0d8a4d4`.

**Being done (2026-12-27): two batteries,** one behind each pack, each with its own current line, and a choice to take one out (the owner's wish, 2026-12-27). The engine side (`sim/engine/supply.js`) is on main, `d8e8e74`.
The worker's state has `batteries`; `{ battery: { line, fitted } }` takes one out or puts it back. Room planned, not drawn or tested:
- New layout: both at x 1290, 120 wide, in place of the one box: one level with pack 3, one level with pack 4 and lower; the lines to the motor join below them.
- Old layout: the second under or right of today's box at [880, 292]; the packs are at the far left there, so the reporting lines go under the chip as now.
- A battery that is taken out keeps its box, grey and dashed, so nothing moves.

**Merged (2026-12-27), three requests of the owner:**
1. The Wheel settings box and its three lines are off the drawing; serial line 1, RAM and Flash say what the panel does there. Merged into main at `60ce745`.
2. A second layout to try (`sim/web/layouts.js`): inputs along the top, outputs along the bottom. The button "Layout: new" / "Layout: old" in the heading goes between them. Waits for the owner's choice.
3. No box moves when the display is changed, in both layouts.

The owner's review and the independent cards are merged. The Memory cards are merged too, and so are their two halves: a Flash and a RAM
part on each emulated chip, each with its own box and card (`sim/web/memory.js` reads, `memoryview.js` draws). The box "Memory chip" is now called "External flash"; branch `external-flash` takes that part over (ids `memory` and `memoryBus`). How it works now: [docs/simulator.md](docs/simulator.md#the-architecture-panel), and
[Where panels lie](docs/simulator.md#where-panels-lie) for all the panels.

1. Every panel's heading stays and only the body scrolls; panels open below the header's real height; notices are in a strip at the bottom.
2. The drawing keeps its size; choice and words are in cards at the boxes; the display's chip is beside the controller's; zoom and drag.
3. A real button on each box with a choice, reached by the keyboard; the lists are written out in the card.
4. Chips drawn as packages, pins named from the docs only.
5. Live numbers on boxes and lines; each way lit by itself, with dashes that run faster for more.

## Checked
`node --test`, all pass (2026-12-27), for the voice chip: `voicechip`, `architecture`, `sound`, `view`, `counters`, `cards`, `worker`, `displaychip`, `activity`, `memory`. Earlier: `architecture`, `cards`, `choices`, `viewport`, `memory`, `panels`. `verify.py --changed` was not run for the layouts: that is for the merge. Last run: 33 checks passed on `8a33015`.

## Open
- Not checked: Firefox, Safari, a phone, touch, a screen reader; how the panel's own window looks; frame rate on a quiet computer.
- At a phone's width the whole drawing is too small to read without zooming in.

## Where things are
`sim/web/`: `architecture.js` (data, pins, ways, numbers), `drawing.js`, `cards.js`, `viewport.js`, `panels.js`, `choices.js`, `activity.js`,
`windows.js` (puts each panel's body in its own element), the `#built` section and `#notes` of `index.html`, `style.css`.
