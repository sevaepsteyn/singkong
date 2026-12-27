# Could the simulated wheel speak real Bluetooth?

A study, and what came of it: could a phone app connect to the [simulator](simulator.md) as if it were an S16 Pro? Sections 1
to 5 were written before anything was built. Since then:

- [A helper program](#6-the-first-experiment-a-helper-that-replays-a-recording) makes this Mac a Bluetooth device and replays a recording.
- **KingSong's own iPhone app found it, connected, and showed the recorded ride** (2026-12-26, the owner's test:
  [section 7](#7-the-owners-test-with-kingsongs-iphone-app)).
- [The live simulator now runs behind the helper](#8-the-live-simulator-behind-the-helper): the phone talks to KingSong's
  controller program itself. No phone has connected to that version yet.

Nothing was installed, and nothing in this project contacted KingSong's servers. The phone in the owner's test was online, so
KingSong's app may have: see section 7.

**In short: yes, and with a Mac as the radio, but not from the web page alone.** A web page cannot be a Bluetooth device. A small helper
program on the Mac, or a small radio board, has to be the radio. The simulator already has the other half: KingSong's program
talks to its Bluetooth part over a serial line, and the simulator gives us both ends of that line. A third-party app is the
safe choice of app, because KingSong's own app reports to KingSong. The largest risk was whether an app accepts a Mac as a
wheel; KingSong's iPhone app did.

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
  `AT+ULKTE` every 2.4 s, up to 20 times. It takes a phone's commands all the same while nothing answers
  ([run in all 20 versions](controller/reference.md#settings-from-the-app)). What that text does is not known; it is likely meant for another kind of module.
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

- **What should appear:** model KS-S16P, version 2.55, 84.5 V falling to about 84 V, a speed that rises to about 15 km/h
  (9 mph) and falls again, every 14 seconds. (An earlier version of this page said about 79.5 V. That was wrong: it came from a
  run without the battery model.) If the app connects and stays empty, start the helper with `--unasked` and try again.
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

## 7. The owner's test with KingSong's iPhone app
On 2026-12-26 the owner connected KingSong's own iPhone app to the replay helper. This is **the owner's report**: two screenshots
and the helper's log of 360 seconds with three connections, as the coordinator of this work read them out. We did not see
them ourselves.

**What it showed**
- The app's "Add Device" list showed `KSN-S16P-SIM` with a KingSong logo. So in the scan list an iPhone app got the advertised
  name, not the Mac's own, and a name that starts `KSN-` is accepted.
- It connected, titled the page `KS-S16`, and showed 9 mph, 84.50 V, -0.92 A and a 100 % battery. All three numbers are in the
  recording's `A9` messages: bytes 4-5 reach 1483 (14.83 km/h, 9.2 mph), bytes 2-3 are 8450 at most, bytes 10-11 run from
  -1.45 to +5.55 A.
- The phone took up to 512 bytes in one notification. The helper sent about 375 bytes a second with nothing left waiting.
  So a Mac's radio keeps up.
- Its lock button was drawn highlighted. Nothing the helper sent says anything about a lock that we know of, and the app did not
  send the lock-state request (`5E`). What the highlight means is not known.

**What it settles:** a Mac passes as a wheel for KingSong's iPhone app; the helper is on the air; the recording's messages are
understood by a real app. **What it does not:** the list of services a Mac shows (no scanner app was used), anything about the
address (an iPhone app never sees one), any third-party app, and any Android app.

**What the app may have told KingSong.** The phone was online. In the Android versions the app sends the wheel's Bluetooth
address, then the serial number with the phone's position ([section 1](#kingsongs-server-and-how-to-keep-away-from-it)).
The iPhone app's code was not read, so whether it did is not known. If it did, the serial number was the recording's
`KSSE6100000000001`, the model text `KS-S16P-0255` and the name `KSN-S16P-SIM`. That serial number has the form of a real one,
and we cannot show that no wheel carries it. **The recording and the live wheel now use `KSSE61SIMULATED00`,** which keeps the
start the controller insists on (`KSSE6` and a digit) and is plainly not a factory number. 2.55 accepts it and balances (run).

### What KingSong's iPhone app writes
All writes were 20 bytes. Some end `14 5A 5A` as in [app.md](app.md#bluetooth-messages). The others carry a sub-command in
byte 17 and a checksum in bytes 18-19: CRC-16 with polynomial 1021 over bytes 2 to 17, high byte first. We recomputed eight of
the logged messages and all fit; it is the checksum of [the battery commands](controller/reference.md#commands-passed-on-to-the-battery).

The last column is what controller 2.55 answered in the simulator, with a pack on each battery line, when the same bytes were
written through the bridge of section 8 (run; `sim/bluetooth/test/bridge.test.js` checks the main ones).

| Write | What it is | 2.55's answer in the simulator |
|---|---|---|
| `9B`, twice at each connection | Model request | `BB` with `KS-S16P-0255`; the status messages start |
| `63`, about 11 times in half a second | Serial number request | `B3` with the serial number |
| `45` | Is a connection password set? | `46`, all zero |
| `F9` sub `01` with `01 00`, year (two bytes), month, day, hour, minute, second | Sets the controller's clock. Not in our pages before | None. A read a moment later gives the new time |
| `F9` sub `01`, empty | Reads the clock | `F9 01` with the date and time, counting on |
| `F9` sub `23`, empty | Not known | `F9 23` with `F7 3F F7 3F` |
| `E5`, `E6` | Version of battery 1 and 2 | The pack's text, `KSS16+A-3062-2.19` |
| `E1`, `E2` | Serial number of battery 1 and 2 | An empty answer: the simulator's pack has none |
| `E3`, `E4` sub `B2` with year (one byte), month, day, hour, minute, second | Date and time to the batteries | None |
| `E3`, `E4` sub `BE` (with 1 and with 2), sub `B1` | Battery commands on our list of those allowed while moving | None |
| `74`, `75` sub `01` with the text `654321` | The batteries' unlock code, which is fixed and public | `74 01` and `75 01` with `01 00 01`: taken |
| `74`, `75` sub `D1` | A battery read that needs that unlock | None |
| `8A` with 8; with 10 | Settings reads, by number | Echo with a value (100 for 8); a plain echo for 10 |
| `1B` with `BB`; with 2 | In the newer Android app's list; not studied | A plain echo |
| `54` | Headlight mode read | `54` with a value |
| `00`, once a second for as long as it is connected | A keep-alive; EUC Planet's code [9] sends one too | None |

- **The app sends the batteries' unlock code at every connection, unasked,** and sets the date and time on the controller
  and on both batteries.
- It asks each unanswered question five times, 0.3 s apart, and goes round the list again for as long as it is connected.
- It sent no lock, password or update command in this session.
- "None" in the simulator is not "none on a wheel": the simulator's battery pack answers only some commands.

## 8. The live simulator behind the helper
`sim/bluetooth/run.sh live` runs KingSong's controller program in Node in real time, as the page's worker does, with the motor,
the battery, a pack on each battery line, the display and a rider. Its Bluetooth line goes to the phone through the helper.

| File | What it is |
|---|---|
| `bridge.js` | Joins the controller's serial line 1 to a radio. Out: gathers the controller's bytes into messages, cut where the line goes quiet. Plays the Bluetooth module: answers the name question, and keeps that talk from the phone. In: feeds the phone's writes whole, one at a time, 10 ms of the wheel's time apart, through `inbox.js`: in the page, the App settings panel's commands go through the same queue. Holds back command `70`. No Node needed, so a page can use it |
| `live.mjs` | The wheel, the clock, the keys, and the pipe to the helper |
| `helper/main.swift --pipe` | The helper as a plain radio: the phone's writes come out as lines `write <hex>`, lines `send <hex>` go to the phone in pieces of 20 bytes. It stops when the other program closes the pipe, so it is never left on the air |
| `test/bridge.test.js`, `test/live.test.js`, `test/fake-helper.mjs` | 13 checks of the bridge, three of them with controller 2.55, one being the iPhone app's opening writes; and the whole live program against a stand-in for the radio |

**The link between Node and the helper is a pipe:** Node starts the helper and talks to it over its input and output. No network
port is opened, so nothing else on the computer can reach it.

### Steps for the owner
1. In a terminal, in this folder: `sim/bluetooth/run.sh live`. It builds the helper, starts the wheel (about half a minute
   the first time) and says `On the air as "KSN-S16P-SIM"`.
2. Connect with the phone app as before.
3. Ride with the keys: **up and down** lean the rider forward and back, a degree a press, up to 8°; **space** stands
   straight; **left and right** tip to the side; **l** lifts the wheel by the handle or puts it down; **p** holds the power
   button for two seconds; **s** stands a fallen wheel up; **q** stops everything.
4. Or `sim/bluetooth/run.sh live --script`: the rider leans by itself, to 12 to 18 km/h and back, every 14 seconds.
5. The bottom line shows the time, speed, lean, battery voltage, what the wheel is doing, `real time` or `SLOW ×0.6`, and
   the phone's writes and the bytes sent. The helper's own log, with every write, is in `sim/bluetooth/build/helper.log`.
   For the replay, `run.sh start` now writes that file too.

**What the app should show:** the speed on the bottom line (the app's is the controller's own reading, in the app's units);
84.5 V at rest, a little less while speeding up and back up while braking; current that follows the lean; the model, the
serial number `KSSE61SIMULATED00`, both batteries' version; and real answers when a setting is changed. Lifting should stop
the motor. The app's power button should switch the wheel off when it stands still (bottom line: `switched off`); `p` switches
it on again.

**Commands that matter, and what the bridge does with them**
| From the phone | What happens |
|---|---|
| `70`, start a controller update | **Held back** and reported on the screen. The real chip would restart into its bootloader, which the simulator does not have. `--all-commands` lets it through |
| Lock, unlock, passwords (`41` to `47`, `5D`, `5E`) | Passed on. They act on the simulated wheel only. KingSong's server can make the app do this by itself ([app.md](app.md#kingsong-can-lock-a-wheel-through-the-app)) |
| Power off (`40`) | Passed on; the wheel switches off when stopped |
| Settings, speed limits, calibration, factory reset | Passed on. The controller writes them to its flash, which here is memory |
| Battery and display updates, battery commands | Passed on to the simulated pack and display, which ignore most of them. Not tried |

Everything the phone changes is gone when the program stops: each start begins from the same new wheel. No file is written
but the helper's log.

**What was run:** the tests above pass. The live program ran with the real helper for 8 seconds: on the air, wheel riding in
real time, stopped cleanly, nothing left running. **Not checked: a phone connected to the live version.**

**If the simulator cannot keep up.** On this Mac it ran at real time with the scripted rider. On a busy computer the wheel's
time runs slower than the clock; the bottom line says `SLOW ×0.5`. The phone then gets each kind of status message once a
second, not twice, and sees the ride in slow motion; answers still come within a few hundredths of a second. The radio link
itself is the helper's and is not slowed. KingSong's iPhone app repeats a question after 0.3 s, so below about a tenth of
real speed it would start asking twice.

### Design note: the page's worker in place of Node
Built since, a little differently: see [section 12](#12-the-wheel-in-the-3d-page-behind-the-radio). The note is kept as it was written.
A page cannot start a program or open a pipe; it can open a WebSocket to this computer.

- **How:** the helper gets a third mode that listens on `127.0.0.1` only and speaks the same lines (`write`, `send`,
  `subscribed`) over a WebSocket. Apple's network library, which is on the Mac already, can do this. The page's worker imports
  `bridge.js` as it is, makes a `Bridge` at each power-on, opens `ws://127.0.0.1:<port>` and passes lines both ways. The page
  gets a switch and a line of status. The owner starts the helper by hand first.
- **Needs:** about a hundred lines of Swift, thirty in `sim/web/worker.js`, a little in the page, and tests with a stand-in
  socket. Workers can open WebSockets (general knowledge; not tried here).
- **Risks:**
  - Any page open in a browser on this computer could connect to that port and talk to the phone. The helper should accept
    only the simulator page's origin and a one-time word shown when it starts.
  - The page is served over plain `http` from this computer, so `ws://` is allowed. From an `https` page some browsers refuse it.
  - The browser ran the simulator at 0.2 to 0.4 of real speed when it was last measured, and slows pages that are not in
    front. The phone would see slow motion. The speed work on other branches may have changed this.
  - Two things would then drive one radio if Node's version is also running; the helper should take one at a time.

## 9. The audit log
Every write a phone makes to the simulated wheel is written down, in both `run.sh start` (the replay) and `run.sh live`.

- **Where:** `sim/bluetooth/log/audit.jsonl`. Git ignores the folder. Each run adds to the file; nothing empties it, and a
  rebuild does not touch it (the helper's own log, `build/helper.log`, is still started anew by each run).
- **What a line is:** one JSON record. A run starts with a `session` record and ends with an `end` record that counts the
  writes. A write looks like this (from the test run with a stand-in phone, shortened):

      {"time":"2026-12-27T02:11:40.123Z","wheel":4.44,"session":"20261227021135817","phone":1,"event":"write",
       "bytes":"aa 55 00 … 00 63 14 5a 5a","command":"63","sub":null,"name":"Read the serial number","fields":"",
       "changes":null,"bridge":"passed","answer":[{"kind":"B3","bytes":"aa 55 4b 53 53 45 … b3 44 30 30","after":0.02}],"count":1}

  - `time` is the clock on the wall; `wheel` is the seconds the simulated wheel has lived in this run. The replay has no
    wheel, so it gives `run`, the seconds since it started.
  - `phone` is a number: 1 for the first phone seen in the run. The identifier that macOS gives for a phone is in no line of
    this log, nor in the helper's own log.
  - `name` and `fields` say what the command is, from [app.md](app.md) and [controller/reference.md](controller/reference.md),
    or "Not known". `changes` says what it changes: `lock`, `password`, `settings`, `clock`, `battery`, `power-off`, `reset`,
    `update`, `serial number`, `calibration`, `sound`, `test mode`, `not known`, or nothing for a question.
  - `bridge` is `passed`, `held` (the bridge did not pass it on: `70`), or `replay`. A write that is not a 20-byte command has
    `malformed` with the reason, and is still passed on.
  - `answer` lists what the controller sent back that belongs to the write: the kind, the bytes, and how long after. If
    nothing came it says `none in 0.5 s`; for a held write, `not passed on`. The status messages that come twice a second are
    only counted (`status` in the `end` record). Any other message from the wheel that answers no write gets a line of its own.
- **Folding:** the same question, from the same phone, unanswered, many times in a row becomes one line with `count` and
  `until` (at most 100 in one line). KingSong's iPhone app writes an empty command every second; this keeps that readable.
  Anything that changes the wheel or may, anything answered, held or malformed, always has its own line.
- **Other events:** `subscribed` (a phone switched notifications on; with the most bytes it takes in one), `unsubscribed`,
  `read`, and in the live wheel `power-on` and `power-off`. **macOS does not tell a program when a phone connects or
  disconnects,** only these (Apple's page on the peripheral manager, source [10], lists no such call). A phone that connects
  and does nothing leaves no line.
- **Reading it:** `sim/bluetooth/run.sh log` prints the sessions, the commands by kind with how often each was written and
  answered, and in full every write that changes the wheel or may. `--last` gives only the last session.
- **How it is checked:** `sim/bluetooth/test/audit.test.js` (the decoding and the records, with the 28 writes of the owner's
  iPhone test as the example), `live.test.js` and `replay.test.js` (both programs with a stand-in for the radio).
- **Not checked:** the log with a real phone. The helper was started for a few seconds in both modes after the change; it
  advertised, and the log got its session lines.

## 10. What a phone's commands change, and what survives
All of this was run on controller 2.55 in the simulator, through the bridge, with the display and both packs
(`sim/bluetooth/test/survives.test.js`). Nothing was tried on a wheel.

- **There is no EEPROM chip in our model, and none is needed.** KingSong's program keeps everything in the controller chip's
  own flash, above the program. The simulator models that flash and the chip's rules for writing it
  ([simulator.md](simulator.md)); `board.flash()` gives a copy of all of it. Whether a real board has another memory chip is
  not known; the program does not use one for these things.
- **The settings are one block of 272 bytes, kept twice:** at `0803C000` and `0803C800` (read: `0801881c` writes a copy and
  adds a sum of the block; `080187ac` writes both and reads them back; `080186e8` loads one; `08018e88` chooses at power-on).
  In it, counted from the start of the block: the three alarm speeds and the tilt-back speed at `4E`, the serial number at
  `62`, the lock at `90`, the connection password at `92` (four characters as plain text; `FF FF FF FF` means none), the idle
  time before power-off at `A0`, the speed password at `A6`.
- **A change is saved at once.** After a command that changes a setting, both copies were different within a second, and
  only those two pages. Questions (`5E`, `45`, `98`, `3F`, `99`, `63`) changed no byte.

| Command | What it did | Answer | Flash |
|---|---|---|---|
| `85` alarms 20, 25, 30, tilt-back 35, with the speed password | Alarms changed | `A4` | Both copies, at `4E` |
| `3F` set 900 s | Idle time changed from 600 | `3F` | Both copies, at `A0` |
| `5D` lock | Locked; `5E` then says so | `5F` | Both copies, at `90` |
| `41` set password `1234` | Password set | `43` | Both copies, at `92` |
| `40` switch off | The wheel switched off | none | Two bytes at `0803A000`; the settings not touched |
| `66` factory settings | Alarms 18, 19, 20 and 20 again; idle time 600 s; lock off; no password. The serial number stayed. The wheel stayed on | none | Both copies; `0803A000` erased; 20 bytes added in `0803E000` and in `0803F000` |

- **All of it survives a power-off.** After `40` and a new start from the same flash the wheel was still locked, the idle
  time and alarms were as set, and the password was asked for: until the phone logged in (`44`), `5E` got no answer.
- **Factory settings puts the lock back to off, because the lock is one of the settings** (run; read: `0800d938` calls
  `080188d8`, which writes the defaults, and `08016134`, which erases `0803A000`). No reply to a challenge is needed for
  `66`, as it is for unlocking with `5D`. On a wheel with a password the phone must have logged in first: before that the
  controller handles only `9B`, `44` and `45` (read, `08010380`).
- **Other pages the program writes:** `0803A000` at power-off and `0803E000`, `0803F000` after a reset. What they hold was not
  worked out. Pairs of pages (`0803B000`/`0803B800`, `0803E000`/`0803E800`, `0803F000`/`0803F800`) start with a mark `EEEE`
  or `0000` (read, `0800a5a4`). That is how ST's example code for keeping values in flash marks its
  pages, so likely the program uses it; ST's note was not opened.

### Keeping the wheel between runs
- **Off unless asked for.** `sim/bluetooth/run.sh live` starts every run from the same new wheel: serial number
  `KSSE61SIMULATED00`, not locked, no password. So nothing an app does can leave the simulated wheel locked or behind a
  password the next time. This is the safer choice while KingSong's app, which can lock a wheel on its server's word
  ([app.md](app.md)), is being tried.
- **`--keep`** saves the chip's flash when the run ends and when the wheel switches off, to
  `sim/bluetooth/state/wheel-v255.bin`, and the next run with `--keep` starts from it. **`--keep --fresh`** throws the kept
  file away first. A run without `--keep` neither reads nor changes the file. The audit log's `session` line says which it was.
- **The file holds KingSong's program** as well as the settings. Git ignores the folder; do not add it.
- Inside one run, the power button (`p`) already carried the flash over: that has not changed.
- Checked in `live.test.js`: an idle time set in one run is there in the next with `--keep`, and not without it or with `--fresh`.

## 11. A firmware update from the phone
What would happen if an app tried to update the simulated wheel. **Nothing can be flashed: the simulator has no bootloader,
and that is the part that takes a file.** A bootloader for the controller or display would be a later stage of
[the plan](real-parts-plan.md); KingSong does not publish either. Every attempt is in the audit log in full, never folded.

| Part | What starts it | The bridge | What the simulated wheel does (run, 2.55) |
|---|---|---|---|
| Controller | `70` (read in the older app: `updateFirmware`; in the controller: `08010350`, only when stopped) | **Holds it**, says so on the screen, logs it | If passed (`--all-commands`): writes the mark `55AAAA55` at `0803D000`, does not answer, and goes on running. At the next start the program erases the mark and runs as usual |
| Battery | `7A` with a checksum; step `10` starts a file (read in `08010350`; the commands of KingSong's apps for it were not read) | Passes it | Answers `7A` step `30` and notes the start at `08020800` in its own flash, where it keeps the file. It would send a whole file on to the packs; the model packs do not take one |
| Battery, older way | `E3` / `E4` with battery command `FF`, argument `50` ([controller/reference.md](controller/reference.md#commands-passed-on-to-the-battery)) | Passes it | Nothing came back; no flash changed. The model pack has no update mode |
| Display | `1D` with a checksum; step `10` becomes the display's `B0` (read in `08010350`; [display](display/reference.md#update-entry)) | Passes it | Nothing came back; no flash changed. The model display does not answer `B0` |

- **What KingSong's older Android app would do after a held `70` (read, not tried):** it writes `70` once, then waits for the
  letter `C` from the wheel, which is how a YMODEM receiver asks for a file (`DeviceUpdateViewModel`, `BleFirmwareUtil`).
  Nothing in those two places repeats the `70` or gives up after a time. So the app would likely sit at the start of its
  progress window until it is closed. Before that it must download the file from KingSong's server, which a phone that is
  offline, as it should be for these tests, cannot do.
- **The newer Android app and the iPhone app:** their update code was not read. Whatever they write is logged.
- **If `70` is passed on a real wheel,** the bootloader would presumably find the mark at the next start and wait for a file
  ([updates.md](updates.md)). The simulator starts the program directly, so the mark does nothing here.
- The program sets a flag in memory after writing the mark (`20000502`). What reads it was not found; the simulated chip did
  not restart in the six seconds watched.

## 12. The wheel in the 3D page, behind the radio
The phone app can talk to the same wheel that the [3D page](simulator.md) shows and rides, in place of the separate wheel of
`run.sh live`.

### Steps for the owner
1. Serve the page as usual, to this computer only: `python3 -m http.server 8000 --bind 127.0.0.1` in the top folder.
2. In another terminal: `sim/bluetooth/run.sh page`. It builds and starts the radio, and prints an address like
   `http://localhost:8000/sim/web/#radio=8377.` followed by 32 letters and digits. `--page URL` if the page is served elsewhere,
   `--port N` for another port than 8377.
3. Open that address. When the ride has started, switch on **Phone link** in the Controls panel. (The part after `#radio=` is
   the key; it can also be pasted into the box beside the switch.) The line under it should say "On the air as KSN-S16P-SIM".
4. On the phone, **offline as before**, connect the app. The line then says "A phone is connected" with the writes and bytes each way.
5. Ctrl-C in the terminal stops the radio. Switching the link off, a new ride, or closing the page ends the session; the radio
   stays on the air until the terminal's program stops.

### How it is put together
- **The radio side** is `sim/bluetooth/page.mjs`, a small Node program. It starts the Swift helper as `run.sh live` does and
  passes the helper's lines to and from one WebSocket. No package is used: the few frames it needs are in `websocket.mjs`.
  The Swift helper is unchanged, so there is still one program that touches Bluetooth.
- **The wheel's side** is `sim/bluetooth/link.js`, in the page's worker (`sim/web/worker.js`). It puts `bridge.js` between the
  controller's serial line 1 and the socket, exactly as `live.mjs` does, and makes the audit log's records.
- **The same rules as the live wheel:** `70` is held back and the page says so; every write is in the audit log, in a session
  marked `"mode":"page"` (the worker makes the records, the relay adds them to the file); the page's wheel now always has the
  serial number `KSSE61SIMULATED00`. **The page keeps nothing:** a new ride is a new wheel. There is no `--keep` for the page.
- **A write while no page is connected** cannot reach a wheel. The relay logs it itself, as `"bridge":"no page"`.
- **In the Architecture panel** the phone's box changes from "not connected" to "Phone app, by this computer's own radio",
  in a kind of its own, "Real, outside the simulator": the app and the radio are real things, not ours and not modelled.
  It lights with the bytes the phone writes and gets. Serial line 1 says that our bridge stands where the module would.
- **For other parts of the page:** `Radio` in `sim/web/radio.js` calls `changed(on)` when the helper comes or goes. A simulated
  phone in the page (planned on another branch) should stand aside there while a real one is connected.

### Who can reach the socket
A socket on this computer can be tried by any web page open in any browser here, so the relay checks four things before it
accepts one (`websocket.mjs`, `test/websocket.test.js`, `test/page.test.js`):

- **It listens on `127.0.0.1` only,** so no other computer can connect.
- **The `Origin` header must be a page served from this computer** over plain http (`localhost`, `127.0.0.1` or `[::1]`, any
  port). A browser sets this header itself; a page cannot forge it. A page on the internet is refused.
- **The `Host` header must be this computer's own name,** which stops a page elsewhere that makes the browser look this
  computer up under its own domain name.
- **The token must be this run's:** 32 letters and digits made anew at each start. So another page served from this computer
  (any local development server) cannot connect without the key.
- **Only one page at a time;** a second is refused while the first is connected.

What is left:
- **Another program on this computer** is not a browser: it can send any `Origin`. It still needs the token, which is shown in
  the terminal and is in the page's address (after `#`, which the browser does not send to the page's server).
- **Whoever connects can make the radio send any bytes to a connected phone, and add lines to the audit log.** It cannot
  run anything, and cannot read files: the relay takes only `send` with bytes and `log` with one JSON record.
- The link is plain `ws://`, not encrypted; it never leaves this computer. A page served over `https` may not be allowed
  to open it. Not tried.
- The worker only ever opens `ws://127.0.0.1:` with a port and token from a well-formed key, so a made-up key cannot send it elsewhere.

### What the owner should see
Run in the page's own worker with a stand-in for the socket (`test/worker-link.test.js`), controller 2.55:

| The phone does | In the page |
|---|---|
| Connects, and the app opens (the 28 writes of section 7) | "A phone is connected", counts rising; the Architecture panel's phone box lit; speed and voltage in the app follow the ride |
| Locks the wheel (`5D`) **while it is lifted** (Lift switch) | The padlock on the Display panel; the motor stays off |
| Locks the wheel while someone rides it | Nothing: the lock was not taken with the motor on (run; watched for a minute of the wheel's time) |
| Starts a controller update (`70`) | "Held back, not passed to the wheel: 70" in the link's line; the wheel goes on |
| Switches the wheel off (`40`), when stopped | "Switched off", and the wheel is held as after the power button |

- **Lights and horn: not checked in the page.** In a short run without a rider, the headlight command (`53`) changed nothing
  the page shows, and the beep command (`88`) did not move the beeper's pin; [app.md](app.md) says `88` plays a voice
  message when the voice is on. Whether the page's display or sound shows either was not looked at.
- **Tried in a browser (Chrome, 2026-12-26), with the real helper and no phone:** the page took the key from its address,
  the switch brought "On the air as KSN-S16P-SIM", the relay said the page was connected, the phone's box changed in the
  Architecture panel, the audit log got the session and, on switching off, its end. **Not tried: a phone.**

### Slow motion
- **The bridge's pacing holds at any speed,** because it is counted in the wheel's time: a write still gets the line to
  itself with a pause after it. Run under a heavy load in Node (the worker at about a third of real speed): the opening
  writes were answered as at full speed.
- **The phone sees the wheel's time stretched.** At half speed the status messages come once a second and an answer takes
  twice as long. KingSong's iPhone app repeats a question after 0.3 s (section 7), so much below a tenth of real speed it
  would ask twice. The radio link itself does not slow down.
- **A page in a background tab** may be slowed by the browser. How much a worker is slowed was not measured.

## How to repeat
- `node sim/bluetooth_line.mjs` runs 2.55 in the simulator, prints what section 1 reports, and exits with 1 if it differs. It
  needs the decrypted controller file and takes about four minutes.
- `node sim/bluetooth/record.mjs` makes the recording again (needs the same file; under a minute).
- `sim/bluetooth/run.sh test` builds and runs the helper's tests. No radio, no controller file.
- `node --test sim/bluetooth/test/` runs the bridge's and the audit log's tests, and the live program and the replay against a stand-in radio (about two minutes).
- `node --test sim/bluetooth/test/survives.test.js` runs section 10 and the table of section 11 (about twenty seconds).
- Section 12: `websocket.test.js`, `link.test.js`, `page.test.js` and `worker-link.test.js` in the same folder; the page's control in `sim/web/test/radio.test.js`.
- `tools/verify.py` runs the tests, as "Bluetooth helper" and "Simulator engine: Bluetooth, ...".

## Not known
- Which Bluetooth module the S16 Pro has, what it answers to `BC ... 13`, what it adds to the name, and what `AT+ULKTE` is for.
- What starts the status messages for WheelLog on a real wheel, since WheelLog waits for a first message and 2.55 sends none
  unasked. The module may send something when a phone connects. A helper can simply send `9B` itself.
- The full list of services and their entries on a real S16 Pro, and its advertising data. WheelLog's three lists are for
  KingSong wheels in general.
- What a Mac presents to a phone: its address, extra services, and the name after connecting. KingSong's iPhone app took it
  for a wheel (section 7), but nobody has looked with a scanner app. The address needs an Android phone.
- What KingSong's iPhone app sends to KingSong, and whether it did in the owner's test. Only the Android versions were read.
- What `F9` sub `23` is and what the display answers to `1B` on a wheel (the controller passes `1B` on to the display: read, `08010350`), what the app's highlighted lock button means, and what a real wheel answers where the
  simulator gave nothing (section 7).
- Whether a phone works with the live simulator (section 8) or with the page (section 12), and whether a third-party app accepts the helper.
- What the headlight and beep commands show in the page, and how much a browser slows a worker in a background tab.
- How EUC World, DarknessBot and KingSong's newer app pick out a wheel when scanning, and whether any of them checks the address.
  EUC Planet and FreeWheel were read: see section 6.
- Whether any app gives up when messages come more slowly than on a real wheel.
- Whether a real wheel's Bluetooth link keeps strangers out (also open in [updates.md](updates.md)).
- How the real module cuts the long battery pages into packets.
- Whether KingSong's newer app works with the phone offline.
- What the pages `0803A000`, `0803E000` and `0803F000` hold, and what the rest of the settings block means.
- Whether a real controller restarts by itself after `70`, and what its bootloader then does.
- Which commands KingSong's newer Android app and its iPhone app use for updates.
- Whether `66` is answered on a wheel, and whether the app shows the reset.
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
