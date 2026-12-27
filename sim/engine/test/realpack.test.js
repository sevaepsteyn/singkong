// KingSong's battery program 2.19 with a battery chip and cells around it (realpack.js): what it reads, what it reports for each fault
// that is caused in the cells, the current or the temperatures, and what it switches; then on the controller's own line.
// Checked against: the replies recorded from single functions of the program (pack-frames.json), our small Pack with the same cells
// (pack.js), and the times and limits written down from reading the program (docs/bms/overview.md).
// Needs the battery files; the last tests need the decrypted controller files too. Run: node --test sim/engine/test/realpack.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { HZ } from '../batterychip.js'
import { realPack, join, pair } from '../realpack.js'
import { Pack, connect } from '../pack.js'
import { Board } from '../board.js'
import { Rig } from '../rig.js'
import { files as controllers, pick, skip as noControllers, names, value } from './versions.js'
import { prepared } from './made.js'

const FOLDER = new URL('../../../firmware/bms/', import.meta.url)
const files = existsSync(FOLDER) ? readdirSync(FOLDER).filter(f => f.endsWith('.bin')) : []
const program = files.find(f => f.includes('_v219_')), boot = files.find(f => f.includes('Boot'))
const skip = !(program && boot) && 'needs the battery files'
const load = name => readFileSync(new URL(name, FOLDER))
const recorded = JSON.parse(readFileSync(new URL('pack-frames.json', import.meta.url)))
const run = (pack, seconds) => pack.machine.run(Math.round(seconds * HZ / 2))

// A pack that has been awake for 15 s, at 80 % unless told otherwise, so that its output is on
function awake(change = () => {}, image = load(program)) {
  const pack = realPack(image, { below: load(boot) }); pack.cells.charge.fill(0.8); pack.log = []
  pack.chip.changed = () => pack.log.push([pack.machine.seconds, pack.chip.output, pack.chip.charge])
  change(pack); run(pack, 15)
  return pack
}

// Ask it something on its fast line; its answer as text without the end. In a status request the controller also says whether the wheel
// is at rest: a second byte of data, 01, means that it is; without it the pack takes the wheel to be in use for the next 250 s
function ask(pack, command, rest = true) {
  const body = `250146${command}${command === '44' && rest ? 'C0040101' : 'E00201'}`, sum = [...Buffer.from(body)].reduce((a, b) => a + b, 0), out = [], { serial1 } = pack.machine.parts
  serial1.sent = b => out.push(b)
  serial1.feed([...Buffer.from(`~${body}${(-sum & 0xFFFF).toString(16).toUpperCase().padStart(4, '0')}\r`)]); run(pack, 0.1)
  return Buffer.from(out).toString().trimEnd()
}
// The two bytes with the cut-off faults, 35 and 36 of the status data
const faults = text => [35, 36].map(n => parseInt(text.slice(13 + 2 * n, 15 + 2 * n), 16))
const expected = (...list) => list.map(name => faults(recorded.status[name])).reduce((a, b) => a.map((v, i) => v | b[i]), [0, 0])

test('2.19 reads the cells, the temperatures, the current and the charge, and reports them as our small pack with the same cells does', { skip }, () => {
  const pack = realPack(load(program), { below: load(boot) }), cells = Array.from({ length: 20 }, (_, n) => 3.9 + n * 0.005)
  cells.forEach((v, n) => pack.cells.set(n, v)); pack.chip.carry(3); run(pack, 15)
  run(pack, 45)
  const real = ask(pack, '42'), under = cells.map(v => v - 3 * 0.012), ours = Buffer.from(new Pack({ cells: under }).measurements()).toString()
  const words = (text, from, count) => Array.from({ length: count }, (_, n) => parseInt(text.slice(from + 4 * n, from + 4 + 4 * n), 16))
  assert.equal(real.slice(0, 19), ours.slice(0, 19)); assert.equal(real.length, ours.length - 1)
  // 3 A for 60 s are 50 mAh, a two-hundredth of the charge: 6 mV less at the end
  words(real, 19, 20).forEach((mv, n) => assert.ok(mv - under[n] * 1000 <= 1 && mv - under[n] * 1000 >= -8, `cell ${n + 1}: ${mv} mV, not ${under[n] * 1000}`))
  assert.equal(real.slice(99, 101), '08')
  for (const t of words(real, 101, 3)) assert.ok(Math.abs(t - 2980) <= 10, `${t} tenths of a kelvin at 25 degrees C`)           // the program's table has whole degrees, and 273 for zero
  const [amps, volts] = words(real, 133, 2)
  assert.equal(amps << 16 >> 16, -300, 'hundredths of an ampere; negative while current flows out')
  assert.ok(Math.abs(volts - 100 * under.reduce((a, b) => a + b, 0)) <= 14, `${volts}`)
  assert.equal(pack.machine.core.read32(0x200005F0), pack.machine.core.read32(0x200005F8))                                       // its own counts: readings tried, readings with every check byte right
})

