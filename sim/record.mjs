// Records rides for the 3D view (sim/web/): runs a controller program with the motor, battery, wheel and rider models and
// writes what happened, 20 times a second, to sim/web/rides/. Needs the decrypted controller files.
// Run: node sim/record.mjs [version, default 255]
import { writeFileSync, mkdirSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { files, version } from './engine/test/versions.js'
import { prepared } from './engine/test/jobs.js'
import { Board } from './engine/board.js'
import { Motor, Battery, S16 } from './engine/motor.js'
import { Drive } from './engine/drive.js'
import { Wheel, RIDDEN } from './engine/wheel.js'
import { Recording } from './engine/recording.js'

const OUT = join(dirname(fileURLToPath(import.meta.url)), 'web/rides'), DEGREES = 180 / Math.PI
const FIELDS = ['x', 'z', 'heading', 'roll', 'pitch', 'lean', 'spin', 'kmh', 'torque', 'amps', 'volts', 'driven', 'fallen']

// Each ride: a list of [seconds, what the rider does] steps. lean and tip in degrees; balancing false lets it fall sideways
const RIDES = [
  { name: 'lean', title: 'Lean forward, lean back', what: 'The rider leans 2° forward for four seconds, then 3° back until the wheel stops.',
    steps: [[1, {}], [4, { lean: 2 }], [3.5, { lean: -3 }], [2, { lean: 0 }]] },
  { name: 'tiltback', title: 'Past the speed limit', what: 'The rider leans 6° forward and keeps leaning. The limit is 20 km/h; the pedals start to rise at 24 and the wheel is well past 30 before the rider is slowed.',
    steps: [[1, {}], [17, { lean: 6 }], [5, { lean: 0 }]] },
  { name: 'turn', title: 'A turn, then a fall to the side', what: 'Up to speed, a turn to the right and one to the left. Then the rider stops balancing: the wheel falls over and the program cuts the motor at about 50° of lean.',
    steps: [[1, {}], [5, { lean: 4 }], [1, { lean: 0.5 }], [4, { tip: 15 }], [1.5, { tip: 0 }], [4, { tip: -15 }], [2, { tip: 0 }], [3, { balancing: false }]] },
]

// Run one ride on one controller file and return its recording
function record(file, ride) {
  const board = new Board(prepared(file).flash), wheel = new Wheel(RIDDEN), timer = board.machine.parts.timer1
  const drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  const recording = new Recording(FIELDS, { name: ride.name, title: ride.title, what: ride.what, version: version(file),
    note: 'Simulated. The rider, the tyre, the motor\'s inductance and the battery\'s resistance are made up. Nothing was tested on a wheel.' })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  const start = board.time
  const sample = () => recording.add(board.time - start, { x: wheel.place[0], z: wheel.place[1], heading: wheel.heading, roll: wheel.roll, pitch: wheel.pitch, lean: wheel.lean,
    spin: wheel.position / wheel.radius, kmh: wheel.velocity * 3.6, torque: drive.torque, amps: drive.current, volts: drive.volts,
    driven: timer.drives(1) && timer.drives(2) && timer.drives(3), fallen: wheel.fallen })
  sample()
  for (const [seconds, { lean, tip, balancing }] of ride.steps) {
    const from = { lean: wheel.lean, tip: wheel.tip }
    if (balancing === false) { wheel.balancing = false; wheel.roll += 0.02 }
    for (let i = 1; i <= Math.round(seconds / 0.05); i++) {
      const part = Math.min(1, i / 10)                                   // the rider takes half a second to change
      if (lean !== undefined) wheel.lean = from.lean + (lean / DEGREES - from.lean) * part
      if (tip !== undefined) wheel.tip = from.tip + (tip / DEGREES - from.tip) * part
      board.run(0.05); sample()
    }
  }
  return recording
}

const wanted = process.argv[2] ?? '255', file = files.find(f => f.includes(`_v${wanted}`))
if (!file) { console.error(`no controller file for version ${wanted}`); process.exit(1) }
mkdirSync(OUT, { recursive: true })
const index = []
for (const ride of RIDES) {
  const recording = record(file, ride), path = `${ride.name}.json`
  writeFileSync(join(OUT, path), JSON.stringify(recording))
  index.push({ file: path, title: ride.title, what: ride.what, version: recording.about.version, seconds: Math.round(recording.duration) })
  console.log(`${path}: ${recording.length} rows, ${recording.duration.toFixed(1)} s`)
}
writeFileSync(join(OUT, 'index.json'), JSON.stringify(index, null, 1))
