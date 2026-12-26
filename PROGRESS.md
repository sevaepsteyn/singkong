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
5. Two riders to begin with: the default **"average male, aged 25"**, and **a male of 6 ft 1 in and 195 lb**.
6. **Simple made-up scaling** for a rider's proportions and values, for now.
7. A better stance (arms out, knees bending with the suspension): liked, but **a future feature**. Write it down.
8. **Recorded rides are switched off in the page for now**: no panel, no bar, no playback. The recording code, its tests and
   the files stay. Write it down as a future feature.

## Plan
Small committed steps, test first where there is a clear right answer.

| Step | What | State |
|---|---|---|
| A | Wheel and rider apart: two part lists; pose, view and saved file take either or both | Done: `model.js` (shared), `wheel.js`, `rider.js`; the two lists together were compared with the old list, number for number |
| B | Riders from a height and a weight (made-up scaling); one engine function gives `Wheel`'s values and the suspension's carried mass. `RIDDEN`, `SPRUNG` and the rides on the 20 versions stay as they are | Done: `sim/engine/rider.js` with `test/rider.test.js` (hand-worked figures, and one ride of each rider on 2.55); the figure in `sim/web/rider.js` |
| C | Page: a choice of rider, a view of the wheel alone, a suspension widget | Next |
| D | A wheel model closer to the S16 Pro, as our own glTF file made by a script in the repository, read by our own loader | Being done |
| E | Recorded rides off in the page; with no firmware the page says so and offers the file chooser | Next |
| F | Documents: `docs/simulator.md`, sources, README, a "Future" list | Next |

## Being done now
**2026-12-26 15:15** Step D: new shapes, the S16 Pro-like wheel in `sim/web/wheel.js`, the model file and its loader.

## Done
- 2026-12-26: main merged into this branch (`b14379e`). The owner answered the eight questions.

## Rules for this branch, from the coordinator
- `web-performance` (`scene.js`, `app.js`, `worker.js`, a new `pace.js`) and `sim-performance` (the engine's core) go into main
  first. Keep changes to `scene.js` and `app.js` small and local. Merge main in when told to; do not rebase.
- **Full runs are on hold:** not `tools/verify.py`, not the whole `sim/engine/test/` folder. Single test files and
  `node --test sim/web/test/` are run. **The full verify is owed** before this branch is merged.
- No browser tool was used so far: what the page looks like is not checked. See "Not checked".

## Not checked
- The page in a browser. Nothing on this branch was looked at yet.

## Where things are
| What | Where |
|---|---|
| The model: parts, groups, poses | `sim/web/model.js` |
| Shapes | `sim/web/shapes.js` |
| Drawing | `sim/web/scene.js` |
| The model as a file | `sim/web/gltf.js` |
| The page and its controls | `sim/web/index.html`, `sim/web/app.js` |
| The live ride | `sim/web/worker.js` |
| The rider's and wheel's physical values | `sim/engine/wheel.js` (`RIDDEN`), `sim/engine/suspension.js` (`SPRUNG`) |
| Tests of the 3D view | `sim/web/test/` |
| What is written about it | `docs/simulator.md`: "Wheel and rider", "Recordings and the 3D view" |

Commands, from the top folder:

    node --test sim/web/test/                                        # the 3D view's own tests: short
    node --test sim/engine/test/rider.test.js                        # one engine test file at a time
    node --test --test-concurrency=3 sim/engine/test/ sim/web/test/  # all the JavaScript tests: minutes. On hold for now
    .venv/bin/python tools/verify.py                                 # everything. On hold for now
    python3 -m http.server 8000 --bind 127.0.0.1                     # then open http://localhost:8000/sim/web/

**Last `verify.py` result on this branch:** none. On main, all 22 checks passed on 2026-12-26 at `e026321`, as main's
`PROGRESS.md` says.
