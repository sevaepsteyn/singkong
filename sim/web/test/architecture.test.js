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
import { KINDS, PARTS, LINKS, SIGNALS, shows, anchor, route, drawn, heads, HEAD, trace, facts, shown, thresholds, as, ways, aside, pace, crossing, pinsOf, plainPins, reading, PITCH } from '../architecture.js'
import { LAYOUTS, START } from '../layouts.js'
import { COUNTS, LEVELS } from '../counters.js'
import { Activity } from '../activity.js'
import { Board } from '../../engine/board.js'
import { display } from '../../engine/displaychip.js'
import { Display, connect as show, message } from '../../engine/display.js'
import { Drive, Roller } from '../../engine/drive.js'
import { Motor, Battery, S16 } from '../../engine/motor.js'

const WAYS = ['model', 'real']
const parts = way => PARTS.filter(p => shows(p, way)), links = way => LINKS.filter(l => shows(l, way))
const frames = PARTS.filter(p => p.frame)
// Every picture there is: each layout in both ways of drawing the display, with its own parts and links in their places
const PICTURES = Object.entries(LAYOUTS).flatMap(([layout, { view, parts, links }]) => WAYS.map(way => ({
  name: `${layout}, ${way}`, way, view, all: links, parts: parts.filter(p => shows(p, way)), links: links.filter(l => shows(l, way)), frames: parts.filter(p => p.frame && shows(p, way)), part: id => parts.find(p => p.id === id) })))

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
  // the module is not there
  assert.deepEqual([part('phone').kind, part('phone').name[1], part('phone').signals], ['absent', 'not connected', undefined]); assert.match(part('phone').about, /unless the phone link .* is on/)
  const link = id => LINKS.find(l => l.id === id)
  // the Wheel settings panel is no part of a wheel, so it is not drawn (the owner's word). What it does is said at the parts it uses
  for (const item of [...PARTS, ...LINKS]) assert.ok(!['settings', 'commands', 'remembered', 'kept'].includes(item.id) && !/^Wheel settings/.test(item.name ?? ''), item.id)
  assert.deepEqual([part('serial1').also, part('ram').also, part('flash').also], [['settingsSent'], ['settingsRead'], ['settingsFlashRead']])
  assert.ok(part('flash').signals.includes('odometerSet')); assert.match(part('serial1').about, /no Bluetooth module between/)
  assert.ok(!link('line1').signals.includes('serial1In'), 'what the panel sends does not light the line to the module')
})

test('flash and RAM are two parts of each chip, each with a card of its own; flash lights when it is written, and RAM says why it does not', () => {
  const shown = way => parts(way).filter(p => p.memory).map(p => [p.id, p.memory, p.store, p.name[0]])
  const own = [['flash', 'controller', 'flash', 'Flash'], ['ram', 'controller', 'ram', 'RAM'], ['memory', 'external', 'log', 'External flash:']]
  assert.deepEqual(shown('model'), own)
  assert.deepEqual(shown('real').sort(), [...own, ['displayFlash', 'display', 'flash', 'Flash'], ['displayRam', 'display', 'ram', 'RAM']].sort())
  assert.deepEqual([part('flash').signals, part('displayFlash').signals], [['flashWrites', 'odometerSet'], ['displayFlashWrites']])
  for (const id of ['ram', 'displayRam']) { assert.equal(part(id).signals, undefined); assert.match(part(id).about, /never lights/) }
  assert.ok(!PARTS.some(p => p.name.includes('Memory')))
  // the chip beside them on the display's bus has a name of its own, so that it is not taken for the controller's flash
  assert.deepEqual([part('memory').name, part('memory').title, part('memory').kind], [['External flash:', 'emulated, 8 MB'], 'External flash', 'model'])
  for (const item of [...PARTS, ...LINKS]) assert.doesNotMatch(`${item.name} ${item.title} ${item.about}`, /memory chip/i, item.id)
})

