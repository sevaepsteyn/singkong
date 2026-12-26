// Records what KingSong's controller program sends to a phone during a short simulated ride, for the Bluetooth helper to
// replay (docs/bluetooth-feasibility.md). Writes sim/bluetooth/recording.json. Needs the decrypted controller files.
//   node sim/bluetooth/record.mjs [version, default 255]        (about a minute)
import { writeFileSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { files, version } from '../engine/test/versions.js'
import { prepared } from '../engine/test/jobs.js'
import { Board } from '../engine/board.js'
import { Motor, Battery, S16 } from '../engine/motor.js'
import { Drive } from '../engine/drive.js'
import { Wheel, RIDDEN } from '../engine/wheel.js'

const DEGREES = 180 / Math.PI
const hex = bytes => bytes.map(b => b.toString(16).padStart(2, '0')).join('')
// A phone's 20-byte command with nothing in it but its number
const command = n => [0xAA, 0x55, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, n, 0x14, 0x5A, 0x5A]
// The ride, as [seconds, the rider's lean in degrees]. 14 s in all: a whole number of the 2 s in which the messages repeat
const STEPS = [[1, 0], [6, 4], [5, -4], [2, 0]]

// The bytes as messages: a new one starts after 20 ms of quiet. Each is [seconds, bytes]
function messages(out) {
  const list = []
  for (const [t, byte] of out) { const last = list.at(-1); if (last && t - last.end < 0.02) { last[1].push(byte); last.end = t } else { const m = [t, [byte]]; m.end = t; list.push(m) } }
  return list
}

const wanted = process.argv[2] ?? '255', file = files.find(f => f.includes(`_v${wanted}`))
if (!file) { console.error(`no controller file for version ${wanted}`); process.exit(1) }
// A serial number that is plainly made up, in case an app passes it on: the program only wants KSSE6 and a digit first
export const SERIAL = 'KSSE61SIMULATED00'
const board = new Board(prepared(file, SERIAL).flash), wheel = new Wheel(RIDDEN), out = []
new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
board.machine.parts.serial1.sent = byte => out.push([board.time, byte])
wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5)

// The answer to the serial-number request, taken before the status messages start, so that nothing else is on the line
out.length = 0; board.phone(command(0x63)); board.run(0.3)
const serial = messages(out).find(([, b]) => b[16] === 0xB3)[1]
// The model request starts the status messages. Its answer is the first message; the ride is recorded once they run
out.length = 0; board.phone(command(0x9B)); board.run(0.04)
const model = messages(out).find(([, b]) => b[16] === 0xBB)[1]
wheel.held = false
out.length = 0
const start = board.time
let top = 0
for (const [seconds, lean] of STEPS) {
  const from = wheel.lean
  for (let i = 1; i <= Math.round(seconds / 0.05); i++) {
    wheel.lean = from + (lean / DEGREES - from) * Math.min(1, i / 10)       // the rider takes half a second to change
    board.run(0.05); top = Math.max(top, wheel.velocity * 3.6)
  }
}
const seconds = STEPS.reduce((sum, [s]) => sum + s, 0)
const list = messages(out).map(([t, bytes]) => [+(t - start).toFixed(3), hex(bytes)])
const recording = {
  about: { version: version(file), made: 'node sim/bluetooth/record.mjs', ride: 'The rider leans 4° forward for six seconds, then 4° back for five, then stands.',
           note: 'Simulated: KingSong\'s controller program run in this project\'s simulator. The serial number, ' + SERIAL + ', is made up. Nothing was recorded from a wheel.' },
  answers: { '9b': hex(model), '63': hex(serial) },
  seconds, messages: list,
}
writeFileSync(join(dirname(fileURLToPath(import.meta.url)), 'recording.json'), JSON.stringify(recording, null, 0).replace(/\],\[/g, '],\n[') + '\n')
const speeds = list.filter(([, h]) => h.slice(32, 34) === 'a9').map(([, h]) => (parseInt(h.slice(10, 12) + h.slice(8, 10), 16)) / 100)
console.log(`${list.length} messages in ${seconds} s; the model's top speed ${top.toFixed(1)} km/h; the top speed in message A9 ${Math.max(...speeds).toFixed(1)} km/h`)
console.log('kinds:', JSON.stringify(Object.fromEntries([...new Set(list.map(([, h]) => h.slice(32, 34) + '/' + h.length / 2))].map(k => [k, list.filter(([, h]) => h.slice(32, 34) + '/' + h.length / 2 === k).length]))))
