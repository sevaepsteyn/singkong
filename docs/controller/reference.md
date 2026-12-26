# Main controller 2.55: reference

**New here? Read [controller/overview.md](overview.md) first.** It explains the whole controller, with pseudocode.

Version 2.55 (`KS-S16Pt`, uploaded 2026-07-16) is the newest controller file on KingSong's list. The newest under the ordinary name
`KS-S16P` is 2.54. Differences between versions are in [controller/changelog.md](changelog.md).

The file was decompiled (555 functions) and the main ones were read. Only balance, tilt-back, the serial number check,
battery faults, battery commands and the first half second after power-on were run in an emulator. Nothing was tested on a wheel. "Likely" marks inference.

## Main points
- **Speed tilt-back starts 4 km/h above the limit.** See [controller/tilt-back.md](tilt-back.md).
- **2.55 limits some wheels to 22 km/h**, based on the [serial number](#region-limit).
- **At speed, serious faults do not force a tilt-back.** An overheated controller or battery fault only does so below 20 km/h.
- **A low battery lowers the speed limit**, from 70 V down to 25 km/h at 60 V. Turning tilt-back off
  [defeats most of this](changelog.md#254-tilt-back-off).
- **It passes battery and display updates on from Bluetooth** without checking who sent them. See [updates.md](../updates.md).

## Riding
| State (`motionstep`) | Meaning |
|---|---|
| 0-1 | Starting up |
| 2 | Ready. Starts balancing when pitch and roll are both within 10° and speed is under 2 km/h |
| 3 | Engaging, with a soft start |
| 4 | Riding |
| 7 | Forced tilt-back after a serious fault |
| 8-10 | Calibration or upside down (likely) |
| 11 | Locked |

**Falls:** the motor is cut when pitch reaches 48° or roll reaches 70°. Roll can cut it earlier: from 40° at low speed, with the
threshold rising as speed increases.

**Balance** combines the pitch error, how fast pitch is changing, wheel speed and motor current. Tilt-back, pedal adjustment
and acceleration assist all work by shifting the pitch it aims for.

## What lowers the speed limit
| Cause | Effect |
|---|---|
| Setting above 75 km/h | Treated as 75 km/h for tilt-back |
| Battery below 70 V | Falls in a straight line from the rider's setting to 25 km/h at 60 V |
| Cold battery (likely) | 30 km/h at 0 °C, rising to no reduction at 8 °C |
| Motor position (Hall) sensor fault | Drops towards 3 km/h |
| Region limit | 22 km/h |

With a 50 km/h setting, the emulator gives 45 km/h at 68 V, 40 at 66 V, 35 at 64 V and 30 at 62 V.

## Faults and warnings
What a rider sees and hears, with all error numbers: [troubleshooting.md](../troubleshooting.md).

| Condition | Reaction |
|---|---|
| Battery above 95 V | Forced tilt-back |
| Battery below 60 V for about 4 s while riding | Forced tilt-back |
| Motor electronics at 80 °C | Forced tilt-back |
| Serious battery (BMS) fault | Forced tilt-back: see [battery faults](#battery-faults) |
| Motor driven above the load setting, or above 90% | 4 beeps, at any speed (run in the emulator). Above 20 km/h also 3 beeps about every 0.6 s |
| High current | 3 beeps above 55 A, at any speed (run in the emulator). A second alarm, at about 69 A, only sounds above 20 km/h. Current limits also fall if the wheel is stuck under load |
| Hall sensor fault | Alarm and a lower speed limit (above). Below 6 km/h the motor current limits change too |
| Above 46 km/h with very high drive but little current, for about 3 s | Motor stops. Likely detects a lifted, free-spinning wheel |

**Forced tilt-back** goes to 20°, or 15° above 12 km/h. **It does not start above 20 km/h.** It waits until the wheel has been
slower than that for about 0.6 s. The rider still gets the other warnings. New in 2.55, these faults also
[shake the motor](changelog.md#255) at any speed.

### Battery faults
Found by letting BMS 2.19's own code build its status message with one fault set, and running 2.55's own code on it
([battery_link.py](../../tools/battery_link.py)):

| Fault reported by either battery | Tilt-back below 20 km/h, and motor shake at any speed | Warning |
|---|---|---|
| Cell or pack voltage too low | **Yes** | Yes |
| Discharge current too high | **Yes** | Yes |
| Battery chip's own cut-off (two flags) | **Yes** | Yes |
| Pack voltage or charge current too high | No | Yes |
| Any temperature fault | No | Yes |
| Electronics' supply voltage out of range (likely) | No | Yes |
| Cell voltage too high | No | No |
| Battery full | No | No |

- **A hot battery does not tilt the pedals.** It only warns.
- **"Warning"** is a repeated beep or voice message, and error 26 on the display at a standstill. The display and beep code was read,
  except for the number 26, which was run.
- **No answer from a battery** for about half a minute gives the same beeps and error 27 (read). The time assumes 5 polls a second.
- The battery's earlier warning level, before a fault, only blinks the battery bar. The exception is one flag whose meaning is not known.
- Cell voltage too high and hot while charging make the controller stop charging (the flags were run, the charging code read).

**Low-battery beeps** start 1 km/h below the lowered speed limit.

## Region limit
New in 2.55. When settings load, the controller looks at three characters of the serial number:

| Character | Value |
|---|---|
| 8th | `2` |
| 9th | `6` to `9` |
| 14th | `W` |

If all three match, the speed limit is held to 22 km/h and the speed alarms to 25 km/h. **Check your serial number before
installing 2.55.**

To check a serial number: `python3 tools/check_serial.py SERIAL`. It gave the same answer as KingSong's own code for all 2,580 serial
numbers tried.

- Characters 8 and 9 are likely the year, which would mean wheels made from 2026 on. What `W` means is not known.
- KingSong's note for 2.55 says only "25km/h limit". It does not mention the serial number.
- While the limit is active, the limit value reported over Bluetooth is raised by 3 km/h, so 22 is likely shown as 25.
- A Bluetooth command turns the limit off, but the check runs again when settings are next loaded.

## Settings
| Setting | After a reset | Allowed |
|---|---|---|
| Speed alarms 1, 2, 3 | 18, 19, 20 km/h | Up to 100 |
| Speed limit | 20 km/h | Up to 100, but see above. 0 turns tilt-back off |
| Motor-load tilt-back | 85% | 30-90% |

- **A settings reset puts the speed limit back to 20 km/h.**
- **New wheels:** alarm and limit settings from the app are capped at 50 km/h for the first 5 km (likely unit).
- **Acceleration assist** shifts the target pitch with acceleration, and backs off as tilt-back grows.
- **Field weakening** adds motor current at high drive to reach more speed.
- **Ride-mode strength** rises between 8 and 40 km/h.

## Bluetooth commands
Commands are 20-byte messages starting `AA 55`, with the command number at byte 16, counting from 0. They set limits, alarms, pedal strength,
lights, lock and idle-off time. A diagnostic mode can read all named internal values and change about 20, including
balance strength and current limits.
The commands KingSong's app uses, and the messages the controller sends back, are listed in [app.md](../app.md#bluetooth-messages).

### Commands passed on to the battery
All 65,536 combinations of command and sub-command were run through 2.55's own Bluetooth code
([battery_link.py](../../tools/battery_link.py)).

| Bluetooth command (battery 1 / 2) | Battery commands it can send | Only when stopped |
|---|---|---|
| `74` / `75` | `A0`, `A4`, `A8`, `AE`, `AF`, `B5`, `B6`, `D0` to `E7` | Yes |
| `76` / `77` | `A6`, `A7`, `A9`, `AB`, `AC`, `AD`, `BD` | Yes |
| `E3` / `E4` | `32`, `FF` | Yes |
| `E3` / `E4` | `35`, `9E`, `9F`, `A1`, `B1` to `B3`, `B7` to `BC`, `BE`, `BF` | No |
| `E1` / `E2` | `C3` (writes the serial number) | No |
| `E5` / `E6` | `C1` (version) | No |

- **The battery's power-off command, `9B`, cannot be sent this way.** Nor can `9A`, which switches charging.
- **`FF` can.** With argument `50` the battery restarts into update mode. This was followed through both programs in the emulator. Whether
  the output stays on during that restart was not traced.
- **"Stopped" means under 1 km/h with little motor current for a moment.** It does not check whether someone is standing on the wheel.
- All but `C1` need an unlock message first. Its code is fixed and public: `654321` [EUC Planet, in [sources.md](../sources.md)]. It only works when stopped,
  but then lasts until a wrong code is sent or the controller restarts.
- Update messages take another route: see [updates.md](../updates.md#battery-update).

## How the program is organised
ARM Cortex-M3 (likely GD32F30x or STM32F103) at 72 MHz, running several tasks on a small real-time operating system.
The motor code runs from the current-sensor interrupt, ahead of all tasks. The pins and the chip's set-up are under
[Board wiring](#board-wiring).

| Part | Times a second | Job |
|---|---|---|
| Motor control | Every current measurement: 16,000 at 72 MHz (12,000 before 2.42) | Turns the requested drive into motor voltages (field-oriented control) and caps the current |
| Balance | 2,000 | Reads the motion sensor; works out pitch and roll, and the drive that keeps the wheel upright |
| Light strips | 500 | Sends the light patterns |
| Motion | 100 | Start, ride, tilt-back, fall cut-out |
| Main | 50 | Power on/off, charging, warnings |
| Communication | 50, or when data arrives | Bluetooth, battery, display |
| Slow | 20, shared over 4 turns | Lights, battery polling and ride modes, each 5 times a second |

The rates come from the timer setup at `0801ac1c`. Run on the simulator's machine, that timer (timer 5) interrupts exactly 2,000 times a second in all 20 versions.

## Board wiring
What the program sets up when it starts, in all 20 versions. **How it is known:** each program was started from its reset
address in an emulator that logs every hardware register it uses (`sim/probe.py`, the [boot probe](../simulator.md#boot-probe)).
The probe stops part of the way through the start. The rows marked "full start" are from the simulator's
[machine](../simulator.md#chip-parts), where the program starts completely; they were looked at 0.9 to 2 s after power-on.
The register values are what the program wrote. What a value means is from general knowledge of the STM32F103 family. The chip's
manual was opened later, for the parts the simulator models; read every "use" below as likely. No board was looked at.

| Chip part | Pins | Set up as | Use |
|---|---|---|---|
| Clock | | External crystal, multiplied by 9. One bus at half speed | 72 MHz if the crystal is 8 MHz. The serial speeds then come out as exactly 115,200 and 9,600 baud, which supports it |
| Timer 1 | PA8, PA9, PA10 | PWM, counting up and down to 2,250 (3,000 before 2.42): 16,000 periods a second (12,000). The pin settings are locked | The three motor phases |
| | PB13, PB14, PB15 | Plain outputs, low at start, locked. The timer could drive these pins itself, but that is not switched on | Likely the enable inputs of the three motor driver stages |
| | PB12 | Input, pulled down. It is the timer's emergency-stop pin, but that function is off at start | Not known |
| Converter 2 | PA3, then PA2 or PA1 | Measured once in every PWM period, started by timer 1's fourth compare output one count before the top of the count. When done, the interrupt runs the Hall code `0800b79c` and the motor code `0800b1a0` (handler `0800863c`) | Likely two of three phase currents. The program rewrites the list as it runs (`0800be40`). With the motor off, 2.48 and later measure PA3 and PA2; earlier versions PA3 and PA1 (full start) |
| Converter 1 | PB1, PB0, PA0, PC5, PC1, PC3, the chip's reference voltage, PC0, the chip's temperature | Measured over and over in this order and copied to `20003350` without the program's help | Which input is which was not worked out. PC1 is later made an output (`08016c08`, full start), so its place in the list reads the pin's own level |
| Timer 3 | PC6, PC7, PC8 | Hall-sensor mode: the three inputs are combined and the counter restarts at every change. It counts 72 MHz / 401 | Hall sensors |
| SPI 1 | PA5, PA6, PA7; select on PA4 | Master, 4.5 MHz at first, 18 MHz later | Motion sensor |
| SPI 3 (full start) | PB3, PB4, PB5; select on PD2 | Master, 18 MHz. 21 bytes every 20 ms | The display: see below |
| | Select on PA15 | Command `90`, then command `03` with a 3-byte address and 4 bytes read, every 20 ms at first | A memory chip: see below |
| Timer 5 (full start) | | 2,000 interrupts a second | The beat for the tasks |
| Timer 4 (full start) | PB9 | PWM, 500 periods a second, off at start | Not known |
| Timer 8 (full start) | PC9 | PWM with a period of 89 processor cycles, about 809,000 a second, with a transfer at every period | Likely the light strips: this is the usual way to drive LEDs that take their data at 800,000 bits a second. Not followed in the code |
| Real-time clock (full start) | | On a 32,768 Hz crystal, counting seconds. A mark `5050` in backup register 1 says it is set (`0800de58`) | |
| Outputs (full start) | PB2, PC1, PC2 | | Not known |
| Serial 1 | PB6 out, PB7 in | 115,200 baud | Bluetooth: its send routine `08009744` is called by the status-message code `0800a0f8` |
| Serial 3 | PB10 out, PB11 in | 9,600 baud | One battery pack: send routine `0800979c`, called by the battery code `08014800` |
| Serial 4 | PC10 out, PC11 in | 9,600 baud | The other pack: send routine `080097fc`, same caller. Which pack is on which line is not known |
| Outputs | PA12, PB8 | | Not known |
| Input | PC13 | Pulled down | Not known |
| Watchdog | | Restarts the chip if not served for about 4.4 s. Its clock is a rough one: the chip's manual allows 3 to 6 s for this setting | |
| Flash | | Seven 2 KB pages are erased when the chip is new: `0803B000`, `0803B800`, the four from `0803E000` to `0803FFFF` and, later in the start, `0803A000`. The program then writes a few half-words (27 in 2.55), follows the chip's rules for flash, and locks flash again | Saved settings. So the chip has at least 256 KB of flash |

- **Motion sensor.** The program reads the sensor's ID from register `75`. For ID `47` it sets registers `11`, `4E`, `50` and `4F`; for any other
  ID it sets `6B`, `19`, `1A`, `1C`, `1B` and `38`. It then checks that the ID reads the same again and is not zero (`0800c160`).
  Likely an ICM-42688-P (ID `47`) or a chip of the MPU-6000/6500 kind, set to ±500°/s and ±2 g. The ICM-42688-P's datasheet
  ([39] in [sources.md](../sources.md#chip-documents)) agrees for that chip. For the other kind this is from memory of its
  register list, which was not opened.
- **What the program makes of the sensor's readings.** Run on the simulator's machine with a model of the sensor, all 20
  versions: the pull along each axis is kept as 4096 for 1 g (`mpu_accx`, `mpu_accy`, `mpu_accz`) and the turning rates as 65.5
  for 1°/s, with x and y swapped and one turned round (`mpu_gyrox` is minus the sensor's y). Pitch comes from the sensor's x
  axis and roll from its y axis, each as the angle of that axis above level, 4096 for 1°. With the sensor held still the
  programs read a little low: 9.93° for 10°, 19.76° for 20°, 29.28° for 30° (2.55). Both kinds of sensor give the same
  values. How the sensor is mounted in the wheel is not known, and a real sensor adds noise and offsets.
- **With no motion sensor the program still starts.** It sets the sensor up twice, then keeps reading it anyway,
  and sets one more bit (6) in its warning word `allwarnbit`. Run on the simulator's machine, 2.55. An earlier version of this page
  said the chip restarts every few seconds in this case. That was wrong: the wait seen then was for the slow crystal, next.
- **If the 32,768 Hz crystal does not start, the chip likely restarts about every 5 seconds.** When backup register 1 does not
  hold `5050`, the program switches the crystal on and waits for it up to 250 times 0.1 s (`0800de58`). It does not serve the
  watchdog while it waits, and the watchdog runs out after 4.4 s (3 to 6 s on a chip). Run on the simulator's machine with the
  crystal taken away, 2.55: stopped by the watchdog 4.44 s after the watchdog was started, 4.9 s after power-on. With the
  watchdog held off, the program gave up after 25 s and then started normally, without the real-time clock. With the mark in
  place the program does not wait. Whether the mark survives a power-off depends on the board, which was not looked at.
- **Interrupts on after half a second:** converter (18), timer 1 update (25), the three serial lines (37, 39, 52) and their send
  transfers (12, 14, 59). The system tick comes 100 times a second. After the full start also timer 5 (50), at priority 4, and
  a transfer of the second controller (56), at priority 3, likely timer 8's (2.55).
- **Each battery line sends 60 bytes about 0.6 s after power-on:** three times eleven `FF` then nine `00`, at 9,600 baud, 62 ms in
  all. The 0.6 s is for a new chip, which first spends about 0.2 s erasing its settings pages; that time is an estimate. The same in all 20 versions, on both lines at once. Likely a signal to wake the packs; the battery's code was not
  checked for it. The Bluetooth line sends nothing in the first 0.9 s.
- **Then each pack is asked for its measurements:** `~25014642E00201FD30` and a carriage return, the
  [battery's message format](../bms/reference.md#serial-protocol) with command `42`. Seen on both lines on the simulator's machine,
  with no pack there to answer. The checksum fits the text. In 2.55 the first request leaves 0.48 s after the 60 bytes.
- **The display is on SPI bus 3, selected by PD2.** Every 20 ms the program sends 21 bytes: `A5 55`, 15 bytes, their sum as two
  bytes, low byte first, and two zeros. That is the message the [display's own program](../display/reference.md) expects, found
  there separately. The first messages are all zeros. Run on the simulator's machine, all 20 versions; the display's answer is not modelled.
- **A memory chip shares that bus, selected by PA15.** At start the program sends command `90` and reads two bytes, then every
  20 ms sends command `03` with a 3-byte address and reads 4 bytes. The addresses halve their step each time, starting at
  `07FFC0`, and move up or down with what was read: a search through 1 MB in records of 64 bytes, likely for the end of a log.
  `90` and `03` are the "identity" and "read" commands of common serial flash chips, from memory; no datasheet was opened and
  the code was not read. All 20 versions.
- **When the currents are measured.** Timer 1's fourth output is set to compare at 2,249, one count below the top, and its rising
  edge starts converter 2. With the PWM mode the program chooses, the three phase outputs are low around the top of the count, so
  the currents are measured in the middle of that low time. Each of the two inputs takes 26 periods of the converter's 12 MHz
  clock, so both results are ready 4.3 millionths of a second after the edge. The program first chooses timer 1's update as the
  trigger and then changes to the compare output. At start only the fourth output is switched on; the three phase outputs are off.
- **One measurement in each period, by switching the trigger off and on.** The compare output rises once in each period, but the
  program does not rely on that. The converter's handler switches the trigger off when a measurement is done (`0800baf0`),
  and timer 1's update handler (`0800f018`, calling `0800bb04`) switches it on again. The update handler also rewrites the list of
  inputs every period (`0800be40`); it can alternate between two lists, which was not followed up. This is the pattern of ST's
  own motor-control library, from memory of that library; it was not opened.
- **The update likely comes at the bottom of the count,** half a period away from the measurement. The program forces an update
  before it starts the timer, which loads the timer's repeat counter. If the update came at the top, one count after the trigger,
  the program would switch the trigger on too late and measure only in every second period: the simulator shows that. The chip's
  manual ([31] in [sources.md](../sources.md#chip-documents), section 14.3.3) fits this, but states a rule and not the mechanism.
- **Converter 1 is slow on purpose.** Each of its nine inputs is sampled for the longest time the chip offers, 21 millionths of a
  second for one input, so the whole list is measured about 5,300 times a second.
- **Timer 1's update interrupt** is on as well and comes once in every PWM period, for the job described above.
- **Which interrupt goes first.** The program gives each a priority from 0 (most urgent) to 15, and lets any more urgent one break
  into a handler that is running. Timer 1 update: 0. Converter, serial 3 and serial 4: 1. Serial 1 and its send transfer (14): 2.
  The send transfers of serial 3 and 4 (12, 59): 5. The task switch: 15, so it waits for all of them. The tick and the supervisor
  call hold 0, the value after reset. Read from the interrupt controller's registers after half a second on the
  [machine](../simulator.md#machine); the same in all 20 versions. The converter's handler is the one that runs the motor code.
- **Handlers that exist but were not switched on in the first 4 seconds of the probe:** RTC, timer 5, timer 1 emergency stop, and four more transfers. Timer 5 is switched on later in the start. The real-time clock's interrupt was still off after 2 s.
- **PD2 is used,** so the chip has 64 pins or more.
- **The chip-ID check does not stop the start.** With blank memory at `08008304`, the first-run function stores its sum there and clears
  its own pointer at `08008300`, as the [header](#header) table says. Run in the probe with a chip ID of all zeros.
- **Before 2.42 the PWM count is 3,000.** Nothing else in this table differs between the 20 versions.

The probe leaves a great deal out: see [what is made up](../simulator.md#what-is-made-up). Above all, no interrupt except the tick
is delivered and the slow crystal never reports ready, so the program does not get further than waiting for it.
`tools/verify.py` repeats the probe run for all 20 versions and checks the values in this table. It then starts all 20 on the
simulator's own machine, written separately in JavaScript, which must give the same values. With the timer and the converters
modelled there, it also checks that the current measurement and its interrupt come once in every PWM period, and the
"full start" facts above: the display's messages, the memory chip's commands, the battery requests and the sensor's readings.

## Where to find it in the code
Addresses are for 2.55. Function names are not in the file. In the code, 4096 = 1°, 1000 = 1 km/h, 100 = 1 V and
30,000 = full motor drive. The speed unit was first worked out for the S22 by nstimofeev ([sources.md](../sources.md#firmware-projects)).

| Subject | Address |
|---|---|
| Motor control; bus and phase current limits | `0800b1a0`; `08012bd8` |
| Balance; its control loop | `08012a3c`; `08018bf4` |
| Motion sensor; pitch and roll | `0800c260`; `0800e5d0` |
| Riding states | `0800c580` |
| Speed and motor-load tilt-back | `080183c0` |
| Forced tilt-back speed check | `0800d990` |
| Power and main states; fault checks | `08009cd4`; `0801a754` |
| Speed beeps | `08019d3c` |
| Loading settings, region check; clamping; defaults | `08018e88`; `0801af04`; `080188d8` |
| New-wheel cap | `08019c38` |
| Acceleration assist; ride-mode strength | `0801a38c`; `08018a04` |
| Slow tasks | `08016158`, `08016c78` |
| Bluetooth commands; diagnostic mode; status messages | `08010350`; `0801633c`; `0800a0f8` |
| Battery messages; polling and fault flags; sending | `0801af94`; `08009030`; `08014800` |

## Header
At `08008300`, always at the same place. The names are KingSong's, from the parameter table; the uses marked "likely" are inferred.

| Address | Name | In 2.55 | Use |
|---|---|---|---|
| `08008300` | none | `08019CF5` | First-run function. It writes to `08008304` and `08016bc0` clears this pointer (read in the code, not run) |
| `08008304` | none | Blank | Written by the first-run function, likely the chip-ID sum as in the [display](../display/reference.md#chip-lock) |
| `08008308` | `APPVERSION` | `20211027` (hex) | The same in the display, so not the 2.55 version |
| `08008310` | `RUNOKFLG` | `268479DF` | |
| `08008314` | `APPSIZE` | 0 | Length covered by the checksum. Filled in only in 2.37 |
| `08008318` | `APPCRCCODE` | `12345678` | Checksum. Filled in only in 2.37: see [encryption.md](encryption.md#how-we-know-the-key-is-right) |
| `0800831C` | `APPCRCCHECK` | `268479DF` | |

A changed program should leave these fields as they are (likely safest: 19 of 20 files have no size or checksum).
The starting values of RAM hold 7 pointers into the program: see [rebuilding.md](../rebuilding.md#things-that-would-have-gone-wrong).

## Not known
- Whether the bootloader uses the size and checksum in the header.
- Charging, calibration, lights and parts of the battery messages were only skimmed.
- How the controller accepts its own updates: that is in the bootloader, which has not been seen.
- What the display answers and what the controller does with it. What the memory chip on the display's bus holds.
- What PB9's 500 Hz output drives, and whether timer 8 drives the light strips.
- Whether a wheel's board keeps the real-time clock running with the power off.
- What each input of converter 1 measures, and what PA12, PB8, PB12, PC13 and PD2 are for.
- Which battery pack is on which serial line. Also, both lines start at 9,600 baud, while the battery's
  [changelog](../bms/changelog.md) says packs from 2.88 on talk at 115,200. Whether the controller changes the speed later was not traced.
- The crystal's frequency: 8 MHz is assumed.
- Why the tick keeps priority 0, the most urgent. It still had it 2 s after power-on on the simulator's machine, with everything started (2.55).
