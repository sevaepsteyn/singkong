// 2.55 carries the average female off a kerb, and along the dirt road over one whole series, at a steady 15 km/h: the run that the
// series' sizes come from. "Too big" is the first size whose landing bends the rider's knees right through, and throws the rider off.
// The series must end one size past the first that does it. The rider is the page's: the average female, who keeps her own balance (POISE).
// Takes about a minute; run it through verify.py.
// Run: .venv/bin/python tools/verify.py dirtride
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, image } from './versions.js'
import { Board, factory } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel } from '../wheel.js'
import { Dirt } from '../dirt.js'
import { track, SERIES, SIZES, DIRT } from '../track.js'
import { suspended } from '../linkage.js'
import { ridden, RIDERS, POISE } from '../rider.js'
import { Display, connect as show } from '../display.js'
import { Pack, connect as plug } from '../pack.js'

const file = files.findLast(f => f.includes('_v255')), KMH = 15, more = { skip: !file && 'needs the controller file of 2.55' }
let flash = null

// The wheel on 2.55, balancing with the average female, on this ground at x
function ready(ground, x = 0) {
  flash ??= factory(image(file)).flash
  const board = new Board(flash), rider = ridden(RIDERS[0]), wheel = new Wheel(rider.wheel), suspension = suspended(rider.carried)
  show(board, new Display({})); for (const line of [3, 4]) plug(board, line, new Pack({}))
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.poise = POISE; suspension.settle(); wheel.place = [x, DIRT.middle]; const dirt = wheel.terrain = new Dirt(suspension, ground); dirt.rider = RIDERS[0]
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  let trim = 0
  // 20 ms with a simple rider: asks for the lean that brings 15 km/h, 7 degrees at most
  const ride = () => { const short = KMH / 3.6 - wheel.velocity; trim = Math.max(-0.1, Math.min(0.1, trim + short * 0.0002)); wheel.asked = Math.max(-0.12, Math.min(0.12, short * 0.05 + trim)); board.run(0.02) }
  return { board, wheel, suspension, dirt, ride }
}

test('off a kerb of 12 cm at 15 km/h: 0.14 s in the air, the wheel hardly changes its speed and the pedals stay level', more, t => {
  // by hand: the wheel hangs 22.2 mm x 99.9 / 107.9 = 20.6 mm lower at once, and falls the other 99.4 mm in sqrt(2 x 0.0994 / 9.81) = 0.142 s.
  // (the knees straighten too, which takes the wheel down a little sooner: up to 48.8 mm x 74.9 / 107.9 = 33.9 mm less to fall, 0.115 s)
  // Gravity turns nothing in the air. Riding level the motor gives at most what the air and the tyre take at 4.2 m/s, (10.6 + 6.6) N x 0.229 m = 3.9 N m:
  // on a free wheel of 0.2 kg m^2 that is 3.9 / 0.2 x 0.142 = 2.8 rad/s, 2.3 km/h
  // The edge is rounded as the wheel rolls over it: down a circle of its own radius
  let edge = Infinity; const R = S16.radius, deep = 0.12, end = Math.sqrt(R * R - (R - deep) ** 2)
  const { board, wheel, dirt, ride } = ready({ on: () => true, over: () => null, ground: x => { const d = x - edge; return d <= 0 ? [0, 0, 0] : d >= end ? [-deep, 0, 0] : [Math.sqrt(R * R - d * d) - R, -d / Math.sqrt(R * R - d * d), 0] } })
  for (let k = 0; k < 14 * 50; k++) ride()
  const speed = wheel.velocity, level = wheel.pitch; edge = wheel.place[0] + 0.1
  let flown = 0, spun = 0, tilted = 0
  for (let k = 0; k < 1000; k++) { board.run(0.001); flown = Math.max(flown, dirt.air); if (dirt.air) spun = Math.max(spun, Math.abs(wheel.spun * R - speed)); tilted = Math.max(tilted, Math.abs(wheel.pitch - level)) }
  t.diagnostic(`${flown.toFixed(3)} s in the air, spin changed by ${(spun * 3.6).toFixed(2)} km/h, pedals by ${(tilted * 180 / Math.PI).toFixed(2)} degrees`)
  assert.ok(!wheel.fallen && flown > 0.113 && flown < 0.144, `${flown} s`); assert.ok(spun * 3.6 < 2.3, `${spun * 3.6} km/h`); assert.ok(tilted < Math.PI / 180, `${tilted} rad`)
})

test('one series at 15 km/h: the wheel leaves the ground at each, and the first size that throws the rider off is the one before the last', more, t => {
  const met = [], tilt = new Map(); let { wheel, dirt, ride } = ready(track)
  for (let k = 0; k < 180 * 50 && met.length < SERIES.length + 1; k++) {
    ride()
    if (dirt.last && dirt.last !== met.at(-1)) met.push(dirt.last)
    if (dirt.last) tilt.set(dirt.last, Math.max(tilt.get(dirt.last) ?? 0, Math.abs(wheel.pitch) * 180 / Math.PI))
    if (wheel.fallen) { met.at(-1).tipped = !met.at(-1).thrown; ({ wheel, dirt, ride } = ready(track, wheel.place[0] + 1)) }          // on again behind it
  }
  for (const o of met) t.diagnostic(`${o.kind} ${(o.size * 100).toFixed(0)} cm at ${o.kmh.toFixed(1)} km/h: ${o.air.toFixed(2)} s and ${o.far.toFixed(2)} m in the air, down at ${o.down.toFixed(2)} m/s, ${(o.used * 1000).toFixed(0)} mm used, knees ${(o.knees * 1000).toFixed(0)} mm, ${o.hits} hits, pedals ${tilt.get(o).toFixed(0)} degrees${o.thrown ? ', THROWN OFF' : o.tipped ? ', TIPPED OVER' : ''}`)
  assert.deepEqual(met.map(o => [o.kind, o.size]), [...SERIES, SERIES[0]].map(o => [o.kind, o.size]))          // and then from the smallest again
  assert.ok(met.every(o => Math.abs(o.kmh - KMH) < 4))                                                        // it comes faster after a new start
  const series = met.slice(0, SERIES.length)
  // too big, and one size past it. On the last one the wheel may also tip over before it lands
  for (const kind of ['bump', 'jump']) assert.deepEqual(series.filter(o => o.kind === kind && (o.thrown || o.tipped)).map(o => o.size), SIZES.slice(-2), kind)
  assert.ok(series.filter(o => o.size === SIZES.at(-2)).every(o => o.thrown))
  // The rider's feet are weightless in the air, so the program levels the shell with little spin and the pedals stay under the feet: the ankles (POISE.reach)
  // are not bent through where the rider stays on. (As one stiff piece with the rider they tipped 37 degrees on the 46 cm bump)
  assert.ok(series.filter(o => o.size < SIZES.at(-2)).every(o => tilt.get(o) < POISE.reach * 180 / Math.PI))
  assert.ok(series.every(o => o.tipped || o.air > 0.1 && o.air < 0.7))
})
