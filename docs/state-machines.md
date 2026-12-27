# State machines in our own code, and what a model of each found

Much of the simulator's page, its worker and `verify.py` is a state machine that nobody wrote down as one: a few
variables, changed by messages that can arrive in any order. This page lists those machines, with their states and what
moves them, and says what a TLA+ model of each found when TLC [1] tried every order.

**This is about our own code only**: the page (`sim/web/`), its worker, and `tools/verify.py`. KingSong's firmware is not
modelled here. Nothing here is about a real wheel.

How each thing below is known: **model** means TLC found it in the model in `tla/`; **run** means it was then seen in
the real code, in a test or in the page in Chrome; **read** means it was only read in the code. A model is a short copy
of the code made by hand, so a fault found only in a model is a place to look, not a fact about the code.

## What was found
Seven faults in our code, all still there: nothing was repaired. None changes what the simulated wheel does; they are
about what the page shows and about `verify.py`.

| # | Fault | Where | Known by | How likely |
|---|---|---|---|---|
| 1 | After "The chip stopped", "Stand it up" says "Standing it up and switching on…" and then nothing ever happens: the ride's loop has ended and is not started again | `sim/web/worker.js`, `ride()` and `stand()` | model, run (a test) | Only when the simulated chip stops, which is itself a fault |
| 2 | Two changes of rider close together, the first refused (4 km/h or more) and the second taken: the list goes back to the old rider and says "Changing the rider…" for good, while the second rider is on the wheel | `sim/web/app.js`, `swapped()` | model, run (the page) | Needs the second choice before the first answer is back, and the wheel slowing below 4 km/h in between: milliseconds on a quick computer |
| 3 | A key still down when the page's window loses the keyboard, or let go while the keyboard is in a text field, stays down for the page: the power button stays pressed for the wheel, a lean key goes on leaning | `sim/web/app.js`, `keydown`, `keyup`, `hold()` | model, run (the page, with events sent by a script) | Easy: hold a key and switch to another window |
| 4 | App settings: a value put back to what the wheel had all along, within 1.5 s of a change the wheel did not take, is called "The wheel did not take this", though the wheel holds it | `sim/web/remote.js`, `tick()`; `worker.js`, `tell()` | model, run (a test of `remote.js`); the worker's part read | Easy while riding, where most ride settings are refused |
| 5 | Two programs chosen quickly: the ride can start with the one chosen first. For the display it can start with KingSong's program while the list says our model, and nothing on the page says so | `sim/web/app.js`, the `ride` button, `again()`, `chooseDisplay()` | model, run (the page, with one file made slow by a script) | Needs a file that arrives later than the next choice: unlikely by hand from this computer |
| 6 | `verify.py` remembers a pass under the hash of the files as they were when it started. If a file changes before its check runs (the wait for the lock can be many minutes), the pass is remembered for bytes that were never checked | `tools/verify.py`, `main()` | model, read | Needs a change during a run, and then the old bytes again here or in another worktree |
| 7 | A run of `verify.py` in the main folder does not always go ahead of the worktrees' runs: three short gaps | `tools/verify_lib.py`, `Lock` | model, read | Each gap is a few microseconds wide; the cost is that main waits for one more run |

Found on the way, by reading only, not modelled and not tried:
- **The "Music light on the wheel" box can disagree with the wheel** (likely). Its command goes out when the box is
  changed and when a ride with KingSong's display program starts (`sim/web/microphone.js`, `ride()`). A ride starts with
  the wheel switched off, and the worker drops commands for a wheel that has not been started (`worker.js`, `take()`:
  `if (!asleep)`). Nothing sends it again at power-on, so the box can say off while the wheel has the light on.
- If `begin()` fails in the worker, `waiting` stays set and every later message is kept and never taken. The page
  already says "It stopped", and a new ride makes a new worker, so this does no harm.

## What holds
TLC found no way to break these, within the bounds given in `tools/tla_check.py`:

- **The ride's loop:** there is never more than one loop; a turn waits only while the worker is paused; once every
  message is taken, the worker is paused exactly when the page is out of sight.
