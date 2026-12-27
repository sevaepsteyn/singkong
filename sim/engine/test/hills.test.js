// The grass and the hills with moguls to the left of the paved road: their shape, plain slopes against sums worked by hand, and rides over them with KingSong's 2.55.
// Run: node --test sim/engine/test/hills.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, image } from './versions.js'
import { Board, factory } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel } from '../wheel.js'
import { Dirt } from '../dirt.js'
import { Crash } from '../crash.js'
import { track, height, PAVED } from '../track.js'
import { START, GRASS, ROUGH, MOGULS, hills, field, held } from '../hills.js'
import { suspended } from '../linkage.js'
import { ridden, RIDERS, POISE } from '../rider.js'
import { Display, connect as show } from '../display.js'
import { Pack, connect as plug } from '../pack.js'

const near = (a, b, by, what = '') => assert.ok(Math.abs(a - b) <= by, `${what} ${a}, expected ${b}`)
const RIDER = ridden(RIDERS[0]), G = 9.81, DT = 1 / 16000, DEGREES = 180 / Math.PI

test('a level strip of grass beside the road, then hills, without a step anywhere and never below the road', () => {
  let top = 0
  for (const x of [0, 13.7, 211, -340]) {
    let last = 0
    for (let z = -PAVED - 0.001; z > -150; z -= 0.001) {
      const h = height(x, z, () => 0.033); assert.ok(h >= 0 && Math.abs(h - last) < 1e-3, `${x} ${z}`); last = h; top = Math.max(top, h)
      if (z > START) assert.equal(h, 0)
    }
  }
  assert.ok(START < -PAVED - 5 && top > 6 && top < 10, `${top}`)
  assert.equal(height(5, 0, () => 0.033), 0.033); assert.ok(track.on(-PAVED - 0.01) && track.on(-500) && !track.on(-PAVED + 0.01)); assert.equal(track.over(60, -8), null)
})

test('their slopes are the height\'s own; the hills reach 1 in 3 and not 2 in 5, with moguls not 3 in 5; about half of the ground has moguls', () => {
  const h = 1e-5; let bare = 0, most = 0, some = 0; const count = 20000
  for (let k = 0; k < count; k++) {
    const x = (k * 7.31) % 1911 - 300, z = START - (k * 3.77) % 440
    for (const smooth of [true, false]) {
      const [, ahead, right] = hills(x, z, smooth), steep = Math.hypot(ahead, right)
      near(ahead, (hills(x + h, z, smooth)[0] - hills(x - h, z, smooth)[0]) / (2 * h), 1e-4); if (z < START - h) near(right, (hills(x, z + h, smooth)[0] - hills(x, z - h, smooth)[0]) / (2 * h), 1e-4)
      if (smooth) bare = Math.max(bare, steep); else most = Math.max(most, steep)
    }
    if (field(x, z)[0] > 0.5) some++
  }
  assert.ok(bare > 1 / 3 && bare < 2 / 5, `${bare}`); assert.ok(most > bare && most < 3 / 5, `${most}`); near(some / count, 0.5, 0.1)
})

test('moguls stand in rows, each shifted by half of one: a crest here is a hollow half a length on, and a crest again half a row over as well', () => {
  let at = null; for (let x = 0; x < 400 && !at; x += MOGULS.along) for (let z = -MOGULS.across * 20; z > -200 && !at; z -= MOGULS.across) if (field(x, z)[0] === 1 && field(x + 2, z - 2)[0] === 1) at = [x, z]
  const own = (x, z) => hills(x, z)[0] - hills(x, z, true)[0], [x, z] = at
  near(own(x, z), MOGULS.high, 1e-9); near(own(x + MOGULS.along / 2, z), -MOGULS.high, 1e-9); near(own(x + MOGULS.along / 2, z - MOGULS.across / 2), MOGULS.high, 1e-9)
})

test('the grass holds a coasting wheel back by its share of the weight, more on the hills', () => {
  near(held(START + 1), GRASS, 1e-12); near(held(-200), ROUGH, 1e-12); assert.equal(track.soft(-8), GRASS); assert.equal(track.soft(5), 0)
  const wheel = new Wheel({ ...RIDER.wheel, height: 0, drag: 0, rolling: 0 }), suspension = suspended(RIDER.carried); suspension.settle()
  wheel.velocity = 5; wheel.place = [0, -8]; wheel.terrain = new Dirt(suspension, track); for (let k = 0; k < 2 / DT; k++) wheel.step(DT, 0)
  near(wheel.velocity, 5 - 2 * 107.9 * G * GRASS / (107.9 + 0.2 / wheel.radius ** 2), 1e-3)
})

test('a wheel that falls on top of a hill lies on the hill', () => {
  let x = 0; while (hills(x, -100)[0] < 6) x++
  const wheel = new Wheel(RIDER.wheel), suspension = suspended(RIDER.carried); suspension.settle(); suspension.set(hills(x, -100)[0], 0)
  wheel.place = [x, -100]; wheel.roll = 0.9; wheel.velocity = 2; wheel.terrain = new Dirt(suspension, track); wheel.crash = Object.assign(new Crash(), { ground: track.ground, bog: track.bog, who: RIDERS[0] })
  for (let k = 0; k < 20 && !wheel.crash.done || !k; k += 0.001) wheel.step(0.001, 0)
  const { axle, rider } = wheel.crash.shown(), over = ([a, y, b]) => y - hills(a, b)[0]
  assert.ok(wheel.crash.done && over(axle) > 0.02 && over(axle) < 0.4, `${over(axle)}`); assert.ok(over(rider.place) > 0 && over(rider.place) < 1.2)
})

