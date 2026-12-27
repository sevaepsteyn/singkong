# Display changelog, compared with KingSong's notes

What changed in each of the 11 display files, read from the code, next to what KingSong published.

All 11 files were decompiled, and each was compared with the one before it. The screens were also drawn with every version's own code in an
emulator, in 13 situations. Nothing was tested on a wheel. "Likely" marks inference.
How the display works is in [display/overview.md](overview.md).

## Main points
- **KingSong's notes are accurate.** Every item has a matching or likely matching change.
- **They leave out some visible changes:**

| Version | Not in KingSong's notes |
|---|---|
| 1.06 | A padlock screen when the wheel is locked |
| 1.06 | The light-settings message `09` gets a reply of its own, and the screen stays dark until the controller's first message (both run in the simulator: [reference.md](reference.md#messages-data-byte-0-is-the-type)) |
| 1.06 | On the error screen, the two battery bars swapped sides |
| 1.08 | Moving road edges on the speed page |
| 1.10 | A battery bar on the speed page |
| 1.11 | Light colours are saved, so they survive a restart |
| 1.12 | A fifth riding light effect |
| 1.13 | Light colours are no longer saved by the display |

- **No version shows an error number while riding.** The display waits until the wheel stands still. This has never changed.
- **The battery warning is in every version.** The battery bar blinks from 1.04 on.

## Version by version
In date order. The original notes are in `firmware/display/manifest.csv`.

| Version | Date | KingSong says | The code shows | Match |
|---|---|---|---|---|
| 1.04 | 2023-07-21 | Shows battery (BMS) warnings | Oldest file here, so there is nothing to compare it with. The battery bar does blink for a warning | Yes, but it may be older |
| 1.05 | 2023-08-18 | S16 RGB | Light effects redrawn for the S16's strips. Nothing else changed | Yes |
| 1.06 | 2023-08-30 | RGB mode | A new effect system: see [1.06](#106) | Yes, incomplete |
| 1.07 | 2023-10-09 | Brake light effect; turning light | The brake light covers both ends of the wheel. Turn lights blink faster: a change every 60 passes instead of 100 | Yes |
| 1.08 (`KS-S16DISdb`) | 2023-10-30 | RGB switch, music spectrum switch, metric and English units | All three found: see [1.08](#108) | Yes, incomplete |
| 1.08 | 2023-11-10 | Same note | The same program. Only one byte of the version reply differs | Yes |
| 1.09 | 2023-12-06 | Interface for lifting switch status | A stop-mode icon. At a standstill it takes turns with the battery screen | Yes |
| 1.10 | 2023-12-12 | Screen brightness, riding and idle light effect 4, choice of colour | All found: see [1.10](#110) | Yes, incomplete |
| 1.11 | 2024-07-09 | Screen test for the production line | Two test messages, `D1` and `D2`, and a style that switches all dots on and off. *Not in the notes:* saved colours, see [below](#111-to-113-saved-colours) | Yes, incomplete |
| 1.12 | 2024-09-19 | Fixes occasional wrong sounds during shutdown | Likely found: see [below](#111-to-113-saved-colours) | Likely |
| 1.13 | 2025-08-19 | Find My | The display can press the tracker's button or reset it. *Not in the notes:* colours are no longer saved | Yes, incomplete |

## Versions with more to say

### 1.06
| Change | In the notes |
|---|---|
| Several styles per light effect, chosen by the app, with a short preview | Yes ("RGB mode") |
| Music mode, with bars on the screen and strips that follow the sound | Not named |
| Brake and turn lights drawn over the other effects, first form | Not named |
| Red light effect as a speed warning | Not named |
| Padlock screen | No |
| Battery bars on the error screen swapped sides | No |

### 1.08
- The lights can be switched off.
- Music mode can be switched off. Before, it started by itself whenever there was enough sound.
- Speed can be shown in miles. 25 km/h then shows as 15, because the fraction is dropped.
- **Not in the notes:** dots along both edges of the speed page move like a road.

### 1.10
- Screen brightness can be set in 8 steps. Before, it was always at maximum.
- Riding and idle effect 4 take their colours from the app.
- **Not in the notes:** the speed page shows a battery bar at the bottom. Before, there was a small curved line.

### 1.11 to 1.13: saved colours
| Version | What happens to the light colours |
|---|---|
| Up to 1.10 | Kept only while the display has power |
| 1.11 | Saved in the display's permanent memory at every shutdown |
| 1.12 | Saved at shutdown only if a test setting has changed |
| 1.13 | Not saved by the display |

This likely explains the note for 1.12. The display sends each voice message as timed pulses. While it writes to permanent memory, that timing likely
stops, so the wrong sound could play. 1.11 wrote at every shutdown; 1.12 almost never does.

1.12 also prepares the two tracker pins and answers the Find My message, but does nothing with it. 1.13 completes it.

## What never changed
Drawn by all 11 versions with the same result:
- The volts and amps pages.
- The battery screens at a standstill and while charging.
- The scrolling text at start-up.

## How far to trust this
- "Yes" means a matching change exists, not that it works as intended.
- The screens were run in the emulator. Light effects, brightness, sounds and saved colours were read only.
- 13 situations were drawn. A change that shows only in another situation could be missed.
- The display only shows what the controller sends. A new display version may show nothing new with an old controller.

To repeat it, see [tools.md](../tools.md#battery-and-display).

## Source
KingSong's notes come from its firmware server: [16] in [sources.md](../sources.md#kingsong), read 2026-12-25.
