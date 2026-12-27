# Progress: code-reading

Branch `code-reading`, worktree `worktrees/code-reading`, made from main at `66102a1` on 2026-12-26.
**Paused on 2026-12-26 at about 19:15 at the owner's word (usage limit).** Both questions are answered; the answers are
below and are **not yet in `docs/`**. The tests are committed; no `verify.py` run was made on this branch.

## Goal
Close two "Not known" entries by reading KingSong's code (the owner's word, 2026-12-26):

1. **Controller:** converter 2 measures pin PA0 sixteen times in every PWM period and the program never reads the result
   ([controller/reference.md](docs/controller/reference.md#board-wiring), bullet and "Not known").
2. **Display:** with controller 2.55's messages, display 1.13 lights only the first 29, 17, 29 and 65 LEDs of its strips
   while "KS 16" shows ([display/reference.md](docs/display/reference.md#not-known), `docs/real-parts-plan.md`).

## Answer 1: KingSong's program really does it; our converter model is right by the manual
Read in the code of 2.55; the set-up checked in the probe for all 20 versions; the timing run in the simulator (2.55, 2.37, 2.48).
- **Set-up, `0800b18c`.** Converter 2 (`40012800`) is set by the library routine `08008804` with: independent mode,
  "scan" on, not continuous, start by software (`E0000`), left-aligned (`800`), **number of inputs 0**. The routine writes
  (number - 1) & FF into the length field, so register `4001282C` becomes `0FF00000`: length field 15, **16 places**. The
  program never writes that converter's input registers (`+30`, `+34`), so all 16 places are input 0 (PA0). For converter 1
  the same routine is given 9 inputs and "continuous". Control register 1 ends as `180` (scan, interrupt for the second list).
- **What starts it, `0800f018`** (timer 1's update handler): it calls `0800be90`, which calls `080087a8(converter 2, 1000)`:
  read control register 2, clear bits 12-14, set `1000`, write it back. The trigger choice is already `1000`, so the write
  changes nothing and leaves "on" set. By the manual [31] (11.3.1, 11.3.4, and the ADON note in 11.12.3: a conversion
  starts when ADON is 1 and 1 is written, unless another bit of the register changes in the same write) that starts the
  first list. The handler then writes the second list (`0800be40`) and sets bit 15 (a change: starts nothing). The
  converter's handler (`0800863c` -> `0800b1a0` -> `0800baf0`) clears bit 15 again after each current measurement. So three
  writes a period, one of them unchanged: the 48,000 and 16,000 a second seen before.
- **Nobody reads it.** Converter 2's base address is used only in `0800b18c`, `0800863c` (status), `0800bd80` (control 2)
  and through the pointer at `20000298` in `0800baf0`, `0800bb18`, `0800bc90`, `0800be40`, `0800be90`, `0800f018`: offsets
  0, 4, 8, 10, 2C, 38, 3C, 40 only; never 4C. No interrupt for the first list (bit 5 of control 1 is clear). Not a pair:
  converter 1's control 1 is `100` (pair field 0), so the upper half of `4001244C` is not converter 2's result [31, 11.12.14],
  and the transfer channel copies 16-bit values, 9 of them, from `4001244C` to `20003350` (`0800bde0`). Only converter 1
  can ask for transfers [31, 11.12.3]. All 20 files hold the same converter addresses (words `40012400` x2, `40012408`,
  `4001244C`, `40012800` x2, `40012808`); the probe shows the same registers in all 20.
- **PA0** is the battery-current input, which converter 1 also measures (third in its list). Converter 2 measures it only
  because its input registers are zero.
- **Timing, run in the simulator:** the list starts at the unchanged write, 32 us after the current trigger, takes 16 x 14
  converter clocks = 18.7 us, and is over 9.9 us (2.55, 2.48) or 20 us (2.37) before the next trigger. In 5 s of riding no
  trigger came while the list ran. **The page's "In the simulator the triggered measurement breaks into them" is wrong
  for these rides and must be corrected.**
- **Seen on the way, not followed:** about 2 to 4 triggers a second start no current measurement in the simulator
  (15,996 results for 8,000 triggers). Likely the converter's handler ran late and cleared bit 15 after the timer's handler
  had set it. Depends on our guessed instruction times.
- **Still not known:** a chip was not measured, so that a real chip follows the manual here is not shown. Whether both
  converters sampling PA0 at overlapping times disturbs the battery-current reading (the manual warns against it for the
  pair modes, 11.9.1). Whether KingSong meant the length 0.
- The manual was opened again on 2026-12-26 (Rev 21, sections 11.3.1, 11.3.4, 11.3.8, 11.3.9, 11.9.1, 11.12.2, 11.12.3,
  11.12.9, 11.12.14). Add these to [31] in `docs/sources.md`. No new source.

## Answer 2: a pattern's shape, not the strips' length and not our decoder
Read in the code of display 1.13 and controller 2.55; run in the JavaScript simulator (2.55 with 1.13).
- 29, 17, 29 and 65 are the **finished state of style 2 of the start-up effect**, `080093f0` (display 1.13). A counter
  (`20000630`) goes up by one in each pass to 180. Strip 2 (`2000034C`): LED counter/5 for counts 0 to 80, so LEDs 0-16.
  Strip 4 (`2000052C`): LED counter/3 and LED 64 - counter/3 for counts 0 to 96, so LEDs 0-64, from both ends. Strip 1
  (`2000025C`): LED (counter - 96)/3 for counts 96 to 180, so LEDs 0-28. Strip 3 (`2000043C`) is a copy of strip 1.
  Routines `080094b8` (up) and `08009508` (down). Nothing else is lit. In the run the wipe goes from 1.64 s to 3.35 s.
- Style 1, `08009354`, fades all 80 LEDs of every strip in. The display's own starting styles are all 1 (`2000061D` on,
  ten bytes), which is why `tools/boot_display.py`, which sends no light-settings message, lights all 80.
- **The style comes from the controller.** Message `09` with byte 2 = 0 carries ten styles (display: copied to `2000061D`
  in `08004bd4`). Controller 2.55 sends them from `20000620` (`0801648c`), loaded from its saved settings at `2000327A`
  (`08017bc0`); a new chip's are 2, 2, 2, 1, 2, 1, 2, 1, 1, 1 (`080188d8`). On the wire at 1.03 s:
  `A5 55 09 00 00 02 02 02 01 02 01 02 01 01 01`. A phone command can change them (`08010350`, not followed).
- Read only, not run: style 2 of the shut-down effect (`08008f80`) first lights all 80 LEDs of every strip, then darkens
  strip 1/3 from LED 23 down, strip 2 from 16 down, strip 4 from 32 up to 64 and from 31 down.
- **Still not known:** the strips' real lengths. The wipe may hint at them (17, 29, 65); other effects write 76 or 80.

## Done (committed)
- `sim/engine/test/unread.test.js` (new, passes, 25 s): rides 2.55 and 2.37 and checks answer 1's run.
- `sim/engine/test/converter.test.js`: one test with KingSong's register values (passes).
- `sim/tests/test_controller.py`: `test_spare_list_of_converter_2`, all 20 versions (passes, 50 s).
- No engine or page code was changed. `sim/web/architecture.js` says only "which the program does not read": still true.

## Exactly where it stopped
An addition to `sim/engine/test/realdisplay.test.js` (the styles message and the wipe's growth) was written, **not run to
the end**, and taken out again. Nothing in `docs/` is changed yet.

## Next three steps
1. Write the answers into `docs/`: `controller/reference.md` (the Converter 2 row, the bullet at "Converter 2 also
   measures PA0", the "Not known" entry), `simulator.md` ("Found on the way", near line 774), `display/reference.md`
   (light section and "Not known"), `display/overview.md` (start-up styles), `real-parts-plan.md` (line 44), `sources.md` [31],
   `docs/tools.md` (a row for `unread.test.js`).
2. Put the assertion on the styles message back in `realdisplay.test.js` and correct its comment at "only the first 29,
   17, 29 and 65"; run that file through `verify.py realdisplay`.
3. `.venv/bin/python tools/verify.py --changed`, then the full `--jobs 8` run, and report.

## Where things are
- Last `verify.py`: none on this branch. Run singly and passing: `unread.test.js`, `converter.test.js`, `sim.tests.test_controller`.
- Commands used: `tools/showfn.py analysis/controller/2.55 0800b18c`, `... 0800f018`, `tools/showfn.py analysis/display/1.13 080093f0`,
  `.venv/bin/python -m sim.probe 2.55 20000000` (converter registers).
