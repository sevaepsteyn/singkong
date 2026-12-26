# Tools, and where the files came from

Run everything from the project folder.

## Setup
`uv` manages Python. Ghidra and Java are in `.tools/`; nothing is installed on the system.
KingSong's firmware is not in this repository. After cloning:

    uv venv && uv pip install -r requirements.txt
    python3 tools/fetch_firmware.py
    python3 tools/decrypt_controller.py
    .venv/bin/python tools/verify.py

This downloads the files from KingSong's server (5 MB with the decrypted copies), checks them against the listed hashes, decrypts the controller files,
and then checks everything. Decrypting needs the `openssl` command. If KingSong removes a file, it cannot be replaced from here, so keep your copies.

`verify.py` works offline and changes nothing. It checks the files, decryption and documentation links, and re-runs every
result the emulator scripts give. It takes about eight minutes, most of it the simulated rides. Without the Arm toolchain it takes a little less, as it skips the [rebuilding](#rebuilding) checks.
Without Node.js it skips the tests of the [simulator](simulator.md)'s engine, and says so. Run it after any change.

Ghidra and Java are only needed to decompile. If `.tools/` is missing, it needs Ghidra 12.2 and JDK 25. On an ARM Mac, Ghidra's decompiler must be built from its bundled source.
`.venv/` and `.tools/` (1.2 GB) can both be deleted and recreated.

## Firmware files
| Task | Command |
|---|---|
| Check the files against the manifests | `python3 tools/fetch_firmware.py --check` |
| Download any that are missing | `python3 tools/fetch_firmware.py` |
| Look for new versions | `python3 tools/fetch_firmware.py --new` |
| Download them and add them to the manifests | `python3 tools/fetch_firmware.py --new --add` |

It uses the addresses and hashes in each `manifest.csv`, and saves a listed file only if its hash matches. The server gives
no hashes, so for a new file the manifest records the hash of what was downloaded. After downloading controller files, decrypt them as below.

## Controller
| Task | Command |
|---|---|
| Decrypt all files | `python3 tools/decrypt_controller.py` |
| Decompile one version | `tools/ghidra/run.sh KS-S16Pt_v255 analysis/controller/2.55` |
| Does 2.55 limit my wheel? | `python3 tools/check_serial.py SERIAL` |
| Battery commands a phone can send; reaction to battery faults | `.venv/bin/python tools/battery_link.py` |
| Run the tilt-back code of all 20 versions | `.venv/bin/python tools/emulate_tiltback.py` |
| Run the readable Python model and check it | `.venv/bin/python tools/controller_model.py` |
| Start a version from power-on and list the hardware registers it uses | `.venv/bin/python -m sim.probe 2.55 20000000` |
| Run the tests of that probe | `.venv/bin/python -m unittest discover -s sim/tests -t .` |
| Run the tests of the simulator's JavaScript engine and 3D view (needs Node.js 22 or newer). The rides on all 20 versions take a few minutes; the first run after a change to the engine takes longer, because it puts each version through its first power-on again and keeps the result in the computer's temporary folder | `node --test --test-concurrency=3 sim/engine/test/ sim/web/test/` |
| Only the rides: balancing a rider, the findings, the limits and warnings, turning and falling | `node --test sim/engine/test/ride.test.js sim/engine/test/findings.test.js sim/engine/test/limits.test.js sim/engine/test/turning.test.js` |
| Only the battery packs and the display with all 20 versions | `node --test sim/engine/test/packs.test.js sim/engine/test/shown.test.js` |
| Take the stand-in battery pack's and display's reference replies from KingSong's battery and display programs again (only if those tools change; `--check` compares without writing) | `.venv/bin/python -m sim.pack_frames`, `.venv/bin/python -m sim.display_frames` |
| Record rides for the 3D view (three rides of 2.55 are kept in `sim/web/rides/`) | `node sim/record.mjs 255` |
| What the controller puts on its Bluetooth line, with and without a module and a phone: see [bluetooth-feasibility.md](bluetooth-feasibility.md). About four minutes; not part of `verify.py` | `node sim/bluetooth_line.mjs` |
| The Bluetooth helper for a simulated wheel: its tests (no radio); start it advertising (the owner's step, see [bluetooth-feasibility.md](bluetooth-feasibility.md#6-the-first-experiment-a-helper-that-replays-a-recording)) | `sim/bluetooth/run.sh test`; `sim/bluetooth/run.sh start` |
| Record the messages the helper replays (kept in `sim/bluetooth/recording.json`) | `node sim/bluetooth/record.mjs` |
| Open the 3D view | In the top folder: `python3 -m http.server 8000 --bind 127.0.0.1`, then open `http://localhost:8000/sim/web/`. Served from there, the page offers the decrypted controller files it finds in `firmware/controller/` for a live ride |
| Only start all 20 versions on the JavaScript machine and compare with the probe | `node --test sim/engine/test/controller.test.js` |
| Record a version's start for the JavaScript core to repeat, then repeat it | `.venv/bin/python -m sim.trace 2.55 20000000 /tmp/t.jsonl`, then `node sim/engine/lockstep.js firmware/controller/KS-S16Pt_v255-decrypted.bin /tmp/t.jsonl` |
| Make single-instruction cases with Unicorn, then run them in the JavaScript core | `.venv/bin/python -m sim.fuzz 300 1 /tmp/cases.jsonl`, then `node sim/engine/fuzz.js /tmp/cases.jsonl` |
| Show a function | `.venv/bin/python tools/showfn.py analysis/controller/2.55 080183c0` |
| Find uses of a variable | `.venv/bin/python tools/xref.py analysis/controller/2.55 LimitSpeed` |
| Compare two versions | `.venv/bin/python tools/fndiff.py analysis/controller/2.54 analysis/controller/2.55` |
| Save KingSong's release notes | `python3 tools/fetch_release_notes.py` |
| Ask for KingSong's list of error codes, with your own account | `python3 tools/fetch_error_codes.py --login` |

`analysis/controller/` has all 20 versions, but without `decompiled.c` and `listing.asm`: these are not in git, so run `run.sh` for a version before using `showfn.py`
or `fndiff.py` on it. The two 2.48 builds are `2.48-db` and `2.48-B`. `fndiff.py` ignores addresses and
variable names, so it shows where to look, not exact values; open the function with `showfn.py` to read those.

The probe is the first step of a [simulator](simulator.md). That page says what it makes up. Run both commands from the top folder.

`tools/restore_ram.py` is used by `run.sh`. It rebuilds the starting memory and the table of named parameters. In the decompiled controller
code those names start with `p_`.

`run.sh` replaces files only if every step worked. If one fails it exits with an error and leaves just `ghidra.log`. "Cut short" in its output counts
functions where the decompiler gave up partway. The battery builds have one or two each and the display builds one; the controller has none.

Ghidra misreads the jump tables in the controller function that reads battery replies (`0801af94` in 2.55), so `SeedKS.java` corrects them. The `case`
numbers shown in that function are positions in the table, not battery commands.

The model and emulator scripts exit with 1 if a result differs from KingSong's code or from these pages. `fetch_release_notes.py` replaces the saved notes only when every
request has worked.

## Battery and display
| Task | Command |
|---|---|
| Decompile BMS 2.19 | `tools/ghidra/run.sh firmware/bms/KSS16+A_v219_id1049.bin analysis/bms/2.19 0x8003000` |
| Decompile display 1.13 | `tools/ghidra/run.sh firmware/display/KS-S16DIS_v113_id41.bin analysis/display/1.13 0x8004000` |
| Run the readable battery model and check it | `.venv/bin/python tools/bms_model.py` |
| Draw the display's screens and check the message reader | `.venv/bin/python tools/display_model.py` |
| Switch the display on in the emulator and save pictures | `.venv/bin/python tools/boot_display.py` |
| Cause faults and see which error number the display shows | `.venv/bin/python tools/error_codes.py` |
| Cause faults and see which text KingSong's app has for them | `.venv/bin/python tools/app_texts.py` |
| List the Bluetooth commands of KingSong's newer app | `.venv/bin/python tools/app_commands.py` |
| Find a text, a caller or a function in KingSong's newer app | `.venv/bin/python tools/app_code.py show b5db20 3371` |
| Make the pictures in `docs/display/img` again | `.venv/bin/python tools/display_screens.py` |
| Compare two versions, function by function | `.venv/bin/python tools/fndiff.py analysis/bms/2.18 analysis/bms/2.19` |
| Compare two files, instruction by instruction | `.venv/bin/python tools/asmdiff.py OLD.bin NEW.bin 0x8003000` |

`boot_display.py` takes about 15 seconds. It saves `boot.png`, `boot-animation.png` (opens in a web browser) and `font.png` in `rebuild/display/1.13/boot/`,
or in a folder you name. [What it shows](display/overview.md#a-start-from-power-on).

`analysis/` has all 20 battery builds and all 11 display versions. The `KSS16pA` build listed as 2.18 is `bms/2.18-KSS16pA`, and the first display
1.08 is `display/1.08-db`. `showfn.py` and `xref.py` work on all of them as above.

In the older battery program (1.x, 2.88-2.92) 5 to 8 functions per file failed to decompile. `asmdiff.py` covers those too, but only works well on
versions that are nearly the same.

`tools/bdis.py` disassembles a function; it uses `tools/bmsimg.py`. It reads BMS 1.91 unless told otherwise. This shows the first 80
instructions of a display function:

    IMG=firmware/display/KS-S16DIS_v113_id41.bin BASE=0x8004000 .venv/bin/python tools/bdis.py 8004bd4:80

| Image type | `BASE` |
|---|---|
| S16 BMS | `0x8003000` |
| Display | `0x8004000` |
| BMS bootloader | `0x8000000` |
| Controller (decrypted) | `0x8008000` |

## KingSong's app
What was found is in [app.md](app.md). The two versions are listed in `app/manifest.csv` with their address and hash. Save them in `app/` under the names given there;
no script does this. The address of 1.4.173 is on a server whose certificate does not match its name, and it gives the newest version, so the hash can differ later.

Decompiling needs [jadx](https://github.com/skylot/jadx) 1.5.7, unpacked in `.tools/jadx/`, and the JDK. It takes about 15 seconds for each version:

    JAVA_HOME=.tools/jdk-25.0.5.1+2/Contents/Home .tools/jadx/bin/jadx -q --show-bad-code -d app/decompiled/1.3.9 app/SoftTuner_1.3.9.apk

The files and the code made from them belong to KingSong and are not in git. For 1.4.173 this gives little: its own program is in `lib/arm64-v8a/libapp.so`.
`app_commands.py` reads that file directly. `verify.py` runs it only if the app is in `app/`.

`app_code.py` also needs a list of the program's texts and indirect calls, made with [blutter](https://github.com/dedshit/blutter-termux) (commit `7f7fcfd`) in `.tools/blutter/`.
Apply [blutter-dispatch.patch](../tools/blutter-dispatch.patch) first (`git apply`): it adds the table of indirect calls. The build needs CMake, Ninja, a C++ compiler, Capstone, `fmt` and ICU, and downloads
part of Dart. **Start `blutter.py` only inside `.tools/blutter/` and with `--nu`.** Without it, it updates itself with `git reset --hard` in the folder it is started from, which would throw away changes here.
Once built, this takes two seconds:

    unzip -o app/SoftTuner_1.4.173.apk 'lib/arm64-v8a/*' -d app/decompiled/1.4.173-lib
    .tools/blutter/bin/blutter_dartvm3.14.3_android_arm64 -i app/decompiled/1.4.173-lib/lib/arm64-v8a/libapp.so -o app/decompiled/1.4.173-dart

`fetch_error_codes.py` asks for the app's list of error codes. A visitor gets "Please login first", also with all the values below. With `--login` it asks for a KingSong
account in the terminal, sends the password only to KingSong's server over an encrypted connection, and does not save it. The older app's login request (`staff/login`)
refused a real account with "Please login first" (2026-12-25), while a blank one gives "Parameter error". The script now uses the newer app's `staff/staffLogin`, with the older
app's field names. The server understands
it: for an account it does not know, it answers "The account doesn't exist" (code 110016, 2026-12-25). No login has succeeded yet, so the step after it is untested.
The list goes to `app/error-codes.json`, which is not in git.

## Rebuilding
What works and what to watch out for is in [rebuilding.md](rebuilding.md). `PART` is `display` (1.13), `controller` (2.55) or `bms` (2.19).
The source is not in git, because it holds KingSong's whole program.

| Task | Command |
|---|---|
| Make the source, in `rebuild/PART/VERSION/PART.s` | `.venv/bin/python tools/disassemble.py PART` |
| Build it and compare with KingSong's file | `.venv/bin/python tools/build_firmware.py PART` |
| Check that code can be added without breaking the rest | `.venv/bin/python tools/test_rebuild.py` |
| Check the packing of the starting values of RAM, on all files | `.venv/bin/python tools/ram_values.py` |

Building needs the [Arm GNU toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) 14.2.Rel1 (`arm-none-eabi`), unpacked in
`.tools/arm-gnu/` (1 GB). Results go to `build/` next to the source. The controller is also written in its encrypted form.
`disassemble.py` does not overwrite a source that exists. To share a change, share the difference (`diff -u`), not the file.

Names in the source keep the original address: `F_08004bd4` is `FUN_08004bd4` in `decompiled.c`. After an edit the real address can differ.
What the scripts know about each file, such as where its tables are, is in `tools/images.py`. Add an entry there for another version.

## Where the files came from
KingSong's own server, `https://www.kingsong.site/index.php/api/`. Its address was found by reading KingSong's SoftTuner Android app: see
[sources.md](sources.md#how-we-got-here). It was queried as an anonymous visitor on 2026-12-25.

| Request | Returns |
|---|---|
| `swap/updateFail` | Controller firmware list |
| `swap/update` (`firmwareName`, `firmwareVersion`) | Download address for one version |
| `swap/getBMSList` | BMS firmware list |
| `swap/getInstrumentList` | Display firmware list |
| `firmware/getVersionInfo` (name) | KingSong's release notes for the controller |
| `equipment/troublecode` | Error codes with their texts. Refused without a login |

The `swap/` requests are form POSTs, as the app sends them in its visitor mode. `fetch_firmware.py` does this. Each one needs these values:

| Value | Content |
|---|---|
| `sid` | `5f55e6639dda1`: a fixed ID in the app, the same for everyone who does not log in |
| `apiversions`, `lang` | `1.3.9`, `en_US` |
| `temptime` | Current Unix time in seconds |
| `key` | Empty |
| `token` | MD5 of all the other values, sorted by name and joined as `name=value&name=value` |

- An empty request to `swap/updateFail` answers "Please login first". That is because these values are missing: no account is needed.
- The older `www.kingsong.vip` API address no longer works.
- The controller folder has everything on the S16P list except `KS-S16PMT` 2.22, which appears to be for another model.
- Source addresses and hashes are in the `manifest.csv` in each of `firmware/bms/`, `firmware/display/` and
  `firmware/controller/`. The battery and display ones also give dates.
- Decrypted controller files are next to the originals, with `-decrypted` in the name. Their hashes are in `manifest-decrypted.csv`.
