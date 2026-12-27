# Battery: which chips it uses

Worked out from how the BMS firmware talks to its chips. No board was opened, so no marking has been read.
"Likely" marks inference.

## Result
| Part | S16 Pro packs |
|---|---|
| Battery chip | Two hardware types: **DVC1124** (very strong match), or a set of four chained SPI chips (**not identified**) |
| Microcontroller | CMSemicon **BAT32G157** (likely): its memory addresses and port registers fit; the BAT32G139 named here before does not |

The battery chip measures cells and current and drives the charge and discharge switches.

## Which S16 build supports which battery chip
| Builds | SPI chips | DVC1124 |
|---|---|---|
| Old family (1.72, 1.90-1.92, 2.88-2.90, 2.92) | Yes | No code found |
| KSFL6 1.16, KSS16pA, 2.03, 3.04 | Yes | No code found |
| 2.14, 2.17-2.19, 3.14, 3.16-3.18 | Yes | Yes |

Method: the SPI command table was searched for in every image, and so was the check table the DVC1124 driver uses.

- The SPI hardware is therefore the original type. DVC1124 support was added by 2.14, which KingSong describes as "New
  hardware version". It describes 2.03, which has no DVC1124 code, as "Compatible with the earlier versions of S16".
- Builds with both read pin P3.4 at start-up into `0x200005E0`: 0 = DVC1124, not 0 = SPI chips.
- **Likely risk:** a build without DVC1124 code could not read a DVC1124 pack. Going back to 1.91, 2.03 or 3.04
  on such a pack could leave it without working measurements. The bootloader does not check for this.

## DVC1124
Made by Nanjing Jiche (Devechip): one chip for 5 to 24 cells. Compared with its datasheet, V0.6 (6 March 2023).
Firmware addresses are for S16 BMS 2.18.

| Property | Datasheet | Firmware |
|---|---|---|
| I2C address | `0x40` write, `0x41` read | Same |
| Check byte | CRC-8, polynomial `0x07`, start 0, after every data byte | Same (table `0x0801205A`) |
| Registers | `0x00` to `0x8F` | Highest one read is `0x8F` |
| Cell voltage | 0.1 mV per step | Same |
| Current (fast reading) | Signed 16-bit, 5 uV per step | Signed 16-bit, 5 mA per step: fits a 1 milliohm shunt (inferred) |
| Second overcurrent level | 4 mV and 4 ms steps, 4 to 256 mV, at most 1,020 ms | Threshold and delay divided by 4 |
| Short circuit | 10 mV and 7.81 us steps, 10 to 640 mV | Threshold divided by 10, delay by 8 |

The smaller DVC1110, DVC1114 and DVC1117 have too few cell inputs for a 20-cell pack (inferred from their names).

