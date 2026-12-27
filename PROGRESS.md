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
**2026-12-26 18:45 Paused** at the coordinator's word (the owner is near a usage limit). Nothing is running.

**Where it stopped:** step 1 of the plan below is done, steps 2 to 8 are not started. **No value and no code is changed
yet:** the wheel is still 30 kg, `RIDDEN` and `SPRUNG` are the old ones, every test is as it was at `3d640b5`. Nothing is
half-done in any file of the repository.

**Step 1's result is outside the repository** and may be gone after a restart:
`/private/tmp/claude-501/s/201266315565/scratchpad/rides/before.json` (what the jobs `ridden`, `tiltback`, `turned`,
`equipped` and `limited` with the four rides `voiced`, `beeping`, `low`, `dropped` of `limits.test.js` return on the 20
versions, old values), written by `dump.mjs` beside it. The `region` ride was left out by mistake. If the file is gone,
make it again before changing anything: a short script that calls `each(jobs, name, how)` from
`sim/engine/test/versions.js` for each of those and writes the results as JSON. It takes about 12 minutes.

**The next three steps:**
1. Add the `region` ride to the record of the old values (and make the record again if it is gone).
2. Plan steps 2 and 3: the failing test in `rider.test.js`, then the 25 kg shell in `rider.js` with `RIDDEN` and
   `SPRUNG.mass` worked out from the default rider. `rider.js` must stop importing `wheel.js` first (a circle otherwise).
   The last test in `rider.test.js` says "the rider must change the ride" against the plain ride: with the default rider
   in the plain ride that holds for the woman only.
3. Plan step 4: record again, compare version by version, and stop and report if any version rides badly.

**Worked by hand for the new values, to be checked again:** the man on a 25 kg shell: 113.5 kg, centre about 0.7926 m up,
inertia about 34.99 kg m^2 (the test rides have 12 now), drag 0.43303, sag about 28.5 mm (so `REST` about 0.051).

### The owner's words (2026-12-26)
- "bring the tests' rider into line with the new riders"
- "change the wheel's own weight from 30 kg to 33 kg"
- "keep the US average as the 'average woman'": nothing to change; written where the choice is described.

### Plan
1. Record what the ride jobs return on the 20 versions with the old values (a script outside the repository).
2. Test first: `rider.test.js` asks for a 25 kg shell, and for `RIDDEN` and `SPRUNG` to be what `ridden()` makes of the
   default rider. See it fail.
3. `sim/engine/rider.js` holds the wheel's own values and takes nothing from `wheel.js`; `RIDDEN` in `wheel.js` and
   `SPRUNG.mass` in `suspension.js` are worked out from it. 33 kg = 8 kg turning (kept) + 25 kg shell (was 22).
4. Record the same jobs again and compare, version by version. For each test whose numbers change: is the behaviour the
   same, or did it move? **If a version rides badly with the new values, stop and report; do not tune.**
5. Run each test file that rides, one at a time; change expected values only after looking at them.
6. The drawing's resting height (`REST` in `sim/web/model.js`) for the new sag; rebuild the model file; the page's tests.
7. Documents: the table in `docs/simulator.md`, every finding that gives a number from a ride and repeats of it.
8. `verify.py --changed`, then the whole `verify.py`.

### What depends on `RIDDEN` and `SPRUNG`
| What | Where |
|---|---|
| The values | `sim/engine/wheel.js` (`RIDDEN`), `sim/engine/suspension.js` (`SPRUNG`), `sim/engine/rider.js` (`BODY` spreads `RIDDEN`) |
| Ride jobs, all `new Wheel(RIDDEN)` | `sim/engine/test/jobs.js`: `ridden`, `tiltback`, `turned`, `equipped`, `limited`, `translated`, `bothWays` |
| Tests that use those jobs | `ride`, `findings`, `limits`, `turning`, `shown`, `translate`, `rider` in `sim/engine/test/` |
| Other programs | `sim/bench.js`, `sim/record.mjs` (rides in `sim/web/rides/`), `sim/bluetooth/live.mjs`, `sim/bluetooth/record.mjs` (`recording.json`, `test/bridge.test.js`) |
| The page | `sim/web/worker.js`, `sim/web/app.js`, `sim/web/test/counters.test.js`, `sim/web/model.js` (`REST`), the model file |
| Documents | `docs/simulator.md` ("Wheel and rider", "Made up", "Speed of a ride"), `docs/controller/reference.md` ("What simulated rides showed"), README |
| Python | No copy found |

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
- The other 19 controller versions with the new riders: only 2.55 was tried.
- Saving the glTF file from the page, and opening any of our glTF files in another 3D program.
- Firefox, Safari, a phone.

## Open: for the owner
1. **Which "average 20-29 female"?** Taken: United States, women aged 20 to 29, 2015 to 2018 (CDC): 74.9 kg, 162.6 cm.
   Another country's figures are a two-number change in `sim/engine/rider.js`. One figure is drawn for both riders, in
   two sizes: hers is not a woman's shape.
2. **The page's ride is now not the tests' ride.** The riders' made-up scaling gives 2.8 and 1.9 times the inertia of the test
   rides' rider. 2.55 rides both. Should the tests' rider be brought into line later, or left?
3. **The wheel's own weight** stays at the made-up 30 kg. A review gives 33 kg for the S16; KingSong's page gives none.
4. **KingSong's page says "32 × 32 Ride Display";** the display program keeps 16 x 16 dots. Written under "Not known".
5. Sources are numbered [54] to [56] because the `bluetooth` branch uses 41 to 53.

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

**Last `verify.py` result on this branch:** all 69 checks passed, 2026-12-26 15:38, after the merge of main and these notes.
