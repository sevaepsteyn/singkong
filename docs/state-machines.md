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
Seven faults in our code, and an eighth by reading. **All are repaired (2026-12-27)**; none is open. None changed what
the simulated wheel does; they were about what the page shows and about `verify.py`.

| # | Fault, as it was | Where it was | Known by | How it was repaired |
|---|---|---|---|---|
| 1 | After "The chip stopped", "Stand it up" said "Standing it up and switching on…" and then nothing ever happened: the ride's loop had ended and was not started again. Later the corner's button did not even offer it: it said Park | `sim/web/worker.js`, `ride()` and `take()`; `sim/web/corner.js` | model, run (a test) | `take()` starts the loop again when there is a new chip. The worker tells the page that the chip stopped (`halted`), and the button says Reset. A chip that stopped on the stand is replaced too |
| 2 | Two changes of rider close together, the first refused (4 km/h or more) and the second taken: the list went back to the old rider and said "Changing the rider…" for good, while the second rider was on the wheel | `sim/web/app.js`, `swapped()` | model, run (the page) | The changes are numbered (`sim/web/newest.js`), and a refusal counts only if it answers the newest |
| 3 | A key still down when the page's window lost the keyboard, or let go while the keyboard was in a text field, stayed down for the page: the power button stayed pressed for the wheel, a lean key went on leaning | `sim/web/app.js`, `keydown`, `keyup`, `hold()` | model, run (the page, with events sent by a script) | Repaired before, by another change: `letGo()` in `app.js` and `sim/web/held.js`. Nothing was left to do |
| 4 | Wheel settings: a value put back to what the wheel had all along, within 1.5 s of a change the wheel did not take, was called "The wheel did not take this", though the wheel held it | `sim/web/remote.js`, `tick()` | model, run (a test) | `tick()` compares the value with what the wheel holds before it calls it refused |
| 5 | Two programs chosen quickly: the ride could start with the one chosen first. For the display it could start with KingSong's program while the list said our model, and nothing on the page said so | `sim/web/app.js`, the `ride` button, `again()`, `chooseDisplay()` | model, run (the page, with one file made slow by a script) | The choices are numbered, of the controller and of the display apart, and a file that is not the newest one's is dropped |
| 6 | `verify.py` remembered a pass under the hash of the files as they were when it started, also if a file changed before its check ran | `tools/verify.py`, `main()` | model, read | Repaired before, by another change: `timed()` hashes the files just before and just after each check, and the checks are chosen anew after the wait |
| 7 | A run of `verify.py` in the main folder did not always go ahead of the worktrees' runs: three short gaps | `tools/verify_lib.py`, `Lock` | model, read; two of the gaps run (tests) | It marks its place before its first try and keeps it; a worktree's run holds the second file while it tries the lock |
| 8 | The "Music light on the wheel" box could disagree with the wheel: the worker drops commands for a wheel that is off, and every ride starts so. The box said off while the wheel had the light on | `sim/web/microphone.js`, `ride()` | read, then run (2.55 in the worker: sent before power-on, the setting stayed on; sent 0 to 3 s after it, it went off) | The box keeps what was asked for while the wheel is off, and sends it half a second after power-on (`wheel()`). Run in the page in Chrome: nothing sent while off, one command after power-on, and the wheel's memory then said off |

Found on the way, by reading only, and left as it is: if `begin()` fails in the worker, `waiting` stays set and every
later message is kept and never taken. The page already says "It stopped", and a new ride makes a new worker, so this
does no harm.

## What holds
TLC found no way to break these, within the bounds given in `tools/tla_check.py`:

- **The ride's loop:** there is never more than one loop; a turn waits only while the worker is paused; once every
  message is taken, the worker is paused exactly when the page is out of sight.
- **A chip that runs has a loop** (since the repair of fault 1), and "Standing it up…" always ends.
- **The rider:** once every answer is back, the page knows who is on the wheel, and the list shows that rider.
- **The keys:** the mark on the power button and the level the worker has are always the same; with no finger on a key,
  no key is down for the page.
- **Wheel settings:** once all is quiet, the page knows what the wheel holds, and calls no value refused that it holds.
- **The programs:** once every file has come, the ride runs the controller program in the list, and the page says rightly
  which display it has.
- **Who holds the wheel:** the charger's cable is in only while the wheel is on its stand; the wheel is never in two of
  stand, ground and hand at once; nobody is on a wheel that is on its stand or tipping onto it; "No rider" is never on
  it; the motor runs only with the power on; a wheel picked up by hand is in that hand, with its rider beside it. These
  hold whatever KingSong's program does, since the model lets the program do anything.
