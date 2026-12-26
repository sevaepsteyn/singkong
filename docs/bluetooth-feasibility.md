# Could the simulated wheel speak real Bluetooth?

A study: could a phone app connect to the [simulator](simulator.md) as if it were an S16 Pro? Sections 1 to 5 were written
before anything was built. Since then [a first helper program](#6-the-first-experiment-a-helper-that-replays-a-recording) exists.
It was started once on this Mac; no phone has connected to it yet. Nothing was installed, and KingSong's servers were not contacted.

**In short: yes, it looks feasible, but not from the web page alone.** A web page cannot be a Bluetooth device. A small helper
program on the Mac, or a small radio board, has to be the radio. The simulator already has the other half: KingSong's program
talks to its Bluetooth part over a serial line, and the simulator gives us both ends of that line. A third-party app is the
safe choice of app, because KingSong's own app reports to KingSong. The largest open risk is whether an app accepts a Mac as a
wheel; one small experiment answers that.

**How sure is this?** "Read" means read in KingSong's code or the app's decompiled code. "Run" means KingSong's controller
program 2.55 was run in the simulator. "Source" means someone else's page, with its number in [sources.md](sources.md).
"General knowledge" is none of these and should be checked. Nothing was tested on a wheel, a phone or a radio.

## 1. What the real wheel looks like over Bluetooth

### The radio is a separate part on a serial line
- **The controller's chip has no radio.** It is an STM32F103 ([board wiring](controller/reference.md#board-wiring)). Its serial
  line 1 (pins PB6 and PB7, 115,200 baud) carries everything that the phone sees (read, 2.55, send routine `08009744`).
- **The controller talks to a Bluetooth module on that line, and tells it its name** (read in `0800a0f8`, 2.55; run). After
  power-on it sends six bytes, `BC 01 00 00 13 00`, every 0.8 s. It expects an answer that starts `BC`, has `13` as its fifth
  byte, and the module's name after that. If the name is not the one it wants, it sends `BC 09 00 00 12` and the name
  **`KSN-S16P-`**. With the right name it asks twice and then stays quiet. With no answer it asks ten times, then sends the text
  `AT+ULKTE` every 2.4 s, up to 20 times. What that text does is not known; it is likely meant for another kind of module.
- For some wheels the program puts `Pro` into the name (`KSN-S16PPro`); a stored byte at `20003223` decides (read). With the
  simulator's made-up serial number it does not.
- So **the simulator only has to pass the bytes of serial line 1 on**, and can answer the name question itself. Which module
  KingSong uses, and what it adds to the name on the air, is not known. No photo of the board was looked at.

### What the phone sees
| | Value | How it is known |
|---|---|---|
| Service, characteristic | `FFE0`, `FFE1` (the 16-bit kind, `0000ffe0-0000-1000-8000-00805f9b34fb`). One characteristic for both directions | Read in both app versions; WheelLog [3] and EUC Planet [9] say the same |
| Notifications | Switched on by writing to the usual descriptor `2902` | Read in the older app's Bluetooth library; WheelLog [3] |
| Name | Starts `KS`. From the controller: `KSN-S16P-` plus whatever the module adds | Run, read. EUC Planet [9] says `KS-<model>`; that is their claim, and it does not fit what 2.55 sets |
| Other services | WheelLog's list for KingSong wheels has `1800`, `1801`, `180A` (device information) and `FFE0`, in three variants. The newer app also looks for `180A` and its entry `2A23`, and for `FF01`, `FF02` | Source [3]; read (the newer app's texts only) |
| Pairing, keys | None found. Neither app version bonds before use, and WheelLog does not | Read; source [3]. Whether a real wheel refuses strangers was not tested |
| Packet size | 20 bytes. The older app splits writes at 20 and asks for a larger packet size (200) in one place; WheelLog asks for 517 but sends 20 at a time, without waiting for a reply to each | Read; source [3] |
| Advertising data beyond the name | Not known. The older app shows any device whose name starts `KS` | Read |

