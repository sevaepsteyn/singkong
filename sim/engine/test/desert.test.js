// The desert past the dirt road: its shape, how it slows a wheel, and rides over it with KingSong's 2.55.
// Run: node --test sim/engine/test/desert.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, image } from './versions.js'
import { Board, factory } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel } from '../wheel.js'
import { Dirt } from '../dirt.js'
import { track, height, DIRT, SERIES, FIRST } from '../track.js'
import { EDGE, LEVEL, SOFT, WAVES, desert } from '../desert.js'
import { suspended } from '../linkage.js'
import { ridden, RIDERS, POISE } from '../rider.js'
import { Display, connect as show } from '../display.js'
import { Pack, connect as plug } from '../pack.js'

const near = (a, b, by, what = '') => assert.ok(Math.abs(a - b) <= by, `${what} ${a}, expected ${b}`)
const RIDER = ridden(RIDERS[0]), G = 9.81, DT = 1 / 16000, road = () => 0.033

test('where it lies: from the dirt road\'s right edge on, without a step at any edge, and nothing else has moved', () => {
  assert.equal(EDGE, DIRT.middle + DIRT.half)
  for (const x of [0, 13.7, FIRST + 0.7, 77.7, -340]) {
    // from far left to far into the sand, a millimetre at a time over the edges: the steepest wave slopes together say how much a millimetre can change
    let last = height(x, 3.3, road), most = 0
    for (let z = 3.3; z < 25; z += 0.001) { const h = height(x, z, road); most = Math.max(most, Math.abs(h - last)); last = h }
    assert.ok(most < 1.5e-3, `${x}: ${most}`)
    assert.deepEqual(track.ground(x, EDGE), [0, 0, 0]); assert.equal(height(x, LEVEL, road), 0)
    assert.equal(height(x, -3.3, road), 0); assert.equal(height(x, -60, road), 0); assert.equal(height(x, 5, road), 0)       // the grass is level
  }
  assert.ok(track.on(6.1) && track.on(9.9) && track.on(10) && track.on(500) && !track.on(5.9) && !track.on(-20))
  assert.equal(track.over(FIRST + 0.5, 8).kind, 'bump'); assert.equal(track.over(FIRST + 0.5, 12), null)
})

test('its slopes are the height\'s own, and it is mild: within the waves\' heights, and never steeper than 1 in 5', () => {
  const sum = WAVES.reduce((s, w) => s + w.high, 0), h = 1e-5; let top = 0, steep = 0
  for (let k = 0; k < 4000; k++) {
    const x = (k * 7.31) % 911 - 300, z = EDGE + (k * 3.77) % 140, [y, ahead, right] = track.ground(x, z)
    near(ahead, (track.ground(x + h, z)[0] - track.ground(x - h, z)[0]) / (2 * h), 1e-4); if (z > EDGE + h) near(right, (track.ground(x, z + h)[0] - track.ground(x, z - h)[0]) / (2 * h), 1e-4)
    top = Math.max(top, Math.abs(y)); steep = Math.max(steep, Math.hypot(ahead, right))
  }
  assert.ok(top <= sum && top > sum / 2, `${top}`); assert.ok(steep < 1 / 5 && steep > 0.06, `${steep}`)
})

test('soft: the sand holds a coasting wheel back by its share of the weight', () => {
  // level but soft, no drag, no other resistance: 107.9 kg x 9.81 x SOFT over a moving 111.7 kg. With SOFT 0.04 that is 0.379 m/s^2: 5 m/s becomes 4.24 in 2 s
  const wheel = new Wheel({ ...RIDER.wheel, height: 0, drag: 0, rolling: 0 }), suspension = suspended(RIDER.carried); suspension.settle()
  wheel.velocity = 5; wheel.terrain = new Dirt(suspension, { on: () => true, ground: () => [0, 0, 0], over: () => null, soft: () => SOFT })
  for (let k = 0; k < 2 / DT; k++) wheel.step(DT, 0)
  near(wheel.velocity, 5 - 2 * 107.9 * G * SOFT / (107.9 + 0.2 / wheel.radius ** 2), 1e-3)
  assert.equal(track.soft(8), 0); assert.equal(track.soft(9.99), 0); assert.equal(track.soft(12), SOFT)
})

