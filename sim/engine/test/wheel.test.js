// The wheel and its rider, forwards and backwards only, checked against the formulas for a pendulum standing on a wheel.
import test from 'node:test'
import assert from 'node:assert/strict'
import { Wheel, STAND } from '../wheel.js'
import { Crash } from '../crash.js'
import { POISE } from '../rider.js'

const SHAPE = { radius: 0.23, wheelMass: 8, wheelInertia: 0.2, bodyMass: 100, height: 0.8, bodyInertia: 12 }
const G = 9.81, DT = 1 / 16000
const M = SHAPE.bodyMass + SHAPE.wheelMass + SHAPE.wheelInertia / SHAPE.radius ** 2        // what resists a push along the road
const J = SHAPE.bodyInertia + SHAPE.bodyMass * SHAPE.height ** 2                           // what resists turning about the axle
const ML = SHAPE.bodyMass * SHAPE.height
const near = (actual, expected, part, what) => assert.ok(Math.abs(actual - expected) <= Math.abs(expected) * part, `${what}: ${actual}, expected ${expected}`)
const run = (wheel, seconds, torque = 0) => { for (let i = 0; i < Math.round(seconds / DT); i++) wheel.step(DT, torque) }

test('exactly upright and left alone, it stays where it is', () => {
  const wheel = new Wheel(SHAPE); run(wheel, 1)
  assert.deepEqual([wheel.position, wheel.velocity, wheel.pitch, wheel.rate], [0, 0, 0, 0])
})

test('a small tilt grows as cosh(t x sqrt(m g l M / (M J - (m l)^2))), and the wheel rolls back under it', () => {
  const wheel = new Wheel(SHAPE), rate = Math.sqrt(ML * G * M / (M * J - ML ** 2))
  wheel.pitch = 1e-4; run(wheel, 0.5)
  near(wheel.pitch, 1e-4 * Math.cosh(rate * 0.5), 1e-4, 'pitch')
  near(wheel.position, -ML / M * (wheel.pitch - 1e-4), 1e-4, 'position')
})

test('falling freely, the energy of motion and of height together stay the same', () => {
  const wheel = new Wheel(SHAPE); wheel.pitch = 0.05
  const before = wheel.energy(); run(wheel, 0.7)
  assert.ok(wheel.pitch > 0.3 && !wheel.fallen, `it is falling: ${wheel.pitch}`)
  near(wheel.energy(), before, 1e-9, 'energy')
})

test('leaning at the right angle for a torque, it holds the angle and gains speed at torque / (radius x M)', () => {
  const torque = 30, a = torque / (SHAPE.radius * M)
  const angle = Math.atan2(a, G) + Math.asin(torque / (ML * Math.hypot(a, G)))
  const wheel = new Wheel(SHAPE); wheel.pitch = angle; run(wheel, 0.2, torque)
  near(wheel.velocity, a * 0.2, 1e-6, 'velocity'); near(wheel.pitch, angle, 1e-6, 'pitch'); near(wheel.acceleration, a, 1e-6, 'acceleration')
})

test('a rider who leans moves the weight forward while the wheel stays level', () => {
  const lean = 3 * Math.PI / 180
  const torque = ML * G * Math.sin(lean) / (1 + ML * Math.cos(lean) / (SHAPE.radius * M))
  const wheel = new Wheel(SHAPE); wheel.lean = lean; run(wheel, 0.2, torque)
  near(wheel.velocity, torque / (SHAPE.radius * M) * 0.2, 1e-6, 'velocity')
  assert.ok(Math.abs(wheel.pitch) < 1e-9, `level: ${wheel.pitch}`)
})

