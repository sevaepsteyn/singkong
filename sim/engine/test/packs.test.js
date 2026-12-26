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
