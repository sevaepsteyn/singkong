// The Wheel settings panel's commands, put straight on serial line 1 of KingSong's own controller program (2.55), with nothing
// connected there. The program's own variables must then hold the new values, at the addresses read in its command handler 08010350
// and not taken from store.js, and still hold them after switching off and on. What the store reads must be the same.
// Needs the controller files; takes about 10 s. Run: node --test sim/web/test/settings-program.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, wheel } from './settings-wheel.js'
import { SETTINGS, same } from '../settings.js'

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

test('every setting: a reset\'s value, a change the program takes, and what is kept over a power cycle', { skip, timeout: 40_000 }, () => {
  assert.deepEqual(Object.keys(CHANGES).sort(), SETTINGS.map(s => s.id).sort())
  const w = wheel(), reset = w.has                     // what a reset gives (080188d8)
  for (const [id, v] of Object.entries({ pitch: 0, roll: 50, alarm1: 18, alarm2: 19, alarm3: 20, limit: 20, load: 85, idle: 10, lift: 1, strength: 50, miles: 0, speedPassword: '123456' })) assert.equal(reset[id], v, id)
  assert.deepEqual(reset.colours, ['#ff0000', '#00ff00', '#0000ff', '#a020f0'])
  for (const s of SETTINGS) {
    const [value] = CHANGES[s.id], commands = s.write(value, w.has)
    assert.ok(commands.length && !same(w.has[s.id], value), `${s.id}: nothing to change`)
    w.send(commands); w.run(0.1)
    assert.ok(same(w.has[s.id], value), `${s.id}: ${w.has[s.id]}, wanted ${value}`)
  }
  w.run(1.5)
  for (const [id, [, spot]] of Object.entries(CHANGES)) if (spot) assert.equal(w.read(spot[0], spot[1]), spot[2], `${id}: the program's memory holds something else`)

  const again = wheel({ flash: w.board.flash() }).has
  const kept = SETTINGS.filter(s => same(again[s.id], CHANGES[s.id][0])).map(s => s.id)
  assert.deepEqual(SETTINGS.map(s => s.id).filter(id => !kept.includes(id)).sort(), FORGOTTEN)
})