test('air and tyre hold it back by drag x speed squared plus rolling x weight', () => {
  const wheel = new Wheel({ ...SHAPE, drag: 0.4, rolling: 0.01 }); wheel.velocity = 10
  const force = 0.4 * 100 + 0.01 * (SHAPE.bodyMass + SHAPE.wheelMass) * G
  wheel.step(DT, 0)
  near(wheel.acceleration, -force * J / (M * J - ML ** 2), 1e-4, 'acceleration')      // the speed has dropped a little in the step
  const back = new Wheel({ ...SHAPE, drag: 0.4, rolling: 0.01 }); back.velocity = -10; back.step(DT, 0)
  near(back.acceleration, force * J / (M * J - ML ** 2), 1e-4, 'backwards')
})

test('the motor turns at the wheel\'s speed less the body\'s own turning', () => {
  const wheel = new Wheel(SHAPE); wheel.velocity = 5; wheel.rate = 0.7
  near(wheel.speed, 5 / SHAPE.radius - 0.7, 1e-12, 'speed')
})

test('the motion sensor shows the tilt when still, the push when speeding up, and the turning rate', () => {
  const wheel = new Wheel(SHAPE), tilt = 10 * Math.PI / 180
  wheel.pitch = tilt; wheel.held = true; wheel.step(DT, 0)
  let { accel, gyro } = wheel.sensor()
  near(accel[0], Math.sin(tilt), 1e-12, 'x'); assert.equal(accel[1], 0); near(accel[2], Math.cos(tilt), 1e-12, 'z'); assert.deepEqual(gyro, [0, 0, 0])
  wheel.held = false; wheel.rate = 0.5; wheel.step(DT, 20)
  ;({ accel, gyro } = wheel.sensor())
  const a = wheel.acceleration, p = wheel.pitch
  near(accel[0], Math.sin(p) - a * Math.cos(p) / G, 1e-12, 'x moving'); near(accel[2], Math.cos(p) + a * Math.sin(p) / G, 1e-12, 'z moving')
  near(gyro[1], -wheel.rate * 180 / Math.PI, 1e-12, 'gyro'); assert.equal(gyro[0], 0); assert.equal(gyro[2], 0)
})

test('held by a hand, nothing moves whatever the motor does', () => {
  const wheel = new Wheel(SHAPE); wheel.held = true; wheel.pitch = 0.02; run(wheel, 0.1, 50)
  assert.deepEqual([wheel.position, wheel.velocity, wheel.pitch, wheel.rate, wheel.speed, wheel.acceleration], [0, 0, 0.02, 0, 0, 0])
})

test('past the angle where the pedal meets the road it has fallen, and lies still', () => {
  const wheel = new Wheel({ ...SHAPE, ground: 0.6 }); wheel.pitch = 0.3; run(wheel, 3)
  assert.equal(wheel.fallen, true); assert.equal(wheel.pitch, 0.6); assert.equal(wheel.rate, 0); assert.equal(wheel.velocity, 0)
  const back = new Wheel({ ...SHAPE, ground: 0.6 }); back.pitch = -0.3; run(back, 3)
  assert.equal(back.fallen, true); assert.equal(back.pitch, -0.6)
})

// ---- the stand: a wheel with nobody on it and no motor tips back and rests ------------------------------------------------

// A shell alone, near an S16 Pro's: 25 kg with its centre 0.1 m above the axle. Its time constant by hand:
// M = 25 + 8 + 0.2 / 0.0529 = 36.78, J = 0.6 + 0.25 = 0.85, m l = 2.5; sqrt(2.5 x 9.81 x 36.78 / (36.78 x 0.85 - 6.25)) = 6.006 a second
const SHELL = { radius: 0.23, wheelMass: 8, wheelInertia: 0.2, bodyMass: 25, height: 0.1, bodyInertia: 0.6 }, DEG = Math.PI / 180

