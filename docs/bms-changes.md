# Battery: code changes in 2.17, 2.18 and 3.14

Code-level comparison of 2.14 to 2.17, 2.17 to 2.18, and 2.14 to 3.14. Protection limits for every build are in
[bms-versions.md](bms-versions.md). Read from code; nothing was tested on hardware.
How the whole program works: [bms-overview.md](bms-overview.md).
"Likely" marks inference. There are two hardware types, set by `0x200005E0` (read from pin P3.4 at start-up):
0 = DVC1124 packs, not 0 = SPI-chip packs. See [bms-chips.md](bms-chips.md).

## Summary
| Build | Main change | Affects |
|---|---|---|
| 2.17 | The charge switch turns on only after the discharge switch is confirmed on | Both hardware types |
| 2.17 | The discharge switch is turned on when a charger is connected (likely trigger) and after sleep | Both |
| 2.17 | Third temperature sensor checked | SPI-chip packs |
| 2.17 | Extra battery-chip setup before one kind of sleep | SPI-chip packs |
| 2.17 | Balancing settings adjusted slightly | Mostly SPI-chip packs |
| 2.18 | Corrected current calculation for one chip variant | DVC1124 packs, that variant only |
| 2.18 | An extra pin (P3.3) is configured | Both |
| 3.14 | A warning about the internal supply voltage is turned off | SPI-chip packs |

Protection limits are the same in all four builds.

## 2.17
### Charge and discharge switches
This matches the changelog item "Optimize the MOS logic for charging and discharging". Addresses are for 2.17.

`0x0800ABC4` requests the charge switch and `0x0800ABD4` the discharge switch. They were told apart by their fault
masks: the pack over-voltage flag blocks the first one.

| Change | 2.14 | 2.17 | Code |
|---|---|---|---|
| Turning on charge | Did not look at the discharge switch | Skipped unless the chip reports the discharge switch on | `0x0800CB28` |
| Input `0x20001834` goes active (likely charger detected) while charge is off | Clears faults, restarts timers | Also turns the discharge switch on at once | `0x0800CAEE` |
| End of the sleep routine | Nothing | Requests the discharge switch on | `0x0800E694` |

Likely reason: with discharge off, charge current flows through that switch's body diode, which heats it.
Side effect: a pack whose discharge switch cannot turn on will not start charging through this path.
The fault checks for turning either switch on or off did not change.

### Balancing
The method is the same as in 2.14. It runs when the highest cell is above the start voltage, the spread is above the
set difference, and the wheel is not in use. It then drains cells above the midpoint of the average and the highest.

| Setting | 2.14 | 2.17 | Code |
|---|---|---|---|
| Default difference, DVC1124 packs | 20 mV | 20 mV | `0x0800CE96` |
| Default difference, SPI-chip packs | 20 mV | 30 mV | `0x0800CEAC` |
| Smallest difference accepted | 2 mV | 1 mV | `0x0800A13C` |

- The changelog promises better balancing of cells 1-6. No change specific to those cells was found.
- The new default applies only when defaults are written. A battery with saved settings may keep 20 mV.
- `0x0800B124` changes the byte order of the balancing status in a serial reply. It does not change which cells drain.

### Hardware support
- The temperature check on SPI-chip packs covers three sensors, not two (`0x08010082`).
- `0x08006488` is new. It changes bits in a 32-byte battery-chip settings block and writes it before one of the two
  sleep modes. The meaning of the bits is unknown.

## 2.18
KingSong marks this build "Test firmware, upgrade prohibited". Addresses are for 2.18.

### Current calculation
On DVC1124 packs, the code reads battery-chip register `0x8F` once at start-up (`0x0800BA4C`). It is likely a chip
type or revision number.

| Register `0x8F` | Current in mA (positive = charging) |
|---|---|
| `0x18` | raw x 4.95 - 50 |
| Anything else | raw x 5, as in 2.17 |

The code is at `0x0800B006`. SPI-chip packs use their own formula, which did not change.