test('the last obstacle\'s figures stay as they were while the wheel is on the sand', () => {
  const wheel = new Wheel({ ...RIDER.wheel, height: 0 }), suspension = suspended(RIDER.carried), dirt = wheel.terrain = new Dirt(suspension, track); suspension.settle()
  wheel.velocity = 4; wheel.place = [FIRST - 0.2, 8]; for (let k = 0; k < 1 / DT; k++) wheel.step(DT, 0)
  const last = { ...dirt.last }; assert.equal(last.kind, 'bump'); assert.ok(last.used > 0)
  wheel.place = [wheel.place[0], 30]; for (let k = 0; k < 2 / DT; k++) wheel.step(DT, 0)
  assert.deepEqual({ ...dirt.last }, last)
})

const file = files.findLast(f => f.includes('_v255')), more = { skip: !file && 'needs the controller file of 2.55' }
let flash = null
// The page's rider (the average female) on 2.55 along z = `side`: `lean` degrees kept until `kmh` is reached, then as much as holds that speed; `seconds` of it are
// looked at, or, with free, the lean stays as it was. Returns what the ride showed
export function over(side, kmh, seconds = 20, free = false) {
  flash ??= factory(image(file)).flash
  const board = new Board(flash), wheel = new Wheel(RIDER.wheel), suspension = suspended(RIDER.carried)
  show(board, new Display({})); for (const line of [3, 4]) plug(board, line, new Pack({}))
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.poise = POISE; suspension.settle(); suspension.set(height(0, side, () => 0), 0); wheel.place = [0, side]; const dirt = wheel.terrain = new Dirt(suspension, track); dirt.rider = RIDERS[0]
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  let trim = 0; const lean = () => { const short = kmh / 3.6 - wheel.velocity; trim = Math.max(-0.1, Math.min(0.1, trim + short * 0.0004)); return Math.max(-0.12, Math.min(0.12, short * 0.05 + trim)) }
  for (let t = 0; t < 14 && !wheel.fallen; t += 0.02) { wheel.asked = lean(); board.run(0.02) }
  const kept = free ? 0 : null, from = wheel.velocity * 3.6, o = { from, least: 1, most: 0, back: 0, ahead: 0, air: 0, leans: 0 }; let n = 0
  for (let t = 0; t < seconds && !wheel.fallen; t += 0.02, n++) {
    wheel.asked = kept ?? lean(); board.run(0.02)
    if (!dirt.time) for (let k = 0; k < 20; k++) suspension.step(0.001, 0)
    dirt.time = 0; const p = wheel.pitch * 180 / Math.PI
    o.least = Math.min(o.least, suspension.used); o.most = Math.max(o.most, suspension.used); o.back = Math.min(o.back, p); o.ahead = Math.max(o.ahead, p); o.air = Math.max(o.air, dirt.air); o.leans += wheel.asked * 180 / Math.PI
  }
  return { ...o, leans: o.leans / n, to: wheel.velocity * 3.6, fallen: wheel.fallen, thrown: dirt.thrown }
}
const told = o => `${o.from.toFixed(1)} to ${o.to.toFixed(1)} km/h, suspension ${(o.least * 1000).toFixed(0)} to ${(o.most * 1000).toFixed(0)} mm, pedals ${o.back.toFixed(1)} to ${o.ahead.toFixed(1)} degrees, ${o.air.toFixed(2)} s in the air at most, lean ${o.leans.toFixed(1)} on average${o.fallen ? ', DOWN' : ''}`

test('2.55 over the sand: at 15 and 25 km/h the rider stays on, the suspension works, and faster it works harder', more, t => {
  const [slow, fast] = [15, 25].map(kmh => { const o = over(40, kmh); t.diagnostic(`held at ${kmh} km/h: ${told(o)}`); return o })
  assert.ok(!slow.fallen && !fast.fallen); assert.ok(Math.abs(slow.to - 15) < 3)
  assert.ok(slow.most - slow.least > 0.01, 'the suspension works'); assert.ok(fast.most - fast.least > 1.3 * (slow.most - slow.least))
  assert.ok(slow.ahead - slow.back > 1, 'the pedals move'); assert.ok(slow.most < 0.088)
})

test('2.55, upright from 15 km/h: on the sand it slows sooner than on the pavement', more, t => {
  const [sand, paved] = [40, 0].map(side => { const o = over(side, 15, 6, true); t.diagnostic(`${side ? 'sand' : 'pavement'}: ${told(o)}`); return o })
  assert.ok(!sand.fallen && !paved.fallen); near(sand.from, 15, 2.5); near(paved.from, 15, 2.5)
  assert.ok(sand.from - sand.to > paved.from - paved.to + 2)
})
