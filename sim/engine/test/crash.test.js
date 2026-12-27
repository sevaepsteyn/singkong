// The crash of the wheel (crash.js) and of its rider (faller.js), without KingSong's program: against results worked by hand.
// Run: node --test sim/engine/test/crash.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Wheel } from '../wheel.js'
import { Crash } from '../crash.js'
import { Faller, FRICTION, RUN } from '../faller.js'
import { ridden, RIDERS, BODY } from '../rider.js'

const DT = 1 / 16000, G = 9.81, KMH = 1 / 3.6, near = (a, b, part, what) => assert.ok(Math.abs(a - b) <= part * Math.abs(b), `${what}: ${a}, by hand ${b}`)

// A wheel with a rider (or none), as it goes over: the pitch and roll and their rates, the speed
function over({ kmh = 0, pitch = 0, roll = 0, rate = 0, rollRate = 0, who = RIDERS[0], heading = 0 }) {
  const wheel = new Wheel(ridden(who).wheel), crash = wheel.crash = new Crash()
  Object.assign(wheel, { velocity: kmh * KMH, pitch, roll, rate, rollRate, heading, fallen: true }); crash.who = who.mass ? who : null
  crash.begin(wheel); return { wheel, crash }
}
// Let it go on until both are still; watch(crash) after each millisecond. Returns the seconds it took
function fall({ wheel, crash }, watch = () => {}, most = 40) {
  let t = 0
  while (!crash.done && t < most) { for (let k = 0; k < 16; k++) wheel.step(DT, 0); t += 16 * DT; watch(crash) }
  return t
}

test('a wheel that tips over sideways from rest takes as long as a stiff pendulum on a round tyre', () => {
  // energy: I w^2 / 2 = m g (h - t)(cos a0 - cos a), with the tread's round t under it: the centre of the weight is h - t above the round's middle,
  // which itself stays t above the ground, and the distance to the contact is as the law of cosines gives. Time from 0.15 to 0.55 rad, summed up
  const { wheel, crash } = over({ roll: 0.15, who: { mass: 0, height: 0 } }), t = 0.038, h = 0.229 + crash.up - t, m = 33
  let hand = 0; const steps = 4000
  for (let i = 0; i < steps; i++) {
    const f = 1 - ((i + 0.5) / steps) ** 2, a = 0.55 - 0.4 * f, da = 0.8 * (i + 0.5) / steps / steps       // finer steps near the start, where it stands still
    hand += da / Math.sqrt(2 * m * G * h * (Math.cos(0.15) - Math.cos(a)) / (crash.inertia[0] + m * (h * h + t * t + 2 * h * t * Math.cos(a))))
  }
  let time = 0; while (wheel.roll < 0.55) { wheel.step(DT, 0); time += DT }
  near(time, hand, 0.03, 'seconds')
})

test('a wheel lying on its side slides speed^2 / (2 x friction x g), with the friction of the shell and what it digs in besides', () => {
  const { wheel, crash } = over({ roll: 1.4, who: { mass: 0, height: 0 } }); fall({ wheel, crash })
  assert.ok(crash.settled && Math.abs(wheel.roll) > 1.2)
  crash.settled = false; crash.spin = 0; crash.velocity = [4, 0, 0]; const from = crash.place[0]
  fall({ wheel, crash }); near(crash.place[0] - from, (16 - 1) / (2 * 1.75 * G) + (1 / 1.3 - 0.45 / 1.3 ** 2 * Math.log(1 + 1.3 / 0.45)) / G, 0.08, 'metres')      // below 1 m/s it digs in less: the integral of v dv / g (0.45 + 1.3 v)
})

