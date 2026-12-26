// Stage 9: turning and falling sideways. The wheel-and-rider model gets a lean to the side, a heading and a place on the
// ground. Checked against formulas: a banked turn, a pendulum falling over, and what the motion sensor shows in each.
import test from 'node:test'
import assert from 'node:assert/strict'
import { Wheel } from '../wheel.js'

const SHAPE = { radius: 0.23, wheelMass: 8, wheelInertia: 0.2, bodyMass: 100, height: 0.8, bodyInertia: 12 }
const G = 9.81, DT = 1 / 16000, DEG = 180 / Math.PI
const near = (actual, expected, by, what) => assert.ok(Math.abs(actual - expected) <= by, `${what}: ${actual}, expected ${expected}`)
const run = (wheel, seconds, torque = 0) => { for (let i = 0; i < Math.round(seconds / DT); i++) wheel.step(DT, torque) }
// a wheel rolling steadily at a speed, leaning steadily to the side
const turning = (kmh, degrees) => { const w = new Wheel(SHAPE); w.velocity = kmh / 3.6; w.roll = w.tip = degrees / DEG; return w }

test('riding straight, the place on the ground is the distance ridden, straight ahead', () => {
  const wheel = new Wheel(SHAPE); wheel.velocity = 5; run(wheel, 2)
  near(wheel.place[0], 10, 1e-6, 'ahead'); assert.equal(wheel.place[1], 0); assert.equal(wheel.heading, 0); near(wheel.position, 10, 1e-6, 'distance')
})

test('the rider brings the lean to the side they ask for smoothly: 1 - (1 + wt) e^-wt of the way after t seconds', () => {
  const wheel = new Wheel(SHAPE); wheel.velocity = 5; wheel.tip = 0.2; run(wheel, 0.4)
  const w = wheel.quickness
  near(wheel.roll, 0.2 * (1 - (1 + w * 0.4) * Math.exp(-w * 0.4)), 1e-5, 'roll')
  run(wheel, 5); near(wheel.roll, 0.2, 1e-6, 'settled')
})

test('leaning to the right at speed, the wheel turns right at g tan(lean) / speed and rides a circle of radius speed^2 / (g tan(lean))', () => {
  const wheel = turning(36, 20), v = 10, rate = G * Math.tan(20 / DEG) / v * v * v / (v * v + wheel.slow ** 2)
  wheel.step(DT, 0); near(wheel.yawRate, rate, 1e-9, 'turning rate'); near(rate, G * Math.tan(20 / DEG) / v, 0.01, 'close to the plain formula at this speed')
  run(wheel, 2 * Math.PI / rate - DT)
  near(wheel.place[0], 0, 0.02, 'back at the start, ahead'); near(wheel.place[1], 0, 0.02, 'back at the start, sideways')
  near(wheel.heading, 2 * Math.PI, 1e-3, 'one full turn')
  const half = turning(36, 20); run(half, Math.PI / rate)
  near(half.place[1], 2 * v / rate, 0.02, 'half way round it is two radii to the right')
})

test('at walking pace and below the turn fades out, and standing still there is none', () => {
  const still = turning(0, 20); still.step(DT, 0); assert.equal(still.yawRate, 0)
  const slow = turning(3.6, 20); slow.step(DT, 0); assert.ok(slow.yawRate > 0 && slow.yawRate < G * Math.tan(20 / DEG) / 1)
})

test('when the rider stops balancing, the lean grows as cosh(t x sqrt(M g h / J)): everything falls over as one piece about the tyre\'s contact', () => {
  const wheel = new Wheel(SHAPE); wheel.balancing = false; wheel.roll = 1e-3
  const mass = SHAPE.bodyMass + SHAPE.wheelMass, high = (SHAPE.bodyMass * (SHAPE.height + SHAPE.radius) + SHAPE.wheelMass * SHAPE.radius) / mass
  const about = SHAPE.bodyInertia + SHAPE.bodyMass * (SHAPE.height + SHAPE.radius) ** 2 + SHAPE.wheelMass * SHAPE.radius ** 2 + SHAPE.wheelInertia / 2
  run(wheel, 0.5)
  near(wheel.roll, 1e-3 * Math.cosh(0.5 * Math.sqrt(mass * G * high / about)), 2e-6, 'roll')
})

test('it falls until it lies on its side, to either side, and then lies still', () => {
  for (const side of [1, -1]) {
    const wheel = new Wheel({ ...SHAPE, side: 1.4 }); wheel.balancing = false; wheel.roll = side * 0.05; wheel.velocity = 2
    for (let i = 0; i < 4 / DT; i++) { wheel.step(DT, 0); assert.ok(Math.abs(wheel.roll) <= 1.4, 'it does not go through the ground') }
    assert.equal(wheel.fallen, true); assert.equal(wheel.roll, side * 1.4); assert.equal(wheel.rollRate, 0); assert.equal(wheel.velocity, 0); assert.equal(wheel.yawRate, 0)
  }
})

test('standing still and leaning right, the sensor shows the lean on its y axis, negative, and less on z', () => {
  const wheel = new Wheel(SHAPE); wheel.held = true; wheel.roll = 0.3; wheel.step(DT, 0)
  const { accel, gyro } = wheel.sensor()
  near(accel[0], 0, 1e-12, 'x'); near(accel[1], -Math.sin(0.3), 1e-12, 'y'); near(accel[2], Math.cos(0.3), 1e-12, 'z'); assert.deepEqual(gyro, [0, 0, 0])
})

test('in a banked turn the rider is pressed into the pedals and feels no pull to the side: y is near 0 and z is above 1', () => {
  const wheel = turning(36, 20); wheel.step(DT, 0)
  const { accel, gyro } = wheel.sensor(), lean = 20 / DEG, pull = wheel.velocity * wheel.yawRate / G
  near(accel[1], -Math.sin(lean) + pull * Math.cos(lean), 1e-9, 'y'); assert.ok(Math.abs(accel[1]) < 0.01)
  near(accel[2], Math.cos(lean) + pull * Math.sin(lean), 1e-9, 'z'); near(accel[2], 1 / Math.cos(lean), 0.01, 'z is 1 / cos(lean)')
  // the turning shows on two axes: across the wheel, as if it pitched back, and about the upright axis
  near(gyro[1], wheel.yawRate * Math.sin(lean) * DEG, 1e-9, 'gyro y'); near(gyro[2], -wheel.yawRate * Math.cos(lean) * DEG, 1e-9, 'gyro z'); near(gyro[0], 0, 1e-9, 'gyro x')
})

test('while the lean changes, the sensor\'s x gyro shows it, negative for a lean to the right', () => {
  const wheel = new Wheel(SHAPE); wheel.balancing = false; wheel.roll = 0.2; run(wheel, 0.2)
  near(wheel.sensor().gyro[0], -wheel.rollRate * DEG, 1e-9, 'gyro x'); assert.ok(wheel.rollRate > 0)
})

test('forwards and backwards nothing has changed: pitch and speed show as before when there is no lean', () => {
  const wheel = new Wheel(SHAPE); wheel.pitch = 0.1; wheel.rate = 0.5; wheel.step(DT, 20)
  const { accel, gyro } = wheel.sensor(), a = wheel.acceleration, p = wheel.pitch
  near(accel[0], Math.sin(p) - a * Math.cos(p) / G, 1e-12, 'x'); near(accel[2], Math.cos(p) + a * Math.sin(p) / G, 1e-12, 'z'); near(gyro[1], -wheel.rate * DEG, 1e-12, 'gyro y')
})
