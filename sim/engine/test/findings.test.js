// Stage 7: findings from docs/controller/ shown on a ride or on a bench, with KingSong's program running the whole wheel.
// Each test is one finding and must hold in all 20 versions. The findings were first read in the code or run one function
// at a time (tools/); here the program runs from power-on and nothing inside it is touched.
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each, runs } from './versions.js'

const JOBS = new URL('./jobs.js', import.meta.url)
let rides, benches
const ride = () => rides ??= each(JOBS, 'tiltback')
const bench = () => benches ??= each(JOBS, 'bench')
const text = r => JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)

test('after the factory step the speed limit is 20 km/h', { skip }, async () => {
  for (const r of await ride()) assert.equal(r.limit, 20, `${r.version}`)
})

test('speed tilt-back starts 4 km/h above the limit: the pedals do not move back before about 24 km/h, and do by 29', { skip }, async () => {
  for (const r of await ride()) {
    assert.ok(r.peakAt >= 22.5, `${r.version}: the pedals began to move back at ${r.peakAt} km/h`)
    // seen from outside, where the pedals also move a little with the ride: allow 1 km/h
    assert.ok(r.first >= 23 && r.first <= 29, `${r.version}: a degree back at ${r.first} km/h`)
    // the angle and the speed are read a moment apart, so a first trace of tilt can show just under 24
    if (r.own) assert.ok(r.tiltBelow < 0.1, `${r.version}: the program's own tilt-back angle below 24 km/h is ${r.tiltBelow}`)
  }
})

test('the tilt-back grows to more than 10 degrees, and above 30 km/h by no more than about 1.5 degrees a second', { skip }, async () => {
  for (const r of await ride()) {
    assert.ok(r.lowest < r.peak - 10, `${r.version}: ${text(r)}`)
    if (r.own) assert.ok(r.fastest > 1.4 && r.fastest < 1.65, `${r.version}: ${r.fastest} degrees a second`)
  }
  assert.deepEqual((await ride()).filter(r => r.own).map(r => r.version), [254, 255].filter(v => runs(v)))       // the versions that name the angle, of those that ran
})

test('a rider who keeps leaning 6 degrees is carried well past the limit before the tilt-back wins, and is not dropped', { skip }, async () => {
  for (const r of await ride()) {
    assert.ok(!r.fallen && r.motionstep === 4 && r.warnings === 0, `${r.version}: ${text(r)}`)
    assert.ok(r.top > 30 && r.top < 37 && r.kmh < r.top - 3, `${r.version}: ${text(r)}`)
  }
})

test('switched on while tilted 15 degrees the wheel waits, and starts balancing once it is within 10 degrees', { skip }, async () => {
  for (const r of await bench()) {
    assert.deepEqual([r.version, r.tilted, r.level], [r.version, { motionstep: 2, driven: false }, { motionstep: 4, driven: true }])
    assert.ok(r.startedAt === 10 || r.startedAt === 9.5, `${r.version}: started at ${r.startedAt} degrees`)
  }
})

test('tipped forward while riding, the motor is cut at 48 degrees', { skip }, async () => {
  for (const r of await bench()) {
    assert.ok(r.cutAt > 47.5 && r.cutAt < 48.7, `${r.version}: cut at ${r.cutAt} degrees`)
    assert.deepEqual([r.version, r.tipped.driven], [r.version, false])
  }
})

test('a battery above 95 V forces a tilt-back; 94 V does not', { skip }, async () => {
  for (const r of await bench()) assert.deepEqual([r.version, r.at94.motionstep, r.at96.motionstep], [r.version, 4, 7])
})
