# Battery changelog, compared with KingSong's notes

What changed in each of the 20 battery (BMS) builds, read from the code, next to what KingSong published.

All 20 files were decompiled, and each was compared with the build it was made from. Nothing was tested on a battery. "Likely" marks inference.
Limits for every build are in [bms/versions.md](versions.md). How the program works is in [bms/overview.md](overview.md).

## Main points
- **The notes are short, but mostly match the code.** Exceptions: no change was found for the "cells 1-6" logic promised in 2.17, the 10 A in
  the 1.91 note was not found, and it is unclear which change the 2.88 note means.
- **They leave out changes to the protection:**

| Version | Not in KingSong's notes |
|---|---|
| 2.88 | Power switches cut off at 75 °C instead of 95 |
| 1.91 | After waking from sleep, the normal discharge limit is not checked until the current drops below 5 A |
| 1.92 | Discharge limits raised from 40 and 100 A to 70 and 130 A |
| 1.16 | A different program. **Low voltage no longer switches the output off** |
| 2.03 | Cell cut-off raised from 4.25 to 4.30 V; charge and discharge limits lowered |
| 2.14 | Temperature limits loosened. On packs with the new battery chip, only two of the three sensors are checked |
| 3.16, 3.17, 3.18 | "Optimised" temperatures are **made-up readings**, and the safety checks use them |

- **A higher number is not always a later or fuller build.** 2.89 and 2.90 lack the changes of 1.90, and 3.16 lacks the switch changes of 2.17.
- **2.19 is built on 2.18,** the test build that KingSong says not to install. So is 3.18.

## Which build came from which
Worked out from how much code each pair shares. Dates are KingSong's.

    Older program
    1.72 ── 2.88 ─┬─ 1.90 ── 1.91 ─┬─ 2.92
                  │                └─ 1.92
                  └─ 2.89 ── 2.90

    Newer program
    1.16 ── KSS16pA ── 2.03 ─┬─ 3.04
                             └─ 2.14 ─┬─ 3.14
                                      └─ 3.16 ── 2.17 ─┬─ 3.17
                                                       └─ 2.18 ─┬─ 3.18
                                                                └─ 2.19

3.16 came out 12 days before 2.17 and has part of its changes. They likely come from the same work in progress.

## Version by version
In date order. "Compared with" is the build it came from. The original notes are in `firmware/bms/manifest.csv`.

