# KingSong's phone app: SoftTuner

What KingSong's Android app says to the wheel and to KingSong, and what it makes of the wheel's faults. This is a first look: the older version was read in
part, the newer one only for the commands it sends.

**How sure is this?** "Read" means read in the app's decompiled code. "Run" means KingSong's controller program 2.55 was run in an emulator. The app itself was
not run, and nothing was tested on a wheel.

## Versions
| | 1.3.9 | 1.4.173 |
|---|---|---|
| Written in | Java | Flutter (Dart), compiled to machine code |
| Readable after decompiling | Yes, with the original names | Only names and texts. The program is in `libapp.so`, as machine code |
| Server | `http://47.106.14.253/index.php/api/`, not encrypted | `https://www.kingsong.site/index.php/api/` |
| Source | [2] | [15] |

KingSong's app is not in this repository, only its hashes, in [manifest.csv](../app/manifest.csv). [tools.md](tools.md#kingsongs-app) shows how to decompile it.
Everything below is about 1.3.9 unless it says otherwise.

**Do not log in with 1.3.9.** It sends the account name and password over a connection that is not encrypted (read).

## Error texts and error numbers
The app gets the error number from the controller: the wheel's own number plus 200. **The explanation is not in the app.** It comes from a list on KingSong's server
(`equipment/troublecode`), which has a Chinese and an English text for each number. That list needs a login, so it is not used here. Both versions name this request.

The controller also reports some faults in separate fields. Their texts are in the app. Each fault was caused in the controller program, and the message for the phone was
then read by the app's rules (run, [app_texts.py](../tools/app_texts.py)):

| Error | Text in the app | Same as our reading? |
|---|---|---|
| 1, 17 | "Motor Hall error" (电机霍尔出错) | Yes |
| 5, 6 | "Control board phase line output short circuit" (主板相线输出短路) | Yes for 6. For 5 we read bad current sensors at the start; the app makes no difference between the two |
| 7 | "Gyroscope error" (陀螺仪出错) | Yes. Only the flag was set |
| 21 | "High motor temperature, please takea rest" (电机温度过高，休息会吧！) | Yes |

The other errors give no text of their own.

The battery line of the app has texts too. These follow the voltage, not an error number, and come **earlier** than errors 29 (60 V) and 31 (95 V):

| Text in the app | When 2.55 asks for it (run) |
|---|---|
| "Low battery, please charge" (低电量，请充电) | Below 62 V |
| "Over voltage, pls remove the charger" (电压过高，请移除充电器) | Above 86.5 V, below 0.5 km/h |
| "Over voltage, please don't down the slope for long time" (电压过高，请不要长时间下坡) | Above 86.5 V, faster, with more than 0.5 A flowing back into the battery |

### Texts an S16 Pro on 2.55 does not cause
- **Battery faults** (short circuit, over-current and others) and the **pressure sensor** texts. 1.3.9 looks for these in messages `C9`, `D9`, `F4` and in bytes of `F5` that 2.55
  leaves at 0 or never sends. So **"normal" for a battery in 1.3.9 does not mean the battery is fine.** Newer controllers send battery values in `F1` and `F2` in another layout.
- **A bad serial number** (error 28): 2.55 reports it in `F5`, byte 9, but the app does not read that byte.

## What the app sends to KingSong
Read in 1.3.9, not run. All of it goes over a connection that is not encrypted.

- **The wheel's Bluetooth address**, each time the app has connected to a wheel (`equipment/lockstatus`), unless a user with role 1 is logged in. The answer can lock the wheel: see below.
- **The position of the phone, with the wheel's serial number** (`equipment/reportlocation`), once after the first such answer. This also happens without an account. If the phone gave the app
  no position, it is empty.
- **The wheel's serial number, the error number and its text** (`equipment/reporttrouble`), when an error appears on the controller page and the list of errors was loaded.
- The app has code to read the phone's IMEI, but nothing was found that puts it in a request. The field for it (`key`) stays empty.