- **The rider:** once every answer is back, the page knows who is on the wheel.
- **The keys:** the mark on the power button and the level the worker has are always the same.
- **App settings:** once all is quiet, the page knows what the wheel holds.
- **Who holds the wheel:** the charger's cable is in only while the wheel is on its stand; the wheel is never in two of
  stand, ground and hand at once; nobody is on a wheel that is on its stand or tipping onto it; "No rider" is never on
  it; the motor runs only with the power on; a wheel picked up by hand is in that hand, with its rider beside it. These
  hold whatever KingSong's program does, since the model lets the program do anything.
- **`verify.py`:** only one heavy run checks at a time; the lock files are held only by runs that are alive; every run
  that is not killed gets its turn and ends, also when other runs are killed at any moment.

## The machines

### 1. The ride's loop
`sim/web/worker.js`: `onmessage`, `begin()`, `ride()` and its `turn()`, `pause()`, `stand()`. Model: `tla/Ride.tla`.

```mermaid
stateDiagram-v2
    [*] --> Making: the page sends the program
    Making --> Turning: begin() is done, the kept messages are taken
    Turning --> Turning: steps, then asks for the next turn
    Turning --> Waiting: a turn finds the worker paused
    Waiting --> Turning: pause(false), the page is in sight again
    Turning --> Ended: the chip has stopped
    Ended --> Ended: "Stand it up" makes a new chip (fault 1)
```

| State | In the code |
|---|---|
| Making | `waiting` is a list: messages from the page are kept until `begin()` is done |
| Turning | a `turn()` is asked for, by a timer or by `soon()` |
| Waiting | `paused` is true and `resume` holds the turn |
| Ended | `turn()` returned at `board.machine.stopped`: nothing asks for a turn any more |

**Fault 1.** `take()` calls `stand()` for a fallen wheel or a stopped chip. `stand()` makes a new board and runs it for
four seconds, but only `ride()` starts the loop, and `ride()` is called once. TLC's shortest example
(`tools/tla_check.py --trace Ride LoopWhileChipRuns`): the chip stops in a turn; "Stand it up"; the chip is new and no
turn is asked for. Run in the real worker with controller 2.55: `sim/web/test/found.test.js` stops the chip from the
test's host, and after `{ stand: true }` the worker sends "Standing it up and switching on…" and no state in ten
seconds. The model's repair (`Fix`): `stand()` asks for a turn if none is asked for and none waits.

### 2. Who holds the wheel
`sim/web/worker.js`: `handle()`, `upright()`, `stand()`, `supply()`, `swap()`, `mount()`; the flags of
`sim/engine/wheel.js`. Model: `tla/Hold.tla`.

| The wheel is | Flags | Left by |
|---|---|---|
| On its stand, off or on | `parked` | Space or "Stand it up" (not with the cable in): a hand raises it |
| In a hand, being raised or held | `held`, `raising`, `picked` | the program balances and the motor is calm: the rider steps on. The lift switch: the hand lets go |
| Balanced by the motor, the rider on it | `driven`, `aboard` | the lift switch at a standstill: the rider steps off. A fall. Power off at a standstill: a hand takes it |
| Balanced by the motor with "No rider" | `driven`, no `aboard` | a rider chosen below 4 km/h steps on |
| Tipping back onto its stand | `loose` | it reaches the stand; or a hand raises it |
| On the ground | `fallen` | "Stand it up": a new start |

The program and the physics are not in the model: in each step the program may start or stop the motor or switch off,
and the wheel may come to rest, park or fall, in any way the worker's code allows. One rule is taken from the program:
it does not start the motor while the lift switch is held.

Two things fail in the model and are not faults:
- **A ride without its rider** (`NoRideWithoutItsRider`). The worker's code allows this: the rider steps off for the
  lift switch, the wheel starts to tip back, the program starts the motor again before it reaches the stand, and now
  balances the wheel with the rider beside it. The page would say "Riding. Lean with the arrow keys", the keys would do
  nothing, and neither Space nor "Stand it up" would put the rider on; only the lift switch again. Whether it happens
  is up to the program. Run with controller 2.55 (`found.test.js`): with the switch let go at once and 0.3 s after the
  rider stepped off, the program does not start the motor again and the wheel parks. Not tried: other versions, other
  ways for the program to stop and start the motor.