test('the voice chip is a live part in both ways, fed by the pins or by the message; Find My is no part of this wheel', () => {
  const voice = part('voice'), link = id => LINKS.find(l => l.id === id)
  assert.deepEqual([voice.kind, voice.when, voice.signals], ['model', undefined, ['voiceMessages']]); assert.match(voice.name.join(' '), /stand-in/)
  assert.match(voice.about, /not known/); assert.match(voice.about, /none of the three firmwares/); assert.match(voice.about, /made up/)
  assert.deepEqual([link('voicePins').from[0], link('voicePins').when, link('voicePins').signals], ['displayPins', 'real', ['voicePulses']])
  assert.deepEqual([link('voiceTold').from[0], link('voiceTold').when, link('voiceTold').signals], ['display', 'model', ['voiceMessages']])
  // the S16 Pro has none (the owner's word): not in any name, and said once, at the pins that the program still drives
  const says = [...PARTS, ...LINKS].filter(item => /find my/i.test(`${item.name} ${item.title} ${item.about}`))
  assert.deepEqual(says.map(item => item.id), ['displayPins']); assert.match(part('displayPins').about, /A7 and A8.*has none.*lead nowhere/)
  // what the card and the box say
  const activity = new Activity({ thresholds: thresholds() }), say = (time, count, number) => activity.take({ time, counts: { voiceMessages: count }, levels: { voiceNumber: number }, last: {} }, time)
  say(0, 0, 0); assert.equal(reading(voice.readings[0], activity), 'none so far'); assert.ok(facts(voice, activity).includes('No message so far'))
  say(1, 1, 23); assert.equal(reading(voice.readings[0], activity), 'last: 23')
  assert.deepEqual(facts(voice, activity), ['1 message in this ride', 'Last number: 23, light on'])
  say(2, 3, 77); assert.deepEqual(facts(voice, activity), ['3 messages in this ride', 'Last number: 77'])
})

test('two batteries, each with its own pack and its own current; one that is taken out is drawn as not there, with its pack', async () => {
  const link = id => LINKS.find(l => l.id === id), activity = new Activity({ thresholds: thresholds() })
  for (const n of [3, 4]) {
    const battery = part(`battery${n}`), away = as(battery, false, true), pack = as(part(`pack${n}`), false, true)
    // with KingSong's battery program a pack is drawn as KingSong's, but one that is out is still drawn as not there
    assert.deepEqual([false, true].map(out => as(part(`pack${n}`), false, out, true).kind), ['kingsong', 'absent']); assert.equal(as(battery, false, false, true), battery)
    assert.deepEqual([battery.kind, battery.choice, away.kind, pack.kind], ['model', `battery${n}`, 'absent', 'absent']); assert.equal(as(battery, true, false), battery)
    assert.deepEqual([away.box, away.name.length], [battery.box, battery.name.length]); assert.ok(away.about.length <= 420 && pack.about.length <= 420); assert.deepEqual([away.signals, pack.signals], [[], []])
    assert.match(away.about, /range is half/); assert.match(pack.about, /27/)
  }
  // figures of KingSong's own program are the docs': the versions, the wait, what did not come, and that it was only run here
  const { ALONE } = await import('../batteryview.js'), said = ALONE.join(' '), page = doc('controller/reference.md').split('### Riding on one battery')[1].split('\n##')[0]
  for (const figure of ['34 to 37 s', '21 to 24 s', '100 s']) { assert.ok(said.includes(figure), figure); assert.ok(page.includes(figure), figure) }
  assert.match(said, /all 20 .*versions/); assert.match(said, /[Nn]o tilt-back/); assert.match(said, /[Nn]ot tried on a wheel/); assert.match(part('join').about, /made up/)
  // with one out, what it is joined by is dark, and the other's lines carry it all
  activity.take({ time: 0, counts: {}, levels: { amps: 5, main3: 0, fed3: 0, amps3: 0, main4: 5, fed4: 0, amps4: 5 }, last: {} }, 0)
  const lit = id => ways(link(id)).map(w => activity.glow(w.names, 0))
  assert.deepEqual([lit('current3'), lit('charge3'), lit('reported3'), lit('current4'), lit('reported4'), lit('current')], [[0, 0], [0], [0], [1, 0], [1], [1, 0]])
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
  const apart = (a, b) => a[0] + a[2] <= b[0] || b[0] + b[2] <= a[0] || a[1] + a[3] <= b[1] || b[1] + b[3] <= a[1]
  for (const { name, way, view, parts, part } of PICTURES) {
    const frame = part('chip'), second = part('displayChip')
    for (const p of parts) {
      const [x, y, wide, high] = p.box
      assert.ok(x >= view[0] && y >= view[1] && x + wide <= view[0] + view[2] && y + high <= view[1] + view[3], `${p.id}, ${name}`)
      if (p.chip && p !== frame || ['program', 'core', 'ram', 'plain'].includes(p.id)) assert.ok(inside([x, y], frame.box) && inside([x + wide, y + high], frame.box), `${p.id} is not inside the chip, ${name}`)
      // the emulated display stands in the second chip's room: that chip is not in the picture then
      if (p.dchip || ['displayProgram', 'displayCore', 'displayRam', 'display'].includes(p.id)) assert.ok(inside([x, y], second.box) && inside([x + wide, y + high], second.box), `${p.id} is not in the display chip's room, ${name}`)
      else if (p !== second) assert.ok(apart(p.box, second.box), `${p.id} lies on the display's chip, ${name}`)
    }
    for (const a of parts) for (const b of parts) if (a.id < b.id && !a.frame && !b.frame) assert.ok(apart(a.box, b.box), `${a.id} and ${b.id} overlap, ${name}`)
    assert.ok(apart(frame.box, second.box), name); assert.ok(way === 'model' || parts.includes(second))
  }
})