// Byte 39 of the status data: bit 0 the charge switch and bit 1 the output switch do not do as they are told, bit 3 the electronics' supply (2.19, 08011148)
const odd = text => parseInt(text.slice(13 + 2 * 39, 15 + 2 * 39), 16)

test('a switch that does not follow: a voltage below 8 V while it is on, or above 6 V while it is off, is reported after 25 s', { skip }, () => {
  const stuck = (input, level) => { const pack = awake(); pack.machine.analog[input] = level; run(pack, 24); const early = odd(ask(pack, '44')); run(pack, 3); return [early, odd(ask(pack, '44'))] }
  assert.deepEqual(stuck(26, 0), [0, 2]); assert.deepEqual(stuck(0, 0.6), [0, 1])                                // 0.6 x 4096 x 16 / 54 = 728: 7.3 V, with charging off
})

test('a charger at the pack: charging goes on within 2 s, and nothing is reported in the next 40', { skip }, () => {
  const pack = awake(); pack.log.length = 0; pack.plug(true); run(pack, 2); assert.equal(pack.chip.charge, true); pack.chip.carry(-2.5); run(pack, 40)
  assert.deepEqual([...faults(ask(pack, '44')), odd(ask(pack, '44'))], [0, 0, 0]); assert.equal(pack.chip.charge, true)
})

test('a healthy pack: no fault, the output goes on by itself 13 s after power-on, charging stays off', { skip }, () => {
  const pack = awake(); run(pack, 60); assert.equal(odd(ask(pack, '44')), 0)
  assert.deepEqual(faults(ask(pack, '44')), [0, 0])
  assert.equal(pack.log.length, 1); assert.ok(Math.abs(pack.log[0][0] - 12.9) < 0.2); assert.deepEqual(pack.log[0].slice(1), [true, false])
})

// name, what is done to the pack, how long the program takes to set the flag at least and at most, the flags, and whether the output goes off.
// The limits and times are those of docs/bms/overview.md, section 3; the output follows about 1.75 s later (section 4). To the 10 s of the cell
// checks comes the time until the program's own figure for the cell has passed the limit: about 1.6 times a second it moves a fifth
// of the way to the new reading (0800a200). From 3.96 V: to below 2.5 V with a cell at 2.4 V, 13 steps, 8 s; to above 4.3 V at 4.33 V, 12 steps, 7.5 s;
// all at 2.45 V, 16 steps, 10 s
const CASES = [
  ['a cell at 2.4 V', p => p.cells.set(5, 2.4), 18, 21, ['cell voltage low'], false],
  ['a cell at 4.33 V', p => p.cells.set(5, 4.33), 17.5, 20.5, ['cell voltage high'], false],
  ['every cell at 2.45 V', p => p.cells.charge.fill((2.45 - 3) / 1.2), 20, 23, ['cell voltage low', 'pack voltage low'], false],
  ['every cell at 4.27 V', p => p.cells.charge.fill(1.27 / 1.2), 1, 3, ['pack voltage high'], false],
  ['45 A out', p => p.chip.carry(45), 2, 3.5, ['discharge current'], true],
  ['12 A in', p => p.chip.carry(-12), 3.5, 5, ['charge current'], false],
  ['the first sensor at 68 degrees', p => { p.chip.celsius[0] = 68 }, 12, 15, ['hot while discharging'], true],
  ['every sensor at -25 degrees', p => p.chip.celsius.fill(-25), 12, 15, ['cold while discharging'], true],
]
for (const [name, cause, least, most, flags, off] of CASES) {
  test(`${name}: the program finds it by itself and reports ${flags.join(' and ')}${off ? ', then switches the output off' : '; the output stays on'}`, { skip }, () => {
    const pack = awake(); cause(pack)
    const begun = pack.machine.seconds; pack.log.length = 0
    let after = null
    while (after === null && pack.machine.seconds < begun + 25) { run(pack, 0.1); const now = faults(ask(pack, '44')); if (expected(...flags).every((v, i) => (now[i] & v) === v)) after = pack.machine.seconds - begun }
    assert.ok(after >= least && after <= most, `after ${after} s`)
    run(pack, 5); const last = faults(ask(pack, '44')); assert.deepEqual(last, expected(...flags))
    if (!off) return assert.deepEqual(pack.log, [])
    assert.equal(pack.chip.output, false); const wait = pack.log[0][0] - begun - after; assert.ok(wait > 1 && wait < 2.5, `output off ${wait} s later`)
  })
}

