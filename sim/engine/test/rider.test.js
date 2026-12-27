// Riders of a given weight and height: what they make of the wheel's values, against figures worked out by hand, and one
// ride of each on one controller program. Run: node --test sim/engine/test/rider.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ridden, RIDERS, BODY } from '../rider.js'
import { RIDDEN } from '../wheel.js'
import { SPRUNG, Suspension } from '../suspension.js'
import { S16 } from '../motor.js'
import { files, each } from './versions.js'

// The four corners of what the page lets somebody enter: 1.2 to 2.3 m and 30 to 180 kg (web/custom.js)
const CORNERS = [[1.2, 30], [1.2, 180], [2.3, 30], [2.3, 180]].map(([height, mass]) => ({ name: `${height} m, ${mass} kg`, height, mass }))
const near = (a, b, by) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)

// The owner's choice of riders, by name, so that a test does not depend on their order
const [WOMAN, MAN, CUSTOM, NOBODY] = ['Average female', 'Average male', 'Custom', 'No rider'].map(name => RIDERS.find(r => r.name === name))
const TALL = { name: '6 ft 1 in, 195 lb', build: 'male', mass: 88.5, height: 1.854 }          // 73 in x 0.0254, 195 lb x 0.4536: a rider somebody may enter

test('the riders, in the order the owner gave, the average female first; the averages are the means of 20 to 29 in the CDC tables', () => {
  assert.deepEqual(RIDERS.map(r => r.name), ['Average female', 'Average male', 'Custom', 'No rider'])
  assert.deepEqual([WOMAN.mass, WOMAN.height, WOMAN.build], [74.9, 1.626, 'female']); assert.deepEqual([MAN.mass, MAN.height, MAN.build], [85.5, 1.758, 'male'])
  assert.equal(NOBODY.mass, 0)
  // the custom rider starts as the default one, until somebody enters another
  assert.deepEqual({ ...CUSTOM, name: '', custom: undefined }, { ...WOMAN, name: '', custom: undefined }); assert.ok(CUSTOM.custom)
  assert.deepEqual(RIDERS.filter(r => r.custom), [CUSTOM])
})

test('the wheel alone weighs 33 kg: 8 kg that turn and a 25 kg shell', () => {
  assert.equal(BODY.wheelMass + BODY.shell, 33); assert.equal(BODY.wheelMass, 8); assert.equal(BODY.radius, S16.radius)
})

test('the test rides keep their own rider for now: RIDDEN and SPRUNG are what they were', () => {
  // the default rider's values in their place make the versions up to 2.53 swing at speed: held back until the owner decides
  assert.deepEqual(RIDDEN, { radius: S16.radius, wheelMass: 8, wheelInertia: 0.2, bodyMass: 102, height: 0.75, bodyInertia: 12, drag: 0.4, rolling: 0.01, ground: Math.PI / 4 })
  assert.deepEqual(SPRUNG, { mass: 102, travel: 0.08, stiffness: 25000, preload: 400, compression: 800, rebound: 1600 })
})

test('an 80 kg rider of 1.75 m on the 25 kg shell: 105 kg, its centre 0.7324 m above the axle, a drag of 0.4', () => {
  // the rider's centre: -0.05 + 0.56 x 1.75 = 0.93 m. Together: (25 x 0.1 + 80 x 0.93) / 105 = 76.9 / 105 = 0.73238 m
  // inertia: 0.6 + 25 x 0.63238^2 + 80 x 0.4375^2 + 80 x 0.19762^2 = 0.6 + 9.9976 + 15.3125 + 3.1243 = 29.0344 kg m^2
  const { wheel, carried } = ridden({ mass: 80, height: 1.75 })
  assert.equal(wheel.bodyMass, 105); assert.equal(carried, 105); near(wheel.height, 0.73238, 1e-5); near(wheel.bodyInertia, 29.0344, 1e-3); near(wheel.drag, 0.4, 1e-12)
  for (const name of ['radius', 'wheelMass', 'wheelInertia', 'rolling', 'ground']) assert.equal(wheel[name], BODY[name], name)
})

