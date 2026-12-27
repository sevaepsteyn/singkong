# Progress: architecture

The Architecture panel, after the owner's review of it at a window of 1363 x 732 (2026-12-26). Main is merged in at `8ba801d`.

## Plan
1. Every panel: the heading (×, pop-out) stays in sight and only the body scrolls; panels open below the header's real height; the notice clear of both.
2. The drawing keeps its size when a box is clicked; words and choice beside it; the display's chip beside the controller's; zoom and drag.
3. Real buttons on the boxes for the choices, of a fixed screen size, opening the list at the box; boxes reachable by the keyboard.
4. Chips drawn as packages with pins, only pin names the docs give.
5. Live readings on boxes and lines; each direction lit by itself; dashes that move, faster for a higher rate.

## State (2026-12-26 23:16)
Being done now: confirming the review in Chrome and measuring the frame rate before any change. Nothing is changed yet.

## Where things are
`sim/web/architecture.js`, `drawing.js`, `choices.js`, the `#built` section of `index.html`, the panel parts of `style.css`; tests in `sim/web/test/`.
Seen in Chrome with `python3 tools/serve.py 8211` from this worktree.