test('150 A out: the battery chip cuts by itself within a tenth of a second, and the program reports that', { skip }, () => {
  const pack = awake(), begun = pack.machine.seconds; pack.log.length = 0
  pack.chip.changed = () => { pack.log.push(pack.machine.seconds - begun); if (!pack.chip.output) pack.chip.carry(0) }                   // no switch, no current
  pack.chip.carry(150); run(pack, 1)
  assert.ok(pack.log[0] > 0.06 && pack.log[0] < 0.1, `${pack.log[0]}`); assert.equal(pack.chip.output, false)
  assert.deepEqual(faults(ask(pack, '44')), expected('battery chip cut-off 1'))
})

test('balancing: only cells above 3.6 V and well above the average are drained, for 6 s in every 16', { skip }, () => {
  const pack = awake(p => { p.cells.charge.fill(0.7); p.cells.set(2, 3.95); p.cells.set(17, 3.93) }), seen = []
  for (let i = 0; i < 640; i++) { run(pack, 0.05); seen.push(pack.chip.drain) }                                                          // 32 s: two rounds
  assert.deepEqual([...new Set(seen)].sort((a, b) => a - b), [0, 1 << 2 | 1 << 17])
  const share = seen.filter(d => d).length / seen.length; assert.ok(share > 0.3 && share < 0.45, `${share}`)
  assert.ok(pack.cells.volts(2) < 3.95 && pack.cells.volts(3) > 3.8399, `${pack.cells.volts(2)}`)
})

test('when the battery chip falls silent the program keeps the last readings, and its own count shows the lost ones', { skip }, () => {
  const pack = awake(), { core } = pack.machine, lost = () => core.read32(0x200005F0) - core.read32(0x200005F8)
  assert.equal(lost(), 0); pack.chip.address = 0x50; run(pack, 10)
  assert.ok(lost() > 50, `${lost()}`); assert.equal(ask(pack, '42').slice(19, 23), '0F78')                                               // 3,960 mV
})

test('the bus in the pack has the battery chip\'s own limit for a transfer, 64 ms (datasheet [17])', { skip }, () => {
  assert.equal(realPack(load(program), { below: load(boot) }).wire.limit / HZ, 0.064)
})

// ---- on the controller's line ----------------------------------------------------------------------------------------
const wired = skip || noControllers

// Controller 2.55 with a real pack on line 3 and our small pack on line 4, switched on. change(pack): done 4 s after that; then `more` seconds
function ride(change = null, more = 0) {
  const file = controllers.at(-1), board = new Board(prepared(file).flash), named = names(file), v = name => value(board.machine, named, name)
  const pack = awake(), rig = new Rig(), asked = [], answered = []
  rig.add(board.machine); const wire = join(rig, board, 3, pack); connect(board, 4, new Pack())
  wire.watch = (direction, byte) => (direction ? answered : asked).push(byte)
  board.hall(1, 0, 1); board.button(true); rig.run(1.5); board.button(false); rig.run(2.5)
  const now = () => ({ motionstep: v('motionstep'), warnings: v('allwarnbit') >>> 0 }), before = now()
  if (change) { change(pack); rig.run(more) }
  return { before, after: now(), use: [...new Set(Buffer.from(asked).toString().split('\r').filter(m => m.includes('~25014644')))], wire, pack, stopped: board.machine.stopped ?? pack.machine.stopped, asked: Buffer.from(asked).toString(), answered: Buffer.from(answered).toString() }
}

test('controller 2.55 asks the real pack for all four messages, takes its answers, and stands ready with no warning', { skip: wired }, () => {
  const r = ride()
  assert.deepEqual([r.stopped, r.before], [null, { motionstep: 4, warnings: 0 }])
  for (const [command, [request]] of Object.entries(recorded.requests)) {
    const asked = r.asked.split(request.slice(0, 9)).length - 1, answered = r.answered.split(`~250146${command}`).length - 1
    assert.ok(asked >= 1 && Math.abs(asked - answered) <= 1, `${command}: asked ${asked}, answered ${answered}`)
  }
  // While it starts the wheel says that it is in use; then, standing, that it is at rest
  assert.deepEqual(r.use, ['~25014644C0040100FCCE', '~25014644C0040101FCCD'])
  assert.equal(r.wire.garbled[0], 60); assert.equal(r.wire.garbled[1], 0)                                                                   // the controller's first 60 bytes go out at 9,600 baud
  assert.ok(r.answered.includes('KSS16+A-3062-2.19'.split('').map(c => c.charCodeAt(0).toString(16).toUpperCase()).join('')))
})

