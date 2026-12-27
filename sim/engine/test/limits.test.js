// Stage 7, the rest of the findings: the speed warnings, the low-battery limit, the low-voltage tilt-back and the region
// limit, each as a ride on every controller version. The expected values are what docs/controller/ says, found there by
// reading the code and running single functions. Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each, without } from './versions.js'

const JOBS = new URL('./jobs.js', import.meta.url)
const rides = {}
const ride = (name, how) => rides[name] ??= each(JOBS, 'limited', how)
const text = r => JSON.stringify(r, (k, x) => typeof x === 'number' ? Math.round(x * 100) / 100 : x)
// a serial number that 2.55's region rule matches: 8th character 2, 9th 6 to 9, 14th W
const REGION = 'KSSE610260000W001'

const voiced = () => ride('voiced', { lean: 6, seconds: 7 })
const beeping = () => ride('beeping', { lean: 2, seconds: 17, beeps: true })
const low = () => ride('low', { lean: 6, seconds: 12, limit: 30, charge: 0.2, beeps: true })
const dropped = () => ride('dropped', { lean: 2, seconds: 10, charge: 0.1, drop: { at: 3, volts: 58 } })
const region = () => ride('region', { lean: 6, seconds: 10, limit: 30, serial: REGION })

test('as a wheel is after a reset, with the voice on, no version beeps on the way past 22 km/h: the one speed warning is voice message 11 at the third alarm, 20 km/h', { skip }, async () => {
  for (const r of await voiced()) {
    assert.deepEqual([r.version, r.beeps.length, r.voices.length, r.voices[0]?.[0]], [r.version, 0, 1, 11], text(r))
    assert.ok(r.voices[0][1] >= 20 && r.voices[0][1] < 20.8 && r.top > 22, `${r.version}: ${text(r.voices)}`)
  }
})

test('with the voice turned off from the phone, every version beeps from the first alarm on, and five times a second above the third', { skip }, async () => {
  for (const r of await beeping()) {
    assert.ok(r.beeps.length > 5 && r.voices.length === 0, `${r.version}: ${r.beeps.length} beeps`)
    // 2.42 and later beep from 18 km/h, the first alarm; 2.37 to 2.41 were first heard at 19.2
    const first = r.beeps[0][1]
    assert.ok(r.version >= 242 ? first >= 18 && first < 18.5 : first >= 19 && first < 19.5, `${r.version}: first beep at ${first} km/h`)
    const fast = r.beeps.filter(([, speed]) => speed >= 20.3)
    for (let k = 1; k < fast.length; k++) assert.ok(Math.abs(fast[k][0] - fast[k - 1][0] - 0.2) < 0.03, `${r.version}: ${fast[k][0] - fast[k - 1][0]} s between beeps`)
    assert.ok(fast.length >= 4, `${r.version}: ${fast.length} beeps above the third alarm`)
  }
})

test('with a 30 km/h setting and the battery at 65 V, every version lowers its limit along the line from the setting at 70 V to 25 km/h at 60 V', { skip }, async () => {
  for (const r of await low()) {
    assert.equal(r.limit, 30, `${r.version}: the phone's setting was not taken`)
    assert.ok(r.itsVolts > 64 && r.itsVolts < 66, `${r.version}: ${r.itsVolts} V`)
    assert.ok(Math.abs(r.lowered - (25 + (r.itsVolts - 60) / 10 * 5)) < 0.1, `${r.version}: lowered to ${r.lowered} at ${r.itsVolts} V`)
  }
  for (const r of await region()) if (r.version !== 255) assert.deepEqual([r.version, r.limit, r.lowered], [r.version, 30, 30])    // a full battery lowers nothing
})

test('the low-battery beeps start about 1 km/h below the lowered limit, well before the first alarm setting', { skip }, async () => {
  for (const r of await low()) {
    const first = r.beeps[0]?.[1]
    assert.ok(first > r.endLowered - 1.6 && first < r.lowered - 0.9 && first < 27, `${r.version}: first beep at ${first} km/h, limit ${r.lowered} falling to ${r.endLowered}`)
  }
})

test('in 2.54 the pedals turn back earlier on the low battery than on a full one', { skip: skip || without(254) }, async () => {
  const [lowRide, full] = [(await low()).find(r => r.version === 254), (await region()).find(r => r.version === 254)]
  assert.ok(full.peakAt > 33 && lowRide.peakAt < full.peakAt - 3, `turned at ${lowRide.peakAt} km/h low, ${full.peakAt} full`)
})

test('4 s after the battery falls to 58 V on a ride, versions up to 2.50 and 2.55 go to forced tilt-back; 2.51 to 2.54 only warn, as they wait for 3 km/h', { skip }, async () => {
  for (const r of await dropped()) {
    assert.ok(r.warnings !== 0 && !r.fallen, `${r.version}: ${text(r)}`)
    if (r.version >= 251 && r.version <= 254) { assert.deepEqual([r.version, r.motionstep, r.forcedAt], [r.version, 4, null]); continue }
    assert.equal(r.motionstep, 7, `${r.version}: ${text(r)}`)
    assert.ok(Math.abs(r.forcedAfter - 3 - 4) < 0.4 && r.forcedAt > 5, `${r.version}: forced tilt-back ${r.forcedAfter - 3} s after the fall, at ${r.forcedAt} km/h`)
  }
})

test('with a serial number that the region rule matches, 2.55 holds a 30 km/h setting to 22 and the alarm to 25; every other version keeps 30', { skip }, async () => {
  for (const r of await region()) {
    const held = r.version === 255
    assert.deepEqual([r.version, r.limit, r.motionstep, r.fallen], [r.version, held ? 22 : 30, 4, false])
    const alarm = r.voices[0]?.[1]
    assert.ok(held ? alarm >= 25 && alarm < 25.8 : alarm >= 30 && alarm < 31.2, `${r.version}: voice alarm at ${alarm} km/h`)
    if (held) assert.ok(r.peakAt > 25 && r.peakAt < 27, `2.55: pedals turned at ${r.peakAt} km/h`)
  }
})

test('2.55 with the usual serial number takes the 30 km/h setting', { skip }, async () => {
  const r = (await low()).find(r => r.version === 255)
  assert.equal(r.limit, 30)
})

test('setting the speeds from the phone makes one beep up to 2.48 and none from 2.49 on', { skip }, async () => {
  for (const r of await region()) assert.equal(r.startBeeps, r.version <= 248 ? 1 : 0, `${r.version}`)
})