// but for the push that tips a wheel standing on an edge over to its side, which is counted (`helped`)
test('without the motor energy only goes down, in the air and on the ground', () => {
  for (const how of [{ kmh: 25, pitch: 0.785, rate: 3 }, { kmh: 25, roll: 0.75, rollRate: 1 }, { kmh: 15, pitch: -0.785, rate: -3 }]) {
    const it = over(how), first = it.crash.energy(); let before = first, most = 0
    fall(it, crash => { const now = crash.energy() - crash.helped; most = Math.max(most, now - before); before = Math.min(before, now) })
    assert.ok(most < 0.004 * first, `${JSON.stringify(how)}: rose by ${most} J of ${first}`)
  }
})

test('at walking pace it does not go over its top; at 50 km/h it goes at least half a turn', () => {
  const slow = over({ kmh: 5, pitch: 0.785, rate: 2 }); fall(slow); assert.ok(slow.crash.halves === 0, `${slow.crash.furthest} rad`)
  const fast = over({ kmh: 50, pitch: 0.785, rate: 3 }); fall(fast); assert.ok(fast.crash.halves >= 1, `${fast.crash.furthest} rad`)
})

// The owner's word (2026-12-27): a wheel that shoots out from under its rider trips over very fast, often spiralling to one side,
// and does not go far
test('a wheel that shoots out from under its rider curves off to one side and is down soon', t => {
  for (const kmh of [20, 30, 45, 60]) {
    const it = over({ kmh, pitch: -0.785, rate: -2.5 }), { crash, wheel } = it; let time = 0, down = null, way = null
    fall(it, () => { time += 0.001; if (down === null && (Math.abs(wheel.roll) > 0.9 || crash.shown().axes[1][1] < 0.3)) { down = time; way = Math.atan2(crash.velocity[2], crash.velocity[0]) } })
    t.diagnostic(`${kmh} km/h: on its side or on end after ${down?.toFixed(2)} s, turned ${(way * 57.3).toFixed(0)} degrees by then, at rest after ${crash.slid.toFixed(1)} m`)
    assert.ok(down < 1.2, `${kmh} km/h: down after ${down} s`)
    assert.ok(crash.slid < kmh * 0.2, `${kmh} km/h: ${crash.slid} m`)
    assert.ok(Math.abs(way) > 0.1, `it went straight on: ${way} rad`)
  }
})

// The owner's word (2026-12-27): on its own the wheel goes a bit, not far. Our limit for that: 6 m at 30 km/h, 12 m at 60, and in step between
test('after a fall forwards or to the side the wheel does not go far, and turns over a few times at most', t => {
  for (const kmh of [10, 20, 30, 40, 50, 60]) for (const how of [{ pitch: 0.785, rate: 2.2 }, { pitch: 0.785, rate: 3 }, { roll: 0.75, rollRate: 1 }]) {
    const it = over({ kmh, ...how }), { crash } = it; fall(it)
    assert.ok(crash.slid < kmh * 0.2 && crash.halves <= 6, `${kmh} km/h ${JSON.stringify(how)}: ${crash.slid} m, ${crash.halves / 2} turns`)
  }
})

test('which side it goes to differs from fall to fall, and the same fall goes the same way again', () => {
  const side = kmh => { const it = over({ kmh, pitch: -0.785, rate: -2.5 }); fall(it); return [Math.sign(it.crash.place[2]), it.crash.place[2]] }
  const all = [28, 29, 30, 31, 32, 33, 34, 35].map(side), ways = all.map(([s]) => s)
  assert.ok(ways.includes(1) && ways.includes(-1), `${ways}`); assert.deepEqual(side(30), all[2])
})