test('an empty cell in the real pack: the program finds it in about 20 s, and the controller tilts the pedals back', { skip: wired }, () => {
  const r = ride(pack => pack.cells.set(5, 2.4), 22)
  assert.equal(r.stopped, null); assert.equal(r.after.motionstep, 7); assert.notEqual(r.after.warnings, 0); assert.equal(r.pack.chip.output, true)
})

test('a hot real pack: the controller warns and leaves the pedals level', { skip: wired }, () => {
  const r = ride(pack => pack.chip.celsius.fill(68), 17)
  assert.equal(r.stopped, null); assert.equal(r.after.motionstep, 4); assert.notEqual(r.after.warnings, 0)
})

test('while the controller says that the wheel is in use, too much current does not switch the output off; at rest it does', { skip }, () => {
  const pack = awake(); pack.log.length = 0; pack.chip.carry(45)
  for (let i = 0; i < 15; i++) { run(pack, 1); assert.deepEqual(faults(ask(pack, '44', false)), i < 3 ? faults(ask(pack, '44', false)) : expected('discharge current')) }
  assert.deepEqual(pack.log, []); ask(pack, '44', true); run(pack, 3); assert.equal(pack.chip.output, false)
})

test('a pack left alone counts towards its sleep, four times a second, only while pins PA03 and PC10 are both high', { skip }, () => {
  for (const [a3, c10, counts] of [[1, 1, true], [0, 1, false], [1, 0, false]]) {
    const pack = awake(p => { p.machine.parts.pins.drive('A', 3, a3); p.machine.parts.pins.drive('C', 10, c10) }), idle = () => pack.machine.core.read8(0x20001851)       // its count, 0800c36c
    const before = idle(); run(pack, 10); if (counts) assert.ok(Math.abs(idle() - before - 40) <= 2, `${before} to ${idle()}`); else assert.ok(idle() <= 1)
  }
})

// 2.14, 2.17 to 2.19, 3.14 and 3.16 to 3.18 have code for this battery chip (docs/bms/chips.md). 2.19 is last, as it is the one that runs unless KS_VERSIONS asks for more
const EIGHT = ['KSS16+A_afe_v214_id945', 'KSS16+A_v217_id1012', 'KSS16+A_v218_id1032', 'KSS16BA_Working_powe_v314_id970', 'KSS16+B_Temp4_v316_id997', 'KSS16+B_Temp2_v317_id1025', 'KSS16+B_Temp1_2_v318_id1041', 'KSS16+A_v219_id1049']
test('the programs that know this battery chip read the cells, set the same limits in it and switch the output on', { skip: skip || !EIGHT.every(name => files.includes(`${name}.bin`)) && 'needs the battery files' }, () => {
  for (const name of pick(EIGHT)) {
    const pack = awake(p => p.cells.set(5, 3.7), load(`${name}.bin`)), reply = ask(pack, '42')
    assert.equal(parseInt(reply.slice(39, 43), 16), 3700, name); assert.equal(pack.chip.output, true, name); assert.equal(pack.chip.charge, false, name)
    assert.deepEqual([0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63].map(at => pack.chip.read(at)), [0x59, 0x4A, 0x12, 0xFF, 0x54, 0x3F], name)
  }
})

test('a pack starts in the bootloader, which gives its version, 28, and passes on to the program', { skip }, () => {
  const pack = realPack(load(program), { below: load(boot) }), sent = []; pack.machine.parts.serial1.sent = b => sent.push(b); assert.ok(pack.machine.core.r[15] < 0x08003000)
  run(pack, 1); assert.ok(Buffer.from(sent).toString().includes('Ver=1c')); assert.ok(ask(pack, 'C1').startsWith('~250146C1'))
})

test('two packs on one slow line: the first passes on what is for pack 2, with A5 before it, and the answer comes back with AA before it', { skip }, () => {
  const first = awake(), second = awake(p => p.cells.set(0, 3.7)), rig = new Rig(), out = [], line = [[], []]
  rig.add(first.machine); rig.add(second.machine); const wire = pair(rig, first, second); wire.watch = (way, byte) => line[way].push(byte); first.machine.parts.serial1.sent = b => out.push(b)
  const body = '25024642E00202', sum = [...Buffer.from(body)].reduce((a, b) => a + b, 0), request = `~${body}${(-sum & 0xFFFF).toString(16).toUpperCase()}\r`
  first.machine.parts.serial1.feed([...Buffer.from(request)]); rig.run(1)
  assert.deepEqual(line[0], [0xA5, ...Buffer.from(request)]); assert.equal(line[1][0], 0xAA); const answer = Buffer.from(out).toString('latin1')
  assert.equal(answer.slice(0, 9), '~25024642'); assert.equal(answer.slice(19, 23), '0E74'); assert.deepEqual(wire.garbled, [0, 0])                       // 3,700 mV: the second's cell 1
})
