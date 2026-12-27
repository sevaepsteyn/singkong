// The odometer: what the program keeps, what store.js reads and writes, and that the speeds the program takes follow from it. The
// program decides: every speed is asked for with the phone app's own command, and what counts is what it then holds.
// Needs the controller files; takes about 25 s. Run: node --test sim/web/test/odometer.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { chosen, skip, files, version, image } from '../../engine/test/versions.js'
import { prepared } from '../../engine/test/made.js'
import { Board } from '../../engine/board.js'
import { Store, speeds } from '../store.js'
import { wind, crc16 } from '../odometer.js'
import { setting, action, SETTINGS } from '../settings.js'
import { wheel } from './settings-wheel.js'

const PRO = 'KSSE63SIMULATED00', FIRST = 'KSSE61SIMULATED00'       // made up; the sixth character decides how high the limit may go
const about = (seconds, wanted) => assert.ok(Math.abs(seconds - wanted) < 1.5, `${seconds} s, wanted ${wanted}`)

// A chip whose odometer was set while it was off
function wound(name, serial, metres) {
  const board = new Board(prepared(name, serial).flash), store = new Store(image(name))
  assert.equal(wind(board, metres), true); assert.equal(store.counters(board).odometer, metres, 'read back from flash')
  return board.flash()
}
// The first km/h above which a speed is not taken for `id`, asked one by one on a running wheel
function highest(w, id = 'limit') {
  let best = 0
  for (const speed of [30, 33, 34, 40, 41, 50, 51, 60, 61]) { w.send(setting(id).write(speed, w.has)); w.run(0.1); if (w.has[id] === speed) best = speed }
  return best
}
// The distances in the wheel's own messages A9 and B9: a 4-byte number is sent high half first (0800e41c)
const long = m => ((m[0] | m[1] << 8) << 16 | m[2] | m[3] << 8) >>> 0
const message = (w, number) => w.said.filter(m => m.length === 20 && m[16] === number).at(-1)

test('the checksum of a record is the known CRC-16/MODBUS', () => { assert.equal(crc16([...'123456789'].map(c => c.charCodeAt(0))), 0x4B37) })

test('the speeds each version takes, as read in its code', () => {
  assert.deepEqual(['2.37', '2.45', '2.46', '2.51', '2.52', '2.53', '2.54', '2.55'].map(v => { const c = speeds(v, PRO); return [c.below, c.over, c.above] }),
    [[33, 2000, 60], [33, 2000, 60], [40, 2000, 60], [40, 2000, 60], [40, 5000, 60], [40, 5000, 60], [50, 5000, 60], [50, 5000, 60]])
  assert.deepEqual([1, 2, 3, 4, 5, 9].map(k => speeds('2.55', `KSSE6${k}SIMULATED00`).above), [50, 50, 60, 60, 50, 50])
})

for (const name of chosen) test(`${name}: at the threshold the program refuses what one metre more unlocks`, { skip, timeout: 120_000 }, () => {
  const { below, over, above } = new Store(image(name)).counters(new Board(prepared(name, PRO).flash)).caps
  const at = wheel({ name, flash: wound(name, PRO, over) }), past = wheel({ name, flash: wound(name, PRO, over + 1) }), first = wheel({ name, flash: wound(name, FIRST, over + 1) })
  assert.deepEqual([at, past, first].map(w => w.store.counters(w.board).odometer), [over, over + 1, over + 1], 'the program loaded what was written')
  assert.deepEqual([highest(at), highest(at, 'alarm1'), highest(past), highest(past, 'alarm3'), highest(first)], [below, below, above, above, 50])
  // what was taken stays, also on a wheel whose odometer is then set back
  past.run(1); assert.equal(wind(past.board, 0), true)
  const back = wheel({ name, flash: past.board.flash() }); assert.deepEqual([back.store.counters(back.board).odometer, back.has.limit], [0, above])
})

for (const name of chosen) test(`${name}: the counters in memory are what the wheel tells the app, and the distance is saved at a stop`, { skip, timeout: 120_000 }, () => {
  const w = wheel({ name, flash: wound(name, PRO, 1_234_567) })
  w.send([[0xAA, 0x55, ...new Array(14).fill(0), 0x9B, 0x14, 0x5A, 0x5A]]); w.run(1)
  // 500 steps of the motor's Hall sensors, 100 a second: 8 mm each, so 4 m; then 2,000 more
  const steps = [[1, 0, 1], [1, 0, 0], [1, 1, 0], [0, 1, 0], [0, 1, 1], [0, 0, 1]]; let place = 0
  const turn = count => { for (let k = 0; k < count; k++) { place++; w.board.hall(...steps[place % 6]); w.board.run(0.01) } }
  const saved = () => new Store(image(name)).counters(new Board(w.board.flash())).odometer
  turn(500); w.run(1); let c = w.store.counters(w.board)
  assert.ok(Math.abs(c.trip - 4) <= 1, `trip ${c.trip} m`); assert.equal(c.odometer, 1_234_567 + c.trip)
  w.run(3); assert.equal(saved(), 1_234_567, 'under 14.4 m nothing is written')
  turn(2000); w.run(6);       // some two seconds until the program takes the wheel for stopped, and two more
  c = w.store.counters(w.board)
  assert.ok(Math.abs(c.trip - 20) <= 1, `trip ${c.trip} m`); assert.equal(saved(), c.odometer, 'stopped for two seconds: written')
  const a = message(w, 0xA9), b = message(w, 0xB9), f = message(w, 0xF6)
  assert.deepEqual([long(a.slice(6)), long(b.slice(2))], [c.odometer, c.trip]); about(b[6] | b[7] << 8, c.on); assert.equal(b[8] | b[9] << 8, Math.floor(c.top * 100)); assert.equal(f[12] | f[13] << 8, Math.floor(c.all / 3600))
  // switched off: flash has the distance and the time, within the 10 s it counts in
  w.send([action('off').bytes]); w.run(6); assert.equal(w.board.powered, false)
  const off = w.store.counters(w.board); assert.equal(off.odometer, c.odometer); assert.ok(off.all <= c.all + 6 && off.all > c.all - 10, `${off.all} s, was ${c.all}`)
  assert.deepEqual([off.trip, off.on, off.top], [undefined, undefined, undefined])
})

test('no setting or button changes the odometer, but the factory settings put it to 0', { skip, timeout: 60_000 }, () => {
  const name = files.find(f => version(f) === 255), w = wheel({ name, flash: wound(name, PRO, 6000) }), metres = () => w.store.counters(w.board).odometer
  for (const s of SETTINGS) w.send(s.write(w.has[s.id], w.has)); w.run(3); assert.equal(metres(), 6000)
  w.send([action('factory').bytes]); w.run(0.5); assert.deepEqual([metres(), w.has.limit], [0, 20])
  assert.equal(highest(w), 50, 'so 60 km/h is refused again')
  assert.equal(new Store(image(name)).counters(new Board(w.board.flash())).odometer, 0, 'also in flash')
})

test('what is not a distance is not written', { skip }, () => {
  const name = files.at(-1), board = new Board(prepared(name).flash), before = board.flash()
  for (const wrong of [-1, 1.5, NaN, undefined, 1e12]) assert.equal(wind(board, wrong), false)
  assert.deepEqual(board.flash(), before)
})
