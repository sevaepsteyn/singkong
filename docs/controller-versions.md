# Main controller: the 20 versions

Covers every file in `firmware/controller/`, 2.37 to 2.55. All were decrypted and decompiled. Tilt-back was compared in all 20;
only the changes listed below were read in detail. Nothing was tested on a wheel.

## Which version?
- **No version here fixes the late speed tilt-back.** All 20 have it: see [tilt-back.md](tilt-back.md).
- **2.55 adds a 22 km/h limit for some serial numbers.** Check yours first: see [controller.md](controller.md#region-limit).
- **2.54 is the big feature release:** adjustable pedal modes, acceleration assist and field weakening, according to riders.
- **Some riders preferred 2.49 to 2.50.** Two reports describe jerky or rattling running on 2.50; others had no problem.

## What changed
Only steps where something was found are listed. No official changelog was obtained.

| Step | Change |
|---|---|
| 2.45 to 2.46 | Highest limit used for tilt-back raised from 50 to 60 km/h. Other changes not read |
| 2.50 to 2.51 | Forced tilt-back after a fault now only starts below 3 km/h. Earlier versions had no such threshold. Other changes not read |
| 2.51 to 2.52 | One change: alarm and limit settings on a new wheel are capped at 40 km/h for the first 5 km instead of 2 km (likely unit). 101 bytes differ |
| 2.52 to 2.53 | Reading of battery messages. No ride-control change found |
| 2.53 to 2.54 | Acceleration assist added. Motor-load tilt-back became adjustable. Highest limit used for tilt-back raised to 75 km/h |
| 2.54 to 2.55 | See below |

**2.54 to 2.55:**
- Region limit by serial number.
- Forced tilt-back after a fault can start below 20 km/h instead of 3 km/h, at smaller angles: 20° and 15° instead of 25° and 18°.
- Speed alarm code reworked; idle power-off timing and field-weakening ramp adjusted.
- Current-limit recovery changed (`08017da4`). Its effect was not worked out.
- Speed tilt-back unchanged.

## What riders report
Individual experiences from forum posts [1], not KingSong statements. Other causes were not ruled out.

| Version | Report | Date |
|---|---|---|
| 2.46 | No problems (one rider) | May 2025 |
| 2.49 | Smoother than 2.50 (one rider); slightly more responsive (another, who was unsure) | June 2025 |
| 2.50 | Jerky running, cured by returning to 2.49 (second-hand report) | May 2025 |
| 2.50 | Motor "rattle" from about 25 km/h on some rides, cleared by a restart. Better after going back to 2.49 and, at the same time, from BMS 2.03 to 2.02 | May-June 2025 |
| 2.50 | No problems (two riders) | May 2025 |
| 2.54 | Adds a 0-100 adjustment for each pedal mode, acceleration assist and field weakening. More responsive and stable | Feb 2026 |
| 2.54 | On a standard S16: with field weakening on, speed alarms could not be set above 50 km/h | March 2026 |

No reports were found for the other versions.

## All versions, in upload order
Dates come from the download addresses.

| Version | List name | Uploaded | Bytes |
|---|---|---|---|
| 2.37 | `KS-S16P` | 2023-11-20 | 97,792 |
| 2.38 | `KS-S16Pdb` | 2023-12-04 | 98,176 |
| 2.39 | `KS-S16P` | 2023-12-19 | 98,176 |
| 2.40 | `KS-S16P` | 2023-12-23 | 92,288 |
| 2.41 | `KS-S16Pdig` | 2024-01-10 | 92,544 |
| 2.42 | `KS-S16P` | 2024-01-16 | 92,800 |
| 2.43 | `KS-S16Pdb` | 2024-04-27 | 92,928 |
| 2.44 | `KS-S16P` | 2024-05-06 | 92,928 |
| 2.45 | `KS-S16P` | 2024-05-24 | 93,184 |
| 2.46 | `KS-S16P` | 2024-05-27 | 93,184 |
| 2.47 | `KS-S16P` | 2024-07-26 | 93,184 |
| 2.48 | `KS-S16Pdb` | 2024-10-08 | 93,312 |
| 2.48 | `KS-S16PB` | 2024-11-02 | 93,184 |
| 2.49 | `KS-S16P` | 2025-03-07 | 92,928 |
| 2.50 | `KS-S16P` | 2025-04-16 | 92,928 |
| 2.51 | `KS-S16P` | 2025-08-19 | 93,184 |
| 2.52 | `KS-S16P` | 2025-10-16 | 93,184 |
| 2.53 | `KS-S16Pt` | 2026-01-06 | 93,312 |
| 2.54 | `KS-S16P` | 2026-02-03 | 94,336 |
| 2.55 | `KS-S16Pt` | 2026-07-16 | 94,720 |

- **Two different builds are both called 2.48.**
- The meanings of `db`, `dig`, `B` and `t` are not known.
- Sizes are padded to a multiple of 128, so equal sizes do not mean equal contents. All 20 files are different.

## Not known
- What most of the older changes do, including why 2.50 felt worse to some riders.
- KingSong's own notes on these versions.

## Source
All sources are listed in [sources.md](sources.md).

- [1] [KS S16 Pro Firmwares, Electric Unicycle Forum](https://forum.electricunicycle.org/topic/40696-ks-s16-pro-firmwares/), read 2026-12-25
