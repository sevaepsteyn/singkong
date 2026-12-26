# Progress: 3d-models

Read [AGENTS.md](AGENTS.md) first.

## Goal
Better 3D models for the simulator's page (`sim/web/`): the wheel apart from the rider, and a choice of riders with a
height and a weight. The owner's answers below say what that means.

## The owner's answers (2026-12-26)
1. The wheel's model: **closer to a real S16 Pro.**
2. **Our own model files**, loaded by the page with our own small loader; no packages. **The suspension must move** in the
   model; a small suspension widget is welcome.
3. Wheel and rider apart in the code, **an extra view of the wheel alone**, and **riders that can be changed**.
4. **The chosen rider changes the ride's physics**, not only the picture.
5. Two riders. First answer: the default "average male, aged 25", and a male of 6 ft 1 in and 195 lb. **Changed by the
   owner later on 2026-12-26: the default is the man of 6 ft 1 in and 195 lb, the second an average woman aged 20 to 29.**
6. **Simple made-up scaling** for a rider's proportions and values, for now.
7. A better stance (arms out, knees bending with the suspension): liked, but **a future feature**. Write it down.
8. **Recorded rides are switched off in the page for now**: no panel, no bar, no playback. The recording code, its tests and
   the files stay. Write it down as a future feature.

## Plan
All six steps are done and committed. Nothing is pushed or merged.

| Step | What | State |
|---|---|---|
| A | Wheel and rider apart | Done: `sim/web/model.js` (shared sizes, colours, pose), `wheel.js`, `rider.js`. The view, the pose and the glTF writer take either list or both |
| B | Riders from a height and a weight; the engine gives `Wheel`'s values and the suspension's load | Done: `sim/engine/rider.js`, `test/rider.test.js`. `RIDDEN`, `SPRUNG` and the rides on the 20 versions are unchanged |
| C | Page: choice of rider, view of the wheel alone, suspension bar | Done: the Rider and Wheel panels, the bar in the Suspension panel (`gauge.js`) |
| D | A wheel like the S16 Pro, as our own model file with a loader | Done: drawn in `wheel.js`, written by `models/build.mjs` to `models/s16-pro.gltf`, read by `read()` in `gltf.js`. New shapes: prism, arc, coil. A spring that moves |
| E | Recorded rides off in the page | Done. The recording code, tests and files stay |
| F | Documents | Done: `docs/simulator.md` ("Wheel and rider", "Recordings and the 3D view", "Future", "Not known"), `docs/sources.md` [52] to [54], README, `docs/tools.md` |

## Being done now
**2026-12-26 14:49** Nothing. The riders were changed as the owner asked (below) and committed; waiting for the coordinator: the
merge of main, then the full verify.

## Done since the six steps
- **2026-12-26 14:49: the riders changed.** Default: man, 6 ft 1 in, 195 lb (88.5 kg, 1.854 m). Second: average woman, 20–29
  (74.9 kg, 1.626 m: CDC tables 3 and 9, United States, 2015 to 2018). The average man of 20 to 29 is taken out; the owner
  asked for two. The tests' expected values were changed first and seen to fail. The drawing's resting height went from
  54 to 53 mm for the new default's sag, and the model file was rebuilt. 2.55 carries both: figures in `docs/simulator.md`.
  Looked at in Chrome: her figure at her height, standing on the pedals, and riding forward on a lean.