test('nothing moves when the display is changed: in each layout one view and one box for each part, and the emulated display and its screen lie where the display firmware and its screen do', () => {
  for (const [name, { view, parts, links }] of Object.entries(LAYOUTS)) {
    assert.equal(view.length, 4); assert.equal(new Set(parts.map(p => p.id)).size, parts.length, `${name}: a part has two places`)
    const boxes = way => Object.fromEntries(parts.filter(p => shows(p, way)).map(p => [p.id, p.box])), model = boxes('model'), real = boxes('real'), both = Object.keys(model).filter(id => real[id])
    assert.equal(both.length, PARTS.filter(p => !p.when).length); for (const id of both) assert.deepEqual(model[id], real[id], `${id}, ${name}`)
    assert.deepEqual([model.display, model.picture], [real.displayProgram, real.drawn], name)
    // what the display brings along is new parts only: each part and link of one way has the same words and signals in every layout
    assert.deepEqual([parts.map(p => p.id), links.map(l => l.id)], [PARTS.map(p => p.id), LINKS.map(l => l.id)], name)
  }
  // and no view hangs on the way the display is drawn
  assert.doesNotMatch(readFileSync(new URL('../drawing.js', import.meta.url), 'utf8').match(/\n  show\(variant\) \{[^]*?\n  \}/)[0], /view/i)
})

test('the new layout: inputs along the top, outputs along the bottom, the chips between them', () => {
  assert.equal(START, 'new'); assert.deepEqual(Object.keys(LAYOUTS), ['new', 'old'])
  const { parts } = LAYOUTS.new, box = id => parts.find(p => p.id === id).box, [, top, , high] = box('chip')
  for (const p of parts) if (p.kind === 'input') assert.ok(p.box[1] + p.box[3] < top, p.id)
  for (const id of ['motor', 'wheel', 'beeper', 'headlight', 'hold', 'leds', 'strips', 'drawn', 'picture']) assert.ok(box(id)[1] > top + high, id)
  // the same choice has as much room for its words in every layout
  for (const { parts } of Object.values(LAYOUTS)) for (const p of parts) if (p.choice) assert.equal(p.box[2], part(p.id).box[2], p.id)
})

test('the drawing: each name fits its box at the size it is drawn', () => {
  for (const p of Object.values(LAYOUTS).flatMap(layout => layout.parts)) if (!p.frame) {
    for (const line of p.name) assert.ok(line.length * 5.9 <= p.box[2] - 6, `${p.id}: "${line}" is too long for ${p.box[2]}`)
    assert.ok((p.name.length + (p.readings?.length ?? 0)) * 13 <= p.box[3] - 4, `${p.id}: too many lines`)
  }
})

// ---- the chips as packages ----
const doc = name => readFileSync(new URL(`../../../docs/${name}`, import.meta.url), 'utf8')

