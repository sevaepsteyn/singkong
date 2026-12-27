# How the main controller works

A short overview, then a detailed walk through version 2.55 in Python-like pseudocode. For settings, fault tables and code
addresses, see [controller/reference.md](reference.md).

**How sure is this?** It comes from reading decompiled code; nothing was tested on a wheel. The [balance](#4-balance) step and the target tilt
in [tilt-back](#5-tilt-back-and-acceleration-assist) were also written as working Python and compared with KingSong's compiled code in an
emulator, with no differences found. The rest was read only. "Likely" marks inference.

# Overview

The controller keeps the wheel under the rider, much like balancing a broom on your hand. It measures how far the wheel leans, then drives
the motor to bring it back level. When the rider leans forward, the wheel has to speed up to stay underneath.

    motion sensor ──> how far is it leaning? ──┐
                                               v
    speed, load, battery ──> pedal angle ──> balance ──> limits ──> motor
          and settings        to aim for                              │
                                 ^                                    │
                                 └──── wheel speed, motor current <───┘

1. **Measure.** 2,000 times a second it reads the motion sensor and works out the lean angle.
2. **Choose a pedal angle.** Normally level. Tilt-back and acceleration assist change this target, and nothing else.
3. **Balance.** It turns the difference between the two angles into motor drive.
4. **Limit.** Drive is cut back if the motor or battery current would be too high.
5. **Drive the motor.** The result becomes voltages on the three motor wires.
6. **Supervise.** Slower tasks watch temperature, voltage and speed. They beep, lower the speed limit or force a tilt-back.

Four things follow from this design:
- **The controller cannot simply slow the wheel down.** To slow down, the wheel must first move ahead of the rider. Raising the pedals makes
  the rider lean back, which does that.
- **Balancing needs spare motor power.** The faster the wheel turns, the more drive is needed just to keep up. When none is left,
  the wheel cannot catch the rider. This is why there are limits and alarms for motor load.
- **A lower battery means a lower safe speed,** because there is less voltage to drive the motor.
- **Tilt-back is only a request.** It changes the angle the wheel aims for. It does not limit speed.

# In detail

The code below is simplified and uses readable names. Speeds are in km/h, angles in degrees, and drive runs from 0 to 30,000 (full).

## 1. What runs when
A hardware timer wakes each task. The motor code runs in an interrupt, ahead of all of them.

```python
def every_current_measurement():      # interrupt
    find_rotor_angle()                # from the three Hall sensors
    drive_motor()                     # section 7

def balance_task():                   # 2,000 times a second
    lean = read_motion_sensor()       # section 2
    wanted_drive = balance(lean)      # section 4

def motion_task():                    # 100 times a second
    update_riding_state()             # sections 3 and 5
    update_current_limits()           # section 6
    check_stop_mode()

def main_task():                      # 50 times a second
    update_power_state()              # on, settings, ready, locked, off
    update_measurements()             # voltage, temperature, assist, cold limit
    check_faults()                    # section 8
    update_speed_and_current()
    send_status_to_phone()
    check_charging(); beep_if_needed()

def slow_task():                      # 20 times a second, work shared over 4 turns
    turn 1: poll_batteries(); rear_lights()       # so 5 times a second
    turn 3: headlight(); adjust_ride_mode()       # so 5 times a second
```

Two more tasks handle Bluetooth, display and battery messages (50 times a second, or when data arrives) and the light strips
(500 times a second).

## 2. Which way is up?
The motion sensor has two parts. The gyroscope reacts fast but drifts. The accelerometer does not drift, but shakes with every
bump. The controller trusts the gyroscope and lets the accelerometer correct it slowly.

```python
def read_motion_sensor():
    accel, gyro = sensor.read() - calibration

    accel_angle = arctan(accel)                      # noisy but does not drift
    trust = {riding: 1, engaging: 3, idle: 48}[state] / 16384

    pitch = (pitch + gyro.pitch) * (1 - trust) + accel_angle.pitch * trust
    roll  = (roll  + gyro.roll)  * (1 - trust) + accel_angle.roll  * trust
    return pitch - rider_level_setting
```

While riding, the accelerometer correction takes about 8 seconds to act; when idle, about 0.2 seconds. The gyroscope's drift is measured
when the wheel is below 2 km/h, over about 50 seconds. Pedals that are slowly coming level then look like drift too:
see [reference.md](reference.md#how-fast-the-tilt-back-goes-away).

## 3. Riding states
```python
def update_riding_state():
    if state == STARTING:
        wait(0.4 s); check_current_sensors(); state = READY

    elif state == READY:                             # motor off
        if locked:                 state = LOCKED
        elif calibration_asked:    state = CALIBRATING
        elif (abs(pitch) < 10 and abs(roll) < 10 and speed < 2
              and upright and powered and not charging
              and not stop_mode and not hall_fault and not just_fallen):
            target_angle = current pedal angle        # no jump when it engages
            state = ENGAGING

    elif state == ENGAGING:
        move target_angle to level at 5 degrees a second
        if level: state = RIDING

    elif state == RIDING:
        update_target_angle()                        # section 5
        if forced_tiltback_requested: state = FORCED_TILTBACK

    elif state == FORCED_TILTBACK:
        target = 20 if speed <= 12 else 15           # degrees, against the direction of travel
        move target_angle to target at 2.4 degrees a second

    if state in (RIDING, FORCED_TILTBACK) and fallen():
        motor_off(); state = READY                   # cannot engage again for 2 seconds

def fallen():
    # cut_roll is 40 degrees at low speed. It rises above 6 km/h, up to the setting (70 at most)
    return abs(pitch) >= 48 or abs(roll) >= 70 or abs(roll) >= cut_roll
```

There is no way back from forced tilt-back to normal riding in this code. The wheel has to be stopped so that the motor cuts out.

**Stop mode** (the lift switch, or a double tap) switches the motor off and keeps the wheel from engaging. It works only almost at a
standstill: pressed while rolling, the switch is refused until it has been let go. The tilt is not looked at. This is how the wheel is
put on its stand: see [The lift switch and the stand](reference.md#the-lift-switch-and-the-stand).

## 4. Balance
This is the heart of the firmware. It adds three things: the lean, the current speed and the current load.

```python
def balance(pitch, pitch_rate, wheel_speed, motor_current):
    # 1. LEAN: further and faster means more drive
    error = clamp(pitch + target_angle, -15, 15)
    lean  = P * error
    lean += CURVE * error * abs(error)               # large leans count extra
    lean += PUSH * soft_step(lean)                   # helps with very small leans, then levels off
    lean += D * pitch_rate                           # resists sudden movement
    lean  = smooth_over_4_steps(lean)

    # 2. SPEED: what the turning motor needs just to keep going
    speed_drive = SPEED * smooth(wheel_speed)

    # 3. LOAD: more drive when the motor is already working hard
    load = LOAD * motor_current                      # small currents are ignored
    if load opposes travel: fade it out as speed rises

    # A low battery needs more drive for the same effect
    drive = (lean + speed_drive + load) * 76 / battery_volts     # corrected between 64 and 82 V

    # After engaging, strength builds up instead of arriving at once
    return clamp(drive, -authority, authority)
```

The speed part is large. At 76 V it uses all the drive at about 57 km/h without field weakening. Leaning needs drive on top of that. This is an
estimate from the default settings, not a measured top speed.

**Ride modes** only change the numbers in capitals. After a reset, strength is 50%:

| Mode number | P (at 100%) | D | CURVE |
|---|---|---|---|
| 0, likely hard | 90 | 200 | 3000 |
| 1, used after a reset, likely medium | 50 | 180 | 2000 |
| 2, likely soft | 10 | 160 | 2000 |

```python
P = mode.P * clamp(ride_mode_percent, 20, 100) / 100

# From 8 to 40 km/h the wheel gradually gets firmer. D rises by up to 220 in mode 0,
# 147 in mode 1 and 73 in mode 2. P rises slightly.
```

These changes are made slowly: the full rise in D would take about 44 seconds.

**Field weakening** lets the motor turn faster than the battery voltage would normally allow, at the cost of extra current:

```python
if abs(speed_drive) > 16000:                         # from about 31 km/h at 76 V
    wanted = min(1600, (abs(speed_drive) * 2 - 32000) / 15)      # maximum from about 53 km/h
else:
    wanted = 0
maximum = 1600 if load_setting > 85 else 1600 * field_weakening_percent / 100
weakening moves towards wanted, up to maximum
```

## 5. Tilt-back and acceleration assist
First, how far the speed limit has to come down:

```python
def working_limit():
    limit = min(rider_limit, 75)                     # "off" is stored as 200 and skips this
    if volts <= 70:
        share = (volts - 60) / 10                    # 1 at 70 V, 0 at 60 V
        limit = min(rider_limit, 25 + share * (limit - 25))
    if battery_temperature < 8:                      # Celsius
        limit = min(limit, 30 + 46 * battery_temperature / 8)
    if hall_fault:
        limit = min(limit, falling towards 3)
    return min(limit, 76)
```

Then the pedal angle:

```python
def update_target_angle():                           # 100 times a second
    over = abs(speed) - (working_limit() + 4)        # nothing happens for the first 4 km/h
    from_speed = 16 * (over / 3) ** 2                if over > 0 else 0

    over = drive_percent - load_setting              # 85% after a reset
    from_load  = 16 * (over / 20) ** 2               if over > 0 else 0

    wanted = min(16, max(from_speed, from_load))     # the larger wins; they do not add up

    # Move slowly: 0.5 to 3.6 degrees a second, but at most 1.5 above 30 km/h
    # Going back to level is three times slower: 0.17 to 1.2 degrees a second, slowest at the end
    tiltback moves towards wanted

    # Assist: the harder the wheel accelerates, the more the pedals help
    assist = based on how fast speed_drive is changing, up to the rider's setting
    assist fades to nothing as tiltback reaches 2.5 degrees

    target_angle = clamp(tiltback + assist, -16, 16)
```

**The pedals stay tilted long after you slow down.** Once the wheel is below the limit the program lets them back at its own
slow pace, which depends only on how far they still have to go, not on the speed or on having stopped:

| Tilted back by | 16° | 8° | 4° | 2° |
|---|---|---|---|---|
| Seconds until level | 34 | 25 | 17 | 11 |

So after a tilt-back and a quick stop, expect to stand on tilted pedals for 10 to 25 seconds. This is KingSong's code, the same in all
20 versions, run in the emulator; nobody timed it on a wheel. See [reference.md](reference.md#how-fast-the-tilt-back-goes-away).

The 4 km/h margin and slow movement are why speed tilt-back arrives late. See [controller/tilt-back.md](tilt-back.md).

## 6. Current limits
```python
def limit_drive(drive):                              # runs in the motor interrupt
    # Battery current: the more motor current flows, the less drive is allowed
    if motor_current is not small and drive pushes the same way:
        drive = clamp(drive, battery_current_limit / motor_current)

    # Motor current: allowed drive = what the speed needs + what the limit adds
    return clamp(drive, speed_voltage + motor_current_limit * resistance)

def update_current_limits():                         # 100 times a second
    if wheel has been rolling for 0.6 s:
        motor_current_limit rises to 200% over about 1 s
        any overload reduction wears off
    elif drive is being limited:                     # stuck, for example against a kerb
        overload += 1
        both limits fall, to about a third at worst
```

So the motor gets its full current only when the wheel is turning. Pushing hard while stuck lowers the limits within seconds, which
protects the motor and its electronics.

## 7. Motor
```python
def drive_motor():
    a, b = phase currents
    turning, field = rotate(a, b, by=rotor_angle)    # current that turns / that only magnetises

    Vq = limit_drive(wanted_drive)                   # section 6
    Vd = control(field, target=-weakening)           # section 4
    Vq, Vd = fit_into_available_voltage(Vq, Vd)

    set_three_phase_pwm(rotate_back(Vq, Vd))
```

This is field-oriented control, with one notable difference: **balance sets the turning voltage directly.** There is no separate loop
that aims for an exact motor current. Current is only capped, and fed back into the balance step.

The rotor angle comes from three Hall sensors, which give six positions per electrical turn. Between them the angle is estimated from speed.

## 8. Warnings and faults
```python
def check_faults():                                  # 50 times a second
    if (volts > 95 for 0.8 s or (volts < 60 for 4 s and riding)
            or electronics >= 80 C or serious_battery_fault
            or (motor_hot and speed < 6)):
        shake_motor = True                           # new in 2.55
        if speed has been below 20 for 0.6 s:        # 2.51 to 2.54: below 3. 2.37 to 2.50: at any speed
            forced_tiltback_requested = True

    if hall_fault: speed_limit falls; warn()
    if speed > 46 and drive > 31500 and motor_current is low for 3 s:
        motor_off()                                  # likely lifted and spinning freely

def beep_if_needed():
    if   low_battery and speed >= working_limit - 1: 5 beeps a second
    elif speed >= alarm_3: 5 beeps a second          # or a voice message
    elif speed >= alarm_2: 3 beeps a second
    elif speed >= alarm_1: 2 beeps a second

    if speed > 20 and (current > limit or drive_percent > load_setting): alarm()
```

**The speed beeps compare speed directly with the settings.** They do not have tilt-back's margin or delay.

## 9. A ride, start to finish
1. Power on: settings load, sensors are checked, and the state becomes READY.
2. The rider levels the wheel. It engages and builds up strength.
3. The rider leans forward. The error grows, drive rises and the wheel speeds up.
4. At the first alarm speed it beeps. Tilt-back does nothing yet.
5. More than 4 km/h over the limit, the pedals start to rise, slowly at first.
6. The rider leans back. The error changes sign, the motor brakes and charges the battery.
7. The rider steps off and the wheel tips over. The motor cuts out and the state returns to READY.
8. After the idle time without riding, it switches off.

## 10. What the wheel remembers about each ride
**The wheel keeps a diary of its use in a separate flash chip.** It has two parts (read in the code, and run in the simulator; no real wheel's log was read):

- **A line for each time it was switched off:** when it was switched on and off, the distance, the odometer, the highest and the average speed,
  the battery's voltage, current and power, the energy, and the highest temperatures. There is room for more than 16,000 of them.
- **A line for each event:** switching on, starting to balance, every warning, the motor cutting out, switching off, each with the speed, battery, motor drive and
  tilt of that moment. When the motor cuts out, as in a fall, it also keeps **the 27 seconds before it**, about two lines a second.

What that means for you:
- **It shows when, how far and how fast the wheel was ridden,** and what happened before a fall. It does not hold where you were: the wheel has no position to store.
- **It is not erased by switching off** (that is when it is written). Factory settings were not seen to touch it (read).
- **An app connected over Bluetooth can read it, and can clear it.** A connection password keeps an app out until it has logged in; without one, any phone that connects can ask.
  Whether KingSong's own apps fetch it, or send it on, is not known. KingSong's iPhone app does ask how many events there are.
- **After a crash or a fault it can help you or a repairer,** as it is the wheel's own record. If you may need it, do not let anyone clear it. The times are only as right as the wheel's clock, which an app sets.
- A ride that ends with the power lost, not switched off, has no line of its own.

The layout and the commands are in [reference.md](reference.md#the-external-flash).

## Try the code yourself
[controller_model.py](../../tools/controller_model.py) has working Python for the balance step and the target tilt. Running it compares them
with KingSong's code: 12,000 balance steps and 400 tilt-back cases, with no difference beyond rounding.

    .venv/bin/python tools/controller_model.py

## Where each part is in the code
| Section | Address in 2.55 |
|---|---|
| 1. Timer and tasks | `0800f040`; balance `08009c78`, motion `08009860`, main `08009ca0`, slow `08012e48` |
| 2. Motion sensor and angles | `0800c260`, `0800e5d0` |
| 3. Riding states; stop mode | `0800c580`; `0800b57c` |
| 4. Balance; field weakening; ride modes | `08018bf4`; `08012a3c`; `080189b0`, `0801ace4`, `08018a04` |
| 5. Tilt-back; assist and cold limit | `080183c0`; `0801a38c` |
| 6. Limits; their adjustment | `080120e4`, `08017da4`; `08012bd8` |
| 7. Motor; Hall sensors | `0800b1a0`; `0800b79c`, `080171f8` |
| 10. The logs | `08014f50`, `08014a20`, `08014d0c` |
| 8. Faults; beeps | `0801a754`, `0800eeb4`; `08019d3c` |

## Not known
- The names of the ride modes, and which mode the app shows for each number.
- The current limits in real amps.
- Calibration and lights, which were only skimmed. Charging is now in [reference.md](reference.md#charging).

## Source
Our own reading of the files. The method follows nstimofeev's S22 work: [3] in [sources.md](../sources.md#firmware-projects).
