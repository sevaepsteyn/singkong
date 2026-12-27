// The Architecture panel's drawing: the parts, the links, where they lie, and the words for the live numbers.
// Two things are checked. That the drawing is sound: lines go straight or bend at right angles, end on the boxes they
// join and cross no other box, and names fit their boxes. And that it is honest: every part names files that exist,
// every chip part is in the engine's chip under that name, and every signal is one the worker's counters really count.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync } from 'node:fs'
import { fileURLToPath } from 'node:url'
import { KINDS, PARTS, LINKS, SIGNALS, VIEW, anchor, route, trace, facts, shown, thresholds } from '../architecture.js'
import { COUNTS, LEVELS } from '../counters.js'
import { Activity } from '../activity.js'
import { Board } from '../../engine/board.js'

const part = id => PARTS.find(p => p.id === id)
const inside = ([x, y], [left, top, wide, high], by = 0) => x > left + by && x < left + wide - by && y > top + by && y < top + high - by

test('every part and link has what the panel needs, and each id is used once', () => {
  const ids = [...PARTS, ...LINKS].map(item => item.id)
  assert.equal(new Set(ids).size, ids.length)
  for (const item of [...PARTS, ...LINKS]) {
    assert.ok(item.title && item.about, item.id)
    assert.ok(item.about.length <= 420, `${item.id}: ${item.about.length} characters is too long to read in the panel`)
    for (const name of [...item.signals ?? [], ...item.also ?? []]) assert.ok(SIGNALS[name], `${item.id}: no signal ${name}`)
  }
  for (const p of PARTS) { assert.ok(KINDS[p.kind], p.id); assert.ok(p.name.length >= 1 && p.name.length <= 3, p.id); assert.equal(p.box.length, 4, p.id) }
  for (const l of LINKS) { assert.ok(part(l.from[0]), l.id); assert.ok(part(l.to[0]), l.id) }
})

test('the three kinds the owner asked for are there, with one more for what is missing', () => {
  assert.deepEqual(Object.keys(KINDS), ['kingsong', 'model', 'input', 'absent'])
  for (const kind of Object.keys(KINDS)) assert.ok(PARTS.some(p => p.kind === kind), kind)
  // only the controller's program is KingSong's own in the page
  assert.deepEqual(PARTS.filter(p => p.kind === 'kingsong').map(p => p.id), ['program'])
  assert.equal(part('phone').kind, 'absent'); assert.match(part('phone').about, /[Nn]ot connected in the page/)
})

test('honest: each part names files of the simulator that exist', () => {
  for (const p of PARTS) {
    assert.ok(p.source?.length, `${p.id} names no file`)
    for (const file of p.source) assert.ok(existsSync(fileURLToPath(new URL(`../../${file}`, import.meta.url))), `${p.id}: sim/${file}`)
  }
})

test('honest: each chip part is a part of the engine\'s chip under that name, and every modelled part of the chip is drawn', () => {
  const chip = new Board(new Uint8Array(64)).machine.parts, drawn = PARTS.flatMap(p => p.chip ?? [])
  for (const name of drawn) assert.ok(chip[name], `the engine's chip has no ${name}`)
  assert.deepEqual([...drawn].sort(), Object.keys(chip).sort())
})

