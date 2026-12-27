// The wheel's two batteries in the page's worker, with KingSong's controller program: how each is told, one taken out while riding and put back.
// The ride needs a controller file. Run: node --test sim/web/test/batteries.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { ride, more, RIDER } from './riding.js'

const near = (a, b, e) => assert.ok(Math.abs(a - b) <= e, `${a} is not ${b}`)

test('two batteries share the current; one goes out, with its pack, and the other carries on alone; the last one stays in', more, () => ride(RIDER, async ({ send, until, pass, last }) => {
  send({ level: 0.8, lean: 3 * Math.PI / 180 }); await until(s => s.kmh > 6, 10)
  let s = last(); assert.deepEqual(s.batteries.map(b => [b.line, b.fitted, b.on]), [[3, true, true], [4, true, true]])
  assert.ok(s.amps > 1); s.batteries.forEach(b => { near(b.amps, s.amps / 2, 1e-6); near(b.volts, s.volts, 1e-6); near(b.level, 0.8, 0.001) })
  send({ battery: { line: 3, fitted: false } }); send({ battery: { line: 4, fitted: false } }); await pass(2); s = last()
  assert.deepEqual(s.batteries.map(b => [b.fitted, b.on]), [[false, false], [true, true]]); assert.equal(s.batteries[0].amps, 0); near(s.batteries[1].amps, s.amps, 1e-6); assert.equal(s.fallen, false)
  assert.ok(s.batteries[1].level < s.batteries[0].level); near(s.level, s.batteries[1].level, 1e-9)
  send({ lean: 0 }); await until(s => s.dials?.warnings.includes(27), 45); assert.equal(last().fallen, false)                      // the program misses the pack after half a minute
  send({ battery: { line: 3, fitted: true } }); await pass(5); s = last(); assert.ok(s.batteries.every(b => b.fitted && b.on))
  assert.ok(s.batteries[0].amps > s.batteries[1].amps, 'the fuller one gives more'); assert.ok(s.dials.warnings.includes(27), 'the program keeps the warning')
}))