test('a man of 6 ft 1 in: 113.5 kg, centre 0.7926 m up; the average woman: 99.9 kg, centre 0.6702 m up, less drag', () => {
  // the man: rider's centre -0.05 + 0.56 x 1.854 = 0.98824; (2.5 + 88.5 x 0.98824) / 113.5 = 89.95924 / 113.5 = 0.79259
  //   inertia 0.6 + 25 x 0.69259^2 + 88.5 x 0.4635^2 + 88.5 x 0.19565^2 = 0.6 + 11.9921 + 19.0127 + 3.3876 = 34.9924
  //   drag 0.4 x sqrt(88.5 x 1.854 / 140) = 0.4 x sqrt(1.17199) = 0.43303
  // the woman: -0.05 + 0.56 x 1.626 = 0.86056; (2.5 + 74.9 x 0.86056) / 99.9 = 66.95594 / 99.9 = 0.67023
  //   inertia 0.6 + 25 x 0.57023^2 + 74.9 x 0.4065^2 + 74.9 x 0.19033^2 = 0.6 + 8.1290 + 12.3766 + 2.7133 = 23.8190
  //   drag 0.4 x sqrt(74.9 x 1.626 / 140) = 0.4 x sqrt(0.86991) = 0.37308
  const [man, woman] = [TALL, WOMAN].map(r => ridden(r))
  assert.equal(man.wheel.bodyMass, 113.5); assert.equal(man.carried, 113.5); near(man.wheel.height, 0.79259, 1e-5)
  near(man.wheel.bodyInertia, 34.9924, 2e-3); near(man.wheel.drag, 0.43303, 1e-5)
  near(woman.wheel.bodyMass, 99.9, 1e-9); near(woman.carried, 99.9, 1e-9); near(woman.wheel.height, 0.67023, 1e-5)
  near(woman.wheel.bodyInertia, 23.8190, 2e-3); near(woman.wheel.drag, 0.37308, 1e-5)
})

test('the average man of 20 to 29: 110.5 kg, centre 0.7457 m up, 30.59 kg m^2, drag 0.4145', () => {
  // the rider's centre -0.05 + 0.56 x 1.758 = 0.93448; (2.5 + 85.5 x 0.93448) / 110.5 = 82.39804 / 110.5 = 0.74568
  //   inertia 0.6 + 25 x 0.64568^2 + 85.5 x 0.4395^2 + 85.5 x 0.18880^2 = 0.6 + 10.4227 + 16.5152 + 3.0476 = 30.5855
  //   drag 0.4 x sqrt(85.5 x 1.758 / 140) = 0.4 x sqrt(1.07364) = 0.41447
  const { wheel, carried } = ridden(MAN)
  assert.equal(wheel.bodyMass, 110.5); assert.equal(carried, 110.5); near(wheel.height, 0.74568, 1e-5)
  near(wheel.bodyInertia, 30.5855, 2e-3); near(wheel.drag, 0.41447, 1e-5)
})

test('no rider: only the 25 kg shell tilts, about its own centre 0.1 m up, with its own 0.6 kg m^2 and its own small drag', () => {
  const { wheel, carried } = ridden(NOBODY)
  assert.equal(wheel.bodyMass, 25); assert.equal(carried, 25); assert.equal(wheel.height, 0.1); assert.equal(wheel.bodyInertia, 0.6)
  assert.equal(wheel.drag, BODY.shellDrag); assert.ok(BODY.shellDrag > 0 && BODY.shellDrag < 0.2)
  for (const name of ['radius', 'wheelMass', 'wheelInertia', 'rolling', 'ground']) assert.equal(wheel[name], BODY[name], name)
})

test('a heavier rider sinks the suspension further: 113.5 kg sits (113.5 x 9.81 - 400) / 25000 = 28.54 mm in, 99.9 kg 23.20 mm', () => {
  const sag = rider => new Suspension({ ...SPRUNG, mass: ridden(rider).carried }).sag
  near(sag(TALL), 0.028537, 1e-6); near(sag(WOMAN), 0.023201, 1e-6)
})

test('another shell changes the result, and the one given is not changed', () => {
  const before = JSON.stringify(BODY), light = ridden(TALL, { ...BODY, shell: 10 })
  assert.equal(light.wheel.bodyMass, 98.5); assert.ok(light.wheel.height > ridden(TALL).wheel.height); assert.equal(JSON.stringify(BODY), before)
})

