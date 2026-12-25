# Rebuilding the firmware from source

Can KingSong's files be taken apart and put back together exactly? Yes, for the newest version of each part, tried on 2026-12-25.
**Nothing built here was loaded onto a wheel.** Commands are in [tools.md](tools.md#rebuilding).
The source itself is not shared, because it is KingSong's program in another form. The script that makes it is.

| Part | Version | Bytes | Instructions | SHA-256 of KingSong's file and of ours |
|---|---|---|---|---|
| Display | 1.13 | 28,236 | 9,218 | `2fd89106...ff751310` |
| Controller, decrypted | 2.55 | 94,720 | 29,139 | `535c0610...09a9eeab` |
| Controller, as published | 2.55 | 94,720 | | `6367f6db...fc89f535` |
| Battery | 2.19 | 62,668 | 26,408 | `89d84aef...d9d12afa` |

## Why assembly and not C
Ghidra's C is for reading. It has made-up variables, raw addresses and missing types, so it does not compile. Even good C would give other
bytes, unless KingSong's compiler, its version, its settings and the original source were all known. The start-up code of all three parts
looks like that of Arm's own tools, as in Keil MDK (likely; version not known). Assembly avoids this: each instruction is already decided.

## Packaging
| Part | Needed after building | Checked |
|---|---|---|
| Controller | Fill up to a multiple of 128 bytes, then AES-256-CBC: see [encryption.md](controller/encryption.md) | Encrypting all 20 decrypted files again gives KingSong's files exactly (`verify.py`) |
| Battery, display | Nothing | Files are plain |

No signature was found in any part. The battery's bootloader checks only sums: see [bms/bootloader.md](bms/bootloader.md). The controller and display
bootloaders have not been seen, so they may check more. An identical file would pass any check; a changed one might not.

## The source can be changed, not only rebuilt
A file of plain numbers would also be identical, but would break after the first added instruction. Here every branch, constant, jump table and
pointer is a label, so the assembler works out the new distances. The generator stops if any byte, or any number that could be a pointer in a constant,
is not accounted for.

An identical build cannot show that a pointer was missed. `test_rebuild.py` can. It adds instructions at hundreds of random places, runs the moved and
original programs side by side in an emulator, and compares every instruction that runs, and RAM and the hardware registers after every call. It
runs start-up, then each function by itself with 5 sets of made-up inputs. The display also gets 29 real kinds of message.

| | Display | Controller | Battery |
|---|---|---|---|
| Places where code was added, in two copies | 354, 333 | 939, 933 | 619, 628 |
| Instructions moved, at least | 8,912 | 28,909 | 26,315 |
| Instructions that ran | 6,425 (70%) | 13,641 (47%) | 13,279 (50%) |
| Differences | None | None | None |
| One pointer broken on purpose | Noticed | Noticed | Noticed |

**How much this proves.** Breaking 24 battery pointers one at a time, the test noticed 13. The other 11 are used by code that these inputs do not reach.
The rest depends on the generator's own checks. Interrupts, task switching, timing and real hardware were not tested.

## Things that would have gone wrong
Addresses are for the versions above. All were read in the code, and those marked * were also seen in the emulator.

- **Pointers inside packed data.*** The starting values of RAM are compressed by Arm's linker. In the controller they hold 7 pointers into the program
  (`0x20000930` to `0x200009A4`). An identical build does not show this; after the first added instruction they would point to the wrong place.
  The source has these values as plain text, and the build packs them again.
- **The packing method.** Take a repeat of 3 to 255 bytes from the last 255 if it is longer than the run of zeros at that point, else the zeros, else a plain byte.
  With this, all 43 files that use the format pack to the same bytes (`tools/ram_values.py`). Eight older battery files and the battery bootloader do not have this table.
- **Data after a call.** Routines of Arm's maths library (`0x0800A376`, `0x0800A87E` in the display, `0x0801B920` in the controller) read a word placed
  behind the call and return after it. Ghidra shows some of these words as instructions, for example a branch at `0x0800A5D8` in the display that does not exist.
- **Jump tables after a call.** The battery program calls `0x08009660` with the table behind the call: a count, one byte for each case, one for the rest.
  `0x08005A6C` uses a table of 16-bit values and adds it to the program counter itself.
- **Pointers to before a table.** In the display `0x0800A0FC` and `0x0800A44E` point 0x80 and 0x10 bytes before their tables, into unrelated code.
- **Two encodings.** Arm's compiler writes `adds r0, r0, #1` in a form the GNU assembler never chooses. The source has the macros `adds_k`, `subs_k` and `nop_k`.
- **Fixed places.** The controller (`0x08008300`) and display (`0x08004300`) have a header that must not move, and the code before it leaves no room.
  New code goes after it. For the fields see [controller/reference.md](controller/reference.md#header).
- **Unicorn 2.1.4:*** a hook on memory writes spoils the processor flags. KingSong's own file then hangs at start-up. The test uses no such hooks.

## Limits when changing the source
- Variables in RAM are plain addresses and do not move. Starting values can be changed, but their total size must stay the same.
- The battery's processor has only short branches. If a function grows too much, the assembler refuses it.
- Code after a data word that follows a call to the maths routines above depends on exact distances. Leave it as it is.

## Before loading a changed program
This is about finding faults early, not a promise that it is safe. A fault in the controller can throw the rider. A battery program sets the limits that protect the cells.

1. Check whether the part's debug port is reachable and unlocked. If so, save the whole flash, bootloader included. Removing the read
   protection of an STM32F1-type chip erases it (general knowledge, not tried).
2. Read the bootloader to see what it checks and how it recovers.
3. Load the identical build first. That tests the way in, not the change.
4. Then make one small visible change, with the wheel on a stand or on a spare part. The display is the least dangerous place to start.

## Not known
- What the display and controller bootloaders check, and whether they recover from a bad image.
- Which Arm compiler version KingSong uses.
- Whether other versions rebuild as easily. Each needs its own entry in `tools/images.py`.

## Source
Our own reading of the files, and runs in the emulator. Tools used: Ghidra, Capstone, Unicorn, OpenSSL and the Arm GNU Toolchain
([21]-[23], [25] and [26] in [sources.md](sources.md#tools)).