test('let go with nobody on it, an upright wheel tips backwards and comes to rest on its stand, 64 degrees back', () => {
  const wheel = new Wheel(SHELL); wheel.loose = true
  // the weight 2 degrees behind the upright line: the tilt is 2 x (cosh(6.006 t) - 1) degrees back, 4.20 after 0.3 s
  run(wheel, 0.3); near(wheel.pitch, -4.2 * DEG, 0.01, 'pitch after 0.3 s')
  assert.equal(wheel.parked, false)
  // by the same formula 64 degrees after 0.69 s; the real pull grows less than the angle, so a little later
  run(wheel, 0.38); assert.equal(wheel.parked, false)
  run(wheel, 0.2); assert.equal(wheel.parked, true); assert.equal(wheel.fallen, false)
  assert.deepEqual([wheel.pitch, wheel.rate, wheel.velocity, wheel.speed], [-STAND, 0, 0, 0])
  // at rest the sensor feels 1 g, sin 64 = 0.8988 of it along the axis that points back
  const { accel, gyro } = wheel.sensor()
  near(accel[0], -0.89879, 1e-4, 'x'); near(accel[2], 0.43837, 1e-4, 'z'); assert.deepEqual(gyro, [0, 0, 0])
  run(wheel, 0.5, 20); assert.equal(wheel.pitch, -STAND, 'it stays there'); near(STAND, 64 * DEG, 1e-12)
  // the page's wheel counts 45 degrees as a fall with a rider on: a loose one goes past that to its stand, back only
  const page = new Wheel({ ...SHELL, ground: Math.PI / 4 }); page.loose = true; run(page, 1.2); assert.deepEqual([page.parked, page.fallen], [true, false])
  // the same with the engine's crash at hand (crash.js): tipping back onto the stand is no crash
  const armed = new Wheel({ ...SHELL, ground: Math.PI / 4 }); armed.crash = new Crash(); armed.loose = true; run(armed, 1.2); assert.deepEqual([armed.parked, armed.fallen], [true, false])
  const front = new Wheel({ ...SHELL, ground: Math.PI / 4 }); front.loose = true; front.pitch = 5 * DEG; run(front, 2); assert.deepEqual([front.parked, front.fallen], [false, true])
})

test('only backwards: tilted well forward it falls on its front, and with a rider or a driving motor falling back is a fall', () => {
  const ahead = new Wheel(SHELL); ahead.loose = true; ahead.pitch = 5 * DEG; run(ahead, 2)
  assert.deepEqual([ahead.fallen, ahead.parked, ahead.pitch], [true, false, Math.PI / 2])          // SHELL gives no ground: 90 degrees
  const ridden = new Wheel({ ...SHAPE, ground: Math.PI / 4 }); ridden.pitch = -5 * DEG; run(ridden, 3)
  assert.deepEqual([ridden.fallen, ridden.parked], [true, false])
})

test('a hand brings it upright from the stand at an even rate, the sensor shows the turning, and it is held there', () => {
  const wheel = new Wheel(SHELL); wheel.loose = true; run(wheel, 1.2); assert.equal(wheel.parked, true)
  wheel.raise(45 * DEG); run(wheel, 0.5)
  near(wheel.pitch, (22.5 - 64) * DEG, 1e-3, '22.5 degrees up after half a second'); assert.equal(wheel.parked, false)
  near(wheel.sensor().gyro[1], -45, 1e-6, 'turning forward at 45 degrees a second')
  run(wheel, 1); assert.deepEqual([wheel.pitch, wheel.rate, wheel.held, wheel.raising], [0, 0, true, 0])
  run(wheel, 1); assert.equal(wheel.pitch, 0, 'the hand keeps it')
})

test('a rider who steps off and on changes the weight that tilts, and nothing of where the wheel is', () => {
  const wheel = new Wheel(SHAPE); Object.assign(wheel, { position: 3, velocity: 1, pitch: 0.1 })
  wheel.carry(SHELL); assert.deepEqual([wheel.position, wheel.velocity, wheel.pitch], [3, 1, 0.1])
  // the balance of a push about the axle: weight x height, 2.5 kg m now
  near(wheel.arm, 2.5, 1e-12, 'arm'); near(wheel.along, 36.7807, 1e-5, 'what resists a push')
})

