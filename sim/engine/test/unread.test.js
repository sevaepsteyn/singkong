// The measurements that KingSong's controller starts and never reads: in every PWM period converter 2 measures input 0
// (pin PA0) sixteen times. How it comes about was read in the code (2.55: set-up 0800b18c, timer handler 0800f018 with
// 0800be90 and 080087a8) and is told in docs/controller/reference.md, "Board wiring". This runs the program with motor,
// packs and display and checks what the reading says: the list is started by a write to the control register that changes
// nothing, it is 16 places of input 0, its result is never read, and it is over before the motor currents are measured.
// Needs the decrypted controller files. Run: node --test sim/engine/test/unread.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, skip } from './versions.js'
import { prepared } from './made.js'
import { Board } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Display, connect as show } from '../display.js'
import { Pack, connect as plug } from '../pack.js'

const CR1 = 0x04, CR2 = 0x08, SQR1 = 0x2C, SQR2 = 0x30, SQR3 = 0x34, DR = 0x4C
const LIST = 16 * 14 * 6                                    // processor cycles for 16 conversions of 1.5 + 12.5 periods, 6 cycles a period
const MICROSECOND = 72

// Switch one version on, lean forward, and log half a second of converter 2: its measurements by input, the writes to its
// control register, its triggers from timer 1, and any read of its result
function ride(wanted) {
  const board = new Board(prepared(files.find(f => f.includes(`_v${wanted}`))).flash), wheel = new Wheel(RIDDEN)
  show(board, new Display({}))
  for (const line of [3, 4]) plug(board, line, new Pack({}))
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  wheel.lean = 3 * Math.PI / 180; board.run(0.5)
  const { converter2 } = board.machine.parts, clock = board.machine.clock, log = []
  converter2.quick = false                                    // an event for each measurement, so that they can be counted: see converter.js, "Speed"
  const input = converter2.input, set = converter2.set.bind(converter2), get = converter2.get.bind(converter2), external = converter2.external.bind(converter2)
  converter2.input = n => { log.push(['measured', clock.now, n]); return input(n) }
  converter2.set = (offset, value, mask) => { const before = get(CR2); set(offset, value, mask); if (offset === CR2) log.push([get(CR2) === before ? 'same' : 'changed', clock.now]) }
  converter2.get = offset => { if (offset === DR) log.push(['read', clock.now]); return get(offset) }
  converter2.external = source => { if (source === 1) log.push(['trigger', clock.now]); external(source) }
  board.run(0.5)
  const count = what => log.filter(l => l[0] === what).length
  // each measurement of input 0 must lie in the 16 conversion times after a write that changed nothing; and how long
  // before each trigger the list before it was over
  let began = -Infinity, outside = 0, met = 0, gap = Infinity
  while (log[0][0] !== 'same') log.shift()                  // the log may begin in the middle of a list
  for (const [what, at, n] of log) {
    if (what === 'same') began = at
    if (what === 'measured' && n === 0 && at > began + LIST) outside++
    if (what === 'trigger') { if (at < began + LIST) met++; else gap = Math.min(gap, at - began - LIST) }
  }
  return { triggers: count('trigger'), same: count('same'), changed: count('changed'), reads: count('read'), outside, met, gap: gap / MICROSECOND,
    spare: log.filter(l => l[0] === 'measured' && l[2] === 0).length, currents: log.filter(l => l[0] === 'measured' && l[2] !== 0).length,
    inputs: [...new Set(log.filter(l => l[0] === 'measured').map(l => l[2]))].sort(), registers: [CR1, SQR1, SQR2, SQR3].map(get), stopped: board.machine.stopped, fallen: wheel.fallen }
}

for (const [wanted, periods, currents] of [[255, 8000, [0, 1, 2, 3]], [237, 6000, [0, 1, 2, 3]]]) {
  test(`${wanted}: converter 2 measures input 0 sixteen times in every PWM period, started by a write that changes nothing, and nobody reads the result`, { skip }, () => {
    const r = ride(wanted)
    assert.deepEqual([r.stopped, r.fallen], [null, false])
    assert.deepEqual(r.registers.map(v => v.toString(16)), ['180', 'ff00000', '0', '0'])   // scan and the second list's interrupt; 16 places, all input 0
    assert.ok(Math.abs(r.triggers - periods) <= 1, `${r.triggers} triggers`)                      // half a second of PWM periods
    assert.ok(r.same >= periods && r.same <= periods + 8, `${r.same} writes that changed nothing`)
    assert.ok(Math.abs(r.spare - 16 * periods) <= 16, `${r.spare} measurements of input 0`)
    assert.equal(r.outside, 0)                                // every one of them follows such a write
    assert.ok(2 * periods - r.currents >= 0 && 2 * periods - r.currents <= 16, `${r.currents} current measurements`)   // the motor currents: two inputs for each trigger, but for a few a second
    assert.deepEqual(r.inputs, currents)
    assert.equal(r.reads, 0)
    assert.equal(r.met, 0)                                    // no trigger came while the list ran
    assert.ok(r.gap > 5, `the list was over ${r.gap.toFixed(1)} microseconds before the next trigger`)
  })
}