### Older program
| Version | Date | Compared with | KingSong says | The code shows | Match |
|---|---|---|---|---|---|
| 1.72 | 2024-03-26 | - | Low-power wake-up optimised; switch power judgment | Oldest file here, so there is nothing to compare it with | Not checked |
| 2.88 | 2024-05-30 | 1.72 | Power failure firmware optimised | A large rework: see [2.88](#288) | Unclear, **understated** |
| 1.90 | 2024-06-20 | 2.88 | MOS (power switch) faults optimised | See [1.90](#190) | Likely |
| 2.89 | 2024-07-19 | 2.88 | No humidity alarm | Only change: the warning at 90% humidity is gone | Yes |
| 2.90 | 2024-07-24 | 2.89 | MOS fault alarm cancelled | Only change: the check for a faulty charge switch is gone. It looked for charging current while that switch was off | Yes |
| 1.91 | 2024-08-31 | 1.90 | Wake-up 10 A overcurrent judgment | See [1.91](#191) | Likely |
| 2.92 | 2024-09-13 | 1.91 | Single battery version, overcurrent parameters adjusted | Only limits changed: discharge 40 to 70 A, second level 100 to 130 A, charge 7 to 14 A | Yes |
| 1.92 | 2024-09-25 | 1.91 | Protection between parallel batteries that charge or discharge unequally | On waking from light sleep with a discharge-current fault, the output is switched off. Likely this stops one battery feeding the other. *Not in the notes:* discharge limits raised as in 2.92 | Likely, incomplete |

### Newer program
| Version | Date | Compared with | KingSong says | The code shows | Match |
|---|---|---|---|---|---|
| 1.16 (`KSFL6`) | 2024-10-28 | - | S16 new software | A different program, so it cannot be compared line by line. See [1.16](#116) | Yes |
| `KSS16pA`, listed as 2.18 | 2024-10-30 | 1.16 | Test | Calls itself 1.18. See [KSS16pA](#kss16pa) | No detail given |
| 2.03 | 2025-06-27 | `KSS16pA` | Compatible with earlier versions of the S16 | Supports only the original battery chips. *Not in the notes:* most limits changed, see [2.03](#203) | Likely, incomplete |
| 2.14 | 2025-11-19 | 2.03 | New hardware version | Support for the DVC1124 battery chip. *Not in the notes:* see [2.14](#214) | Yes, incomplete |
| 3.04 | 2026-03-07 | 2.03 | Voltage difference and too much current between the two batteries when switched on | Higher current limits: see [3.04](#304) | Likely |
| 3.14 | 2026-06-12 | 2.14 | Customer build, "working power failure" | Hides the warning: see [3.14](#314-the-hidden-warning) | Yes, but it does not fix the fault |
| 3.16 | 2026-08-12 | 2.14 | Temperature 4 display optimised | Sensor 4 is replaced by the average of sensors 1 to 3. *Not in the notes:* a new sleep set-up and balancing setting, as in 2.17 | **Understated** |
| 2.17 | 2026-08-24 | 3.16 | Three items | See [2.17](#217) | 1 of 3 clearly |
| 3.17 | 2026-09-28 | 2.17 | Temperature collection 2 optimised | Only change: sensor 2 is replaced by the average of 1, 3 and 4 | **Understated** |
| 2.18 | 2026-10-21 | 2.17 | Test firmware, upgrade prohibited | Current reading corrected for one chip variant: see [2.18](#218-details) | No detail given |
| 3.18 | 2026-11-09 | 2.18 | Temp1_2 | Only change: sensors 1 and 2 are replaced by the average of 3 and 4 | **Understated** |
| 2.19 | 2026-11-13 | 2.18 | Error threshold raised, for errors after long storage and charging | See [2.19](#219) | Likely |

The replaced readings in 3.16 to 3.18 affect packs with the original SPI battery chips. On DVC1124 packs these three builds read the sensors
normally.

## Versions with more to say

### 2.88
About 100 routines changed. The note could refer to several of them.
- Battery 1 can pass messages and firmware updates on to battery 2.
- The main serial connection runs at 115,200 baud instead of 9,600. The controller's battery lines also run at 115,200, in all 20
  versions looked at (2.37 to 2.55, run in the simulator): see [controller/reference.md](../controller/reference.md#board-wiring).
- The power switches warn at 70 °C and cut off at 75. Before, it was 90 and 95.
- A cut-off by the battery chip itself no longer switches charging off.
- Sleep, waking and recovery after too much current were reworked, and some waiting times doubled.
- Saved settings from 1.72 are not accepted, so the limits return to the defaults.

### 1.90
- The check for a faulty charge switch is removed. 2.90 later removes the same one.
- After too much current, the output is only switched on again if no other fault is present.
- A new fault bit appears in its place. What it measures is unknown.

### 1.91
After waking from sleep, the check of the normal discharge limits (warning and 40 A) is skipped until the current falls below 5 A. The second
level, 100 A, still works. This likely avoids false alarms when a wheel starts up. The figure of 10 A in the note was not found.

### 1.16
The program was rewritten with a new structure. The changes a rider would care about:
- Low cell or pack voltage gives a warning but no longer switches the output off. See [bms/overview.md](overview.md#4-switching-the-output-off).
- No fault switches the output off while the controller reports the wheel in use.
- The limits differ from 1.92: charge 12 A, discharge 55 A, pack low 60 V, power switches 85 °C.
- **Balancing likely drains some wrong cells.** Cells are read five per battery chip, but the drain command is split into groups of six.
  `KSS16pA`, released two days later, uses groups of five.

### KSS16pA
- Balancing uses the correct groups, as above.
- Waiting for the battery chip was rewritten. Before, the program could wait without end for an answer (likely).
- Battery capacity is worked out from the serial number.
- It stays awake much longer before light sleep: the counter goes to 660 instead of 60.

### 2.03
| Limit | `KSS16pA` | 2.03 |
|---|---|---|
| Cell cut-off, high | 4.250 V | 4.300 V |
| Pack cut-off, low | 60 V | 50 V |
| Charge current | 12 A | 7 A |
| Discharge current | 55 A | 40 A |
| Power switches | 85 °C | 75 °C |
| Balancing starts at | 3.800 V, 50 mV difference | 3.600 V, 20 mV difference |

- It can stay awake for up to 24 hours to balance the cells.
- Charging no longer stops just because the charge current has dropped to a few tenths of an amp.
- Deep sleep for an empty cell also switches charging off, not only the output.
- It waits even longer before light sleep: the counter goes to 1,140.

### 2.14
- A pin tells the program which battery chip the pack has, and nearly every battery chip routine has a second form for the DVC1124.
- On DVC1124 packs, a new check sets a warning when a power switch's drive voltage does not fit its state (likely meaning): below about 8 V
  while on, or above about 6 V while off.
- Cutting off for heat while discharging moves from 60 to 65 °C, and for cold while charging from -1 to -5 °C.
- On DVC1124 packs only two of the three temperature sensors are checked. 3.14, 3.16 and all later builds check three.
- The 24 hours of staying awake to balance count as used up at start-up.

### 3.04
A separate branch from 2.03; it is not part of any later build.

| Setting | 2.03 | 3.04 |
|---|---|---|
| Charge current, cut-off | 7 A | 10 A |
| Battery chip's current limit in sleep and at start | 5 A | 10 A |
| Balancing starts at a difference of | 20 mV | 30 mV |
| Too hot while discharging | 60 °C | 65 °C |

This fits the note: when two batteries with different voltages are joined, current flows from one to the other. With higher limits this no longer
counts as a fault so soon. Nothing was found that makes that current smaller. As in 2.14, balancing no longer keeps the pack awake after start-up.

### 2.17
| KingSong says | The code shows |
|---|---|
| Charge and discharge switch logic optimised | Found: charging waits until the output switch is on |
| Better control of cells 1-6, and automatic balancing when full and idle | No change for cells 1-6 was found. Balancing when idle existed before, with nearly the same settings |
| Works with new hardware | Only small changes. Support for the new battery chip came with 2.14 |

The sensor replaced in 3.16 is read normally again. Everything else is under [2.17: details](#217-details).

### 2.19
- Charge current: warning at 10 A and cut-off at 11 A, instead of 6 and 7.
- In sleep, one battery chip current limit rises from 5 to 15 A and another falls from 20 to 15 A.

Both fit the note: fewer errors when charging, and when a stored pack wakes up. The warning is not made more exact; the pack is allowed more
current.

## 2.17, 2.18 and 3.14 in detail
These compare 2.14 with 2.17, 2.17 with 2.18, and 2.14 with 3.14, with code addresses. There are two hardware types, set by `0x200005E0`
(read from pin P3.4 at start-up): 0 = DVC1124 packs, not 0 = SPI-chip packs. See [bms/chips.md](chips.md). Protection limits are the same in all
four builds.

### 2.17: details
#### Charge and discharge switches
This matches the changelog item "Optimize the MOS logic for charging and discharging". Addresses are for 2.17.

`0x0800ABC4` requests the charge switch and `0x0800ABD4` the discharge switch. They were told apart by their fault
masks: the pack over-voltage flag blocks the first one.

| Change | 2.14 | 2.17 | Code |
|---|---|---|---|
| Turning on charge | Did not look at the discharge switch | Skipped unless the chip reports the discharge switch on | `0x0800CB28` |
| Input `0x20001834` goes active (likely charger detected) while charge is off | Clears faults, restarts timers | Also turns the discharge switch on at once | `0x0800CAEE` |
| End of the sleep routine | Nothing | Requests the discharge switch on | `0x0800E694` |

Likely reason: with discharge off, charge current flows through that switch's body diode, which heats it.
Side effect: a pack whose discharge switch cannot turn on will not start charging through this path.
The fault checks for turning either switch on or off did not change.

#### Balancing
The method is the same as in 2.14. It runs when the highest cell is above the start voltage, the spread is above the
set difference, and the wheel is not in use. It then drains cells above the midpoint of the average and the highest.

| Setting | 2.14 | 2.17 | Code |
|---|---|---|---|
| Default difference, DVC1124 packs | 20 mV | 20 mV | `0x0800CE96` |
| Default difference, SPI-chip packs | 20 mV | 30 mV | `0x0800CEAC` |
| Smallest difference accepted | 2 mV | 1 mV | `0x0800A13C` |

- The changelog promises better balancing of cells 1-6. No change specific to those cells was found.
- The new default applies only when defaults are written. A battery with saved settings may keep 20 mV.
- `0x0800B124` changes the byte order of the balancing status in a serial reply. It does not change which cells drain.

#### Hardware support
- The temperature check on DVC1124 packs covers three sensors, not two (`0x08010082`). SPI-chip packs always had all four checked.
- `0x08006488` is new. It changes bits in a 32-byte battery-chip settings block and writes it before one of the two
  sleep modes. The meaning of the bits is unknown.

### 2.18: details
KingSong marks this build "Test firmware, upgrade prohibited". Addresses are for 2.18.

#### Current calculation
On DVC1124 packs, the code reads battery-chip register `0x8F` once at start-up (`0x0800BA4C`). It is likely a chip
type or revision number.

| Register `0x8F` | Current in mA (positive = charging) |
|---|---|
| `0x18` | raw x 4.95 - 50 |
| Anything else | raw x 5, as in 2.17 |

The code is at `0x0800B006`. SPI-chip packs use their own formula, which did not change.

| Old reading | New reading |
|---|---|
| 0 | -0.05 A |
| 7.00 A charging | 6.88 A |
| 40.00 A discharging | 39.65 A |

The current limits use the corrected value. On these chips the 7 A charge limit now trips at an old reading of about
7.12 A, and the 40 A discharge limit at about 40.35 A. If the correction is right, protection becomes more accurate.
The uncorrected value is still kept at `0x200005DC` and passed to the charge level routine (`0x080065C8`).

#### Pin P3.3
2.18 configures P3.3 next to the hardware-detect pin P3.4 at start-up and changes its mode for sleep. No code was
found that reads it.

Everything else in the 2.17 to 2.18 difference is moved code, moved data or the version number.

### 3.14: the hidden warning
3.14 `Working_powe` ("customer working power failure") is 2.14 with 10 bytes changed. It turns off the warning for a faulty
internal supply voltage.

Addresses are for 2.14; 3.14 has the same layout. The fault is bit 3 (value 8) of `0x20001819`.

**What it reports (likely): the battery electronics' own low-voltage supply is out of range.** The code measures
ADC channel 0 against ADC channel `0x81` (probably the chip's internal reference). Both checks use the same
scale, probably 0.1 V per step. The scale and the supply's purpose are inferred; the changelog's "working power" fits.

| Check | When | Condition | Code |
|---|---|---|---|
| Too low | While running | Below 80 (about 8.0 V) for about 50 passes; the count falls again above 100 (about 10.0 V) | `0x08011570` |
| Too high | On waking from sleep | Above 50 (about 5.0 V); the flag is then set during start-up | `0x08011470`, `0x08004702` |

Both checks run only on SPI-chip packs.

**What the flag does in 2.14**
- It is copied into a serial status message (`0x0800519E`) and into the battery's log records (`0x0800D01C`).
- No code was found that stops charging or discharging because of it. The four places that test this byte use
  other bits (`0x10`, `0x20`, `0x50`). It also does not select an LED fault code.
- It stays set after the voltage recovers. It is cleared by a general fault reset, which has several triggers.
- Controller 2.55 only warns: beeps, and error 26 at a standstill. It does not tilt back. See
  [controller/reference.md](../controller/reference.md#battery-faults). With 3.14 the rider no longer gets either.

**What 3.14 changes**

| Address | Change | Effect |
|---|---|---|
| `0x08004714` | `adds r1,r0,r1` to `mov r1,r0` | Start-up no longer sets the flag |
| `0x080115CE` | `adds r1,r0,r1` to `mov r1,r0` | The running check no longer sets the flag |
| `0x08011482`, `0x080115D6` | `movs r1,#1` to `#0` | The remembered fault (`0x20001C1A`) is never set |
| `0x0800FFAA` | `cmp r0,#2` to `#3` | Checks three temperature sensors, not two (DVC1124 packs) |
| `0x0800D05E` | `0x85` to `0xC5` | Version stamped in log records: 2.14 to 3.14 |
| `0x08011852` | Text | Version text |

The supply is still measured, and its value still goes into the log and a serial reply. Only the warning is gone.
A pack with a failing supply would no longer report it. If this supply also drives the power switches (not
confirmed), a low voltage could make them overheat or switch badly.

The same two checks, with the flag still working, are in every other build of the newer program. No build of the older
program has them. (The two programs are explained in [bms/versions.md](versions.md#two-programs).)

### Which builds have these changes
| Change | 2.14, 3.14 | 3.16 | 2.17, 3.17 | 2.18, 2.19, 3.18 |
|---|---|---|---|---|
| Charge waits for discharge switch | No | **No** | Yes | Yes |
| Discharge on at charger connect and after sleep | No | **No** | Yes | Yes |
| New sleep setup, 1 mV minimum | No | Yes | Yes | Yes |
| Current correction | No | No | No | Yes |

3.16 was released 12 days before 2.17 and lacks its switch changes, despite the higher version number.

## Still unknown
- Which DVC1124 variant has `0x18` in register `0x8F`; the datasheet does not explain that register.
- The exact SPI battery chip.
- What the input at `0x20001834` is wired to; "charger detected" is inferred from the code around it.
- What P3.3 is for.
- What the new fault bit in 1.90 measures.
- Whether 1.16 really drains the wrong cells; this was read, not tested.

## How far to trust this
- "Yes" means a matching change exists, not that it works as intended.
- The largest steps, 1.72 to 2.88 and 1.16 to 2.14, change 60 to 100 routines each. They were read for changes in behaviour, so small ones may be missing.
- In the older program 5 to 8 routines per file could not be decompiled. The small steps there were also compared instruction by instruction,
  which covers those routines.

To repeat it, see [tools.md](../tools.md#battery-and-display).

## Source
KingSong's notes come from its firmware server: [16] in [sources.md](../sources.md#kingsong), read 2026-12-25.