- **`raising` stays set** when the lift switch takes the hand away while it raises the wheel (`RaisingHandHolds`).
  Nothing reads it until a hand holds the wheel again, and `upright()` and `stand()` set it anew: harmless.

### 3. Changing the rider
`sim/web/app.js`: `changeRider()`, `swapped()`; `sim/web/worker.js`: `swap()`. Model: `tla/Swap.tla`.

The page asks; the worker changes the rider only below 4 km/h and answers `{ rider, done }`; on a refusal the page puts
its list back to the rider who is on the wheel. Three values are in play: the rider the list shows, the rider the page
takes to be on the wheel, and the worker's rider.

**Fault 2.** A refusal puts the list back whatever was chosen since. TLC's example: rider b is chosen at speed and
refused; rider c is chosen before that answer is back; the wheel slows; c is taken; the page hears "b refused" and puts
the list back to a, then hears "c done". The list shows a, c is on the wheel, and the page says "Changing the rider…"
with nothing on its way. Run in the page in Chrome on 2026-12-26 (controller 2.55): the worker's answers were kept back
by a script until both were given, then handed to the page in order. "Average male" was refused at 47 km/h, "No rider"
taken at 2.6 km/h; afterwards the list showed "Average female" with her weight and "Changing the rider…", with nobody
on the wheel. The model's repair: number the requests, and act on a refusal only if it answers the last one.

### 4. Keys and held buttons
`sim/web/app.js`: `keydown`, `keyup`, `hold()`, `steer()`. Model: `tla/Keys.tla`.

Three copies of "is the key down": the finger, the page's `keys` set with the `held` mark on the button, and the
button's level in the worker. The page hears a key's "up" only while its window has the keyboard, and it drops both
events while the keyboard is in a text field.

**Fault 3.** TLC's example: P goes down; the keyboard moves to a text field; P comes up and the page drops the event.
The same with another window in place of the field. Run in the page in Chrome with events sent by a script (real key
presses were not tried): after `keydown` P, a `blur` of the window and a `keyup` in the rider's weight field, the power
button still had its `held` mark; the next press of P sent nothing, as the page took the button to be down, and only
its release let go. What KingSong's program does with a power button held that long was not looked at. Pop-out windows
already let every key go when they lose the keyboard (`sim/web/windows.js`); the page's own window does not. The
model's repair: the same for the page's window, and a key's "up" heard in a text field too.

### 5. A setting in the App settings panel
`sim/web/remote.js`: `Remote`; `sim/web/worker.js`: `tell()`. Model: `tla/Remote.tla`.

```mermaid
stateDiagram-v2
    [*] --> Known
    Known --> Sent: the control is changed
    Sent --> Known: the worker reports that value
    Sent --> Refused: 1.5 s of the wheel's time without it
    Refused --> Sent: the control is changed
    Sent --> Sent: changed again
```

The worker reads the wheel's memory ten times a second and reports only when it differs from its last report.

**Fault 4.** A value that is the wheel's own is never reported again, so a change back to it can only time out.
TLC's example: the wheel holds a; b is sent, then a; the program takes both (or neither); nothing differs from the last
report; 1.5 s later a is called refused. `found.test.js` shows it in `remote.js`: ride mode 0, set to 1 and back to 0
half a second later, then `word('mode')` is `'refused'`. That the worker sends no new report then was read in `tell()`,
not run. The model's repair: before calling a change refused, compare it with what the page knows the wheel holds.

### 6. Choosing the programs
`sim/web/app.js`: the `ride` button, `again()`, `chooseDisplay()`, `startLive()`. Model: `tla/Choices.tla`.

Each choice fetches a file and goes on when it has come. Nothing says which fetch was asked for last.

**Fault 5.** Run in the page in Chrome with one file held back 2.5 s by a script:
- Controller: 2.54 chosen (slow), then 2.53. The page ended with 2.53 in the list and 2.54 riding. It says so:
  "Chosen: 2.53. It applies from the next new ride."
- Display: KingSong's program chosen (slow), then our model again. A ride with our model started, then a second ride
  with KingSong's display program (28,236 bytes given to the worker), while the list said our model and the note under
  the drawing was empty.

While a display file is on its way, a ride started for another reason is also labelled with the new choice and runs
the old; that passes when the file comes. The model's repair: use an answer only if it answers the last choice.

