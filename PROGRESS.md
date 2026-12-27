# Progress: architecture

The Architecture panel, after the owner's review of it at a window of 1363 x 732 (2026-12-26). Main is merged in at `6a8c58e`.

## State (2026-12-27 01:06)
The review's five points are merged. **Being done now:** cards that stay open, can be dragged and can be popped out, more than one at once; and the owner's fault, an empty dialog on a click on an input box. How it works now: [docs/simulator.md](docs/simulator.md#the-architecture-panel), and
[Where panels lie](docs/simulator.md#where-panels-lie) for all 14 panels.

1. Every panel's heading stays and only the body scrolls; panels open below the header's real height; notices are in a strip at the bottom.
2. The drawing keeps its size; choice and words are in a card at the box; the display's chip is beside the controller's; zoom and drag.
3. A real button on each box with a choice, reached by the keyboard; the lists are written out in the card.
4. Chips drawn as packages, pins named from the docs only.
5. Live numbers on boxes and lines; each way lit by itself, with dashes that run faster for more.

## Checked
Run one file at a time, all pass: `panels`, `choices`, `architecture`, `activity`, `viewport`, `popout`, `banner`, `glass` in `sim/web/test/`; the doc links.
`verify.py --changed` was not run: it is for the merge. What was seen in Chrome, and the frame rates, are in docs/simulator.md.

## Open
- Not checked: Firefox, Safari, a phone, touch, a screen reader; how the panel's own window looks; frame rate on a quiet computer.
- At a phone's width the whole drawing is too small to read without zooming in.

## Where things are
`sim/web/`: `architecture.js` (data, pins, ways, numbers), `drawing.js`, `viewport.js` (new), `panels.js` (new; the panel code that was in `app.js`), `choices.js`, `activity.js`,
`windows.js` (puts each panel's body in its own element), the `#built` section and `#notes` of `index.html`, `style.css`.