| Old reading | New reading |
|---|---|
| 0 | -0.05 A |
| 7.00 A charging | 6.88 A |
| 40.00 A discharging | 39.65 A |

The current limits use the corrected value. On these chips the 7 A charge limit now trips at an old reading of about
7.12 A, and the 40 A discharge limit at about 40.35 A. If the correction is right, protection becomes more accurate.
The uncorrected value is still kept at `0x200005DC` and passed to the charge level routine (`0x080065C8`).

### Pin P3.3
2.18 configures P3.3 next to the hardware-detect pin P3.4 at start-up and changes its mode for sleep. No code was
found that reads it.

Everything else in the 2.17 to 2.18 difference is moved code, moved data or the version number.

## 3.14: the hidden warning
3.14 `Working_powe` ("customer working power failure") is 2.14 with 10 bytes changed. It turns off the warning for a faulty
internal supply voltage.

Addresses are for 2.14; 3.14 has the same layout. The fault is bit 3 (value 8) of `0x20001819`.

**What it reports (likely): the battery electronics' own low-voltage supply is out of range.** The code measures
ADC channel 0 against ADC channel `0x81` (probably the chip's internal reference). Both checks use the same
scale, probably 0.1 V per step. The scale and the supply's purpose are inferred; the changelog's "working power" fits.

| Check | When | Condition | Code |
|---|---|---|---|
| Too low | While running | Below 80 (about 8.0 V) for about 50 passes; the count falls again above 100 (about 10.0 V) | `0x08011570` |
| Too high | On waking from sleep | Above 50 (about 5.0 V); the flag is then set during start-up | `0x08011470`, `0x08004702` |

Both checks run only on SPI-chip packs.

**What the flag does in 2.14**
- It is copied into a serial status message (`0x0800519E`) and into the battery's log records (`0x0800D01C`).
- No code was found that stops charging or discharging because of it. The four places that test this byte use
  other bits (`0x10`, `0x20`, `0x50`). It also does not select an LED fault code.
- It stays set after the voltage recovers. It is cleared by a general fault reset, which has several triggers.
- What the main controller does with it is unknown. The flag was not traced in controller 2.55.

**What 3.14 changes**

| Address | Change | Effect |
|---|---|---|
| `0x08004714` | `adds r1,r0,r1` to `mov r1,r0` | Start-up no longer sets the flag |
| `0x080115CE` | `adds r1,r0,r1` to `mov r1,r0` | The running check no longer sets the flag |
| `0x08011482`, `0x080115D6` | `movs r1,#1` to `#0` | The remembered fault (`0x20001C1A`) is never set |
| `0x0800FFAA` | `cmp r0,#2` to `#3` | Checks three temperature sensors, not two |
| `0x0800D05E` | `0x85` to `0xC5` | Version stamped in log records: 2.14 to 3.14 |
| `0x08011852` | Text | Version text |

The supply is still measured, and its value still goes into the log and a serial reply. Only the warning is gone.
A pack with a failing supply would no longer report it. If this supply also drives the power switches (not
confirmed), a low voltage could make them overheat or switch badly.

The same two checks, with the flag still working, are in every other build of the newer program. No build of the older
program has them. (The two programs are explained in [bms-versions.md](bms-versions.md#two-programs).)

## Which builds have these changes
| Change | 2.14, 3.14 | 3.16 | 2.17, 3.17 | 2.18, 2.19, 3.18 |
|---|---|---|---|---|
| Charge waits for discharge switch | No | **No** | Yes | Yes |
| Discharge on at charger connect and after sleep | No | **No** | Yes | Yes |
| New sleep setup, 1 mV minimum | No | Yes | Yes | Yes |
| Current correction | No | No | No | Yes |

3.16 was released 12 days before 2.17 and lacks its switch changes, despite the higher version number.

## Still unknown
- Which DVC1124 variant has `0x18` in register `0x8F`; the datasheet does not explain that register.
- The exact SPI battery chip.
- What the input at `0x20001834` is wired to; "charger detected" is inferred from the code around it.
- What P3.3 is for.