- **`verify.py`:** only one heavy run checks at a time; the lock files are held only by runs that are alive; every run
  that is not killed gets its turn and ends, also when other runs are killed at any moment; a pass is remembered only for
  files that were checked; no worktree's run takes the lock while a run in the main folder waits for it.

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
    Ended --> Turning: "Reset" makes a new chip
```

| State | In the code |
|---|---|
| Making | `waiting` is a list: messages from the page are kept until `begin()` is done |
| Turning | a `turn()` is asked for, by a timer or by `soon()` |
| Waiting | `paused` is true and `resume` holds the turn |
| Ended | `ended` is true: `turn()` returned at `board.machine.stopped`, and nothing asks for a turn until there is a new chip |

**Fault 1, as it was.** `take()` calls `stand()` for a fallen wheel or a stopped chip. `stand()` makes a new board and
runs it for four seconds, but only `ride()` started the loop, and `ride()` was called once. TLC's shortest example
(`tools/tla_check.py --trace Ride LoopWhileChipRuns --old`): the chip stops in a turn; "Stand it up"; the chip is new and
no turn is asked for. **Now** `take()` calls `ride()` again if the loop has ended and the chip is a new one, whichever
message made it. Two things more were in the way, found while repairing: the corner's button chose its words from the
wheel's last state and offered Park for a chip that stopped while riding; and for a wheel on its stand "Stand it up" only
raised the wheel and made no new chip. With the charger's cable in, Reset waits until it is out. Run in the real worker
with controller 2.55, riding and on the stand: `sim/web/test/found.test.js` stops the chip from the test's host.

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

**Fault 2, as it was.** A refusal put the list back whatever was chosen since. TLC's example: rider b is chosen at speed
and refused; rider c is chosen before that answer is back; the wheel slows; c is taken; the page hears "b refused" and
puts the list back to a, then hears "c done". The list showed a, c was on the wheel, and the page said "Changing the
rider…" with nothing on its way. It was run in the page in Chrome on 2026-12-26 (controller 2.55), with the worker's
answers kept back by a script. **Now** each request has a number, which the worker gives back with its answer
(`sim/web/newest.js`, `answered()`): a refusal that is not the newest one's does nothing, since that answer is still to
come. A "done" always counts, as that rider is on the wheel. Tests: `newest.test.js`, and `swap.test.js` for the worker.
In the page in Chrome (2026-12-27), with the first answer replaced by a late refusal from a script, the list kept the second.

### 4. Keys and held buttons
`sim/web/app.js`: `keydown`, `keyup`, `hold()`, `steer()`. Model: `tla/Keys.tla`.

Three copies of "is the key down": the finger, the page's `keys` set with the `held` mark on the button, and the
button's level in the worker. The page hears a key's "up" only while its window has the keyboard. While the keyboard is
in a text field, the page takes a key's "up" but not its "down".

**Fault 3, as it was.** TLC's example: P goes down; the keyboard moves to a text field; P comes up and the page drops
the event. The same with another window in place of the field. It was run in the page in Chrome with events sent by a
script (real key presses were not tried). **Now**, by a change made on its own (`sim/web/held.js`, `held.test.js`): the
page lets every key and both held buttons go when its window loses the keyboard or is out of sight (`letGo()`), and
with Cmd, Ctrl or Alt; and a key's "up" is heard in a text field too. Read again on 2026-12-27: `letGo()` covers the
power and lift buttons, also when they are held with the mouse.

### 5. A setting in the Wheel settings panel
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

**Fault 4, as it was.** A value that is the wheel's own is never reported again, so a change back to it could only time
out. TLC's example: the wheel holds a; b is sent, then a; the program takes both (or neither); nothing differs from the
last report; 1.5 s later a is called refused. **Now** `tick()` compares the value with what the page knows the wheel
holds, before it calls it refused. `found.test.js` shows it in `remote.js`: ride mode 0, set to 1 and back to 0 half a
second later. That the worker sends no new report then was read in `tell()`, not run.

### 6. Choosing the programs
`sim/web/app.js`: the `ride` button, `again()`, `chooseDisplay()`, `startLive()`. Model: `tla/Choices.tla`.

Each choice fetches a file and goes on when it has come. Each has a number, and only the newest one's file is used.

**Fault 5, as it was.** Nothing said which fetch was asked for last. Run in the page in Chrome with one file held back
2.5 s by a script:
- Controller: 2.54 chosen (slow), then 2.53. The page ended with 2.53 in the list and 2.54 riding. It says so:
  "Chosen: 2.53. It applies from the next new ride."
- Display: KingSong's program chosen (slow), then our model again. A ride with our model started, then a second ride
  with KingSong's display program (28,236 bytes given to the worker), while the list said our model and the note under
  the drawing was empty.

While a display file is on its way, a ride started for another reason is also labelled with the new choice and runs
the old; that passes when the file comes. **Now** the choices are numbered, of the controller and of the display apart
(`sim/web/newest.js`), and a file that is not the newest one's is dropped. A program chosen while the first ride's
is still on its way starts too: before, neither did. Run in
the page in Chrome on 2026-12-27, with files held back 2.5 s: 2.54 then 2.53 gave one ride, with 2.53; KingSong's
display then our model gave one ride, with our model; display 1.11 then 1.12 gave one ride, with 1.12.

### 7. A run of `verify.py`
`tools/verify.py`: `main()`; `tools/verify_lib.py`: `Lock`, `Hashes`, `Passes`. Model: `tla/VerifyLock.tla`, with one run
in the main folder, two in worktrees, one change to the files, and any run killed at any moment.

```mermaid
stateDiagram-v2
    [*] --> Chosen: the files are hashed, earlier passes are looked up
    Chosen --> Checking: the lock is free
    Chosen --> Waiting: another run holds it
    Waiting --> Waiting: try again every second
    Waiting --> Checking: the lock is free, no first run waits, the checks are chosen again
    Checking --> Done: each pass is remembered if its files did not change, the lock is let go