test('honest: every line between the inside of a chip and the outside leaves by pins, and those that do not are no wires of the wheel', () => {
  const none = []
  for (const { links, frames } of PICTURES) for (const chip of frames) for (const l of links) {
    const at = crossing(l, chip)
    if (!at) { assert.equal(l.pins?.[chip.id], undefined, `${l.id} has pins on a chip it does not leave`); continue }
    if (!l.pins?.[chip.id]) none.push(l.id)
  }
  // the listening model hears the pin that is drawn for the display's bus
  assert.deepEqual([...new Set(none)].sort(), ['tap'])
  for (const { way, part, all } of PICTURES) if (way === 'real') {
    const line = all.find(l => l.id === 'tap'), tap = crossing(line, part('chip')), heard = pinsOf(part('chip'), 'real', all).filter(pin => pin.link === line.shares)
    assert.ok(heard.some(pin => pin.name === 'PB5' && Math.abs(pin.x - tap.x) < 0.5 && Math.abs(pin.y - tap.y) < 0.5))
  }
})

test('honest: every pin named on a chip is one that the docs give for that part, and is named once', () => {
  const board = doc('controller/reference.md').split('## Board wiring')[1].split('\n## ')[0], shown = doc('display/reference.md')
  // the names in a text, with ranges such as PA9-PA11 written out
  const names = text => new Set([...text.matchAll(/P([A-D])(\d+)(?:-P\1(\d+))?/g)].flatMap(([, port, from, to = from]) => Array.from({ length: to - from + 1 }, (_, k) => `P${port}${Number(from) + k}`)))
  for (const { way, all, part } of PICTURES) for (const [chip, known] of [[part('chip'), names(board)], [part('displayChip'), names(shown)]]) {
    if (!shows(chip, way)) continue
    const pins = pinsOf(chip, way, all).map(pin => pin.name)
    assert.equal(new Set(pins).size, pins.length, `${chip.id}, ${way}`)
    for (const pin of pins) assert.ok(known.has(pin), `${chip.id}: the docs do not name ${pin}`)
  }
  // the rows of the docs' table, against the lines: the same pins for the same use
  const row = (start, at = 2) => names(board.split('\n').find(line => line.startsWith(start)).split('|')[at])
  const has = (id, set, chip = 'chip') => assert.deepEqual([...link(id).pins[chip]].sort(), [...set].sort(), id)
  has('pwm', row('| Timer 1 ')); has('hall', row('| Timer 3 ')); has('sensorBus', row('| SPI 1 ')); has('displayBus', row('| SPI 3 ')); has('displayWire', row('| SPI 3 '))
  has('line3', row('| Serial 3 ')); has('line4', row('| Serial 4 ')); assert.deepEqual(link('line1').pins.chip, ['PB6', 'PB7']); assert.match(link('line1').about, /B6 out, B7 in/)
  has('phases', ['PA1', 'PA2', 'PA3']); has('pressed', ['PC13']); has('lifting', ['PA11']); has('holding', ['PA12']); has('beeping', ['PB8']); has('lamp', ['PB9'])
  const corners = shown.split('\n').filter(line => /^\| (Top|Bottom) (left|right) \|/.test(line)).slice(0, 4).join()
  has('dots', names(corners), 'displayChip'); has('pulses', ['PB0', 'PA9', 'PA10', 'PA11'], 'displayChip'); has('sound', ['PA3'], 'displayChip'); has('voicePins', ['PA0', 'PA1'], 'displayChip'); has('displayWire', ['PB12', 'PB13', 'PB14', 'PB15'], 'displayChip')
})

test('the chips: pins lie on the edges and clear of each other, and the ones without a name between them', () => {
  for (const { name, way, all: links, frames } of PICTURES) for (const chip of frames) {
    const [left, top, wide, high] = chip.box, all = [...pinsOf(chip, way, links), ...plainPins(chip, way, links)]
    assert.ok(plainPins(chip, way, links).length > 20)
    for (const pin of all) {
      const at = { left: pin.x === left, right: pin.x === left + wide, top: pin.y === top, bottom: pin.y === top + high }[pin.side]
      assert.ok(at && pin.x >= left && pin.x <= left + wide && pin.y >= top && pin.y <= top + high, `${chip.id} ${pin.name}`)
    }
    for (const a of all) for (const b of all) if (a !== b) assert.ok(Math.hypot(a.x - b.x, a.y - b.y) >= PITCH * 0.7, `${chip.id}: ${a.name} and ${b.name} at ${a.x},${a.y}, ${name}`)
  }
  // that the package is only drawn, not known, is said where the chip is explained
  for (const chip of frames) assert.match(chip.about, /package, .*not known/)
})