### 7. A run of `verify.py`
`tools/verify.py`: `main()`; `tools/verify_lib.py`: `Lock`, `Hashes`, `Passes`. Model: `tla/VerifyLock.tla`, with one run
in the main folder, two in worktrees, one change to the files, and any run killed at any moment.

```mermaid
stateDiagram-v2
    [*] --> Hashed: the files are hashed, earlier passes are looked up
    Hashed --> Checking: the lock is free
    Hashed --> Waiting: another run holds it
    Waiting --> Waiting: try again every second
    Waiting --> Checking: the lock is free, and no first run waits
    Checking --> Done: passes are remembered, the lock is let go
```

**Fault 6.** The keys are made at the start (`keys = {...}` in `main()`), the checks run after the wait, and
`passes.record(c.name, keys[c.name], ...)` uses the key from the start. TLC's example: hash; a file changes; the check
runs on the new bytes and passes; the pass is remembered under the old bytes' hash. The choice of what to skip
("passed before with the same files") is made at the same early moment. Passes are shared by all worktrees, by the
bytes of files. Read in the code, not run. The model's repair: hash again when the checks have run, and remember a
pass only if both hashes are the same.

**Fault 7.** A worktree's run can take the lock while a run in the main folder waits for it:
1. Between the main run's failed try for the lock and its mark on the second file (`attempt()`, then `announce()`).
2. Between `take(wait=False)`, which lets the mark go, and the waiting `take()` that sets it again.
3. If a worktree's run is trying the second file (`passed_over()`) at the moment the main run wants to mark it, the
   main run stays unmarked until its next try, a second later.

Read in the code and found in the model; not run. The lock itself is sound: see "What holds".

### Read, not modelled
| Machine | Where | States |
|---|---|---|
| The phone link | `sim/bluetooth/link.js`, `sim/web/radio.js` | off, connecting, connected, phone, no helper. Every socket event is dropped unless it is from the link's present socket |
| The queue into the wheel's Bluetooth line | `sim/bluetooth/inbox.js` | free or busy until a time; emptied at each power-on |
| Kept chips | `sim/web/chips.js` | kept and whole, or made anew; a slow or failing store costs time, never a ride |
| Pop-out windows | `sim/web/windows.js` | each panel in the page or in a window of its own |

Nothing wrong was seen in these while reading.

## Repeat it
| Task | Command |
|---|---|
| Check every model: what should hold holds, and each fault is still found | `python3 tools/tla_check.py` |
| TLC's shortest example of one fault | `python3 tools/tla_check.py --trace Swap ListShowsTheRider` |
| The same model with its repair | `python3 tools/tla_check.py --trace Swap ListShowsTheRider --fixed` |
| Faults 1 and 4 and the ride without its rider, in the real code | `node --test sim/web/test/found.test.js` |

`tla_check.py` runs each property twice where the model has a repair: as the code is, and with `Fix = TRUE`. It passes
while TLC finds each fault as the code is and none with the repair. `verify.py` runs it as "TLA+ models" when TLC is
there: see [tools.md](tools.md#tla-models). The two tests of faults in `found.test.js` are marked `todo`: they fail,
and that does not fail the run. When a fault is repaired, take the mark away, and bring `tla_check.py` and this page up
to date.

## Not known
- Whether any of this matters on KingSong's own parts: not looked at.
- Fault 3 with real key presses, and what the program does with a power button held for long.
- Fault 6 and 7 in a real run of `verify.py`.
- Whether the music-light box really disagrees with the wheel (read only).
- Whether a controller version other than 2.55 starts the motor again on a wheel that tips back with its rider beside it.
- The bounds are small: at most four page messages after the first, three changes of rider, three settings sent, three
  choices, three runs of `verify.py` and one change of the files. A fault that needs more is not found.
- Time is not in the models. Where the code waits (1.5 s for a setting, a second between tries for the lock), the model
  lets the wait end only when everything else has arrived, or at any moment.

## Source
1. [TLA+ tools](https://github.com/tlaplus/tlaplus) 1.7.4 (TLC 2.19), Microsoft Corporation and contributors; MIT. [93] in [sources.md](sources.md#tools).
