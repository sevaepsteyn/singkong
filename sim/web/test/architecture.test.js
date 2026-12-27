// The Architecture panel's drawing: the parts, the links, where they lie, and the words for the live numbers.
// Two things are checked. That the drawing is sound: lines go straight or bend at right angles, end on the boxes they
// join and cross no other box, and names fit their boxes. And that it is honest: every part names files that exist,
// every chip part is in the engine's chip under that name, and every signal is one the worker's counters really count.
// The arrowheads are checked the same way: against the pins, buses and models of the engine, and against what each signal counts.
// The display is drawn in two ways, our model or KingSong's program on its own chip: each way is checked as a picture of its own.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync } from 'node:fs'
import { fileURLToPath } from 'node:url'
import { KINDS, PARTS, LINKS, SIGNALS, VIEWS, shows, anchor, route, drawn, heads, HEAD, trace, facts, shown, thresholds, as } from '../architecture.js'
import { COUNTS, LEVELS } from '../counters.js'
import { Activity } from '../activity.js'
import { Board } from '../../engine/board.js'
import { display } from '../../engine/displaychip.js'
import { Display, connect as show, message } from '../../engine/display.js'
import { Drive, Roller } from '../../engine/drive.js'
import { Motor, Battery, S16 } from '../../engine/motor.js'

const WAYS = Object.keys(VIEWS)
const parts = way => PARTS.filter(p => shows(p, way)), links = way => LINKS.filter(l => shows(l, way))
const frames = PARTS.filter(p => p.frame)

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
  // a link is in a picture only with both the parts it joins
  for (const way of WAYS) for (const l of links(way)) assert.ok(shows(part(l.from[0]), way) && shows(part(l.to[0]), way), `${l.id}, ${way}`)
  assert.deepEqual(WAYS, ['model', 'real'])
  for (const item of [...PARTS, ...LINKS]) assert.ok(!item.when || WAYS.includes(item.when), item.id)
})

