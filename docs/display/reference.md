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
All 11 display versions had a reply ready for every message in the probe (run). The receiver looks for `A5 55` at any bit offset, so it tolerates a misaligned start.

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

Commands are `40`, then `C0` and 16 bytes, then `88` plus the brightness (0-7). Each byte holds four dots.

**Which chip.** The chip was not seen. The signals are those of Titan Micro's **TM1629A** (likely): its datasheet [2] gives three wires
(select, clock, data), a bit taken at each rising clock edge, lowest bit first, 16 bytes of memory for 8 rows of 16 outputs, and these
same three commands. The board would then use outputs 1-4 and 9-12 of each row. Other three-wire chips of that maker's family may fit as
well; their datasheets were not opened. It is **not a TM1640**, which an earlier version of this page named: the TM1640 [1] has the same
commands but only two wires and no select, and marks a transfer by moving the data wire while the clock is high. The program never does
that: in the recorded pins the data wire changes only while the clock is low.
The brightness steps, from both datasheets: lit for 1, 2, 4, 10, 11, 12, 13 or 14 sixteenths of the time.

| Light strips | Memory, 80 LEDs x 3 bytes | Output |
|---|---|---|
| First | `0x2000025C` | PB0 (TIM3 channel 3), built by `0x08009688` |
| Second to fourth | `0x2000034C`, `0x2000043C`, `0x2000052C` | PA9-PA11 (TIM1 channels 2-4), built by `0x080095B4` |

Each bit is one pulse, highest bit first: long (66) is 1, short (22) is 0. A bit takes 89 timer counts, 1.39 µs at 64 MHz.
The values are sent round and round without the program's help, about 339 times a second: 200 bits' time of nothing, the 80 x 24 bits,
one more bit's time of nothing, and again. After each round an interrupt lets the program fill in new values (run in the probe,
all 11 versions).

**Which LEDs.** Not known. The scheme is that of the WS2812B [3]: one wire, a long or short pulse for each bit, 24 bits for each LED in
the order green, red, blue, highest bit first, and a pause to show the colours. So the colour order green, red, blue is likely.
The times fit that datasheet (version V5) only in part:

| | Program, at 64 MHz | WS2812B V5 datasheet |
|---|---|---|
| High time of a 0 | 344 ns | 220 to 380 ns |
| High time of a 1 | 1,031 ns | 580 ns to 1 µs |
| Low time after a 1 | 359 ns | 580 ns to 1 µs |
| Pause between rounds | 279.5 µs, plus the low end of the last bit (0.4 or 1.0 µs) | More than 280 µs |

Three of the four are at or outside the limits, so the strips are likely another LED type or an older WS2812B, whose limits were not looked up.
The idle, riding and warning effects do not write the last 4 LEDs of strips 2-4, which keep the start-up colour. Those strips likely have 76 LEDs or fewer.

**The start-up effect has two styles, and the second lights only part of each strip** (1.13, read in the code; run on the
JavaScript simulator with controller 2.55, `sim/engine/test/realdisplay.test.js`):
- Style 1 (`0x08009354`) fades all 80 LEDs of every strip in. The display starts with style 1 for every effect.
- Style 2 (`0x080093F0`) is a wipe. A counter at `0x20000630` goes up by one in each pass, to 180. Strip 2 lights LED
  counter / 5 while the counter is 0 to 80: LEDs 0 to 16. Strip 4 lights LED counter / 3 and LED 64 - counter / 3 while it
  is 0 to 96: LEDs 0 to 64, from both ends to the middle. Strip 1 lights LED (counter - 96) / 3 while it is 96 to 180: LEDs
  0 to 28. Strip 3 is a copy of strip 1. The routines are `0x080094B8` (upwards) and `0x08009508` (downwards). So the wipe
  ends with **29, 17, 29 and 65 LEDs** lit on strips 1 to 4, in the start colour, and the rest dark. In the run it took
  from 1.64 s to 3.35 s after power-on.