```

**Fault 6, as it was.** The keys were made at the start, the checks run after the wait, and a pass was remembered under
the key from the start. TLC's example: hash; a file changes; the check runs on the new bytes and passes; the pass is
remembered under the old bytes' hash. **Now**, by a change made on its own: `timed()` hashes a check's files just before
it runs and again after it, with the times they were written, and gives no key if they differ; and `main()` chooses the
checks anew after the wait. Tests in `tools/verify_tests.py`.

**Fault 7, as it was.** A worktree's run could take the lock while a run in the main folder waited for it, in three gaps
of microseconds: between the main run's failed try and its mark on the second file; between its first try, which let the
mark go, and its wait; and when a worktree's run had the second file at the moment the main run wanted to mark it.
**Now** the main run marks its place before its first try and keeps it until it has the lock or gives up (`announce()`,
`release()`), and a worktree's run holds the second file while it tries the lock (`attempt()`). The mark is a shared lock
that waits for the moment another run has the file. Three tests in `tools/verify_tests.py`, which failed before. A
worktree with the older script still has the gaps until main is merged into it.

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
| Check every model: what should hold holds, and each fault is found in the code before its repair | `python3 tools/tla_check.py` |
| TLC's shortest example of one fault, in the code before its repair | `python3 tools/tla_check.py --trace Swap ListShowsTheRider --old` |
| The same model of the code as it is | `python3 tools/tla_check.py --trace Swap ListShowsTheRider` |
| Faults 2 and 5: which answer counts | `node --test sim/web/test/newest.test.js` |
| Fault 7, and what `verify.py` remembers | `.venv/bin/python tools/verify_tests.py` |
| The music light and the wheel's power | `node --test sim/web/test/microphone.test.js` |
| Faults 1 and 4 and the ride without its rider, in the real code | `node --test sim/web/test/found.test.js` |

`tla_check.py` runs each property twice where a fault was repaired: as the code is, and as it was before (`Old = TRUE`).
It passes while the properties hold for the code as it is and TLC still finds each fault in the older one, which shows
that the model can find it. `verify.py` runs it as "TLA+ models" when TLC is there: see [tools.md](tools.md#tla-models).
A new fault that has to wait goes into `found.test.js` as a test marked `todo`, which may fail, and into the list in
`tla_check.py` as one that fails.

## Not known
- Whether any of this matters on KingSong's own parts: not looked at.
- The repair of fault 3 with real key presses, and what the program does with a power button held for long.
- Faults 6 and 7 with two real runs of `verify.py` at once: only the lock and the hashes were tested.
- The music-light box does not follow the same setting when it is changed elsewhere, in the Wheel settings panel's "Music
  spectrum" or by a linked phone: read in the code, not repaired.
- Whether a controller version other than 2.55 starts the motor again on a wheel that tips back with its rider beside it.
- The bounds are small: at most four page messages after the first, three changes of rider, three settings sent, three
  choices, three runs of `verify.py` and one change of the files. A fault that needs more is not found.
- Time is not in the models. Where the code waits (1.5 s for a setting, a second between tries for the lock), the model
  lets the wait end only when everything else has arrived, or at any moment.

## Source
1. [TLA+ tools](https://github.com/tlaplus/tlaplus) 1.7.4 (TLC 2.19), Microsoft Corporation and contributors; MIT. [93] in [sources.md](sources.md#tools).
