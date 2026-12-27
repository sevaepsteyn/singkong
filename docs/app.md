# KingSong's phone app: SoftTuner

What KingSong's Android app sends to the wheel and to KingSong, and how it shows the wheel's faults. This is a first look: only parts of both versions were read.

**How sure is this?** "Read" means read in the app's decompiled code. "Run" means KingSong's controller firmware 2.55 was run in an emulator. The app itself was
not run, and nothing was tested on a wheel.

## Versions
| | 1.3.9 | 1.4.173 |
|---|---|---|
| Written in | Java | Flutter (Dart), compiled to machine code |
| Readable after decompiling | Yes, with the original names | Only as machine code (`libapp.so`) with its texts; names are scrambled |
| Server | `http://47.106.14.253/index.php/api/`, not encrypted | `https://www.kingsong.site/index.php/api/` |
| Source | [2] | [15] |

KingSong's app is not in this repository; only its hashes are, in [manifest.csv](../app/manifest.csv). [tools.md](tools.md#kingsongs-app) shows how to decompile it.
Everything below is about 1.3.9 unless it says otherwise.

**Do not log in with 1.3.9.** It sends your account name and password over an unencrypted connection (read).

## Error texts and error numbers
The controller sends the app an error number: the wheel's own number plus 200. **The app does not contain the explanations.** It gets them from a list on KingSong's server
(`equipment/troublecode`), with a Chinese and an English text for each number. That list needs a login, so we have not used it. Both versions ask for it.

The controller also reports some faults in separate fields, and the app does have texts for these. We triggered each fault in the emulated controller and decoded the message with the
app's own rules (run, [app_texts.py](../tools/app_texts.py)):

| Error | Text in the app | Matches our reading of the error? |
|---|---|---|
| 1, 17 | "Motor Hall error" (电机霍尔出错) | Yes |
| 5, 6 | "Control board phase line output short circuit" (主板相线输出短路) | Yes for 6. For 5 we read faulty current sensors at power-on; the app shows the same text for both |
| 7 | "Gyroscope error" (陀螺仪出错) | Yes. Only the flag was set |
| 21 | "High motor temperature, please takea rest" (电机温度过高，休息会吧！) | Yes |

The other errors have no text of their own in the app.

The app also shows battery warnings. These depend on the voltage, not on an error number, and appear **before** the controller gives error 29 (60 V) or error 31 (95 V):

| Text in the app | When 2.55 shows it (run) |
|---|---|
| "Low battery, please charge" (低电量，请充电) | Below 62 V |
| "Over voltage, pls remove the charger" (电压过高，请移除充电器) | Above 86.5 V, below 0.5 km/h |
| "Over voltage, please don't down the slope for long time" (电压过高，请不要长时间下坡) | Above 86.5 V, faster than 0.5 km/h, with more than 0.5 A flowing back into the battery |

