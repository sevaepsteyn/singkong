// Stage 6: KingSong's controller programs carrying a rider, forwards and backwards only. The whole loop runs: the motion
// sensor shows the tilt, the program drives the motor, the motor pushes the wheel, and the wheel moves under the rider.
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each } from './versions.js'

let runs
const all = () => runs ??= each(new URL('./jobs.js', import.meta.url), 'ridden')
const text = r => JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)

test('let go while standing still, every version keeps the rider upright and in place', { skip }, async () => {
  for (const r of await all()) {
    assert.deepEqual([r.version, r.standing.motionstep, r.standing.warnings, r.standing.fallen], [r.version, 4, 0, false])
    assert.ok(Math.abs(r.standing.pitch) < 0.5 && Math.abs(r.standing.metres) < 0.05 && Math.abs(r.standing.kmh) < 0.2, text(r.standing))
  }
})

test('when the rider leans 2 degrees forward, every version rides forward and stays under the rider', { skip }, async () => {
  for (const r of await all()) {
    assert.ok(!r.forward.fallen && r.forward.kmh > 2 && r.forward.kmh < 15 && r.forward.metres > 0.8, text(r.forward))
    assert.ok(r.forward.torque > 5 && r.forward.amps > 0, text(r.forward))
  }
})

test('when the rider then leans 3 degrees back, every version slows down', { skip }, async () => {
  for (const r of await all()) {
    assert.ok(!r.slowed.fallen && r.slowed.kmh < r.forward.kmh - 1.5 && r.slowed.torque < 0, `${text(r.forward)} then ${text(r.slowed)}`)
    assert.deepEqual([r.version, r.slowed.motionstep, r.slowed.warnings], [r.version, 4, 0])
  }
})

test('through all of it the wheel never tilts more than 6 degrees, and the program knows its tilt and speed', { skip }, async () => {
  for (const r of await all()) {
    assert.ok(r.slowed.worst < 6, `${r.version}: ${r.slowed.worst} degrees`)
    assert.ok(Math.abs(r.standing.itsPitch - r.standing.pitch) < 0.1, `${r.version}: pitch ${text(r.standing)}`)
    for (const at of [r.standing, r.forward, r.slowed]) {
      // while the speed changes the program's own pitch is off: speeding up looks to its sensor like leaning back
      assert.ok(Math.abs(at.itsPitch - at.pitch) < 1.5, `${r.version}: pitch ${text(at)}`)
      assert.ok(Math.abs(at.itsKmh - at.kmh) < 1, `${r.version}: speed ${text(at)}`)
    }
  }
})
