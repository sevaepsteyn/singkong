# Battery (BMS): the 20 builds and their limits

Compares the 20 S16-family application images in `firmware/bms/` (the bootloader is excluded).
Static analysis only; nothing was tested on hardware. "Likely" marks inference.
Limits are per battery pack. They are factory defaults: see [Saved settings](#saved-settings).

## Main points
- **Do not put 3.14, 3.16, 3.17 or 3.18 on a healthy battery.** They hide a warning or replace real temperature readings.
- **Limits loosened over time.** From 1.91 to 2.19 the cell cut-off rose from 4.25 V to 4.30 V and the charge limit from 7 A to 11 A.
- **A newer build may not change the limits.** The newer program keeps limits already saved in the battery.
- **Check the pack's hardware type first.** Many builds have no code for DVC1124 packs. See [bms/chips.md](chips.md).
- How the newer program works is in [bms/overview.md](overview.md).
- What changed in each build, next to KingSong's notes, is in [bms/changelog.md](changelog.md).

## Two programs
The S16 builds come from two different programs.

| Family | Images | How limits are stored |
|---|---|---|
| Old | 1.72, 1.90, 1.91, 1.92, 2.88, 2.89, 2.90, 2.92 | Plain table |
| New | KSFL6 1.16, KSS16pA (listed as 2.18, internally 1.18), 2.03, 2.14, 2.17-2.19, 3.04, 3.14, 3.16-3.18 | Set by code (`0x0800CDFC` in 2.19) |

Version numbers do not run in date order across the families: 2.88-2.92 (2024) are older than 2.03 (2025).

## Limits: old standard against newest
| Limit (cut-off value) | 1.91 (Aug 2024) | 2.19 (Nov 2026) |
|---|---|---|
| Cell high | 4.250 V | **4.300 V** |
| Cell high, recovery | 4.150 V | **4.200 V** |
| Cell low | 2.500 V | 2.500 V |
| Pack high | 85.00 V | 85.00 V |
| Pack low | 48.00 V | **50.00 V** |
| Charge current | 7 A | **11 A** |
| Discharge current | 40 A | 40 A |
| Discharge, second level | 100 A | 100 A |
| Charge temperature high | 55 C | **65 C** |
| Discharge temperature high | 60 C | **65 C** |
| Charge temperature low | -1 C | **-5 C** |
| Discharge temperature low | -20 C | -20 C |
| MOSFET temperature high | 75 C | 75 C |

The 2.19 temperature code picks one of two groups. The charging group applies when more than 0.2 A flows in for a few seconds and the wheel is
not in use.

**A limit does not always cut power.** In the newer family, low cell or pack voltage does not switch the output off, and no fault does while the
controller reports the wheel in use. In 1.91, low voltage does ask for output off. See [bms/overview.md](overview.md#4-switching-the-output-off).

## Differences inside the old family
All eight share the same limits except:

| Image | Difference |
|---|---|
| 1.72 | MOSFET temperature cut-off 95 C, against 75 C in all later ones |
| 1.92 | Discharge 70 A and 130 A second level (standard: 40 A and 100 A) |
| 2.92 ("single battery") | Same discharge values as 1.92; charge current 14 A (standard: 7 A) |

2.92 is for a one-battery wheel. On a normal two-battery wheel it doubles the allowed charge current per pack.

## Differences inside the new family
| Image | Cell high | Charge A | Discharge A | Charge temp high / low | Discharge temp high |
|---|---|---|---|---|---|
| KSFL6 1.16, KSS16pA | 4.250 V | 12 | 55 | 65 / -1 C | 60 C |
| 2.03 | 4.300 V | 7 | 40 | 65 / -1 C | 60 C |
| 3.04 | 4.300 V | 10 | 40 | 65 / -1 C | 65 C |
| 2.14, 2.17, 2.18, 3.14, 3.16-3.18 | 4.300 V | 7 | 40 | 65 / -5 C | 65 C |
| 2.19 | 4.300 V | 11 | 40 | 65 / -5 C | 65 C |

Also: KSFL6 and KSS16pA use a 60.00 V pack-low and 85 C MOSFET cut-off.
2.19 is 2.18 with a higher charge limit and two changed battery chip current limits for sleep.
On DVC1124 packs, 2.14 checks only two of the three temperature sensors; 3.14, 3.16 and all later builds that support them check three.
On SPI-chip packs all four are checked.

Balancing settings: start at 3.600 V per cell with a 20 mV difference (30 mV in 3.04, and on SPI-chip packs
from 2.17 onward); 3.800 V and 50 mV in KSFL6 and KSS16pA.

## Customer builds that replace a sensor reading
These builds overwrite one or two battery temperature readings with an average of other sensors:

| Image | Changelog | What the code does |
|---|---|---|
| 3.16 `B_Temp4` | "Optimize Temperature 4 Temperature Display" | Sensor 4 = average of 1, 2, 3 |
| 3.17 `B_Temp2` | "Optimize temperature collection 2" | Sensor 2 = average of 1, 3, 4 |
| 3.18 `B_Temp1_2` | "Temp1_2" | Sensors 1 and 2 = average of 3 and 4 |

The substitution runs on the four-sensor hardware type (SPI-chip packs). DVC1124 packs are read normally. It is not only a display change: the over- and
under-temperature checks read the same values. A hot spot at a replaced sensor would not be seen.
There is no test for whether the sensor has actually failed.

**3.14 `Working_powe`** turns off the warning for a faulty internal supply voltage. See [bms/changelog.md](changelog.md#314-the-hidden-warning).

These four are not general updates. They should not go on a healthy battery. The three temperature builds look like
workarounds for packs with a failed sensor (likely, from the names); the safe fix for such a pack is repair.

No S16 build was found that replaces a cell voltage. This was looked for only in the differences between related builds.

## Saved settings
The new family keeps its limits in flash and loads them at start. Defaults are written only if the saved copy
is damaged or its marker is not `0x20220430`. Every new-family image uses that same marker, so moving between
these versions probably keeps the old limits. Two other paths also restore defaults: a serial command, and a
capacity-setting routine. Whether KingSong's update tool uses them was not checked.

## All builds, in date order
"DVC1124" shows whether the build has code for that battery chip. All 20 have code for the SPI chips. The notes are KingSong's own.

| Version | List name | Date | DVC1124 | KingSong's note | Caution |
|---|---|---|---|---|---|
| 1.72 | `KSS16BA` | 2024-03-26 | No | 1. Optimized low-power wake-up. 2. Switch power judgment. |  |
| 2.88 | `KSS16+A_NotPower` | 2024-05-30 | No | Optimize power failure firmware. |  |
| 1.90 | `KSS16+BateA` | 2024-06-20 | No | Optimize MOS faults |  |
| 2.89 | `KSS16+B` | 2024-07-19 | No | No humidity alarm  | Removes the humidity warning |
| 2.90 | `KSS16+B` | 2024-07-24 | No | Cancel MOS fault alarm.  | Removes the humidity warning and the faulty charge switch check |
| 1.91 | `KSS16+A` | 2024-08-31 | No | Wake up 10A overcurrent judgment |  |
| 2.92 | `KSS16+a1` | 2024-09-13 | No | Single battery version, overcurrent parameter adjustment. | Single-battery wheels only |
| 1.92 | `KSS16+Adb` | 2024-09-25 | No | Optimize parallel battery differential charging and discharging protection. | Higher discharge limits |
| 1.16 | `KSFL6` | 2024-10-28 | No | s16 new soft | Balancing likely drains some wrong cells |
| 2.18 | `KSS16pA` | 2024-10-30 | No | Test |  |
| 2.03 | `KSS16+A_special` | 2025-06-27 | No | Compatible with the earlier versions of S16 |  |
| 2.14 | `KSS16+A_afe` | 2025-11-19 | Yes | New hardware version |  |
| 3.04 | `KSS16+A_chg` | 2026-03-07 | No | Dealing with the problem of voltage difference and excessive current balance between the batteries on both sides of some vehicles when they are turned on |  |
| 3.14 | `KSS16BA_Working_powe` | 2026-06-12 | Yes | Designated version change customer working power failure | Hides a warning |
| 3.16 | `KSS16+B_Temp4` | 2026-08-12 | Yes | Optimize Temperature 4 Temperature Display | Replaces a temperature reading |
| 2.17 | `KSS16+A` | 2026-08-24 | Yes | 1. Optimize the MOS logic for charging and discharging 2. Optimize the control logic for low voltage batteries in series 1-6. After upgrading the firmware, enable automatic balancing when the battery is fully charged and idle. After multiple charging and discharging cycles, it can significantly narrow the voltage difference of individual cells and control it in a lower range. 3. Add compatibility for new generation architecture hardware systems and adapt to more new hardware platforms |  |
| 3.17 | `KSS16+B_Temp2` | 2026-09-28 | Yes | Optimize temperature collection 2 | Replaces a temperature reading |
| 2.18 | `KSS16+A` | 2026-10-21 | Yes | Test firmware, upgrade prohibited | KingSong: upgrade prohibited |
| 3.18 | `KSS16+B_Temp1_2` | 2026-11-09 | Yes | Temp1_2 | Replaces two temperature readings |
| 2.19 | `KSS16+A` | 2026-11-13 | Yes | Increase the error threshold caused by long-term storage and charging |  |

No caution means no specific problem was found, not that the build has been shown to be safe.