// ---- what is written on the drawing ----
// Where a text lies, at the sizes style.css gives; wide: the most it may have to say
const lies = ([x, y, at], text, each = 5.4) => { const wide = text.length * each; return [at === 'end' ? x - wide : at === 'middle' ? x - wide / 2 : x, y - 8, wide, 10] }
const WIDEST = { serial1Out: '1,050 B/s', serial3Out: '240 B/s', serial3In: '240 B/s', serial4Out: '240 B/s', serial4In: '240 B/s', imuBytes: '30,000 B/s', displayBytes: '1,050 B/s', amps: '-100.0 A', fed3: '15.0 A', fed4: '15.0 A', torque: '-99.9 N·m', lean: 'lean -35.0°', tip: 'side -75.0°', headlight: '100 %' }
test('the drawing: labels and live numbers lie clear of the boxes and of each other', () => {
  const apart = (a, b) => a[0] + a[2] <= b[0] || b[0] + b[2] <= a[0] || a[1] + a[3] <= b[1] || b[1] + b[3] <= a[1]
  for (const { name: way, view, parts, links } of PICTURES) {
    const texts = links.flatMap(l => [...l.label ? [[`${l.id} label`, lies([l.label[0], l.label[1], l.label[3]], l.label[2])]] : [], ...(l.readings ?? []).map(r => [`${l.id} ${r.of}`, lies(r.at, (r.before ?? '') + (WIDEST[r.of[0]] ?? 'high'))])])
    for (const [name, at] of texts) {
      assert.ok(at[0] >= view[0] && at[0] + at[2] <= view[0] + view[2], `${name} leaves the picture, ${way}`)
      for (const p of parts) assert.ok(p.frame ? apart(at, p.box) : apart(at, p.box), `${name} lies on ${p.id}, ${way}`)
      for (const [other, there] of texts) if (other !== name) assert.ok(apart(at, there), `${name} lies on ${other}, ${way}`)
    }
  }
})

test('the live numbers: the ones asked for are on their boxes and lines, in units', () => {
  const activity = new Activity({ thresholds: thresholds() })
  assert.equal(reading(part('battery3').readings[0], activity), '')      // nothing is said before there is something to say
  const levels = { volts3: 83.7, amps3: 1.52, volts4: 83.66, amps4: -1.56, fed3: 2.1, fed4: 2.1, torque: -2.24, amps: -0.04, volts: 83.63, kmh: 9.53, headlight: 0.5, button: 0, lifted: 1, powered: 1, lean: 0.0524, chargeAmps: 4.21, plugged: 1, chargeStopped: 0 }
  activity.take({ time: 1, counts: { serial3Out: 0, serial3In: 0 }, levels, last: {} }, 0); activity.take({ time: 1.5, counts: { serial3Out: 24, serial3In: 120 }, levels, last: {} }, 0.5)
  const said = id => [...PARTS, ...LINKS].find(item => item.id === id).readings.map(r => reading(r, activity))
  assert.deepEqual([said('battery3'), said('battery4'), said('join')], [['83.7 V · 1.5 A'], ['83.7 V · -1.6 A'], ['83.6 V · 0.0 A']]); assert.deepEqual(said('wheel'), ['9.5 km/h · lean 3.0°']); assert.deepEqual(said('torque'), ['-2.2 N·m'])
  assert.deepEqual(said('current'), ['0.0 A']); assert.deepEqual([said('charge3'), said('charge4')], [['2.1 A'], ['2.1 A']]); assert.deepEqual(said('lamp'), ['50 %'])
  assert.deepEqual(said('line3'), ['← 48 B/s', '→ 240 B/s'])            // the pack is on the left of the chip
  assert.deepEqual([said('pressed'), said('lifting'), said('holding'), said('port')].flat(), ['PC13 low', 'PA11 high', 'PA12 high', 'PB12 high', 'PC1 low'])
  for (const item of [...PARTS, ...LINKS]) for (const r of item.readings ?? []) for (const name of r.of) assert.ok([...item.signals ?? [], ...item.also ?? []].includes(name), `${item.id}: ${name} is on the drawing but not in its words`)
})

