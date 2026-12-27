// One battery pack run by KingSong's own program: its computer (batterychip.js), its battery chip (dvc1124.js) and its cells (cells.js).
// The battery chip hangs on pins PD05 (clock) and PD06 (data), and pin PD04 is low, which tells the program that it is this kind of pack.
// Not here: the other two-wire buses (a humidity sensor, a clock, a memory for the log: nothing answers), the button, the charger's and the
// load's inputs, and the second pack that may hang on the slow serial line.

import { battery, HZ } from './batterychip.js'
import { SerialWire } from './rig.js'
import { Cells } from './cells.js'
import { Dvc1124 } from './dvc1124.js'
import { I2cDevice } from './i2c.js'

// image: a battery program of 2.14 or later that knows this battery chip. below: the bootloader. data: the data flash of an earlier life.
// cells: a Cells. type: the battery chip's type number. Returns { machine, cells, chip }
export function realPack(image, { below, data = null, cells = new Cells(), type = 0 } = {}) {
  const machine = battery(image, { below, data }), { pins } = machine.parts, { clock } = machine
  const chip = new Dvc1124({ cells, clock, hz: HZ, type })
  const wire = new I2cDevice(chip, { drive: level => pins.drive('D', 6, level ?? 1), now: () => clock.now, limit: 0.064 * HZ })
  pins.drive('D', 4, 0); pins.drive('D', 6, 1)                        // the data line has a pull-up on the board, which such a bus needs
  pins.follow('D', 5, level => wire.clock(level)); pins.follow('D', 6, level => wire.data(level))
  return { machine, cells, chip, wire }
}

// Put a real pack on one of the board's two battery lines (3 or 4), in a rig that has the board already. Its fast serial line is the
// controller's: both run at 115,200 baud. Returns the wire
export function join(rig, board, line, pack) {
  rig.add(pack.machine)
  return new SerialWire(rig, { machine: board.machine, serial: board.machine.parts[`serial${line}`] }, { machine: pack.machine, serial: pack.machine.parts.serial1 })
}