test('it always comes to rest, on a side, whichever way it went over', t => {
  for (const kmh of [0, 5, 10, 20, 30, 45, 60]) for (const how of [{ pitch: 0.785, rate: 3 }, { pitch: -0.785, rate: -3 }, { roll: 0.75, rollRate: 1 }, { roll: -0.75, rollRate: -1 }, { pitch: 0.05 }]) {
    const it = over({ kmh, ...how }), took = fall(it), { crash, wheel } = it
    t.diagnostic(`${kmh} km/h ${JSON.stringify(how)}: ${took.toFixed(1)} s, ${crash.slid.toFixed(1)} m, ${(crash.furthest * 57.3).toFixed(0)} deg, roll ${(wheel.roll * 57.3).toFixed(0)}, rider ${crash.faller.ran ? 'ran' : 'fell'} ${crash.faller.gone.toFixed(1)} m`)
    assert.ok(crash.done && took < 25, `${kmh} km/h, ${JSON.stringify(how)}: ${took} s`)
    assert.ok(Math.abs(wheel.roll) > 0.9, `roll ${wheel.roll}`); assert.equal(wheel.velocity, 0)
    // nothing far under the road, nothing hanging over it
    assert.ok(crash.shown().axle[1] > 0.05 && crash.shown().axle[1] < 0.3, `axle at ${crash.shown().axle[1]} m`)
  }
})

test('the sensor feels nothing in free fall and the weight at rest, and the motor sees the tyre turn against the shell', () => {
  const { wheel, crash } = over({ kmh: 10, pitch: 0.785, rate: 2 })
  crash.place[1] += 3; wheel.step(DT, 0); crash.rates = [0, 0, 0]; wheel.step(DT, 0)
  assert.ok(Math.hypot(...wheel.sensor().accel) < 0.02); near(wheel.speed, crash.spin, 1e-3, 'rad/s')
  // in the air the motor turns the tyre one way and the shell the other, and no turning is made: J s = I w
  const spin = crash.spin; for (let k = 0; k < 160; k++) wheel.step(DT, 10)
  near(0.2 * (crash.spin - spin), crash.inertia[2] * crash.rates[2], 0.05, 'N m s'); assert.ok(crash.spin > spin)
  fall({ wheel, crash }); near(Math.hypot(...wheel.sensor().accel), 1, 1e-6, 'g'); assert.deepEqual(wheel.sensor().gyro.map(Math.abs), [0, 0, 0])
})

test('a rider at 5 km/h stays on their feet; at 30 km/h they go down and slide about speed^2 / (2 x friction x g)', () => {
  for (const who of RIDERS.slice(0, 2)) {
    const wheel = new Wheel(ridden(who).wheel); Object.assign(wheel, { velocity: 5 * KMH, pitch: 0.4 })
    const runs = new Faller(who, wheel); let t = 0; for (; !runs.settled && t < 10; t += 0.02) runs.step(0.02)
    assert.ok(runs.ran && runs.mode === 'stands' && runs.settled && runs.gone < 3 && Math.abs(runs.tilt) < 0.02, `${runs.mode} ${runs.gone} m`)
    wheel.velocity = 30 * KMH; const falls = new Faller(who, wheel); assert.ok(falls.speed > RUN); t = 0
    for (; !falls.settled && t < 20; t += 0.02) falls.step(0.02)
    assert.equal(falls.mode, 'lies'); assert.ok(Math.abs(falls.tilt) > 1.2)
    // the way to a stop on the ground, and friction x height for the weight's fall from there: the fall's time is made up for by the harder push as it ends
    const hand = (30 * KMH) ** 2 / (2 * FRICTION * G); assert.ok(falls.gone > hand * 0.95 && falls.gone < hand + 1.2, `${falls.gone} m, by hand ${hand}`)
  }
})

test('without a crash a fallen wheel still lies dead as it fell; with one the ride before the fall is the same to the last digit', () => {
  const plain = new Wheel(ridden(RIDERS[0]).wheel), given = new Wheel(ridden(RIDERS[0]).wheel); given.crash = new Crash()
  for (const wheel of [plain, given]) wheel.pitch = 0.1
  while (!plain.fallen) { assert.equal(plain.pitch, given.pitch); plain.step(DT, 3); given.step(DT, 3) }
  assert.ok(given.fallen); assert.equal(plain.velocity, 0); assert.ok(given.velocity > 0)
})