- **Controller 2.55 asks for style 2.** Its light-settings message carries ten styles, and a controller chip that is new
  sends `02 02 02 01 02 01 02 01 01 01` ([below](#09-light-settings-byte-2-selects)). With no such message the display keeps
  style 1: that is why `tools/boot_display.py`, whose made-up story has none, lights all 80.
- Style 2 of the shut-down effect (`0x08008F80`; read only, not run) first lights all 80 LEDs of every strip, then
  darkens strips 1 and 3 from LED 23 down, strip 2 from LED 16 down, and strip 4 from LED 32 up to 64 and from 31 down.
- The numbers are the shape of a pattern, not our decoder's doing and not proof of the strips' lengths. They may hint at
  where the strips can be seen on the wheel (likely at most), and the other effects write 76 or 80 LEDs.

The font is at `0x0800ABE6`: 23 signs of 8 bytes, one byte per row, bit 0 on the left. "KS" is at `0x0800ACB2` and "16" at `0x0800ACD2`.

## Microphone and music mode
Version 1.13 with controller 2.55. "Read" is from the decompiled code; "run" is in the JavaScript simulator, both programs from
power-on on their own chips, with a made-up sound on the display chip's converter input
(`sim/engine/microphone.js`, `sim/engine/test/microphone.test.js`). Nothing was tried on a display, and the microphone and its
circuit were not seen.

| What | Value | How known |
|---|---|---|
| Input | Converter 1, input 3 (pin PA3), measured round and round, each reading copied by transfer channel 1 to one word at `0x2000010E`, left-aligned | Run: see [Chip wiring](#chip-wiring) |
| Readings kept | One in every timer 2 interrupt, 9,997 a second: the handler `0x080065DC` shifts the word right by 4 (0 to 4,095) and puts it into the top half of a 32-bit word, 64 of them to a block; two blocks at `0x200025C8` take turns, and a flag at `0x20000118` says one is full | Read |
| Bias | None is taken off. The readings go into the transform as they are, so the steady part lands in band 0, which is kept apart at `0x20000120` and not drawn | Read |
| Transform | 64 points (`0x08004320`), so 32 bands of 156 Hz up to 5 kHz; the size of each by `0x08008DB8` into `0x20002448` | Read |
| Bands shown | 16, from band 1 on (the start band is the byte at `0x20000141`, at most 15; it held 1): 156 Hz to 2,500 Hz | Read; the 1 was seen in the run |
| Gain | Each band is multiplied by 1,000 and divided by a gain at `0x20000124`, which moves by a twentieth at a time between 40 and 1,200: down when 13 or more bands stand below 400, up when 5 or more stand above 900. Each band is smoothed, and its top falls back slowly | Read (`0x08008120`) |
| "Is there sound" | The number of bands above 10, smoothed, at `0x20000128`: above 100 (more than one band on average) music mode starts, below 50 it ends | Read (main task `0x08004BD4`) |
| A slow average of the level | `0x08009934`, into `0x20000160`. What uses it was not traced | Read |

**How music mode is switched on.** Two things are needed (read, and run):
1. Bit 1 of byte 13 of the controller's live-status message. **Controller 2.55 sends it set as it comes from our factory step:** nothing
   was told to it. The phone's command `7D` with a first byte of 0 clears it and with 1 sets it (the controller keeps the value at
   `0x20003260`, handler `0x08010350`); `80` reads it back. Run: after `7D 00` byte 13 went from 2 to 0, and a tone no longer changed anything.
2. Sound. Run, with silence taken as half of the converter's range (made up):

| Sound on the input | What the display did within 2 s |
|---|---|
| Silence | The battery picture; reply byte 9 is 0 |
| A 1 kHz tone, 0.6 % of the range each way or less | The same |
| A 1 kHz tone, 1 % of the range or more | Music mode: bars on the screen, the strips change colours, reply byte 9 is `C8`; the flag at `0x20001A3E` is 1 |
| Tones of 300, 500, 1,000, 1,500, 2,000 and 2,500 Hz, 20 % of the range | The tallest bars stand at columns 0-1, 2, 5-6, 8-9, 11-12 and 15, counted from the left: the band of 156 Hz that holds the pitch, less one |
| Tones of 3,000 and 4,000 Hz | No clear bar: they lie above the 16 bands shown |
| Silence again | Back to the battery picture within 3 s |

So a sound must reach about 1 % of the converter's range to start music mode in this run. What that is in loudness depends on the
microphone and its amplifier, which are not known.

## Chip wiring
What the program asks of its chip. Run in the boot probe (`python -m sim.probe --part display`, [simulator.md](../simulator.md#boot-probe)):
each of the 11 display files was started from power-on and given one message of each kind, 2.25 s in all. The chip is taken to be an
STM32F103 kind, so the names are that chip's [4]; that the program runs on them with only three made-up answers supports this, but the
chip was not seen. All 11 versions use the same 17 parts and set them up with the same values, except where noted.
Checked by `sim/tests/test_display_probe.py`.

| Part | Use | Settings |
|---|---|---|
| Clock (RCC) | 64 MHz from the chip's own 8 MHz oscillator, halved and multiplied by 16. No crystal is switched on | Choice `0x0038840A`, control `0x03000003` |
| Tick (SysTick) | Every 640,000 cycles: 10 ms. Starts tasks | Reload 639,999 |
| Timer 6 | Interrupt 54 every 32,002 cycles: 0.5 ms. Its handler (`0x080065F4` in 1.13) wakes tasks every 5th, 20th and 200th time (read in the code) | Divider 1, top 16,000 |
| Timer 2 | Interrupt 28 every 6,402 cycles: 9,997 a second. Its handler (`0x080065DC`) keeps 64 readings of the microphone at a time (read in the code) | Divider 1, top 3,200 |
| Converter 1 | The microphone, on input 3 (PA3), copied to memory by transfer channel 1, round and round. On the JavaScript machine (1.04 and 1.13, `sim/engine/test/displaychip.test.js`): a reading every 1,512 cycles, 42,328 a second, aligned left (a full level reads `FFF0`), each written over the last in one word of memory | |
| Timer 3 | Strip 1 on PB0 (channel 3). 89 counts a bit. Each match of channel 1 (compare value 0) asks transfer channel 6 for the next compare value | Top 88; requests `0x200` |
| Timer 1 | Strips 2 to 4 on PA9-PA11 (channels 2-4). The same, on transfer channel 2, three values at a time through the burst address | Top 88; requests `0x200`; burst `0x020E` |
| Transfer channel 2 | 6,363 bytes from memory to timer 1, round and round, interrupt 12 after each round | Control `0x1B3` |
| Transfer channel 6 | 2,121 bytes from memory to timer 3, the same, interrupt 16 | Control `0x1B3` |
| SPI 2 | The link to the controller: slave, select on its pin (PB12), clock idle high, data taken on the second edge | Control `0x43`, transfers both ways |
| Transfer channel 4 | 21 bytes from SPI 2 to memory, interrupt 14 when all have come. The handler sets the SPI and both channels up again | Control `0x83` |
| Transfer channel 5 | 21 bytes from memory to SPI 2: the reply. No interrupt | Control `0x91` |
| Port A | PA0-PA2 and PA4-PA6 outputs, PA3 analogue, PA9-PA11 timer outputs, PA15 output. PA7 and PA8 are outputs from 1.12 on | `0x33330333`, `0x3884BBB3` in 1.13 |
| Port B | PB0 timer output, PB1-PB7, PB10 and PB11 outputs, PB12-PB15 for SPI 2 | `0x3333333B`, `0xBBBB3344` |
| Flash | The update flag page. 1.11 and 1.12 also erase `0x0803C000` and `0x0803C800` in this story (their saved colours) | |
| Restart | Asked for after the update request, through the processor's own register | `0x05FA0304` |

Also written once, at the start: the backup registers, the power control, and the pin remap (`0x02000000`: the debug pins PA15, PB3 and
PB4 are freed for the screen).

- With nothing on the wire at all, 1.06 and later keep the screen dark; 1.04 and 1.05 light it 0.4 s after power-on with a
  battery picture (run on the JavaScript machine, 5 s, `sim/engine/test/displaychip.test.js`). With controller 2.55 talking,
  1.06 and later light the first dot at 1.89 s.
- On the JavaScript machine the same settings were found again, with every part of the chip modelled and no made-up answer
  left ([simulator.md](../simulator.md#the-display-on-its-own-chip)).
- No watchdog and no serial line is used in this story (run, all 11).
- Every version answers the version query with its own number, 1.04 to 1.13 (run, all 11). The earlier pattern search had not found it in 1.04, 1.05 and 1.09.
- `tools/boot_display.py` gives the program no timer 2 interrupt, so the microphone readings are never taken there.
- Which transfer channel serves which request is from the chip's manual ([4], table 78), and agrees: the program names the right
  register for each channel.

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

**When the reply goes out.** Run in the JavaScript simulator, with controller 2.55's own program as the master on the wire
and each display program on its own simulated chip (`sim/engine/test/realdisplay.test.js`). Nothing was tried on a display.
- The controller clocks 21 bytes every 20 ms. One transfer in ten carries a message; the others carry zeros.
- **The reply goes out in the second transfer after the message, 40 ms later,** not in the next one. So in all 11 display versions
  for the live-status message, and in 1.06 to 1.13 for the light-settings message; and so with each of the 20 controller versions and display 1.13.
- In the transfers between, the display sends zeros, except bytes 13 and 14: the sum of its last reply stays there
  (`08 00` after a live-status reply, `10 00` after a light-settings reply). Its first transfers after power-on carry the
  pattern `A5 01 02 … 09`, then `06 07 08 09` in bytes 6 to 9.
- **1.04 and 1.05 answer the light-settings message `09` with the default pattern** `00 01 02 … 09`, as they answer `02`.
  From 1.06 on the reply starts with `09`. Controller 2.55 stands ready with no warning either way.
- Controller 2.55 keeps the reply at `0x20007769`, the address its code reads ([controller/reference.md](../controller/reference.md#board-wiring)).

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
| 13, bit 1 | Music spectrum on | Set by controller 2.55 as it comes; the phone's command `7D` changes it: [Microphone and music mode](#microphone-and-music-mode) |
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
| `00` | Bytes 3-12 set the style for effects 1-10, kept from `0x2000061D` on. Controller 2.55 sends them from its saved settings: `02 02 02 01 02 01 02 01 01 01` on a new chip (controller `080188d8`, `08017bc0`, `0801648c`, read; seen on the wire at 1.03 s) |
| `01` | Preview effect (byte 3) in style (byte 4) for 250 passes |
| `03`, `04` | First and second 8 bytes of the colour settings |

Effects: 1 startup, 2 shutdown, 3 idle, 4 music, 5 charging, 6 riding, 7 turn and brake, 8 spectrum
drawn on the screen, 9 speed warning, 10 error or locked.

### `5C 46 4D` Find My
| Byte 3 | Action |
|---|---|
| `01` | PA7: byte 4 (low 4 bits) short pulses, then one pulse of byte 5 x 20 ticks |
| `02` | PA8 driven low for 100 ticks, then high |

This looks like button and reset lines to a separate tracker module (likely). The S16 Pro has no Find My module (the owner's word, 2026-12-27), so on this wheel the two pins
likely lead nowhere; the program sets them up and drives them all the same.

### Voice messages
Byte 7 of a live-status message holds a number. The display sends it on two pins (`08009914`, every 2 ms, calls `08006f24`; 1.13, read):
1. PA1 goes high, and PA0 with it.
2. PA0 is high for number x 2 ms, then low for as long, three times.
3. PA1 goes low.

Run on the JavaScript machine, all 11 versions: number 6 took 72 ms, 11 took 132 ms, with pulses of 12 and 22 ms. A message that comes while a train runs does not
start it again. What is on the other end is not known; that PA1 is an enable is likely. Test: `sim/engine/test/voicechip.test.js` (6, 11 and 24, all 11).

On the controller's side (2.55, `0801648c`, read): a number goes into one message only and is then taken away. After a number for an event of its own, at least six
messages pass before the next such one. A table at `20000604` gives the number for each event; the app can change some of its entries (`08010350`).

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
Individual light effects in detail, the arithmetic inside the transform, PA0-PA2 wiring, and the bootloader.

## Not known
- The LED driver chip's marking, and the type of the strips' LEDs: see [above](#screen-and-light-outputs).
- Whether the chip is an STM32F103 or a compatible one.
- Why the reply waits for the second transfer. The run shows that it does; the code that fills the memory at `0x200000F8`
  (1.13) was not read for it. On a real display the moment also depends on how long its instructions take, which the
  simulator only guesses (two cycles each).
- The strips' real lengths, and where on the wheel each strip is. Style 2 of the start-up effect uses 29, 17, 29 and 65 LEDs: see [above](#screen-and-light-outputs).
- Whether the chip is started together with the controller's, and whether pin PB1 really switches the supply of the screen and the strips.
- The microphone and its amplifier: the level of silence on pin PA3, how loud a sound fills the range, and whether a filter
  keeps pitches above 5 kHz out. The simulator takes silence as half of the range and has no such filter.
- What uses the slow average of the sound level at `0x20000160`, and what the strips do in music mode, effect by effect.

## Source
Our own reading and runs. Chip documents, numbered here; the same in [sources.md](../sources.md#chip-documents) as [57], [58], [59], [31]:
- [1] TM1640 datasheet V1.6, Titan Micro: the two-wire relative, to rule it out.
- [2] TM1629A datasheet V1.1, Titan Micro: the three-wire protocol, memory layout and brightness steps.
- [3] WS2812B datasheet V5, Worldsemi: pulse times, colour order, pause.
- [4] RM0008 Rev 21, STMicroelectronics: register names and the transfer channels.