**The messages** are in [app.md](app.md#bluetooth-messages). Run in the simulator with 2.55, standing still
(`node sim/bluetooth_line.mjs`):

- **The controller sends no status until a phone has asked.** A serial-number request (`63`) got its one answer and nothing
  more. The model request (`9B`) got `KS-S16P-0255` (message `BB`) after 12 ms, and from then on `A9`, `B9`, `F5`, `F6` and
  `C9` twice a second each, 80 ms apart, and four longer battery pages (103 and 71 bytes) every two seconds each.
- **That is about 375 bytes a second,** and it went on for 100 s with no further byte from the phone.
- **A command must arrive whole, with a quiet line after it.** The program takes a pause on the line as the end of a message.
  Whole commands were answered 60 times out of 60, and pairs of commands 2 ms to 300 ms apart 120 times out of 120. A command
  in two pieces 50 ms apart got no answer. Two commands with no pause between them got none either. A whole command after a
  broken one was answered again.

### What the apps do on connecting
- **KingSong's older app (1.3.9, read):** scans, lists names that start `KS`, connects by address, checks that `FFE0` and `FFE1`
  exist, waits one second, switches notifications on, then sends the model request (`9B`) and the serial-number request (`63`),
  0.3 s apart. As soon as it is connected it also asks KingSong's server whether to lock the wheel: see below.
- **KingSong's newer app (1.4.173):** uses the same service and characteristic (read in its texts). Its scan filter and its order
  of steps were not read.
- **WheelLog (source [3], read in its code on GitHub, not run):** ignores the name. After connecting it compares the device's
  whole list of services with its own lists. **The number of services and the number of entries in each must match exactly.**
  Then it switches notifications on. It sends its model request only after a first message has arrived from the wheel. With
  2.55 nothing arrives before a request, so something else must start it on a real wheel: see "Not known".
- **EUC World and DarknessBot:** their code is not public. How they recognise a wheel was not found.

### KingSong's server, and how to keep away from it
[app.md](app.md#what-the-app-sends-to-kingsong) has the detail (read, not run). For a simulated wheel it means:

- KingSong's app would send **the helper's Bluetooth address** to KingSong on every connection, then **the made-up serial
  number with the phone's position**. KingSong's records would get a wheel that does not exist, at the owner's position. The
  made-up number, `KSSE6100000000001`, could also be a real wheel's.
- The server's answer can make the app set a password on the wheel, lock it and switch it off. On a simulated wheel that does
  no harm, and the simulator could show it happen. But it is a request to KingSong's server, which this project makes only on purpose.
- **To send nothing to KingSong:** use a third-party app. Or use KingSong's app on a phone with mobile data and Wi-Fi off and
  Bluetooth on. In the older app the first commands do not wait for the server's answer (read), so it would likely still
  connect; the newer app was not read for this. **Do not log in with 1.3.9** in any case.

## 2. Can a web page do it?
**No.** Web Bluetooth lets a page connect *to* a device. It cannot make the computer *be* one.

- The specification's introduction says the API "allows web pages, running on a UA in the Central role, to connect to" GATT
  servers [1]. Chrome's own page says the same and names no other role [2]. MDN describes it as a way to "connect and interact
  with Bluetooth Low Energy peripherals", says it is experimental, and says it is not available in web workers [4].
- Advertising from a page has been an open request since 2016. The last word from the people who maintain it, in January 2020,
  was "We're a long way off still from this" [5].
- No experimental way round it was found. Only the first third of the specification's text was read, and Chrome's list of flags was not searched.

So the page needs something outside the browser to be the radio. A page can reach a program on the same computer through a
WebSocket, and a worker can open one too (general knowledge).

## 3. Ways to do it
| | What it is | Needs | Effort | Risks |
|---|---|---|---|---|
| **a** | A helper program on the Mac is the radio. It offers `FFE0` and `FFE1` and passes bytes to and from the page's worker over a WebSocket on this computer | Swift is already on this Mac (6.3.3), with Apple's Bluetooth and network libraries: nothing to install. Or Python with bless [6], or Node with bleno [7]: both need installing | Medium: helper small, engine side small, page small | The Mac may not look enough like a wheel to an app: see below. The browser runs the simulator in slow motion |
| **b** | The same helper, with the simulator running in Node. No browser | As a. Node 26 here has a WebSocket client built in | Small on top of a; it is the easier first step | No 3D view. Otherwise as a |
| **c** | An ESP32 or nRF52 board is the radio, joined to the computer by USB serial or Wi-Fi. NimBLE [8] runs on both | A board (a few euros), its toolchain, a short program | Medium | Full control of the name, the address and the list of services, so it can look exactly like a module. More parts to set up |
| **d** | Bumble [10], a Bluetooth stack in Python, with a USB Bluetooth dongle | A dongle, the package | Medium | Its page calls it "alpha", and says the computer's built-in radio is usually not usable. It also speaks of the Android emulator's virtual Bluetooth: a way to test with no radio at all, but only with an Android app in the emulator, not a real phone. Not looked into further |
| **e** | A second phone or tablet as the radio, with an app that plays a Bluetooth device | The app, and a way to feed it bytes | Not estimated | Not looked into |

**What macOS allows (a and b).** From Apple's pages [11, 12] unless marked:

- A program can publish its own services and advertise them, with short identifiers such as `FFE0`, and send notifications.
- **Advertising carries only a name and service identifiers**: 28 bytes, with 10 more for the name. No manufacturer data. A name
  such as `KSN-S16P-SIM` fits.
- **The address cannot be chosen**: Apple's page lists nothing to read or set it. What address a phone sees, and whether it
  changes over time, is not known.
- **The Mac adds services of its own**, and after connecting a phone may see the Mac's own name, not the advertised one. This is
  from search summaries of Apple's forum only; the pages did not open. If so, **WheelLog's exact match would fail** against a Mac,
  and KingSong's older app would not mind: it only looks for `FFE0` and `FFE1` and takes the name from the scan.
- macOS asks the user once to let the program (or the terminal it runs in) use Bluetooth (general knowledge).
- Speed is not a concern: 375 bytes a second is about 19 small notifications a second. The helper must wait for the system's
  "ready" signal when a notification is refused (general knowledge).

## 4. Timing
- **The radio link itself does not depend on the simulator's speed.** Connecting, finding the services and switching
  notifications on are answered by the helper or the board, in real time. The older app's limits (10 s to connect, 3 s for
  each step; read) apply to those.
- **A slow simulator makes the wheel's data slow.** In a browser the live ride ran at 0.2 to 0.4 of real speed when it was
  measured ([simulator.md](simulator.md#recordings-and-the-3d-view)); in Node a riding board ran at about twice real speed, and
  the runs for this page at 0.6 to 0.8 on a busy computer. At 0.3 a status message comes every 1.7 s, not every 0.5 s, and an
  answer to a command takes three times as long. The apps' code that was read has no time limit for these messages. Whether
  an app shows "connection lost" when they are sparse was not tested. The speed work on other branches may change these figures.
- **Faster than real time** needs a brake: the helper or the engine must hold the wheel's time to the clock, or the phone sees
  too many messages.
- **What the engine needs.** Out: the serial line already calls `sent(byte)` for every byte; collect bytes into messages (a pause
  ends one) and pass each on, cut into pieces of 20 bytes for the long ones. In: `board.phone(bytes)` already feeds the line;
  feed each write whole, wait at least 2 ms of the wheel's time before the next, and never feed part of one. And answer the name
  question (`BC 01 00 00 13 00`), or ignore it; the status messages do not depend on it (run).

## 5. Recommendation
1. **Smallest experiment.** A helper in Swift that advertises `KSN-S16P-SIM` with `FFE0` and `FFE1`, answers `9B` and `63`
   from a recording, and repeats recorded status messages. **Built: see [section 6](#6-the-first-experiment-a-helper-that-replays-a-recording).**
   Look at it first with a general Bluetooth scanner app on the phone: that shows the name and the full list of services a Mac
   presents, which settles the questions above with no wheel app involved. Then try a wheel app and see whether it shows a speed.
2. **If an app accepts it:** way b (Node, live simulator), then way a (the page's worker).
3. **If the Mac's extra services or name spoil it:** way c, an ESP32, which can present exactly what a module does.

**Needs the owner's approval:**
- Advertising and accepting connections over Bluetooth from this Mac, and the system's permission prompt.
- A real phone, and which app. A scanner app and a third-party wheel app send nothing to KingSong as far as we know; their own
  network use was not checked.
- KingSong's own app: only with the phone offline, or with the owner's clear consent to what it would report (section 1).
- Installing anything: not needed for the Swift helper; needed for bless, bleno, Bumble or an ESP32 toolchain. Buying a board for way c.
- Adding the helper to the repository, and whether the simulator's page should offer it.

## 6. The first experiment: a helper that replays a recording
The owner approved this step. It is in `sim/bluetooth/`:

| File | What it is |
|---|---|
| `record.mjs` | Runs controller 2.55 in the simulator with the motor, battery and rider models, and writes what the program sent to the phone during a 14 s ride to `recording.json` |
| `recording.json` | That recording: the answers to `9B` (model) and `63` (serial number), and 168 status messages with their times. The rider leans 4° forward for six seconds, then back; message `A9` shows up to 14.8 km/h. Simulated, with a made-up serial number; nothing is from a wheel |
| `Replay.swift` | The logic without the radio: what to answer, which recorded message is due when, cutting long messages into pieces of 20 bytes, and a queue for when the radio is full |
| `test/main.swift` | 47 checks of that logic and of the recording's shape. No radio |
| `helper/main.swift` | The Bluetooth device, with Apple's CoreBluetooth. It logs every step and every write from the phone |
| `run.sh` | Builds, tests and starts it with the Swift that comes with macOS |

**It behaves as controller 2.55 did in the simulator:** silent until the phone sends the model request, then the status messages
without further asking. With `--unasked` it starts them as soon as a phone switches notifications on, for an app that waits for the
wheel to speak first. It answers only `9B` and `63`; any other command is logged and gets no answer. It does not run the
simulator: the ride repeats every 14 s whatever the phone sends.

**What was run, on this Mac (macOS 26.7, Swift 6.3.3):**
- The tests pass: `sim/bluetooth/run.sh test`, 47 of 47. They were written before the logic.
- The helper was started once for 15 seconds. Its log: Bluetooth on after 3.5 s, service published, "Advertising as
  KSN-S16P-SIM", stopped by itself, 0 bytes sent. So macOS accepted the service and the advertising request without an error.
- macOS's answer to "may this program use Bluetooth" went from "not asked yet" to "allowed" in those 3.5 s. Whether a prompt
  was shown and answered, or the program that started the helper already had leave, could not be seen from here.
- **Not checked: whether anything is really on the air.** No phone or other device looked for it or connected, so no write,
  no notification and no real packet size were seen. A Mac cannot see its own advertising.

### Steps for the owner, with an iPhone
**On the Mac**
1. Bluetooth on. In a terminal, in this folder: `sim/bluetooth/run.sh start`. If macOS asks whether the terminal may use
   Bluetooth, allow it; if it was refused before, the helper says where to change that.
2. Wait for the line `Advertising as "KSN-S16P-SIM" ...`. Leave it running and keep the log in view. Ctrl-C stops it and takes
   the service away again.

**On the iPhone, first a general scanner.** nRF Connect for Mobile (Nordic Semiconductor) or LightBlue (Punch Through); both are
free in the App Store (seen in search summaries of their store pages only). Neither is a wheel app.
1. Scan. **Look for `KSN-S16P-SIM`.** Note the name shown, and whether service `FFE0` is listed in the advertising data. If the
   name is missing, look for this Mac's own name: see "What iOS hides" below.
2. Connect. **Write down every service shown, and the entries of each.** That list is what decides whether WheelLog's kind
   of exact match could ever work against a Mac. `FFE0` should hold one characteristic, `FFE1`, with read, write, write
   without response and notify.
3. Switch notifications on for `FFE1`. The helper's log should say `A phone switched notifications on ... takes up to N bytes`.
   Note N. Nothing should arrive yet.
4. Write these 20 bytes to `FFE1` as hex: `AA5500000000000000000000000000009B145A5A`. The log should show the write as
   `command 9B`. The first notification should be `AA 55 4B 53 2D 53 31 36 50 2D 30 32 35 35 00 00 BB 14 31 FD`
   (the text `KS-S16P-0255`). **After it, about ten notifications a second should keep coming**, each 20 bytes; the long
   battery pages come as several pieces.
5. Write `AA55000000000000000000000000000063145A5A`: one more notification, with the serial number
   `KSSE6100000000001` in it.
6. The log prints the bytes sent every five seconds, and how many pieces wait. A waiting count that keeps growing means the
   radio cannot keep up.

**Then a third-party wheel app.** How each picks out a wheel, as far as its code was read (on GitHub, not run):

| App | For iPhone | How it finds a KingSong wheel | For this test |
|---|---|---|---|
| EUC Planet [9] | A beta through Apple's TestFlight, by invitation link; iOS 15 or newer | Its scan list shows only names it knows: for KingSong `KS-`, `KS ` or `KingSong` at the start. **`KSN-` is not among them**; a "show all" switch lists everything. Once connected, a device with service `FFE0` (and without two other services) is treated as KingSong whatever its name. It sends the model request itself, then a small command about once a second | Start the helper with `--name KS-S16P-SIM`, or use "show all" |
| FreeWheel [13] | No store version found: built from its source with Xcode | Its code came from WheelLog. It first tries WheelLog's exact lists of services; if none fits it goes by the name, and a name that starts `KS` is KingSong. It takes the name iOS gives, which may be the Mac's own | Either name. Needs Xcode and an Apple developer set-up on the owner's side |
| DarknessBot | In the App Store (search summary only); lists the S16 among its wheels | Not known: its code is not public | Try both names |

- **What should appear:** model KS-S16P, version 2.55, about 79.5 V, a speed that rises to about 15 km/h and falls again,
  every 14 seconds. If the app connects and stays empty, start the helper with `--unasked` and try again.
- These apps may use the network for their own purposes (maps, accounts). That was not checked.

**KingSong's own app: only with the phone offline.** Aeroplane mode on, then Bluetooth back on, Wi-Fi and mobile data off, and
not logged in. Otherwise it would report this made-up wheel, and where the phone is, to KingSong (section 1). That was read in
the Android versions; **KingSong's iPhone app was not read at all**, so what it sends, and whether it works offline, is not
known. The safest choice is not to use it for this test.

**What iOS hides, and why it matters here**
- **No address.** An iPhone app never sees a Bluetooth address, only an identifier that iOS makes up for each device [15]. So
  this test cannot show which address a Mac presents, or whether an app checks one. That needs an Android phone.
- **Two names.** A device has the name it advertises and the name in its own data. If iOS knows both, an app is given the
  second [14]. For a Mac that is likely the computer's name, not `KSN-S16P-SIM`; an iPhone that has met this Mac before may
  show it from the start. An app that goes by the name could then miss the wheel. What really happens is for this test to show.
- **iOS remembers** a device's name and its list of services. After a change to the helper, switch Bluetooth off and on
  on the iPhone, or the old ones may be shown (general knowledge; a search summary of the nRF Connect store page says the same of that app).

**What to report back:** the name before and after connecting, the full list of services, N, whether the notifications
kept coming, and what each wheel app did. With that, "What a Mac presents to a phone" below can be answered.

## How to repeat
- `node sim/bluetooth_line.mjs` runs 2.55 in the simulator, prints what section 1 reports, and exits with 1 if it differs. It
  needs the decrypted controller file and takes about four minutes.
- `node sim/bluetooth/record.mjs` makes the recording again (needs the same file; under a minute).
- `sim/bluetooth/run.sh test` builds and runs the helper's tests. No radio, no controller file.
- None of these is part of `verify.py` yet: full runs were on hold when this was written.

## Not known
- Which Bluetooth module the S16 Pro has, what it answers to `BC ... 13`, what it adds to the name, and what `AT+ULKTE` is for.
- What starts the status messages for WheelLog on a real wheel, since WheelLog waits for a first message and 2.55 sends none
  unasked. The module may send something when a phone connects. A helper can simply send `9B` itself.
- The full list of services and their entries on a real S16 Pro, and its advertising data. WheelLog's three lists are for
  KingSong wheels in general.
- What a Mac presents to a phone: its address, extra services, and the name after connecting. The helper exists; the owner's
  test with an iPhone (section 6) should give the services and the name. The address needs an Android phone.
- Whether the helper's advertising is really on the air, and whether it keeps up with ten notifications a second.
- What KingSong's iPhone app does. Only the Android versions were read.
- How EUC World, DarknessBot and KingSong's newer app pick out a wheel when scanning, and whether any of them checks the address.
  EUC Planet and FreeWheel were read: see section 6.
- Whether any app gives up when messages come more slowly than on a real wheel.
- Whether a real wheel's Bluetooth link keeps strangers out (also open in [updates.md](updates.md)).
- How the real module cuts the long battery pages into packets.
- Whether KingSong's newer app works with the phone offline.
- Versions other than 2.55 were not run for this page.

## Source
Our own reading of KingSong's controller 2.55 and of both versions of its app, and runs in the simulator. The numbers below are
this page's; the second number is the one in [sources.md](sources.md). All were opened on 2026-12-26.

- [1] [Web Bluetooth, draft specification](https://webbluetoothcg.github.io/web-bluetooth/), read as its
  [source text](https://raw.githubusercontent.com/WebBluetoothCG/web-bluetooth/main/index.bs), first third only ([41])
- [2] [Communicating with Bluetooth devices over JavaScript](https://developer.chrome.com/docs/capabilities/bluetooth), Chrome for Developers ([43])
- [3] [WheelLog for Android](https://github.com/Wheellog/Wheellog.Android): `WheelData.java`, `BluetoothService.kt`,
  `Constants.kt`, `KingsongAdapter.java`, `bluetooth_services.json` ([47])
- [4] [Web Bluetooth API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Bluetooth_API), MDN ([42])
- [5] [Advertisement / Beacon Broadcast Support, issue 231](https://github.com/WebBluetoothCG/web-bluetooth/issues/231) ([44])
- [6] [bless](https://github.com/kevincar/bless) ([48])
- [7] [bleno, the abandonware copy](https://github.com/abandonware/bleno) ([49])
- [8] [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) ([51])
- [9] [EUC Planet, KingSong protocol](https://github.com/eried/eucplanet/blob/HEAD/docs/protocols/kingsong.md) ([7])
- [10] [Bumble](https://github.com/google/bumble) ([50])
- [11] [startAdvertising(_:)](https://developer.apple.com/documentation/corebluetooth/cbperipheralmanager/startadvertising(_:)), Apple ([45])
- [12] [CBPeripheralManager](https://developer.apple.com/documentation/corebluetooth/cbperipheralmanager), Apple ([46])
- [13] [FreeWheel](https://github.com/nathan234/FreeWheel): `WheelTypeDetector.kt`, `BleManager.ios.kt`, and its front page ([6])
- [14] [CBPeripheral, name](https://developer.apple.com/documentation/corebluetooth/cbperipheral/name), Apple ([52])
- [15] [CBPeer, identifier](https://developer.apple.com/documentation/corebluetooth/cbpeer/identifier), Apple ([53])

For [9], the code was read as well as the protocol page: `WheelNames.kt`, `CompositeWheelAdapter.kt`, `KingsongAdapter.kt` and `IosScanPorts.kt`.
