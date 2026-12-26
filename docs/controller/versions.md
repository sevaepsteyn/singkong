# Main controller: the 20 versions

Covers every file in `firmware/controller/`, 2.37 to 2.55. All were decrypted, decompiled and compared. Nothing was tested on a wheel.

## Which version?
- **No version here fixes the late speed tilt-back.** All 20 have it: see [controller/tilt-back.md](tilt-back.md).
- **2.55 adds a 22 km/h limit for some serial numbers.** Check yours first: see [controller/reference.md](reference.md#region-limit).
- **2.53 and 2.55 are on a side list, `KS-S16Pt`.** The `t` is likely "test": a guess, see [below](#what-the-list-names-may-mean).
- **2.54 is the big feature release:** adjustable ride modes, acceleration assist and field weakening. It resets your settings, so the speed
  limit returns to 20 km/h.
- **On 2.54 and 2.55, do not turn tilt-back off.** It also removes most of the low-battery slowdown: see
  [the changelog](changelog.md#254-tilt-back-off).
- **Some riders preferred 2.49 to 2.50.** Two reports describe jerky or rattling running on 2.50; others had no problem. No ride-control
  change was found between them.

## What changed
See [controller/changelog.md](changelog.md). It lists every version, KingSong's own notes, and what the notes leave out.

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
- The letters after `KS-S16P` are not explained by KingSong. What they may mean is [below](#what-the-list-names-may-mean).
- Sizes are padded to a multiple of 128, so equal sizes do not mean equal contents. All 20 files are different.

## What the list names may mean
KingSong's server keeps a separate list of versions for each name. The name is the list's, not the wheel's: every download
address says `S16P`, and all 20 files are programs for the same board. **KingSong explains none of the letters. The meanings
below are guesses** from the names and from KingSong's own notes; none was confirmed.

| List | Versions | KingSong's notes for them | Guess | Why |
|---|---|---|---|---|
| `KS-S16P` | 13: 2.37 to 2.54 | The usual release notes | The main list for riders | It has most versions and the longest notes |
| `KS-S16Pt` | 2.53, 2.55 | "Compatible with a new battery"; "25km/h limit, shake with lower voltage warn" | **`t` is likely "test"** | Short notes that read like a developer's. The one list whose note says what it is, `KS-S16PB`, says "test". 2.55's limit applies only to serial numbers that are likely from 2026 on |
| `KS-S16Pdb` | 2.38, 2.43, 2.48 | Large-packet battery updates; a buzzer that stayed on; a delay at power-on | `db` is likely "debug" | Each is one small change. The battery list and the display list have a `db` name too (`KSS16+Adb`, `KS-S16DISdb`), so "double battery" is less likely |
| `KS-S16PB` | 2.48 | "Large-packet battery (BMS) update test" | `B` is "battery"; a test build | The note says so |
| `KS-S16Pdig` | 2.41 | Display updates in large packets | `dig` is likely "digital display" | The note is about the display |
| `KS-S16` | 2.42 | The four items of 2.42 | The plain S16, without "Pro" | The server lists 2.42 under this name as well as under `KS-S16P` (likely the same file: the upload times are 5 minutes apart; only one was fetched) |

- **A side list is not a dead end.** 2.49 on the main list is built on 2.48 `KS-S16Pdb`, not on 2.48 `KS-S16PB`
  ([changelog](changelog.md)). 2.54 on the main list asks its batteries as often as 2.53 `KS-S16Pt` does, more often than 2.52
  (run on the [simulator](../simulator.md#battery-packs-and-display)).
- **If `t` is "test", 2.55 is a test build, and the newest version on the main list is 2.54.** That would fit a region limit tried
  out before a wider release. It is a guess. Which list the app offers to which wheel was not found out.
- The server's other fields are the same for all 20 files (`status` 1, `useRange` 1), so they do not tell the lists apart.

## Not known
- What the letters in the list names stand for, and which wheels are offered which list.
- Why 2.50 felt worse to some riders.

## Source
All sources are listed in [sources.md](../sources.md).

- [1] [KS S16 Pro Firmwares, Electric Unicycle Forum](https://forum.electricunicycle.org/topic/40696-ks-s16-pro-firmwares/), read 2026-12-25
