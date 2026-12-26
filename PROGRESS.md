# Progress: 3d-models

Read [AGENTS.md](AGENTS.md) first. The copy on main is newer than the one on this branch: it has a section
"Test first, where it makes sense". Follow main's.

## Goal
Better 3D models for the simulator's page (`sim/web/`): the wheel apart from the rider, and a choice of riders with a
height and a weight. The wording is from main's `PROGRESS.md`. The owner has not said more than that here.

## State on 2026-12-26
- **Nothing is done yet.** The branch has no commits of its own besides this file. It was made from main at `6853094`.
- **It is 6 commits behind main** (`f224339`). Those commits changed `sim/web/app.js`, `scene.js`, `worker.js`,
  `index.html`, added `history.js` and `sound.js`, and changed `AGENTS.md`, the README and main's `PROGRESS.md`.
  `model.js`, `shapes.js`, `gltf.js` and `sim/engine/wheel.js` are the same here as on main.
- **Nothing was uncommitted** in this worktree when these notes were written.
- **Not run:** `tools/verify.py` and the JavaScript tests. The owner has put all full verify runs on hold until the
  `verify-speed` branch is finished.

## Before work starts
1. **Bring this branch up to date with main, after `web-performance` is merged there.** That branch also changes
   `sim/web/`: `scene.js` (a shape drawn many times is handed to WebGL once), `app.js`, `worker.js`, `style.css`, a new
   `pace.js`, and new tests `test/scene.test.js` and `test/pace.test.js`. The agreed merge order on main is
   `web-performance`, `rename-app`, `verify-speed`, then the other branches are brought up to date. Work on `scene.js`
   before that would collide with it.
2. **The owner answers the questions under "Open".**

## Where it starts from
Read on main on 2026-12-26; not run.

- **`sim/web/model.js`** holds the wheel and the rider in one list, `parts()`. Each part has a name, a shape, a colour, a
  place and a group. The groups: `wheel` turns with the tyre; `fork` tilts with the pitch and stays on the axle (the two
  sliders); `shell` also rides up and down on the suspension (body, top, handle, sides, headlight, tail light, two light
  strips, display, pedals); `rider` also leans. `pose(state)` gives one matrix for each group.
- **The wheel** is made of boxes, a ring, a cylinder and rods: about 0.4 m long, the tyre's radius 0.229 m (the one
  KingSong's program works with). It is our own drawing, not a copy of KingSong's design.
- **The rider** is one fixed figure: shoes, shins, thighs, hips, chest, arms, neck, head, helmet. Its sizes are constants
  in `model.js` (`HIP = 0.86`, `SHOULDER = 1.42`, both in metres above the pedal). Worked out from those numbers, the top
  of the helmet is about 1.75 m above the pedals; a test expects it about 1.9 m above the ground.
- **`sim/web/shapes.js`** has five shapes: `box`, `cylinder`, `ring`, `limb`, `ball`.
- **`sim/web/scene.js`** draws every part of the list with one colour each. It picks the light strips, the headlight and
  the tail light out by name to set their colour and glow, and draws the display's dots on the `shell` group.
  The camera looks at a point 0.95 m up; the shadow has a fixed size.
- **`sim/web/gltf.js`** saves the same list as one glTF file, wheel and rider together. Its own header says the format
  was written from memory and the file was not opened in another program.
- **The physics do not know the drawing.** `sim/engine/wheel.js` has one set of values, `RIDDEN`: 8 kg that turn, a
  body of 102 kg (described there as a rider of 80 kg on a wheel of about 30 kg), its centre 0.75 m above the axle,
  inertia 12 kg m², drag 0.4. All but the radius are made up, as the file says. `sim/web/worker.js` makes the wheel from
  `RIDDEN` when a ride starts. `sim/engine/suspension.js` has the 102 kg a second time, in `SPRUNG`.
