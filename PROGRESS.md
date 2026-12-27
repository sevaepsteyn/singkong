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

- Seen in Chrome on port 8153 with 2.54, the emulated display and display 1.13; popped out, read from the page only. Server stopped.
- `worker.test.js` failed on main too since the 33 kg wheel was merged (expected 102 kg on the suspension; it is 80 + 25 = 105 kg): fixed here.

## Being done now (2026-12-26, 21:14)
- Nothing: done, ready to merge.

## Next
- Nothing planned. Merging into main is the coordinator's. Main has uncommitted work on the same page (the Scene's clock, choices that work
  at once, the file chooser's words); it touches other lines of `choices.js`, `index.html` and `docs/simulator.md`.

## Open or not checked
- The phone box and serial line 1 are being changed on `app-settings`: only the `flow` field is added there.

## Where things are
- `sim/web/architecture.js`, `drawing.js`, `choices.js`, `style.css`, `index.html`; tests `sim/web/test/architecture.test.js`, `choices.test.js`.
- Last `verify.py`: `--changed --jobs 8` passed on 2026-12-26 with main `62d2d43` in: all 29 checks chosen, 76 not chosen. No full run on this branch: the owner loosened the rule for now.
