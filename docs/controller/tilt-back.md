# Weak speed tilt-back

Tilt-back raises the pedals to make the rider slow down. On the S16 Pro it starts late and builds slowly.
**Treat the speed beep, not the pedals, as the warning.** No controller version in this folder fixes this.

## What the firmware does
Speed tilt-back does not start at the speed limit. It starts 4 km/h above it, and then grows gradually:

    no tilt until speed > working limit + 4 km/h
    tilt = 16° x (km/h beyond that point)² / 9,   at most 16°

The "working limit" is the rider's limit after any reductions, such as for a low battery. See
[controller/reference.md](reference.md#what-lowers-the-speed-limit).

| Speed above limit | Final tilt |
|---|---|
| 0 to 4 km/h | 0° |
| 4.5 | 0.4° |
| 5 | 1.8° |
| 5.5 | 4.0° |
| 6 | 7.1° |
| 7 or more | 16.0° |

**It also builds slowly.** Above 30 km/h the pedals move at most about 1.5° a second. After a sudden jump to 7 km/h or more
over the limit:

| After | 1 s | 3 s | 5 s | 8 s | 12 s |
|---|---|---|---|---|---|
| Tilt | 1.5° | 4.6° | 7.7° | 12.2° | 15.2° |

**The beep has no such delay.** It compares speed directly with the alarm settings.

## How this was checked
- KingSong's own compiled code from 2.49, 2.54 and 2.55 was run in an emulator, with a 50 km/h limit, 80 V and low motor
  load. All three gave the final angles above. The timings are from 2.55.
- The other 17 versions contain the same 4 km/h margin and the same formula constant. They were read, not run.
- Nothing was tested on a wheel. Posture and motor load also move the pedals.

To repeat it, see [tools.md](../tools.md#controller). The function is at `080183c0` in 2.55, `0801830c` in 2.54 and `08018394` in 2.49.

## What differs between versions
| Versions | Margin above the limit | Latest start of speed tilt-back | Motor-load tilt-back starts at |
|---|---|---|---|
| 2.37 to 2.45 | 4 km/h | 54 km/h | 86% |
| 2.46 to 2.53 | 4 km/h | 59 km/h | 86% |
| 2.54, 2.55 | 4 km/h | 79 km/h, or 80 if turned off | 30-90%, default 85% |

The latest start applies however high the limit is set. It was run in the emulator for 2.49, 2.54 and 2.55, and read in the others.

**Do not turn tilt-back off on 2.54 or 2.55.** It also removes most of the low-battery slowdown: see
[the changelog](changelog.md#254-tilt-back-off).

**Motor-load tilt-back is separate.** It starts when the motor is driven above a percentage of its maximum, and reaches 16°
at 20 points above that. With the 85% default: 1.0° at 90%, 4.0° at 95% and 9.0° at 100%. The larger of the two tilts is used.

## What riders and KingSong say
- Two S16 Pro riders report that the pedals only rise noticeably about 5 km/h above the set speed. One says the beep comes
  at the right speed. They did not give their firmware versions [1, Oct-Nov 2026].
- KingSong's position, passed on by a forum member in contact with KingSong Europe's after-sales service [1]:
  - 19 Oct 2026: engineers reproduced the problem. The affected list included the S16. The forum member assumed this also
    covers the S16 Pro.
  - 24 Nov 2026: work on fixes for all affected models was expected to start in December.
- On 3 Dec 2026 an S16 Pro owner said no such update was being offered [1].

**Is the 4 km/h margin the defect KingSong confirmed?** Likely, because it matches what riders describe. KingSong has not
published the cause, and the margin looks deliberate in the code.

**Do not confuse this with the 16S Pro**, a different wheel. Its 2.33 reportedly fixes tilt-back but adds a 25 km/h
limit. Those version numbers do not apply to the S16 Pro.

## What a rider can do
- Slow down at the beep. Do not wait for the pedals.
- By the formula, pedals that push back at a given speed would need a limit about 5 to 6 km/h below it. This has not been
  tried on a wheel.

## Not known
- Whether versions before 2.37 had the same margin.
- What KingSong's fix will change.

## Source
All sources are listed in [sources.md](../sources.md).

- [1] [KingSong tilt-back defect, EspritRoue (French)](https://www.espritroue.fr/t/kingsong-defaut-de-tilt-back-confirme-sur-les-modeles-pro-14d-s-16s-s16-16x/25512), read 2026-12-25