// ---- light, each way by itself ----
test('ways, honest: a link both ways is lit each way by what passes that way', () => {
  for (const item of [...LINKS, as(link('line1'), true)]) {
    const all = ways(item)
    assert.equal(all.length, item.flow === 'both' ? 2 : 1, item.id)
    assert.deepEqual(new Set(all.flatMap(w => w.names.map(n => n.replace(/[+-]$/, '')))), new Set(item.signals), item.id)
    if (item.flow === 'one') continue
    const chip = onChip(item.from[0]) ? 'from' : onChip(item.to[0]) ? 'to' : null
    if (!chip) continue
    for (const [k, names] of [item.out, item.back].entries()) for (const name of names) assert.ok(['both', (k === 0) === (chip === 'from') ? 'out' : 'in'].includes(PASSES[name]), `${item.id}: ${name} lights the wrong way`)
  }
  // between the models: current drawn from the battery is above zero, given back below (the bench above); torque goes to the wheel and speed comes back
  assert.deepEqual([link('current').from[0], link('current').out, link('current').back], ['join', ['amps+'], ['amps-']])
  for (const n of [3, 4]) assert.deepEqual([link(`current${n}`).from[0], link(`current${n}`).to[0], link(`current${n}`).out, link(`current${n}`).back], [`battery${n}`, 'join', [`main${n}+`], [`main${n}-`]])
  assert.deepEqual([link('torque').from[0], link('torque').out, link('torque').back], ['motor', ['torque'], ['kmh']])
  const activity = new Activity({ thresholds: thresholds() })
  activity.take({ time: 0, counts: {}, levels: { amps: -3 }, last: {} }, 0)
  assert.deepEqual(ways(link('current')).map(w => activity.glow(w.names, 0)), [0, 1]); assert.equal(activity.glow(['amps'], 0), 1)
  activity.take({ time: 0.1, counts: {}, levels: { amps: 0.01 }, last: {} }, 0.1)
  assert.equal(activity.glow(['amps-'], 5), 0); assert.equal(activity.glow(['amps+'], 5), 0)
})

test('ways: the two lie beside the line, on either side, and each ends at its own arrowhead', () => {
  assert.deepEqual(aside([[0, 0], [10, 0], [10, 20]], 2), [[0, -2], [12, -2], [12, 20]])        // right, then down: to the left of the way
  assert.deepEqual(aside([[0, 0], [10, 0], [20, 0]], 2), [[0, -2], [10, -2], [20, -2]])
  const [out, back] = ways(link('line3')), [from, to] = route(link('line3'))
  assert.ok(out.points[0][0] > out.points.at(-1)[0] && back.points[0][0] < back.points.at(-1)[0])
  assert.ok((out.points[0][1] - from[1]) * (back.points[0][1] - from[1]) < 0); assert.deepEqual([out.head[0], back.head[0]], [to, from])
})

test('pace: dashes run faster for more, never backwards, and within what the eye follows', () => {
  const activity = new Activity({ thresholds: thresholds() }), take = (time, serial3Out, amps) => activity.take({ time, counts: { serial3Out, phaseSamples: serial3Out * 1000 }, levels: { amps, driven: 1 }, last: {} }, time)
  take(0, 0, -3); take(1, 48, -3)
  const slow = pace(['serial3Out'], activity), fast = pace(['phaseSamples'], activity)
  assert.ok(Math.abs(slow - (12 + 14 * Math.log10(49))) < 1e-9); assert.ok(fast > slow && fast <= 90)
  const three = pace(['amps-'], activity); take(2, 48, -30); assert.ok(pace(['amps-'], activity) > three)
  assert.equal(pace(['driven'], activity), 12 + 14 * Math.log10(2)); assert.equal(pace([], activity), 12)
})

test('anchor gives a point on the named side of a box', () => {
  const box = { box: [10, 20, 100, 40] }
  assert.deepEqual(anchor(box, 'left'), [10, 40]); assert.deepEqual(anchor(box, 'right'), [110, 40])
  assert.deepEqual(anchor(box, 'top'), [60, 20]); assert.deepEqual(anchor(box, 'bottom', 0.25), [35, 60])
  assert.deepEqual(anchor(box, 'left', 1), [10, 60])
  assert.throws(() => anchor(box, 'middle'), RangeError)
})

