# Display 1.13: reference

**New here? Read [display/overview.md](overview.md) first.** This page has the message tables and code addresses.

Image: `firmware/display/KS-S16DIS_v113_id41.bin` (28,236 bytes), dated 2025-08-19, changelog "findmy".
1.13 is the newest of the 11 display files. Nothing was tested on hardware; some
functions were run in an emulator. "Likely" marks inference. Message meanings marked "controller" come from the code that builds the message in
controller 2.55 (`0x0801648C`). Timers count passes of the main loop, about 100 a second, unless given in ticks (10 ms).
Byte numbers count from 0, starting after the `A5 55` sync.

## Layout
| Address | Use |
|---|---|
| `0x08000000` | Bootloader (separate image, not published, not examined) |
| `0x08004000` | This application |
| `0x08004300` | First-run function pointer (`0x08009715`) |
| `0x08004304` | Chip-ID checksum, blank in the download |
| `0x08004310` | Four words that must agree with each other (they do); the result is ignored |
| `0x0803D000` | Update flag page |

Chip: STM32F103/GD32F103-style, 256 KB flash or more (likely, from peripheral and flash addresses).
Plaintext, not encrypted. Small RTOS with a startup task (`0x08004A70`) and three worker tasks:
`0x08004BA0` (messages and screen), `0x0800702C` (Find My outputs), `0x08009914` (voice number pulses on PA0/PA1).

## Link to the controller
SPI2, display as slave, 8-bit, DMA, 21 bytes per transfer. No UART use was found.
The controller's side agrees: started in the [simulator](../simulator.md), all 20 controller versions make such a transfer every 20 ms
on their SPI bus 3, with pin PD2 low; one in ten carries a message. See the controller's [board wiring](../controller/reference.md#board-wiring).

