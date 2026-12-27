# KingSong S16 Pro: firmware study and simulator

What the S16 Pro's firmware does, learned by reading KingSong's published update files, and a simulator that runs
KingSong's own controller program on a model of the wheel. The wheel has three parts with their own firmware: the main
controller, the battery (BMS) and the display. All three can be read.

**Nothing here was tested on a wheel, battery or display.** The findings come from reading code, running it in an
emulator and in the simulator, public datasheets and one repair video. "Likely" marks inference.

## What is here
- **For riders:** what to watch out for, below, and a [troubleshooting guide](docs/troubleshooting.md) to every warning,
  error number, beep and light.
- **How each part works:** the [controller](docs/controller/overview.md), the [battery](docs/bms/overview.md) and the
  [display](docs/display/overview.md) in plain words and pseudocode, with reference pages for limits, messages and addresses.
- **What changed between versions:** all 20 controller versions, 20 battery builds and 11 display versions, compared with
  KingSong's own release notes.
- **A simulator:** KingSong's controller program runs instruction by instruction on a model of its chip, with a motor,
  a battery, a wheel and a rider. All 20 versions start and ride in it. The motor, the rider and the tyre are made up, so
  it shows what the program does, not what a real wheel does. Parked, it can be charged with one or two stock chargers or a fast one. See [simulator.md](docs/simulator.md).
