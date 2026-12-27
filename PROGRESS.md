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
| F | Documents | Done: `docs/simulator.md` ("Wheel and rider", "Recordings and the 3D view", "Future", "Not known"), `docs/sources.md` [54] to [56], README, `docs/tools.md` |

## Being done now
**2026-12-26 20:55 Handed over** at the coordinator's word (the agents move to another model). Nothing is running. The
work in hand is the next section; everything in it that is committed is sound, and what is not built is listed.

## In hand: the fall picture and two more riders (2026-12-26)
The owner's words: **"on a fall show the wheel on the side and no rider, also enable no rider and average male rider"**.
The coordinator's reading:
1. After a fall the 3D view shows the wheel lying on its side and no rider. "Stand it up" (main: `stand()` in
   `sim/web/worker.js`, `sim/web/test/stand.test.js`) restarts the wheel upright: the rider comes back then.
2. Two more riders to choose: "No rider" (physics with only the wheel's own mass, the suspension carrying only the shell,
   no figure drawn) and an average man (United States, aged 20 to 29, same source as the woman). The default stays the
   man of 6 ft 1 in and 195 lb. Check that KingSong's program balances the wheel with no rider; say so if it does not.
3. Rules: test first where it fits; documents in `docs/simulator.md`; **one verify run, not two** (when about to run the
   full `verify.py`, skip `--changed`); no push, no merge into main, no co-author lines; report when ready to merge.

**Done and committed (tests pass: `rider.test.js` 11, `sim/web/test/model.test.js` 19):**
- `sim/engine/rider.js`: `RIDERS` is now four, in this order (the tests use the indexes): the man of 6 ft 1 in, the
  average woman, **the average man of 20 to 29 (85.5 kg, 1.758 m: tables 5 and 11 of source [55], which is already in
  `docs/sources.md` and was opened by this branch's agent, so no new source is needed)**, and **No rider (mass 0, height
  0)**. A mass of 0 means no rider everywhere. `ridden()` gives the shell alone for it: 25 kg, centre 0.1 m up,
  0.6 kg m², drag `BODY.shellDrag` = 0.1 (made up). The average man: 110.5 kg, 0.7457 m, 30.59 kg m², drag 0.4145.
- `sim/engine/test/rider.test.js`: those figures by hand; 2.55 carries the three riders; 2.55 with no rider stays
  upright and holds a small push.
- `sim/web/rider.js`: `riderParts()` gives no parts for a rider with no mass.
- `sim/web/model.js`: `lying(state, list)`: a fallen wheel's state for drawing: on its side (roll 1.4 rad, to the side
  it leaned to, right if it fell straight), not pitched, no lean, lifted so that the lowest point of `list` is on the
  road. A wheel that has not fallen comes back as it is. Tested in `model.test.js`.

**Run once by hand, not a test** (`ridden` job, all 20 versions): **with no rider every version stays upright**, and with
the weight put 2° ahead and 3° behind creeps at 0.2 and -0.5 km/h, never tilted more than 0.3°, no fault. The average
man rides on all 20 (2.9 to 3.4 km/h after 3 s on a 2° lean).

