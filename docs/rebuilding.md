# Rebuilding the firmware from source

Can KingSong's files be taken apart and put back together exactly? This page says what was tried on 2026-12-25 and what was learned.
**Nothing built here was loaded onto a wheel.** Commands are in [tools.md](tools.md#rebuilding).
The source itself is not shared, because it is KingSong's program in another form. The script that makes it is.

| Part | Version | Result |
|---|---|---|
| Display | 1.13 | Identical: 28,236 bytes, SHA-256 `2fd89106...ff751310` |

## Why assembly and not C
Ghidra's C is for reading. It has made-up variables, raw addresses and missing types, so it does not compile. Even good C would give other
bytes, unless KingSong's compiler, its version, its settings and the original source were all known. The start-up code of all three parts
looks like that of Arm's own tools, as in Keil MDK (likely; version not known). Assembly avoids this: each instruction is already decided.

## Packaging
| Part | Needed after building | Checked |
|---|---|---|
| Controller | AES-256-CBC, see [encryption.md](controller/encryption.md) | Encrypting all 20 decrypted files again gives KingSong's files exactly |
| Battery, display | Nothing | Files are plain |

No signature was found in any part. The controller and display bootloaders have not been seen, so they may check more. An identical file would
pass any check; a changed one might not.

## The source can be changed, not only rebuilt
A file of plain numbers would also be identical, but would break after the first added instruction. Here every branch, constant, jump table and
pointer is a label, so the assembler works out the new distances. The generator stops if any byte is not accounted for.

An identical build cannot show that a pointer was missed. `test_display_rebuild.py` can: it adds instructions at about 300 random places, runs the
moved and original programs side by side in an emulator, and compares every instruction, all RAM and the hardware registers.

| Display 1.13 | |
|---|---|
| Moved | 9,063 and 9,012 of 9,218 instructions, in two builds |
| Compared | Start-up, 29 messages with 12 passes each, then every function once |
| Ran | 6,079 instructions; no difference |
| One pointer broken on purpose | Noticed, as wrong dots on the screen |
| Not tested | The other 3,139 instructions, interrupts, task switching, timing, real hardware |

## Things that would have gone wrong
- **Data after a call.** Two routines of Arm's maths library (`0x0800A376`, `0x0800A87E` in the display) read a word placed behind the call and return after
  it. Ghidra shows some of these words as instructions, for example a branch at `0x0800A5D8` that does not exist.
- **Pointers to before a table.** `0x0800A0FC` and `0x0800A44E` point 0x80 and 0x10 bytes before their tables, into unrelated code. They must follow the table.
- **Two encodings.** Arm's compiler writes `adds r0, r0, #1` in a form the GNU assembler never chooses. The source has the macros `adds_k` and `subs_k` for it.
- **Fixed places.** The display's header at `0x08004300` must not move, and the code before it leaves no room. New code goes after `0x08004320`.
- **Starting values of RAM** are compressed by Arm's linker. In the display they hold no pointers into the program, so they can stay as they are.
- **Unicorn 2.1.4:** a hook on memory writes spoils the processor flags. KingSong's own file then hangs at start-up. The test uses no such hooks.

## Before loading a changed display program
The order that keeps a way back:
1. Check whether the display's debug port is reachable and unlocked. If so, save the whole flash, bootloader included. Removing the read
   protection of an STM32F1-type chip erases it (general knowledge, not tried).
2. Read the bootloader to see what it checks and how it recovers.
3. Load the identical build first. That tests the way in, not the change.
4. Then make one small visible change, with the wheel on a stand or on a spare display.

## Not known
- What the display and controller bootloaders check, and whether they recover from a bad image.
- Which Arm compiler version KingSong uses.

## Source
Our own reading of the files, and runs in the emulator. Tools used: Ghidra, Capstone, Unicorn and the Arm GNU Toolchain
([21]-[23] and [26] in [sources.md](sources.md#tools)).
