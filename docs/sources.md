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
| [6] | [FreeWheel, S16 Pro page](https://github.com/nathan234/FreeWheel/blob/HEAD/docs/verification-packs/kingsong-s16-pro.md) | KingSong Bluetooth protocol |
| [7] | [EUC Planet, KingSong protocol](https://github.com/eried/eucplanet/blob/HEAD/docs/protocols/kingsong.md) | KingSong Bluetooth protocol |
| [8] | [EUC Studio](https://github.com/tarikbc/euc-studio) | Runs real unicycle firmware in a simulator; its example is a Begode wheel |
| [9] | [kingsong-softtuner-patched](https://github.com/cyanninfo/kingsong-softtuner-patched) | Patched SoftTuner app in English |
| [30] | [EUC Studio](https://github.com/tarikbc/euc-studio), Tarik Caramanico; commit `a9e4b6d`; PolyForm Noncommercial 1.0.0 | Runs a Begode Extreme's firmware against a simulated wheel and rider. Its README, architecture page, guide for adding a wheel and Begode board file were read as a model for our [simulator](simulator.md). No code or data was copied, and it has nothing about the S16 Pro's controller |
| [34] | [rsemu-cpu-arm](https://github.com/rsemu/rsemu-cpu-arm) (commit `a0abc1a`) and [rsemu-dev-stm32](https://github.com/rsemu/rsemu-dev-stm32) (`f55d9f9`), Karpeles Lab Inc.; MIT. Read on 2026-12-26 in a copy; not run | A Cortex-M core in Rust with the fullest interrupt rules found (`src/v7m/sys.rs`, `src/v7m/exec.rs`). Read to see where our rules differ from another model: see the [simulator](simulator.md#other-emulators). No STM32F1 chip among its parts |
| [35] | [cortex-m3-sim](https://github.com/soumyanilain/cortex-m3-sim), Soumyanil Ain; commit `cbcc2b8`; MIT. Read on 2026-12-26 in a copy; not run | A small Cortex-M3 simulator in C++, checked against QEMU by its author. Its interrupt rules (`src/cpu_exceptions.cpp`) were read for the same comparison |
| [36] | [STM32F1-emulator](https://github.com/danish9661/STM32F1-emulator), danish9661; commit `1ac029b`; MIT. Read on 2026-12-26 in a copy; not run | An STM32F103 emulator in Rust that runs in a browser. Its interrupt rules are simpler than ours; its chip parts are the fullest found. Nothing used yet |
| [37] | [cortex-emu](https://github.com/Jozo132/cortex-emu), Jozo132; commit `697c400`; no licence file, the README says MIT. Read on 2026-12-26 in a copy; not run | Cortex-M cores in C for WebAssembly, with some STM32F103 parts. Nothing used |
| [38] | [zmu](https://github.com/jjkt/zmu), jjkt; commit `87cc229`; Apache-2.0. Read on 2026-12-26 in a copy; not run | A Cortex-M emulator in Rust, since 2015. No browser build. Nothing used |
| [40] | [play.axolotlartcar.com](https://play.axolotlartcar.com/), author not stated on the page; licence: none stated. The page and its style sheet were read on 2026-12-26 | The look of the simulator's [3D view](simulator.md#recordings-and-the-3d-view): a dusk sky, glass buttons, floating panels. Named by the project's owner as the page to take after. No code, model or picture was copied |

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
| [31] | [RM0008 Rev 21](https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf), STMicroelectronics, February 2021: the reference manual of the STM32F10x chips. Read on 2026-12-26; not copied | How the [simulator](simulator.md)'s chip parts must behave. Read so far, as far as KingSong's programs use them: the pins (chapter 9), the converter (11), the transfer controller (13, with table 78), the motor timer (14), the Hall-sensor mode of a timer (14.3.18), transfers asked by a timer and its burst address (14.4.4, 14.4.19, 14.4.20), the watchdog (19), SPI (25, with slave mode 25.3.2 and transfers 25.3.9) and the serial lines (27). The controller's chip is only likely to be of this family |
| [32] | [PM0075 Rev 2](https://www.st.com/resource/en/programming_manual/pm0075-stm32f10xxx-flash-memory-microcontrollers-stmicroelectronics.pdf), STMicroelectronics, August 2012: the flash programming manual of the same chips. Read on 2026-12-26; not copied | How the simulator's flash controller must behave: sections 2.3 and 3. It does not give the times for writing and erasing; those are from memory of the chip's datasheet, which was not opened |
| [39] | ICM-42688-P datasheet, DS-000347 revision 1.2, TDK InvenSense. Read on 2026-12-26 in a copy on a parts dealer's site, [chipdip.ru](https://static.chipdip.ru/lib/617/DOC014617647.pdf), not TDK's own; not copied | The simulator's [motion sensor](simulator.md#devices-on-the-board): identity, the register layout, the scales of the readings. The MPU-6500's product specification was opened too ([a dealer's copy](https://cdn.eicom.ru/media/PDF/8196992.pdf)), but it does not list the registers, and the register map was not found |
| [41] | TM1640 datasheet V1.6, Shenzhen Titan Micro Electronics (Chinese). Read on 2026-12-26 in the copy of the parts dealer LCSC, [part C41430115](https://lcsc.com/datasheet/lcsc_datasheet_2410141754_TM-Shenzhen-Titan-Micro-Elec-TM1640-TA2103-SSOP28_C41430115.pdf); not copied | Ruling it out as the display's LED driver: it has two wires and no select. [display/reference.md](display/reference.md#screen-and-light-outputs) |
| [42] | TM1629A datasheet V1.1, Shenzhen Titan Micro Electronics (Chinese). Read on 2026-12-26 at LCSC, [part C19760](https://lcsc.com/datasheet/lcsc_datasheet_2409271302_TM-Shenzhen-Titan-Micro-Elec-TM1629A_C19760.pdf); not copied | The three-wire protocol, memory layout and brightness steps that the display's signals fit, and that `sim/engine/leds.js` follows. The chip on the board was not seen |
| [43] | WS2812B datasheet, version V5, Worldsemi. Read on 2026-12-26 in the copy of the parts dealer [DigiKey](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/8880/WS2812B.pdf); not copied | Pulse times, colour order and pause for the light strips' decoder in `sim/engine/leds.js`. The LED type on the board is not known |
| [44] | CMSemicon's device packs for Keil, from the maker's site `www.mcu.com.cn/pack/`: the pack list (`Cmsemicon.pidx`), the description files of the BAT32G157 and BAT32G139, the BAT32G157 pack 0.12.0 (register list `BAT32G157.svd`, header, driver code), and for comparison the packs BAT32G139 0.13.0, BAT32G157-S 1.1.0, BAT32G179 0.7.0, BAT32A239 1.00.01, BAT32A279 1.00.00. Found through [Keil's pack page](https://www.keil.arm.com/packs/bat32g139-cmsemicon/versions/). Downloaded 2026-12-26; the header says it "can be freely distributed", the rest states no licence; not copied. SHA-256 of the BAT32G157 pack `d1190d17...47b69de7` | Which chip the battery's program is built for: memory addresses and register list. [bms/chips.md](bms/chips.md#microcontroller) |
| [45] | BAT32G157 datasheet Rev 1.7, CMSemicon (Chinese), 65 pages. Read on 2026-12-26 in the copy of the parts dealer LCSC, [szlcsc.com](https://atta.szlcsc.com/upload/public/pdf/source/20211020/9BC4AC3473BF7AF85B705518E2AAFAB5.pdf); not copied | Packages, speed, interrupts, watchdog. Its memory map is a picture and was not read |
| [46] | [Cmsemicon BAT32G157](https://kb.segger.com/Cmsemicon_BAT32G157), SEGGER's knowledge base, page of 16 September 2026, read 2026-12-26 | A second statement of the BAT32G157's flash and data flash addresses. Its sister page for the [BAT32G13x](https://kb.segger.com/Cmsemicon_BAT32G13x) gives the other layout |

The chip documents fetched on 2026-12-26 are kept in `scratch/`, which git ignores; they are data from the web and are not shared here.
Not found: a user manual for the BAT32G157. The user manual of the BAT32G1x9 exists on dealers' and manual sites but is for the wrong chip and was not opened.
Three dealer links for the TM1640 gave a viewer page or a refusal before the copy above was found.

Two more DVC1006 pages were only seen as search summaries, because they did not load: [a distributor](http://motor-drive-ic.szczkjgs.com/products_4974.htm)
and [Easypower](https://www.easypowerinc.com/col22/14).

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

## Not from a source
- The findings about what the firmware does are our own reading of the files, unless a page says otherwise.
- What the registers of the controller's chip mean, in the [board wiring](controller/reference.md#board-wiring), is general knowledge of the
  STM32F103 family, written down before the chip's manual [31] was opened. The parts since checked against the manual say so. The
  ICM-42688-P's datasheet [39] was opened later; the register list of the MPU-6500 kind was not. The commands of the
  memory chip named there are from memory of common serial flash chips.
- Some background is general knowledge, not taken from a page we can cite. Examples are the Pylontech message format, the PEC15 check
  used by LTC68xx chips, and how CBC mode works.

## Tried, but not used
| Page | Why |
|---|---|
| [KS16 firmware reversing](https://forum.electricunicycle.org/topic/7500-kingsong-ks16-firmware-reversing/) and [The KS16 firmware thread](https://forum.electricunicycle.org/topic/4165-the-ks16-firmware-thread/) | About an older wheel. Automated reading was refused, so they were not read. May be worth a look |
| [S16 Pro battery imbalance](https://forum.electricunicycle.org/topic/40388-s16-pro-battery-imbalance/), [S16 Pro disassembly](https://forum.electricunicycle.org/topic/41593-s16-pro-dissasembly-concerns-due-to-flat-tire) and [EspritRoue S16 thread, page 151](https://www.espritroue.fr/topic/22419-kingsong-s16/page/151/) | Opened while looking for battery board photos. Nothing used |
| [S22 error codes for display and BMS](https://forum.electricunicycle.org/topic/32333-s22-error-codes-for-display-and-bms/) | Automated reading was refused, so only a search summary was seen. It gives the same meaning for 217, 222 and 228 as [27] |
| [STM32-emulator](https://github.com/danish9661/STM32-emulator) (danish9661, MIT), [pinforge12](https://github.com/ChetanVarunKanipakam/pinforge12) (no licence stated), [stm32-emulator](https://github.com/nviennot/stm32-emulator) (Nicolas Viennot, GPL-3.0), [Velxio](https://github.com/davidmonterocrespo24/velxio) (AGPL-3.0), [qemu-wasm](https://github.com/ktock/qemu-wasm), [micropython-unicorn](https://github.com/micropython/micropython-unicorn) | Read on 2026-12-26 while looking for an open Cortex-M3 emulator for the browser. In turn: for another chip (STM32F407) and built on [34]; a one-commit demo; not for the browser and no priorities; runs STM32 on a server, not in the browser; no Cortex-M machine shown; a processor without the chip. Wokwi's own STM32 simulation was only seen in a search summary, which said it is closed |
| [kingsong-unlock](https://github.com/Laufbursche42/kingsong-unlock) | Guide looked up while searching for the firmware server. Nothing used |
