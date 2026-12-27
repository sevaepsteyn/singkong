# Warnings and errors: what they mean and what to do

For the S16 Pro with controller 2.55, battery 2.19 and display 1.13. Other versions can differ. One difference matters while riding: this page says that serious faults tilt
the pedals back below 20 km/h and shake the motor. **Controllers 2.51 to 2.54 tilt them only below 3 km/h, and no version before 2.55 shakes the motor.** 2.37 to 2.50
tilt them at any speed. See [the table by version](controller/reference.md#forced-tilt-back-by-version).

**Stop riding if you see or hear a warning you do not know.** While you ride, the screen shows no error numbers: it keeps showing speed. The
beep, the voice and red lights are the only signs.

**How sure is this?** The meanings come from KingSong's program. Nothing was tested on a wheel. "What to try" is common-sense advice, not a repair
manual from KingSong. **Do not open a battery pack.** If a battery is hot, swollen, wet, or smells, keep it outside and away from people, do not charge it, and
ask a specialist.

## Start here
| What you notice | Go to |
|---|---|
| "Er" and a number | [Error numbers](#error-numbers) |
| Another picture or letters on the screen | [Screen messages](#screen-messages) |
| Beeps or a voice | [Sounds](#sounds) |
| Red lights | [Lights](#lights) |
| The motor shakes, or the pedals tilt back | [Shaking and tilt-back](#shaking-and-tilt-back) |
| It does not switch on, start riding or charge | [Problems without a message](#problems-without-a-message) |
| The start looks wrong | [display/boot.md](display/boot.md) |

## Error numbers
![Er](display/img/error-er.png) ![26](display/img/error-26.png)

The screen shows the number and, every 5 seconds, "Er" for a moment. The two bars below are the levels of battery 1 and 2. The strips are red.

- Errors show **only when the wheel stands still**, and only while the cause lasts, except 5 to 8, which stay until you restart.
- With more than one error, the numbers take turns. Between them the normal screen returns.
- The controller sends the phone the same number plus 200, so 26 is 226.
- Write the number down before you restart. Some come back only while riding.

### Overview
| Number | Meaning | Ride on? |
|---|---|---|
| [1, 17](#1-and-17-motor-position-sensor) | Motor position (Hall) sensor | No |
| [2, 3](#2-and-3-motor-overloaded-or-blocked) | Motor overloaded or blocked | After removing the cause |
| [5](#5-6-7-and-8-fault-in-the-electronics) | Motor current sensors | No |
| [6](#5-6-7-and-8-fault-in-the-electronics) | Motor driver protection tripped | No |
| [7](#5-6-7-and-8-fault-in-the-electronics) | Motion sensor (gyroscope) | No |
| [8](#5-6-7-and-8-fault-in-the-electronics) | Voltage calibration damaged | No |
| [18](#18-too-much-motor-load) | Too much motor load | Slower |
| [19](#19-spinning-freely) | Wheel spinning freely, motor stopped | After a check |
| [20](#20-too-much-battery-current) | Too much battery current | Slower |
| [21](#21-and-22-too-hot) | Motor too hot | After cooling down |
| [22](#21-and-22-too-hot) | Motor electronics too hot | After cooling down |
| [23](#23-24-and-25-charging-stopped) | Charging stopped: too much current or voltage | Not before a check |
| [24](#23-24-and-25-charging-stopped) | Charging stopped: your charge limit is reached | Yes, this is normal |
| [25](#23-24-and-25-charging-stopped) | Charging stopped: a battery is too hot to charge | Not before a check |
| [26](#26-battery-warning) | Battery warning | No |
| [27](#27-a-battery-does-not-answer) | A battery does not answer | No |
| [28](#28-serial-number) | Serial number not valid | It will not start |
| [29](#29-battery-almost-empty) | Battery below 60 V while riding | No, charge |
| [31](#31-voltage-too-high) | Voltage above 95 V | No |
| [32](#32-lift-switch) | Lift switch active since switching on | After it clears |
| [35](#35-wrong-battery-type) | Battery is not an S16 type | No |

Numbers 4, 9 to 16, 30, 33, 34 and 36 exist in the numbering, but nothing in 2.55 was found that sets them.

### 1 and 17: motor position sensor
**Means:** the Hall sensors in the motor give a signal that cannot exist, or keep making mistakes. Both numbers come together.\
**The wheel:** 3 beeps every 4 seconds, or voice message 10. The speed limit drops towards 3 km/h. It will not start riding again until you restart it.\
**Could be:** a loose or wet motor plug, a damaged motor cable (often after a crash or a tyre change), or a broken sensor.\
**Try:** restart. If it returns, do not ride. Have the motor cable, plug and sensors checked.

### 2 and 3: motor overloaded or blocked
**Means:** the motor was asked for more than the current limit allows, for about 1 second. With 3, the limit is also being lowered to protect the wheel.\
**The wheel:** 2 can also bring error 20 and its beeps. It has less power than usual. In combination with a sensor fault it can stop the motor.\
**Could be:** a kerb or hole, a very steep hill, a blocked wheel, something caught in the tyre or mudguard, low tyre pressure.\
**Try:** step off. Check with the wheel switched off that it turns smoothly. Take an easier route.

### 5, 6, 7 and 8: fault in the electronics
| Number | Means |
|---|---|
| 5 | The motor current sensors were already wrong before the motor ran |
| 6 | The hardware protection of the motor driver switched in. Likely far too much current, or a short circuit |
| 7 | The motion sensor does not answer as it should. Without it the wheel cannot balance |
| 8 | The controller's stored voltage calibration is damaged. Volts and battery level could be wrong |

KingSong's app calls both 5 and 6 a short circuit in the motor output of the control board, and 7 a gyroscope error [3].

**The wheel:** 5, 6 and 7 give 1 beep every 4 seconds, and the wheel will not start riding. 8 has no beep that we found.\
**Could be:** water, a crash, a damaged motor cable, or a broken board.\
**Try:** let a wet wheel dry fully, then restart **once**. If the number returns, **do not ride and do not keep trying**: with 5 or 6, a short circuit can do more damage. The wheel
needs a repair, often a new controller board.

### 18: too much motor load
**Means:** the motor is driven above the load setting in the app (30 to 90%), or above 90%. Little is left to hold you up. **Ignoring this can make the wheel cut out.**\
**The wheel:** 4 quick beeps, again and again, at any speed. The pedals start to tilt back.\
**Could be:** high speed, a hill, strong acceleration, head wind, a heavy load, a low battery, a low setting.\
**Try:** slow down gently at once. Ride slower when the battery is low. Do not raise the setting just to stop the beeps.

### 19: spinning freely
**Means:** above 46 km/h with full drive but hardly any current for 3 seconds. The controller takes this for a lifted wheel and **switches the motor off**.\
**Could be:** the wheel was lifted or lay on its side while running.\
**Try:** hold it upright, restart, and check that it runs normally. If it happened with a rider on it, stop using it and have it checked.

### 20: too much battery current
**Means:** more than 55 A from or into the batteries for about a second, or error 2.\
**The wheel:** 3 beeps every 6 seconds, or voice message 15. Above 20 km/h there is a second alarm at about 69 A.\
**Could be:** hard acceleration or braking, hills, only one of the two batteries working.\
**Try:** ride more gently. If it comes on easy ground, compare the two battery levels in the app.

### 21 and 22: too hot
| Number | Limit |
|---|---|
| 21 | Motor above 140 °C |
| 22 | Motor electronics (MOSFETs) at 80 °C or more |

**The wheel:** 21: 1 beep every 2 seconds. 22: 3 beeps every 4 seconds. Both: voice message 16. 22 tilts the pedals back below 20 km/h, and shakes the motor at any
speed. 21 does both only below 6 km/h.\
**Could be:** a long climb, slow riding with much load, hot weather, or a sensor fault if the wheel is cold.\
**Try:** stop and let it cool with the wheel standing free in the shade. Do not pour water on it. If a cold wheel shows this, have it checked.

### 23, 24 and 25: charging stopped
| Number | Means |
|---|---|
| 23 | The charger gave more than 12 A for 1 second, or the battery went above 86.0 V for 0.4 seconds |
| 24 | **Normal.** The charge limit you set in the app is reached |
| 25 | A battery reports that it is too hot to charge (65 °C in battery 2.19). It comes together with 26. Likely also a fault of a battery's charge switch (read, not run) |

**The wheel:** 23 and 25: 2 beeps every 3 seconds, or voice message 10. 24 is silent.\
**Could be:** 23: a wrong or broken charger. A full S16 Pro battery is 84 V. 25: a hot battery, or a hot place.\
**Try:** 23: unplug, and use only the right charger. 24: raise the limit if you want more range. 25: unplug and let the wheel cool before charging again. If 25 keeps coming back in a cool room, have the battery
checked.\
**Also:** a battery that reports a cell too full makes controller 2.53 to 2.55 stop charging with **no number at all**; up to 2.49 it only showed 26. Both were
run on the [simulator](simulator.md#charging), not on a wheel: [controller/reference.md](controller/reference.md#charging).

### 26: battery warning
**Means:** at least one battery reports a problem. The number does not say which. KingSong's newer app (1.4.173) has a page for each battery that can: see [its texts](app.md#battery-faults-in-the-newer-app). The old 1.3.9
can say "normal" even when there is a fault.

| Problem in the battery | Limit in battery 2.19 | Pedals tilt back below 20 km/h, motor shakes |
|---|---|---|
| Cell or whole battery nearly empty | 2.50 V, 50 V | **Yes** |
| Too much current out | 40 A per battery | **Yes** |
| Its chip cut off by itself, for example a short circuit | | **Yes** |
| Too much voltage or charge current | 85 V, 11 A | No |
| Too hot, riding or charging | 65 °C | No, **only a warning** |
| Too cold, riding | -20 °C | No |
| Too cold, charging | -5 °C | No |
| Its electronics' supply voltage is wrong (likely) | | No |

**The wheel:** 2 beeps about every 0.6 seconds, or voice message 10.\
**Could be:** an empty battery, hard riding, heat or cold, a bad cell, water.\
**Try:** stop riding. Feel for heat **without** opening anything. If empty: charge. If cold: let the wheel warm up indoors before charging. If hot: let it cool outside, and do not
charge it. If it comes back at a normal temperature and level, have the battery checked.

If the battery's own fault light can be seen, it blinks a code every 6 seconds:

| Blinks | Meaning |
|---|---|
| 1 | Too much current, or a short circuit |
| 2 | Voltage too high |
| 3 | Voltage too low |
| 4 | Too hot |
| 5 | Too cold |
| 6 | The battery chip does not answer |

### 27: a battery does not answer
**Means:** the controller has asked a battery many times and got no reply for about half a minute.\
**The wheel:** the same sounds as 26. The other battery may have to do all the work, and the controller neither slows you down nor tilts back for it (run on the simulator,
all 20 versions). The warning stays on even if the battery answers again (2.55, watched for 100 s).\
**Could be:** a loose or damaged battery cable, a battery that switched itself off, or a battery stuck after an interrupted update.\
**Try:** restart, and connect the charger for a moment: that can wake a battery and clears old faults. In the app, see which battery has no values. If it began after a battery update, repeat the
update with **exactly** the right file: see [updates.md](updates.md#battery-update). Otherwise have the cables checked.

### 28: serial number
**Means:** the stored serial number does not start with `KSSE61` to `KSSE69`.\
**The wheel:** beeps all the time, and will not start riding.\
**Could be:** a new controller board, firmware for another model, or damaged settings.\
**Try:** ask your dealer to enter the number again. Before that, check it: controller 2.55 limits some numbers to 22 km/h, see
[controller/reference.md](controller/reference.md#region-limit).

### 29: battery almost empty
**Means:** below 60 V for 4 seconds while riding. That is 3.0 V per cell.\
**The wheel:** the pedals tilt back below 20 km/h, and the motor shakes. The speed limit was already falling from 70 V.\
**Could be:** an empty or cold battery, hard riding on a low battery, or one battery that is not helping.\
**Try:** step off soon and charge. If it comes with plenty of battery left on the screen, have the batteries checked.

### 31: voltage too high
**Means:** above 95 V for almost a second. A full battery is 84 V.\
**The wheel:** the pedals tilt back below 20 km/h, and the motor shakes.\
**Could be:** braking hard or going downhill while the battery cannot take the energy, for example because it is full or disconnected. Or wrong measurement.\
**Try:** slow down gently and step off. Do not start a long descent with a full battery. If it returns on level ground, have it checked.

### 32: lift switch
**Means:** the lift switch was already active when you switched on. This is the switch that stops the motor when you pick the wheel up.\
**Could be:** you held it by the handle while switching on, the handle is not fully down, or the switch is stuck or broken.\
**Try:** put the wheel down, push the handle fully in and wait a second. The number then goes away. If not, clean or replace the switch. It can be turned off in the
settings, but then the motor can spin up when you lift the wheel.

### 35: wrong battery type
**Means:** a battery's type name does not contain `S16` in the expected place.\
**Could be:** a battery from another model, or battery firmware for another model.\
**Try:** do not ride or charge. Check which battery and firmware it has: see [bms/versions.md](bms/versions.md).

## Screen messages
### Normal screens
| Screen | Meaning |
|---|---|
| ![85 %](display/img/standing.png) | Standing still: battery level, the average of both |
| ![76 V](display/img/standing-volts.png) | The same in volts, if chosen |
| ![25](display/img/riding.png) | Riding: speed. The dots at the sides move like a road |
| ![76 V](display/img/riding-volts.png) ![12 A](display/img/riding-amps.png) | Riding: the volts and amps pages |
| ![Charging](display/img/charging-1.png) ![Lightning bolt](display/img/charging-2.png) | Charging: a lightning bolt that comes and goes, and a bar that fills up |

### Blinking battery bar
![Bar on](display/img/battery-warning-1.png) ![Bar off](display/img/battery-warning-2.png)

**Means:** a battery is close to a limit, or beyond it. This is the early warning: normally there is no beep yet. It does **not** only mean "empty". It can also be heat, cold, current, damp, or a
difference between cells of more than 0.5 V. It blinks only at a standstill.\
**Try:** ride gently, and look at both batteries in the app. Charge if they are low. If it blinks often with a half-full battery at a normal temperature, have the battery checked.

### Padlock
![Padlock](display/img/locked.png)

**Means:** the wheel is locked and was moved, or locking was refused. It shows for a while, with red strips and voice message 25 if the alarm is on. A locked wheel left alone is dark.\
**Try:** unlock it in the newer app: 1.4.173 has the code that controller 2.55 asks for. The old version 1.3.9 can lock a wheel with controller 2.55, but not unlock it: see [app.md](app.md#kingsong-can-lock-a-wheel-through-the-app). If the app cannot connect, restart the wheel and the app's Bluetooth.

### Arch: stop mode
![Arch](display/img/stop.png)

**Means:** stop mode. The wheel will not start to balance. It is likely a picture of the lifted handle. If the wheel still rolls, it gives 2 beeps about 5 times a second.\
**Try:** push the handle down. If you use double-tap to stop, stand the wheel upright and press again. If it stays, see [32](#32-lift-switch).

### AuP, buP and two numbers
| Screen | Meaning |
|---|---|
| ![AuP](display/img/aup.png) | Likely a **controller** update, with its progress |
| ![buP](display/img/bup.png) | A **battery** update, with its progress |
| ![Two numbers](display/img/update-battery-progress.png) | The progress of battery 1 (top) and 2 (bottom) |

**Do not switch off, ride or walk away with the phone while one of these shows.**\
**If it stays at "AuP 0":** the controller waits in its bootloader for a program. One S16 Pro owner had this after an update [1]. The wheel accepted a complete file but still did not
start, so a new try may not be enough.\
**Try:** keep the phone close with the app open and the battery charged, and send the update again, with the file for exactly this model. If it does not help, contact the dealer.

### Dark screen
| When | Likely reason | Try |
|---|---|---|
| Suddenly while riding | The messages from the controller stopped for half a second. The wheel likely still balances. The **strips go dark too** | Stop gently. Restart: the screen does not come back by itself. If it happens again, have the display cable checked |
| About 3 seconds after switching on | No messages, or the wheel did not become ready | See [display/boot.md](display/boot.md#if-it-stops-at-a-step) |
| Always, but the wheel balances | Display, its cable, or a failed display update | Have it checked |

## Sounds
The app has a choice between beeps and voice messages. Some alarms always beep. Beeps marked * can also be a voice message.

| Sound | Meaning |
|---|---|
| 2 beeps a second | First speed alarm |
| 3 beeps a second | Second speed alarm |
| 5 beeps a second * | Third speed alarm, or 1 km/h below the lowered speed limit of a low battery. **Slow down now** |
| 4 quick beeps, repeated | Motor load: [18](#18-too-much-motor-load). **Slow down now** |
| 3 beeps, about every 0.6 s, above 20 km/h | Current above about 69 A, or motor load. **Slow down now** |
| 3 beeps every 6 s * | Current above 55 A: [20](#20-too-much-battery-current) |
| 3 beeps every 4 s * | [Hall sensor](#1-and-17-motor-position-sensor) or [hot electronics](#21-and-22-too-hot) |
| 2 beeps every 0.6 s * | [Battery warning](#26-battery-warning) or [no answer](#27-a-battery-does-not-answer) |
| 2 beeps every 3 s * | [Charging stopped](#23-24-and-25-charging-stopped) |
| 1 beep every 2 s * | [Motor too hot](#21-and-22-too-hot) |
| 1 beep every 4 s | [Fault in the electronics](#5-6-7-and-8-fault-in-the-electronics) |
| 1 beep a second, standing still | It will soon switch itself off. Move it to keep it on |
| 1 beep, once | Switched on or off *, or a button or setting accepted |

What the voice says is stored outside these programs, so only the numbers are known. The app can choose another number for some events.
Numbers 17 to 20 are likely not speech: the app uses them for volume up, volume down, next track and previous track.

| Voice message | When |
|---|---|
| 1; 4 | Switched on; off |
| 3 | "Beep" pressed in the app |
| 6; 8 | Charger connected; disconnected |
| 10 | Hall sensor, battery or charging fault |
| 11 | Third speed alarm, or low-battery speed limit |
| 15 | Too much current |
| 16 | Motor or electronics too hot |
| 23; 24 | Light switched with the button: on; off (run in the emulator, all versions) |
| 25 | Moved while locked |

## Lights
| Strips | Meaning |
|---|---|
| ![Red strips at 45 km/h](display/img/speed-warning.png) Red, fading in and out, while riding | The **third** speed alarm is reached. **Slow down now.** With the lights turned off in the app, this warning is off as well |
| Red at a standstill | An error or the lock: look at the screen |
| ![Red and amber](display/img/braking.png) Red and amber on both sides | Slowing down |
| Amber on one side | Turning |
| Dark | Lights turned off in the app, or [no messages](#dark-screen) |

## Shaking and tilt-back
| What you feel | Meaning |
|---|---|
| The motor shakes for about 1 second in every 2 | Serious fault: 22, 26 (the ones marked "Yes"), 29 or 31, or 21 below 6 km/h. New in 2.55. **Slow down and step off** |
| The pedals rise at the front, slowly, at speed | Speed or motor load too high. It starts late: 4 km/h above the limit. See [controller/tilt-back.md](controller/tilt-back.md) |
| The pedals rise clearly below 20 km/h | The same serious faults. **Above 20 km/h this does not happen**, so do not wait for it. In 2.51 to 2.54 it does not happen above 3 km/h |

## Problems without a message
| Problem | Could be | Try |
|---|---|---|
| Does not switch on | Empty or switched-off battery, button, broken board | Connect the charger for some minutes; that can wake the batteries. Then try the button again |
| Switches on, but does not balance | Not level (it must be within 10°), stop mode, locked, a serious battery fault, or a fault since switching on | Hold it upright and still. Look at the screen. Restart |
| Switches itself off | No riding for the time set in the app | Change the time in the app |
| Charges, but stops early | Charge limit in the app, or a warm or cold battery | Look for 23 to 26. Check the limit |
| Slow, with an early tilt-back | Low battery, cold battery (likely), a settings reset, or the 22 km/h limit of 2.55 | See [what lowers the speed limit](controller/reference.md#what-lowers-the-speed-limit). **An update to 2.54 or later resets the limit to 20 km/h** |
| The motor stopped while riding | Leaned beyond 48° forwards or 70° sideways, or a cut-out | Have the wheel checked. See [falls](controller/reference.md#riding) |

## When you ask for help
Note the number, the sound, the speed, the battery level, the temperature, the versions of controller, battery and display, and what happened just before. A video of the screen helps.

## Compared with a published list
The shop Alien Rides has a list of S22 errors [2]. Its numbers 217 to 232 agree with what we read in the S16 Pro's program: Hall sensor, power, output, voltage, heat, charging,
serial number, low voltage, high voltage and lift switch. So do 202, 203 and 205 to 207. That supports the meanings above; "lift switch" for 32 comes from that list, while the code shows only a switch.
Its 230 (missing reserve power) is never set in 2.55. It does not list 224 to 227 or 235.

## Compared with KingSong's app
An older version of KingSong's app has its own text for a few faults [3]. We caused the faults in the controller program and read its messages to the phone by the app's rules.
The app says "Motor Hall error" with 1 and 17, "output short circuit" with 5 and 6, "Gyroscope error" with 7 and "High motor temperature" with 21. That supports the meanings
above, except that it does not tell 5 from 6. It also asks you to charge below 62 V, before error 29, and warns above 86.5 V, long before error 31. More: [app.md](app.md).

## How this was checked
[error_codes.py](../tools/error_codes.py) runs KingSong's controller and display programs together in the emulator:

    .venv/bin/python tools/error_codes.py

| Numbers | How it is known |
|---|---|
| 1, 2, 3, 17 to 29, 31, 32 | The cause was made in the emulator, and the display showed the number |
| 5, 6 | The same, starting from the result of the sensor or protection check. That check was read |
| 7, 8, 35 | The number was run from its warning flag. The cause was read in the code |
| Unused numbers | No code was found that sets them (read) |

The number of beeps was run for 1, 17 to 20, 22, 26, 27 and 28. The other sounds, and how often they repeat, were read. All 36 flags give the number of their position.
All 20 controller versions make the number in the same way (read), but the causes were only checked in 2.55.

Where it is in controller 2.55:

| Subject | Address |
|---|---|
| Warning flags: 1-16, 17-32, 33-36 | `0x200032D8`, `0x200030F2`, `0x200030F4` |
| Choice of the number (flag position + 201) | `0801a178` |
| Message to the display: byte 6 = number, byte 7 = voice message, byte 8 = warnings | `0801648c` |
| 1, 17, 18, 19, 20, 22, 29, 31 | `0801a754` |
| 2, 3 | `08012bd8` |
| 5; 6; 7; 8 | `0800d954`; `0800efdc`; `0800c160`; `080129ec` |
| 21 | `0800eeb4` |
| 23, 24, 25 | `08015c60` |
| 26, 27 | `08009030` |
| 28; 32; 35 | `0800dfcc`; `0800b57c`; `0801af94` |
| Sounds; speed and current alarms; beeper | `0801242c`; `08019d3c`; `0801a0f0` |

## Not known
- What the voice messages say. The programs only pass a number on: the display sends it as pulses, likely to a separate voice chip that holds the recordings.
  KingSong's SoftTuner app does not name them either. All text in an older and a newer Android version was searched in English and Chinese [3]. It has only
  settings: voice on or off, volume (older version) and the language of the voice.
- A Bluetooth command (`95`) plays a message by its number (read in controller 2.55, not run). Playing 1 to 16 and 21 to 26 on a real wheel would answer the question.
- KingSong's own text for most numbers. The app gets them from a list that needs a login: see [app.md](app.md#error-texts-and-error-numbers).
- What a rider can see of the battery's fault light with the battery installed.
- Which real faults riders of the S16 Pro have had with each number.

## Source
Our own reading of the files, unless marked. Page numbers here are not those in [sources.md](sources.md).

- [1] [KingSong S16 Pro stuck in bootloader, Electric Unicycle Forum](https://forum.electricunicycle.org/topic/42003-kingsong-s16-pro-stuck-in-bootloader-aup-0-ks-s16p-0100-firmware-transfers-fine-wheel-never-boots/)
- [2] [King Song S22 Error Codes, Alien Rides](https://alienrides.com/pages/kingsong-s22-error-codes)
- [3] KingSong's SoftTuner app for Android, two versions: [2] and [15] in [sources.md](sources.md)
