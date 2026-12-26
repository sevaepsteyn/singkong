// Stage 9 with KingSong's programs: a turn, a fall to the side, and the lean at which the motor is cut.
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each } from './versions.js'

const JOBS = new URL('./jobs.js', import.meta.url)
let rides, benches
const ride = () => rides ??= each(JOBS, 'turned')
const bench = () => benches ??= each(JOBS, 'tipped')
const text = r => JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)

test('leaning 15 degrees into a turn, every version keeps riding and the wheel turns as the banked-turn formula says', { skip }, async () => {
  for (const r of await ride()) {
    assert.deepEqual([r.version, r.turning.motionstep, r.turning.warnings, r.turning.driven, r.turning.fallen], [r.version, 4, 0, true, false])
    assert.ok(Math.abs(r.straight.heading) < 1e-9 && r.turning.heading > 60, `${r.version}: ${text(r.turning)}`)
    assert.ok(Math.abs(r.turning.heading - r.turning.expected) < 2, `${r.version}: turned ${r.turning.heading}, expected ${r.turning.expected}`)
    assert.ok(r.turning.place[1] > 3, `${r.version}: it went to the right`)
  }
})

test('in the turn the program knows its lean within 2 degrees, though the sensor feels no pull to the side', { skip }, async () => {
  // the program's sign is the other way round with the sensor mounted as the model takes it to be
  for (const r of await ride()) assert.ok(Math.abs(-r.turning.itsRoll - r.turning.roll) < 2, `${r.version}: ${text(r.turning)}`)
})

test('when the rider stops balancing at speed, the wheel falls to the side and the motor is cut near 50 degrees of lean', { skip }, async () => {
  for (const r of await ride()) {
    assert.ok(r.after.motionstep === 4 && r.after.driven && r.after.kmh > 10, `${r.version}: ${text(r.after)}`)
    assert.ok(r.cutAt > 48 && r.cutAt < 62, `${r.version}: cut at ${r.cutAt} degrees`)
    assert.deepEqual([r.version, r.lying.driven, r.lying.fallen], [r.version, false, true])
  }
})

test('leaned over on a roller, the motor is cut at 40 degrees at walking pace, to either side', { skip }, async () => {
  for (const r of await bench()) for (const at of [r.slowRight, r.slowLeft]) assert.ok(at.cutAt > 39.9 && at.cutAt < 41, `${r.version}: ${text(at)}`)
})

test('at 20 km/h the motor is cut at 50 degrees of lean', { skip }, async () => {
  for (const r of await bench()) assert.ok(r.fast.cutAt > 49.9 && r.fast.cutAt < 51, `${r.version}: ${text(r.fast)}`)
})
