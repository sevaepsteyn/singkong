# Plan: fuller suspension in the simulator

The simulator's suspension is one weight on a spring and a damper, and it moves the picture only
([simulator.md](simulator.md#suspension)). This plan says what a fuller one would cover, what each part
would rest on, the stages, and what only the owner can answer. **Nothing here was tested on a wheel.** The simulator shows
what the model does with these figures, not how a real S16 Pro rides.

Branch `suspension`. Where the work stands is in that branch's `PROGRESS.md`.

## What public sources show about the real suspension
Opened on 2026-12-26. Everything in this table is the seller's claim, not ours.

| Figure | Value | Where |
|---|---|---|
| Kind | A coil spring on a shock, an "X-type" linkage, a slide rail with 22 mm nylon bearings | KingSong's S16 Pro page [1]; "coil" on its S16 page [2] |
| Travel at the wheel | 88 mm | [1], [2], a dealer [3], a review of the S16 [4] |
| Travel of the shock | 51 mm | KingSong's page for the S16, not the Pro [2] |
| Spring | "750 lb" | [1], [2], [3]. The review [4] has "75 lbs force", which disagrees |
| Pedal height | 230 mm ([3], S16 Pro); "230–220 mm, 6°" ([2], S16) | Loaded or not is not said |
| Weight of the wheel | 31.8 kg / 70 lb | [1], [3] |
| Greatest load | 120 kg | [1], [3] |

**Not found in any page we opened:** who makes the shock, its length, whether it has any adjuster (preload collar, rebound
or compression knob) and how many clicks, other springs on sale, how the linkage's leverage changes over the travel, what
part of the wheel's weight hangs below the spring, and any figure for the tyre's own give. KingSong's pages mention no
adjuster at all. A manual was searched for and not found. The 51 mm is for the S16; that the S16 Pro has the same shock
and linkage is **likely** (same travel, same spring, same linkage name), not shown.

### What we work out from them
- **Leverage.** 88 mm at the wheel for 51 mm at the shock: the shock moves 51 / 88 = 0.580 mm for each mm at the wheel, on
  average. Only the average follows; whether the linkage gets stiffer or softer through the travel is not known.
- **What "750 lb" means.** Not said. Bicycle coil springs are marked in pounds for each inch, and a bicycle shock with a
  "750lb spring" is sold for riders of 90 kg and more [5], so **likely** 750 lbf/in = 750 × 4.4482 N / 25.4 mm = 131.4 N/mm
  at the spring. The other reading, 750 lbf with the shock pushed right in, would be 3336 N / 51 mm = 65.4 N/mm.
- **Stiffness at the wheel** with an even leverage: 131.4 × 0.580² = 44.1 N/mm.
- **Sag.** The page's default rider with our made-up 22 kg shell is 110.5 kg, 1084 N: 1084 / 44.1 = 24.6 mm, 28 % of 88 mm,
  with no preload. That is inside the quarter to a third that coil suspensions are usually set to, which speaks for the
  pounds-an-inch reading: the other reading would give 49 mm, 56 %.

## What a fuller model would cover, and what each part rests on
| Part | Rests on |
|---|---|
| Travel, shock stroke, spring rate | KingSong's figures above; the unit of the spring is likely, not known |
| Linkage: spring and damper forces at the wheel from those at the shock | Physics worked by hand (the work done at the wheel equals the work done at the shock). The shape of the leverage curve is **made up**: even by default |
| Preload in mm of spring | Physics. That the S16 Pro has a preload collar, and its thread, are **not known** |
| Sag for each rider | Physics, with our made-up shell weight |
| Bump stop and top-out that push back progressively | **Made up**: a rubber stop's stiffness is not published |
| Friction of the slide rail | **Made up** |
| Tyre as a second spring, and the weight below the spring (motor, rim, tyre) | Physics for the two weights; the tyre's stiffness and the split of the 31.8 kg are **made up** |
| Damping that differs for slow and fast movement, in clicks | The usual form of a shock's damping; every number **made up**, and so is the number of clicks |
| Bumps reaching the ride: the pull the motion sensor feels, the load on the tyre, the push back from a bump's slope, the pedals' height | Physics; what the controller's program does with it is read in the code ([below](#what-the-controllers-program-does-with-up-and-down)) |
| Roads: kerb, speed bump, washboard | Shapes are **made up**; sizes of real kerbs and bumps could be cited later |

## What the controller's program does with up-and-down
Read in the code of 2.55; not run. Also in the controller's [reference](controller/reference.md#board-wiring). The sensor's reading along its upright axis (`mpu_accz`, `acce_z`) is used in two
functions only, and the same holds for the pair of functions that use it in each of the other 19 versions (listed with
`tools/xref.py`; their code was not read).

- **The pitch does not use it.** The sensor function (`0800e5d0`) takes the pitch's slow correction from the forward axis
  alone, through a table of arcsine (`08008f84`, one argument). The upright reading is only limited to ±1 g and kept.
  So a wheel pushed straight up by a bump while level shows the program no change of angle from the accelerometer. Tilted by
  an angle, an upward push of a (in g) adds a × sin(angle) to the forward axis; while riding the program takes 1 part in
  16,384 of that correction each time ([overview](controller/overview.md#2-which-way-is-up)).
- **Starting and lying upside down.** The riding-state function (`0800c580`) lets the motor start only while the upright
  reading is above 1024 (0.25 g). With a reading below −1024 it sets a value (`20003336`) to 500, and the start waits
  until that value is 0 again; where it is counted down was not read. The calibration step waits for five readings above
  2048 (0.5 g). 4096 is 1 g.
- **So the program has no sense of bumps as such.** Likely, what a bump does to a real ride reaches the program through
  the gyroscope (the shell is kicked round), the wheel's speed (the tyre is slowed by the bump's face) and the motor
  current. The model has none of these today. Whether free fall (a reading near 0 g) while riding does anything was looked
  for in these two functions only: the start gate is not checked again once riding, as far as was read.

## Stages
Each is built test first, with expected values worked by hand, and is mergeable on its own. The test rides of the 20
controller versions use `RIDDEN` and `SPRUNG`, which do not change; anything that alters what the controller senses is
behind a switch that is off for them.

| | Stage | Test | State |
|---|---|---|---|
| 1 | **KingSong's figures in the model.** A linkage between shock and wheel; the spring in lb/in, the preload in mm of spring; the page's default becomes 88 mm, 51 mm, 750 lb/in; sag in mm and percent for each rider | Wheel stiffness and sag by hand; the work at the wheel equals the spring's energy for any leverage curve; the bounce's period | **Built**: see [simulator.md](simulator.md#suspension) |
| 2 | **Two weights.** The tyre as a spring, the weight below the suspension, a bump stop and top-out that push back, rail friction, damping at the shock for slow and fast movement | The two bounce frequencies of two weights on two springs by hand; energy kept without damping; the decay for a known damping ratio; friction's dead band; the tyre leaving the ground | Next |
| 3 | **A display of it.** Travel over the last seconds, and force against travel or speed, in the Suspension panel or its own panel; bottom-outs marked | The trace's scaling and its marks, on made-up samples | After 2 |
| 4 | **The real adjusters in the page**: clicks and turns, presets by rider weight, a spring to choose | Needs the owner's answers 1 to 3 | Waits |
| 5 | **Roads**: a kerb down and up, a speed bump, washboard, a profile from a file; the tyre rolling over an edge instead of following it exactly | Each shape's size; the wheel's centre over a step follows a circle | Any time |
| 6 | **Bumps reach the ride**, behind a switch: the sensor's upright pull, the tyre's load, the slowing by a bump's face, the pedals' height changing the weight's height | Each force by hand; the test rides and the benchmark unchanged with the switch off | After 2; changes results where switched on |
| 7 | **The linkage drawn as it moves**, and the rider's knees. The linkage's shape is ours, not measured | The drawn shock's length follows the model's | Needs answer 5 |

Out of scope unless the owner asks: the tyre slipping, falling over a bump in full, jumps.

## Questions for the owner
1. **Which adjusters does your S16 Pro's shock have?** A threaded collar on the spring, a rebound knob, a compression
   knob, and how many clicks each? No page we opened says. Until then the page keeps plain sliders and says they are ours.
2. **What is printed on the spring?** Often "750 x 2.0" or the like: the rate and the stroke. It would settle the unit.
3. **Your sag, if you can measure it:** how far the pedals sink when you step on, in mm, and your weight in riding gear.
   It checks the leverage, the unit and our shell weight in one go.
4. **Should bumps be able to throw the rider off** (stage 6 switched on by default in the page), or stay a picture unless
   switched on? The first changes how the page's ride goes.
5. **How true should the drawn linkage be?** We have no measurements, only KingSong's pictures. A photo of your wheel's
   linkage from the side, with something of known length in it, would let us draw and model the leverage curve.
6. **One panel or two?** The traces could go into the Suspension panel or a panel of their own.

## Source
[1] KingSong's S16 Pro product page; [2] KingSong's S16 product page; [3] OneRide's S16 Pro page; [4] Freshly Charged's
S16 review; [5] EM3ev's page for a DNM bicycle shock: [54], [90], [91], [56] and [92] in
[sources.md](sources.md#the-suspension). The controller's code: our own reading, with `tools/showfn.py` and `tools/xref.py`.
That bicycle coil springs are marked in pounds an inch, and that a quarter to a third of the travel is the usual sag, are
general knowledge, not from a page we can cite.