**Not done, in order:**
1. **Merge main into this branch, once main's full verify has passed** (the coordinator's condition: see main's
   `PROGRESS.md`, "Last full verify", and `git log main -1`; at 20:53 main was `62d2d43` and its verify was still
   running). Keep this `PROGRESS.md`. Main already has this branch up to `9f77f6b`; the coordinator changed things in
   that merge: `REST` is 0.063 on main (88 mm of travel less 25.2 mm of sag, from the `suspension` branch's linkage),
   `model.test.js`, the sag figures in `docs/simulator.md`, and the model file are main's. Expect conflicts in
   `sim/web/model.js` and `sim/web/test/model.test.js` (this branch added `lying` and tests there): take main's `REST`
   and keep `lying`. The sag test in `rider.test.js` may need main's spring.
2. **The page** (`sim/web/app.js`, after the merge; read `mount()`, `frame()` and the "Stand it up" button there):
   - draw with `lying(state, wheelModel)` in both views (`scene.draw`, `alone.draw`), and when `state.fallen` turns
     true call `scene.show(wheelModel)` (no figure); when it turns false again (stand up, new ride) `mount(rider)`;
   - `mount()` with "No rider": `riderParts` already gives nothing; check `showRider`, `sayRider`, the travel bar and
     saving the glTF file with no rider; the worker takes `{ mass: 0, height: 0 }` through `carrying()` as it is;
   - what the keys do with no rider is open: the lean is the rider's. Simplest: leave them, as a push on the wheel.
   - test first what can be tested without a browser; look at the rest in Chrome (serve with `--bind 127.0.0.1`).
3. **Documents:** `docs/simulator.md`, "Wheel and rider": the two riders in the table (with the sag from main's
   spring), no rider on the 20 versions (run by hand, in the simulator), the fall picture under "Recordings and the 3D
   view"; `docs/sources.md` [55]: its entry says the men's tables "were used for a rider that has since been taken
   out": they are in use again.
4. One full `.venv/bin/python tools/verify.py`, then report to the coordinator.

**Scratch files, outside the repository, may be gone:** `/private/tmp/claude-501/s/201266315565/scratchpad/rides/`:
`norider.mjs` (the 20-version run above: `node norider.mjs <worktree path>`), and the files of the 33 kg work below.

## The 33 kg wheel and the test rides' rider (2026-12-26)
The owner's words: "bring the tests' rider into line with the new riders", "change the wheel's own weight from 30 kg to
33 kg", "keep the US average as the 'average woman'".

| Asked | State |
|---|---|
| The wheel weighs 33 kg | **Done, for the page's riders.** `BODY` in `sim/engine/rider.js`: 8 kg turn, the shell is 25 kg (was 22). The man: 113.5 kg, centre 0.793 m, 35.0 kg m², sag 28.5 mm. The woman: 99.9 kg, 0.670 m, 23.8 kg m², 23.2 mm. The drawing's resting height `REST` went from 53 to 51 mm and the model file was rebuilt |
| The test rides carry the default rider | **Tried, and held back: stopped to report, as told.** `RIDDEN` and `SPRUNG` are the old ones. See below |
| The average woman stays the United States' | Nothing to change. The owner's decision is written in `docs/simulator.md` |

**Why the test rides were held back.** With `RIDDEN` and `SPRUNG` worked out from the default rider, all 20 versions were
run through the ride jobs and compared with the old results. No version dropped the rider or raised a fault, but **2.37
to 2.53 swing their pedals at speed** (2.40: over 2° to 5° each half second from 18 km/h), and the rides behind the
findings move: the pedals begin to come back at 18 to 25 km/h (was 23 to 25), 2.37 to 2.41 reach 40 km/h on a 6° lean
(was 35), 15 of 20 versions beep with the voice on at a 30 km/h setting (none did), 2.37 to 2.41's first beep with the
voice off is at 18.2 km/h (was 19.2). 2.54 and 2.55 ride smoothly. **The inertia alone does it** (12 to 35 kg m², tried on
2.40); the weight, height and drag do not. The page's two riders do the same in the page. All of it is in
`docs/simulator.md`, "Wheel and rider". By the recorded results, `findings.test.js` and `limits.test.js` would fail with
the new values (pedals back before 22.5 km/h; top speed over 37; a voice alarm past 20.8 and 31.2; the first beep of
2.37 to 2.41 outside 19 to 19.5); the tests themselves were not run with them.

**To take it up again:** the change is three lines: in `wheel.js` `export const RIDDEN = ridden(RIDERS[0]).wheel`, in
`suspension.js` `mass: ridden(RIDERS[0]).carried`, each importing `ridden` and `RIDERS` from `rider.js` (which already
takes nothing from them), and the test in `rider.test.js` that now says they are unchanged. The records of the rides
before and after, the script that made them and the half-second traces are outside the repository and may be gone:
`/private/tmp/claude-501/s/201266315565/scratchpad/rides/` (`before.json`, `before-region.json`, `after.json`,
`dump.mjs`, `compare.py`, `trace.mjs`, `derived.diff`). They take about 10 minutes to make again.

**Not touched:** the recorded rides in `sim/web/rides/` and `sim/bluetooth/recording.json` (made with `RIDDEN`, which has
not changed), `sim/bench.js`, the findings in `docs/controller/reference.md`.

## Done since the six steps
- **2026-12-26 14:49: the riders changed.** Default: man, 6 ft 1 in, 195 lb (88.5 kg, 1.854 m). Second: average woman, 20–29
  (74.9 kg, 1.626 m: CDC tables 3 and 9, United States, 2015 to 2018). The average man of 20 to 29 is taken out; the owner
  asked for two. The tests' expected values were changed first and seen to fail. The drawing's resting height went from
  54 to 53 mm for the new default's sag, and the model file was rebuilt. 2.55 carries both: figures in `docs/simulator.md`.
  Looked at in Chrome: her figure at her height, standing on the pedals, and riding forward on a lean.

## Done since the six steps: the merge of main
- **2026-12-26 15:38: main merged in** (`f42717f`). Conflicts only in `docs/simulator.md` and `docs/tools.md`: both sides kept,
  recorded rides stay off in the page. The code merged by itself. **One thing broke:** `sim/web/test/scene.test.js`, new on
  main, took a scene to make its own parts; a scene is now empty until `show(list)` gives it some. The test's scene is
  given the wheel and the rider, and a test of `show()` was added (the wheel alone, the old parts' buffers let go, four
  headlights). A style rule for the bar at the bottom, which is gone, was taken out.
- Sources renumbered [54] to [56].

## Next
1. The coordinator merges this branch into main.
2. The owner looks at the wheel in a browser and says what to change.

## Checked, and how
- **`.venv/bin/python tools/verify.py --jobs 8`: all 69 checks passed** on 2026-12-26 at `f42717f`, in 6.7 min: 23 run, 46
  passed before with the same files. Run again after the last notes: see the bottom of this page.
- `node --test sim/web/test/`: 45 tests pass.
- One file at a time in `sim/engine/test/`: `rider.test.js` (new: 7 tests, about 30 s, with 2.55), `ride.test.js` (the
  20 versions, whose job now takes other wheel values only when given them), `wheel`, `suspension`, `recording`: all pass.
- Step A: the two new lists together were compared with the old `parts()` list, number for number, before any shape changed.
- In Chrome after the merge, with 2.55: both views, both riders riding, the bar moving over the bumps, no errors. The
  computer was busy with the verify run, so the ride was in slow motion (0.1 to 0.6 of real time): its speed was not judged.
- In Chrome before the merge (served to this computer only) with 2.55: the page loads the model file; the wheel was looked at in the Wheel
  panel from four sides; both riders rode; the suspension bar moved over the bumps; a change of rider waits for the next
  ride; with no firmware in reach the page says so and offers the file chooser. No errors in the console.

## Not checked
- How fast the merged page rides in a browser on a quiet computer.
- **How good the likeness to the S16 Pro is.** It is about 45 simple shapes, sized by eye from KingSong's pictures. For the
  owner's eyes.
- The page's riders on the other versions, as tests: 2.55 is tested; all 20 were run once by hand with the man (see above), 2.40 with the woman.
- Saving the glTF file from the page, and opening any of our glTF files in another 3D program.
- Firefox, Safari, a phone.

## Open: for the owner
1. **The test rides' rider.** Three ways on: (a) leave the tests on their own rider, as now; (b) take the default rider's
   weight, height and drag into the tests but keep the inertia at 12: 2.40 rode smoothly so, the other versions were not
   tried; (c) take all of it, accept that 2.37 to 2.53 swing at speed in the simulator, and make the findings' rides
   again, with new numbers in the tests and in `docs/controller/reference.md`. A fourth, larger: a rider whose ankles
   give, so that the pedals do not have to turn all of the rider.
2. **The page's riders swing on 2.37 to 2.53 at speed** today, for the same reason. Leave it, or give the page's riders
   a smaller inertia until the rider is modelled better?
3. **KingSong's page says "32 × 32 Ride Display";** the display program keeps 16 x 16 dots. Written under "Not known".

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
| The test rides' own rider, set by hand | `sim/engine/wheel.js` (`RIDDEN`), `sim/engine/suspension.js` (`SPRUNG`) |
| Tests | `sim/web/test/`, `sim/engine/test/rider.test.js` |
| What is written about it | `docs/simulator.md`: "Wheel and rider", "Recordings and the 3D view", "Future" |

Commands, from the top folder:

    node --test sim/web/test/                                        # the 3D view's own tests: short
    node --test sim/engine/test/rider.test.js                        # one engine test file at a time
    node --test --test-concurrency=3 sim/engine/test/ sim/web/test/  # all the JavaScript tests: minutes. On hold for now
    .venv/bin/python tools/verify.py                                 # everything. On hold for now
    node sim/web/models/build.mjs                                    # after changing sim/web/wheel.js
    python3 -m http.server 8000 --bind 127.0.0.1                     # then open http://localhost:8000/sim/web/

**Last `verify.py` result on this branch:** all 69 checks passed, 2026-12-26 15:38, at `8665ce4`. **Nothing since has had a full run:** `9f77f6b` (the 33 kg wheel) was merged into main at the owner's word without one, and the two commits after it had only their own test files run.
