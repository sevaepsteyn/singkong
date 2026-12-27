// Riders of a given weight and height: what they make of the wheel's values, against figures worked out by hand, and one
// ride of each on one controller program. Run: node --test sim/engine/test/rider.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ridden, RIDERS, BODY } from '../rider.js'
import { RIDDEN } from '../wheel.js'
import { SPRUNG, Suspension } from '../suspension.js'
import { S16 } from '../motor.js'
import { files, each } from './versions.js'

const near = (a, b, by) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)

test('the two riders: 6 ft 1 in and 195 lb in metres and kilograms, and the mean woman of 20 to 29 in the CDC tables', () => {
  assert.deepEqual(RIDERS.map(r => [r.mass, r.height]), [[88.5, 1.854], [74.9, 1.626]])
  near(RIDERS[0].height, (6 * 12 + 1) * 0.0254, 0.0005); near(RIDERS[0].mass, 195 * 0.45359237, 0.05)
  assert.match(RIDERS[0].name, /6 ft 1 in/); assert.match(RIDERS[1].name, /woman/)
})

test('the test rides\' values are not touched: RIDDEN and SPRUNG are what they were', () => {
  assert.deepEqual(RIDDEN, { radius: S16.radius, wheelMass: 8, wheelInertia: 0.2, bodyMass: 102, height: 0.75, bodyInertia: 12, drag: 0.4, rolling: 0.01, ground: Math.PI / 4 })
  assert.deepEqual(SPRUNG, { mass: 102, travel: 0.08, stiffness: 25000, preload: 400, compression: 800, rebound: 1600 })
})

test('an 80 kg rider of 1.75 m on the 22 kg shell: 102 kg, its centre 0.7510 m above the axle, the drag of RIDDEN', () => {
  // the rider's centre: -0.05 + 0.56 x 1.75 = 0.93 m. Together: (22 x 0.1 + 80 x 0.93) / 102 = 76.6 / 102 = 0.75098 m
  // inertia: 0.6 + 22 x 0.65098^2 + 80 x 0.4375^2 + 80 x 0.17902^2 = 0.6 + 9.3231 + 15.3125 + 2.5639 = 27.7995 kg m^2
  const { wheel, carried } = ridden({ mass: 80, height: 1.75 })
  assert.equal(wheel.bodyMass, 102); assert.equal(carried, 102); near(wheel.height, 0.75098, 1e-5); near(wheel.bodyInertia, 27.7995, 1e-3); near(wheel.drag, 0.4, 1e-12)
  for (const name of ['radius', 'wheelMass', 'wheelInertia', 'rolling', 'ground']) assert.equal(wheel[name], RIDDEN[name], name)
})

test('the man of 6 ft 1 in: 110.5 kg, centre 0.8114 m up; the average woman: 96.9 kg, centre 0.6879 m up, less drag', () => {
  // the man: rider's centre -0.05 + 0.56 x 1.854 = 0.98824; (2.2 + 88.5 x 0.98824) / 110.5 = 89.65924 / 110.5 = 0.81140
  //   inertia 0.6 + 22 x 0.71140^2 + 88.5 x 0.4635^2 + 88.5 x 0.17684^2 = 0.6 + 11.1339 + 19.0127 + 2.7678 = 33.5144
  //   drag 0.4 x sqrt(88.5 x 1.854 / 140) = 0.4 x sqrt(1.17199) = 0.43303
  // the woman: -0.05 + 0.56 x 1.626 = 0.86056; (2.2 + 74.9 x 0.86056) / 96.9 = 66.65594 / 96.9 = 0.68788
  //   inertia 0.6 + 22 x 0.58788^2 + 74.9 x 0.4065^2 + 74.9 x 0.17268^2 = 0.6 + 7.6034 + 12.3767 + 2.2333 = 22.8134
  //   drag 0.4 x sqrt(74.9 x 1.626 / 140) = 0.4 x sqrt(0.86991) = 0.37308
  const [man, woman] = RIDERS.map(r => ridden(r))
  assert.equal(man.wheel.bodyMass, 110.5); assert.equal(man.carried, 110.5); near(man.wheel.height, 0.81140, 1e-5)
  near(man.wheel.bodyInertia, 33.5144, 2e-3); near(man.wheel.drag, 0.43303, 1e-5)
  near(woman.wheel.bodyMass, 96.9, 1e-9); near(woman.carried, 96.9, 1e-9); near(woman.wheel.height, 0.68788, 1e-5)
  near(woman.wheel.bodyInertia, 22.8134, 2e-3); near(woman.wheel.drag, 0.37308, 1e-5)
})

test('a heavier rider sinks the suspension further: 110.5 kg sits (110.5 x 9.81 - 400) / 25000 = 27.36 mm in, 96.9 kg 22.02 mm', () => {
  const sag = rider => new Suspension({ ...SPRUNG, mass: ridden(rider).carried }).sag
  near(sag(RIDERS[0]), 0.027360, 1e-6); near(sag(RIDERS[1]), 0.022024, 1e-6)
})

test('another shell changes the result, and the one given is not changed', () => {
  const before = JSON.stringify(BODY), light = ridden(RIDERS[0], { ...BODY, shell: 10 })
  assert.equal(light.wheel.bodyMass, 98.5); assert.ok(light.wheel.height > ridden(RIDERS[0]).wheel.height); assert.equal(JSON.stringify(BODY), before)
})

test('KingSong\'s program (the last file by name) carries each of the two riders: upright when let go, forward on a lean, slower on a lean back', { skip: !files.length && 'needs a controller file' }, async () => {
  const [plain] = await each(new URL('./jobs.js', import.meta.url), 'ridden', null, files.slice(-1))
  for (const rider of RIDERS) {
    const [r] = await each(new URL('./jobs.js', import.meta.url), 'ridden', ridden(rider).wheel, files.slice(-1))
    console.log(`${rider.name}: standing ${r.standing.pitch.toFixed(2)} deg; 2 deg forward for 3 s: ${r.forward.kmh.toFixed(2)} km/h, ${r.forward.torque.toFixed(1)} N m, ${r.forward.amps.toFixed(1)} A; 3 deg back for 3 s: ${r.slowed.kmh.toFixed(2)} km/h; worst tilt ${r.slowed.worst.toFixed(2)} deg`)
    const text = `${rider.name}: ${JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)}`
    assert.ok(Math.abs(r.forward.kmh - plain.forward.kmh) > 1e-6, 'the rider must change the ride')
    assert.ok(!r.standing.fallen && Math.abs(r.standing.pitch) < 0.5 && Math.abs(r.standing.metres) < 0.05, text)
    assert.ok(!r.forward.fallen && r.forward.kmh > 2 && r.forward.kmh < 15, text)
    assert.ok(!r.slowed.fallen && r.slowed.kmh < r.forward.kmh - 1.5 && r.slowed.worst < 6, text)
  }
})