- **Tests:** `sim/web/test/model.test.js` checks the matrices, the shapes, the parts, the poses and the glTF file.
  The rides on all 20 controller versions (`sim/engine/test/ride.test.js` and others) use the wheel's values.

## Plan: a proposal, not approved by the owner
None of this is decided. It is here so that the owner can change it.

1. **Split the model.** `model.js` gives the wheel's parts and the rider's parts separately. The view, the pose and the
   glTF file take either or both, so the wheel can be shown and saved without a rider.
2. **A rider made from a height.** One function builds the figure from a height in metres, with the limbs in fixed
   proportions. The present figure becomes the default, so the picture does not change until a rider is chosen.
3. **A rider's weight and height feed the physics.** One function in `sim/engine/` turns a rider's weight and height into
   the values `Wheel` needs: the body's mass, the height of its centre of mass above the axle, its inertia, and the drag.
   The default rider must give today's `RIDDEN` values exactly, so that the rides on all 20 versions do not change.
   The suspension's `SPRUNG.mass` comes from the same place.
4. **A choice of riders on the page.** A few named riders, or two sliders. The worker builds the wheel from the choice
   when a ride starts.
5. **Better shapes for the wheel.** Only after the owner says what "better" means: see "Open".
6. **Documents.** `docs/simulator.md`, "Recordings and the 3D view" and "Wheel and rider": what was built, and that the
   riders' values are made up or where they come from. Any source used goes in `docs/sources.md`.

**Tests that would guard it**, written first where there is a clear right answer:
- the default rider gives exactly today's `RIDDEN` and `SPRUNG.mass`;
- the wheel's parts alone hold no part of the rider, and the two lists together are today's list;
- a rider of a given height stands that tall, with feet on the pedals;
- a heavier rider gives a larger body mass and a taller one a higher centre of mass, against values worked by hand;
- the glTF file of the wheel alone is whole;
- the existing shape test (every face looks outward) covers any new shape.

How the page looks cannot be tested this way. It would be looked at in a browser, and the notes would say so.

## Open: questions for the owner
1. **What does "better" mean for the models?** More detail in our own simple shapes, or something close to a real
   S16 Pro's look? `model.js` says the drawing is not a copy of KingSong's design. May it move closer to it?
2. **Made here or brought in?** The page uses no library and no model files; everything is built in code. Should it stay
   so, or may model files (glTF) be loaded? Files from elsewhere need a licence that allows it.
3. **"The wheel apart from the rider": what is it for?** Showing the wheel with no rider on the page, saving them as
   separate files, or only tidier code?
4. **Should the choice of rider change the ride, or only the picture?** If the ride: the rides in the tests on all 20
   versions stay on the default rider, and a different rider is not tested against KingSong's programs unless tests are
   added. Is that enough?
5. **Which riders?** A fixed list (which heights and weights?), or free sliders, and between what limits?
6. **Where do a rider's values come from?** The centre of mass, inertia and drag for a height and weight can be made up
   by simple scaling, or taken from published body measurements. The second needs a source that can be opened and cited;
   none was looked for. Which is wanted?
7. **Rider's stance.** The figure stands stiffly with knees a little bent. Is a better pose wanted (arms out, knees
   bending with the suspension), or only size?
8. **Recorded rides** in `sim/web/rides/` were made with the default rider. Is it enough that they keep showing that one?

## Not checked
- Nothing was run for these notes: no tests, no page in a browser.
- Whether `web-performance`'s change to `scene.js` limits how parts may be drawn (one colour a part, shapes shared)
  was not read in detail.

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
    node --test --test-concurrency=3 sim/engine/test/ sim/web/test/  # all the JavaScript tests: minutes. On hold for now
    .venv/bin/python tools/verify.py                                 # everything. On hold for now
    python3 -m http.server 8000 --bind 127.0.0.1                     # then open http://localhost:8000/sim/web/

**Last `verify.py` result on this branch:** none. On main, all 22 checks passed on 2026-12-26 at `e026321`, as main's
`PROGRESS.md` says.
