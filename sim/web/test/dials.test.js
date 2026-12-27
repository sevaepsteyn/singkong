// The speed limit in force, the motor drive and the warning bits: the words, and what store.js reads against what KingSong's program itself
// tells a phone in its messages F5 and F6. The expected limit on a low battery is worked out from the straight line in
// docs/controller/reference.md. Needs the controller files; takes about 10 s for 2.55. Run: node --test sim/web/test/dials.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { chosen, skip, image, version } from '../../engine/test/versions.js'
import { Pack, connect as plug } from '../../engine/pack.js'
import { limitNow, driveNow, warningsNow, explained, warning, lowered, NOTHING } from '../dials.js'
import { setting, action } from '../settings.js'
import { wheel } from './settings-wheel.js'

const fine = { version: '2.55', limit: 50, set: 50, low: false, top: 75, drive: 12.4, tilts: 85, warnings: [] }

test('off, or a program that is not known: the rows and the words say nothing', () => {
  assert.deepEqual([limitNow(null, true), driveNow(null), warningsNow(null), explained(null, true)], [NOTHING, NOTHING, NOTHING, []])
  assert.equal(limitNow(fine, false), NOTHING, 'an old limit is not shown while the wheel does not balance')
})

test('the words: nothing to explain on a healthy wheel, the cause of a lower limit, the drive, and a warning', () => {
  assert.deepEqual([limitNow(fine, true), driveNow(fine), warningsNow(fine), explained(fine, true)], ['50 km/h', '12 % (tilts at 85)', 'none', []])
  const low = { ...fine, limit: 37.5, low: true, warnings: [18, 26], drive: 91 }, words = explained(low, true)
  assert.equal(limitNow(low, true), '37.5 km/h (set 50)'); assert.equal(warningsNow(low), '18, 26')
  assert.match(words[0], /37\.5, not 50 km\/h: the battery is low.*from 41\.5 km\/h/); assert.match(words[1], /^18: Too much motor load.*4 quick beeps/); assert.match(words[2], /^26: Battery warning/); assert.equal(words.length, 3); assert.match(explained({ ...fine, drive: 91 }, true)[0], /above 85 %/)
  assert.match(explained({ ...fine, limit: 20, warnings: [17] }, true)[0], /sensor has a fault/); assert.match(explained({ ...fine, limit: 40 }, true)[0], /likely for a cold battery/)
  assert.match(explained({ ...fine, limit: 50, set: 60, top: 50 }, true)[0], /goes no higher/)
  assert.match(limitNow({ ...fine, limit: null, set: 200 }, true), /tilt-back is off/); assert.equal(lowered({ ...fine, limit: null, set: 200 }), false)
  assert.match(warning(30, '2.55'), /not known/); assert.doesNotMatch(warning(26, '2.50'), /Heard/); assert.match(warning(18, '2.37'), /4 quick beeps/)
})

for (const name of chosen) test(`${name}: memory says what the program tells a phone; a low battery lowers the limit; a pack's fault is warning 26`, { skip, timeout: 120_000 }, () => {
  const w = wheel({ name }), packs = [3, 4].map(line => plug(w.board, line, new Pack())), dials = () => w.store.dials(w.board), message = n => w.said.filter(m => m.length === 20 && m[16] === n).at(-1)
  const told = () => { const f = message(0xF6), d = message(0xF5); return { limit: (f[2] | f[3] << 8) / 100, low: (f[4] | f[5] << 8) === 1, error: f[14] | f[15] << 8, drive: d[15] } }
  w.send([[0xAA, 0x55, ...new Array(14).fill(0), 0x9B, 0x14, 0x5A, 0x5A]]); w.send(setting('limit').write(33, w.has)); w.run(3)
  assert.deepEqual([w.store.version.slice(0, 4).replace('.', ''), dials().limit, dials().set, dials().low, told().limit, told().low], [String(version(name)), 33, 33, false, 33, false])
  assert.ok(Math.abs(told().drive * 320 / 300 - dials().drive) < 5, `drive: ${told().drive} of 32,000 and ${dials().drive} of 30,000`)
  assert.deepEqual(dials().warnings, [])
  // 65 V or so at the battery: the program's own reading, from A9, which adds 0.5 V
  w.board.analog[9] = 0.7 * 65 / 79; w.run(4)
  const a = message(0xA9), volts = (a[2] | a[3] << 8) / 100 - 0.5, line = 25 + (33 - 25) * (volts - 60) / 10
  assert.ok(volts > 61 && volts < 69, `${volts} V`); assert.ok(Math.abs(dials().limit - line) < 0.2, `${dials().limit} km/h at ${volts} V, by the line ${line}`)
  assert.equal(dials().low, true); assert.ok(Math.abs(told().limit - dials().limit) < 0.15 && told().low); assert.match(explained(dials(), true)[0], /battery is low/)
  packs[0].faults.add('hot while discharging'); w.run(6); assert.deepEqual(dials().warnings, [26]); assert.equal(told().error, 226)
  w.send([action('off').bytes]); w.run(6); assert.equal(w.board.powered, false); assert.equal(dials(), null)
})
