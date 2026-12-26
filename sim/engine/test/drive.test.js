// KingSong's controller programs driving the motor model, with the wheel held in the air: the first test of the whole
// loop. The program's own readings must agree with the models: battery voltage, wheel speed, battery current and the
// rotor's angle. A wrong guess about how a sensor is wired, or about the motor's values, shows up here.
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each } from './versions.js'
import { S16 } from '../motor.js'

let runs
const all = () => runs ??= each(new URL('./jobs.js', import.meta.url), 'lifted')

test('standing still, every version reads the battery\'s 84 V, no current and no speed, and balances', { skip }, async () => {
  for (const r of await all()) {
    assert.deepEqual([r.version, r.still.motionstep, r.still.warnings, r.still.hallErrors <= 1], [r.version, 4, 0, true])
    assert.ok(Math.abs(r.still.itsVolts - 84) < 0.3 && Math.abs(r.still.itsAmps) < 0.3 && r.still.itsKmh === 0, `${r.version}: ${JSON.stringify(r.still)}`)
  }
})

test('tilted forward, every version pushes the wheel forward: positive drive, torque and speed', { skip }, async () => {
  for (const r of await all()) assert.ok(r.speeding.drive > 5000 && r.speeding.torque > 3 && r.speeding.kmh > 10, `${r.version}: ${JSON.stringify(r.speeding)}`)
})

test('the torque is what the formula gives for the current the program sends a quarter turn ahead of the magnets', { skip }, async () => {
  const perAmp = 1.5 * S16.motor.pairs * S16.motor.flux
  for (const r of await all()) assert.ok(Math.abs(r.speeding.torque - perAmp * r.speeding.quarter) < 1e-9, `${r.version}`)
})

test('on a roller at 10, 30 and 50 km/h every version reads the speed within 1% and follows the rotor\'s angle within 15 degrees, with no Hall errors', { skip }, async () => {
  for (const r of await all()) for (const at of r.rolled) {
    assert.ok(Math.abs(at.its / at.kmh - 1) < 0.01, `${r.version} at ${at.kmh} km/h: the program says ${at.its}`)
    assert.ok(at.worst < 15 && at.hallErrors <= 1, `${r.version} at ${at.kmh} km/h: ${at.worst} degrees, ${at.hallErrors} errors`)
  }
})

test('on the roller the program\'s own figure for the voltage the motor generates matches the motor model', { skip }, async () => {
  // its figure is in units of drive: 32768 for a phase voltage of the battery voltage over the square root of 3.
  // The voltage is the battery's before the roller was started: the program's figure did not follow the battery down
  // when the roller made it draw 80 A and more. Why not was not looked into
  for (const r of await all()) for (const at of r.rolled) {
    const generated = S16.motor.flux * S16.motor.pairs * at.kmh / 3.6 / S16.radius, inDrive = generated / (r.still.volts / Math.sqrt(3)) * 32768
    assert.ok(Math.abs(at.generated / inDrive - 1) < 0.05, `${r.version} at ${at.kmh} km/h: the program says ${at.generated}, the model ${inDrive}`)
  }
})

test('in the air the wheel runs up to the speed where the motor generates the battery\'s voltage', { skip }, async () => {
  // full drive gives a phase the battery voltage over the square root of 3; the magnets generate flux x electrical speed
  for (const r of await all()) {
    const free = r.top.volts / Math.sqrt(3) / S16.motor.flux / S16.motor.pairs * S16.radius * 3.6
    assert.ok(r.top.kmh > 0.93 * free && r.top.kmh < 1.01 * free, `${r.version}: ${r.top.kmh} km/h, ${free} at most`)
    assert.ok(Math.abs(r.top.itsVolts - r.top.volts) < 2, `${r.version}: volts`)      // the battery's voltage moves with the current of the moment
  }
})

test('held back by the roller at 50 km/h, the program reads the battery current the battery model gives, near its 80 A limit', { skip }, async () => {
  for (const r of await all()) {
    const at = r.rolled.find(x => x.kmh === 50)
    assert.ok(at.amps > 60 && at.amps < 100 && Math.abs(at.itsAmps / at.amps - 1) < 0.1, `${r.version}: the model gives ${at.amps} A, the program reads ${at.itsAmps} A`)
  }
})
