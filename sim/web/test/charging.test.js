// The Charger panel: when a charger may be plugged in, what is said of the charging, and, with KingSong's program in the
// page's worker, each charger plugged in on the stand and taken out again. The limits are those of docs/controller/reference.md,
// "Charging": more than 12 A for a second is error 23. The ride needs a controller file. Run: node --test sim/web/test/charging.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { refusal, doing, clock, remaining, gives, rows, kindOf } from '../charging.js'
import { CHARGERS } from '../../engine/charger.js'
import { ride, more, RIDER } from './riding.js'

const PARKED = { parked: true, plugged: false, fallen: false, kmh: 0, powered: false, driven: false, charging: 0, level: 0.5, volts: 72, shown: null }

test('a charger goes in only on the stand, and the panel says why not elsewhere; one that is in can always come out', () => {
  assert.equal(refusal(PARKED, true), '')
  assert.match(refusal(PARKED, false), /ready/)
  assert.match(refusal({ ...PARKED, parked: false }, true), /only while the wheel is parked/)
  assert.match(refusal({ ...PARKED, parked: false, kmh: -8 }, true), /rolling/)
  assert.match(refusal({ ...PARKED, parked: false, fallen: true }, true), /down/)
  assert.equal(refusal({ ...PARKED, parked: false, plugged: true }, true), '')
})

test('what the program does: lets the current through, holds it back, or stops it with an error', () => {
  const on = { ...PARKED, plugged: true, powered: true, charging: 5, stopped: false, fault: 0 }
  assert.match(doing(PARKED).text, /no charger/)
  assert.equal(doing({ ...on, powered: false, shown: null }).text, 'starting')
  assert.deepEqual(doing(on), { text: 'lets the current through', warn: false })
  assert.match(doing({ ...on, charging: 0, stopped: true }).text, /holds the current back/)
  const strong = doing({ ...on, charging: 0, stopped: true, fault: 23 })
  assert.match(strong.text, /error 23: more than 12 A.*stopped the current/); assert.equal(strong.warn, true)
  assert.equal(doing({ ...on, stopped: true, fault: 24 }).warn, false)      // the limit that the rider set is no fault
  assert.match(doing({ ...on, fault: 26 }).text, /error 26\. The current is not stopped/)
})

test('times and figures in words', () => {
  assert.deepEqual([clock(30), clock(3540), clock(3600), clock(7500)], ['1 min', '59 min', '1 h 00 min', '2 h 05 min'])
  assert.deepEqual(CHARGERS.map(gives), ['84 V, up to 5 A', '84 V, 2 × 5 A = 10 A', '84 V, up to 10 A', '84 V, up to 15 A'])
  assert.equal(remaining({ ...PARKED, level: 1 }, kindOf('stock')), 'full')
  assert.match(remaining(PARKED, kindOf('stock')), /^about 2 h \d\d min$/)       // half of 20 Ah at 5 A is 2 h, and the end is slower
  assert.match(remaining({ ...PARKED, batteries: [{ fitted: true }, { fitted: false }] }, kindOf('stock')), /^about 1 h \d\d min$/)       // one battery: half of that
  assert.equal(remaining({ ...PARKED, plugged: true }, kindOf('strong')), 'not charging')
  assert.ok(rows(() => CHARGERS[0]).every(([name, text]) => name && typeof text(PARKED) === 'string'))
})

test('the page: a Charger panel with its button, the same controls as at the box of the drawing, and no charger among the Readings', () => {
  const page = readFileSync(new URL('../index.html', import.meta.url), 'utf8'), script = readFileSync(new URL('../app.js', import.meta.url), 'utf8')
  assert.match(page, /data-panel="charging">Charger</)
  const panel = page.slice(page.indexOf('<section class="panel" id="charging"'), page.indexOf('</section>', page.indexOf('id="charging"')))
  for (const id of ['plug', 'plug-kind', 'plug-say', 'plug-doing', 'charging-list']) assert.match(panel, new RegExp(`id="${id}"`), id)
  const readings = script.slice(script.indexOf('const READINGS'), script.indexOf(']\n', script.indexOf('const READINGS')))
  assert.doesNotMatch(readings, /harger'/)
})

test('switched off on the stand each charger wakes the wheel and fills the battery; 15 A is error 23; it cannot be stood up with a cable in', more, () => ride(RIDER, async ({ send, until, pass, last, states, says }) => {
  send({ level: 0.5 }); await pass(0.5); assert.equal(last().volts, 72, 'half way between 60 and 84 V, also before the chip first runs')
  for (const [id, amps] of [['stock', 5], ['dual', 10], ['fast', 10]]) {
    const before = last().level
    send({ charger: id }); await until(s => s.charging > 0, 5); await pass(6)
    assert.ok(Math.abs(last().charging - amps) < 1e-9, `${id}: ${last().charging}`)
    assert.deepEqual([last().plugged, last().powered, last().driven, last().shown.charging, last().shown.error, last().stopped], [true, true, false, true, 0, false], id)
    // 6 s, less the 0.8 s for which the program holds the current back while it measures its sensor at rest
    assert.ok(last().level - before > amps * 5 / 72000 && last().level - before < amps * 8 / 72000, `${id}: ${last().level - before}`)
    send({ upright: true }); send({ stand: true }); await pass(1)
    assert.equal(last().parked, true, 'it stays on its stand'); assert.match(says.at(-1), /Take the charger out/)
    send({ charger: null }); await until(s => !s.powered, 4); assert.equal(last().charging, 0)
  }
  send({ charger: 'strong' }); const first = await until(s => s.shown?.error === 23, 6); await pass(12)
  assert.deepEqual([last().charging, last().stopped, last().plugged, last().fault], [0, true, true, 23])
  // the program takes the number off the display now and then; the page keeps it
  const since = states.filter(s => s.time > first.time); assert.ok(since.some(s => s.shown.error === 0)); assert.ok(since.every(s => s.fault === 23))
  assert.match(doing(last()).text, /error 23.*stopped the current/)
  send({ charger: null }); await until(s => !s.powered, 4)
  // then switched on and stood up it rides as ever
  send({ button: true }); await pass(2); send({ button: false }); await pass(2); send({ upright: true })
  await until(s => s.aboard && s.driven, 8); send({ lean: 0.03 }); await until(s => s.kmh > 3, 20)
  assert.ok(states.every(s => !s.fallen)); assert.equal(last().shown.error, 0)
  // riding, a charger is refused
  send({ charger: 'stock' }); await pass(1); assert.deepEqual([last().plugged, last().charging, last().driven], [false, 0, true])
}, false))

test('parked but still switched on, a charger goes in, the wheel stays on when it comes out, and it balances again', more, () => ride(RIDER, async ({ send, until, pass, last }) => {
  send({ level: 0.5 }); send({ charger: 'stock' }); await pass(1); assert.equal(last().plugged, false, 'not while someone stands on it')
  send({ lifted: true }); await until(s => s.parked, 5); send({ lifted: false }); await pass(0.5)
  send({ charger: 'stock' }); await until(s => s.charging === 5, 3); await pass(2); assert.equal(last().shown.charging, true)
  send({ charger: null }); await pass(4); assert.deepEqual([last().powered, last().plugged, last().charging], [true, false, 0])
  send({ upright: true }); await until(s => s.aboard && s.driven, 8); await pass(2); assert.equal(last().fallen, false)
}))
