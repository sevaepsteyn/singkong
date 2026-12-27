// The App settings panel's commands, given to KingSong's own controller program (2.55) on its Bluetooth line. Every setting is
// changed and read back; the program's own variables must hold the new value (addresses read in 08010350), and still hold
// it after switching off and on. Needs the controller files; takes about 20 s. Run: node --test sim/web/test/phone.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { prepared } from '../../engine/test/jobs.js'
import { Board } from '../../engine/board.js'
import { file, skip, wheel } from './phone-wheel.js'
import { Phone } from '../phone.js'
import { SETTINGS, opening, take, same } from '../settings.js'

// For each setting: a value other than the one after a reset, and what the program's memory must then hold: [address, bytes, value]
const CHANGES = {
  pitch: [2.5, [0x200031CE, 2, 25]], roll: [60, [0x200031D0, 2, 600]], mode: [2, [0x200031DA, 2, 0xE002]], strength: [70, [0x20003202, 2, 70]], assist: [40, [0x20003204, 2, 40]],
  alarm1: [25, [0x2000320A, 2, 25]], alarm2: [30, [0x2000320C, 2, 30]], alarm3: [35, [0x2000320E, 2, 35]], limit: [40, [0x20003210, 2, 40]], load: [70, [0x20003206, 2, 70]],
  headlight: [0x12, [0x200003AC, 1, 0x12]], flash: [1, null], brightness: [40, [0x20003237, 1, 40]], ring: [1, [0x20003232, 2, 1]],
  colours: [['#102030', '#405060', '#708090', '#a0b0c0'], [0x2000323C, 1, 0x10]], idleStyle: [5, [0x2000327C, 1, 5]], rideStyle: [7, [0x2000327F, 1, 7]], pattern: [1, [0x20003234, 2, 1]],
  music: [0, [0x20003260, 2, 0]], musicPattern: [2, [0x20003268, 2, 2]], voice: [1, [0x20003218, 2, 1]], language: [1, [0x20003230, 2, 1]], bluetoothMusic: [0, [0x20003212, 2, 0]],
  miles: [1, [0x2000326B, 1, 1]], idle: [30, [0x2000325C, 2, 1800]], lift: [0, [0x2000325E, 2, 0]],
}
const FORGOTTEN = ['flash', 'headlight']               // not kept over a power cycle: see docs/controller/reference.md

test('nothing is on the line until the page sends something, and other listeners keep hearing it', { skip }, () => {
  const board = new Board(prepared(file).flash), phone = new Phone(); let bytes = 0
  board.machine.parts.serial1.sent = () => bytes++
  phone.attach(board); assert.equal(phone.connected, false); assert.deepEqual(phone.step(), [])
  phone.send([[1, 2, 3]]); assert.equal(phone.connected, true)
  board.machine.parts.serial1.sent(0x55); assert.equal(bytes, 1)
})

test('while another phone has the line this one is silent, on a new board too, and then takes it again', { skip }, () => {
  const phone = new Phone(), make = () => { const board = new Board(prepared(file).flash); phone.attach(board); return board }
  make(); phone.send([[1]]); phone.leave()
  assert.equal(phone.connected, false); assert.equal(phone.send([[2]]), false); assert.deepEqual(phone.step(), [])
  const board = make(); assert.equal(board.machine.parts.serial1.sent ?? null, null)      // the line is left as it is
  phone.back(); assert.equal(phone.connected, true); assert.equal(phone.send([[3]]), true)
  assert.equal(typeof board.machine.parts.serial1.sent, 'function')
})

test('every setting: the wheel says what it is, takes a change, holds it, and keeps it over a power cycle', { skip, timeout: 180_000 }, () => {
  assert.deepEqual(Object.keys(CHANGES).sort(), SETTINGS.map(s => s.id).sort())
  const w = wheel()
  w.phone.send(opening()); w.run(2.5)
  for (const s of SETTINGS) assert.notEqual(w.known[s.id], undefined, `${s.id}: no answer`)
  assert.equal(w.known.speedPassword, '123456')
  const after = {}                                     // what a reset gives (080188d8), as the panel first shows it
  for (const [id, v] of Object.entries({ pitch: 0, roll: 50, alarm1: 18, alarm2: 19, alarm3: 20, limit: 20, load: 85, idle: 10, lift: 1, strength: 50, miles: 0 })) after[id] = w.known[id], assert.equal(w.known[id], v, id)
  assert.deepEqual(w.known.colours, ['#ff0000', '#00ff00', '#0000ff', '#a020f0'])

  for (const s of SETTINGS) {
    const [value] = CHANGES[s.id], commands = s.write(value, w.known)
    assert.ok(commands.length && !same(w.known[s.id], value), `${s.id}: nothing to change`)
    delete w.known[s.id]
    w.phone.send([...commands, ...(s.read ? [s.read] : [])]); w.run(s.read ? 0.2 : 0.7)
    assert.ok(same(w.known[s.id], value), `${s.id}: ${w.known[s.id]}, wanted ${value}`)
  }
  const holds = (wheel, id) => { const spot = CHANGES[id][1]; return !spot || wheel.read(spot[0], spot[1]) === spot[2] }
  w.run(1.5)
  for (const s of SETTINGS) assert.ok(holds(w, s.id), `${s.id}: the program's memory holds something else`)

  const again = wheel(w.phone, w.board.flash())
  again.phone.send(opening()); again.run(2.5)
  const kept = SETTINGS.filter(s => same(again.known[s.id], CHANGES[s.id][0])).map(s => s.id)
  assert.deepEqual(SETTINGS.map(s => s.id).filter(id => !kept.includes(id)).sort(), [...FORGOTTEN].sort())
})
