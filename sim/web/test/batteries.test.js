// The wheel's two batteries in the page's worker, with KingSong's controller program: how each is told, one taken out while riding and put back.
// Then the same with KingSong's battery
// program in both packs. The rides need a controller file, the second kind the battery files. Run: node --test sim/web/test/batteries.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { ride, more, RIDER } from './riding.js'
import { runnable, BOOTLOADER } from '../firmware.js'
import { pick } from '../../engine/test/versions.js'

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

const FOLDER = new URL('../../../firmware/bms/', import.meta.url), load = file => new Uint8Array(readFileSync(new URL(file, FOLDER)))
const programs = runnable(existsSync(FOLDER) ? readdirSync(FOLDER).map(file => ({ file })) : []).map(f => f.file)
const real = { ...more, skip: more.skip || !programs.length && 'needs the battery files' }, start = file => ({ level: 0.8, parts: { packFile: load(file), packBoot: load(BOOTLOADER) } })

// 2.19 is last, as pick() takes the last unless KS_VERSIONS asks for more
for (const file of pick([...programs].reverse())) test(`both packs run KingSong's battery program ${file}: they feed the ride, answer the controller, and nothing is warned of`, real, () => ride(RIDER, async ({ send, until, pass, last, activity, says }) => {
  assert.ok(says.some(say => /battery program runs for 15 seconds/.test(say)))
  send({ watch: true, lean: 3 * Math.PI / 180 }); await until(s => s.kmh > 6, 10); await pass(1); const s = last()
  assert.deepEqual(s.batteries.map(b => [b.line, b.fitted, b.on]), [[3, true, true], [4, true, true]])
  assert.ok(s.amps > 1); near(s.batteries[0].amps + s.batteries[1].amps, s.amps, 0.5); s.batteries.forEach(b => near(b.level, 0.8, 0.002))
  const { counts, last: asked } = activity.at(-1); for (const n of [3, 4]) { assert.ok(counts[`pack${n}Requests`] > 3); assert.match(asked[`pack${n}`], /^(42|44|C1|C2)$/) }
  send({ battery: { line: 4, fitted: false } }); await pass(1); const before = activity.at(-1).counts.pack4Requests; await pass(3)
  assert.equal(activity.at(-1).counts.pack4Requests, before); assert.equal(last().batteries[1].amps, 0); assert.equal(last().fallen, false); assert.deepEqual(last().dials.warnings, [])
}, true, {}, start(file)))

test('with KingSong\'s battery program: started on the stand, switched on, off and on again, the packs live on and the wheel starts each time; a charger is let in', real, () => ride(RIDER, async ({ send, until, pass, last }) => {
  assert.deepEqual([last().parked, last().powered], [true, false]); send({ level: 0.6 })
  for (let n = 0; n < 2; n++) {
    send({ button: true }); await until(s => s.powered, 5); await pass(1.5); send({ button: false }); await pass(3); assert.equal(last().powered, true); assert.ok(last().batteries.every(b => b.on))
    if (n) break
    send({ button: true }); await pass(2.5); send({ button: false }); await until(s => !s.powered, 10); await pass(2)
  }
  near(last().level, 0.6, 0.001)
  send({ charger: 'stock' }); await until(s => s.charging > 1, 10); await pass(1); last().batteries.forEach(b => assert.ok(b.amps < -0.5))
  send({ charger: null }); await pass(4); assert.equal(last().charging, 0); assert.ok(last().batteries.every(b => b.on))
}, false, {}, start(programs[0])))

test('a pack whose chip stops for good is said so on the page, and the ride goes on', real, () => ride(RIDER, async ({ send, pass, last, says }) => {
  send({ breakPack: true }); await pass(2); assert.match(says.at(-1), /^The chip of the pack on line 3 stopped: stopped by the test/); await pass(1); assert.equal(last().fallen, false); assert.ok(last().driven)
}, true, { breakable: true }, start(programs[0])))
