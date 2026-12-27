# How the display works

A short overview, then a detailed walk through version 1.13 in Python-like pseudocode. For the full message tables and code addresses, see
[display/reference.md](reference.md).

**How sure is this?** It comes from reading decompiled code; nothing was tested on a wheel. The [screens below](#4-what-the-screen-shows) are real
output of KingSong's code, run in an emulator. The [message check](#2-receiving-a-message) was also written as working Python and compared with
KingSong's code, with no differences found. What each message byte means comes mostly from the sending side, controller 2.55.
The rest was read only. "Likely" marks inference.

# Overview

The display is a small computer that draws what it is told. It makes no decisions about riding. The main controller sends it a short message with speed,
battery level, warnings and settings, and the display turns that into pictures and light effects.

                      ┌──> choose a screen ──> 16 x 16 dots
    controller ──> message ──> check ──> remember ──┤
        ^                                           └──> choose an effect ──> four light strips
        │                                                       ^
        └── short reply (version, music on)                 microphone

1. **Receive.** The controller sends 21 bytes. The display finds the start and checks the sum.
2. **Remember.** The values replace the previous ones.
3. **Draw.** About 100 times a second it picks a screen and draws it, dot by dot.
4. **Light.** At the same pace it picks one effect for the four light strips. Braking and turning are drawn over it.
5. **Reply.** Each message gets a short answer, mainly the version number and whether music mode is active.

What this means for a rider:
- **The display does not control the ride.** No code was found that sends the controller riding commands. If it fails, balance does not depend on it.
- **Speed is shown in whole km/h, as sent.** The display does no rounding or smoothing of its own.
- **If messages stop, screen and lights likely go dark** after about half a second. In the emulator the output that likely powers them stayed off when
  messages came back. Only a restart, unlocking or a padlock request turned it on again.
- **The lights are the warning you may not see.** At the third alarm speed the strips turn red (controller 2.55). They do not beep; the controller does that.
- **Error numbers only show at a standstill.** While the wheel moves, the screen keeps showing the riding page and the lights do not change for an
  error. A blinking battery bar, which means a battery warning, does show while riding.
- **An error number comes from the controller.** "Er 7" is the controller's own fault code minus 200.

# In detail

The code below is simplified and uses readable names. One pass of the main loop takes about a hundredth of a second.

## 1. What runs when
```python
def main_loop():                      # about 100 times a second
    handle_message_if_any()           # sections 2 and 3
    draw_screen()                     # section 4
    draw_lights()                     # section 5

def voice_task():                     # every 2 ms
    send_voice_number_pulses()        # section 6

def find_my_task():                   # 10 times a second
    press_tracker_button_if_asked()   # section 6

def startup_task():                   # once a second after start-up
    if update_asked: restart()        # section 7
```

## 2. Receiving a message
```python
def find_message(received):
    # The start may be shifted by a few bits, so every position is tried
    start = position of the bits for A5 55
    data, checksum = 15 bytes after it, 2 bytes after that
    if sum(data) == checksum:
        return data
```

The sum catches transmission errors. It does not show who sent the message.

## 3. What a message contains
```python
def handle(message):
    time_left = 50 passes                            # about half a second

    if type == 0x01: remember live status            # speed, battery, warnings
    if type == 0x02: remember update progress
    if type == 0x09: remember light styles and colours
    if type == 0x23: reply with the version
    if type == "FM": tracker button or reset
    if type == 0xB0: update_asked = True

def every_pass():
    if just_unlocked or padlock_asked: power_for_screen_and_lights.on()      # also switched on at start-up
    time_left -= 1
    if time_left == 0: power_for_screen_and_lights.off()
```

Live status is the normal message. It holds:

| Value | Used for |
|---|---|
| Power state | Which kind of screen to show |
| Speed, volts, amps, both battery levels | Numbers and battery bar |
| Page | Which riding page: speed, volts or amps |
| Error number | "Er" screen |
| Braking, turning left, turning right | Overlay on the lights |
| At or above the third alarm speed | Red warning effect |
| Battery warning of any kind | Battery bar blinks |
| Locked; stop mode | Padlock; stop icon |
| Brightness, lights off, music, miles | Settings |
| Voice message number | Passed on to another chip |

## 4. What the screen shows
```python
def draw_screen():
    if state == BATTERY_ONLY:      battery screen if charging, else off after 3 s
    if state == OFF:               off after 3 s
    if state == SHUTTING_DOWN:     scroll "16", then off

    scroll "KS 16" once                              # after switching on

    if state == LOCKED:
        padlock if the controller asks for it, else nothing
        off after about a minute without a padlock

    elif speed > 0:                                  # riding: errors are not shown here
        stop icon if stop_mode else riding page      # speed, volts or amps

    else:                                            # standing still, first match wins
        battery update progress                      # "buP"
        controller update progress (likely)          # "AuP"
        music bars, if music mode is active
        error:  "Er" and the number in turn
        battery percent or volts                     # in turn with the stop icon in stop mode
```

These are real screens, drawn by KingSong's code in the emulator:

    riding, 25 km/h    volts page         amps page
    #..............#   ................   ................
    #...###.###....#   .#######........   ...#.###........
    #......##......#   ....##..........   ..##....#.......
    #......##......#   ....##..........   ...#....#....##.
    ....###.###.....   ...#.####...#..#   ...#.###....#..#
    ....#......#....   ...#.#..#...#..#   ...#.#......#..#
    ....#......#....   ...#.#..#...#..#   ...#.#......####
    ....#######.....   ...#.####...#.#.   ...#.####...#..#
    ................   ............##..   ............#..#
    ................   ............#...   ............#..#
    ................   ................   ................
    #..............#   ................   ................
    ..###########...   ..###########...   ..###########...
    ..#########..#..   ..#########..#..   ..#########..#..
    ..#########..#..   ..#########..#..   ..#########..#..
    ..###########...   ..###########...   ..###########...

    standing still     error 7            locked
    ................   ................   ................
    .########.......   ................   ................
    .#..##..#.......   ................   ................
    .#..##..#...##.#   ................   ......####......
    .#####..#...###.   ........####....   .....#....#.....
    .#..##..#....#..   ...........#....   .....#....#.....
    .#..##..#...#...   ...........#....   .....#....#.....
    .########..#....   ..........#.....   ....########....
    ..........###...   ..........#.....   ....#......#....
    .........#.##...   ..........#.....   ....#.#.#..#....
    ................   ..........#.....   ....#.####.#....
    ................   ................   ....#......#....
    ..###########...   #######..#######   ....########....
    ..#########..#..   ######.##.######   ................
    ..#########..#..   ######.##.######   ................
    ..###########...   #######..#######   ................

On the speed page the dots along both edges move like a road. The error screen shows one bar per battery. In miles mode the display multiplies the speed by
0.62 and drops the fraction, so 25 km/h shows as 15, not 15.5.

## 5. The lights
```python
def draw_lights():
    # The first match wins
    if   lights_off:                     dark
    elif state in (STARTING, STOPPING):  start-up or shut-down effect
    elif music_mode and sound is loud:   bars that follow the music
    elif speed_warning:                  red, fading in and out
    elif speed > 1:                      riding effect, in the rider's style
    elif error:                          error effect, also red
    elif charging:                       charging effect
    else:                                idle effect

    if braking or turning:               # drawn on top, even with lights_off
        red and amber on both sides when braking
        amber on one side when turning, blinking about 3 times in 2 seconds
```

In the emulator:
- **Turning the lights off also turns off the red speed warning.** Brake and turn lights still work.
- An error changes the lights at a standstill, but not while riding.
- Music mode comes before the speed warning in the code, so it can hide it (read only).
- **Most effects come in two or more styles, and the controller says which.** With controller 2.55's own settings the
  start-up effect is a wipe that lights only part of each strip: 29, 17, 29 and 65 LEDs. Without them it fades all 80 in.
  See [reference.md](reference.md#screen-and-light-outputs).

**Braking** here means the wheel is slowing down, as measured by the controller. It is not a brake light switch.

Music mode listens with a microphone. It splits the sound into 16 pitch ranges, and adjusts itself to loud and quiet places. When it gets too quiet, the
normal effect returns. The app can also preview an effect for about 2.5 seconds.

## 6. Outputs for other chips
```python
def send_voice_number_pulses(number):
    repeat 3 times: on for number * 2 ms, off for the same time

def press_tracker_button():                          # new in 1.13
    a few short presses, then one long one, as the message asks
```

The voice number likely goes to a separate voice chip, which holds the recordings or has them beside it: they are in none of the three programs.

The tracker is likely a separate "Find My" module; the display only presses its button or resets it. **The S16 Pro has no such module** (the owner's word, 2026-12-27), so on this wheel
those two pins likely lead nowhere. The program drives them all the same.

## 7. Updating
```python
def startup_task():
    clear the update flag
    ...
    if update_asked:
        write the update flag; reply; restart()      # the bootloader takes over
```

Any `B0` message with a correct sum starts this. The new program is received and checked, if at all, by the bootloader, which has not been seen.
See [updates.md](../updates.md#display-update).

While a **battery** is being updated, the display shows "buP" and a number, using progress figures sent by the controller.

## 8. A ride, start to finish
1. The wheel is switched on. The display starts, and "KS 16" scrolls past.
2. At a standstill the screen shows the battery level, and the strips show the idle effect.
3. The rider sets off. The screen changes to speed, and the strips to the riding effect.
4. In a turn, one side blinks amber.
5. At the first and second alarm speed the controller only beeps. At the third the strips also fade in and out in red.
6. The rider slows down, and brake lights show on both sides.
7. The wheel is switched off. "16" scrolls past, the messages stop and everything goes dark.

## Try the code yourself
[display_model.py](../../tools/display_model.py) sends messages to KingSong's code and prints the screens above. Change the values in it to see others. It
also compares the message check with a readable Python version: 3,000 transfers, with no differences.

    .venv/bin/python tools/display_model.py

### A start from power-on
For a step-by-step description see [boot.md](boot.md), and for every message the [troubleshooting guide](../troubleshooting.md).

[boot_display.py](../../tools/boot_display.py) runs the whole of 1.13 in the emulator from the first instruction, as after switching on. The pictures are
decoded from the signals on the pins that drive the LEDs, not read from memory. All 1,599 pictures were the same as the program's own copy of the screen.

![Eight moments: "KS 16" scrolls past, 85% battery, riding at 5, 25 and 45 km/h, and "16" while switching off. The four lines under each are the light strips](boot.png)

The numbers are seconds after power-on. The first dots light up after 0.74 s. At 45 km/h the message also said "third alarm speed", so the strips are red.

Not real here:
- The messages from the controller are made up, and so is their timing. The controller program was not running.
- The emulated processor is never too busy, and the microphone hears nothing.
- The screen is drawn in white; its real colour is not known. The strip colours assume the usual order of green, red, blue. The order fits the red warning.
- Where the strips are on the wheel, and which way they run, is not known.

The font is part of the program: 23 signs, with digits, `-`, a blank, `E r b d u P A`, a percent sign, a lightning bolt, `V` and `I`.

## Where each part is in the code
| Section | Address in 1.13 |
|---|---|
| 1. Main loop; other tasks | `08004bd4`; `08009914`, `0800702c`, `08004a70` |
| 2. Receiving | `0800518c` |
| 3. Reading a message | Start of `08004bd4` |
| 4. Riding, battery, error, padlock and stop screens | `08007acc`, `0800721c`, `08007588`, `080076dc`, `08007678` |
| 4. Start-up and shut-down text | `08007bdc`, `080073f8` |
| 5. Choice of effect; brake and turn lights | End of `08004bd4`; `08006d68`, `08006e30` |
| 5. Speed warning, error, idle, charging, riding effects | `08008cf8`, `08009f74`, `080083c8`, `08007098`, `08007dcc` |
| 6. Voice pulses; tracker | `08009914`; `080082d0`, `080082e4` |
| 7. Update flag | `08008398` |

The sending side is `0801648c` in controller 2.55.

## Not known
- Which side each turn signal is on.
- What the output on pin PA2 does.
- What the voice chip says for each number.
- What the bootloader checks before it accepts a new program.
- The colour of the screen, and the real length and colour order of the light strips.

## Source
Our own reading of the files. The method follows nstimofeev's S22 work: [3] in [sources.md](../sources.md#firmware-projects).
