// Charging: what KingSong's controller programs do when a charger is in the port, on the whole simulated board with our
// charger model, our battery model, a display and two packs that report the battery model's state.
// The expected times and limits are those read in 2.55's charging code at 08015c60 and 08015a4c (docs/controller/reference.md,
// "Charging"): 50 passes a second; a charger counts as in or out after about 0.8 s; more than 12 A for 50 passes or more
// than 86.00 V for 20 passes is error 23; the charge limit is error 24. The currents and charge are worked out by hand.
// Needs the decrypted controller files. Run: node --test sim/engine/test/charging.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each, files, version } from './versions.js'

const JOBS = new URL('./charging-jobs.js', import.meta.url)
const within = (value, low, high, what) => assert.ok(value !== null && value >= low && value <= high, `${what}: ${value} is not between ${low} and ${high}`)
const some = files.filter(f => [237, 249, 252, 255].includes(version(f)))      // a version of each kind, for the cases that change nothing
// When pin C1 last went high, and whether it is high at the end: the program holds it high to stop the charger's current
const stop = r => r.blocked.at(-1)[1] === 1 ? r.blocked.at(-1)[0] : null
const START = 2.17                                         // when every version first lets the charger's current through, with the charger alone

test('a charger alone wakes the board: the program holds the power, tells the display "charging", lets 5 A through and leaves the motor off', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { unplug: 5, seconds: 9 })) {
    const v = r.version
    assert.equal(r.stopped, null, v)
    within(r.held, 1, 2, `${v} holds its power`)
    assert.deepEqual(r.tells.map(t => t[1]), [true, false], v); within(r.tells[0][0], 0, 1, `${v} tells the display`)
    // pin C1: low when set up, high for about 0.8 s while the program measures its current sensor at rest, then low
    assert.deepEqual(r.blocked.map(b => b[1]), [0, 1, 0], v); within(r.blocked[2][0] - r.blocked[1][0], 0.7, 0.9, `${v} measures the zero`)
    assert.equal(r.blocked[2][0], START, v)
    assert.equal(r.most, 5, v); assert.deepEqual(r.errors, [], v)
    assert.equal(r.shown.screen, 0, v)                        // the display is not asked for the riding screen
    // unplugged at 5 s: the display is told after about 0.8 s, voice message 8, and the program lets go of the power about a second later
    within(r.tells[1][0] - 5, 0.7, 1.0, `${v} tells the display the charger is out`)
    within(r.released - 5, 1.5, 2.0, `${v} lets go of its power`)
    assert.deepEqual([r.voices, r.powered, r.drives], [[8], false, false], v)
    // 5 A for the time it flowed, into 20 Ah, from half full
    assert.ok(Math.abs(r.charge - (0.5 + 5 * r.flowed / 3600 / 20)) < 2e-6, `${v}: charge ${r.charge} after ${r.flowed} s`)
  }
})

test('plugged in while a rider stands on the wheel: the wheel goes on balancing, the display is told, and the current flows', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { on: true, plug: 5, unplug: 8, seconds: 11 })) {
    const v = r.version
    // for the first second after any power-on the display is told "charging", charger or not
    assert.deepEqual(r.tells.map(t => t[1]), [true, false, true, false], v); within(r.tells[1][0], 1, 1.5, `${v} at start`)
    within(r.tells[2][0] - 5, 0.7, 1.0, `${v} tells the display`); within(r.tells[3][0] - 8, 0.7, 1.0, `${v} tells the display it is out`)
    assert.deepEqual(r.voices, [1, 6, 8], v)                  // 6: charger connected, 8: disconnected
    assert.deepEqual([r.powered, r.drives, r.fallen, r.errors], [true, true, false, []], v)
    within(r.flowed, 2.9, 3.1, `${v}: seconds of charging`); assert.equal(r.most, 5, v)
    assert.equal(r.shown.screen, 3, v)
  }
})

test('more than 12 A for a second is error 23 and the program stops the current; 11.5 A is let through', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { amps: 13 })) {
    within(r.blocked[3][0] - START, 1.0, 1.1, `${r.version} stops the current`)
    assert.deepEqual([r.errors, r.voices, r.amps], [[23], [10], 0], r.version)
  }
  for (const r of await each(JOBS, 'charged', { amps: 11.5 })) assert.deepEqual([r.errors, stop(r), r.most], [[], null, 11.5], r.version)
})

test('a battery above 86.0 V is error 23 after 0.4 s, before any current has flowed', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { level: 1, full: 4.32, seconds: 6 })) {      // 20 cells at 4.32 V: 86.4 V
    within(stop(r) - START, 0.38, 0.46, `${r.version} stops the current`)
    assert.deepEqual([r.errors, r.voices, r.flowed], [[23], [10], 0], r.version)
  }
})

test('the charge limit: set to 80 % by the phone with the battery at 90 %, charging stops with error 24 and no sound; with no limit it goes on', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { level: 0.9, limit: 80, seconds: 8 })) {
    within(stop(r) - 3, 0.38, 0.46, `${r.version} stops the current after the phone's message at 3 s`)
    assert.deepEqual([r.errors, r.voices, r.amps], [[24], [], 0], r.version)
  }
  for (const r of await each(JOBS, 'charged', { level: 0.9, seconds: 8 }, some)) assert.deepEqual([r.errors, stop(r), r.amps], [[], null, 5], r.version)
})

test('a pack that reports "hot while charging": errors 26 and 25, and the program stops the current', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { faults: ['hot while charging'], seconds: 9 })) {
    assert.deepEqual([r.errors, r.voices, r.amps], [[26, 25], [10], 0], r.version)
    assert.ok(stop(r) !== null, r.version)
  }
})

test('a pack that reports "cell voltage high": up to 2.49 only error 26, 2.50 to 2.52 nothing, from 2.53 the current is stopped with no error', { skip }, async () => {
  for (const r of await each(JOBS, 'charged', { faults: ['cell voltage high'], seconds: 10 })) {
    const v = r.version
    if (v <= 249) assert.deepEqual([r.errors, stop(r)], [[26], null], v)
    else if (v <= 252) assert.deepEqual([r.errors, stop(r)], [[], null], v)
    else { assert.deepEqual(r.errors, [], v); within(stop(r) - START, 5, 6, `${v} stops the current`) }
  }
})

test('packs that report "cold while charging", "charge current" or "pack voltage high": error 26, and the controller does not stop the current itself', { skip }, async () => {
  for (const fault of ['cold while charging', 'charge current', 'pack voltage high'])
    for (const r of await each(JOBS, 'charged', { faults: [fault], seconds: 9 }, some)) assert.deepEqual([r.errors, stop(r), r.amps], [[26], null, 5], `${r.version}, ${fault}`)
})

test('the battery level the display is told: up to 2.52 worked out from the voltage, from 2.53 the packs\' own', { skip }, async () => {
  // half full with 5 A going in: the packs report 50 %. The older programs' formula, read in 2.55 at 08017984:
  // hundredths of a volt above 63.50, out of 19.00 V. For 72.6 V that is 47 or 48
  for (const r of await each(JOBS, 'charged', {})) {
    const byVolts = (r.volts * 100 - 6350) * 100 / 1900
    if (r.version <= 252) assert.ok(r.shown.battery.every(level => Math.abs(level - byVolts) <= 1.5), `${r.version}: ${r.shown.battery} for ${r.volts} V`)
    else assert.deepEqual(r.shown.battery, [50, 50], r.version)
    assert.ok(byVolts > 45 && byVolts < 49, `${byVolts}`)
  }
})
