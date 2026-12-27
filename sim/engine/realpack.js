// One battery pack run by KingSong's own program: its computer (batterychip.js), its battery chip (dvc1124.js) and its cells (cells.js).
// The battery chip hangs on pins PD05 (clock) and PD06 (data), and pin PD04 is low, which tells the program that it is this kind of pack.
// Not here: the other two-wire buses (a humidity sensor, a clock, a memory for the log: nothing answers), the button and the
// load's input. Pins PA03 and PC10 rest low, which keeps the program awake (docs/bms/overview.md, "Sleep"): its sleep uses parts that are not here.

import { battery, BOOT, HZ } from './batterychip.js'
import { SerialWire } from './rig.js'
import { Cells } from './cells.js'
import { Dvc1124 } from './dvc1124.js'
import { I2cDevice } from './i2c.js'

// How long a rig with real packs lets its chips run before they hand over what they sent each other [s]: Rig's quantum. Ten times its usual one, as
// each stop costs, and all that waits is a serial line: a message comes 1 ms later, and its bytes follow one another as they were sent (SerialWire, steady)
export const BEAT = 0.001

const CHARGE_GATE = 0, OUTPUT_GATE = 26                       // converter inputs

// image: a battery program of 2.14 or later that knows this battery chip. below: the bootloader. data: the data flash of an earlier life.
// cells: a Cells. type: the battery chip's type number. Returns { machine, cells, chip, wire, plug(plugged), fitted }
// It starts as a real one does, in the bootloader, which passes on to the program after about 12 ms if no update is asked for.
export function realPack(image, { below, data = null, cells = new Cells(), type = 0 } = {}) {
  const machine = battery(image, { below, data }), { pins } = machine.parts, { clock } = machine
  const chip = new Dvc1124({ cells, clock, hz: HZ, type })
  const wire = new I2cDevice(chip, { drive: level => pins.drive('D', 6, level ?? 1), now: () => clock.now, limit: 0.064 * HZ })
  pins.drive('D', 4, 0); pins.drive('D', 6, 1)                        // the data line has a pull-up on the board, which such a bus needs
  pins.follow('D', 5, level => wire.clock(level)); pins.follow('D', 6, level => wire.data(level))
  // The program checks that each switch does as it is told by a voltage on its computer's own converter (2.19, 08009958 and 08011148): above 8 V
  // while it is on, below 6 V while it is off, else a fault after 25 s. Likely the drive of the switches' gates; 10 V is made up
  const gates = () => { machine.analog[CHARGE_GATE] = chip.charge ? 1000 * 54 / 16 / 4096 : 0; machine.analog[OUTPUT_GATE] = chip.output ? 1000 * 50 / 16 / 4096 : 0 }
  chip.wired = gates; gates()
  machine.reset(BOOT)
  // A charger at the wheel: pin PC05 is high while one is there (run, 2.19)
  const plug = plugged => pins.drive('C', 5, plugged ? 1 : 0)
  plug(false)
  // fitted: false when the pack is taken out of the wheel (Supply.fit): then nothing passes on the controller's line
  return { machine, cells, chip, wire, plug, fitted: true }
}

// Let packs run by themselves for this many seconds, before they join a wheel: a pack that was just given its cells needs about 15 s until its
// output is on for good and its first checks are done
export const SETTLE = 15
export const settle = (packs, seconds = SETTLE) => { for (const { machine } of packs) machine.run(Math.round(seconds * machine.hz / machine.cycles)) }

// Put a real pack on one of the board's two battery lines (3 or 4), in a rig that has the board already. Its fast serial line is the
// controller's: both run at 115,200 baud. Returns the wire
export function join(rig, board, line, pack) {
  rig.add(pack.machine)
  const far = board.machine.parts[`serial${line}`], near = pack.machine.parts.serial1
  const wire = new SerialWire(rig, { machine: board.machine, serial: far }, { machine: pack.machine, serial: near }, { steady: true })
  for (const end of [far, near]) { const { sent } = end; end.sent = byte => { if (pack.fitted) sent(byte) } }
  return wire
}

// Join two packs by their slow serial lines (9,600 baud), over which the first passes on what is for pack 2, and gets the answers back
export function pair(rig, first, second) {
  const end = ({ machine }) => ({ machine, serial: machine.parts.serial0 })
  return new SerialWire(rig, end(first), end(second), { steady: true })
}