**The reply** is queued by `0x08008028`: a zero, `A5 55`, 10 bytes, and their sum as two bytes, low byte first. Run in the emulator, 1.13, for
messages `01`, `02`, `09` and `23` ([display_frames.py](../../sim/display_frames.py)). The controller's code reads just that layout
([board wiring](../controller/reference.md#board-wiring)), and all 20 controller versions took such replies from the simulator's
[stand-in display](../simulator.md#battery-packs-and-display). When the reply goes onto the bus was not traced.
The receiver looks for `A5 55` at any bit offset, so it tolerates a misaligned start.

| Direction | Frame |
|---|---|
| To display | `A5 55`, 15 data bytes, 16-bit sum of those 15 bytes (low byte first) |
| From display | `00`, `A5 55`, 10 data bytes, 16-bit sum of those 10 bytes (low byte first), zero padding |

The sum is the only check. There is no encryption, sequence number or authentication.
Each valid frame resets a 50-pass timer (about 0.5 s). If it runs out, the display clears PB1. In the emulator, only unlocking or a padlock
request set it again, not normal messages. PB1 likely switches the supply of the screen and lights.

PB1 after power-on, in the emulator (`tools/boot_display.py`, with other messages):

| Messages | PB1 |
|---|---|
| Any | On at 0.12 s |
| None at all | Off at 2.5 s |
| Startup mode (1) only, not charging | Off at 3.0 s: 300 passes after power-on. Stays on if charging |
| Messages stop at 2 s | Off at 2.5 s. Stays off when they start again at 3 s |

## Screen and light outputs
Read in the code, and the pins were decoded this way in the emulator with the right pictures as a result.

The screen is 16 x 16, kept at `0x20001A54` as 16 rows of 16 bits; bit 0 is the left column. Four LED driver chips each show a quarter, over three wires
(select, clock, data; lowest bit first). Pins are switched by `0x080056C4` (low) and `0x080056C8` (high).

| Quarter | Select | Clock | Data |
|---|---|---|---|
| Top left | PA15 | PB3 | PB4 |
| Top right | PB5 | PB6 | PB7 |
| Bottom left | PB2 | PB10 | PB11 |
| Bottom right | PA4 | PA5 | PA6 |

Commands are `40`, then `C0` and 16 bytes, then `88` plus the brightness (0-7). Each byte holds four dots. This fits the TM1640 family of driver
chips (likely, from general knowledge; the chip was not seen).

| Light strips | Memory, 80 LEDs x 3 bytes | Output |
|---|---|---|
| First | `0x2000025C` | PB0 (TIM3 channel 3), built by `0x08009688` |
| Second to fourth | `0x2000034C`, `0x2000043C`, `0x2000052C` | PA9-PA11 (TIM1 channels 2-4), built by `0x080095B4` |

Each bit is one pulse, highest bit first: long (66) is 1, short (22) is 0. The colour order is likely green, red, blue, as on WS2812 LEDs.
The idle, riding and warning effects do not write the last 4 LEDs of strips 2-4, which keep the start-up colour. Those strips likely have 76 LEDs or fewer.

The font is at `0x0800ABE6`: 23 signs of 8 bytes, one byte per row, bit 0 on the left. "KS" is at `0x0800ACB2` and "16" at `0x0800ACD2`.

## Messages (data byte 0 is the type)
| Type | Meaning | Reply |
|---|---|---|
| `01` | Live status, below | `01`, byte 9 = `C8` while music mode is active |
| `02` | Two numbers and update progress, below | Default pattern `00 01 02 ... 09` |
| `09` | Light settings, below | `09` |
| `23` | Version query | `23 02 00 13 01 00 00 07 00 00`: version 1.13 is bytes 3-4 |
| `5C 46 4D` ("FM") | Find My control, new in 1.13 | `5C` |
| `B0` | Enter update mode | `C0` plus bytes from the request |
| `C1`, `C2` | Likely update stages | `C2 64 02 03 04 01 06 07 FF FF` |
| `D1`, `D2` | Likely production screen test, new in 1.11 | `D2`, rest as above |

Reply byte 7 is normally a leftover `07`; the code never fills it in.

### `01` live status
| Byte | Meaning | Basis |
|---|---|---|
| 1, low 4 bits | Screen mode: 0 battery, 1 startup "KS 16", 4 locked, 7 off, 9 shutdown "16", others riding | Code paths and bitmaps |
| 2 | Speed, whole km/h | Controller; multiplied by 62/100 in miles mode |
| 3, bits 0-6 | Battery 1 percent | Averaged with battery 2 |
| 3, bit 7 | Battery screen shows percent (1) or volts (0) | |
| 4, bits 0-6 | Battery 2 percent | |
| 4, bit 7 | Charging | Controller |
| 5 | Riding page, modulo 3: speed, volts, amps | "V" and "A" glyphs |
| 6 | Error code, shown as "Er" plus number, only at a standstill | Controller: internal code minus 200. All numbers: [troubleshooting.md](../troubleshooting.md#error-numbers) |
| 7, bits 0-6 | Voice message number, sent on PA0 as 3 pulses of number x 2 ms; PA1 is an enable (likely a separate voice chip) | Controller; pulses emulated |
| 7, bit 7 | Drives PA2; purpose unknown | Controller setting at `0x20003212` |
| 8, bit 1 | Braking: light effect 7 | Controller: measured slowing down |
| 8, bits 2, 3 | Turning: light effect 7 on one side; which bit is left is unknown | Controller |
| 8, bit 4 | Speed at or above alarm 3: light effect 9, red | Controller, run in the emulator: not set at alarms 1 and 2 |
| 8, bit 5 | Padlock icon, in the locked state only | Controller: moved while locked, or lock refused |
| 8, bit 6 | Stop mode icon | Controller |
| 8, bit 7 | Any battery warning, not only low battery: blinks the battery bar | Controller |
| 9 | Amps, total of both batteries, without sign | Controller |
| 10 | Volts | Controller |
| 11 | Not used | |
| 12, low 3 bits, inverted | Brightness (likely) | |
| 13, bit 0 | RGB lights off | Skips all effects |
| 13, bit 1 | Music spectrum on | |
| 13, bit 4 | Miles instead of kilometres | |

### `02` numbers and update progress
| Byte | Meaning |
|---|---|
| 3, 4 (low 7 bits) | Update progress of battery 1 and 2, on the top and bottom halves (controller) |
| 5 | "AuP" screen: bit 7 = active, bits 0-6 = number (likely controller update progress) |
| 6 | "buP" screen: bits 0-6 = number (battery update progress, from the controller) |

### `09` light settings (byte 2 selects)
| Byte 2 | Meaning |
|---|---|
| `00` | Bytes 3-12 set the style for effects 1-10 |
| `01` | Preview effect (byte 3) in style (byte 4) for 250 passes |
| `03`, `04` | First and second 8 bytes of the colour settings |

Effects: 1 startup, 2 shutdown, 3 idle, 4 music, 5 charging, 6 riding, 7 turn and brake, 8 spectrum
drawn on the screen, 9 speed warning, 10 error or locked.

### `5C 46 4D` Find My
| Byte 3 | Action |
|---|---|
| `01` | PA7: byte 4 (low 4 bits) short pulses, then one pulse of byte 5 x 20 ticks |
| `02` | PA8 driven low for 100 ticks, then high |

This looks like button and reset lines to a separate tracker module (likely).

## Update entry
1. A `B0` frame with a valid sum arrives. No other byte is checked.
2. `0x08008398` erases `0x0803D000` and writes `0x55AAAA55`.
3. `C0` is queued as the reply.
4. The startup task polls every 100 ticks, sees the request and resets the chip.
5. The bootloader presumably reads the flag and receives the new image. That code is not in this file.
6. On the next normal start, `0x08008374` erases the flag.

This application contains no routine that writes a firmware image, so any image checks are in the bootloader.

## Chip lock
`0x08009714` computes a 16-bit checksum of the chip's unique ID (add each byte, XOR `0x3692`), stores it at
`0x08004304`, reads it back, then zeroes the pointer at `0x08004300`. If the readback differs, it hangs.
Nothing in this application calls it or compares the value later, so the bootloader likely does both.
The checksum is trivial to recompute. A flash dump from one wheel may therefore not start on another chip.

## Across versions
- All 11 display files share the `0x08004000` base, the `B0` command and the same update flag.
- What changed in each version is in [display/changelog.md](changelog.md).
- The version reply was found at the same spot in 1.06-1.08 and 1.10-1.13, and matches each file's version.

## What this says about the controller
- The controller is the SPI master and sends everything the display shows.
- "AuP" and "buP" suggest it reports its own (likely) and the battery update progress here.
- No key or controller-decryption code was found in the display.
- Controller 2.55 passes update messages on to the display from Bluetooth. See [updates.md](../updates.md#display-update).

## Rebuilding
1.13 can be rebuilt from source to the same bytes: see [rebuilding.md](../rebuilding.md). The header at `0x08004300` must stay at its address.

## Not covered
Individual light effects in detail, the audio spectrum maths, PA0-PA2 wiring, and the bootloader.