test('the drawing: a line starts and ends on its boxes, bends only at right angles, and crosses no other box', () => {
  for (const { name: way, view, parts, links, part } of PICTURES) for (const link of links) {
    const points = route(link)
    assert.ok(points.length >= 2, `${link.id}, ${way}`)
    assert.deepEqual(points[0], anchor(part(link.from[0]), link.from[1], link.from[2])); assert.deepEqual(points.at(-1), anchor(part(link.to[0]), link.to[1], link.to[2]))
    for (let k = 1; k < points.length; k++) {
      const [ax, ay] = points[k - 1], [bx, by] = points[k]
      assert.ok(ax === bx || ay === by, `${link.id}: the piece from ${points[k - 1]} to ${points[k]} is slanted`)
      assert.ok(ax !== bx || ay !== by, `${link.id}: a piece of no length`)
      // walk along the piece: no point of it may lie inside a box, other than the two it joins at their edges
      const steps = Math.ceil(Math.hypot(bx - ax, by - ay) / 2)
      for (let s = 0; s <= steps; s++) {
        const at = [ax + (bx - ax) * s / steps, ay + (by - ay) * s / steps]
        for (const p of parts) if (!p.frame) assert.ok(!inside(at, p.box, 0.5), `${link.id} runs through ${p.id} at ${at}, ${way}`)
        assert.ok(at[0] >= view[0] && at[1] >= view[1], `${link.id} leaves the picture, ${way}`)
      }
    }
  }
})

// ---- which way things pass ----
const link = id => LINKS.find(l => l.id === id), worker = readFileSync(new URL('../worker.js', import.meta.url), 'utf8')
const onChip = id => Boolean(part(id).chip || part(id).dchip || id === 'plain')

// Which way each count or level passes, seen from the chip: worked out from what counters.js counts, not from the drawing
const PASSES = {
  serial1Out: 'out', serial1In: 'in', radioIn: 'in', serial3Out: 'out', serial3In: 'in', serial4Out: 'out', serial4In: 'in',
  imuBytes: 'both', displayBytes: 'both', otherBytes: 'both', externalReads: 'both', externalPrograms: 'out', displayMessages: 'out',
  phaseSamples: 'in', batterySamples: 'in', chargeSamples: 'in', lightSamples: 'in', fixedSamples: 'in', micSamples: 'in',
  voicePulses: 'out', hallEdges: 'in', button: 'in', lifted: 'in', plugged: 'in',
  driven: 'out', powered: 'out', beeps: 'out', headlight: 'out', chargeStopped: 'out', screenEdges: 'out', stripRounds: 'out',
}
// The links between two models of ours, which no chip is part of: each is checked against the engine or the worker below
const BETWEEN = { voiceTold: 'one', told: 'one', words: 'one', lit: 'one', colours: 'one', charge3: 'one', charge4: 'one', reported3: 'one', reported4: 'one', current3: 'both', current4: 'both', current: 'both', torque: 'both', motion: 'one', leaning: 'one', road: 'one' }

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

test('arrows, honest: a sensor, a button and a fixed level only send; a converter, the page and the lights only receive', () => {
  for (const l of LINKS) {
    const [from, to] = [part(l.from[0]), part(l.to[0])]
    if ([from, to].some(p => p.chip?.includes('converter1') || p.dchip?.includes('converter'))) assert.ok(l.flow === 'one' && [to.chip, to.dchip].flat().some(n => /^converter/.test(n)), l.id)
    for (const id of ['lean', 'button', 'lift', 'light', 'fixed', 'microphone']) { assert.notEqual(to.id, id, l.id); if (from.id === id) assert.equal(l.flow, 'one', l.id) }
    for (const id of ['picture', 'drawn', 'voice', 'beeper', 'headlight', 'hold', 'leds', 'suspension']) if ([from.id, to.id].includes(id) && !(id === 'leds' && l.id === 'lit')) assert.ok(to.id === id && l.flow === 'one', `${l.id}, ${id}`)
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
    const pins = l.pins.chip.map(pin => pin.slice(1)), goesIn = pins.some(p => outside.has(p)), goesOut = pins.some(p => read.has(p) && !outside.has(p))
    assert.ok(goesIn || goesOut, l.id)
    assert.equal(l.flow, goesIn && goesOut ? 'both' : 'one', l.id)
    if (l.flow === 'one') assert.equal(l.to[0] === 'pins', goesIn, l.id)
  }
  assert.equal(link('port').flow, 'both')
})