## Next
1. **Merge main into this branch when the coordinator says so** (do not rebase). Expect conflicts in `sim/web/scene.js`,
   `app.js`, `worker.js` and `style.css`. What this branch changed there:
   - `scene.js`: parts are no longer made in the constructor; `show(list)` loads them. `aim` replaces the fixed 0.95 m the
     camera looks at. A headlight is any part whose name ends in "headlight".
   - `app.js`: recorded rides taken out (`open`, `listRides`, the bar's handlers, the `recording` branch of `frame`);
     the model file is loaded at the top; a second `Scene` for the Wheel panel; the rider section; `showTravel`.
   - `worker.js`: the wheel and the suspension's load come from `ridden(data.rider)` when a ride starts.
   - `style.css`: the rules for the ride list and the bottom bar are gone; rules for the wheel view and the travel bar added.
2. **Run the full verify:** `.venv/bin/python tools/verify.py`. **It is owed.** It was not run on this branch.
3. The owner looks at the wheel in a browser and says what to change.

## Rules for this branch, from the coordinator
- Keep changes to `scene.js` and `app.js` small and local. Merge main in when told to; do not rebase.
- **Full runs are on hold:** not `tools/verify.py`, not the whole `sim/engine/test/` folder.

## Checked, and how
- `node --test sim/web/test/`: 39 tests pass (2026-12-26 14:49, after the change of riders).
- One file at a time in `sim/engine/test/`: `rider.test.js` (new: 7 tests, about 30 s, with 2.55), `ride.test.js` (the
  20 versions, whose job now takes other wheel values only when given them), `wheel`, `suspension`, `recording`: all pass.
- Step A: the two new lists together were compared with the old `parts()` list, number for number, before any shape changed.
- In Chrome (served to this computer only) with 2.55: the page loads the model file; the wheel was looked at in the Wheel
  panel from four sides; both riders rode; the suspension bar moved over the bumps; a change of rider waits for the next
  ride; with no firmware in reach the page says so and offers the file chooser. No errors in the console.

## Not checked
- **`tools/verify.py` and the whole engine test folder.** On hold; owed.
- **How good the likeness to the S16 Pro is.** It is about 45 simple shapes, sized by eye from KingSong's pictures. For the
  owner's eyes.
- The other 19 controller versions with the new riders: only 2.55 was tried.
- Saving the glTF file from the page, and opening any of our glTF files in another 3D program.
- Firefox, Safari, a phone. The page in a browser after the coming merge of main.

## Open: for the owner
1. **Which "average 20-29 female"?** Taken: United States, women aged 20 to 29, 2015 to 2018 (CDC): 74.9 kg, 162.6 cm.
   Another country's figures are a two-number change in `sim/engine/rider.js`. One figure is drawn for both riders, in
   two sizes: hers is not a woman's shape.
2. **The page's ride is now not the tests' ride.** The riders' made-up scaling gives 2.8 and 1.9 times the inertia of the test
   rides' rider. 2.55 rides both. Should the tests' rider be brought into line later, or left?
3. **The wheel's own weight** stays at the made-up 30 kg. A review gives 33 kg for the S16; KingSong's page gives none.
4. **KingSong's page says "32 × 32 Ride Display";** the display program keeps 16 x 16 dots. Written under "Not known".
5. Sources are numbered [52] to [54] because the `bluetooth` branch was using 41 to 51.

## Future, written in `docs/simulator.md`
A better stance (arms out, knees bending with the suspension); recorded rides in the page again; more riders.

## Where things are
| What | Where |
|---|---|
| Sizes, colours, groups, poses shared by both models | `sim/web/model.js` |
| The wheel's drawing; its model file and the script that writes it | `sim/web/wheel.js`; `sim/web/models/s16-pro.gltf`, `models/build.mjs` |
| The rider's figure | `sim/web/rider.js` |
| Shapes | `sim/web/shapes.js` |
| Drawing | `sim/web/scene.js` |
| Writing and reading glTF | `sim/web/gltf.js` |
| The page and its controls; the travel bar | `sim/web/index.html`, `sim/web/app.js`; `sim/web/gauge.js` |
| The live ride | `sim/web/worker.js` |
| Riders and what they make of the wheel's values | `sim/engine/rider.js` |
| The test rides' values, unchanged | `sim/engine/wheel.js` (`RIDDEN`), `sim/engine/suspension.js` (`SPRUNG`) |
| Tests | `sim/web/test/`, `sim/engine/test/rider.test.js` |
| What is written about it | `docs/simulator.md`: "Wheel and rider", "Recordings and the 3D view", "Future" |

Commands, from the top folder:

    node --test sim/web/test/                                        # the 3D view's own tests: short
    node --test sim/engine/test/rider.test.js                        # one engine test file at a time
    node --test --test-concurrency=3 sim/engine/test/ sim/web/test/  # all the JavaScript tests: minutes. On hold for now
    .venv/bin/python tools/verify.py                                 # everything. On hold for now
    node sim/web/models/build.mjs                                    # after changing sim/web/wheel.js
    python3 -m http.server 8000 --bind 127.0.0.1                     # then open http://localhost:8000/sim/web/

**Last `verify.py` result on this branch:** none: it is owed. On main, all 22 checks passed on 2026-12-26 at `e026321`, as main's
`PROGRESS.md` says.
