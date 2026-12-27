// Stage 4 with battery packs on the two lines: KingSong's controller programs must take the simulator's pack for a real
// one, and react to a fault it reports as docs/controller/reference.md says. Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each, files } from './versions.js'
import { FAULTS } from '../pack.js'

const JOBS = new URL('./jobs.js', import.meta.url)
let runs
const run = () => runs ??= each(JOBS, 'packed')
const text = r => JSON.stringify(r)
// the faults that force tilt-back, and those that do not even warn (docs/controller/reference.md, "Battery faults")
const TILT = ['cell voltage low', 'pack voltage low', 'discharge current', 'battery chip cut-off 1', 'battery chip cut-off 2']
const SILENT = ['cell voltage high', 'full']

test('with two healthy packs answering, every version stands ready with no warning and asks both for all four messages', { skip }, async () => {
  for (const r of await run()) for (const f of r.faults) {
    assert.deepEqual([r.version, f.before.motionstep, f.before.warnings], [r.version, 4, 0])
    for (const asked of f.asked) for (const command of ['42', '44', 'C1', 'C2']) assert.ok(asked[command] >= 1, `${r.version}: ${text(f.asked)}`)
  }
})

test('both battery lines start at 9,600 baud and change to 115,200 before the first request, in every version', { skip }, async () => {
  // by hand, at 72 MHz with the lines' bus at half of that: 9,600 baud is 3,750 bus cycles a bit. 115,200 is 312.5, and the
  // whole number below it, 312, gives 115,385. A byte is ten bits
  const SLOW = 10 * 3750 * 2, FAST = 10 * 312 * 2, request = [...'~25014642E00201FD30\r'].map(c => c.charCodeAt(0))
  const gaps = sent => sent.slice(1).map((s, k) => s[0] - sent[k][0])
  for (const r of await each(JOBS, 'lineSpeeds')) for (const [name, { sent, speeds }] of Object.entries(r.lines)) {
    const where = [r.version, name]
    assert.deepEqual([...where, speeds.map(s => s[1])], [...where, [SLOW, FAST]])
    assert.ok(speeds[0][0] > 0.3 && speeds[0][0] < 0.45 && speeds[1][0] > 0.55 && speeds[1][0] < 0.7, `${where}: ${text(speeds)}`)
    assert.deepEqual([...where, gaps(sent.slice(0, 60))], [...where, Array(59).fill(SLOW)])
    assert.deepEqual([...where, sent.slice(60, 60 + request.length).map(s => s[1])], [...where, request])
    assert.deepEqual([...where, gaps(sent.slice(60, 60 + request.length))], [...where, Array(request.length - 1).fill(FAST)])
  }
})

test('when the pack on line 4 reports its voltage low, every version warns and goes to forced tilt-back', { skip }, async () => {
  for (const r of await run()) {
    const low = r.faults[0]
    assert.ok(low.after.motionstep === 7 && low.after.warnings !== 0, `${r.version}: ${text(low)}`)
  }
})

test('when the pack on line 3 reports it is hot, every version warns but does not tilt the pedals', { skip }, async () => {
  for (const r of await run()) {
    const hot = r.faults[1]
    assert.ok(hot.after.motionstep === 4 && hot.after.warnings !== 0, `${r.version}: ${text(hot)}`)
  }
})

test('a cell voltage too high brings a warning up to 2.49 and none from 2.50 on; the pedals stay level in all', { skip }, async () => {
  for (const r of await run()) {
    const high = r.faults[2]
    assert.deepEqual([r.version, high.after.motionstep, high.after.warnings !== 0], [r.version, 4, r.version < 250], text(high))
  }
})

test('2.55 reacts to each of the 17 fault flags as the table in the reference says', { skip }, async () => {
  const file = files.filter(f => f.includes('_v255'))
  const names = [...FAULTS.keys()], groups = [0, 1, 2, 3].map(g => names.filter((_, k) => k % 4 === g).map((n, k) => [n, 3 + k % 2]))
  const results = (await Promise.all(groups.map(g => each(JOBS, 'packed', g, file)))).flatMap(([r]) => r.faults)
  assert.equal(results.length, 17)
  for (const r of results) {
    assert.equal(r.after.motionstep, TILT.includes(r.fault) ? 7 : 4, text(r))
    assert.equal(r.after.warnings !== 0, !SILENT.includes(r.fault), text(r))
  }
})

// From 2.39 on the program takes a pack for missing after about 34 s, in 2.37 and 2.38 after about 22
for (const [name, how] of [['line 4 from the start, standing', { out: 1 }], ['line 3 taken out at 15 km/h', { out: 0, at: 5, kmh: 15 }]]) {
  test(`one battery, ${name}: every version rides on, warns after about half a minute (error 27, voice 10), and neither tilts back nor lowers its limit`, { skip }, async () => {
    for (const r of await each(JOBS, 'oneBattery', how)) {
      const [least, most] = r.version < 239 ? [20, 26] : [32, 38], what = `${r.version}: ${text(r)}`
      assert.ok(r.first && r.first.after > least && r.first.after < most, what); assert.equal(r.first.warnings, 1 << 26, what); assert.equal(r.end.warnings, 1 << 26, what)
      assert.deepEqual([r.start.motionstep, r.end.motionstep, r.end.fallen, r.end.limits, r.errors, r.voices], [4, 4, false, r.start.limits, [27], [10]], what)
      if (how.kmh) assert.ok(r.end.kmh > 10 && r.end.amps[1] > 0.5 && r.end.amps[0] === 0, what)
    }
  })
}

test('2.55 asks a silent pack for some 24 s, then stops, and does not ask it in the minute after it is back; the other pack is asked all along', { skip }, async () => {
  const [r] = await each(JOBS, 'unanswered', {}, files.slice(-1))
  assert.ok(r.silent.length >= 10 && r.silent.at(-1) > 20 && r.silent.at(-1) < 28, `${r.silent}`)
  assert.equal(r.again, 0); assert.ok(r.other > 60, `${r.other}`)
})