test('at the ends of what may be entered the values stay in proportion: more weight or height never gives less inertia or drag', () => {
  const riders = CORNERS.map(r => ridden(r).wheel), [shortLight, shortHeavy, tallLight, tallHeavy] = riders
  // the short light one by hand: centre -0.05 + 0.56 x 1.2 = 0.622; (2.5 + 30 x 0.622) / 55 = 0.38473
  //   inertia 0.6 + 25 x 0.28473^2 + 30 x 0.3^2 + 30 x 0.23727^2 = 0.6 + 2.0268 + 2.7 + 1.6889 = 7.0157; drag 0.4 x sqrt(36 / 140) = 0.20284
  near(shortLight.height, 0.38473, 1e-5); near(shortLight.bodyInertia, 7.0157, 2e-3); near(shortLight.drag, 0.20284, 1e-5)
  // the tall heavy one: centre 1.238; (2.5 + 180 x 1.238) / 205 = 1.09922; 0.6 + 25 x 0.99922^2 + 180 x 0.575^2 + 180 x 0.13878^2 = 88.540; drag 0.4 x sqrt(414 / 140) = 0.68785
  near(tallHeavy.height, 1.09922, 1e-5); near(tallHeavy.bodyInertia, 88.540, 5e-3); near(tallHeavy.drag, 0.68785, 1e-5)
  for (const [less, more] of [[shortLight, shortHeavy], [shortLight, tallLight], [shortHeavy, tallHeavy], [tallLight, tallHeavy]])
    for (const name of ['bodyInertia', 'height', 'drag']) assert.ok(more[name] > less[name], name)
})

test('KingSong\'s program (the last file by name) carries each rider: upright when let go, forward on a lean, slower on a lean back', { skip: !files.length && 'needs a controller file' }, async () => {
  const [plain] = await each(new URL('./jobs.js', import.meta.url), 'ridden', null, files.slice(-1))
  for (const rider of [WOMAN, MAN, TALL, ...CORNERS]) {
    const [r] = await each(new URL('./jobs.js', import.meta.url), 'ridden', ridden(rider).wheel, files.slice(-1))
    console.log(`${rider.name}: standing ${r.standing.pitch.toFixed(2)} deg; 2 deg forward for 3 s: ${r.forward.kmh.toFixed(2)} km/h, ${r.forward.torque.toFixed(1)} N m, ${r.forward.amps.toFixed(1)} A; 3 deg back for 3 s: ${r.slowed.kmh.toFixed(2)} km/h; worst tilt ${r.slowed.worst.toFixed(2)} deg`)
    const text = `${rider.name}: ${JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)}`
    assert.ok(Math.abs(r.forward.kmh - plain.forward.kmh) > 1e-6, 'the rider must change the ride')
    assert.ok(!r.standing.fallen && Math.abs(r.standing.pitch) < 0.5 && Math.abs(r.standing.metres) < 0.05, text)
    assert.ok(!r.forward.fallen && r.forward.kmh > 2 && r.forward.kmh < 15, text)
    assert.ok(!r.slowed.fallen && r.slowed.kmh < r.forward.kmh - 1.5 && r.slowed.worst < 6, text)
  }
})

test('KingSong\'s program (the last file by name) balances the wheel with no rider: let go, it stays upright and in place, and holds a small push', { skip: !files.length && 'needs a controller file' }, async () => {
  const [r] = await each(new URL('./jobs.js', import.meta.url), 'ridden', ridden(NOBODY).wheel, files.slice(-1))
  const text = JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)
  console.log(`No rider: ${text}`)
  assert.ok(!r.standing.fallen && r.standing.motionstep === 4 && Math.abs(r.standing.pitch) < 0.5 && Math.abs(r.standing.metres) < 0.05, text)  // the job then puts the weight 2 degrees ahead and 3 degrees behind: a push, which the program holds
  assert.ok(!r.slowed.fallen && r.slowed.motionstep === 4 && r.slowed.worst < 1 && Math.abs(r.forward.kmh) < 1 && Math.abs(r.slowed.kmh) < 1, text)
})
