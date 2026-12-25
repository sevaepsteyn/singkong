# What the display shows while the wheel starts

A normal start of display 1.13, step by step. If yours looks different, see [If it stops at a step](#if-it-stops-at-a-step)
or the [troubleshooting guide](../troubleshooting.md).

The pictures come from KingSong's own program, run in an emulator from the first instruction. They are read from the signals on the pins that drive
the LEDs ([display_screens.py](../../tools/display_screens.py)). **No real wheel was used.** The messages from the controller are made up, so the times are a guide only.
The dots are drawn white because the real colour is not known. The four lines under the screen are the four light strips.

![The start as a moving picture](img/boot.png)

| Time | Screen | What happens |
|---|---|---|
| 0 s | ![Dark](img/boot-1-dark.png) | The display sets its clock and starts its tasks. At 0.12 s it switches on the supply of the screen and lights. It then waits for the controller |
| 0.8 s | ![First dots](img/boot-2-first.png) | The first message from the controller has arrived. "KS 16" scrolls in and the strips light up |
| 1.5 s | ![KS](img/boot-3-ks.png) | "KS" |
| 2.6 s | ![16](img/boot-4-16.png) | "16", the model |
| 4 s | ![85 %](img/boot-5-ready.png) | Ready. The number is the battery level: the average of both batteries. The strips show the idle effect |

The bar below the number is the battery too. The app can choose volts instead of percent:
![76 volts](img/standing-volts.png)

## What the controller does meanwhile
Read in controller 2.55:

1. It waits about 0.2 s for the power button to be released. With voice messages chosen it asks for message 1; otherwise it beeps once.
2. It loads the settings and checks the serial number.
3. It checks the motion sensor, the motor current sensors and its stored voltage calibration. A fault here gives error 5, 7 or 8.
4. It is ready, or locked if the wheel was locked. It holds you up only once it is level: see [controller/overview.md](../controller/overview.md#3-riding-states).

It sends the display a message many times a second. The "start-up" state lasts for only about one message.

## If it stops at a step
| What you see | Likely meaning |
|---|---|
| Nothing at all | The display has no power, or it is broken, or it sits in its bootloader after a failed update |
| "KS 16" never appears, dark | No messages from the controller. The display gives up and switches its supply off 2.5 s after power-on (emulated) |
| "KS 16", then dark | The messages stopped for half a second. **The supply stays off even if they come back** (emulated); restart the wheel |
| "KS 16", then a padlock or dark | The wheel is locked: [padlock](../troubleshooting.md#padlock) |
| "KS 16", then "Er" and a number | An error: [error numbers](../troubleshooting.md#error-numbers) |
| "KS 16", then an arch | Stop mode: [the arch](../troubleshooting.md#arch-stop-mode) |
| "AuP" with a number | The controller is being updated, or waits for one: [updates](../troubleshooting.md#aup-bup-and-two-numbers) |

## Switching off
"16" scrolls past once, and then the display switches its supply off: 2.6 s after the message in the emulator.

## In the code
| Step | Address in 1.13 |
|---|---|
| First instruction; clock | `0800420c`; `0800658c`, `080064e8` |
| Main program; starts the tasks | `08004a70`; `08005bbc` |
| Hardware set-up; supply on (PB1) | `08004b60`; `08006f80` |
| Screen and message task | `08004ba0`, which runs `08004bd4` about 100 times a second |
| "KS 16"; "16" when switching off | `08007bdc`; `080073f8` |
| Controller's power states | `08009cd4` in controller 2.55 |

## Not known
- The bootloader runs before all this. It is not in the update file, so what it shows is unknown.
- How long the real controller takes to send its first message.

## Source
Our own reading of the files, and KingSong's code run in the emulator.