### Texts an S16 Pro on 2.55 never triggers
- **Battery faults** (short circuit, over-current and others) and the **pressure sensor** texts. 1.3.9 looks for these in messages `C9`, `D9` and `F4`, and in bytes of `F5`, which 2.55
  either never sends or leaves at 0. So **in 1.3.9, a battery shown as "normal" may not be fine.** 2.55 sends the battery data in `F1` and `F2` in a different layout, which
  [the newer app can read](#battery-faults-in-the-newer-app).
- **A bad serial number** (error 28). 2.55 reports it in `F5`, byte 9, but the app does not read that byte.

## What the app sends to KingSong
Read in 1.3.9, not run. All of it goes over an unencrypted connection.

- **The wheel's Bluetooth address**, every time the app connects to a wheel (`equipment/lockstatus`), unless a user with role 1 is logged in. The answer can lock the wheel: see below.
- **The phone's location, with the wheel's serial number** (`equipment/reportlocation`), once, after the first such answer. This happens even without an account. If the phone does not give
  the app its location, the field is empty.
- **The wheel's serial number, the error number and its text** (`equipment/reporttrouble`), when an error appears on the controller page and the error list has been loaded.
- The app contains code to read the phone's IMEI, but we found nothing that sends it. The field for it (`key`) stays empty.

### KingSong can lock a wheel through the app
The answer to `equipment/lockstatus` contains a state, a serial number and a password. Read in `MainViewModel.getLockState`:

| State | What the app does, without asking the rider |
|---|---|
| 1, 3 | Logs in to the wheel, sets **KingSong's** password on it, locks it and switches it off. With state 1 it also tells the server it is done |
| 2 | Logs in, clears the password and sends the unlock command. Tells the server it is done |
| Other | Nothing |

- Controller 2.55 accepted the password, lock and switch-off commands exactly as the app sends them (run). While moving, it refused to lock or switch off, but still accepted the
  new password. If the wheel already has a password, the app must log in first.
- **1.3.9 can lock a wheel with 2.55 but in practice cannot unlock it.** To unlock, the controller sends a challenge (six digits) and expects a reply calculated from it. 1.3.9 sends a
  reply, but almost always a wrong one (run). So do not lock your wheel with this old app. [The newer app can unlock it](#the-newer-app), with a suitable account.
- **The lock stays on after a restart** (run, 2.55), because it is saved with the settings. "Unlock once" (`47`) lasts only until the wheel is switched off.
- When or why KingSong uses this is not known. It may be meant for stolen wheels.
- The newer app does the same: see [below](#locking-by-kingsong-in-the-newer-app).

## Bluetooth messages
Service `FFE0`, characteristic `FFE1`, for both directions. Each message is 20 bytes: `AA 55`, 14 data bytes, the message number (byte 16), then `14 5A 5A`. Two-byte numbers
are sent low byte first. The battery messages, which have a checksum, end differently: see [controller/reference.md](controller/reference.md#bluetooth-commands).

### Wheel to phone
2.55 sends these over and over once a phone has connected. The bytes are as the app reads them; the controller's side was read in `0800a0f8`.

| Message | Bytes: content |
|---|---|
| `A9` | 2-3 voltage, 4-5 speed, 6-9 total distance in metres (high half first, each half low byte first; see [the odometer](controller/reference.md#the-odometer)), 10-11 current, 12-13 temperature of the motor electronics, 14 ride mode if byte 15 is `E0` |
| `B9` | 2-5 trip distance, the same way, 6-7 time, 8-9 top speed, 10 light, 11 voice, 12 fan, 13 charging (0 no, 1 yes, 2 to 4 the battery warnings above), 14-15 motor temperature |
| `F5` | 6 output short circuit, 7 gyroscope, 8 Hall sensor, 9 serial number (not read by the app), 14 processor load, 15 motor drive in % |
| `F6` | 2-3 current speed limit, 12-13 total riding time, 14-15 **error number + 200** |
| `C9` | 15, bit `10`: motor too hot |
| `F1`, `F2` | Batteries 1 and 2. 1.3.9 expects an older layout. 2.55 sends two longer messages per battery: page `D0` (byte 17) with measurements, 103 bytes, and page `D1` with the status, 71 bytes (`08013c78`) |

The controller adds 0.5 V to the voltage in `A9` and caps the result at 84.5 V. **So the app cannot show a battery voltage above 84.5 V**, except through the warnings above
(read; run in the simulator with 2.55: inputs of 83.0, 84.1, 85.8 and 88.1 V were sent as 83.5, 84.5, 84.5 and 84.5 V). An earlier version of this page said 84 V.

### Phone to wheel
"No" means that 2.55 ignores the command (read, `08010350`).

| Command | What the app uses it for | Does 2.55 act on it? |
|---|---|---|
| `3F` | Read or set the idle time before power-off | Yes |
| `40` | Switch the wheel off | Yes, only when stopped |
| `41`, `42`, `44`, `45` | Set the connection password, clear it, log in with it; ask whether one is set | Yes |
| `47`; `5D`, `5E` | Unlock once; lock on or off, read the lock | Lock: yes. Unlock: needs a reply that 1.3.9 calculates wrongly |
| `50`, `51`; `59`, `5B` | Side light pattern; its four colours | Colours: yes. The app's pattern is stored and has no effect ([controller](controller/reference.md#settings-from-the-app)) |
| `53`, `54`; `6C`, `6D` | Headlight flashing; ring light | Yes, but `6D`, the app's question whether the ring light is on, [gets no answer](controller/reference.md#settings-from-the-app) |
| `56`, `57` | Bluetooth music on or off, read | Yes |
| `61`, `63` | Set and read the serial number | Yes |
| `66` | Factory settings | Yes. It also puts the odometer to 0 (run) |
| `69`, `6A`; `73` | Voice language; voice and light on or off | Yes |
| `70` | Start a controller update | Yes, only when stopped |
| `7D`, `80`; `96`, `97` | Music light on or off; its pattern | On or off: yes. `7D` run in the simulator: it sets and clears the music bit of the display's message ([display/reference.md](display/reference.md#microphone-and-music-mode)). The pattern is stored and has no effect |
| `7E`, `81` | Lift switch on or off, read | Yes |
| `82` to `84`; `92` to `94` | Set and read the ride mode settings | Set: only when slow. Read: yes |
| `85`, `98`; `87` | Speed alarms and tilt-back; ride mode | Set: only below about 3 km/h. Read: yes |
| `88` | Beep | Yes. With voice on, it plays voice message 3 |
| `89`; `8A` | Level calibration; balance angles | Yes. Calibration only when nearly stopped; the controller then restarts |
| `8A` with first data byte 9 (8 to read) | The charge limit, 50 to 100 %, in data bytes 2 and 3 | Yes, at a standstill: set to 80 % in the simulator, all 20 versions then stopped charging a battery at 90 % with error 24 ([controller](controller/reference.md#charging)) |
| `95` | Volume up, volume down, next and previous track | Yes: voice messages 17, 18, 19 and 20 |
| `99`, `9A` | Read and set the speed password | Handled, not studied. Command `85` must carry this password; on a new chip it is `123456` ([controller](controller/reference.md#what-simulated-rides-showed)) |
| `9B` | Ask for the model. Starts the messages above | Yes |
| `74` to `79` | Read, clear and switch off the batteries | Handled differently: see [controller/reference.md](controller/reference.md#commands-passed-on-to-the-battery) |
| `48`, `4A`, `60`, `65`, `7B`, `8B` | Older or scooter settings | No |
| `7A` | 1.3.9: clear battery 1's cycle count | Not as the app means it: in 2.55 `7A` is the battery update, and needs a checksum ([updates.md](updates.md#battery-update)) |

`95` can do more than the app uses: with byte 2 = 1 it plays the voice message given in byte 3, and it can make a different message play in place of one.

### Updates
1.3.9 sends a controller file with YMODEM, always named `pwm.bin` (read, `BleFirmwareUtil`). See [updates.md](updates.md).

## The newer app
1.4.173 is compiled to machine code. One function (`9a0388` in `libapp.so`) wraps every command in `AA 55` ... `14 5A 5A`, so its commands can be listed without decompiling the app
([app_commands.py](../tools/app_commands.py), read). A few other functions build messages themselves and are missing from this list.

- **It can unlock a wheel with controller 2.55.** The controller sends a challenge when asked with `5E` and expects a six-digit reply calculated from it, in `5D` and `47`. The app
  calculates this reply correctly. We copied the app's calculation and tried it on the emulated controller with 200 challenges: it unlocked the wheel every time, and wrong
  replies never did (run). The app itself was not run.
- **Only some accounts can unlock.** The lock menu sends an unlock command only if the account's role is 1 or 2. Otherwise it says "Unlock function is not supported, please use KingSong App to unlock"
  (read, `716b58`). Locking has no such limit. Which accounts have these roles is not known.
- **It can lock without the alarm voice.** The menu has a second, silent lock (`713598`), which 1.3.9 cannot send.
- **It sends commands that 1.3.9 does not:** `1B`, `1C`, `26`, `71`, `A5`, `E1`, `E2`, `E5`, `E6`, `EB` and `FB`. `E1` to `E6` are for the batteries:
  see [controller/reference.md](controller/reference.md#commands-passed-on-to-the-battery). The others were not studied.
- It uses `8A` and `8B` for many more settings than 1.3.9. Controller 2.55 ignores `8B`.
- It does not send `60`, `61`, `65`, `66` or `67` through `9a0388`.

### Error numbers in the newer app
Read in `9b08e0`, which decodes the wheel's messages.

- The error number comes from `F6`, bytes 14-15, as in 1.3.9. The app looks it up in a list from KingSong's server and shows the result under "Error" (`9c7534`, `ca3ee8`).
  It has no list of its own. It asks for `equipment/troublecode` with a logged-in session (`c5960c`). There is a second list for the batteries, `equipment/bmstroublecode`.
- Of the separate fault fields in `F5`, it uses byte 7 (gyroscope) and byte 8 (Hall sensor). Byte 6 (output short circuit) and byte 9 (serial number) are passed to an empty function, so they are ignored.
- This version does not contain `equipment/reporttrouble`, the request 1.3.9 uses to report errors to KingSong.

### Battery faults in the newer app
**The newer app can show which fault an S16 Pro battery has; 1.3.9 cannot.** The battery's own status passes through the controller to the phone almost unchanged. We set each fault in
battery firmware 2.19, passed it through controller 2.55, and decoded it with the app's rules (run, [app_texts.py](../tools/app_texts.py); the rules are in `9cfaac`, `5988bc` and `596b20`):

| Fault in the battery | Text in the app |
|---|---|
| Cell voltage low; high | "Monomer overdischarge"; **nothing** |
| Whole battery voltage low; high | "Total voltage overdischarge"; "Total voltage overvoltage" |
| Too much current while charging; discharging | "Charge overcurrent"; "Discharge OverCurrent" |
| Battery chip cut-off 1; 2 | "Short Cut"; "Hardware Short Circuit" |
| Hot while charging; discharging | "High temperature charging"; "Discharge high temperature" |
| Cold while charging; discharging | "Low temperature charging"; "Discharge low temperature" |
| Switches hot | "MOS High Temperature" |
| Surroundings hot; cold | "Ambient high temperature"; "Ambient low temperature" |
| Supply voltage out of range | "Working Power Failure" |
| Full | **Nothing** |

- **A cell voltage that is too high never reaches the phone as a fault.** Controller 2.55 clears that flag, and its early warning, before passing the status on
  (read, `0801af94`). So no app can show it. The controller still acts on the flag itself: it stops charging and gives error 25.
- "Monomer" means a single cell; "MOS" means the battery's electronic switches. The app has a page for each battery with "Alarm Status", "Protect State" and "Fault State".
- The app also has texts for early warnings ("Alarm"), from two more bytes of the same message. These were not checked against the battery one by one.
- For errors 26 and 27, this page is the place to look. The app can also open a "Fault" window for the left or right battery: "No Data", "Communication Exception", or that a battery update did not finish (`9da608`).

### Locking by KingSong in the newer app
**The newer app also locks a wheel when KingSong's server tells it to, without asking the rider.** Read in `cc1fc8`, `b5cdcc` and `b5d0b8`, not run.

- After connecting, it sends the wheel's Bluetooth address (`equipment/lockstatus`), unless a user with role 1 is logged in. It then sends the serial number and the phone's location
  (`equipment/reportlocation`), and asks for the lock state again.
- With state 1 or 3 it sends these commands, 0.4 seconds apart: log in, clear the old password, set KingSong's password, ask for the challenge, lock,
  switch off (`b5db20`). These are the same steps as in 1.3.9. **Only afterwards does it tell the rider:** "The vehicle has been locked, please contact the agent or manufacturer".
- With state 2 it clears the password, unlocks, and says "The vehicle has been unlocked" (`b5d270`). Unlike 1.3.9, it can actually unlock controller 2.55.
- It tells the server when it is done (`equipment/lockrecord`: session, serial number, and 1 or 2). After locking, it does this only for state 1.
- **There is a "Remote unlock/lock car" page** (`87cf0c`). It finds a wheel by serial number or Bluetooth address, shows its lock state, the reason and its location, and can ask KingSong's server to lock
  or unlock it (`swap/remoteLock`, `swap/remoteUnLock`). Its states "waiting to lock" and "waiting to unlock" fit the check above: the wheel is locked the next time its rider's app connects.
  These requests need a logged-in session. The page is likely for dealers and KingSong staff; the server decides which accounts get it.

## KingSong's iPhone app
Its code was not read. What it writes to a wheel was seen once, on 2026-12-26, when the owner connected it to this project's
simulated wheel: the list, and what controller 2.55 answers to each write, is in
[bluetooth-feasibility.md](bluetooth-feasibility.md#what-kingsongs-iphone-app-writes). In short: it sets the date and time on
the controller (`F9`, not seen in the Android versions' lists) and on both batteries, sends the batteries' unlock code
`654321` at every connection, and writes an empty command `00` once a second. What it sends to KingSong is not known.

## How the older app is organised
All in `com.kingsong.tune`:

| Place | Content |
|---|---|
| `common/constant/ConstantBle` | Builds the commands |
| `common/ble/BleDataParse` | Decodes the wheel's messages |
| `common/ble/BleDataFactory` | Turns values into the texts on screen |
| `common/ble/service/BleService` | The Bluetooth connection |
| `common/util/BleFirmwareUtil` | Updates |
| `common/net/api/ApiService`, `common/net/RequestClient`, `common/util/ParamUtils` | Requests to KingSong, and how they are signed |
| `deviceinfo`, `set`, `main`, `login`, `deviceupdate` | The screens |

## Not known
- KingSong's own texts for the error numbers. With your own KingSong account, `python3 tools/fetch_error_codes.py --login` may get them. No login has worked yet:
  the server understands the newer app's login request (`staff/staffLogin`), but did not recognise the one account we tried. The name says "staff", so these may be accounts for dealers and
  KingSong staff, not for riders.
- When and why KingSong locks a wheel, who may do it, and which reasons the lock page lists.
- What the newer app shows for 1.3.9's battery warnings (low battery, over-voltage). It has similar texts, but we did not read when it shows them.
- Whether the app really shows the texts as described. It was not run.

## Source
Our own reading of the files. Numbers are those in [sources.md](sources.md): the older app [2], the newer app [15], decompiled with jadx [28] and blutter [29].
