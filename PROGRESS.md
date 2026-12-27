# Progress: architecture

Branch `architecture`, worktree `worktrees/architecture`. Earlier pieces (the panel, pop-out windows, choices on the
drawing, the stable default, the Changelog panel) are merged into main. Main (`62d2d43`) was merged back here on 2026-12-26.

## Goal
The owner's words: "in the architecture, if things are one directional like a sensor indicate the direction, also wording
like "our model, from ST's manual" should be something like "emulated STXXX"".

## Plan
1. **Direction:** each link in `sim/web/architecture.js` gets a `flow`, `'one'` (from its first box to its second) or
   `'both'`; `drawing.js` draws an arrowhead at each receiving end. Tests first, checked against the engine and the signals.
2. **Names:** "emulated <part>", with the part only as sure as `docs/` is. What is made up by us does not say "emulated".
3. **Docs:** `docs/simulator.md`, "The Architecture panel".

## Done
- Arrows (`flow` on 36 links) and their tests; every arrow broken or turned on purpose was caught.
- Names, the light sensor's box ("from the Scene", asked by the owner while this went on), and `docs/simulator.md`.

## Being done now (2026-12-26)
- A look in Chrome.

## Next
- Merge main again (it brings the Scene's time following the clock), one full `verify.py --jobs 8`.

## Open or not checked
- The phone box and serial line 1 are being changed on `app-settings`: only the `flow` field is added there.

## Where things are
- `sim/web/architecture.js`, `drawing.js`, `choices.js`, `style.css`, `index.html`; tests `sim/web/test/architecture.test.js`, `choices.test.js`.
- Last full `verify.py` on this branch: before this task.
