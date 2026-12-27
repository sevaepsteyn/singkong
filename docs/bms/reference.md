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

## Chip wiring
What battery program 2.19 sets up and uses on its chip, **run from power-on in the boot probe**
(`.venv/bin/python -m sim.probe --part battery`, [simulator.md](../simulator.md#the-battery-in-the-probe)), 2.5 s of its time, with
the bootloader's bytes below it as in a pack. `sim/tests/test_battery_probe.py` compares the table of pins with the run.

**How far this can be trusted.** The chip's own manual was not found; that of two sister chips was, later ([chips.md](chips.md#microcontroller)). The names are from the maker's register list for the
BAT32G157, and how a register is used is from the maker's driver code, which KingSong's program repeats nearly word for word
([sources](../sources.md) [60]). The probe's answers are made up from those two. Nothing was measured on a board, and the
chip itself was not seen. The devices on the pins were all silent in this run.

| Part (the list's name) | What the program does with it | How known |
|---|---|---|
| Clock | Works out 48 MHz: option byte `0x080000C2` (`F0`, in the bootloader's file) with the divider register `0x40021C20` (0). Sets the tick to 48,000 cycles: 1 ms | Read, `0x08004C68`; run |
| Interrupts (`INT`) | A flag byte and a mask byte for each source at `0x40006000` and `0x40006100`. Left unmasked: serial 0 and 1, sent and received (sources 7, 8, 10, 11). The converter's flag (22) is polled, not served | Run; driver code |
| Serial unit 0 (`SCI0`, `0x40041000`) | **9,600 baud** (9,615 by the driver's formula). Sends on PB00, receives on PH02. Takes only frames with the byte `A5` before `~` and pack number 2, and answers with `AA` before `~` | Read, `0x080095DC`, `0x080094E4`; run |
| Serial unit 1 (`SCI1`, `0x40041200`) | **115,200 baud** (115,385). Sends on PC03, receives on PC04. Takes plain `~` frames; answers as pack 1. A frame for pack 2 is passed on to unit 0 with `A5` before it | Read, `0x08009600`, `0x08009554`, `0x08004B50`; run |
| Transfer controller (`DMA`, `0x40005000`) | Sends every reply: a block of 16 bytes in RAM (table at `0x20000000`) names the bytes and the unit's send register; the program asks for the first transfer itself | Read, `0x08004D54`, `0x08004E68`; run |
| Converter (`ADC`, `0x40045000`) | Measures inputs 0, 1, 2 and 26, and input 129 (an inside source, by its number; which was not looked up). Each conversion is started and waited for | Run; read, `0x08003710` |
| Timer unit 1 (`TM81`, `0x40042180`) | Channel 0 as an interval timer: 60,000 counts of the clock / 32,768, about 41 s. Its source (27) stays masked in this run | Run; driver code |
| Flash (`FMC`, `0x40020000`) | Writes its settings to the data flash byte by byte at the first start, as the driver's `ProgramPage` does | Run; read, `0x080118B4` |
| Watchdog (`0x40021001`) | Served with `AC` from the idle task. The bootloader file's option byte at `0x080000C0` (`FE`) switches it on with its longest wait, 65,536 counts of a slow clock: **about 4.4 s** at the usual 15,000 a second, 3.3 to 6.6 s over the 10,000 to 20,000 the datasheet [61] allows | Run; byte read; its meaning from the sister chips' manual [140], table 14-3 |
| Battery chip (DVC1124) | **No bus part of the chip is used.** The program moves two pins itself: clock PD05, data PD06 (table at `0x20000684`: port 3 pin 5, port 3 pin 6). Address `40` to write, `41` to read | Read, `0x08003BF0`; run |

**Pins.** The program numbers the ports 0 to 3; the register list calls them A to D (read: its pin functions at `0x08007F98`,
`0x08007FAC` and `0x08008194` index the list's `PCLR`, `PREAD` and `PSET` registers by that number). So the firmware's "P3.4" is PD04.
"Set or cleared" and "read" are what the program did in the run; a pin read only through a chip part, such as a serial input, shows "No".

| Pin | Set up as | Set or cleared | Read one at a time | Use |
|---|---|---|---|---|
| `PA03` | in | No | Yes | Not traced to a part. Low keeps the pack awake ([overview.md](overview.md#8-sleep)). The bootloader waits on this pin ([bootloader.md](bootloader.md)) |
| `PA04` | out | Yes | No | Not traced |
| `PB00` | out | Yes | No | Serial unit 0, send (pin function 5) |
| `PB04` | out | Yes | No | Not traced |
| `PB05` | open-drain out | Yes | No | Not traced |
| `PC03` | out | Yes | No | Serial unit 1, send (pin function 5) |
| `PC04` | in | No | No | Serial unit 1, receive (input choice 2 at `0x400409A4`) |
| `PC05` | in | No | Yes | High while a charger is there (run) |
| `PC06` | out | Yes | No | Not traced |
| `PC07` | in | No | Yes | Likely the load: going high after a cut brings the output back (run) |
| `PC08` | out | Yes | No | Not traced |
| `PC09` | out | Yes | No | Not traced |
| `PC10` | in | No | Yes | Not traced to a part. Low keeps the pack awake ([overview.md](overview.md#8-sleep)) |
| `PD03` | in+pull-up | No | No | Not known ([changelog.md](changelog.md#pin-p33)) |
| `PD04` | in+pull-up | No | Yes | Read once at start: low means a DVC1124 pack ([chips.md](chips.md)) |
| `PD05` | open-drain out | Yes | No | Battery chip, clock |
| `PD06` | open-drain out | Yes | Yes | Battery chip, data |
| `PD07` | open-drain out | Yes | No | A second bus moved by hand, likely its clock. Which device was not traced |
| `PD08` | open-drain out | Yes | Yes | The same bus, likely its data |
| `PD09` | out | Yes | No | Not traced |
| `PD10` | open-drain out | Yes | Yes | A third bus moved by hand, likely its data. Which device was not traced |
| `PD11` | open-drain out | Yes | No | The same bus, likely its clock |
| `PH02` | in+pull-up | No | No | Serial unit 0, receive (input choice 4 at `0x40040984`) |

Pins PA00 to PA02 are left as analog inputs (the reset state) and are the converter's inputs 0 to 2 by their numbers (likely).

**What the run showed besides**
- **The whole program starts and answers.** With only the answers listed in [simulator.md](../simulator.md#the-battery-in-the-probe) it starts its tasks, and
  answers the controller's four requests (`42`, `44`, `C1`, `C2`) sent to serial unit 1. `C1` is byte for byte what the single-function runs
  recorded. `C2` carries the 17 letters `KSC02AV0222D08***` when no serial number is saved (the earlier recording had zeros there, because
  memory was not set up by the program in that run).
- With every device silent, the status reply (`44`) after 5 s has **one flag more than a healthy pack**: bit 3 of the hex digit at
  place 87 of the frame. It is none of the 17 flags listed in [controller/reference.md](../controller/reference.md#battery-faults), and not a fault: it says how pin PC07 stands (below).
- **1.91** starts the same way: 48 MHz, a 1 ms tick, the same two serial units at the same speeds. It leaves unmasked: an outside pin's
  source (3), serial 0 and 1 received (8, 11), a timer of unit 0 (18) and source 36. It writes text to unit 1 (`goto0x9875`, three times,
  then `Rease+write`), then moves PC00, PC01 and PB06 by hand with waits between (likely its SPI battery chips). It answered no request within 3 s; why was not traced.
- **The bootloader alone** (no program above it) sets unit 1 to 115,200, sends ` ff ff Ver=1c` there (1c is 28, its version) and stays in its loop.

**What the second chip showed** (27 December 2026: run from power-on on the simulator's [battery chip](../simulator.md#the-batterys-chip), whose parts are
written from the sister chips' manual; 2.19 unless named; `sim/engine/test/batterychip.test.js`)
- **PD04 chooses the wiring at the start.** Low (DVC1124 pack): the pins are as in the table above. High: PB06, PC00 and PC01 are set up as outputs and PC02 as an input with
  pull-up, and PA04, PD05 and PD06 are left alone. PB06, PC00 and PC01 are the pins 1.91 moves too, so these are likely the wires to the SPI battery chips.
- **With every device silent the last field of the `42` reply** (four digits before the check sum) is `3C41` when PD04 is low and `0000` when it is high. What it is was not traced.
- **Flash it writes at a start.** The first start with empty settings writes the pages `0x0803B800`, `0x0803BC00`, `0x0803C800` and `0x0803CC00` (with the pages behind each) and
  the data flash at `0x08500200` and `0x08500A00`. A second start, with all of it kept, still erases and writes `0x0803C800` and `0x0803CC00`, 288 writes each,
  and nothing else. Run in the probe and on the simulator's chip alike. What is kept there was not traced.
- **How long a flash write holds the program up.** The datasheet [61] gives 24 millionths of a second for a write and 4 ms for erasing a page, and by the
  manual [140] a program that runs from flash stands still for that time.
- **Which programs start.** The eleven files 2.03, 2.14, 2.17, 2.18, `KSS16pA`, 2.19, 3.04, 3.14, 3.16, 3.17 and 3.18 start and give their name when asked (`C1`). The older
  nine use parts that 2.19 does not: 1.72, 1.90, 1.91, 1.92, 2.88, 2.89, 2.90 and 2.92 the edges of outside pins (`INTM`, `0x40045B38`), and KSFL6 1.16 timer unit 0 (`TM40`, `0x40041D80`).
- **Two packs on one line (read, 2.19).** Pack 1 passes a frame for pack 2 on to its slow line with `A5` before it (`0x08004B50`). An answer that comes back there, with `AA` before `~`,
  goes on to the fast line (`0x080094E4`, `0x08004C10`). So the slow line likely joins the two packs. Run with two packs of 2.19 joined there in the simulator: a `42` request for pack 2 on pack 1's fast line
  goes over with `A5`, and the second pack's own cell voltages come back (`sim/engine/test/realpack.test.js`).

**What a whole pack showed** (27 December 2026: 2.19 from power-on on the simulator's chip with a simulated battery chip and cells, [simulator.md](../simulator.md#a-real-pack);
`sim/engine/test/realpack.test.js`)
- **Byte 37 of the status data** tells how pins and switches stand (read, `0x080045D4`, from `0x20001817`): bit 1 charging on, bit 2 output on, bit 5 the charger's input (PC05), bit 7 pin PC07
  turned round, likely the load's input. Bit 7 is the "one flag more" of a pack with silent devices.
- **Byte 39 of the status data:** bit 0 the charge switch and bit 1 the output switch do not do as told; bit 3 the electronics' supply (read, `0x08011148`, `0x20001819`; bits 0 and 1 also run). The voltages are
  converter input 0 × 16/54 (charge, `0x2000182D`) and input 26 × 16/50 (output, `0x2000182F`) in 10 mV (`0x08009958`): likely the drive of the switches' gates.
- **Pin PC05 is the charger's input: high while one is there.** Charging goes on 0.6 to 0.8 s later, and was still on 12 s after the charger was gone.
- **The status request carries "at rest".** Controller 2.55 sends `~25014644C0040100FCCE` while it is in use and `~25014644C0040101FCCD` at rest: the second data byte. With 00, or without the byte, the pack takes the wheel to be
  in use for the next 1,000 passes, about 250 s (`0x20001832`).
- **The current in the `42` reply** is in hundredths of an ampere, negative while current flows out.
- **Cells 17 and 19 read low for about the first half minute** after a start: 3,769 mV for a cell at 3,944 after 15 s, seen in one run. Their smoothed values start from the
  wrong inputs, 17 to 20, of which 17 and 19 are joined to a neighbour. In our model such an input reads 0; what a real pack's reads is not known.
- **When the battery chip stops answering** the last readings stay in the `42` reply. The program counts readings tried (`0x200005F0`) and right (`0x200005F8`). What it does after a longer silence was not run.

## Open questions
- Exact microcontroller and SPI battery chip (candidates in [bms/chips.md](chips.md)).
- Full decode of commands `90`-`E7`. Which ones a phone can send is in [controller/reference.md](../controller/reference.md#commands-passed-on-to-the-battery).
- What is on pins PA03, PA04, PB04, PB05, PC06, PC08 to PC10 and PD07 to PD11 of 2.19 ([Chip wiring](#chip-wiring)), and what converter inputs 1 and 2 measure (likely two thermistors).
- Whether serial unit 0 (9,600 baud) joins the two packs on a wheel. Two simulated packs work that way.
- What the last field of the `42` reply is, and what 2.19 keeps at `0x0803C800` and `0x0803CC00`, which it writes again at every start.