test('the three kinds the owner asked for are there, with one more for what is missing', () => {
  assert.deepEqual(Object.keys(KINDS), ['kingsong', 'model', 'input', 'absent', 'outside'])
  for (const kind of Object.keys(KINDS)) assert.ok(PARTS.some(p => p.kind === kind || p.linked?.kind === kind), kind)
  // only the controller's program is KingSong's own in the page, and the display's when that is chosen
  assert.deepEqual(parts('model').filter(p => p.kind === 'kingsong').map(p => p.id), ['program'])
  assert.deepEqual(parts('real').filter(p => p.kind === 'kingsong').map(p => p.id).sort(), ['displayProgram', 'program'])
  // with KingSong's display program, our display model is not drawn as the display; with our model, none of the second chip is
  assert.deepEqual(parts('real').filter(p => ['display', 'picture'].includes(p.id)), [])
  assert.deepEqual(parts('model').filter(p => p.dchip || p.id.startsWith('display') && p.id !== 'display'), [])
  assert.match(part('heard').about, /answers nothing/)
  assert.equal(part('microphone').kind, 'input'); assert.match(part('microphone').about, /fixed level, half of the range, unless you choose/)
  // the App settings panel is an input of yours, on the line with nothing between; the module is not there
  assert.deepEqual([part('phone').kind, part('phone').name[1], part('phone').signals], ['absent', 'not connected', undefined]); assert.match(part('phone').about, /unless the phone link .* is on/)
  assert.equal(part('settings').kind, 'input'); assert.match(part('settings').about, /no Bluetooth module between/)
  const link = id => LINKS.find(l => l.id === id)
  assert.deepEqual([link('commands').from[0], link('commands').to[0], link('commands').signals], ['settings', 'serial1', ['settingsSent']])
  assert.deepEqual([link('remembered').from[0], link('remembered').to[0], link('remembered').signals], ['core', 'settings', ['settingsRead']])
  assert.ok(!link('line1').signals.includes('serial1In'), 'what the panel sends does not light the line to the module')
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

test('honest: the same for the display\'s chip: each of its parts is in the engine under that name, every one is drawn, and only with KingSong\'s program', () => {
  const chip = display(new Uint8Array(64)).parts, drawn = PARTS.flatMap(p => p.dchip ?? [])
  for (const name of drawn) assert.ok(chip[name], `the engine's display chip has no ${name}`)
  assert.deepEqual([...drawn].sort(), Object.keys(chip).sort())
  for (const p of PARTS) if (p.dchip) assert.equal(p.when, 'real', p.id)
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
  const frame = part('chip'), second = part('displayChip')
  assert.deepEqual(frames, [frame, second])
  const apart = (a, b) => a[0] + a[2] <= b[0] || b[0] + b[2] <= a[0] || a[1] + a[3] <= b[1] || b[1] + b[3] <= a[1]
  for (const way of WAYS) {
    const VIEW = VIEWS[way]
    for (const p of parts(way)) {
      const [x, y, wide, high] = p.box
      assert.ok(x >= VIEW[0] && y >= VIEW[1] && x + wide <= VIEW[0] + VIEW[2] && y + high <= VIEW[1] + VIEW[3], `${p.id}, ${way}`)
      if (p.chip && p !== frame || ['program', 'core', 'plain'].includes(p.id)) assert.ok(inside([x, y], frame.box) && inside([x + wide, y + high], frame.box), `${p.id} is not inside the chip`)
      if (p.dchip || ['displayProgram', 'displayCore'].includes(p.id)) assert.ok(inside([x, y], second.box) && inside([x + wide, y + high], second.box), `${p.id} is not inside the display's chip`)
      else if (p !== second) assert.ok(apart(p.box, second.box), `${p.id} lies on the display's chip`)
    }
    for (const a of parts(way)) for (const b of parts(way)) if (a.id < b.id && !a.frame && !b.frame) assert.ok(apart(a.box, b.box), `${a.id} and ${b.id} overlap, ${way}`)
  }
  assert.ok(apart(frame.box, second.box))
})

test('the drawing: each name fits its box at the size it is drawn', () => {
  for (const p of PARTS) if (!p.frame) {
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
  for (const way of WAYS) for (const link of links(way)) {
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
        for (const p of parts(way)) if (!p.frame) assert.ok(!inside(at, p.box, 0.5), `${link.id} runs through ${p.id} at ${at}`)
        assert.ok(at[0] >= VIEWS[way][0] && at[1] >= VIEWS[way][1], `${link.id} leaves the picture`)
      }
    }
  }
})

// ---- which way things pass ----
const link = id => LINKS.find(l => l.id === id), worker = readFileSync(new URL('../worker.js', import.meta.url), 'utf8')
const onChip = id => Boolean(part(id).chip || part(id).dchip || id === 'plain')

// Which way each count or level passes, seen from the chip: worked out from what counters.js counts, not from the drawing
const PASSES = {
  serial1Out: 'out', serial1In: 'in', radioIn: 'in', settingsSent: 'in', serial3Out: 'out', serial3In: 'in', serial4Out: 'out', serial4In: 'in',
  imuBytes: 'both', displayBytes: 'both', otherBytes: 'out', displayMessages: 'out',
  phaseSamples: 'in', batterySamples: 'in', chargeSamples: 'in', lightSamples: 'in', fixedSamples: 'in', micSamples: 'in',
  hallEdges: 'in', button: 'in', lifted: 'in', plugged: 'in',
  driven: 'out', powered: 'out', beeps: 'out', headlight: 'out', chargeStopped: 'out', screenEdges: 'out', stripRounds: 'out',
}
// The links between two models of ours, which no chip is part of: each is checked against the engine or the worker below
const BETWEEN = { told: 'one', words: 'one', lit: 'one', colours: 'one', charge: 'one', reported: 'one', reported3: 'one', current: 'both', torque: 'both', motion: 'one', leaning: 'one', road: 'one', remembered: 'one' }

test('arrows: every link says whether things pass one way, from its first box to its second, or both ways', () => {
  for (const l of LINKS) assert.ok(['one', 'both'].includes(l.flow), `${l.id}: ${l.flow}`)
})

test('arrows, honest: at the chip, a link goes the way its signals are counted; only one with something each way has two heads', () => {
  for (const l of LINKS) {
    const [from, to] = [l.from[0], l.to[0]].map(onChip)
    if (!from && !to) { assert.equal(l.flow, BETWEEN[l.id], `${l.id} joins two models: say here which way it goes, and check it below`); continue }
    const ways = new Set([...l.signals, ...l.also ?? []].map(name => PASSES[name]).filter(Boolean))
    assert.ok(ways.size, `${l.id}: no signal of it says which way it goes`)
    if (ways.has('both') || ways.has('in') && ways.has('out')) { assert.equal(l.flow, 'both', `${l.id} passes both ways`); continue }
    assert.equal(l.flow, 'one', `${l.id} passes one way only`)
    assert.equal(ways.has('out') ? from : to, true, `${l.id} points the wrong way`)
  }
  assert.deepEqual(Object.keys(BETWEEN).filter(id => !link(id)), [])
})

test('arrows, honest: a sensor, a button and a fixed level only send; a converter, the page and a chip that is not there only receive', () => {
  for (const l of LINKS) {
    const [from, to] = [part(l.from[0]), part(l.to[0])]
    if ([from, to].some(p => p.chip?.includes('converter1') || p.dchip?.includes('converter'))) assert.ok(l.flow === 'one' && [to.chip, to.dchip].flat().some(n => /^converter/.test(n)), l.id)
    for (const id of ['lean', 'button', 'lift', 'light', 'fixed', 'microphone']) { assert.notEqual(to.id, id, l.id); if (from.id === id) assert.equal(l.flow, 'one', l.id) }
    for (const id of ['picture', 'drawn', 'memory', 'beeper', 'headlight', 'hold', 'leds', 'suspension']) if ([from.id, to.id].includes(id) && !(id === 'leds' && l.id === 'lit')) assert.ok(to.id === id && l.flow === 'one', `${l.id}, ${id}`)
  }
})

test('arrows, honest: pins that the board drives point into the chip, pins that it reads point out, and the charger\'s port has one of each', () => {
  const board = new Board(new Uint8Array(64)), driven = new Set(), read = new Set()
  for (const port of 'ABCD') {
    const pins = board.machine.parts[`pins${port}`], drive = pins.drive.bind(pins), level = pins.level.bind(pins)
    pins.drive = (n, value) => { driven.add(`${port}${n}`); drive(n, value) }
    pins.level = n => { read.add(`${port}${n}`); return level(n) }
  }
  board.button(true); board.lifted(true); board.charger(true); board.hall(1, 0, 1)
  for (const pin of driven) read.delete(pin)                                    // driving a pin may look at it
  const outside = new Set(driven)
  void board.powered; void board.charging
  for (const [, port, n] of worker.matchAll(/parts\.pins([A-D])\.watch\((\d+)/g)) read.add(port + n)
  assert.deepEqual([...outside].sort(), ['A11', 'B12', 'C13', 'C6', 'C7', 'C8'])
  assert.deepEqual([...read].filter(pin => !outside.has(pin)).sort(), ['A12', 'B8', 'C1'])
  for (const l of LINKS) {
    if (![l.from[0], l.to[0]].includes('pins')) continue
    const pins = l.label[2].split(', '), goesIn = pins.some(p => outside.has(p)), goesOut = pins.some(p => read.has(p) && !outside.has(p))
    assert.ok(goesIn || goesOut, l.id)
    assert.equal(l.flow, goesIn && goesOut ? 'both' : 'one', l.id)
    if (l.flow === 'one') assert.equal(l.to[0] === 'pins', goesIn, l.id)
  }
  assert.equal(link('port').flow, 'both')
})

test('arrows, honest: the motion sensor and the display answer on their buses; where the memory chip would be, nothing does', () => {
  const board = new Board(new Uint8Array(64)), { sensor, parts } = board.machine
  sensor.select(0); parts.spi1.exchange(0x80 | 0x75)
  assert.equal(parts.spi1.exchange(0), 0x47); assert.equal(link('sensorBus').flow, 'both')
  const model = show(board, new Display()), send = bytes => { const back = bytes.map(byte => parts.spi3.exchange(byte)); model.select(1); return back }
  const answers = level => { model.select(0); send(message([0x23])); model.select(level); return send(new Array(21).fill(0)) }
  assert.ok(answers(0).some(byte => byte !== 0), 'the display answers while it is selected'); assert.equal(link('displayBus').flow, 'both')
  assert.ok(answers(1).every(byte => byte === 0), 'nothing answers while it is not'); assert.equal(link('memoryBus').flow, 'one')
  // the listening model is handed the controller's bytes, and what it would answer is dropped
  assert.match(readFileSync(new URL('../../engine/displaychip.js', import.meta.url), 'utf8'), /wire\.watch = out => \{ heard\.exchange\(out\) \}/)
})

// The motor, the battery and a load on a stand-in for the board, moved on by hand. duty: of the three outputs, or null for off
function bench({ duty, speed, charger = null }) {
  let tick
  const analog = [], timer1 = { base: 0, read: () => 2250, drives: () => duty !== null, duty: n => duty[n - 1] }, sensor = {}
  const board = { analog, sensor, charging: true, hall() {}, charger() {}, machine: { parts: { timer1 }, clock: { after: (cycles, run) => { if (run.name === 'tick') tick = run } } } }
  const load = new Roller(), given = []
  load.speed = speed; load.step = (dt, torque) => given.push(torque); load.sensor = () => ({ accel: [1, 2, 3], gyro: [4, 5, 6] })
  const battery = new Battery(S16.battery); battery.charge = 0.5
  const drive = new Drive(board, { motor: new Motor(S16.motor), battery, load, charger })
  const currents = []
  for (let k = 0; k < 400; k++) { tick(); currents.push(drive.current) }
  return { drive, battery, sensor, given, analog, currents }
}

test('arrows, honest: between the models, current goes both ways, torque goes out and speed comes back, and the charger only gives', () => {
  const pushing = bench({ duty: [0.6, 0.4, 0.4], speed: 5 }), braking = bench({ duty: [0.5, 0.5, 0.5], speed: 40 })
  const { currents } = bench({ duty: [0.52, 0.5, 0.5], speed: 20 })               // turned faster than this small fixed voltage drives it: it gives current back for part of each turn
  assert.ok(currents.some(amps => amps > 0.05) && currents.some(amps => amps < -0.05), 'drawn and given back')
  assert.equal(link('current').flow, 'both')
  // the wheel is given the motor's torque, and its speed alone makes torque in a motor with its windings held together
  assert.ok(pushing.given.some(t => t !== 0)); assert.ok(braking.drive.torque * 40 < 0, `${braking.drive.torque}`)
  assert.equal(link('torque').flow, 'both')
  // the readings come from what is turned, once in every period
  assert.deepEqual(pushing.sensor, { accel: [1, 2, 3], gyro: [4, 5, 6] }); assert.equal(link('motion').to[0], 'imu')
  // the charger's current fills the battery
  const charged = bench({ duty: null, speed: 0, charger: { plugged: true, current: () => 5 } })
  assert.ok(charged.battery.charge > 0.5); assert.equal(link('charge').to[0], 'battery')
  // the models set the converter inputs
  for (const n of [0, 1, 2, 3, 9, 10]) assert.equal(typeof charged.analog[n], 'number', `input ${n}`)
})

test('arrows, honest: the settings are only read from memory: nothing in store.js writes, and it is given the board to look at', () => {
  const store = readFileSync(new URL('../store.js', import.meta.url), 'utf8')
  assert.doesNotMatch(store, /core\.write|\.program\(|\.phone\(|\.feed\(/); assert.match(worker, /store\.read\(board\)/)
})

test('arrows, honest: the worker gives the packs the battery\'s state and the suspension the wheel\'s place, and takes nothing back', () => {
  assert.match(worker, /packs\[line\]\.reads\(drive\.volts, [^\n]*battery\.charge\)/); assert.equal(link('reported').from[0], 'battery')
  assert.equal(link('reported3').to[0], 'pack3')                       // the battery's line ends at pack 4; this one carries on from there
  assert.match(worker, /suspension\.step\([^\n]*wheel\.place/); assert.doesNotMatch(worker, /(wheel|drive|board)\.\w+ = [^;\n]*suspension/)
  assert.match(worker, /wheel\.asked = data\.lean/)
})

test('arrows: a head lies on each receiving end, its point on the box, and the line stops inside it', () => {
  for (const l of LINKS) {
    const points = route(l), found = heads(l), line = drawn(l)
    assert.equal(found.length, l.flow === 'both' ? 2 : 1, l.id)
    assert.deepEqual(found[0][0], points.at(-1)); if (found[1]) assert.deepEqual(found[1][0], points[0])
    for (const [end, near, head] of [[points.at(-1), points.at(-2), found[0]], [points[0], points[1], found[1]]]) {
      if (!head) continue
      // the two back corners lie as far to one side of the line as to the other, HEAD back from the point, towards the line
      const back = [(head[1][0] + head[2][0]) / 2, (head[1][1] + head[2][1]) / 2], length = Math.hypot(near[0] - end[0], near[1] - end[1])
      assert.ok(Math.abs(back[0] - (end[0] + (near[0] - end[0]) / length * HEAD)) < 0.02 && Math.abs(back[1] - (end[1] + (near[1] - end[1]) / length * HEAD)) < 0.02, l.id)
    }
    // the first and last pieces have room for their heads and a bit of line
    const room = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1])
    if (points.length === 2) assert.ok(room(...points) >= found.length * HEAD + 5, `${l.id}: too short for its arrow`)
    else { assert.ok(room(points.at(-1), points.at(-2)) >= HEAD + 5, `${l.id}: too short at its end`); if (found[1]) assert.ok(room(points[0], points[1]) >= HEAD + 5, `${l.id}: too short at its start`) }
    assert.equal(line.length, points.length)
    assert.ok(room(line.at(-1), points.at(-1)) > 0 && room(line.at(-1), points.at(-1)) < HEAD, l.id)
    assert.equal(room(line[0], points[0]) > 0, l.flow === 'both', l.id)
  }
})

test('names: no box says "our model" or names a manual; "emulated" is not said of what we made up', () => {
  for (const p of PARTS) assert.doesNotMatch(p.name.join(' '), /our model|manual|datasheet/i, p.id)
  for (const id of ['motor', 'battery', 'wheel', 'suspension', 'charger', 'lean', 'light', 'fixed', 'microphone', 'picture', 'drawn']) assert.doesNotMatch(`${part(id).name.join(' ')} ${part(id).title}`, /emulated/i, id)
  // the parts of the two chips, and the chips, say in full what is emulated
  for (const p of PARTS) if (p.chip || p.dchip || ['chip', 'displayChip'].includes(p.id)) assert.match(p.title, /^Emulated STM32F103/, p.id)
  // where the part on the wheel is only likely, or not known, the words say so
  for (const id of ['chip', 'displayChip', 'leds']) assert.match(part(id).name.join(' '), /[Ll]ikely/, id)
  // the light sensor's input is the scene's, set by the person; only its two levels are made up
  assert.match(part('light').name.join(' '), /from the Scene/); assert.match(part('light').about, /Scene panel/); assert.match(part('light').about, /0\.6 and 0\.05 .*made up/)
  assert.match(readFileSync(new URL('../app.js', import.meta.url), 'utf8'), /const daylight = [^\n]*dark \? 0\.05 : 0\.6/)
  for (const id of ['imu', 'strips']) assert.match(part(id).about, /not known/, id)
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

test('the phone: not connected unless the link to a real radio is on; then it is drawn as what it is, real and outside', () => {
  const phone = part('phone'), line = LINKS.find(l => l.id === 'line1')
  assert.equal(as(phone, false), phone); assert.equal(as(line, false), line)
  assert.equal(as(part('program'), true), part('program'), 'nothing else changes with the link')
  const linked = as(phone, true), wire = as(line, true)
  assert.deepEqual([linked.id, linked.box, linked.kind], ['phone', phone.box, 'outside'])
  assert.match(KINDS.outside, /[Rr]eal.*outside the simulator/)
  // honest about whose it is: the radio is this computer's, the app is the phone's own, and neither is simulated
  assert.match(linked.about, /this computer's (own )?Bluetooth radio/); assert.match(linked.about, /app.*not ours|not ours.*app/); assert.doesNotMatch(linked.about, /[Nn]ot connected/)
  assert.ok(linked.name.length <= 3 && linked.name.length === phone.name.length, 'as many lines, so that the drawing only changes their text')
  assert.deepEqual(linked.signals, ['radioIn', 'radioOut']); assert.deepEqual(wire.signals, ['serial1Out', 'radioIn']); assert.deepEqual([line.flow, wire.flow], ['one', 'both'], 'nothing answers on the line until the link is on')
  assert.match(wire.about, /bridge/); assert.doesNotMatch(wire.about, /nothing is connected/)
  for (const item of [linked, wire]) { assert.ok(item.about.length <= 420, `${item.id}: ${item.about.length}`); for (const name of [...item.signals ?? [], ...item.also ?? []]) assert.ok(SIGNALS[name], name) }
  // only these two have another face
  assert.deepEqual([...PARTS, ...LINKS].filter(i => i.linked).map(i => i.id).sort(), ['line1', 'phone'])
  // the worker counts the two signals itself, where the link is
  const worker = readFileSync(new URL('../worker.js', import.meta.url), 'utf8')
  assert.match(worker, /note: \(name, by\) => counters\.note\(name, by\)/)
  // and the settings panel's two; both writers have the one queue, and there is no bridge but the link's
  assert.match(worker, /inbox\.put\(bytes\); counters\.note\('settingsSent', bytes\.length\)/); assert.match(worker, /counters\.note\('settingsRead'\)/)
  assert.match(worker, /new Link\(\{[^\n]*\binbox\b/); assert.doesNotMatch(worker, /bridge\.js|\.phone\(/)
})