// ---- a rider who keeps their own balance (POISE): made-up behaviour, so these fix what it is meant to do ----

test('with their own balance, the rider\'s weight goes where it was asked for, whatever the pedals do', () => {
  const wheel = new Wheel(SHAPE); wheel.poise = POISE; wheel.pushing = true
  // the pedals held 5 degrees forward, then 10 back, by a torque that leaves the shell no push: only the lean is looked at
  for (const [pedals, asked] of [[5, 0], [-10, 0], [-5, 4]]) {
    wheel.asked = asked / 180 * Math.PI
    for (let i = 0; i < 2 / DT; i++) { Object.assign(wheel, { pitch: pedals / 180 * Math.PI, rate: 0, velocity: 5 }); wheel.step(DT, 0) }
    assert.ok(Math.abs(pedals / 180 * Math.PI + wheel.lean - wheel.asked) < 1e-3, `pedals ${pedals}: ${wheel.lean}`)
  }
})

test('pedals that tilt back further than the ankles bend take the weight back with them', () => {
  const wheel = new Wheel(SHAPE); wheel.poise = { ...POISE, reach: 12 / 180 * Math.PI }; wheel.asked = 5 / 180 * Math.PI
  for (let i = 0; i < 2 / DT; i++) { Object.assign(wheel, { pitch: -15 / 180 * Math.PI, rate: 0, velocity: 5 }); wheel.step(DT, 0) }
  assert.ok(Math.abs(wheel.lean - 12 / 180 * Math.PI) < 1e-3, `${wheel.lean}`)      // 15 back and 12 of ankle: the weight 3 degrees behind
})

test('a forward lean that is only kept gives way to pedals tilted back at speed; one that is pushed, or a slow ride, does not', () => {
  const weight = (pedals, velocity, pushing) => { const wheel = new Wheel(SHAPE); Object.assign(wheel, { poise: POISE, asked: 0.07, pushing })
    for (let i = 0; i < 2 / DT; i++) { Object.assign(wheel, { pitch: pedals, rate: 0, velocity }); wheel.step(DT, 0) } return pedals + wheel.lean }
  const near = (value, expected) => assert.ok(Math.abs(value - expected) < 1e-3, `${value}, expected ${expected}`)
  near(weight(-POISE.heed / 2, 7, false), 0.035); near(weight(-POISE.heed, 7, false), 0); near(weight(0.03, 7, false), 0.07)
  near(weight(-POISE.heed, 7, true), 0.07); near(weight(-POISE.heed, 2, false), 0.07)
})

test('asked to stop, the rider leans back against the roll at any speed, no further than `brake`, and not once it stands', () => {
  const settled = velocity => { const wheel = new Wheel(SHAPE); wheel.poise = POISE; wheel.stopping = true
    for (let i = 0; i < 2 / DT; i++) { Object.assign(wheel, { pitch: 0, rate: 0, velocity }); wheel.step(DT, 0) } return wheel.lean }
  for (const way of [1, -1]) assert.ok(Math.abs(settled(6 * way) + way * POISE.brake) < 1e-4)
  assert.ok(settled(0.3) < 0 && settled(0.3) > -POISE.brake); assert.equal(settled(0), 0)
})

test('upright at walking pace the rider leans against the roll, and not at speed or when a lean is asked for', () => {
  const settled = (velocity, asked) => { const wheel = new Wheel(SHAPE); wheel.poise = POISE; wheel.asked = asked
    for (let i = 0; i < 2 / DT; i++) { Object.assign(wheel, { pitch: 0, rate: 0, velocity }); wheel.step(DT, 0) } return wheel.lean - asked }
  assert.ok(settled(0.7, 0) < -0.01 && settled(-0.7, 0) > 0.01)
  for (const [velocity, asked] of [[3, 0], [0.7, 0.05], [0, 0]]) assert.ok(Math.abs(settled(velocity, asked)) < 1e-4, `${velocity}, ${asked}`)
})