### KingSong can lock a wheel through the app
The answer to `equipment/lockstatus` holds a state, a serial number and a password. Read in `MainViewModel.getLockState`:

| State | What the app does, without asking |
|---|---|
| 1, 3 | Logs in to the wheel, sets **KingSong's** password on it, locks it and switches it off. With 1 it also reports back that it is done |
| 2 | Logs in, clears the password and sends the unlock command. Reports back |
| Other | Nothing |

- Controller 2.55 obeyed the password, lock and switch-off commands when they were given to it as the app sends them (run). While moving, it refused to lock or switch off, but did take
  the password. If the wheel already has a password, the app must log in first.
- **1.3.9 cannot unlock a wheel with 2.55.** The controller locks on this app's command, but unlocks only with an extra code, which this app does not send (run; the code is
  checked in `08015bdc`). So do not lock the wheel with this old app. [The newer app can unlock it](#the-newer-app).
- When or why KingSong uses this is not known. It could be meant for stolen wheels.
- The newer app has the same request, and also names `swap/remoteLock`, `swap/remoteUnLock` and `equipment/lockrecord`. What it does with them was not read.

## Bluetooth messages
Service `FFE0`, characteristic `FFE1` for both directions. Each message has 20 bytes: `AA 55`, 14 bytes of data, the message number (byte 16), and `14 5A 5A`. Numbers with two bytes have
the low byte first. The messages with a checksum, used for the battery, end differently: see [controller/reference.md](controller/reference.md#bluetooth-commands).

### Wheel to phone
2.55 sends these again and again once the phone has connected. The bytes are what the app reads; the controller's side was read in `0800a0f8`.

| Message | Bytes: content |
|---|---|
| `A9` | 2-3 voltage, 4-5 speed, 6-9 total distance, 10-11 current, 12-13 temperature of the motor electronics, 14 ride mode if 15 is `E0` |
| `B9` | 2-5 trip distance, 6-7 time, 8-9 top speed, 10 light, 11 voice, 12 fan, 13 charging (0 no, 1 yes, 2 to 4 the battery texts above), 14-15 motor temperature |
| `F5` | 6 output short circuit, 7 gyroscope, 8 Hall sensor, 9 serial number (not read by the app), 14 processor load, 15 motor drive in % |
| `F6` | 2-3 speed limit now, 12-13 total riding time, 14-15 **error number + 200** |
| `C9` | 15 bit `10`: motor too hot |
| `F1`, `F2` | Batteries 1 and 2. The app expects an older layout |

The controller adds 0.5 V to the voltage in `A9` and sends no more than 84 V. **The app can therefore not show that the battery is above 84 V**, except with the texts above (read).

### Phone to wheel
"No" means that 2.55 ignores the command (read, `08010350`).

| Command | The app's name for it | 2.55 acts on it |
|---|---|---|
| `3F` | Idle time until power-off: read, set | Yes |
| `40` | Switch the wheel off | Yes, only when stopped |
| `41`, `42`, `44`, `45` | Set, clear and give the connection password; ask if there is one | Yes |
| `47`; `5D`, `5E` | Unlock once; lock on or off, read | Lock: yes. Unlock: needs a code that 1.3.9 does not send |
| `50`, `51`; `59`, `5B` | Side light pattern; its four colours | Yes |
| `53`, `54`; `6C`, `6D` | Headlight mode; ring light | Yes |
| `56`, `57` | Bluetooth music on or off, read | Yes |
| `61`, `63` | Set and read the serial number | Yes |
| `66` | Factory settings | Yes |
| `69`, `6A`; `73` | Language of the voice; voice and light on or off | Yes |
| `70` | Start a controller update | Yes, only when stopped |
| `7D`, `80`; `96`, `97` | Music light on or off; its pattern | Yes |
| `7E`, `81` | Lift switch on or off, read | Yes |
| `82` to `84`; `92` to `94` | Set and read the ride mode settings | Set: when slow. Read: yes |
| `85`, `98`; `87` | Speed alarms and tilt-back; ride mode | Set below about 3 km/h. Read: yes |
| `88` | Beep | Yes. With the voice chosen: voice message 3 |
| `89`; `8A` | Level calibration; balance angles | Yes. Calibration only when nearly stopped; the controller then restarts |
| `95` | Volume up, volume down, next and previous track | Yes: voice messages 17, 18, 19 and 20 |
| `99`, `9A` | Read and set the speed password | Handled, not studied |
| `9B` | Ask for the model. Starts the messages above | Yes |
| `74` to `79` | Read, clear and switch off the batteries | In another way: see [controller/reference.md](controller/reference.md#commands-passed-on-to-the-battery) |
| `48`, `4A`, `60`, `65`, `7B`, `8B` | Older or scooter settings | No |

`95` can do more than the app uses: with byte 2 = 1 it plays the message in byte 3, and can assign another message in its place.

### Updates
1.3.9 sends a controller file with YMODEM, always under the name `pwm.bin` (read, `BleFirmwareUtil`). See [updates.md](updates.md).

## The newer app
1.4.173 is compiled to machine code. One function (`9a0388` in `libapp.so`) puts `AA 55` and `14 5A 5A` around a command, so its commands can be listed without decompiling it
([app_commands.py](../tools/app_commands.py), read). A few other functions build messages by themselves and are not in this list.

- **It can unlock a wheel with controller 2.55.** To unlock, the controller wants a code of six digits, worked out from digits it gives when asked with `5E`. The app works out this code
  (`a1e2cc`) and puts it where the controller looks for it, in `5D` and `47`. The app's calculation was copied and given to the controller in the emulator 200 times: the wheel
  unlocked each time, and never with a wrong code (run). The app itself was not run.
- **The lock is not tied to a secret of yours.** The code depends only on what the wheel tells anyone who is connected. If a connection password is set, the controller ignores these commands
  until it is given (read). So the lock without a password likely does not stop another person with the app.
- **It sends these commands that 1.3.9 does not:** `1B`, `1C`, `26`, `71`, `A5`, `E1`, `E2`, `E5`, `E6`, `EB` and `FB`. `E1` to `E6` are for the batteries:
  see [controller/reference.md](controller/reference.md#commands-passed-on-to-the-battery). The others were not studied.
- It uses `8A` and `8B` for many more settings than 1.3.9. Controller 2.55 ignores `8B`.
- It does not send `60`, `61`, `65`, `66` or `67` in this way. The calculation of the code is left out here on purpose, so as not to help thieves.

## How the older program is organised
All in `com.kingsong.tune`:

| Place | Content |
|---|---|
| `common/constant/ConstantBle` | Builds the commands |
| `common/ble/BleDataParse` | Takes the wheel's messages apart |
| `common/ble/BleDataFactory` | Turns values into the texts on the screen |
| `common/ble/service/BleService` | The Bluetooth connection |
| `common/util/BleFirmwareUtil` | Updates |
| `common/net/api/ApiService`, `common/net/RequestClient`, `common/util/ParamUtils` | Requests to KingSong, and their signature |
| `deviceinfo`, `set`, `main`, `login`, `deviceupdate` | The screens |

## Not known
- KingSong's own text for the error numbers. With your own KingSong account, `python3 tools/fetch_error_codes.py --login` may get it. No login has worked yet:
  the server understands the newer app's request (`staff/staffLogin`), but did not know the one account that was tried. The name says "staff", so these may be accounts for dealers and
  KingSong's own people, not for riders.
- What the newer app shows for the faults and for battery messages `F1` and `F2`, and what makes it lock a
  wheel for KingSong. That needs a decompiler for Dart 3.14; [blutter](https://github.com/worawit/blutter) is the likely choice, but was not run.
- Whether a lock stays after a restart was not checked.
- Whether the app shows the texts as described. It was not run.

## Source
Our own reading of the files. Numbers are those in [sources.md](sources.md): the older app [2], the newer app [15], decompiled with jadx [28].
