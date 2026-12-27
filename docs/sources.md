# Sources and credits

Everything this study drew on, and what each source gave us. All were read on 2026-12-25 unless noted. Pages that were tried but gave nothing
are listed at the end, so that nothing is credited by mistake.

## How we got here
1. **Finding the files.** Benjamin Soelberg's SoftTuner repository [2] has KingSong's Android app, version 1.39. The code showed how the app
   asks for firmware, but its server address was retired. KingSong's current SoftTuner app [15] had the new one, and that server [16]
   supplied every firmware file here.
2. **Reading the battery and display files.** These were not encrypted. Datasheets [17, 19, 20] helped identify the chips.
3. **Getting the key.** Soelberg's scooter dump [1] contains it, nstimofeev's project [3] identified it, and Jeremy Prater's S22 dump [4]
   confirmed it. It opened all 20 controller files.
4. **Reading the controller.** Ghidra [21] decompiled it, and Unicorn [22] ran the tilt-back code. nstimofeev's S22 work [3] was the guide.
5. **Comparing with riders' experience.** Riders' reports [10, 11] showed what to look for in the tilt-back code.

## Firmware projects
| | Project | By | What we used | Licence |
|---|---|---|---|---|
| [1] | [kingsong-firmware](https://github.com/BenjaminSoelberg/kingsong-firmware) | Benjamin Soelberg | Wilfa E-Way scooter flash dump. Contains the key | None stated |
| [2] | [kingsong-soft-tuner-hack](https://github.com/BenjaminSoelberg/kingsong-soft-tuner-hack) | Benjamin Soelberg | Original SoftTuner 1.39 app, showing how firmware is requested. Also its Bluetooth messages and fault texts: [app.md](app.md) | None stated |
| [3] | [euc_firmware_analysis](https://github.com/nstimofeev/euc_firmware_analysis) (Russian; copy used: `2dfaebf`) | nstimofeev | The key, cipher and load address; how the S22 bootloader works; the speed unit (1000 = 1 km/h). A model for the method: rebuild the starting memory, decompile with Ghidra, emulate with Unicorn. Also the request that returns KingSong's release notes | None stated |
| [4] | [ks-s22-mods](https://github.com/jeremy-prater/ks-s22-mods) | Jeremy Prater | S22 flash dump. Contains the same key | MIT |

"None stated" means GitHub shows no licence. Do not assume the contents may be redistributed.

## Related projects
Read to see what was already known. No finding here depends on them.

| | Project | Covers |
|---|---|---|
| [5] | [s16-companion](https://github.com/leandrosly/s16-companion) (Portuguese) | S16 Pro Bluetooth protocol and ride logs from a wheel on 2.54 |
| [6] | [FreeWheel, S16 Pro page](https://github.com/nathan234/FreeWheel/blob/HEAD/docs/verification-packs/kingsong-s16-pro.md), nathan234; GPL-3.0. On 2026-12-26 its front page and, at commit `7c250f7`, `WheelTypeDetector.kt` and `BleManager.ios.kt` were read too (downloaded to a temporary folder) | KingSong Bluetooth protocol. How this app for Android and iPhone picks out a KingSong wheel: [bluetooth-feasibility.md](bluetooth-feasibility.md) |
| [7] | [EUC Planet, KingSong protocol](https://github.com/eried/eucplanet/blob/HEAD/docs/protocols/kingsong.md); read again on 2026-12-26; no licence shown on that page; the project's front page says MIT. At commit `73a5626`, `WheelNames.kt`, `CompositeWheelAdapter.kt`, `KingsongAdapter.kt` and `IosScanPorts.kt` were read too (downloaded to a temporary folder) | KingSong Bluetooth protocol, and how the app picks out a KingSong wheel. Its service, characteristic and name pattern are compared with our reading in [bluetooth-feasibility.md](bluetooth-feasibility.md) |
| [8] | [EUC Studio](https://github.com/tarikbc/euc-studio) | Runs real unicycle firmware in a simulator; its example is a Begode wheel |
| [9] | [kingsong-softtuner-patched](https://github.com/cyanninfo/kingsong-softtuner-patched) | Patched SoftTuner app in English |
| [30] | [EUC Studio](https://github.com/tarikbc/euc-studio), Tarik Caramanico; commit `a9e4b6d`; PolyForm Noncommercial 1.0.0 | Runs a Begode Extreme's firmware against a simulated wheel and rider. Its README, architecture page, guide for adding a wheel and Begode board file were read as a model for our [simulator](simulator.md). No code or data was copied, and it has nothing about the S16 Pro's controller |
| [34] | [rsemu-cpu-arm](https://github.com/rsemu/rsemu-cpu-arm) (commit `a0abc1a`) and [rsemu-dev-stm32](https://github.com/rsemu/rsemu-dev-stm32) (`f55d9f9`), Karpeles Lab Inc.; MIT. Read on 2026-12-26 in a copy; not run | A Cortex-M core in Rust with the fullest interrupt rules found (`src/v7m/sys.rs`, `src/v7m/exec.rs`). Read to see where our rules differ from another model: see the [simulator](simulator.md#other-emulators). No STM32F1 chip among its parts |
| [35] | [cortex-m3-sim](https://github.com/soumyanilain/cortex-m3-sim), Soumyanil Ain; commit `cbcc2b8`; MIT. Read on 2026-12-26 in a copy; not run | A small Cortex-M3 simulator in C++, checked against QEMU by its author. Its interrupt rules (`src/cpu_exceptions.cpp`) were read for the same comparison |
| [36] | [STM32F1-emulator](https://github.com/danish9661/STM32F1-emulator), danish9661; commit `1ac029b`; MIT. Read on 2026-12-26 in a copy; not run | An STM32F103 emulator in Rust that runs in a browser. Its interrupt rules are simpler than ours; its chip parts are the fullest found. Nothing used yet |
| [37] | [cortex-emu](https://github.com/Jozo132/cortex-emu), Jozo132; commit `697c400`; no licence file, the README says MIT. Read on 2026-12-26 in a copy; not run | Cortex-M cores in C for WebAssembly, with some STM32F103 parts. Nothing used |
| [38] | [zmu](https://github.com/jjkt/zmu), jjkt; commit `87cc229`; Apache-2.0. Read on 2026-12-26 in a copy; not run | A Cortex-M emulator in Rust, since 2015. No browser build. Nothing used |
| [40] | [play.axolotlartcar.com](https://play.axolotlartcar.com/), author not stated on the page; licence: none stated. The page and its style sheet were read on 2026-12-26 | The look of the simulator's [3D view](simulator.md#recordings-and-the-3d-view): a dusk sky, glass buttons, floating panels. Named by the project's owner as the page to take after. No code, model or picture was copied |

## Bluetooth, for the feasibility study
All opened on 2026-12-26 for [bluetooth-feasibility.md](bluetooth-feasibility.md). Nothing was copied from them, and none was installed or run.

| | Source | What we used | Licence |
|---|---|---|---|
| [41] | [Web Bluetooth](https://webbluetoothcg.github.io/web-bluetooth/), draft specification, Web Bluetooth Community Group. The page itself came back empty, so its [source text](https://raw.githubusercontent.com/WebBluetoothCG/web-bluetooth/main/index.bs) was read: the first third only | A page takes the central role only: it connects to devices | W3C community group terms; not checked |
| [42] | [Web Bluetooth API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Bluetooth_API), MDN | The same; experimental; not available in web workers | Not checked |
| [43] | [Communicating with Bluetooth devices over JavaScript](https://developer.chrome.com/docs/capabilities/bluetooth), Chrome for Developers; no date seen | The same, in Chrome's words; the platforms it runs on | Not checked |
| [44] | [Advertisement / Beacon Broadcast Support](https://github.com/WebBluetoothCG/web-bluetooth/issues/231), issue 231, opened April 2016, still open | The maintainers' statements on letting a page advertise, the last in January 2020 | Not applicable |
| [45] | [startAdvertising(_:)](https://developer.apple.com/documentation/corebluetooth/cbperipheralmanager/startadvertising(_:)), Apple Developer Documentation, read through the page's data file | What a Mac can advertise: a name and service identifiers, 28 bytes plus 10 | Apple's terms |
| [46] | [CBPeripheralManager](https://developer.apple.com/documentation/corebluetooth/cbperipheralmanager), Apple Developer Documentation, read the same way | What a program on a Mac can offer as a Bluetooth device; nothing to set or read the address | Apple's terms |
| [47] | [WheelLog for Android](https://github.com/Wheellog/Wheellog.Android), branch `master` as it was that day. Files read: `WheelData.java`, `BluetoothService.kt`, `utils/Constants.kt` (downloaded to a temporary folder and read), `utils/KingsongAdapter.java` and `res/raw/bluetooth_services.json` (read through a summarising tool) | How a third-party app recognises a KingSong wheel, what it asks for and when, its packet size | GPL-3.0 |
| [48] | [bless](https://github.com/kevincar/bless), Kevin Davis. Its README names no systems; that it works on macOS was not confirmed | A candidate for the helper in Python | MIT |
| [49] | [bleno](https://github.com/abandonware/bleno), the abandonware copy of Sandeep Mistry's project | A candidate for the helper in Node; its advertising limits | MIT |
| [50] | [Bumble](https://github.com/google/bumble), Google ("not an official Google product") | A Bluetooth stack in Python for a USB dongle or the Android emulator | Apache-2.0 |
| [51] | [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino), h2zero | A Bluetooth stack for ESP32 and nRF52 boards. That it can act as a device is inferred from its server example | Apache-2.0 |
| [52] | [CBPeripheral, name](https://developer.apple.com/documentation/corebluetooth/cbperipheral/name), Apple Developer Documentation, read through the page's data file | Which of a device's two names an iPhone app is given | Apple's terms |
| [53] | [CBPeer, identifier](https://developer.apple.com/documentation/corebluetooth/cbpeer/identifier), Apple Developer Documentation, read the same way | An iPhone app gets an identifier made up by the system; the page does not mention the address | Apple's terms |

Seen only as search summaries, because Apple's forum refused automated reading: [duplicate Device Information services on a macOS peripheral](https://developer.apple.com/forums/thread/848602),
[Android phone can't discover services advertised from macOS](https://developer.apple.com/forums/thread/717061) and
[local name empty on macOS 12](https://developer.apple.com/forums/thread/711191). The feasibility page marks what rests on them.

Also only as search summaries of App Store pages: [nRF Connect for Mobile](https://apps.apple.com/app/id1054362403), [LightBlue](https://apps.apple.com/app/id557428110),
[DarknessBot](https://apps.apple.com/app/id1108403878) and KingSong's iPhone app, [King Song](https://apps.apple.com/app/id1497491652). None was installed or run.

## Forums and video
| | Page | What we used |
|---|---|---|
| [10] | [KS S16 Pro Firmwares, Electric Unicycle Forum](https://forum.electricunicycle.org/topic/40696-ks-s16-pro-firmwares/) | Rider reports by controller version |
| [11] | [KingSong tilt-back defect, EspritRoue](https://www.espritroue.fr/t/kingsong-defaut-de-tilt-back-confirme-sur-les-modeles-pro-14d-s-16s-s16-16x/25512) (French) | Late tilt-back reports and KingSong's position |
| [12] | [S16 Pro stuck in bootloader, Electric Unicycle Forum](https://forum.electricunicycle.org/topic/42003-kingsong-s16-pro-stuck-in-bootloader-aup-0-ks-s16p-0100-firmware-transfers-fine-wheel-never-boots/) | How the bootloader receives a file |
| [13] | [KingSong S16 BMS Bricked And Then Fixed](https://www.youtube.com/watch?v=u5duw5mB9XY&t=1387s), Marty Backe, June 2024 | The only view found of an S16 battery board; debug port labels |

## KingSong
| | Source | What we used |
|---|---|---|
| [14] | [KingSong app page](https://www.kingsong.com/pages/app) | Checked while looking for the current app |
| [15] | SoftTuner Android app, `https://www.kingsong.vip/upload/android_version/kingsongSoftTuner.apk` | Address of the current firmware server. Its text was searched for the names of the voice messages, as was the older version in [2]: none found. Its server requests are listed in part in [app.md](app.md) |
| [16] | Firmware server, `https://www.kingsong.site/index.php/api/` | All firmware files, lists and dates, and KingSong's notes for the battery, display and controller. Requests are in [tools.md](tools.md#where-the-files-came-from) |

The firmware files belong to KingSong.

## The wheel's look and the riders
For the simulator's [3D models and riders](simulator.md#recordings-and-the-3d-view). The numbers start at 54 because another
branch was using 41 to 53 when these were added.

| | Source | What we used |
|---|---|---|
| [54] | [Kingsong S16 Pro, product page](https://www.kingsong.com/products/kingsong-s16-pro), KingSong. Opened in a browser on 2026-12-26. The pictures and text are KingSong's; no licence stated | Its six product pictures were looked at to draw our own model of the wheel: nothing was traced, saved or copied. Its figures: 16 × 3.0 tyre, 88 mm of suspension travel, "X-type" linkage, 750 lb spring, slide rail, "32 × 32 Ride Display", 120 kg load. It gives no weight or size. **Read again on 2026-12-26 for the [suspension plan](suspension-plan.md)**, as a copy fetched to `scratch/` and searched for words: it now gives a net weight, 31.8 kg / 70 lb, and adds "a dust-resistant slide rail and 22mm nylon bearings". It names no adjuster for the suspension |
| [55] | Fryar CD, Carroll MD, Gu Q, Afful J, Ogden CL. [Anthropometric reference data for children and adults: United States, 2015–2018](https://www.cdc.gov/nchs/data/series/sr_03/sr03-046-508.pdf). National Center for Health Statistics, Vital and Health Statistics 3(46), 2021. Read 2026-12-26. Public domain, as the report says | Tables 3 and 9: women aged 20 to 29 weigh 74.9 kg (827 measured) and stand 162.6 cm (892 measured) on average. The page's average female. Tables 5 and 11: men aged 20 to 29 weigh 85.5 kg and stand 175.8 cm on average (802 measured). The page's average male. Read again on 2026-12-26 to check that the two are the same kind of figure: they are, but for pregnant women, who are left out of the weights. All ages from 20 up: 77.5 kg and 90.6 kg |
| [56] | [Best 16-inch Wheel Yet: KingSong S16](https://freshlycharged.com/the-new-kingsong-s16/), Freshly Charged, 6 January 2024; no author named; no licence stated. Read on 2026-12-26 through a tool that fetches a page and answers questions about it, so not word for word | The S16 (not the Pro): 73 lb, an 88 mm coil suspension, a dot-matrix display, a trolley handle. Used only to say that our 30 kg is not KingSong's figure. Read again the same way on 2026-12-26 for the [suspension plan](suspension-plan.md): it lists "88mm coil suspension (75 lbs force)", which disagrees with KingSong's 750 lb |
| [160] | KingSong's user manual for the S16 Pro, French edition: six pictures from it (the numbered parts, the shock, the charger sockets, the wheel parked, the power button), supplied by the project's owner and seen on 2026-12-27. No link; licence: none stated | Only looked at, to bring our own model of the wheel closer: the outline from the side, the slanted shock, the lamps, the stand, the power button between two charger sockets. Lengths were judged by eye against the tyre. Nothing was traced or copied, and the pictures are not in the repository. The rest of the manual was not seen |

## Chargers
Used for the chargers in the simulator: [simulator.md](simulator.md#charging). KingSong's own page is [54], opened again in a browser on 2026-12-26: a 5 A charger, two charging ports, 4 to 5 hours, up to 10 A with two chargers.

| # | Source | Used for |
|---|---|---|
| [64] | [KingSong S16 Pro](https://kingsongeurope.com/product/kingsong-s16-pro/), KingSong Europe. Read on 2026-12-26 through a tool that fetches a page and answers questions about it; no licence stated | The stock charger: 84 V, 5 A, about 4 to 5 hours; two GX12-4 ports |
| [65] | [KingSong S16 / S16 Pro](https://www.neverwheelup.com/product/kingsong-s16-s16-pro/), NeverWheelUp (shop). Read on 2026-12-26 through a tool that fetches a page and answers questions about it; no licence stated | The same charger and ports; gives about 4 hours |
| [66] | [KingSong S16 Pro](https://oneride.eu/en/electric-unicycles/761-kingsong-s16-pro-electric-unicycle.html) and its [list of chargers](https://oneride.eu/en/30-chargers), OneRide (shop). Read on 2026-12-26 through a tool that fetches a page and answers questions about it; no licence stated | The same charger; two ports, up to 10 A with two chargers. The first page of its list has no fast charger for the S16 |
| [67] | [FreeMotion 84V/10A fast charger](https://zoomride.com/product/freemotion-84v-10a-fast-charger-3-pins-gx16/), ZoomRide (shop). Read on 2026-12-26 through a tool that fetches a page and answers questions about it; no licence stated | The 10 A fast charger. No wheel is named as fitting; plugs GX16 with 3 or 4 pins |

## The suspension
For the [suspension plan](suspension-plan.md) and the simulator's [suspension](simulator.md#suspension). All opened on
2026-12-26; nothing was copied. The numbers start at 90 because other branches were adding sources at the same time.
[54] and [56] above were read again for it.

| | Source | What we used |
|---|---|---|
| [90] | [Kingsong S16, product page](https://www.kingsong.com/products/kingsong-s16-electric-unicycle), KingSong; no date; no licence stated. Read as a copy fetched to `scratch/` and searched for words. It is the page of the S16, not the S16 Pro | "750 lb coil, X-link", "51 mm shock travel, 88 mm body travel", "Pedal height 230–220 mm, 6°". The only place found that gives the shock's own travel |
| [91] | [KingSong S16 Pro](https://oneride.eu/en/electric-unicycles/761-kingsong-s16-pro-electric-unicycle.html), OneRide (shop); no date; no licence stated. Read through a tool that fetches a page and answers questions about it, so not word for word | The S16 Pro: 88 mm of travel, X-type linkage, 750 lb spring, 31.8 kg, pedal height 230 mm, 540 × 230 × 620 mm, 120 kg load. A buyer's note of washers missing from "the lower linkage of the suspension" |
| [92] | [DNM Burner-RCP2-S Rear Shock (750LB Spring Fitted)](https://em3ev.com/shop/dnm-burner-rcp3-rear-shock/), EM3ev (shop); no date; no licence stated. Read through the same tool. A bicycle shock: nothing says the S16 Pro uses it | That a coil shock with a "750lb spring" is sold for riders of "90kg, 200lb plus", with rebound, compression and preload adjusters: used only to judge what "750 lb" likely measures. The page does not state the unit either |

Seen only as search summaries: that a dealer's page gives "51mm" for the spring's travel (found afterwards on [90]); that a
buyer fitted a DNM shock to a KingSong S18.

## The crash
For the simulator's [crash](simulator.md#a-crash). Opened on 2026-12-27; only figures and ideas were used, nothing was copied. The numbers start at 150 because other branches were adding sources at the same time.

| | Source | What we used |
|---|---|---|
| [150] | [The Calculation of Motorcycle Speeds from Sliding Distances](https://saemobilus.sae.org/content/910125), R. F. Lambourn, SAE paper 910125, 1991; no licence stated. Only the public summary, read through a tool that answers questions about a page, so not word for word | That a machine digs in as it falls to the road, and that friction changes with the parts that stick out and how they wear |
| [151] | [Motorcycle Sliding Friction for Accident Investigation](https://static1.squarespace.com/static/52181f6ce4b00b7f8bab1355/t/55e0c60ae4b08ff871f20da9/1440794122806/Sliding+Motorcycle+Friction+for+Accident+Investigation.pdf), L. R. Peck, B. Focha, T. L. Gloekler; no date seen in it; no licence stated. Its summary and results were read | Slowing on asphalt: 0.45 g in 15 crashes on tracks, 0.48 g in 14 tests |
| [152] | [Simulations of Pedestrian Impact Collisions with Virtual CRASH 3](https://arxiv.org/pdf/1512.00790), T. Becker, M. Reade, B. Scurlock; licence not looked up. Parts read | A friction of 0.6 between a body and the ground, as they set it in their simulations |

## Error lists
| | Page | What we used |
|---|---|---|
| [27] | [King Song S22 Error Codes](https://alienrides.com/pages/kingsong-s22-error-codes), Alien Rides (shop; no author or date given) | Comparing error numbers with those read in the S16 Pro's program; the name "lift switch" for 232 |

## Chip documents
| | Document | What we used |
|---|---|---|
| [17] | [DVC1124 datasheet V0.6](https://bms.pub/uploads/soft/Datasheet/DVC1124%E6%95%B0%E6%8D%AE%E6%89%8B%E5%86%8C_V0.6.pdf) (Chinese) | Matching the battery chip |
| [18] | [DVC1006 product page, Semiee](https://www.semiee.com/e41ab5b4-da35-4f55-a5d1-eea258b68f56.html) (Chinese) | Candidate for the SPI battery chip: a 3 to 6 cell monitor |
| [19] | [BAT32G139, Keil](https://www.keil.arm.com/devices/cmsemicon-bat32g139gk80fa) | Battery microcontroller memory sizes |
| [20] | [BAT32G137, Keil](https://keil.arm.com/devices/cmsemicon-bat32g137-a) | Ruling out a smaller part |
| [31] | [RM0008 Rev 21](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf), STMicroelectronics, February 2021: the reference manual of the STM32F10x chips. Read on 2026-12-26; not copied | How the [simulator](simulator.md)'s chip parts must behave. Read so far, as far as KingSong's programs use them: the pins (chapter 9), the converter (11; read again on 2026-12-26 for what starts a conversion and where results go: 11.3.1, 11.3.4, 11.3.8, 11.3.9, 11.9.1, 11.12.2, 11.12.3, 11.12.9, 11.12.14), the transfer controller (13, with table 78), the motor timer (14), the Hall-sensor mode of a timer (14.3.18), transfers asked by a timer and its burst address (14.4.4, 14.4.19, 14.4.20), the watchdog (19), SPI (25, with slave mode 25.3.2 and transfers 25.3.9) and the serial lines (27). The controller's chip is only likely to be of this family |
| [32] | [PM0075 Rev 2](https://www.st.com/resource/en/programming_manual/pm0075-stm32f10xxx-flash-memory-microcontrollers-stmicroelectronics.pdf), STMicroelectronics, August 2012: the flash programming manual of the same chips. Read on 2026-12-26; not copied | How the simulator's flash controller must behave: sections 2.3 and 3. It does not give the times for writing and erasing; those are from memory of the chip's datasheet, which was not opened |
| [170] | [W25Q64JV datasheet, revision I](https://cdn-shop.adafruit.com/product-files/5678/5678_ds.pdf), Winbond Electronics, 22 November 2017, a copy at Adafruit. Read on 2026-12-27 (SHA-256 `6cc857c7...f64c81`); licence: none stated; not copied into the repository | The commands of a common SPI flash, its identity, what write enable, a page write, an erase and "busy" do, and the typical times (8.2, 7.1, 9.6), for the [external flash](controller/reference.md#the-external-flash). That a wheel has this part is not known |
| [39] | ICM-42688-P datasheet, DS-000347 revision 1.2, TDK InvenSense. Read on 2026-12-26 in a copy on a parts dealer's site, [chipdip.ru](https://static.chipdip.ru/lib/617/DOC014617647.pdf), not TDK's own; not copied | The simulator's [motion sensor](simulator.md#devices-on-the-board): identity, the register layout, the scales of the readings. The MPU-6500's product specification was opened too ([a dealer's copy](https://cdn.eicom.ru/media/PDF/8196992.pdf)), but it does not list the registers, and the register map was not found |
| [68] | MPU-6000 and MPU-6050 Register Map and Descriptions, RM-MPU-6000A-00 revision 4.0, InvenSense, March 2012. Read on 2026-12-26 in the copy of the parts dealer [SparkFun](https://cdn.sparkfun.com/datasheets/Sensors/Accelerometers/RM-MPU-6000A.pdf); not copied | That one read of the sensor gives readings from one moment (registers 59 to 72), for the simulator's [motion sensor](simulator.md#two-faults-of-time). The ICM-42688-P's datasheet [39] was searched for the same and does not say |
| [57] | TM1640 datasheet V1.6, Shenzhen Titan Micro Electronics (Chinese). Read on 2026-12-26 in the copy of the parts dealer LCSC, [part C41430115](https://lcsc.com/datasheet/lcsc_datasheet_2410141754_TM-Shenzhen-Titan-Micro-Elec-TM1640-TA2103-SSOP28_C41430115.pdf); not copied | Ruling it out as the display's LED driver: it has two wires and no select. [display/reference.md](display/reference.md#screen-and-light-outputs) |
| [58] | TM1629A datasheet V1.1, Shenzhen Titan Micro Electronics (Chinese). Read on 2026-12-26 at LCSC, [part C19760](https://lcsc.com/datasheet/lcsc_datasheet_2409271302_TM-Shenzhen-Titan-Micro-Elec-TM1629A_C19760.pdf); not copied | The three-wire protocol, memory layout and brightness steps that the display's signals fit, and that `sim/engine/leds.js` follows. The chip on the board was not seen |
| [59] | WS2812B datasheet, version V5, Worldsemi. Read on 2026-12-26 in the copy of the parts dealer [DigiKey](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/8880/WS2812B.pdf); not copied | Pulse times, colour order and pause for the light strips' decoder in `sim/engine/leds.js`. The LED type on the board is not known |
| [60] | CMSemicon's device packs for Keil, from the maker's site `www.mcu.com.cn/pack/`: the pack list (`Cmsemicon.pidx`), the description files of the BAT32G157 and BAT32G139, the BAT32G157 pack 0.12.0 (register list `BAT32G157.svd`, header, driver code), and for comparison the packs BAT32G139 0.13.0, BAT32G157-S 1.1.0, BAT32G179 0.7.0, BAT32A239 1.00.01, BAT32A279 1.00.00. Found through [Keil's pack page](https://www.keil.arm.com/packs/bat32g139-cmsemicon/versions/). Downloaded 2026-12-26; the header says it "can be freely distributed", the rest states no licence; not copied. SHA-256 of the BAT32G157 pack `d1190d17...47b69de7` | Which chip the battery's program is built for: memory addresses and register list. [bms/chips.md](bms/chips.md#microcontroller) |
| [61] | BAT32G157 datasheet Rev 1.7, CMSemicon (Chinese), 65 pages. Read on 2026-12-26 in the copy of the parts dealer LCSC, [szlcsc.com](https://atta.szlcsc.com/upload/public/pdf/source/20211020/9BC4AC3473BF7AF85B705518E2AAFAB5.pdf); not copied | Packages, speed, interrupts, watchdog. Its memory map is a picture and was not read |
| [63] | [Cortex-M0+ Devices Generic User Guide](https://documentation-service.arm.com/static/5f04abc8dbdee951c1cdc9f7), ARM DUI 0662B, December 2012. Read on 2026-12-26 in the parts named here: tables 2-12, 3-1, 4-2, 4-9 and sections 2.3.5 to 2.3.7, 2.5, 3.3.4, 4.2, 4.3; not copied | Which instructions, priorities and system registers the simulator's [smaller processor](simulator.md#the-smaller-processor-of-the-batterys-chip) has |
| [62] | [Cmsemicon BAT32G157](https://kb.segger.com/Cmsemicon_BAT32G157), SEGGER's knowledge base, page of 16 September 2026, read 2026-12-26 | A second statement of the BAT32G157's flash and data flash addresses. Its sister page for the [BAT32G13x](https://kb.segger.com/Cmsemicon_BAT32G13x) gives the other layout |
| [140] | [BAT32A239/BAT32A279 user manual, Rev 1.00](https://changitech.com/uploads/file1/20221215/BAT32A2x9_User_Manual_V1.00.pdf), Cmsemicon, May 2022, English, 1,149 pages. Read on 2026-12-27 in the chapters named here (2, 6, 14, 15, 19, 24, 26, 35), in the copy of the parts dealer Changitech; SHA-256 `4730974c283c78ab745f5f422b579a317876629949290cf64195d95a97ccb386`. No licence that allows copying is stated; not copied | How the parts of the battery's simulated chip behave ([simulator.md](simulator.md#the-batterys-chip)). It is for two **sister chips**, not for the BAT32G157; [bms/chips.md](bms/chips.md#microcontroller) says how far it fits |

The chip documents fetched on 2026-12-26 are kept in `scratch/`, which git ignores; they are data from the web and are not shared here.
Not found: a user manual for the BAT32G157 itself; that of two sister chips is [140]. The maker's site refused the manual of the BAT32A237 and a guessed address for the BAT32G1x9's (error 403), and a dealer's copy at sekorm did not open (error 457), on 2026-12-27.
Three dealer links for the TM1640 gave a viewer page or a refusal before the copy above was found.

Two more DVC1006 pages were only seen as search summaries, because they did not load: [a distributor](http://motor-drive-ic.szczkjgs.com/products_4974.htm)
and [Easypower](https://www.easypowerinc.com/col22/14).

## The Music panel
All opened on 2026-12-26 for [the Music panel](simulator.md#the-music-panel). Nothing was copied from them, and none of the music is in this project.

| | Source | What we used | Licence |
|---|---|---|---|
| [110] | [Widget API](https://developers.soundcloud.com/docs/api/html5-widget), SoundCloud Developers | The embedded player's address and settings. Its script is not used | None stated |
| [111] | [Terms of Use](https://soundcloud.com/terms-of-use), SoundCloud; last amended 1 December 2026 | What is allowed with the embedded player, and the rule against capture | Not applicable |
| [112] | [API Terms of Use](https://developers.soundcloud.com/docs/api/terms-of-use), SoundCloud; in effect from 30 March 2024 | The rules for developers; the embedded player is not named | Not applicable |
| [113] | [MediaDevices: getDisplayMedia()](https://developer.mozilla.org/en-US/docs/Web/API/MediaDevices/getDisplayMedia), MDN | How a page asks for a tab's sound; the picture that must come with it; that the browser asks every time | Not checked |
| [114] | [Privacy-preserving screen sharing controls](https://developer.chrome.com/docs/web-platform/screen-sharing-controls), Chrome for Developers | The settings that offer this tab; that Firefox and Safari do not support them | Not checked |
| [115] | [Transformation](https://soundcloud.com/tycho/transformation-burning-man), Tycho, on SoundCloud; its title and author read through SoundCloud's oEmbed address | The track that the panel plays | All rights with their owners; not copied |

## Tools
| | Tool | Used for |
|---|---|---|
| [21] | [Ghidra](https://github.com/NationalSecurityAgency/ghidra) 12.2, with [Eclipse Temurin](https://adoptium.net/) JDK 25 | Decompiling all three parts |
| [22] | [Unicorn](https://www.unicorn-engine.org/) 2.1.4 | Running parts of the controller, battery and display code. Its issue [#2309](https://github.com/unicorn-engine/unicorn/issues/2309) and pull request [#2344](https://github.com/unicorn-engine/unicorn/pull/2344), read 2026-12-26, for the [fault with memory hooks](simulator.md#a-fault-in-unicorn-to-know-about) |
| [23] | [Capstone](https://www.capstone-engine.org/) 5.0.9 | Disassembling battery and display files |
| [24] | [Androguard](https://github.com/androguard/androguard) | Reading the SoftTuner app |
| [25] | [OpenSSL](https://www.openssl.org/), [uv](https://github.com/astral-sh/uv) | Decryption; managing Python |
| [26] | [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) 14.2.Rel1, Arm; GPL and other free licences | Building the source made from KingSong's files. Downloaded 2026-12-25, SHA-256 `c7c78ffa...9e0a3818` as Arm lists it |
| [28] | [jadx](https://github.com/skylot/jadx) 1.5.7, skylot; Apache-2.0 | Decompiling the SoftTuner app. Downloaded 2026-12-25, SHA-256 `1755e424...ebcbf3`, as GitHub lists it |
| [29] | [blutter](https://github.com/worawit/blutter), Worawit Wangwarunyoo; MIT. Used in the copy [blutter-termux](https://github.com/dedshit/blutter-termux), commit `7f7fcfd`, which handles Dart 3.14 | Reading the program of the newer SoftTuner app. Downloaded 2026-12-25. Our small addition is in [blutter-dispatch.patch](../tools/blutter-dispatch.patch) |
| [33] | [rp2040js](https://github.com/wokwi/rp2040js) 1.4.3, Uri Shaked; MIT. The package from npm was run (SHA-256 `b6c27eb1f67a94339d8363c770dffb9869f538efbf504d9a476d5a7dd8c1bae7`); the source was read at commit `9a7aed3`, where the two files that matter are the same as in 1.4.3. 2026-12-26 | A second opinion on the simulator's [interrupt rules](simulator.md#a-second-opinion-on-the-interrupt-rules). Our own programs were run on it and the results saved in `sim/engine/test/rp2040js.json`. No code was copied |
| [93] | [TLA+ tools](https://github.com/tlaplus/tlaplus) 1.7.4 (`tla2tools.jar`, TLC 2.19), Microsoft Corporation and contributors; MIT (its `LICENSE` file at tag `v1.7.4`, read 2026-12-26). Downloaded 2026-12-26 from the project's GitHub release `v1.7.4`, SHA-256 `936a262061c914694dfd669a543be24573c45d5aa0ff20a8b96b23d01e050e88` (our own sum of the file; the release page itself was not opened) | Checking the models of our own code's [state machines](state-machines.md). Not in the repository: `.tools/tla/` |

## Not from a source
- The findings about what the firmware does are our own reading of the files, unless a page says otherwise.
- What the registers of the controller's chip mean, in the [board wiring](controller/reference.md#board-wiring), is general knowledge of the
  STM32F103 family, written down before the chip's manual [31] was opened. The parts since checked against the manual say so. The
  ICM-42688-P's datasheet [39] was opened later; the register list of the MPU-6500 kind was not. The commands of the
  external flash were from memory at first and are now from a datasheet, [170].
- Some background is general knowledge, not taken from a page we can cite. Examples are the Pylontech message format, the PEC15 check
  used by LTC68xx chips, and how CBC mode works.

## Tried, but not used
| Page | Why |
|---|---|
| [KS16 firmware reversing](https://forum.electricunicycle.org/topic/7500-kingsong-ks16-firmware-reversing/) and [The KS16 firmware thread](https://forum.electricunicycle.org/topic/4165-the-ks16-firmware-thread/) | About an older wheel. Automated reading was refused, so they were not read. May be worth a look |
| [S16 Pro battery imbalance](https://forum.electricunicycle.org/topic/40388-s16-pro-battery-imbalance/), [S16 Pro disassembly](https://forum.electricunicycle.org/topic/41593-s16-pro-dissasembly-concerns-due-to-flat-tire) and [EspritRoue S16 thread, page 151](https://www.espritroue.fr/topic/22419-kingsong-s16/page/151/) | Opened while looking for battery board photos. Nothing used |
| [S22 error codes for display and BMS](https://forum.electricunicycle.org/topic/32333-s22-error-codes-for-display-and-bms/) | Automated reading was refused, so only a search summary was seen. It gives the same meaning for 217, 222 and 228 as [27] |
| [STM32-emulator](https://github.com/danish9661/STM32-emulator) (danish9661, MIT), [pinforge12](https://github.com/ChetanVarunKanipakam/pinforge12) (no licence stated), [stm32-emulator](https://github.com/nviennot/stm32-emulator) (Nicolas Viennot, GPL-3.0), [Velxio](https://github.com/davidmonterocrespo24/velxio) (AGPL-3.0), [qemu-wasm](https://github.com/ktock/qemu-wasm), [micropython-unicorn](https://github.com/micropython/micropython-unicorn) | Read on 2026-12-26 while looking for an open Cortex-M3 emulator for the browser. In turn: for another chip (STM32F407) and built on [34]; a one-commit demo; not for the browser and no priorities; runs STM32 on a server, not in the browser; no Cortex-M machine shown; a processor without the chip. Wokwi's own STM32 simulation was only seen in a search summary, which said it is closed |
| [King Song S16 Pro, frontdeskreview.com](https://frontdeskreview.com/product/electric-unicycles/king-song-s16-pro/), [KS S16 spec, kingsong.com](https://kingsong.com/pages/s16-spec) and an ewheels.com page a search gave for the S16 Pro | Tried on 2026-12-26 for the wheel's weight and size. The first repeats two shops' weights for the S16 Pro (72.7 lb and about 68 lb), and the shops' pages were not opened; the second refused the request; the third was about another wheel. Nothing used |
| [KingSong S16 Pro, smartwheel.ca](https://www.smartwheel.ca/kingsong-ks-s16-pro-alcidae-3000w-electric-unicycle-euc-with-suspension), an S16 Pro page at ewheels.com and at newegg.com, [Kingsong S16 Pro, speedyfeet.co.uk](https://www.speedyfeet.co.uk/products/kingsong-s16), and RockShox's [suspension theory guide](https://www.sram.com/globalassets/document-hierarchy/service-manuals/rockshox/suspension-theory-guide.pdf) | Tried on 2026-12-26 for the suspension's parts and adjusters. The first and third refused the request, the second was not found; SpeedyFeet's page says nothing about the suspension beyond its name; the guide came as a file the reading tool could not read. Web searches for the S16 Pro's shock, its adjusters, other springs and a manual gave pages about motorcycles and bicycles only. Nothing used |
| [Effects of ankle and knee braces on leg stiffness during hopping, Hobara and others, 2014](https://pmc.ncbi.nlm.nih.gov/articles/PMC4101450/) | Read on 2026-12-26 for how stiff a rider's legs are. It gives no figures in its text. Nothing used |
| [kingsong-unlock](https://github.com/Laufbursche42/kingsong-unlock) | Guide looked up while searching for the firmware server. Nothing used |
| [KingSong S16 Pro at mykingsong.com](https://www.mykingsong.com/king-song-s16-pro-electric-unicycle) | Read on 2026-12-26 for the charger: 5 A, 4 to 5 hours, as in [64]. Nothing more used |
| [S16 Pro manual at manuals.plus](https://manuals.plus/kingsong/ks-s16ks-s16-pro-suspension-electric-unicycle-manual), [ewheels.com's 84.2 V, 5 A charger](https://ewheels.com/products/ewheels-84-2v-rapid-chargers), an adjustable 84 V charger of up to 15 A at reach.dog and [one at ebay.com](https://www.ebay.com/itm/166424902056) | Tried on 2026-12-26 for chargers; none could be opened, so only search summaries were seen. Nothing used |