const file = files.findLast(f => f.includes('_v255')), more = { skip: !file && 'needs the controller file of 2.55' }
let flash = null
// The page's rider on 2.55 along this ground from x on, steering for z, with as much lean as holds `kmh`, `most` degrees at most, for this many metres. Returns what the ride showed after the first 15 m
function over(ground, [x, z], kmh, metres = 120, most = 10) {
  flash ??= factory(image(file)).flash
  const board = new Board(flash), wheel = new Wheel(RIDER.wheel), suspension = suspended(RIDER.carried); let beeps = 0
  show(board, new Display({})); for (const line of [3, 4]) plug(board, line, new Pack({})); board.machine.parts.pinsB.watch(8, level => { if (level === 1) beeps++ })
  const drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.poise = POISE; wheel.place = [x, z]; suspension.settle(); suspension.set(ground(x, z)[0], 0); const dirt = wheel.terrain = new Dirt(suspension, { on: () => true, ground, over: () => null }); dirt.rider = RIDERS[0]
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  const o = { slow: Infinity, fast: 0, back: 0, ahead: 0, least: 1, used: 0, torque: 0, brakes: 0, amps: 0, lean: 0, air: 0 }, before = beeps; let trim = 0
  for (let t = 0; t < 15 + 6 * metres / kmh && !wheel.fallen && wheel.place[0] < x + metres; t += 0.02) {
    const short = kmh / 3.6 - wheel.velocity, limit = most / DEGREES; trim = Math.max(-limit, Math.min(limit, trim + short * 0.002)); wheel.asked = Math.max(-limit, Math.min(limit, short * 0.06 + trim)); wheel.pushing = true
    wheel.tip = Math.max(-0.2, Math.min(0.2, ((z - wheel.place[1]) * 0.1 - wheel.heading) * 0.5)); board.run(0.02)
    if (wheel.place[0] < x + 15) continue
    const v = wheel.velocity * 3.6, p = wheel.pitch * DEGREES
    o.slow = Math.min(o.slow, v); o.fast = Math.max(o.fast, v); o.back = Math.min(o.back, p); o.ahead = Math.max(o.ahead, p); o.least = Math.min(o.least, suspension.used); o.used = Math.max(o.used, suspension.used)
    o.torque = Math.max(o.torque, drive.torque); o.brakes = Math.min(o.brakes, drive.torque); o.amps = Math.max(o.amps, drive.current); o.lean = Math.max(o.lean, wheel.asked * DEGREES); o.air = Math.max(o.air, dirt.air)
  }
  return { ...o, fallen: wheel.fallen, thrown: dirt.thrown, went: wheel.place[0] - x, beeps: beeps - before }
}
const told = o => `${o.slow.toFixed(0)} to ${o.fast.toFixed(0)} km/h, pedals ${o.back.toFixed(1)} to ${o.ahead.toFixed(1)} degrees, suspension ${(o.least * 1000).toFixed(0)} to ${(o.used * 1000).toFixed(0)} mm, motor ${o.brakes.toFixed(0)} to ${o.torque.toFixed(0)} N m, ${o.amps.toFixed(0)} A at most, lean up to ${o.lean.toFixed(0)}, ${o.air.toFixed(2)} s in the air at most, ${o.beeps} beeps${o.thrown ? ', THROWN OFF' : o.fallen ? ', DOWN' : ''}`
// A plain slope: level for 20 m, then over 10 m into this one, as a part of 1, up or down
const plain = steep => x => { const t = x - 20; return t <= 0 ? [0, 0, 0] : t < 10 ? [steep * t * t / 20, steep * t / 10, 0] : [steep * (t - 5), steep, 0] }

test('2.55 on plain slopes at 15 km/h: 1 in 5 and 2 in 5 up and down; 3 in 5 is too steep for the arrow keys\' 10 degrees of lean', more, t => {
  const weight = 107.9 * G, by = {}
  for (const steep of [0.2, 0.4, -0.4, 0.6]) { const o = by[steep] = over(plain(steep), [0, 0], 15, 80); t.diagnostic(`${steep * 100} %: ${told(o)}, went ${o.went.toFixed(0)} m`) }
  // by hand: the motor has to bring the weight's part along the slope, 107.9 kg x 9.81 x sin(slope) x the wheel's radius. Seen a while after the start, with more while it finds its speed
  for (const steep of [0.2, 0.4]) { const least = weight * Math.sin(Math.atan(steep)) * S16.radius; assert.ok(!by[steep].fallen && by[steep].went >= 80 && by[steep].torque > least && by[steep].torque < 1.6 * least + 25, `${by[steep].torque} for ${least}`) }
  assert.ok(!by[-0.4].fallen && by[-0.4].went >= 80 && by[-0.4].brakes < -weight * Math.sin(Math.atan(0.4)) * S16.radius * 0.8)
  assert.ok(by[0.6].slow < 5, 'it does not get up')
})

test('2.55 over the hills: at 15 km/h the rider stays on, with and without moguls, and the moguls work the suspension hard', more, t => {
  // from a level place well up on them
  let x = 0; const z = -90; while (Math.abs(hills(x, z, true)[1]) > 0.02 || hills(x, z, true)[0] < 4) x += 0.5
  const smooth = over((a, b) => hills(a, b, true), [x, z], 15, 150), rough = over(hills, [x, z], 15, 150); t.diagnostic(`smooth: ${told(smooth)}`); t.diagnostic(`moguls: ${told(rough)}`)
  for (const o of [smooth, rough]) assert.ok(!o.fallen && o.went >= 150, told(o))
  assert.ok(rough.used - rough.least > 5 * (smooth.used - smooth.least) && rough.used - rough.least > 0.03)
})
