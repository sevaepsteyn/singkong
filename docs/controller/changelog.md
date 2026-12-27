# Main controller changelog, compared with KingSong's notes

What changed in each controller version from 2.37 to 2.55, read from the code, next to what KingSong published.

All 20 files were decompiled and each was compared with the one before it. Two tilt-back results were also run in an emulator. Nothing was
tested on a wheel. "Likely" marks inference.

## Main points
- **KingSong's notes are mostly accurate.** Nearly every item has a matching code change.
- **They leave out changes that affect riding.** The most important:

| Version | Not in KingSong's notes |
|---|---|
| 2.42 | Motor switching frequency raised by a third, likely from 12 to 16 kHz |
| 2.46 | Described only as "top speed display optimised", but speed tilt-back can start later: at up to 59 km/h instead of 54 |
| 2.51 | A serious fault only forces a tilt-back below 3 km/h, up to 2.54. Earlier versions did it at any speed. Run in the emulator for all 20 versions, and seen on [simulated rides](reference.md#what-simulated-rides-showed) with the battery at 58 V. **With a nearly empty battery it may not come at all:** see [the table by version](reference.md#forced-tilt-back-by-version) |
| 2.54 | **Turning tilt-back off also removes most of the low-battery slowdown.** See [below](#254-tilt-back-off) |
| 2.54 | Speed tilt-back can start at up to 79 km/h, or 80 when "off" |
| 2.54 | One of the two high-current beeps no longer sounds below 20 km/h |
| 2.55 | The "25 km/h limit" depends on the serial number, and the limit inside is 22 km/h |
| 2.55 | A serious fault can force a tilt-back below 20 km/h again, at smaller angles |

- **No note mentions that tilt-back starts 4 km/h late.** No version changes that: see [controller/tilt-back.md](tilt-back.md).

## Version by version
KingSong's notes are translated from Chinese where needed; the translation is this project's own. The originals are in
`firmware/controller/release-notes.json`, and the full translations in [release-notes-en.json](release-notes-en.json),
which the page's Changelog panel shows beside KingSong's words. No English notes from KingSong were found: its server
gave Chinese for 18 of the 21 notes when `tools/fetch_release_notes.py` asked for English (`lang=en`). Other places were not searched.
Upload dates are in [controller/versions.md](versions.md#all-versions-in-upload-order).

| Version | KingSong says | The code shows | Match |
|---|---|---|---|
| 2.37 | Battery (BMS) update supports large packets | Oldest file here, so there is nothing to compare it with | Not checked |
| 2.38 | S16 supports large-packet battery updates | Bluetooth receive buffer raised from 64 to 496 bytes; several blocks accepted per message | Yes |
| 2.39 | Five items | See [2.39](#239) | 4 of 5 |
| 2.40 | The same five items, plus "battery update test package adjusted" | The battery code was rebuilt and the file is 5,888 bytes smaller. What the adjustment does is unclear. *Not in the notes:* after a settings reset the headlight starts at full brightness, not a third | Unclear |
| 2.41 | Display updates in large packets, only with the motor off; spectrum-light switch remembered | Both found | Yes |
| 2.42 | Four items | See [2.42](#242) | 3 of 4 |
| 2.43 | Fixes a buzzer that sometimes stayed on | The buzzer routine now always switches the output off when it ends | Yes |
| 2.44 | Fixes "battery cannot charge" | Battery status is cleared at three points in a countdown, so it is read afresh | Likely |
| 2.45 | Charging management improved; headlight manual/auto choice remembered | Separate charging states for each battery, with a delay before switching; the headlight choice is saved | Yes |
| 2.46 | Top speed display optimised | See [2.46](#246) | **Understated** |
| 2.47 | Double-tap stop improved | The stop request is now checked before the speed test | Likely |
| 2.48 (`KS-S16Pdb`) | Zero reading at power-on delayed | Start-up now waits about 2 seconds | Yes |
| 2.48 (`KS-S16PB`) | Large-packet battery update test | Larger messages to the battery | Yes |
| 2.49 | App settings no longer beep | Beeps in the app command code cut from 32 to 1. Built on 2.48 `KS-S16Pdb`: the larger battery messages of the other 2.48 are gone | Yes |
| 2.50 | Charging alarm information adjusted | More warning fields read from the battery; the condition for showing them changed. A pack's "cell voltage too high" flag brings a warning (error 26) up to 2.49 and none from 2.50 on; charging goes on in 2.50 to 2.52 ([Charging](reference.md#charging)) | Likely; the flag was run on the [simulator](../simulator.md#battery-packs-and-display), all 20 versions |
| 2.51 | "findmy" | Find My messages to the display added. *Not in the notes:* the fault tilt-back change above | Yes, incomplete |
| 2.52 | "speed unlimit odc 5km" | The new-wheel cap of 40 km/h on settings lasts 5 km instead of 2 (likely unit). Nothing else changed | Yes |
| 2.53 | Compatible with a new battery | A new battery message type and extra fields. No ride-control change found. **Charging changed, not in the notes** (run on the simulator, all 20 versions): the battery level told to the display is the packs' own and no longer worked out from the voltage, and a pack's "cell voltage too high" flag stops the charge current after about 5.5 s, with no error shown | Yes, as far as it goes |
| 2.54 | Five items and a warning | See [2.54](#254) | All, incomplete |
| 2.55 | "25km/h limit, shake with lower voltage warn" | See [2.55](#255) | Yes, incomplete |

## Versions with more to say

### 2.39
| KingSong says | The code shows |
|---|---|
| Display dims when the headlight is on | A brightness value that follows the headlight is sent to the display |
| Speed screen shows battery level | Not found. It may be a display firmware change |
| Silent lock | A second lock mode without the voice alarm |
| Light effect 4 takes a colour from the app, riding and idle | Two colour messages to the display added |
| Battery backup update showed 0 at 100% | Fixed: the counter wrapped at 100 and now wraps at 101 |

### 2.42
| KingSong says | The code shows |
|---|---|
| Total current limit adjusted, better off-road and climbing | Motor current limit setting raised from 10,000 to 13,000; battery current limit setting lowered from 9,000 to 8,000; the calculation was rewritten. The change in real amps was not worked out |
| Double-tap stop clears itself after a fall | Leaning more than 45° while stopped cancels it |
| Spectrum-light memory corrected | Not found |
| Hard-mode parameters adjusted | In the stiffest mode, balance strength is reduced while waiting to start and returns gradually when riding |

**Not in the notes:** the motor switching period went from 3,000 to 2,250 clock ticks. At the likely 72 MHz clock that is 12 to 16 kHz.
Starting each version in the [boot probe](../simulator.md#boot-probe) shows the same: 3,000 up to 2.41, 2,250 from 2.42 on.
Higher switching usually means less audible whine and slightly more heat in the motor electronics. All later versions keep it.

### 2.46
| | 2.45 | 2.46 |
|---|---|---|
| Highest speed at which tilt-back starts | 54 km/h | 59 km/h |
| Highest speed setting on a new wheel | 33 km/h | 40 km/h |

A limit set above 55 km/h therefore still tilts at 59 in 2.46 to 2.53.

### 2.54
| KingSong says | The code shows |
|---|---|
| New ride modes, 3 modes adjustable 0-100% | Found. All three share one percentage, 50 after a reset, and anything below 20 acts as 20. The balance settings of all modes were changed |
| Tilt-back speed can be turned off | Found: a limit of 0 means off. Tilt-back still starts at 80 km/h |
| Power alarm adjustable up to 90% | Found: 30-90%, 85% after a reset. It also sets where motor-load tilt-back starts |
| Above 85%, field weakening turns on by itself | Found: at 86% or more it is allowed at full strength, whatever its own setting |
| Field-weakening adjustment | Found: 0-100%, off after a reset |
| Assisted acceleration adjustment | Found |
| Settings are reset by the update | Found. **The speed limit returns to 20 km/h and the alarms to 18, 19 and 20** |

**Not in the notes:**
- One of the two high-current beeps, now joined by the new power alarm, only sounds above 20 km/h. The power alarm also has a second beep of its own,
  which sounds at any speed. The other high-current beep (55 A) also has no speed limit in 2.55.
- Settings on a new wheel can go up to 50 km/h instead of 40.
- The start-up wait added in 2.48 is cut to about 0.4 seconds.
- The larger battery messages from 2.48 `KS-S16PB` return.
- The battery's answer to command `C1` may now start with `UID=`. The controller then stores a 20-byte ID (likely the pack's own).

#### 2.54: tilt-back off
On a low battery the firmware lowers the speed at which tilt-back starts. It works that out from the speed limit. "Off" is stored as 200 km/h,
so the lowered speed stays far too high to help until the battery is nearly empty. 2.55 does the same.

| Battery | Tilt-back starts, limit 75 km/h | Tilt-back starts, "off" |
|---|---|---|
| 80 V | 79 km/h | 80 km/h |
| 68 V | 69 km/h | 80 km/h |
| 64 V | 49 km/h | 80 km/h |
| 62 V | 39 km/h | 64 km/h |

These come from KingSong's own code run in the emulator, to the nearest 0.5 km/h. The low-battery beep starts 1 km/h below the lowered limit,
so it comes late too. Motor-load tilt-back still works.

### 2.55
**"25km/h limit":** only for certain serial numbers. Speed is held to 22 km/h and alarms to 25. See
[controller/reference.md](reference.md#region-limit).

**"Shake with lower voltage warn":**
- After the warning, the motor is pulsed for about 1 second in every 2, at about 50 Hz and 1% of full drive.
- It triggers when the battery is below 60 V for about 4 seconds while riding.
- Other serious faults trigger it too, such as battery above 95 V or motor electronics at 80 °C.
- Nothing was found that stops it, so it likely continues until the wheel is switched off.

**Not in the notes:**
- Fault tilt-back starts below 20 km/h instead of 3, at 20° and 15° instead of 25° and 18°.
- The low-voltage reaction can repeat. In all earlier versions it could happen only once until the wheel was restarted. In 2.51 to 2.54
  that one time is lost if the wheel is above 3 km/h at that moment (both run in the emulator, `tools/fault_tiltback.py`).
- Idle power-off time, field-weakening build-up and recovery from current limiting were adjusted.

## Riders' complaints about 2.50
Two riders reported jerky or rattling running on 2.50 ([reports](versions.md#what-riders-report)). **No balance or motor change was
found between 2.49 and 2.50.** The cause may lie elsewhere, for example in the battery firmware one of them changed at the same time.

## How far to trust this
- The comparison finds changed code well, but can miss a change that is only in a table of numbers. The named internal settings were compared
  separately: only 2.42 and 2.54 change their starting values.
- "Yes" means a matching change exists, not that it works as intended.
- Decompiled code differs in small ways even when nothing changed, so tiny real changes could be missed.

To repeat it, see [tools.md](../tools.md#controller).

## Source
KingSong's notes come from its firmware server: [16] in [sources.md](../sources.md#kingsong), read 2026-12-25. Four web searches in English,
Chinese and Russian found no other published changelog for this wheel.