- **A 3D view in the browser:** ride any controller version with the arrow keys and watch the display, the light strips,
  the headlight and the readings. The wheel is our own drawing made to look like the S16 Pro, and the rider can be
  chosen. An Architecture panel shows which parts are KingSong's program, which are our models and which are made-up
  inputs, and lights the links in use. With KingSong's display program chosen there, its music mode can be given a test
  tone or this computer's microphone, which is asked for only when you choose it. A Music panel plays one track in SoundCloud's own
  player, and in Chrome its sound can be shared with that display. A Wheel settings panel changes the
  wheel's settings with the commands of KingSong's app. See [Try the simulator](#try-the-simulator).
- **KingSong's app:** its error texts, its Bluetooth messages and what it sends to KingSong: [app.md](docs/app.md).
- **Updates and rebuilding:** how updates reach each part and what is checked ([updates.md](docs/updates.md)), and source
  that builds to KingSong's exact files ([rebuilding.md](docs/rebuilding.md)).
- **Tools that repeat every result:** `tools/verify.py` re-runs the checks behind these pages: [tools.md](docs/tools.md).

## If you ride one
1. **Slow down at the beep; do not wait for the pedals.** Speed tilt-back starts 4 km/h above the limit in all 20 controller
   versions. At 5 km/h over, the pedals rise only 1.8°. No version here fixes it. See [controller/tilt-back.md](docs/controller/tilt-back.md).
2. **Check your serial number before installing controller 2.55.** It limits some wheels to 22 km/h.
   `python3 tools/check_serial.py SERIAL` tells you. See [controller/reference.md](docs/controller/reference.md#region-limit).
3. **Do not turn tilt-back off on 2.54 or 2.55.** It also removes most of the low-battery slowdown. See
   [controller/changelog.md](docs/controller/changelog.md#254-tilt-back-off).
4. **On 2.51 to 2.54, do not count on tilt-back to warn you of a low battery.** Below 60 V while riding, the program asks for
   a forced tilt-back only once, 4 s later; above 3 km/h at that moment the request is lost until the wheel is restarted
   (run in the emulator on single functions, not on a ride; nothing was tested on a wheel). A serious fault forces a tilt-back
   at any speed in 2.37 to 2.50, only below 3 km/h in 2.51 to 2.54, and only below 20 km/h in 2.55. See
   [controller/changelog.md](docs/controller/changelog.md) and [controller/reference.md](docs/controller/reference.md).
5. **Do not install battery firmware meant for another pack.** The battery accepts it without checking. See the list below.

### Builds to avoid on a normal wheel
| Build | Reason |
|---|---|
| BMS 3.16, 3.17, 3.18 | Replace real temperature readings with made-up ones on packs with SPI battery chips; the safety checks then use them |
| BMS 3.14 | Hides a warning about the battery electronics' own supply voltage (likely meaning) |
| BMS 2.92 | For single-battery wheels; higher current limits per pack |
| BMS 1.92 | Higher discharge limits: 70 and 130 A instead of 40 and 100 A |
| BMS 1.16 (`KSFL6`) | Balancing likely drains some wrong cells |
| BMS 2.89, 2.90 | No humidity warning; 2.90 also drops the check for a faulty charge switch |
| BMS 2.18 (`KSS16+A`) | KingSong marks it "Test firmware, upgrade prohibited" |
| BMS 1.x, 2.03, 2.88-2.92, 3.04 and `KSS16pA`, on a pack with the DVC1124 chip | No code for that battery chip |
| Controller 2.55, if the serial number matches | 22 km/h limit |

This list covers problems found so far. Other builds have not been shown to be safe.

## Other findings
**Controller**
- **Do not count on the pedals to warn you of a fault: it depends on the version.** Overheated electronics, a serious battery fault or a nearly
  empty battery force a tilt-back at any speed in 2.37 to 2.50, only below 3 km/h in 2.51 to 2.54, and only below 20 km/h in 2.55. The
  rider still gets the other warnings. See [controller/reference.md](docs/controller/reference.md#forced-tilt-back-by-version).
- Below 70 V the speed limit falls with battery voltage, reaching 25 km/h at 60 V.
- KingSong's release notes are mostly accurate but leave out changes that affect riding, such as later tilt-back in 2.46 and 2.54.

- Of the faults a battery reports, low voltage, too much discharge current and a battery chip cut-off force that tilt-back, at the speeds
  above. A hot battery only gives a warning.
- Charging, as the controller's program does it (read and run in the simulator, not tested on a wheel): it stops the charge current above
  12 A, above 86 V, at your charge limit and when a battery reports that it is too hot to charge. For a battery's "too cold", "too much
  charge current" and "pack voltage high" it only shows error 26 and the current flows on (run in four versions); there the battery's
  own switch has to act. A wheel that balances goes on
  balancing when a charger is plugged in. See [controller/reference.md](docs/controller/reference.md#charging).
- A phone cannot send the battery's power-off command through controller 2.55. It can restart a battery into update mode while the wheel is
  stopped, using a fixed, public code. See [controller/reference.md](docs/controller/reference.md#commands-passed-on-to-the-battery).

**Battery**
- Limits loosened over time. From 1.91 to 2.19 the cell cut-off rose from 4.25 V to 4.30 V, the charge limit from 7 A to 11 A,
  and the hot-charging limit from 55 °C to 65 °C.
- The newer program does not cut power for low voltage, and not for any fault while the controller reports the wheel in use. The rider must act on the
  warnings. The older 1.91 does ask for the output to be switched off when a cell is too low.
- **With a battery warning, step off; do not stand waiting on the wheel.** Standing still counts as "at rest", and then the packs may switch off. On the simulator two packs at 68 °C cut
  the power under a standing rider within 20 seconds, after a warning but no tilt-back (2.55 with battery 2.19): see [bms/overview.md](docs/bms/overview.md#4-switching-the-output-off).
- **With one of the two batteries missing the controller still rides, and only warns after about half a minute** (all 20 versions, on the simulator; not tried on a wheel). It does not lower the
  speed limit, and all the current goes through the battery that is left: see [controller/reference.md](docs/controller/reference.md#riding-on-one-battery).
- A cell that fails suddenly is reported after about 20 seconds, not 10, as the program smooths the cell voltages first (2.19, run in the simulator with
  simulated cells): see [bms/overview.md](docs/bms/overview.md#3-checks-and-faults).
- KingSong's notes for the battery are short and leave out changes to the protection limits.
- A newer version may not change the limits: newer builds keep those already saved in the battery.
- Packs come in two hardware types. One uses a DVC1124 battery chip (very strong match), the other four SPI chips not yet identified.
- A video shows what looks like a standard debug port on an S16 battery board. Whether it is locked is unknown.

**Display**
- Error numbers show only at a standstill, in all 11 versions. While riding, the screen keeps showing speed.
- The strips turn red only at the third speed alarm (controller 2.55). Turning the lights off also turns off this warning.
- Every error number is explained, with causes and what to try, in the [troubleshooting guide](docs/troubleshooting.md).

**KingSong's app** (Android versions 1.3.9 and 1.4.173)
- Its own texts for five faults agree with the error numbers here. The other texts are on KingSong's server, behind a login.
- **Use the newer version to look at battery faults.** 1.3.9 can say "normal" when controller 2.55 has simply sent it nothing. 1.4.173 has a text for nearly every battery fault, but the
  controller hides one from any app: a cell with too high a voltage. See [app.md](docs/app.md#battery-faults-in-the-newer-app).
- **KingSong's server can tell either version to lock a wheel, set a password on it and switch it off.** The app does so without asking, when it connects. The wheel refuses to
  lock or switch off while moving. See [app.md](docs/app.md#kingsong-can-lock-a-wheel-through-the-app).
- Both send the wheel's Bluetooth address and serial number and the phone's position to KingSong. 1.3.9 does so without encryption, the login password included.

**Updates**
- The controller passes battery and display updates on from Bluetooth. No check of who sent them was found there, in the battery, or
  in the display's main program.

## Getting started
KingSong's firmware is not included. These commands download it from KingSong's server, decrypt it and check everything:

    uv venv && uv pip install -r requirements.txt
    python3 tools/fetch_firmware.py
    python3 tools/decrypt_controller.py
    .venv/bin/python tools/verify.py

The documentation and the decompiled code of the battery and display can be read without this. Details: [tools.md](docs/tools.md#setup).

## Try the simulator
After the commands above, in the top folder:

    python3 tools/serve.py
    # then open http://localhost:8000/

The page starts with the newest controller program that it finds, 2.55. It is on a side list that is likely for tests
(a guess); 2.54 is the newest on KingSong's main list. A Changelog panel shows KingSong's notes and, apart from them, what the code shows. The wheel starts parked on its
stand and switched off: hold `P` for two seconds to switch it on, then press `Space` to stand it up. Lean with the arrow keys; hold `L` at a standstill to park it again. Panels show the display, the suspension, a choice of rider, the wheel alone, the time of day and how fast the
ride runs. `tools/serve.py` listens on this computer only (127.0.0.1); keep it so: the server gives out the whole folder, KingSong's files included. Without the
firmware the page asks for a decrypted controller file. Details and limits: [simulator.md](docs/simulator.md#recordings-and-the-3d-view).

## Documentation
| Subject | Read |
|---|---|
| **Troubleshooting: every warning, error number and beep** | [troubleshooting.md](docs/troubleshooting.md) |
| Late speed tilt-back | [controller/tilt-back.md](docs/controller/tilt-back.md) |
| How updates reach each part, and what is checked | [updates.md](docs/updates.md) |
| **Controller:** how it works, with pseudocode | [controller/overview.md](docs/controller/overview.md) |
| 2.55 reference: limits, faults, settings, addresses | [controller/reference.md](docs/controller/reference.md) |
| **Changelog, 2.37 to 2.55, compared with KingSong's notes** | [controller/changelog.md](docs/controller/changelog.md) |
| The 20 versions and rider reports | [controller/versions.md](docs/controller/versions.md) |
| The key, and how it was found | [controller/encryption.md](docs/controller/encryption.md) |
| **Battery:** how it works, with pseudocode | [bms/overview.md](docs/bms/overview.md) |
| The 20 builds and their limits | [bms/versions.md](docs/bms/versions.md) |
| 1.91 reference: limits, functions, addresses | [bms/reference.md](docs/bms/reference.md) |
| **Changelog of all 20 builds, compared with KingSong's notes** | [bms/changelog.md](docs/bms/changelog.md) |
| Which chips the packs use | [bms/chips.md](docs/bms/chips.md) |
| Bootloader | [bms/bootloader.md](docs/bms/bootloader.md) |
| **Display:** how it works, with pseudocode | [display/overview.md](docs/display/overview.md) |
| What the display shows while starting, with pictures | [display/boot.md](docs/display/boot.md) |
| 1.13 reference: messages, addresses | [display/reference.md](docs/display/reference.md) |
| **Changelog, 1.04 to 1.13, compared with KingSong's notes** | [display/changelog.md](docs/display/changelog.md) |
| **KingSong's app:** error texts, Bluetooth messages, what it sends to KingSong | [app.md](docs/app.md) |
| Rebuilding the firmware from source | [rebuilding.md](docs/rebuilding.md) |
| Simulator: KingSong's controller program riding a simulated wheel, with a 3D view | [simulator.md](docs/simulator.md) |
| The suspension: what KingSong publishes about it, what the simulator makes of that, and the plan for more | [suspension-plan.md](docs/suspension-plan.md) |
| Running the display's own program in the simulator, on a second simulated chip (built); the battery's (it starts and answers in the boot probe; not in the simulator yet) | [simulator.md](docs/simulator.md#the-display-on-its-own-chip), [real-parts-plan.md](docs/real-parts-plan.md) |
| A simulated wheel that a phone app can connect to over Bluetooth: the study, the helper, and what KingSong's iPhone app wrote to it | [bluetooth-feasibility.md](docs/bluetooth-feasibility.md) |
| The state machines in our own code (the page, its worker, `verify.py`), a TLA+ model of each, and the faults the models found | [state-machines.md](docs/state-machines.md) |
| **Tools,** and where the files came from | [tools.md](docs/tools.md) |
| **Sources and credits** | [sources.md](docs/sources.md) |

## Credits
This study builds on other people's work, above all:
- **Benjamin Soelberg**, whose [scooter flash dump](https://github.com/BenjaminSoelberg/kingsong-firmware) contains the key, and whose
  [SoftTuner repository](https://github.com/BenjaminSoelberg/kingsong-soft-tuner-hack) showed how KingSong's app requests firmware.
- **nstimofeev**, whose [S22 and 16X analysis](https://github.com/nstimofeev/euc_firmware_analysis) identified the key and showed the method.
- **Jeremy Prater**, whose [S22 flash dump](https://github.com/jeremy-prater/ks-s22-mods) confirmed it.
- **Riders** on the [Electric Unicycle Forum](https://forum.electricunicycle.org/topic/40696-ks-s16-pro-firmwares/) and
  [EspritRoue](https://www.espritroue.fr/t/kingsong-defaut-de-tilt-back-confirme-sur-les-modeles-pro-14d-s-16s-s16-16x/25512), who reported how their wheels behave,
  and **Marty Backe**, whose [video](https://www.youtube.com/watch?v=u5duw5mB9XY&t=1387s) shows the battery board.

Every project, page, datasheet and tool used is listed in [sources.md](docs/sources.md).

## Main open questions
- What KingSong's tilt-back fix will change, and when it will arrive.
- What the controller and display bootloaders check before accepting an update. Neither has been seen.
- Whether the Bluetooth connection itself keeps strangers out.
- Whether KingSong's update tool resets saved battery limits.
- Whether the battery chips cut off on cell voltage by themselves.
- Whether a rebuilt or changed program would be accepted and work. Building one gives [KingSong's exact files](docs/rebuilding.md); none was loaded.
- The exact SPI battery chip and microcontrollers.

Each page lists its own smaller questions.

## Folder contents
`docs/`, `firmware/` and `analysis/` each have the same three folders: `controller/`, `bms/` (battery) and `display/`.

| Path | Contents |
|---|---|
| `docs/<part>/` | `overview.md`, `reference.md` and more detailed pages. Pages about the whole wheel are directly in `docs/` |
| `firmware/<part>/` | `manifest.csv` with addresses and hashes. The files themselves are not in git; [download them](docs/tools.md#setup): 20 controller files, 20 S16 battery builds and a bootloader, 11 display builds |
| `firmware/controller/` | Also KingSong's release notes and, once made, the decrypted copies (`*-decrypted.bin`, listed in `manifest-decrypted.csv`) |
| `analysis/<part>/<version>/` | Decompiled code: 20 battery builds and 11 display versions. For the 20 controller versions only the lists of functions, parameters and starting memory; make the code with `tools/ghidra/run.sh` |
| `app/` | `manifest.csv` with the versions of KingSong's app. The files and their decompiled code are not in git |
| `sim/` | The simulator and its 3D view: see [simulator.md](docs/simulator.md) |
| `tools/` | Scripts to download, decrypt, decompile, search and emulate: see [tools.md](docs/tools.md) |
| `tla/` | TLA+ models of our own code's state machines, checked with `tools/tla_check.py`: see [state-machines.md](docs/state-machines.md) |
| `rebuild/` | Made by `tools/disassemble.py`, not in git: source that builds to KingSong's files |
| `.venv/`, `.tools/` | Python environment; Ghidra, Java, jadx and the Arm toolchain. All can be recreated |
