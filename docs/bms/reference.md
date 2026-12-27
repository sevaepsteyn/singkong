# Battery (BMS) 1.91: reference

**New here? Read [bms/overview.md](overview.md) first.** It explains the newer program (2.19). This page has the limits, functions and addresses of
the older one.

Image: `firmware/bms/KSS16+A_v191_id853.bin` (74,052 bytes), internal name `KSS16+A-3038-1.91`.
1.91 is the newest standard build of the older program. How later builds differ is in [bms/versions.md](versions.md) and
[bms/changelog.md](changelog.md). Nothing was tested on hardware; one function was
run in an emulator. "Likely" marks inference.

## Layout
| Region | Use |
|---|---|
| `0x08000000` | Bootloader (separate image) |
| `0x08003000` | This application (region ends at `0x0801C000`) |
| `0x08500200` | Saved settings; first halfword is a `0x9878` marker |
| `0x08500BE7` | Stored image length |
| `0x08500BF1` | Update flag read by the bootloader |

ARM Thumb code, Cortex-M0+ class (likely). The peripheral addresses resemble CMSemicon CMS32/BAT32
parts; the BAT32G157 fits best, the chip was not seen: see [chips.md](chips.md#microcontroller). RTOS: FreeRTOS.
This build supports only the SPI type of battery chip: see [bms/chips.md](chips.md).

## Tasks
| Task | Entry | Role |
|---|---|---|
| vTaskTaskUserIF | `0x08013BC0` | Prints runtime/debug info when enabled |
| AHT_Scan | `0x0800C9A4` | Temperature/humidity sensor; also validates protection settings (delay 1500 ticks) |
| RecordStore | `0x0800CA5C` | Event log (by name) |
| Thread_200 | `0x0800C960` | Housekeeping, delay 200 ticks |
| Safety_Ctrl | `0x0800CA80` | Turns charge/discharge MOSFETs on or off, delay 10 ticks |
| Status_Create | `0x0800CAA0` | Evaluates all alarms and protections, delay 10 ticks |
| AFE_Scan | `0x0800C984` | Reads the battery front-end chip, delay 10 ticks |
| watchdog | (timer) | Watchdog |

## Factory-default limits (table at `0x08014C54`)
Alarm values live at RAM `0x2000669E`, protection at `0x200066CE`, a third set at `0x200066B8`
(likely recovery levels). Temperatures are stored in 0.1 K and converted with a 273.0 offset.

| Limit | Alarm | Protection | Third set |
|---|---|---|---|
| Cell high | 4.240 V | 4.250 V | 4.150 V |
| Cell low | 3.000 V | 2.500 V | 3.000 V |
| Pack high | 84.80 V | 85.00 V | 83.00 V |
| Pack low | 60.00 V | 48.00 V | 60.00 V |
| Charge current | 6 A | 7 A | |
| Discharge current | 35 A | 40 A | |
| Discharge current, second level | | 100 A | |
| Charge temperature high | 53 C | 55 C | 50 C |
| Discharge temperature high | 55 C | 60 C | 50 C |
| Charge temperature low | 3 C | -1 C | 0 C |
| Discharge temperature low | -10 C | -20 C | -10 C |
| MOSFET temperature high (likely) | 70 C | 75 C | 65 C |
| Ambient temperature high (likely) | 65 C | 70 C | 65 C |
| Ambient temperature low (likely) | -20 C | -30 C | -20 C |

Limits imply 20 cells in series. Each check needs several consecutive bad readings before acting.

`0x080096BC` forces most temperature and current settings back to fixed values. `0x08009820` only resets
voltages outside wide ranges: cell high 3.300-4.500 V, cell low 2.000-3.600 V. A changed cell-high limit
inside that range is therefore kept.

## Protection functions
| Function | Check |
|---|---|
| `0x080092CC` | Cell overvoltage |
| `0x08010078` | Cell undervoltage |
| `0x080093CC` | Pack overvoltage (likely) |
| `0x08010138` | Pack undervoltage |
| `0x08006404` | Charge overcurrent |
| `0x08007458` | Discharge overcurrent |
| `0x080073B0` | Second-level discharge overcurrent |
| `0x080061F0` / `0x08006300` | Charge temperature high / low |
| `0x08007230` / `0x080072F0` | Discharge temperature high / low |
| `0x080115C4` / `0x080115D0` | MOSFET off / on (1 = charge, 2 = discharge) |

**What a fault does.** `0x08008718` turns the output off for a low cell or pack voltage, among other faults. Run in an emulator with only the
cell-low flag set, it asked for the output switch off. The newer program does not: see
[bms/overview.md](overview.md#4-switching-the-output-off).

## Serial protocol
Pylontech-style ASCII-hex frames:
`~` VER(25) ADR CID1(46) CID2 LENGTH INFO CHECKSUM CR

- Parser `0x0800D3D8` / `0x0800D314`, checksum `0x080111D0`, dispatcher `0x0800D498`.
- Standard commands: `42` measurements, `44` alarm status, `47` parameters.
- KingSong commands: roughly `90`-`E7`, plus `FF`. The dispatcher uses jump tables.
- Decoded so far: `9B` switches discharge MOSFET off/on; `A7`, `A8`, `BD`, `D6` and others write settings;
  `FF` is a maintenance command, including clear settings and restart into update mode.
- No password or login check was found between the parser and these handlers. Not every handler was read.
- The replies to `42`, `44`, `C1` and `C2` were taken from the program in the emulator (2.19, [pack_frames.py](../../sim/pack_frames.py)) and are what the
  simulator's [stand-in pack](../simulator.md#battery-packs-and-display) sends. `42`: 20 cell voltages in millivolts, 8 temperatures in tenths of a kelvin,
  then current, voltage and capacities, likely in hundredths. `C1`: the name `KSS16+A-3062-2.19`. All 20 controller versions took these replies, and ask
  for the four in turn.
- The reply carries a pack number: 1 or 2, by an argument of the handler `0x08008F00`. What sets it on a wheel was not traced. The controller asks for
  pack 1 on both of its lines.

Binary frames `AA 55 ...` carry firmware transfer: types `71`-`74` (start, next, acknowledge, end), 448-byte
blocks. The application can read its own flash in these blocks, likely to update another BMS.

## Update sequence
`FF` with argument `50`: interrupts off, MOSFET shutdown, save state, write `AA AA AA AA` to `0x08500BF1`,
reset. The bootloader (`KSS16+Boot`) should then take over. No signature check in either image;
see [bms/bootloader.md](bootloader.md).
How an update gets here from the phone is in [updates.md](../updates.md#battery-update).

## Rebuilding
2.19 can be rebuilt from source to the same bytes: see [rebuilding.md](../rebuilding.md). Read in the code of 2.19:
- `0x08009660` jumps by a table placed after the call: a count, one byte for each case, one for the rest. 10 places use it.
- The table at `0x08012036` (4 bytes for each entry) is read by `0x0800D91C` without a check of the entry number.
- `0x08004300` holds a number (`0x145519B5`) that nothing was found to use.

## Open questions
- Exact microcontroller and SPI battery chip (candidates in [bms/chips.md](chips.md)).
- Full decode of commands `90`-`E7`. Which ones a phone can send is in [controller/reference.md](../controller/reference.md#commands-passed-on-to-the-battery).
- Real time per tick, needed to turn sample counts into delays.
