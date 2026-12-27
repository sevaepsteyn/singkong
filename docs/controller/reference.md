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
  Other versions differ: [by version](#forced-tilt-back-by-version).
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

### Forced tilt-back by version
| Version | A serious fault forces a tilt-back | Angle | Motor shakes |
|---|---|---|---|
| 2.37 to 2.50 | At any speed | 25°, or 18° above 12 km/h | No |
| 2.51 to 2.54 | Only below 3 km/h | 25°, or 18° above 12 km/h | No |
| 2.55 | Only below 20 km/h | 20°, or 15° above 12 km/h | Yes, at any speed |

- **How it is known:** the speeds were run in the emulator for all 20 versions, with KingSong's own fault check and the electronics at
  85 °C, at 2, 5, 15, 19, 22 and 40 km/h: `tools/fault_tiltback.py`. The angles and the shaking were read. The same four faults ask for it
  in every version (read): above 95 V, below 60 V, electronics at 80 °C and a serious battery fault. A fifth, the hot motor, asks only below 6 km/h,
  and so in 2.51 to 2.54 only below 3.
- **A nearly empty battery, 2.51 to 2.54:** the program asks once, 4 s after the voltage falls below 60 V while riding. If the wheel is above
  3 km/h at that moment nothing comes of it, and it does not ask again until the wheel is restarted, also not after slowing down (run: 58 V at 40 km/h, then at 2 km/h).
  A battery that reports its own low voltage is a separate fault, asked for again and again. The falling [speed limit](#what-lowers-the-speed-limit) also stays.
- **Where:** the request is `0800d990` in 2.55. In 2.50 (`0800d890`) it looks at no speed; in 2.51 (`0800d8c0`) and 2.54 (`0800d980`) it waits for a
  count that `08017e3c` and `08017d04` keep up above 3 km/h; in 2.55 `08017da4` does so above 20.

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
| Charge or output switch does not do as told ([BMS](../bms/reference.md)) | No (run, 2.55 at a standstill) | Yes |
| Cell voltage too high | No | No |
| Battery full | No | No |

- **A hot battery does not tilt the pedals.** It only warns.
- **The whole program does the same.** 2.55 was started on the [simulator](../simulator.md#battery-packs-and-display) with a stand-in pack reporting each
  of the 17 flags in turn, at a standstill: forced tilt-back and warnings came as in the table. All 20 versions go to forced tilt-back for
  "pack voltage low" and only warn for "hot while discharging".
- **Up to 2.49 "cell voltage too high" also warns.** From 2.50 on it does not (run on the simulator, all 20 versions).
- **"Warning"** is a repeated beep or voice message, and error 26 on the display at a standstill. The display and beep code was read,
  except for the number 26, which was run.
- **No answer from a battery** for about half a minute gives the same beeps and error 27 (read, and run: [Riding on one battery](#riding-on-one-battery)).
- The battery's earlier warning level, before a fault, only blinks the battery bar. The exception is one flag whose meaning is not known.
- Hot while charging makes the controller stop charging, with error 25; cell voltage too high does so from 2.53 on, with no error: see [Charging](#charging) (run on the simulator, all 20 versions).

**Low-battery beeps** start 1 km/h below the lowered speed limit.

### Riding on one battery
Run on the [simulator](../simulator.md#the-wheels-two-batteries), all 20 versions, with one battery and its pack missing (`sim/engine/test/packs.test.js`; every version with `KS_VERSIONS=all`). **Not tried on a wheel.**

- **The program lets the wheel start and ride on one battery.** It did so with either line silent, from the start or when the battery was taken out at 13 to 15 km/h.
- **It only warns:** warning 27, "a battery does not answer", error 27 on the display at a standstill and voice message 10. This comes about 34 to 37 s after the pack falls silent; in 2.37 and 2.38 after 21 to 24 s.
  Once there it stays: 100 s after the pack was put back it was still on (run, 2.55).
- **The program stops asking a silent pack** (run, 2.55, `unanswered` in `sim/engine/test/jobs.js`): a question about every 1.6 s for some 24 s, then none. The pack was put back a minute after it fell silent, and in the
  next minute it was not asked once, while the other one was. That is likely why the warning stays. After the wheel was switched off and on it asked the pack again, and was
  answered (run with two real packs of 2.19, `sim/engine/test/supply.test.js`).
- **No tilt-back and no lower speed limit came with it.** The limit was the factory's 20 km/h in these runs.
- **It does not ease the load on the battery that is left.** All of the current goes through that one, its voltage sags twice as much, and the range is half. In a hard ride the
  pack passed its own 40 A limit, which two packs together do not ([bms/overview.md](../bms/overview.md#4-switching-the-output-off)).
- With **both** packs silent, but the battery's power there, 2.55 gives the same single warning (run once by hand).

That a real wheel can run this way is likely for the program, not shown for the wheel: its wiring, plugs and pack behaviour were not looked at. With one battery there is nothing left if that one
switches off.

## Charging
Read in 2.55's charging code at `08015c60` (the decompiler shows it at the end of `0801b728`) and `08015a4c`, and then run:
all 20 versions on the [simulator](../simulator.md#charging) with a made-up charger, our battery model and two stand-in
packs (`sim/engine/test/charging.test.js`). Each line says which. Nothing was tested on a wheel or with a real charger.
The code runs 50 times a second.

**How the program knows a charger is in**
- **Pin PB12, high while a charger is in the port** (read; run, all 20). Not a battery message, not the current, not the voltage.
  A counter (`2000015c`) makes it count as in, or as out, after about 0.8 s (run: 0.84 s both ways).
- The state is one for the whole wheel: `p_BatState` (`20003173`), 1 while charging (read).
- **For the first second after any power-on the program counts a charger as in** (run, all 20: the display is told
  "charging" from 0.4 to 1.2 s). The counter starts at the charging end (read).
- A charger alone wakes the wheel (run, all 20): with the button not pressed the program holds its power pin from 1.4 s,
  keeps the motor off, and tells the display "charging" with screen 0. That the charger gives the board its supply is likely: no
  code for waking was found. Unplugged, the program lets go of its power 1.7 s later (run).
- Plugged in while a rider stands on a switched-on wheel, **the wheel goes on balancing** (run, all 20). The program does not start
  balancing while a charger is in (read, `0800c580`); nothing was found that stops a wheel that already balances (read).
- When a charger is plugged into a wheel that is on and standing still, the program sends both packs command `FF` with data `E0`
  (read, `08013a18`; run: each stand-in pack was sent it twice). The battery program's notes call it a fault reset.
- Voice message 6 when a charger is plugged in, 8 when it is taken out (run, all 20).

**The charger's current**
- Measured on PC0, converter input 10 (read; run). The program takes **17 for each step of 4,096 above the level it found at
  rest**, in units that are likely mA: its limit is 12,000 and the app's text says 12 A. A model current of 5 A read as 4,998 (run).
- The level at rest is measured first, with pin PC1 held high for about 0.8 s (run, all 20). It must lie between 1,082 and
  3,246 steps, or the current is taken as 0 and the current limit is never checked (read).
- **Pin PC1, high, is how the program stops charging** (run, all 20: it goes high at each stop below). What the pin switches
  was not seen; a switch in the charging path is likely. **The program sends the packs no command to stop** (read; `9A` is never sent).

**When the program stops the current**

| What | Limit | After | Shown | How known |
|---|---|---|---|---|
| Too much current | More than 12 A (12,000) | 1 s (50 passes) | Error 23, voice message 10 or 2 beeps every 3 s | Read; run, all 20: 13 A stopped after 1.02 s, 11.5 A never |
| Battery voltage too high | More than 86.00 V | 0.4 s (20 passes) | Error 23, the same sound | Read; run, all 20, at 86.4 V |
| The rider's charge limit | Level above the limit, if the limit is under 100 % | 0.4 s | Error 24, no sound | Read; run, all 20: limit 80 %, battery 90 % |
| A pack reports "hot while charging" | The pack's flag | 1 s after the flag is seen (read) | Errors 26 and 25, voice message 10 | Run, all 20 |
| A pack reports "cell voltage too high" | The pack's flag, with more than 0.6 A going in | About 5.5 s | **No error.** 2.53 to 2.55 only: up to 2.49 the flag gives error 26 and charging goes on; 2.50 to 2.52 do nothing | Run, all 20 |
| Above 83.50 V for about 90 minutes | 270,500 passes | | No error | Read only |

- After a stop with error 23 the current stays stopped while the charger is in. The display is told error 23, but for about 1 s in every 10 s
  it is told no error (run in 2.55 with 15 A for 40 s; why was not looked into).
- **The controller does not stop charging for a pack's "cold while charging", "charge current" or "pack voltage high":** it shows
  error 26 and the current flows on (run, four versions, 7 s). The pack has its own switch for these: [bms/overview.md](../bms/overview.md#5-charging).
- A second cause of error 25 was read and not run: bit 0 of byte 39 of a pack's status, likely a fault of its charge switch.
- **The charge limit** is a percentage, `20003208`, 100 at first. Bluetooth command `8A` with first data byte 9 and the percentage in
  data bytes 2 and 3 sets it, from 50 to 100, only at a standstill; first data byte 8 reads it (read, `08010a28`; the setting was run).
  Without a level from the packs the program uses the voltage instead: 62.10 V + 0.24 V for each percent, so 81.30 V for 80 % (read, `08015a00`).
- **Starting again** after a stop needs all of this for 2 s (read): under 74.00 V, under 0.6 A, fewer than 8 stops for current, no pack
  flag, and the level under half of the limit. Run in 2.55 with 13 A into a battery at 30 %: after 2 s the program tried again,
  eight times within 0.3 s, and then left the current off. Errors 23 and 24 are cleared when it starts again; the pack flags last until a restart (read).
- **The battery level** told to the display: up to 2.52 worked out from the voltage, (V − 63.50) / 19.00; from 2.53 the higher of the
  two packs' own levels (run, all 20; the formula read in 2.55 at `08017984`).

## Region limit
New in 2.55. When settings load, the controller looks at three characters of the serial number:

| Character | Value |
|---|---|
| 8th | `2` |
| 9th | `6` to `9` |
| 14th | `W` |

If all three match, the speed limit is held to 22 km/h and the speed alarms to 25 km/h. **Check your serial number before
installing 2.55.**

To check a serial number: `python3 tools/check_serial.py SERIAL`. It refuses one with characters that are not plain letters and digits. It gave the same answer as KingSong's own code for all 2,580 serial
numbers tried.

- Characters 8 and 9 are likely the year, which would mean wheels made from 2026 on. What `W` means is not known.
- KingSong's note for 2.55 says only "25km/h limit". It does not mention the serial number.
- While the limit is active, the limit value reported over Bluetooth is raised by 3 km/h, so 22 is likely shown as 25.
- A Bluetooth command turns the limit off, but the check runs again when settings are next loaded.

## Settings
| Setting | After a reset | Allowed |
|---|---|---|
| Speed alarms 1, 2, 3 | 18, 19, 20 km/h | From the app up to 50 or 60: see [The odometer](#the-odometer). The rest of the program would take up to 100 |
| Speed limit | 20 km/h | The same, but see above. 0 turns tilt-back off |
| Motor-load tilt-back | 85% | 30-90% |

- **A settings reset puts the speed limit back to 20 km/h.**
- **New wheels:** alarm and limit settings from the app are capped at 50 km/h until the wheel has gone 5 km: see [The odometer](#the-odometer).
- **Acceleration assist** shifts the target pitch with acceleration, and backs off as tilt-back grows.
- **Field weakening** adds motor current at high drive to reach more speed.
- **Ride-mode strength** rises between 8 and 40 km/h.

### Where the settings are kept
In the chip's own flash, above the program (2.55; run in the simulator through a simulated phone, and read). More, with the
flash before and after each command: [bluetooth-feasibility.md](../bluetooth-feasibility.md#10-what-a-phones-commands-change-and-what-survives).

- **One block of 272 bytes, kept twice:** at `0803C000` and `0803C800`. In memory it is at `200031BC`. `0801881c` writes one
  copy with a sum of the block after it, `080187ac` writes both and reads them back, `080186e8` loads one, `08018e88` chooses
  at power-on, `080188d8` sets the defaults.
- **Places in the block:** alarm speeds and tilt-back speed `4E`, serial number `62`, lock `90`, connection password `92`
  (plain text; `FF FF FF FF` for none), idle time before power-off `A0`, speed password `A6`.
- **More places in the block** (run in all 20 versions: each held what the program answers a phone, before and after a change; `sim/web/test/store.test.js`):
  pedal angle `12`, side angle `14`, ride mode `1E`, Bluetooth music `56`, voice `5C`, language `74`, side lights `76`, light mode `78`,
  headlight flashing `7A` (low four bits), headlight brightness `7B`, four colours `80`, `84`, `88`, `8C`, lift switch `A2`, music
  spectrum `A4`, spectrum mode `AC`, miles `AF`, display styles at a standstill `C0` and riding `C3`. Only from 2.54: pedal strength `46`,
  acceleration assist `48`, tilt-back by motor load `4A`; before it those places hold 0.
- **Marks:** the block starts with `5465` and its last four bytes, at `104`, are `20220430` (read, `08018e88` and `080188d8` in 2.55; run in all 20).
- **Where the working copy is in RAM** (read in each version's defaults; run). The headlight's mode is kept outside the block:

| Versions | Block | Headlight's mode |
|---|---|---|
| 2.37, 2.38, 2.40 | `2000315C` | `20000378` |
| 2.39 | `20003160` | `20000378` |
| 2.41 | `20003164` | `20000378` |
| 2.42 to 2.44 | `20003178` | `2000037C` |
| 2.45 to 2.53, both 2.48 | `20003184` | `20000388` |
| 2.54 | `200031B8` | `200003A8` |
| 2.55 | `200031BC` | `200003AC` |

- **A changed setting is in both copies within a second** (run: `85`, `3F`, `5D`, `41`). It survives a power-off.
- **Factory settings (`66`, `0800d938`)** writes the defaults to the block and erases `0803A000`. Alarms, idle time, lock and
  password go back; the serial number stays (run). **It also puts the odometer to 0** (`08019184`; run).
- **Command `40`** switches the wheel off and writes two bytes at `0803A000` (run): how long this power-on lasted, see [The odometer](#the-odometer).
- **Command `70`** writes `55AAAA55` at `0803D000` when the wheel is stopped (read in `08010350`; run). At the next start the
  program erases it (run, with no bootloader before the program).

### How the program divides RAM
Read from each file's linker table (the one `tools/ram_values.py` uses) and its first word, in all 20 versions: the starting values begin at `20000000`, the part set to 0
follows, and the main stack starts at the end of that and goes down. In 2.55: `A00` bytes of values, `8418` bytes of zeros, stack top `20008E18`, so 35.5 KB in all.
Two seconds after a power-on the main stack had been about 220 bytes deep (run: 2.37, 2.49, 2.55). The simulator's page shows this live: see
[What is in the chips' memory](../simulator.md#what-is-in-the-chips-memory). Tests: `sim/web/test/memory.test.js`.

### The odometer
How far the wheel has gone since it was new. It decides which speeds the program takes from the app. **How it is known:** read in 2.55; run in the
simulator in all 20 versions (`sim/web/test/odometer.test.js`, with `KS_VERSIONS=all` for the 19 older ones). Nothing was tested on a wheel.

- **In memory,** each 4 bytes (KingSong's names in brackets, from the parameter table):

| 2.55 | What | Unit |
|---|---|---|
| `20003124` (`readoutmeter`) | The odometer as it was at power-on | m |
| `20003128` (`kilometer`) | **The odometer now:** the one above plus the trip | m, in spite of its name |
| `2000312C` (`currentmeter`) | Trip since power-on | m |
| `20003130` | Time since power-on | s |
| `20003138` | Time switched on, in all | s |
| `2000313C` | Top speed since power-on | 0.001 km/h |
| `20003160` (`kiloWh`) | Energy, in all | Likely Wh, not checked: watt-seconds divided by 3,600 |

  In every version these lie the same way, starting `98` bytes (hexadecimal) before the block of settings.
- **The trip is counted from the motor's Hall sensors:** 8 mm for each step, in either direction (`080182d0`: steps x 24 / 3,000; run: 500 steps gave 4 m).
- **In flash** it is kept apart from the settings, twice: in the pages `0803E000`/`0803E800` and `0803F000`/`0803F800`. Each page
  starts with a mark (`0000` in use, `EEEE` being filled) and has records of 20 bytes from `004` on; the last one counts. A record: the number 15; the
  metres; the energy; a word that is always 0; a checksum of those 16 bytes (`080161bc`, the kind known as CRC-16/MODBUS). `0800e1c0` writes, `0800bec8`
  loads the first pair, or the second if the first is bad. If both are bad the odometer starts from 0 (`080095e4`; read).
- **When it is saved:** after two seconds almost at a standstill, if the wheel has gone more than 14.4 m since the last save (`080182d0`; run). So if the power is
  lost while riding, the distance since the last stop is lost.
- **Who is told:** the phone, in `A9` (odometer), `B9` (trip, time, top speed) and `F6` (energy, time in all): see
  [app.md](../app.md#wheel-to-phone). The display is not told (read, `0801648c`). A record of the [ride log](#the-external-flash) also has it (`08014a20`).
- **Time in all** is not in those records: each power-on adds one number of 2 bytes, in tens of seconds, at `0803A000` (`0801958c`);
  a full page is folded into the block of settings at `5E`. Run: it came back after a restart, up to 10 s short.

**What it unlocks.** One thing only: the highest speed command `85` takes for the three alarms and for tilt-back (`08019c38`). Nothing else reads the
odometer, but the lock's random number and the two reports above (read, 2.55).

| Versions | Until the odometer is past | Taken up to | After that, up to |
|---|---|---|---|
| 2.37 to 2.45 | 2 km (2,000 m) | 33 km/h | 60 km/h, or 50 |
| 2.46 to 2.51 | 2 km | 40 km/h | 60 km/h, or 50 |
| 2.52, 2.53 | 5 km (5,000 m) | 40 km/h | 60 km/h, or 50 |
| 2.54, 2.55 | 5 km | 50 km/h | 60 km/h, or 50 |

- **60 or 50 hangs on the sixth character of the serial number** (`0800dfcc`): 60 if it is `3` or `4`, else 50. So in 2.54 and 2.55 a wheel with another
  character there gains nothing from distance. With `1` or `2` the program also leaves "Pro" out of its Bluetooth name (`0800a0f8`, 2.54 and 2.55), so `3` or
  `4` is likely an S16 Pro. The simulator's made-up number was `KSSE61...` until 2026-12-27; it is `KSSE63SIMULATED00` in the page now.
- **Each of the four speeds is judged alone.** One that is too high stays as it was, and the others are taken.
- **At exactly 5,000 m the higher speed is still refused; at 5,001 it is taken** (run). The number is looked at only when the command comes: a
  new wheel does not become faster by itself, and a limit once taken stays if the odometer goes back to 0 (run).
- This is not the [region limit](#region-limit) and does not change it.
- **No command sets the odometer.** Only three functions write it (read in 2.55): loading at power-on (`080095e4`), counting and saving (`080182d0`), and putting it to 0
  (`08019184`). The last is called by factory settings (`66`) and at a start with no good record. The diagnostic mode lists its three variables as read-only (the parameter table).
  All settings of the page's panel were sent and it stayed (run). So **a real wheel offers no way to set it to a chosen number over Bluetooth, as far as we
  found**, but anyone who can send `66` can put it to 0. The simulator's page writes the record into the simulated flash instead.

### What the program knows and the page does not show
Everything the program reports or keeps, as far as it was read in 2.55, that the simulator's page neither shows nor lets you change. "Cheap"
means: one more line in `sim/web/store.js` and one in a panel. None of what is in this table is built.

| What | Where it comes from | Cheap to show? |
|---|---|---|
| **Temperatures:** motor electronics, motor, processor, motion sensor | `A9` and `B9` for the first two; `200030F8`, `200030F6`, `200030FA`, `200030FC` | Yes, but our simulated sensors stand still, so the numbers would too |
| **Energy** in all, and used and put back this trip | `F6`; `20003160`, `20003164`, `20003168`, `2000316C` | Yes, once the unit is checked |
| Lowest and highest voltage, highest current and temperatures of this trip | `20003140` to `20003157`, kept for the log | Yes |
| The ride log and the event log, with the state of the wheel at every warning, fall and switch-off | The [external flash](#the-external-flash) | Shown since 2026-12-27: the card of the Architecture panel's **External flash** box |
| Processor load; the program's own reading of the light sensor | `F5` byte 14; `20003102` (`lightad`) | Yes |
| **Each battery pack's** cell voltages, temperatures, current, charge left, name and fault flags | The packs' answers, passed on in `F1` and `F2` (`D0`, `D1`) | Yes, but with our stand-in packs it only repeats our battery model. Worth it when KingSong's battery program runs |
| The charge limit, 50 to 100 % | Settings block `4C`; command `8A` with 9 | Yes, and it can be changed: one more setting |
| A second pair of ride settings, two numbers (`20003254` up to 100, `20003255` up to 50) | Settings block `98`, `99`; command `8A` with `10`, `11` (hexadecimal) | Yes. They bend the acceleration assist (`0801a38c`); what a rider feels was not looked at |
| One on/off value | Settings block `AE`; command `8A` with 4 and 5 (`08019b9c`) | Yes, but what it does was not followed |
| A style number from 0 to 2 for the display | Settings block `7D`; command `1B` with 3 | Yes; what it changes on the screen was not looked at here |
| Styles of the display's other eight effects | Settings block, from `BE` | Yes: the panel has two of the ten |
| Three sets of six numbers for custom ride modes | `92` to `94`, `82` to `84`; settings block `20` to `42` | Reading: yes. Changing them: not without knowing what each does to the balance |
| The balance adjustment `8A` with 6 and 7; the lock; the passwords; the serial number; the ageing test | Settings block `58`, `90`, `92`, `A6`, `62` | Left out of the page on purpose, or not understood |
| The display's version, and its music-mode answer | The display's answers `23` and `01`; `2000311A`, `200031AC` | Yes; the page knows the version from the file already |

The page's Readings panel shows three more since 2026-12-27: see the next section.

### The limit now, the motor drive and the warning bits
What the simulator's [Readings panel](../simulator.md#the-programs-own-readings) shows, and where it is. The addresses are from KingSong's own
table of named values, which every version has; 2.55 is given here.

| What | Address in 2.55 | In the others | On the Bluetooth line |
|---|---|---|---|
| Speed limit in force, 0.001 km/h (`g_winespeed_lv`) | `200001F4` | The same in 2.54, `200001EC` before | `F6` bytes 2-3, in 0.01 km/h. In 2.54 and 2.55 it is 0 above 75.5 km/h, and 3 km/h too high under the [region limit](#region-limit) (2.55, read) |
| 1 while a low battery lowers the limit | `200001DC` | 24 bytes before the limit | `F6` bytes 4-5 |
| Motor drive, 30,000 = full (`VectorVol`) | `200030EC` | 208 bytes before the settings block, 204 in 2.37 and 2.38 | `F5` byte 15, but there 32,000 = 100 % |
| Warnings 1 to 32, a bit each (`allwarnbit`) | `20003180` | 60 bytes before the settings block | One number at a time, plus 200, in `F6` bytes 14-15 |
| Warnings 33 to 36 | `200030F4`, bits 0 to 3 | 8 bytes after the motor drive | The same |

- **Bit n is error number n + 1** of [troubleshooting.md](../troubleshooting.md#error-numbers) (`0801a178`). The same bits are set in all 20 versions, by code that reads the same
  but for its addresses. One exception: 33 is set in 2.37 to 2.49 (`0801b0f8` in 2.49) and never from 2.50 on. What it means was not looked into.
- **The program sends these only after a phone has connected** (`20000503`), and of several warnings only one per message. That is why the
  page reads memory. The run below compares the two.
- **The limit is worked out only while the wheel balances** (`080183c0`, called from `0800c580`). Before that the memory holds an old value.
- **Its top:** 75 km/h in 2.54 and 2.55, 55 in 2.46 to 2.53, 50 before (read). In 2.46 to 2.53 the 55 is applied after
  `g_winespeed_lv`, which goes on showing up to 60 (run with 2.50).
- **The motor-load tilt-back** starts at the load setting in 2.54 and 2.55, at 86 % before: [tilt-back.md](tilt-back.md#what-differs-between-versions). **Warning 18** and its 4 beeps
  come above the load setting or 90 %, whichever is lower; before 2.54 only above 90 % (read).
- **The beeps** of 17, 18, 20 and 22, and the single beep of 5, 6 and 7, are chosen by the same code in all 20 (`0801242c`, read). Those of the other
  warnings were read in 2.55 only.
- **How it is known:** `sim/web/test/dials.test.js`, run with all 20 versions: memory against `F5` and `F6`; about 65 V at the battery lowers the limit along
  the straight line [above](#what-lowers-the-speed-limit); a pack's fault gives 26. `dials-ride.test.js`, 2.55: a hard pull raises the drive, and above a setting of 30 % warning 18 comes.

## Bluetooth commands
Commands are 20-byte messages starting `AA 55`, with the command number at byte 16, counting from 0. They set limits, alarms, pedal strength,
lights, lock and idle-off time. A diagnostic mode can read all named internal values and change about 20, including
balance strength and current limits.
The commands KingSong's app uses, and the messages the controller sends back, are listed in [app.md](../app.md#bluetooth-messages).

### Settings from the app
Controller 2.55, handler `08010350`. "Run" means run in the simulator, where all 26 settings of the page's
[Wheel settings panel](../simulator.md#the-wheel-settings-panel) were set, read back and found in memory (`sim/web/test/settings-program.test.js`).

| Command | Setting | Kept at | Allowed |
|---|---|---|---|
| `8A`, byte 2 = 0 ask, 1 set | Pedal angle front to back, 0.1° | `0x200031CE` | ±10° (`08019bf4`) |
| `8A`, 2 and 3 | Side angle where the motor stops, 0.1° | `0x200031D0` | 40 to 70°, 50° after a reset (`08019c14`) |
| `8A`, `0A` and `0B` | Miles on the display | `0x2000326B` | 0 or 1 |
| `8A`, `0C` and `0D` | Tilt-back by motor load, % | `0x20003206` | 30 to 90 |
| `87`, `9C`; `87`, `65` | Pedal strength; acceleration assist, % | `0x20003202`; `0x20003204` | Up to 100 |
| `59`, `5B` | Four side-light colours | `0x2000323C` | |
| `50` with byte 3 = 3 or 6 | Style of the display's idle or riding effect | `0x2000327A` + effect − 1 | 0 to 9 |
| `3F` | Idle time before switching off, s | `0x2000325C` | 60 to 14,400, or 0 for never |

- **No Bluetooth module is needed.** With nothing on serial line 1 the program goes on asking for the module's name, and takes phone
  commands all the same, also ones sent during that question or right after it. It was so in all 20 versions, 2.37 to 2.55 (run,
  `sim/web/test/store.test.js`; the question is `0800a0f8` in 2.55).
- **Only in 2.54 and 2.55:** pedal strength (`87`, `9C`), acceleration assist (`87`, `65`) and tilt-back by motor load (`8A`, `0C`). The 18 versions
  before them gave no answer to these and changed nothing (run).
- **When they are taken** (read): `8A` only when stopped, `85` and `87` only up to 3 km/h. `89`, the level calibration, needs
  under 1 km/h with little motor current for a moment. `85` must carry the speed password. A command that is refused changes nothing.
- **The app cannot see whether the side lights are on.** The program answers `6D` only when byte 17 is 0. App 1.3.9 sends `14` there, as
  in every message (`lightCirclerOnOffRead`), and gets no answer (run). The check is the same in all 20 versions (read). Switching them, `6C`, works.
- **Light mode (`50` with byte 3 = 0, `0x20003234`) and spectrum mode (`97`, `0x20003268`) are stored and used nowhere else** (read).
- **The headlight's mode and its flashing are not kept** when the wheel is switched off; all other settings in the panel are (run).
- **A change is saved a moment later, and only when stopped.** The command sets a flag (`0x200031A9`), and the program's slow task writes all
  settings to flash when the wheel is stopped (`0x200031AB`, read). At a standstill a change was lost if the power went 0.1 s after it, and
  kept after 0.3 s (run). So a light changed while riding is saved at the next stop.
- **Two colours can be missed by the display.** After `59` the program sends it colours 3 and 4 first, then 1 and 2. A style command that comes
  right behind takes their place in the queue (`0x2000311D`), and colours 3 and 4 are then not sent until the next power-on. Seen in one run; it
  depends on the moment.
- **Level calibration (`89`, run):** the program restarts its chip and the wheel switches off. The next press of the button calibrates and switches off
  about 9 s after the press began. The press after that rides. While the button is still held the program lets go of the power pin (PA12) about 2 s
  into that press and takes it back when the button comes up; the calibration finishes all the same.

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
| | PB12 | Input, pulled down. It is the timer's emergency-stop pin, but that function is off at start | High while a charger is in the port: see [Charging](#charging) |
| Converter 2 | PA3, then PA2 or PA1 | Measured once in every PWM period, started by timer 1's fourth compare output one count before the top of the count. When done, the interrupt runs the Hall code `0800b79c` and the motor code `0800b1a0` (handler `0800863c`) | Likely two of three phase currents. The program rewrites the list as it runs (`0800be40`). With the motor off, 2.48 and later measure PA3 and PA2; earlier versions PA3 and PA1 (full start). Its other list, 16 places of PA0, also runs once a period and is not read: see below |
| Converter 1 | PB1, PB0, PA0, PC5, PC1, PC3, the chip's reference voltage, PC0, the chip's temperature | Measured over and over in this order and copied to `20003350` without the program's help | In this order: battery voltage, driver temperature, battery current, light, PC1 (which the program also drives as an output: see [Charging](#charging)), motor temperature, reference, the charger's current, chip temperature: see [Motor](#motor). PC1 is later made an output (`08016c08`, full start), so its place in the list reads the pin's own level |
| Timer 3 | PC6, PC7, PC8 | Hall-sensor mode: the three inputs are combined and the counter restarts at every change. It counts 72 MHz / 401 | Hall sensors |
| SPI 1 | PA5, PA6, PA7; select on PA4 | Master, 4.5 MHz at first, 18 MHz later | Motion sensor |
| SPI 3 (full start) | PB3, PB4, PB5; select on PD2 | Master, 18 MHz. 21 bytes every 20 ms | The display: see below |
| | Select on PA15 | Command `90`, then command `03` with a 3-byte address and 4 bytes read, every 20 ms at first | The external flash: [its own section](#the-external-flash) |
| Timer 5 (full start) | | 2,000 interrupts a second | The beat for the tasks |
| Timer 4 (full start) | PB9 | PWM, 500 periods a second, off at start | Not known |
| Timer 8 (full start) | PC9 | PWM with a period of 89 processor cycles, about 809,000 a second, with a transfer at every period | Likely the light strips: this is the usual way to drive LEDs that take their data at 800,000 bits a second. Not followed in the code |
| Real-time clock (full start) | | On a 32,768 Hz crystal, counting seconds. A mark `5050` in backup register 1 says it is set (`0800de58`) | |
| Outputs (full start) | PB2, PC1, PC2 | | PC1: high to stop the charger's current (run): see [Charging](#charging). PB2, PC2: not known |
| Serial 1 | PB6 out, PB7 in | 115,200 baud | Bluetooth: its send routine `08009744` is called by the status-message code `0800a0f8` |
| Serial 3 | PB10 out, PB11 in | 9,600 baud, then 115,200 before the first request: see below | One battery pack: send routine `0800979c`, called by the battery code `08014800` |
| Serial 4 | PC10 out, PC11 in | The same as serial 3 | The other pack: send routine `080097fc`, same caller. Which pack is on which line is not known |
| Output | PA12 | High while the program wants to stay on | Likely holds the board's power on: see [Switching on](#switching-on) |
| Output | PB8 | | The beeper (`0801a0f0`, 2.55, read; beeps counted on it in all 20 versions) |
| Output | PB9 | Timer 4, output 4: 500 times a second, in 2,000 steps | The headlight's brightness (`08017818`, 2.55, read; run in all 20 versions): see [the headlight](#the-headlight) |
| Input | PC13 | Pulled down | The power button, high when pressed |
| Input (full start) | PA11 | | The lift switch, at the back of the wheel (the owner's word, 2026-12-27), high when lifted |
| Watchdog | | Restarts the chip if not served for about 4.4 s. Its clock is a rough one: the chip's manual allows 3 to 6 s for this setting | |
| Flash | | Seven 2 KB pages are erased when the chip is new: `0803B000`, `0803B800`, the four from `0803E000` to `0803FFFF` and, later in the start, `0803A000`. An eighth, `0803A800`, is erased when the calibration ends, 6.6 to 8.3 s after the press (run: 2.37, 2.49, 2.55). The program then writes a few half-words (27 in 2.55), follows the chip's rules for flash, and locks flash again | Saved values; the settings themselves are at `0803C000` and `0803C800`: see [Where the settings are kept](#where-the-settings-are-kept). So the chip has at least 256 KB of flash |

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
- **The sensor's upright axis is not part of the angle.** Read in the code of 2.55, not run. The upright reading (`mpu_accz`,
  `acce_z`; 4096 for 1 g) is used in two functions only. The sensor function (`0800e5d0`) averages it during calibration, filters
  it if a flag is set, limits it to ±4096 and keeps it; the pitch's slow correction comes from the forward axis alone, through an
  arcsine table (`08008f84`, which takes one value). The riding-state function (`0800c580`) lets the motor start only while the
  upright reading is above 1024 (0.25 g); below −1024 it sets `20003336` to 500 and the start waits until that is 0 again (where it
  is counted down was not read); its calibration step waits for five readings above 2048. So a push straight up or down, as from a
  bump, does not change the angle the program works out, except through the forward axis when the wheel is tilted. In each of
  the other 19 versions the reading is likewise used by two functions only (`tools/xref.py`); their code was not read. Written
  for the [suspension plan](../suspension-plan.md#what-the-controllers-program-does-with-up-and-down).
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
- **Then both battery lines change to 115,200 baud** (115,385 by the setting), and stay there. Run in the simulator, all 20 versions, on a chip
  that already has its settings: 9,600 from about 0.37 s after power-on, the 60 bytes gone at 0.43 s, the change at about 0.62 s, the first
  request after it at 115,200 (`test/packs.test.js`). Read in 2.55: `080139c0` sets both lines to 9,600 and sends the 60 bytes;
  `08009030`, which runs over and over, waits until both sends have ended (`200002bc`, `200002bd`), then calls `0800fc5c` once, which sets both
  lines to 115,200. This is the speed of the battery program's [serial unit 1](../bms/reference.md#chip-wiring), which also takes the
  controller's frames as they are. So a pack's unit 1 is likely what the controller's lines are joined to. No board was looked at.
- **The Bluetooth line first asks the Bluetooth module for its name** (2.55, read in `0800a0f8`; run with the simulator's
  board, `sim/bluetooth_line.mjs`). `BC 01 00 00 13 00` every 0.8 s, first at 0.8 s on a chip that already has its settings. The
  answer must start `BC`, with `13` as its fifth byte and the name after it. A different name is replaced: `BC 09 00 00 12`
  and `KSN-S16P-`, or with `Pro` after `S16P` unless the byte at `20003223` is `1` or `2`. With the right name it asks twice
  and stops. With no answer it asks ten times, then sends `AT+ULKTE` and a zero byte every 2.4 s, up to 20 times. So the radio
  is a separate module; which one, and what the text is for, is not known. More in
  [bluetooth-feasibility.md](../bluetooth-feasibility.md).
- **Then each pack is asked for its measurements:** `~25014642E00201FD30` and a carriage return, the
  [battery's message format](../bms/reference.md#serial-protocol) with command `42`. Seen on both lines on the simulator's machine,
  with no pack there to answer. The checksum fits the text. In 2.55 the first request leaves 0.48 s after the 60 bytes.
- **With a pack answering, the program goes round four requests:** `42`, `44`, `C1`, `C2`, on each line. Run with the simulator's
  [stand-in pack](../simulator.md#battery-packs-and-display), all 20 versions: each request twice in 8 s up to 2.52, five times from 2.53 on.
  Both lines ask for pack number 1. An answer numbered 2 was not taken (2.55).
- **Converter 2 also measures PA0 sixteen times in every PWM period, and the program never reads the result.** It is
  KingSong's program that does this, not a fault of the simulator: a side effect of two things in the code, with no use.
  Read in the code of 2.55; the set-up seen in the probe in all 20 versions (`sim/tests/test_controller.py`); the run on
  the simulator with motor, packs and display, 2.55 and 2.37 (`sim/engine/test/unread.test.js`), and once for 2.48.
  - *A list 16 places long.* The set-up (`0800b18c`) gives the library routine `08008804` these settings for converter 2:
    on its own (not paired with converter 1), go through the whole list, once, started by the program, and **0 inputs**.
    The routine writes the number less one, cut to eight bits, into the length field, so register `4001282C` becomes
    `0FF00000`: by the chip's manual 16 places ([31] in [sources.md](../sources.md#chip-documents), section 11.12.9; "[31, …]" below is the same manual). The program never chooses the inputs for those places (registers
    `40012830` and `40012834` are not written), so all 16 are input 0, pin PA0. Converter 1 is given 9 inputs by the
    same routine. Whether KingSong meant the 0 is not known.
  - *A write that changes nothing.* In every PWM period timer 1's handler (`0800f018`) calls `0800be90`, which has
    `080087a8` choose the trigger for the current measurement again: it reads converter 2's control register, sets the
    same choice and writes the value back. By the manual a converter that is on starts its first list when "on" is
    written again and no other bit of that register changes [31, 11.3.1, 11.3.4, 11.12.3]. The two other writes in a
    period switch the trigger off (`0800baf0`, after the currents are measured) and on (`0800f018`); they change a bit
    and start nothing. That is the 48,000 writes a second of 2.55, 16,000 of them unchanged.
  - *Nobody reads it.* The program uses converter 2's status, its two control registers, its sample times, the length
    field and the second list with its two results, and never its result register `4001284C`. The first list has no
    interrupt. The transfer channel copies 16-bit results from converter 1 only (`0800bde0`), and the two converters are
    not paired, so converter 2's result is not in the upper half of converter 1's either [31, 11.12.3, 11.12.14].
  - *When.* On the simulator the list starts 32 µs after the trigger for the currents, takes 18.7 µs (16 times 14
    periods of the converter's 12 MHz clock), and is over 9.9 µs before the next trigger in 2.55 and 2.48, 20 µs in
    2.37. In 5 s of riding no trigger came while the list ran. An earlier version of this page said the current
    measurement breaks into the list; that was not so in these rides. The times rest on the simulator's guess of two
    cycles for each instruction.
  - *The count:* 256,000 measurements a second in 2.55 and 192,000 in 2.37. `sim/web/test/worker.test.js` checks it for 2.55.
  - PA0 carries the battery current, which converter 1 measures too. Converter 2 measures it only because its list was left empty.
  - Seen on the way, on the simulator, and not followed: two to four triggers a second start no current measurement.
    Likely the converter's handler ran late and switched the trigger off after the timer's handler had switched it on.
- **The display is on SPI bus 3, selected by PD2.** Every 20 ms the program sends 21 bytes: `A5 55`, 15 bytes, their sum as two
  bytes, low byte first, and two zeros. That is the message the [display's own program](../display/reference.md) expects, found
  there separately. One transfer in ten carries a message, five a second; the others, and the first ones, are all zeros. Run on the simulator's machine, all 20 versions.
- **The light styles the display is told** (2.55, read; seen on the simulator's wire). Ten bytes at `20000620`, one for each of the
  display's [light effects](../display/reference.md#09-light-settings-byte-2-selects), sent in message `09` by `0801648c`. They are loaded from the saved
  settings at `2000327a` (`08017bc0`); a new chip's are 2, 2, 2, 1, 2, 1, 2, 1, 1, 1 (`080188d8`). A phone command changes and
  saves them (in `08010350`, `08019450`; not followed).
- **The display's answer is read in the same transfer** (`080167dc`, 2.55, read in the code and run). The program looks for `A5 55` in the first
  four bytes that come back, at any bit position, then takes 10 bytes and their sum. Answer `23` gives the display's version, kept at `2000311a`.
  Answer `01` with a last byte above 100 (the display's music mode) sets `200031ac` to 200; what that does was not traced.
  Answers `C0` to `C2` and `D0` to `D2` are passed on, likely to the phone. Run with the simulator's
  [stand-in display](../simulator.md#battery-packs-and-display), the answer lay in memory at `20007769`; all 20 versions took it.
- **The external flash shares that bus, selected by PA15.** The program keeps two logs in it: see [The external flash](#the-external-flash).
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
"full start" facts above: the display's messages, the external flash's commands, the battery requests and the sensor's readings.

## The external flash
A separate flash chip on the controller's board, on the display's SPI bus with pin PA15 as its select line. The program keeps two logs there:
a **ride log**, one record for each switch-off, and an **event log**, the state of the wheel at every event. Nothing else.

**How it is known:** read in 2.55 (addresses below are its), then run in the simulator with [a model of such a chip](../simulator.md#the-external-flash)
(`sim/engine/test/extflash.test.js`). All 20 versions have the same three functions, equally long and with the same numbers in them, at other addresses
(compared by script; 2.37, 2.50 and 2.54 were also run once, standing still, and wrote the same ride record; the tests run 2.55). No board was seen and nothing was read from a wheel.

### Which chip it is
**A common SPI NOR flash of 8 MB or more, likely.** The program checks nothing that would name the part.

| Command | What it is for | Function |
|---|---|---|
| `90 00 00 00`, two bytes read | Maker and device number. Kept at `20000566`, and **nothing reads that**: any answer will do | `080122ec` |
| `03` and an address of 3 bytes | Read | 4 bytes: `08012354`; any number: `0801229c` |
| `05` | Status; bit 0 is "busy", the only one looked at | `08012330` |
| `06` | Write enable, before each write and erase | `080123a0` |
| `02` and an address | Write up to 64 bytes, never over the end of a 256-byte page | `080123c0`, `08012414` |
| `D8` and an address | Erase 64 KB | `080121b8` |
| `C7` | Erase everything. The code is there, but nothing found asks for it | `080121f8` |

- **The kind:** these are the commands of Winbond's W25Q family ([170] in [sources.md](../sources.md#chip-documents)), and many makers sell chips that take the same ones.
- **The size:** the highest address written is `600000`, so 4 MB is too small if the logs are to stay apart. 8 MB (64 Mbit) is the smallest
  usual size that fits; an address of 3 bytes reaches 16 MB. Likely 8 MB.

### What is stored where
| Address | What |
|---|---|
| `000000`-`1FFFFF` | Event log: 32,768 places of 64 bytes |
| `200000` | `90 10 45 01`, written only after the event log was cleared. Nothing reads it |
| `400000`-`5FFFFF` | Ride log: 32,768 places of 64 bytes |
| `600000` | The same mark for the ride log |
| The rest | Not used |

No sound, picture, setting, calibration or update is kept there: the functions above are the only ones that select the chip, and only the log code calls them
(read). The display's program has no access to it: the display is a slave on that bus.

- **Finding the end** (`08014ea8`). There is no index. After power-on the program halves its way through the first 1 MB of a log for the first
  place that reads `FF FF FF FF`, then through the second if the first is full. Those are the 4-byte reads every 20 ms: 15 for each log, from 0.39 s to 0.97 s (run).
- **Going round** (`08014f50`). Each log is a ring of two halves. Just before the last place of a half is written, the other half is erased, 16 blocks of 64 KB.
  So a full log always keeps about the newest 16,384 records at least.
- **One step every 20 ms,** in the task that also serves the display. Before each step the program asks the chip whether it is busy.

### The ride log
Built at `08014a20`. **Written when the wheel is switched off,** 1.6 s after the button is let go, before the power goes (run); idle power-off takes the same way (read).
If the power is lost in another way, that ride has no record. Low byte first.

| Bytes | What | Unit |
|---|---|---|
| 0-3 | `90 10 45 01`: the place is in use | |
| 4-7 | Switched off at | Seconds since 1970 by the wheel's clock |
| 8 | `F0` | |
| 9-12 | Switched on at | The same |
| 13, 14 | Battery at the start, at the end | V |
| 15, 16 | Motor electronics at the start, hottest | °C |
| 17 | 0 | |
| 18-19 | Most battery power, either way | Likely W, about 5 % high |
| 20, 21 | Fastest, average over the whole time on | km/h |
| 22 | Most battery current, either way | A |
| 23-26 | Odometer | m |
| 27-28 | Distance of this ride | 0.1 km |
| 29-30 | Energy, net | Likely Wh |
| 32, 33 | Lowest and highest voltage | V |
| 34, 35 | Hottest: motor; the battery packs' average | °C |
| 36-37, 38-39 | Energy taken from the battery, put back | Likely Wh |
| 31, 40-63 | 0 | |

Run: the distance, odometer, top speed, voltages and times agree with the simulated ride.

### The event log
Built at `08014d0c`. The program takes the state every 0.42 s and keeps the last 64 in RAM (`2000617a`): the last 27 seconds.

- **An ordinary event** is put among them, marked with its kind, and goes to the chip when its turn comes, some 27 s later, or at the switch-off.
- **A motor cut-off, a forced tilt-back or a loss of supply** has all 64 written at once, in about 1.5 s: the 27 seconds before it (run for a fall).
- So an ordinary event in the last 27 s before the power is lost is lost too.

| Kind | When | Kind | When |
|---|---|---|---|
| `00` | The state, only written after `E0`, `E1` or `EF` | `0A` | Too much motor load ([18](../troubleshooting.md#error-numbers)), only above 90 % |
| `01` | Switched on | `0B` | Motor electronics too hot (22) |
| `03` | Headlight changed with the button | `0C` | Electronics fault (5, 6) |
| `04` | Started balancing | `0D` | Motion sensor (7) |
| `05` | Motor position sensor (1, 17) | `0E` | Battery warning (26) |
| `06` | Battery almost empty (29) | `0F` | A low battery lowers the speed limit; again every 2 to 16 s |
| `07` | Voltage too high (31) | `E0`, `E1` | Motor cut off, as in a fall; forced tilt-back |
| `08` | Spinning freely (19) | `EF` | Supply under 57.33 V while on; once for each power-on |
| `09` | Too much battery current (20) | `F0` | Switched off |

Numbers in brackets are those on the screen.

| Bytes | What | Unit |
|---|---|---|
| 0-3, 4-7 | The mark; time | As above |
| 8 | Kind | |
| 9, 10, 11, 12 | Power state (`cartstep`), [riding state](#riding) (`motionstep`), `motorstep`, low byte of `200032da` | |
| 13-16 | [Warnings](#the-limit-now-the-motor-drive-and-the-warning-bits) 1 to 32 | A bit each |
| 18-19, 20-21 | Battery voltage, current | 0.01 V; likely 0.01 A |
| 22-23 | Speed | 0.1 km/h |
| 24-25 | Motor drive | 30,000 = full |
| 26-27 | Motor current | Likely about 0.035 A |
| 28-29, 30-31 | Roll, pitch | 0.1° |
| 32 | The roll at which the motor is cut | ° |
| 33, 36 | Charge current; charging state | A |
| 34, 35 | Motor electronics, motor | °C |
| 38 | Hall errors, up to 255 | |
| 46-57 | For `0E` and `EF` (and `F0`, by the code): the kind again, then the packs' fault bits | |
| The rest | 0 | |

The times come from the wheel's own clock. A phone app sets it (`F9 01`); a clock that was never set starts at 2015-01-14 17:42:55 (`0800de58`).

### Read and cleared by a phone
Bluetooth command `F9` (`08010350`), with a sub-command in byte 17 and the check sum of [the battery commands](#commands-passed-on-to-the-battery). Run in 2.55.

| Sub-command | What it does |
|---|---|
| `23` events, `A3` rides | How many there are: bytes 2-3 the oldest one's number, counted back from the newest, 0; then a first and a last number and their two times. Bytes 4-7 of the question can narrow the range. At most 16,376 are offered |
| `61` events, `E1` rides | Send that range, oldest first: answers `F9 8B` and `F9 7B`, each followed by the 64 bytes |
| `60`, `E0` | Stop sending |
| `10` events, `90` rides, with `01 00` and a date | Set the clock and **clear that log**: 2 MB erased, about 5 s |

- **With a [connection password](../app.md#bluetooth-messages) set,** the program drops these until the phone has logged in (read, `08010388`). Without one, any phone that connects can read both logs.
- KingSong's iPhone app sends `F9 23` [at every connection](../bluetooth-feasibility.md#what-kingsongs-iphone-app-writes). It was not seen to ask for the records.

### Without the chip, or with a broken one
**The program does not notice, gives no warning and rides on.**

- **Every byte reads 0** (run; the simulator before 2026-12-27): it takes both logs for full, sends the erase commands for all 64 blocks in the first 4 s after
  power-on, and does the same for half a log again before writing. Nothing is kept, and `F9 23` answers with 16,375, the most there can be.
- **Every byte reads `FF`** (read): it takes the logs for empty, waits for "busy" to end at the first write, and waits for ever. Only the logs stop.

## Switching on
**How it is known:** run on the simulator's [machine](../simulator.md#devices-on-the-board) with a motion sensor, all 20
versions, and read in the code of 2.55. The pins are the chip's; what is wired to them on the board is likely, from how the
program uses them. Nothing was tested on a wheel.

- **The power button is on PC13,** high when pressed (`08009cd4`, the power states, `cartstep`).
- **PA12 likely holds the power on.** With no press the program sets PA12 high about 1.4 s after power-on and lets go about
  0.7 s later. With the button held for the first 1.5 s it sets PA12 high after 0.55 s and keeps it high.
- **Switching off ends with letting go of PA12.** Run in all 20 versions, standing still, with the button held for 3 s: PA12
  goes low 2.5 s after the button is let go. The motor's outputs are off by then and no write to flash is under way.
  In the simulator the chip's power is then left on for 3 s more: the program writes nothing to flash, does not switch the
  motor on and does not raise PA12 again. That fits a pin the power hangs on (`sim/engine/test/power.test.js`).
- **A new chip does not ride at its first power-on.** With blank settings the program calibrates the motion sensor
  (`motionstep` 8, 9, 10), saves the result to flash and lets go of PA12 after about 9 s (10.6 s in 2.48 to 2.53).
  The wheel must stand still and upright for this.
- **The program wants a serial number it knows.** The number must begin with `KSSE6` and a digit from 1 to 9 (tables
  `0801c51a` and `0801c52c`, check `0800dfcc`). Without one, bit 27 of `allwarnbit` is set and the program does not start
  balancing. A phone sets the number with Bluetooth command `61`: `AA 55`, the first 14 characters, `61`, the last 3
  characters, 20 bytes in all (`08010350`). The simulator uses the made-up number `KSSE6100000000001`.
- **The lift switch is on PA11,** high when the wheel is lifted (`0800b57c`). While it is high the program does not start
  balancing; when it goes low the program does. More: [The lift switch and the stand](#the-lift-switch-and-the-stand).
- **With a number and a calibration saved, every version balances** within 2.5 s of a press, upright and standing still:
  `motionstep` 4, no warnings, PA12 high and the three motor outputs switched on. 2.48 to 2.53 take about 3.5 s.
- **To start balancing the program needs** bits 0 and 2 of `200032da`, `200002be` at 1 (set in `0801a178`: serial number
  accepted, not locked, and more that was not followed) and `200003b4` at 0 (not lifted). Read in `0800c580`, 2.55.

## The lift switch and the stand
The owner, who rides an S16 Pro, says that the parked wheel leans back 64° on its stand (2026-12-27; "about 45°" was said before), which is also what
KingSong's manual draws ([160] in [sources.md](../sources.md#the-wheels-look-and-the-riders), measured on the picture); that the switch is at the back of the wheel; that the
lift switch stops the balancing so that it can be put there; and that this works only standing still and upright. **That is
the owner's description, not something we measured on a wheel.** Below is what the program does. **How it is known:** read in 2.55
(`0800b57c`, `0800c580`), and run on the simulator with the wheel moved by hand, all 20 versions, once
(2026-12-26). `sim/engine/test/lift.test.js` repeats the main cases with 2.54 and 2.55.

| Case (all 20 versions alike) | What the program does |
|---|---|
| Switch pressed, standing still | The motor's outputs go off after 0.41 s (41 counts of a task that runs 100 times a second), with 1 beep. State 2, "ready" |
| Pressed for 0.3 s | Nothing |
| Pressed at 5 km/h | **Refused:** it keeps driving, also after the wheel has come to a stop with the switch still held. The switch must be let go and pressed again at a standstill |
| Pressed while tilted: 15°, 30°, 44° back, 20° forward, 30° to the side | The same as upright: off after 0.41 s |
| Let go, upright and still | Drives again after 0.41 s, with 2 beeps, but not sooner than 2 s after it stopped |
| Tilted back slowly, switch not touched | **Still driving at 45° back** (5 s tried). It stops at 48°, forward or back |
| At rest 45° back, 10 s with the switch held, 10 s without | Motor off, power on, no error, no voice message. The beeps are the 2 for letting the switch go |
| Raised from there at 5° a second, switch let go | Drives from 9.9° on, by its own reading |
| Switched on while resting 45° back (2.55) | Stays in state 2 and waits |
| **At rest 64° back, as on the stand** (2.37 to 2.50, 2.54 and 2.55; 2026-12-27) | As at 45°: motor off, power on, 10 s with the switch held and 10 s without; 2 beeps for letting it go; switched on there it waits; raised, it drives |

- **"No speed" is in the code.** When the count passes 40 the speed must be below 0.3 km/h by the program's own reading
  (`VehicleSpeed` under 300). If it is not, a flag (`20000383`) refuses the switch until it has been let go below that speed.
  At a steady 0.6 km/h the program still read 0 and took the press; at 0.8 km/h it read 0.78 and refused. A second
  condition, in `0800c580`, wants the wheel not to have been above 3 km/h just before (`200032e4`).
- **"Upright" is not in the code for the switch,** in any version: no tilt is looked at before the motor is cut. What makes
  it look so is likely the wheel itself: a tilted wheel that balances rolls, and then the speed refuses the switch. Upright
  is needed for **starting**: pitch and roll within 10° and the sensor feeling its weight the right way up (`acce_z` above 1024).
- **Tilted back onto its stand without the lift switch, the motor stops on the way,** at the program's own 48°, and stays off at 64° until the
  wheel is raised to within 10° of level. Up to 48° it keeps driving. By the simulator only, with the wheel moved by hand.
- **After starting tilted, it aims for that tilt first** and moves to level at 5° a second (`p_angleoffset_int`, 200 of 4096
  every 10 ms). Brought upright faster than that by a hand, the simulated motor pushed against the hand for about 2 s, with up to 38 N·m.
- **The display is told of stop mode** while the switch is held, from 2.42 on (byte 8, bit 6; `200031a6`). 2.37 to 2.41 do not
  send it. Rolling faster than 0.2 km/h in stop mode gives 2 beeps again and again (`0801a178`).
- **The setting of the switch** (`7E`): 0 off, 1 the switch, which is the factory value. With a higher value, from 2.42 on, the program
  uses a tap instead: it starts or ends stop mode below 0.1 km/h, and a wheel that lies more than 45° over with its motor off leaves
  stop mode. A wheel on its stand, at 64°, does lie that far over. This mode was read, not run.
- **A first power-on on the stand, 64° back, does not calibrate: it waits** (not calibrated there: 2.37 to 2.50, 2.54, 2.55). The calibration step (`motionstep` 8) waits for readings of
  the sensor's own up-and-down direction above 2048 of 4096, which is less than 60° of tilt. At 60° and 64° the program stayed in that step with the
  power on; raised upright, it calibrated after some 7 s, and rode at the next start (run with a new chip: 2.37, 2.40, 2.50, 2.54, 2.55).
- **Tilted less than 60° it calibrates wrongly.** At 45° and 58° the same five versions took that lean for level, and then balanced there; brought
  upright, they read the lean as a tilt forward and did not start (2.55). The same can be expected of the level calibration from the app. **Calibrate only with the wheel upright.**

Not known: what the wheel does in the moment between the cut and the stand; whether the real switch sits so that lifting
or tilting by the handle presses it; what a real wheel on its stand reads (the owner says 64°).

## Motor
What the program expects of the motor and of the board's sensors. **How it is known:** read in the code of 2.55, and run on
the simulator's machine joined to a [model of a motor](../simulator.md#motor-and-battery), all 20 versions. The model was made to
fit the program, so these are the program's expectations, not measurements of a motor.

**The units of current are likely not the same for the battery and the motor.** The battery's current is taken to be in
units of 0.01 A, as apps show it (from memory of how apps read KingSong wheels; not checked here). The program limits its
drive with its own estimate of the battery's current: drive × phase current / 10,800 (`080120e4`, 2.55). That is the
power going into the motor only if one unit of phase current is about 0.035 A. With 0.01 A the estimate is 3.5 times too
high: on a simulated ride the limiter then held the battery to 23 A and the rider fell at 22 km/h. With 0.035 A the same
limiter holds the battery near its 80 A setting, as it should. Every value below in amperes of phase current, ohms or
newton metres rests on this.

**Hall sensors** (PC6, PC7, PC8, read as one number with PC6 as bit 0; handlers `0800b79c`, `080171f8`)

| Hall state, forward order | 4 | 5 | 1 | 3 | 2 | 6 |
|---|---|---|---|---|---|---|
| The program's angle (table `200006ca`) | −30° | 30° | 90° | 150° | 210° | 270° |

- The angle is kept as 65,520 for a full electrical turn. Allowed changes of state are in the table at `0801c5a1`; another
  change counts in `hall_err`.
- The magnets are a quarter turn (90°) ahead of the program's angle. For a positive drive (`VQ`) the program puts the
  voltage half a turn from its angle. A drive of 32,768 would give each phase the battery's voltage divided by √3.
- Between the Hall changes the program fills the angle in from the speed. On a roller at 10, 30 and 50 km/h every version
  stayed within 15° of the model's rotor and read the speed within 1%.

**Current and voltage sensing**

| Measured | Converter input | Scale the program uses |
|---|---|---|
| Phase on timer 1's output 1, 2, 3 | Converter 2, input 3, 2, 1 (PA3, PA2, PA1) | 16 of the program's units (likely 0.035 A each) for one step of 4,096; the reading falls as the current into the motor rises. Two of the three are measured, chosen by where the voltage points |
| Battery current | Converter 1, input 0 (PA0) | 4.44 units of 0.01 A a step, after the program has measured the zero level at start (`080086a0`, `0800cac0`) |
| Battery voltage | Input 9 (PB1), against the chip's reference on input 17 | With a 1.2 V reference and a 3.3 V supply the top of the range is 155.2 V |
| Driver temperature (`MosTemp`), motor temperature (`MotorTemp`), light (`lightad`), chip temperature (`CpuTemp`) | Inputs 8 (PB0), 13 (PC3), 15 (PC5), 16 | Not worked out. With each input at half range the three temperatures read 44, 44 and −23 |

The names in the last row are KingSong's. What inputs 11 and 10 (PC1, PC0) measure is not known.

**Constants** (set in `08017da4`)

| Name | 2.55 | What follows from it |
|---|---|---|
| Speed formula | `VehicleSpeed` = `HallRSP` × 70,805 / 15,000 | With the next row: 1.439 m for one turn of the wheel |
| `Rpm` | `HallRSP` × 41 / 750 | With the Hall timer's rate: 30 pole pairs. The program's filter cuts off fractions, so `Rpm` reads about 9 low |
| `VqSpeedRateCFG`, at `VqSprate_vpCFG` 81 V | 200 | The voltage the motor generates: flux 0.0166 Wb, so 0.746 N·m for each ampere and about 76 km/h in the air at 84 V. This does not depend on the unit of current |
| `VqIqRateCFG`, at `VqIqrate_vpCFG` 81 V | 112 | Winding resistance 0.046 Ω |
| `IbusRateCFG` | 108 (92 in 2.37) | |
| `PhcurrLimit_set` | 13,000 (10,000 in 2.37) | About 455 A in a phase, which would be about 340 N·m. Other limits come first; the largest torque seen on a simulated ride was not looked for |
| `BuscurLimit_set` | 8,000 (9,000 in 2.37) | 80 A from the battery |

- **These are the program's figures, not a motor's.** The turn of 1.439 m is longer than a 16-inch tyre's nominal size
  suggests; no tyre was measured. The motor's inductance is not in the program in a form we found.
- **An earlier version of this section took all currents to be in units of 0.01 A** and gave 0.160 Ω and 130 A. That was
  wrong, for the reason above.
- **On a roller the program pushes against it,** because the balance code feeds the wheel's speed back. At 30 and 50 km/h
  the simulated battery gave 81 to 91 A, at the program's 80 A limit, and its voltage fell to about 73 V.
- **A lifted wheel that is switched on and tilted runs up to its top speed and stays there,** even when held level again:
  about 76 km/h in the model at 84 V, with warning bit 17 (`0x20000`) set. The balance code feeds the wheel's speed back
  into the drive. Run on the simulator, all 20 versions, with the lift switch not pressed. This is the model's motor and a
  made-up flywheel, so the speed is only as good as the constants above.
- **The free-spin stop did not come in the simulation.** The [fault table](#faults-and-warnings) says the motor stops after
  about 3 s above 46 km/h with a drive above 31,500 and little current. On the simulated lifted wheel the drive settled at
  about 31,340 and the motor ran on for the 7.5 s tried (2.55). How far the drive goes depends on the motor's inductance,
  which is made up, so this neither confirms nor contradicts the table.

## What simulated rides showed
KingSong's programs were run from power-on on the simulator's machine, joined to models of the motor, the battery, the
wheel and a rider: see [simulator.md](../simulator.md#wheel-and-rider). All 20 versions unless said. The rider and several
motor values are made up, so the numbers are examples and the pattern is the finding. Nothing was tested on a wheel.

- **Every version balances the model rider,** speeds up when the rider leans forward and slows when the rider leans back.
- **The pedals give a little under load, and more in newer versions.** With the rider leaning 2° forward for 3 s the
  pedals had tilted forward 0.7° in 2.37 to 2.41, 0.75° in 2.42 to 2.53 and 1.15° in 2.54 and 2.55, at 11 to 12 N·m.
- **While the wheel speeds up, the program's own pitch reads low,** by about half a degree at 1 km/h a second (`pintch`
  against the model's pitch). Speeding up looks to the motion sensor like leaning back.
- **Speed tilt-back starts at 24 km/h with the 20 km/h limit of a new wheel,** as [tilt-back.md](tilt-back.md) says. In
  2.54 and 2.55 the program's own tilt-back angle (`agoffset_splmt`) stayed at 0 until its speed reading reached 24 km/h,
  and above 30 km/h grew by 1.54° a second. In the other versions, which do not name that angle, the pedals were seen to
  start back between 23 and 29 km/h.
- **A rider who keeps leaning is carried well past the limit.** With a steady 6° lean every version reached 33 to 35 km/h
  before the rising pedals slowed the rider, 13 to 15 km/h over the limit. The model rider is stiff and does nothing about
  the pedals; a person would react sooner or later.
- **The pedals come back slowly.** After that ride the pedals were still tilted back more than 10° with the wheel below
  the limit again (2.55): [the program's own pace](#how-fast-the-tilt-back-goes-away).
- **Switched on tilted, the wheel waits.** At 15° it did not start; turned slowly towards level it started balancing at
  10° (9.5° in 2.54 and 2.55, where the turn was in steps of half a degree).
- **Tipped forward while riding, the motor was cut at 48°,** as the [riding table](#riding) says.
- **Leaned to the side on a roller, the motor was cut at 40° at walking pace (3 km/h) and at 50° at 20 km/h,** the same to
  the left and to the right. The riding table's rule is 40° at low speed rising to a setting of at most 70°; a new wheel's
  setting is then 50°. In 2.55 the cut was also at 50° at 10, 30 and 45 km/h.
- **A wheel that falls over sideways at speed has its motor cut** near 50° of lean. In a steady turn with 15° of lean
  every version kept riding and knew its lean within 2°, although the sensor feels no pull to the side in such a turn.
- **In a crash it can go on driving after the rider is off.** Run in the simulator with 2.55 only, on [a made-up model of a crash](../simulator.md#a-crash); a real one was not looked at. When a
  wheel goes over forwards or backwards at speed and the rider leaves at 45°, its own angle is then 36 to 42°, short of the 48° cut, and the program still balances. In some runs with an earlier form of the model it brought the shell upright and rode on without a rider. In four such
  crashes at 37 to 57 km/h it cut the motor 0.4 to 0.7 s after the rider left, when the wheel was already going over to its side. In a sideways fall at 15 km/h it cut after 0.06 s, at 54° true (48° by its own angle).
- **While the wheel tumbles, the program's angles are wrong.** It adds up the turning about each axis by itself and corrects it slowly while riding, and the sensor's range ends at 500°/s. At a cut in a
  crash at 51 km/h, with an earlier form of the model, it had 47° forward for a true 152°. So the motor can drive a wheel that is upside down. In one run with an earlier form of the model it kept driving for more than 5 s with the wheel lying on its side.
  With the motor cut it had its angle to the side right again to 4° within about a second of lying still. In these runs it did not start the motor again. The display's messages went on, with alarms.
- **Above 95 V the program goes to the forced tilt-back state** (`motionstep` 7); at 94 V it does not.
- **The speed warnings came as the alarm function (`08019d3c`, 2.55) reads.** As a wheel is after a reset, with the voice on, no
  version beeped on a ride past 22 km/h. The one warning was voice message 11 to the display, at 20.2 to 20.6 km/h, the third alarm. With
  the voice turned off from the phone (command `73`), beeps began at the first alarm, 18.1 to 18.2 km/h, in 2.42 to 2.55, and came
  five a second above the third alarm in every version. **In 2.37 to 2.41 the first beep came only at 19.2 km/h;** why was not looked into.
- **The beeper is on pin PB8** (`0801a0f0`, 2.55, read): high for four passes and low for two, for each beep. The beeps above
  were counted on that pin in all 20 versions.
- **The phone's speed command needs the speed password.** Command `85` is dropped unless six bytes of the message equal the
  password in memory (`08019c38`, `20003262`, 2.55, read). On a new chip that is `123456`. With it every version took a 30 km/h
  setting; whether the older versions check it was not tried. Setting it made one beep up to 2.48 and none from 2.49 on, as
  [KingSong's note for 2.49](changelog.md) says.
- **A low battery lowers the limit along the documented line.** With a 30 km/h setting and the battery at 64.8 V, every version's
  working limit (`g_winespeed_lv`) was 27.4 km/h: 25 km/h at 60 V rising to the setting at 70 V. The low-battery beeps began
  at 25.1 to 25.9 km/h, about 1 km/h under the limit as it fell with the voltage. In 2.54 the pedals turned back at 30 km/h,
  against 34 on a full battery.
- **Below 60 V, forced tilt-back comes after 4 s, but not in every version at speed.** The battery was dropped to 58 V on a
  ride. 2.37 to 2.50 went to forced tilt-back 4.15 s later, at 8 km/h. 2.51 to 2.54 only warned, at 13 to 16 km/h: they wait
  for 3 km/h. 2.55 did it again, at 10 km/h. This is what the [table by version](#forced-tilt-back-by-version) says.
- **The region limit works as [described](#region-limit).** With a serial number that fits the rule (`KSSE610260000W001`, made
  up), 2.55 held a 30 km/h setting to 22, gave the voice alarm at 25.1 km/h and turned the pedals back at 26. The 19 other
  versions kept 30 with the same serial number; 2.55 with another serial number kept 30 too.
- **The headlight follows the button and the light sensor.** See [the headlight](#the-headlight).
- **The sensor's axes.** The signs the program accepts for pitch and for lean fit one flat mounting: x backwards, y to
  the right, z up. With it the program's `fus_roll` is positive for a lean to the left. The board was not looked at.

### The headlight
Read in 2.55 and run in the simulator; the timer itself is not modelled, only the value the program gives it.
`test/headlight.test.js` repeats the button part in all 20 versions. Not tested on a wheel.

- **Where:** the brightness is the compare value of timer 4's fourth output, pin PB9, from 0 to 2,000 (`08017818`). The
  mode is at `200003ac`: `12` on, `13` off, `14` automatic. After a reset it is automatic.
- **Short presses of the power button** at a standstill, in every version: on (voice message 23), half brightness (23),
  off (24), on again. So voice message 23 is "light on" and 24 "light off". The presses did not bring the automatic mode back.
- **Automatic mode** (2.55, run): the light sensor on converter input 15 is smoothed (`08017ab8`). Below 1,100 of 4,096 it
  is dark and the light comes on; at 1,301 or more it goes out. In the dark the light was at 5 % at a standstill and full
  while riding, from 5 km/h at the latest; in daylight it went out during the ride. The code gives 5 % plus 40 % for each
  km/h, so full from about 2.4 km/h (read). What voltage the real sensor gives in daylight is not known.
- **Brightness setting** (`20003237`): the value is scaled by (setting + 50) / 150. After a reset the light was at a third
  in 2.37 to 2.39 and full from 2.40, as the [changelog](changelog.md) says.
- **Not looked into:** the blinking branch (`20003236`, `2000037d`), the second output value (`200003c0`), the phone's
  commands `53` and `54`, and the "find me" blink (`2000319b`).

## How fast the tilt-back goes away
Asked because on simulated rides the pedals stayed tilted long after a stop. It is the program's own doing. The function is
`080183c0` in 2.55, `0801830c` in 2.54, `08018354` in 2.50 and `08018e90` in 2.37; the Motion task runs it 100 times a second while riding.

- **How it moves** (read in those four; run in all 20). Each time it works out the wanted tilt from the speed at that moment, and
  moves the tilt (`agoffset_splmt`) one step towards it. The step comes from a table (`2000022c` in 2.55: 21, 42, 63, 105, 147, with
  4096 = 1°) by how far there is to go. **On the way back the step is divided by 3:**

| Still to go | Tilting back | Coming level | Coming level with the wheel rolling backwards |
|---|---|---|---|
| 0 to 2° | 0.51° a second | 0.17 | 0.51 |
| 2 to 4° | 1.03 | 0.34 | 1.03 |
| 4 to 8° | 1.54 | 0.51 | 1.54 |
| 8 to 14° | 2.56, or 1.54 above 30 km/h | 0.85 | 2.56 |
| over 14° | 3.59, or 1.54 above 30 km/h | 1.20 | 3.59 |

- **Coming level depends only on what is left to go.** There is no margin, no wait and no speed in it: 20 km/h and a standstill
  gave the same (run). It begins as soon as the wanted tilt is less than the present one, which is up to 7 km/h above the limit. From 16°
  to level takes 33.8 s, from 8° 25 s, from 4° 17 s, from 2° 11 s.
- **Rolling backwards, even at 0.001 km/h on the program's own reading, it is three times as fast** (11.3 s from 16°): the sign of the
  speed picks the branch, and tilt left from riding forwards then counts as being on the way in (read; run in all 20).
- **What shares it:** the tilt for motor load, and a limit lowered by a low battery, a cold battery or a Hall fault, all go through the same
  wanted angle and the same steps. **What does not** (read, 2.55): the start-up tilt goes to level by 200 a step, 4.9° a second, and the forced
  tilt-back (`motionstep` 7) moves 100 a step, 2.4° a second, and never comes back; both are in `0800c580`. Acceleration assist
  (`agoffset_acc`) has its own step, `assist_rate`, kept between 10 and 300: 0.24 to 7.3° a second.
- **On a simulated ride** (2.55, the page's worker and its default rider, by hand): tilted to 15° at 36 km/h, then braked at 2.4 km/h a second.
  `agoffset_splmt` fell at the table's rates throughout. It was 7.0° at 3 km/h and 5.5° when the program first read a standstill, and took
  another 21 s to reach 0. The program's speed was right, 0 at rest, and its pitch followed its own target. So the slow return is not a fault of the simulator.
- **The pedals go past level, and that is the program's too.** Below 2 km/h the program takes slow turning for the gyroscope's
  drift (`0800c580`: any rate under 7.6° a second, averaged over 5,000 steps, 50 s). Pedals coming level turn slowly. On that ride it
  had learnt 0.16° a second of drift that was not there. The slow correction from the accelerometer (8.2 s) can only hold that off with a steady error, 0.16 × 8.2 =
  1.3°: the program read 0.03° while the model's pedals were 1.26° forward. This faded over a minute or so. It also made
  the real pedals come level somewhat faster than the table, crossing level 16 s after the stop. Noise of 0.1° a second on the sensor changed nothing.
  The averaging is also in 2.37, 2.50 and 2.54 (read); the effect was seen with 2.55 only.
- **To repeat it:** `tools/emulate_tiltback.py` (the return, all versions with `KS_VERSIONS=all`), `node --test sim/engine/test/drift.test.js`.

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
- Parts of the battery messages were only skimmed.
- Charging: what pins PC1 and PB12 are wired to; the real scale and rest level of the charge-current sensor on PC0; whether the charger powers the board; what sets error 33, which the charging code only clears; whether anything stops a balancing wheel when a charger is plugged in (none found).
- What the light mode and spectrum mode from the app were meant to do, and whether a newer app asks for the side lights in the form that is answered.
- How the controller accepts its own updates: that is in the bootloader, which has not been seen.
- What the controller does with the display's music-mode answer (`200031ac`).
- The [external flash](#the-external-flash): its marking, maker and size, as no board was seen. Whether KingSong's apps read the logs out or send them anywhere: the iPhone app asked only how many events there are. What the bytes `28`-`38` of an event record mean one by one.
- How long a real wheel's pedals take to come level after a tilt-back, whether they go past level as in the simulation, and why KingSong made the return
  three times slower. Whether the faster return when rolling backwards is meant.
- What PB9's 500 Hz output drives, and whether timer 8 drives the light strips.
- Whether a real chip starts converter 2's list of 16 as the manual says: no chip was measured. Whether KingSong meant
  the list. Whether it disturbs the battery-current reading: converter 1 measures PA0 too, at times that overlap, and for
  converters working as a pair the manual warns against that [31, 11.9.1]. Here they are not a pair.
- Whether a wheel's board keeps the real-time clock running with the power off. The times in the logs depend on it.
- What the numbers in the page `0803B000` mean. Nine of 2 bytes, each followed by its key, `5501` to `5509`, are written at one moment, 6.7 s into a new wheel's first power-on, as its sensor calibration ends (run: 2.55; 2.37 and 2.49 write the same number of them). So they are likely what it measured of the motion sensor. What `0803A800` is for. `0803B000` and the [odometer's pages](#the-odometer) start with a mark `EEEE` or `0000` (`0800a5a4`), likely ST's way of keeping values in flash.
- Whether a real S16 Pro's serial number has a `3` or `4` as its sixth character. Whether the 8 mm for each step of the Hall sensors is right for a real tyre. The unit of the energy.
- What reads the flag `20000502` that command `70` sets, and whether the controller restarts by itself after it.
- What converter 1's inputs on PC1 and PC0 measure, how the temperature inputs are scaled, and what PB12 is for.
- Whether PA12 really holds the power on, and what else `0801a178` checks before the wheel may balance.
- The motor's real resistance, flux and inductance, the tyre's real size, and the real units of current: 0.01 A for the battery and about 0.035 A for a phase are likely.
- Whether the free-spin stop works on a lifted wheel: see [Motor](#motor).
- Why the program's figure for the voltage the motor generates did not follow the battery down on the roller.
- Which battery pack is on which serial line, and how a pack knows its number: the controller asks for pack 1 on both.
- What the 60 bytes at 9,600 baud are for, now that the requests are known to go out at 115,200.
- The crystal's frequency: 8 MHz is assumed.
- Why the tick keeps priority 0, the most urgent. It still had it 2 s after power-on on the simulator's machine, with everything started (2.55).
