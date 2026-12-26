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

test('the two riders: the mean man of 20 to 29 in the CDC tables, and 6 ft 1 in and 195 lb in metres and kilograms', () => {
  assert.deepEqual(RIDERS.map(r => [r.mass, r.height]), [[85.5, 1.758], [88.5, 1.854]])
  near(RIDERS[1].height, (6 * 12 + 1) * 0.0254, 0.0005); near(RIDERS[1].mass, 195 * 0.45359237, 0.05)
  assert.equal(new Set(RIDERS.map(r => r.name)).size, 2)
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

test('the average man: 107.5 kg, centre 0.7637 m up; the taller, heavier man: 110.5 kg, centre 0.8114 m up, more drag', () => {
  // average: rider's centre -0.05 + 0.56 x 1.758 = 0.93448; (2.2 + 85.5 x 0.93448) / 107.5 = 82.09804 / 107.5 = 0.76370
  //   inertia 0.6 + 22 x 0.66370^2 + 85.5 x 0.4395^2 + 85.5 x 0.17078^2 = 0.6 + 9.6910 + 16.5152 + 2.4936 = 29.2998
  //   drag 0.4 x sqrt(85.5 x 1.758 / 140) = 0.4 x sqrt(1.07364) = 0.41447
  // taller: 0.98824; (2.2 + 88.5 x 0.98824) / 110.5 = 89.65924 / 110.5 = 0.81140
  //   inertia 0.6 + 22 x 0.71140^2 + 88.5 x 0.4635^2 + 88.5 x 0.17684^2 = 0.6 + 11.1339 + 19.0127 + 2.7678 = 33.5144
  //   drag 0.4 x sqrt(88.5 x 1.854 / 140) = 0.4 x sqrt(1.17199) = 0.43303
  const [average, taller] = RIDERS.map(r => ridden(r))
  assert.equal(average.wheel.bodyMass, 107.5); assert.equal(average.carried, 107.5); near(average.wheel.height, 0.76370, 1e-5)
  near(average.wheel.bodyInertia, 29.2998, 2e-3); near(average.wheel.drag, 0.41447, 1e-5)
  assert.equal(taller.wheel.bodyMass, 110.5); assert.equal(taller.carried, 110.5); near(taller.wheel.height, 0.81140, 1e-5)
  near(taller.wheel.bodyInertia, 33.5144, 2e-3); near(taller.wheel.drag, 0.43303, 1e-5)
})

test('a heavier rider sinks the suspension further: 107.5 kg sits (107.5 x 9.81 - 400) / 25000 = 26.18 mm in', () => {
  const s = new Suspension({ ...SPRUNG, mass: ridden(RIDERS[0]).carried }); near(s.sag, 0.026183, 1e-6)
  assert.ok(new Suspension({ ...SPRUNG, mass: ridden(RIDERS[1]).carried }).sag > s.sag)
})

test('another shell changes the result, and the one given is not changed', () => {
  const before = JSON.stringify(BODY), light = ridden(RIDERS[0], { ...BODY, shell: 10 })
  assert.equal(light.wheel.bodyMass, 95.5); assert.ok(light.wheel.height > ridden(RIDERS[0]).wheel.height); assert.equal(JSON.stringify(BODY), before)
})

test('KingSong\'s program (the last file by name) carries each of the two riders: upright when let go, forward on a lean, slower on a lean back', { skip: !files.length && 'needs a controller file' }, async () => {
  const [plain] = await each(new URL('./jobs.js', import.meta.url), 'ridden', null, files.slice(-1))
  for (const rider of RIDERS) {
    const [r] = await each(new URL('./jobs.js', import.meta.url), 'ridden', ridden(rider).wheel, files.slice(-1))
    const text = `${rider.name}: ${JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)}`
    assert.ok(Math.abs(r.forward.kmh - plain.forward.kmh) > 1e-6, 'the rider must change the ride')
    assert.ok(!r.standing.fallen && Math.abs(r.standing.pitch) < 0.5 && Math.abs(r.standing.metres) < 0.05, text)
    assert.ok(!r.forward.fallen && r.forward.kmh > 2 && r.forward.kmh < 15, text)
    assert.ok(!r.slowed.fallen && r.slowed.kmh < r.forward.kmh - 1.5 && r.slowed.worst < 6, text)
  }
})
