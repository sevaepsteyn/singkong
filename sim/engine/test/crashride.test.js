// KingSong's program through a crash (crash-jobs.js): it is told the truth by its motion sensor and its Hall sensors, and does what it does.
// Needs a controller file; takes about 10 s for each version. Run: node --test sim/engine/test/crashride.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { crashed } from './crash-jobs.js'
import { chosen, skip } from './versions.js'

for (const file of skip ? [null] : chosen) for (const [name, how] of [['forwards from a lean too far for the motor', { kmh: 20, lean: 0.5 }], ['backwards', { kmh: 50, lean: -0.7 }], ['sideways at 15 km/h', { kmh: 15, tip: 1.5 }], ['when its rider is thrown off at 16 km/h', { kmh: 16, off: true }]]) {
  test(`${file ?? 'a controller'}: a wheel that goes over ${name}`, { skip, timeout: 120_000 }, t => {
    const r = crashed(file, how), { lines } = r, last = lines.at(-1), cut = lines.find(l => !l.driven)
    t.diagnostic(`${r.story} The program cut the motor ${cut?.time.toFixed(2)} s after it went over, at pitch ${cut?.pitch.toFixed(0)}, roll ${cut?.roll.toFixed(0)}; it took them for ${cut?.itsPitch.toFixed(0)} and ${cut?.itsRoll.toFixed(0)}`)
    assert.ok(r.fallen && last.lying && last.kmh === 0)
    // the program balanced until then, and let go of the motor by itself; it does not start again on its side
    assert.ok(lines[0].driven && lines[0].state === 4); assert.ok(cut && !last.driven && last.state !== 4)
    // the owner's word (2026-12-27): with nobody on it a wheel goes a bit, not far, also while the program still drives the motor
    assert.ok(r.slid < 0.25 * lines[0].kmh, `${r.slid} m from ${lines[0].kmh} km/h`)
    // lying still, it knows how it lies: its angle to the side comes from the sensor's side axis, its angle ahead from the forward axis, which is level
    assert.ok(Math.abs(Math.abs(last.itsRoll) - Math.abs(last.roll)) < 4 && Math.sign(last.itsRoll) === Math.sign(last.roll), `${last.itsRoll} for ${last.roll}`)
    // and it counts what the tyre turns, from the Hall sensors, once it no longer jumps about
    assert.ok(Math.abs(last.its - last.spin) < 2, `${last.its} for ${last.spin} km/h`)
  })
}