test('honest: every signal is counted by the worker\'s counters, and the worker puts them on the board it rides', () => {
  for (const name of Object.keys(SIGNALS)) assert.ok(COUNTS.includes(name) || LEVELS.includes(name), name)
  const worker = readFileSync(new URL('../worker.js', import.meta.url), 'utf8')
  assert.match(worker, /import \{ Counters \} from '\.\/counters\.js'/); assert.match(worker, /counters\.attach\(board,/)
  // the lines the drawing shows a pack on are the ones the worker plugs a pack into
  const lines = worker.match(/for \(const line of \[([\d, ]+)\]\)[^\n]*plug\(board, line/)
  assert.deepEqual(lines[1].split(',').map(Number), PARTS.filter(p => p.id.startsWith('pack')).map(p => Number(p.id.slice(4))))
})

test('the drawing: boxes are inside the view and do not overlap, except the parts of the chip inside its frame', () => {
  const frame = part('chip')
  for (const p of PARTS) {
    const [x, y, wide, high] = p.box
    assert.ok(x >= VIEW[0] && y >= VIEW[1] && x + wide <= VIEW[0] + VIEW[2] && y + high <= VIEW[1] + VIEW[3], p.id)
    if (p.chip && p !== frame || ['program', 'core', 'plain'].includes(p.id)) assert.ok(inside([x, y], frame.box) && inside([x + wide, y + high], frame.box), `${p.id} is not inside the chip`)
  }
  const apart = (a, b) => a[0] + a[2] <= b[0] || b[0] + b[2] <= a[0] || a[1] + a[3] <= b[1] || b[1] + b[3] <= a[1]
  for (const a of PARTS) for (const b of PARTS) if (a.id < b.id && a !== frame && b !== frame) assert.ok(apart(a.box, b.box), `${a.id} and ${b.id} overlap`)
})

test('the drawing: each name fits its box at the size it is drawn', () => {
  for (const p of PARTS) if (p.id !== 'chip') {
    for (const line of p.name) assert.ok(line.length * 5.9 <= p.box[2] - 6, `${p.id}: "${line}" is too long for ${p.box[2]}`)
    assert.ok(p.name.length * 13 <= p.box[3] - 6, `${p.id}: too many lines`)
  }
})

test('anchor gives a point on the named side of a box', () => {
  const box = { box: [10, 20, 100, 40] }
  assert.deepEqual(anchor(box, 'left'), [10, 40]); assert.deepEqual(anchor(box, 'right'), [110, 40])
  assert.deepEqual(anchor(box, 'top'), [60, 20]); assert.deepEqual(anchor(box, 'bottom', 0.25), [35, 60])
  assert.deepEqual(anchor(box, 'left', 1), [10, 60])
  assert.throws(() => anchor(box, 'middle'), RangeError)
})

test('the drawing: a line starts and ends on its boxes, bends only at right angles, and crosses no other box', () => {
  const frame = part('chip')
  for (const link of LINKS) {
    const points = route(link)
    assert.ok(points.length >= 2, link.id)
    assert.deepEqual(points[0], anchor(part(link.from[0]), link.from[1], link.from[2])); assert.deepEqual(points.at(-1), anchor(part(link.to[0]), link.to[1], link.to[2]))
    for (let k = 1; k < points.length; k++) {
      const [ax, ay] = points[k - 1], [bx, by] = points[k]
      assert.ok(ax === bx || ay === by, `${link.id}: the piece from ${points[k - 1]} to ${points[k]} is slanted`)
      assert.ok(ax !== bx || ay !== by, `${link.id}: a piece of no length`)
      // walk along the piece: no point of it may lie inside a box, other than the two it joins at their edges
      const steps = Math.ceil(Math.hypot(bx - ax, by - ay) / 2)
      for (let s = 0; s <= steps; s++) {
        const at = [ax + (bx - ax) * s / steps, ay + (by - ay) * s / steps]
        for (const p of PARTS) if (p !== frame) assert.ok(!inside(at, p.box, 0.5), `${link.id} runs through ${p.id} at ${at}`)
      }
    }
  }
})

test('trace writes a line\'s points as an SVG path', () => {
  assert.equal(trace([[1, 2], [1, 30], [40.5, 30]]), 'M1 2L1 30L40.5 30')
})

test('facts: the live numbers of a link in words, from what the worker counted', () => {
  const activity = new Activity({ thresholds: thresholds() })
  const link = LINKS.find(l => l.id === 'line3')
  assert.deepEqual(facts(link, activity), [])                           // before any sample: nothing to say
  const sample = (time, out, back, last) => ({ time, counts: { serial3Out: out, serial3In: back, pack3Requests: 0 }, levels: {}, last })
  activity.take(sample(10, 1000, 5000, {}), 0); activity.take(sample(10.5, 1024, 5120, { pack3: '44' }), 0.5)
  const lines = facts(link, activity)
  assert.ok(lines.includes('48 bytes a second from the program'), lines.join(' | '))
  assert.ok(lines.includes('240 bytes a second from the pack'), lines.join(' | '))
  assert.ok(lines.includes('Last request answered: 44, status and faults'), lines.join(' | '))
})

test('facts: levels are given in their own units; shown writes numbers the way a person reads them', () => {
  const activity = new Activity({ thresholds: thresholds() })
  activity.take({ time: 0, counts: {}, levels: { driven: 1, torque: 18.56, amps: -3.07, volts: 83.63, kmh: 9.53, headlight: 0.5, button: 0, lifted: 1, powered: 1, lean: 0.0524, light: 0.05 }, last: {} }, 0)
  const said = id => facts([...PARTS, ...LINKS].find(item => item.id === id), activity).join(' | ')
  assert.match(said('pwm'), /The motor outputs are on/)
  assert.match(said('torque'), /18\.6 N·m/); assert.match(said('torque'), /9\.5 km\/h/)
  assert.match(said('current'), /-3\.1 A/)
  assert.match(said('headlight'), /50 % bright/)
  assert.match(said('lift'), /Lifted/); assert.match(said('button'), /Not pressed/)
  assert.match(said('lean'), /3\.0°/)
  assert.equal(shown(0), '0'); assert.equal(shown(0.24), '0.2'); assert.equal(shown(7), '7'); assert.equal(shown(46.8), '47'); assert.equal(shown(31995.2), '32,000'); assert.equal(shown(36_000_000), '36.0 million')
  assert.equal(shown(266_582), '267,000')
})

test('thresholds: small currents, torques and speeds do not count as flowing', () => {
  const t = thresholds()
  assert.ok(t.amps > 0 && t.torque > 0 && t.kmh > 0)
  for (const name of Object.keys(t)) assert.ok(LEVELS.includes(name), name)
})