**Registers.** The datasheet has no register list, so these meanings come from the firmware: read in 2.19, and run in the simulator, where a chip built from this table gives the program the right
cells, current and temperatures ([simulator.md](../simulator.md#a-real-pack), `sim/engine/test/realpack.test.js`). Two bytes: the higher first.

| Register | Use |
|---|---|
| `0x00` | What cut the current, kept until written as 0. Bit 0: short circuit ("battery chip cut-off 2" in the status reply); bit 1: charge current; bit 2: discharge current ("cut-off 1") |
| `0x01` | Mode: `0x0E` sleep, `0x0F` shut down |
| `0x02`-`0x03` | Current, fast reading. Positive is out of the pack; the program turns the sign round |
| `0x04`-`0x06` | Current, slow reading, 20 bits. In the last four bits, bit 1: output on, bit 0: charging on |
| `0x07`-`0x0C` | Voltage of the cells' row, at PACK, at LOAD: 12.8 mV per step |
| `0x0D`-`0x10` | The chip's own temperature, its 1.8 V |
| `0x11`, `0x13`, `0x17` | The three thermistors (inputs GP1, GP2, GP4) |
| `0x1D`-`0x4C` | The 24 cell inputs. The 20 cells are on inputs 1 to 16, 18, 20, 22 and 24 |
| `0x51` | Switches: bits 0 and 1 charging, 2 and 3 output. Bit 4 is always set; not decoded |
| `0x5E`, `0x5F` | Overcurrent thresholds for discharging and charging (likely in this order). Bit 6: in use |
| `0x60`, `0x61` | Their delays, 4 ms per step |
| `0x62`-`0x63` | Short-circuit threshold (bit 6: in use) and delay |
| `0x67`-`0x69` | Cells to balance: inputs 24 to 17, 16 to 9, 8 to 1 |
| `0x55`-`0x58`, `0x6A`, `0x70`, `0x76` | Fixed setup values, not decoded |

**What all eight programs with DVC1124 code set** (run, 2.14 to 3.18, the same in each): `0x5E` = `59`, `4A`, `12`, `FF`; `0x62` = `54`, `3F`. That is 25 steps of 4 mV for one direction after 72 ms, 10 steps for
the other after 1.02 s, and 20 steps of 10 mV for a short circuit after about 0.5 ms. With a 1 milliohm shunt: 100 A, 40 A and 200 A. If the chip counts its steps from
one, as its range of 4 to 256 mV in six bits suggests, they are 104, 44 and 210 A.

Register `0x8F` is read as a type or revision number. The datasheet does not explain it, so the variant with value
`0x18`, which gets the 2.18 current correction, is still unknown.

## The SPI chips
| Property | Seen in the firmware (2.18) |
|---|---|
| Arrangement | Four chips in a chain, 5 cells each, 20 in total; room for 6 cells per chip |
| Commands | `0100`, `0101`, `0200`-`0203`, `0300`, `0301`, `0400`, `0401`, each with a 2-byte check (table `0x08012032`) |
| Check | PEC15, the scheme used by Analog Devices LTC68xx chips |
| Data | 6 bytes plus 2 check bytes per chip |
| Cell voltage | About 0.183 mV per step (6 V / 32768) |
| Current, pack voltage | About 9.115 mA and 1.465 mV per step |
| Temperature | Two inputs per chip |
| Also does | Balancing, charge/discharge switches, overcurrent and short-circuit cut-off |

**Best candidate: DVC1006**, from the same maker. Search summaries of distributor pages describe 3 to 6 cells, SPI,
a 15-bit voltage converter, a current converter, six balancing drivers, charge/discharge drivers and hardware
cut-offs. All of that fits.

Not confirmed: that it can be chained, that it uses PEC15, its commands and its step sizes. The same pages list one
external temperature input, against two readings here; the second could be internal. No datasheet could be opened.

## Do the chips protect the pack on their own?
Partly.

- On both hardware types the firmware sets overcurrent and short-circuit limits inside the battery chip. These do not
  use the cell or temperature readings that some customer builds replace.
- The DVC1124 can also cut off on cell voltage, but only if a limit is set. Whether this firmware sets one is unknown.
- The DVC1124 datasheet lists no cut-off for battery temperature, only for the chip itself overheating. On these
  packs, protection against a hot battery depends on the firmware. The builds that replace temperature readings do so
  only on SPI-chip packs.

## Microcontroller
Cortex-M0+ class, with BAT32-style peripheral addresses. The old family's initial stack pointer is about
`0x20007938`, so it uses about 30 KB of RAM. BAT32G137 (12 KB) and BAT32G135 (8 KB) are too small.

**Likely a BAT32G157** (26 December 2026). No board was opened; this rests on the maker's own files compared with the firmware:

| | Battery firmware | BAT32G157 | BAT32G139 |
|---|---|---|---|
| Program memory | From `0x08000000` (handlers point to `0x0800....`) | `0x08000000`, 256 KB | `0x00000000`, 256 KB |
| Data memory | Settings at `0x08500200` | `0x08500200`, 2,560 bytes | `0x00500200` |
| RAM | Up to about 30 KB | 32 KB | 32 KB |
| Port registers named in 2.19 | `0x40040000`, `+0x40`, `+0x50`, `+0x60`, `+0x70`, `+0x80`, `+0x900`, `+0x920`, `+0x9E0` | All nine are registers: port A, its set, clear and read registers, pin function settings | Four of the nine |

The memory addresses are from the pack description files the maker publishes for each chip; the registers from the register list in the
BAT32G157 pack (0.12.0) and the BAT32G139 pack (0.13.0). The BAT32G179, BAT32A239 and BAT32A279 also start at `0x00000000`. The
BAT32G157 datasheet (Rev 1.7) gives a 48-pin and a 64-pin package, a 64 MHz top speed, 32 interrupts and a watchdog on a 15 kHz
oscillator. A debug tool maker's page gives the same addresses.

What this does not show: which package, or whether it is the BAT32G157 or the "-S" kind (same addresses). Of 57 chip addresses
named in 2.19, 23 are registers in that list; the rest were counted by pattern and many are bases, not registers, or data that looks
like an address. `0x40082120` and its neighbours are not in the list and are not explained. The pin names on these pages, such as
P3.4, are the firmware's numbers: its ports 0 to 3 are the BAT32G157's A to D, so P3.4 is PD04 (read, 2.19 at `0x08007F98`; the pins are in
[reference.md](reference.md#chip-wiring)).

**What 2.19 and 1.91 do on it** (run from power-on in the boot probe, whose chip answers are made up; not on a board): both work out a clock
of 48 MHz and set a 1 ms tick. 2.19 talks to the DVC1124 by moving pins PD05 and PD06 itself; it uses no bus part of the chip for that.
In the first 1.67 s of its time 2.19 uses only instructions and addresses that a Cortex-M0+ has (run on the simulator's core, which refuses
others: [simulator.md](../simulator.md#the-smaller-processor-of-the-batterys-chip)). That fits the BAT32G157; it does not prove it.

**The chip's own user manual was not found, but that of two sister chips was** (27 December 2026): BAT32A239 and BAT32A279 ([140] in [sources.md](../sources.md#chip-documents)).
For the parts that 2.19 uses, the registers in it have the names and the places that the BAT32G157's own register list [60] gives. Seen to differ:
- **Transfer controller:** which table entry belongs to which source; and two registers with which a program asks for a transfer itself (`IFPRCR` at `+0C`, `DMAIF` at `+10` and `+14`), which the manual does not have. What those two do is known only from their names and from how 2.19 uses them (`0x08004E68`).
- **Interrupts:** the numbers of the sources, and 64 of them against 96.
- **Pins:** 16 on a port against 8.

A part that has the same registers most likely works the same way. That is an inference: nothing was compared on a chip.

## Photo search (25 December 2026)
No photo of an S16 or S16 Pro battery board with its chips visible was found. The chip identification above still
rests on the firmware alone.

**Best source: a video of an original S16 battery** (Marty Backe, "KingSong S16 BMS Bricked And Then Fixed", June
2024). The board is shown from 23:07 to about 26:00. A grey insulating sheet covers the chips, so neither battery
chip type can be confirmed or ruled out. What can be seen:

- Cell pads labelled up to `U19+/U20-`, which fits 20 cells in series.
- A five-hole header with labels that read as `GND`, `SWCLK` and `SWDIO`, exposed through a window in the sheet.
  That is a standard ARM debug port. Whether it is locked is unknown.
- Large power transistors at the cable end, rows of small parts by the cell pads (likely balancing), and an inductor
  marked `470`.

The BMS stopped working after a firmware update. The video description says it was later brought back to life.

**Not S16 evidence:** Google Images shows a sharp close-up of a green board next to a Facebook post about an S16 with
error 27. The post contains no such photo, and the board is labelled `U27+/U28-`, too many cells for an S16 pack.
It is probably from another model, such as the S22.

## How to settle the rest
A photo of the board with the grey sheet lifted would probably identify the chips. Look for a 48-pin square chip
(DVC1124), or four identical chips (SPI type). Repair shops are the likeliest source. Opening a pack is hazardous:
the board stays live at up to 84 V.

## Sources
What each one was used for is in [sources.md](../sources.md#chip-documents).

- [DVC1124 datasheet V0.6](https://bms.pub/uploads/soft/Datasheet/DVC1124%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C_V0.6.pdf)
- [DVC1006 product page, Semiee](https://www.semiee.com/e41ab5b4-da35-4f55-a5d1-eea258b68f56.html) (3 to 6 cells)
- DVC1006, search summaries only: [distributor page](http://motor-drive-ic.szczkjgs.com/products_4974.htm),
  [Easypower](https://www.easypowerinc.com/col22/14)
- [BAT32G139 on Keil](https://www.keil.arm.com/devices/cmsemicon-bat32g139gk80fa),
  [BAT32G137 on Keil](https://keil.arm.com/devices/cmsemicon-bat32g137-a)
- CMSemicon's device packs, BAT32G157 datasheet Rev 1.7 and SEGGER's page: [60], [61], [62] in [sources.md](../sources.md#chip-documents)
- [S16 battery video](https://www.youtube.com/watch?v=u5duw5mB9XY&t=1387s)