test('arrows, honest: the motion sensor, the display and the external flash answer on their buses, each only while it is selected', () => {
  const board = new Board(new Uint8Array(64)), { sensor, parts } = board.machine
  sensor.select(0); parts.spi1.exchange(0x80 | 0x75)
  assert.equal(parts.spi1.exchange(0), 0x47); assert.equal(link('sensorBus').flow, 'both')
  const model = show(board, new Display()), send = bytes => { const back = bytes.map(byte => parts.spi3.exchange(byte)); model.select(1); return back }
  const answers = level => { model.select(0); send(message([0x23])); model.select(level); return send(new Array(21).fill(0)) }
  assert.ok(answers(0).some(byte => byte !== 0), 'the display answers while it is selected'); assert.equal(link('displayBus').flow, 'both')
  assert.ok(answers(1).every(byte => byte === 0), 'nothing answers while it is not')
  board.external.select(0); for (const byte of [0x90, 0, 0, 0]) board.external.exchange(byte)
  assert.equal(board.external.exchange(0xFF), 0xEF); assert.equal(link('memoryBus').flow, 'both')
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
  assert.ok(charged.battery.charge > 0.5); for (const n of [3, 4]) assert.equal(link(`charge${n}`).to[0], `battery${n}`)
  // the models set the converter inputs
  for (const n of [0, 1, 2, 3, 9, 10]) assert.equal(typeof charged.analog[n], 'number', `input ${n}`)
})

test('arrows, honest: the settings are only read from memory: nothing in store.js writes, and it is given the board to look at', () => {
  const store = readFileSync(new URL('../store.js', import.meta.url), 'utf8')
  assert.doesNotMatch(store, /core\.write|\.program\(|\.phone\(|\.feed\(/); assert.match(worker, /store\.read\(board\)/)
  // the one thing the page writes past the program is the odometer, into flash and nowhere else, and that is what lights the line's other way
  const odometer = readFileSync(new URL('../odometer.js', import.meta.url), 'utf8')
  assert.deepEqual(odometer.match(/core\.(write|load)\w*\([^)]*\)/g), ['core.load(pair, pages)']); assert.match(worker, /memories\.wound\(ridden\); counters\.note\('odometerSet'\)/)
})

test('arrows, honest: the worker gives the packs the battery\'s state and the suspension the wheel\'s place, and takes nothing back', () => {
  assert.match(worker, /of battery\.shown\.entries\(\)\) packs\[3 \+ n\]\.reads\(volts, amps, level\)/); for (const n of [3, 4]) assert.deepEqual([link(`reported${n}`).from[0], link(`reported${n}`).to[0]], [`battery${n}`, `pack${n}`])
  assert.match(worker, /suspension\.step\([^\n]*wheel\.place/); assert.doesNotMatch(worker, /(wheel|drive|board)\.\w+ = [^;\n]*suspension/)
  assert.match(worker, /wheel\.asked = data\.lean/)
})

test('arrows: a head lies on each receiving end, its point on the box, and the line stops inside it', () => {
  for (const l of Object.values(LAYOUTS).flatMap(layout => layout.links)) {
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
  for (const id of ['motor', 'battery3', 'battery4', 'join', 'wheel', 'suspension', 'charger', 'lean', 'light', 'fixed', 'microphone', 'picture', 'drawn']) assert.doesNotMatch(`${part(id).name.join(' ')} ${part(id).title}`, /emulated/i, id)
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
  assert.match(worker, /inbox\.put\(bytes\); counters\.note\('settingsSent', bytes\.length\)/); assert.match(worker, /store\.known\) counters\.note\(board\.powered \? 'settingsRead' : 'settingsFlashRead'\)/)
  assert.match(worker, /new Link\(\{[^\n]*\binbox\b/); assert.doesNotMatch(worker, /bridge\.js|\.phone\(/)
})
