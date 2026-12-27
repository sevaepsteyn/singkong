# How the battery electronics (BMS) work

A short overview, then a detailed walk through version 2.19 in Python-like pseudocode. For the limits in every build, see
[bms/versions.md](versions.md). For the older program (1.91), see [bms/reference.md](reference.md).

**How sure is this?** It comes from reading decompiled code; nothing was tested on a battery. Three parts were also written as working Python and
compared with KingSong's compiled code in an emulator, with no differences found: [switching the output off](#4-switching-the-output-off),
the [cell voltage check](#3-checks-and-faults) and [balancing](#6-balancing). The rest was read only, unless noted. "Likely" marks inference.

# Overview

The BMS is a guard that sits inside each battery pack. It watches 20 groups of cells, and it holds two switches: one lets current out
(output), the other lets charging current in. The S16 Pro has two packs, and each has its own BMS running the same program.

    cells, current, temperatures
              │
              v
       battery chip ──> main loop: compare with limits ──> fault flags ──┬──> output switch ──> wheel
       (measures)              4 times a second                          ├──> charge switch <── charger
                                                                         ├──> fault light, log
                                                                         └──> controller, app
                                     ^
                                     └── "the wheel is in use" <── main controller

1. **Measure.** A separate battery chip measures cell voltages, current and temperatures. The main loop reads it.
2. **Compare.** Each value is checked against a warning limit and a stricter cut-off limit. A value must stay bad for a while to count.
3. **Decide.** Some faults switch off the output, others only charging. Low voltage alone does neither.
4. **Report.** Faults go to the controller, a blinking light and a log in memory.
5. **Look after the cells.** At rest it evens out the cell voltages. It also tracks the charge level and goes to sleep when idle.

What this means for a rider:
- **The controller can hold back the BMS.** While the wheel reports that it is in use, this program does not switch the output off for a fault.
  Cutting power would throw the rider off. The controller has to warn the rider instead.
- **Low voltage does not cut power in this program.** It is reported, and the controller must react. The older program (1.91) does ask for
  the output to be switched off when a cell falls below 2.5 V.
- **The battery chip may still act by itself.** It has its own current and short-circuit limits, which do not depend on this program.
- **Balancing only happens near full.** It needs a cell above 3.6 V and a wheel at rest. A pack that is never charged high is never balanced.
- **Leaving a pack empty puts it into deep sleep.** That protects the cells, but the pack then looks dead.

# In detail

The code below is simplified and uses readable names. Limits are the factory defaults; a battery can have other limits saved.

## 1. What runs when
```python
def main_loop():                      # 4 times a second
    update_state()                    # start-up, running, sleep; sections 3 to 5
    talk_to_battery_chip()            # section 2; also carries out the switch requests

def serial_task():                    # 100 times a second
    answer_messages()                 # section 9

def light_task():                     # about 7 times a second
    blink_fault_code()                # section 3

def log_task():                       # 10 times a second
    save_events()                     # up to 500 in a separate memory chip

def slow_task():                      # every 2 seconds
    read_clock(); read_humidity()

def when_nothing_else_runs():
    restart_for_update_if_asked(); sleep_if_asked(); reset_watchdog()
```

At start-up it loads the saved limits, or the defaults if both saved copies are damaged. Most checks start after about 3 seconds and the cell checks
after about 8 seconds.

## 2. Measuring
```python
def talk_to_battery_chip():           # 4 times a second
    current, pack_volts = chip.read()                # positive = charging
    update_charge_level(current)                     # section 7

    turn 1, 2: read cell voltages                    # each turn comes round every 1.25 s
    turn 3:    read temperatures
    turn 4, 5: convert the values; balance()         # section 6

    chip.set_switches(requests)
```

Packs come with one of two kinds of battery chip. One input pin tells the program which; see [bms/chips.md](chips.md).

## 3. Checks and faults
All checks work the same way. This is the cell voltage check:

```python
def check_cells(highest, lowest):     # 4 times a second
    if highest > 4.300: bad_high += 1
    if highest <= 4.200: bad_high = 0; clear(CELL_HIGH)
    if bad_high > 40: set(CELL_HIGH)                 # 40 bad readings, about 10 seconds

    if lowest < 2.500: bad_low += 1
    if lowest >= 3.000: bad_low = 0; clear(CELL_LOW)
    if bad_low > 40: set(CELL_LOW)
```

**A cell that goes bad at once is reported after about 20 s, not 10.** The program does not check the newest reading but a smoothed one: about 1.6 times a second it moves a fifth of the way to
the reading (`0800a200`). With a cell that jumps from 3.96 to 2.4 V this takes 8 s to pass 2.5 V, and then the 10 s begin. Run in the simulator from power-on, 2.19: a cell at 2.4 V 18 to 21 s,
one at 4.33 V 17.5 to 20.5 s. A cell that sinks slowly, as in riding, is smoothed too, but lags less.

Readings between the limit and the recovery value change nothing: the count is kept, and so is the fault.

| Check | Warning | Cut-off | Recovers at | Bad for |
|---|---|---|---|---|
| Cell high | 4.280 V | 4.300 V | 4.200 V | 10 s |
| Cell low | 2.800 V | 2.500 V | 3.000 V | 10 s |
| Pack high | 84.80 V | 85.00 V | 80.00 V | 1.3 s |
| Pack low | 56.00 V | 50.00 V | 56.67 V | 10 s |
| Charge current | 10 A | 11 A | | 4 s |
| Discharge current | 35 A | 40 A | | 2.5 s |
| Hot while charging | 60 °C | 65 °C | 50 °C | 13 s |
| Cold while charging | 0 °C | -5 °C | 0 °C | 13 s |
| Hot while discharging | 60 °C | 65 °C | 50 °C | 13 s |
| Cold while discharging | -10 °C | -20 °C | -10 °C | 13 s |
| Switches hot | 70 °C | 75 °C | 65 °C | 13 s |

"Cut-off" is the limit that sets the fault. What the fault does depends on the next two sections. The times are for the cut-off.

- The charging temperature limits apply when more than 0.2 A has flowed in for a few seconds and the wheel is not in use.
- The charge current check is skipped while the wheel is in use, so strong braking is not treated as a charging fault.
- **Each switch is checked by a voltage** (read, 2.19 at `08011148`, DVC1124 packs only): above 8 V while the switch is on and below 6 V while it is off, or a fault is reported after 25 s.
  Controller 2.55 then warns (run). 2.90's note "Cancel MOS fault alarm" is about such a check.
- A difference of more than 0.5 V between cells, or very damp air for a long time, sets a warning only.

The fault light repeats a blink code every 6 seconds:

| Blinks | Meaning |
|---|---|
| 1 | Too much current, or a short circuit |
| 2 | Voltage too high |
| 3 | Voltage too low |
| 4 | Too hot |
| 5 | Too cold |
| 6 | The battery chip does not answer |

## 4. Switching the output off
```python
def check_output():                   # 4 times a second
    serious = faults & {DISCHARGE_CURRENT, CHIP_CUTOFF, HOT_DISCHARGING, COLD_DISCHARGING}

    if in_use > 0 or not serious:
        wait = 6
    elif wait == 0:
        output.off()                                 # 7th bad pass in a row, about 1.75 s
    else:
        wait -= 1
```

`CELL_LOW` and `PACK_LOW` are not in the list. In the emulator, both flags set for 10 minutes on an idle wheel did not switch the output off.
They do stop the output from being switched **on** again.

**"In use" comes from the main controller.** Each time it asks for the battery's status, it also says whether the wheel is idle:

```python
def on_status_request(idle):
    in_use = 0 if idle else 1000                     # counts down 4 times a second: about 250 seconds
```

**Run from power-on in the simulator** (2.19 with a simulated battery chip and cells, `sim/engine/test/realpack.test.js`): at 45 A out, or with a sensor at 68 °C or all at -25 °C, the output goes off 1 to 2.5 s after the fault is set.
With the controller's "in use" the 45 A are reported and the output stays on; when the controller then says "at rest", it goes off within 3 s. A cell or the pack too low or too high leaves it on.
150 A are cut by the battery chip itself, in less than 0.1 s, also in use: that limit does not ask the program (the chip there is a model from its datasheet and this program).
With a healthy pack the output goes on by itself 12.9 s after power-on. Charging stays off without a charger.

**A rider who stands still counts as "at rest".** Run on the simulator with controller 2.55, a rider and two packs with 2.19, both packs at 68 °C (`sim/engine/test/supply.test.js`):
- **Riding:** the packs report the fault, the controller warns, and the power stays on.
- **Standing still, balanced on the wheel:** within 20 s both packs switch their output off. The wheel then has no power and nothing holds the rider up. The controller only warned before; it did not tilt the pedals back.
- **After riding and slowing to a stop** the controller told both packs "at rest" within 5 s of the speed falling below 1 km/h (one run by hand).
- **Too much current while riding:** a hard ride with one battery taken out drew 40 to 60 A from the other. Its pack reported the fault after about 3 s above 40 A and the controller warned; the output stayed on.
  With both batteries in, the same ride is 20 to 30 A for each pack, and nothing was reported.
- **One pack hot, the other healthy:** only the hot one goes off, and the other carries the wheel alone.

So with a battery warning, step off; do not wait on the wheel. How a real wheel is wired, and whether it has another source of power for that moment, is not known.

If the messages stop, for example because a wire breaks, the last "in use" stays valid for about 4 minutes. Controller 2.55 reports idle when the
wheel is slow with little current for a while, when the motor is off, or in stop mode.

After switching off, the BMS tries to switch on again after about a minute, when an input that likely detects a connected load changes. It does this at
most 10 times. Run in the simulator, 2.19: after a cut, pin PC07 went from low to high 70 s later and the output came on after 7 s; with the pin left alone, or going from high to low, it stayed off.
Putting a charger in also brought it back.

**One command ignores all of this.** Serial command `9B` asks for the output to be switched off at once, without checking whether the wheel is in use.
No login check was found for it in the BMS. A phone cannot send it through controller 2.55: every Bluetooth command was tried in the emulator. See
[controller/reference.md](../controller/reference.md#commands-passed-on-to-the-battery).

**Other builds.** All 12 builds of the newer program leave low voltage out of the list. In 1.91, the cell-low flag alone made the safety check
ask for output off (run in the emulator). No "in use" exception was found there. The other old builds contain the same check pattern, but were not read in full.

## 5. Charging
```python
def check_charging():                 # 4 times a second
    if charger was just connected:
        clear_faults(); output.on()
        then, about 1.5 s later: charge.on()         # only if the chip confirms the output is on

    if any of (cell or pack too high, too much current, any temperature fault,
               battery chip fault, battery full) for about 1.75 s:
        charge.off()

def is_full():
    return pack is close to its full voltage and charge level >= 99.9%, for 75 s
```

Braking also pushes current into the pack. The charge switch turns on only for a charger, so braking current likely takes another path, and
switching charging off likely does not block it.

## 6. Balancing
Cells drift apart with use. The pack is full when the highest cell is full, and empty when the lowest one is, so differences cost range.
The BMS drains the high cells a little through resistors.

```python
def cells_to_drain(cells):
    if in_use or highest <= 3.600 or highest - lowest <= 0.020:       # 0.030 V on SPI-chip packs
        return none
    return [cell for cell in cells if cell > (average + highest) / 2 and cell > 3.600]

# Repeats about every 16 s: 10 s of measuring without draining, then 6 s of draining
```

It can keep the pack awake for up to 24 hours to do this. So leaving a wheel at rest after a full charge gives it time to balance.

## 7. Charge level
```python
def update_charge_level(current):     # 4 times a second
    charge += current * time                         # counting what goes in and out
    level = charge / capacity

    expected = level_from_voltage(cell_volts, corrected for current and resistance)
    level moves slowly towards expected              # counting alone would drift

    if discharged since last count >= 0.9 * capacity:
        cycles += 1; capacity falls slightly
```

The starting capacity is read from the battery's serial number. The voltage that counts as full is learned over time.

## 8. Sleep
```python
def check_sleep():                    # 4 times a second
    busy = (in_use or charger or button or balancing
            or abs(current) > 0.5 or message in the last 50 s)

    if not busy for about 60 s:
        light_sleep()

    if lowest_cell < 2.500 for about 145 s and not in_use and abs(current) < 0.5:
        output.off(); charge.off()
        deep_sleep()                                 # sooner if the average cell is below 2.0 V
```

**Two pins must be high before a pack counts as idle** (2.19, `0800c36c`; run and read): PA03 and PC10. What they are wired to is not known. With both high and nothing else going on, the count rises four
times a second and the program goes to sleep after about 63 s. If either is low it stays awake. In the simulator both are low, so a pack there never sleeps; its sleep also uses a part that is not modelled (the edges of outside pins, `INTM`).

The switch-off for low cells at rest was also run in the emulator: it happened at rest, and did not happen while in use.

During sleep the battery chip's current limit is lowered to 15 A, so that a sudden load wakes the BMS. In normal use its limits are likely 100 A for 75 ms, and
200 A for a short circuit: [chips.md](chips.md#dvc1124).

## 9. Messages
The controller talks to battery 1. Battery 1 passes on anything addressed to battery 2, and sends the answers back.

    controller <──> battery 1 <──> battery 2

Messages are text: `~`, version, address, command, data, checksum. The main commands:

| Command | Does |
|---|---|
| `42` | Sends cell voltages, current, temperatures and charge level |
| `44` | Sends faults; also carries the "in use" signal |
| `9A`, `9B` | Switch charging or output on and off |
| `9C`, `9D` | Sleep |
| `A1` | Reads a log entry |
| `A4` | Restores the default limits |
| `C1`, `C2`, `C3` | Version; serial number |
| `D0` to `E7` | Read and change limits |
| `FF` | Clears faults, or restarts for an update |

How the controller reacts to each fault: [controller/reference.md](../controller/reference.md#battery-faults).
No login check was found in the battery for any command; the controller filters what a phone can send. An update sets a flag and restarts; the bootloader does the rest. See [updates.md](../updates.md#battery-update).

## 10. A ride, start to finish
1. The wheel is switched on. Its messages wake the BMS, or keep it awake.
2. The rider sets off. The controller reports "in use", and faults no longer switch the output off.
3. Under hard acceleration the current passes 40 A for 3 seconds. The BMS reports a fault; the controller warns the rider.
4. Braking pushes current back in. The charge current check is off, so this is not a fault.
5. Near empty, a cell falls below 2.8 V, then 2.5 V. The BMS reports it, but power stays on. The controller
   warns, and tilts the pedals back: with 2.55 below 20 km/h, with 2.51 to 2.54 only below 3, with 2.37 to 2.50 at any speed.
6. The rider stops and the controller reports idle. From now on faults can switch the output off.
7. The charger is connected. Old faults are cleared, and output and charging are switched on.
8. The pack is full, charging stops and the BMS balances the cells. Then it goes to sleep.

## Try the code yourself
[bms_model.py](../../tools/bms_model.py) has working Python for the output switch, cell check and balancing. Running it compares them with
KingSong's code: 12,000, 15,600 and 2,000 cases, with no differences.

    .venv/bin/python tools/bms_model.py

## Where each part is in the code
| Section | Address in 2.19 |
|---|---|
| 1. Main loop; states; other tasks | `0800dfc0`; `080045d4`; `08008e30`, `0800d458`, `080041e8`, `0800e130` |
| 2. Battery chip; current and voltage | `0800ba24`; `0800b7e8` |
| 3. All checks; cell check; default limits; light | `080116b0`; `08010724`; `0800cdfc`; `0800e804`, `08010c60` |
| 4, 5. Both switches; which faults count | `0800c888`; `0800c794`, `0800c7d8`, `0800c6e8` |
| 6. Balancing | `0800a200` |
| 7. Charge level; capacity | `080065c8`; `08008548`, `0800fab8` |
| 8. Sleep | `0800c36c`, `0800e4e0` |
| 9. Passing messages on | `08009554`, `080094e4` |

## Not known
- Whether the battery chip cuts power on low cell voltage by itself.
- Which way current flows for a third chip limit, 40 A; likely into the pack. The delay written is the chip's longest, 1.02 s by its datasheet. If it is discharge, the chip could cut power while riding.
- How the two switches are wired, and so whether braking current can always get into the pack.

## Source
Our own reading of the files. The method follows nstimofeev's S22 work: [3] in [sources.md](../sources.md#firmware-projects).
