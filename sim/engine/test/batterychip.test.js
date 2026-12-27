// KingSong's battery program on its simulated chip (batterychip.js), from power-on, with every device around the chip silent.
// Compared with test/battery-boot.json: the same program in Unicorn on the boot probe's chip (sim/battery_boot.py). The two chips were
// written apart: the probe answers at once and has no manual behind it, the engine's parts take the time the sister chips' manual gives.
// Needs the battery files (firmware/bms).
import test from 'node:test'
import assert from 'node:assert/strict'
import { createHash } from 'node:crypto'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { battery, BASE, BOOT, HZ, SOURCES } from '../batterychip.js'

const FOLDER = new URL('../../../firmware/bms/', import.meta.url)
const files = existsSync(FOLDER) ? readdirSync(FOLDER).filter(f => f.endsWith('.bin')) : []
const program = files.find(f => f.includes('_v219_')), boot = files.find(f => f.includes('Boot'))
const skip = !(program && boot) && 'needs the battery files'
const load = name => readFileSync(new URL(name, FOLDER))
const kept = JSON.parse(readFileSync(new URL('battery-boot.json', import.meta.url)))
// The program with nothing around its chip, as in the probe: there every pin reads 0, a pull-up or not. It matters for PD04, by which
// the program tells its two kinds of cell monitor apart
function start(more = {}) {
  const m = battery(load(program), { below: load(boot), ...more })
  for (const name of kept.read) m.parts.pins.drive(name[1], Number(name.slice(2)), 0)
  return m
}
const run = (machine, seconds) => machine.run(Math.round(seconds * HZ / machine.cycles))

// A request with its checksum, as bytes
function request(command, pack = 1) {
  const body = `250${pack}46${command}E00201`, sum = [...body].reduce((a, c) => a + c.charCodeAt(0), 0)
  return [...Buffer.from(`~${body}${(-sum & 0xFFFF).toString(16).toUpperCase().padStart(4, '0')}\r`)]
}

test('2.19 starts, sets its pins and serial lines up as in the probe, and saves the same settings', { skip }, () => {
  const m = start(); run(m, 2)
  const { pins, serial0, serial1, interrupts, flash, data, timer, transfers } = m.parts
  assert.equal(m.stopped, null); assert.equal(flash.refused, 0)
  assert.equal(m.core.read32(0x20000858), HZ); assert.equal(m.system.read(0xE000E014, 4), 47_999)          // the clock the program works out, and its 1 ms tick
  assert.deepEqual([serial0, serial1].map(s => Math.round(HZ * 10 / s.byteTime)), kept.speeds)
  for (const [name, mode] of Object.entries(kept.pins)) {
    const port = name[1], pin = Number(name.slice(2)), bit = o => pins.read(0x40040000 + o + 'ABCD...H'.indexOf(port) * 2, 2) >> pin & 1
    const now = bit(0x50) && port !== 'H' ? 'analog' : bit(0x10) ? 'in' : bit(0x40) ? 'open-drain out' : 'out'
    assert.equal(now + (bit(0x20) ? '+pull-up' : ''), mode, name)
  }
  assert.equal(createHash('sha256').update(data.bytes).digest('hex'), kept.settings.sha256)
  assert.equal(data.bytes.filter(b => b !== 0xFF).length, kept.settings.bytes)
  assert.equal(timer.read(0x40042180 + 0x30, 2), 1)
  assert.ok(interrupts.counted[SOURCES.adc] > 300); assert.equal(m.taken[16 + SOURCES.adc], 0)                     // the converter's flag is polled
  assert.equal(transfers.moves, 0)
})

for (const [line, unit, pack, before] of [['fast', 1, 1, []], ['slow', 0, 2, [0xA5]]]) {
  test(`2.19 answers the four requests on the ${line} line as in the probe, a byte's time after another`, { skip }, () => {
    const m = start(), serial = m.parts[`serial${unit}`]; run(m, 1.5)
    for (const command of ['42', '44', 'C1', 'C2']) {
      const out = [], times = []
      serial.sent = b => { out.push(b); times.push(m.clock.now) }
      serial.feed([...before, ...request(command, pack)]); run(m, 0.5)
      assert.equal(Buffer.from(out).toString('hex'), kept[line][command], command)
      assert.ok(times.every((t, i) => i === 0 || t - times[i - 1] === serial.byteTime))
    }
    assert.equal(m.stopped, null)
  })
}

// How often each 512-byte page of flash is written while the machine runs, an erase counted as one write, as in the recording
function pages(machine, seconds) {
  const { flash } = machine.parts, program = flash.program.bind(flash), out = {}
  flash.program = (address, size, value) => { const page = (address & ~0x1FF).toString(16).padStart(8, '0'); out[page] = (out[page] ?? 0) + 1; return program(address, size, value) }
  run(machine, seconds); assert.equal(flash.refused, 0)
  return Object.fromEntries(Object.entries(out).sort())
}

test('it writes the same pages of flash as in the probe, at a first start and at a second one with both flashes kept', { skip }, () => {
  const first = start(); assert.deepEqual(pages(first, 1.5), kept.lives[0])
  const second = start({ data: first.parts.data.bytes })
  second.load(BOOT, Uint8Array.from({ length: 0x40000 }, (_, n) => first.core.read8(BOOT + n)))
  assert.deepEqual(pages(second, 1.5), kept.lives[1])
})

test('with its idle task held up the program is restarted by the watchdog', { skip }, () => {
  const m = start(); run(m, 1); assert.equal(m.stopped, null)
  const from = m.clock.now
  m.core.load(m.core.r[15], [0xFE, 0xE7]); m.core.primask = 1                          // a jump to itself, with interrupts held back
  run(m, 5); assert.match(m.stopped, /watchdog/)
  assert.ok(Math.abs((m.clock.now - from) / HZ - 65_536 / 15_000) < 0.01)
})

test('the bootloader alone gives its version on the fast line', { skip }, () => {
  const m = battery(load(program), { below: load(boot) }), out = []
  m.parts.serial1.sent = b => out.push(b)
  m.load(BASE, new Uint8Array(load(program).length).fill(0xFF)); m.reset(BOOT); run(m, 1)
  assert.equal(Buffer.from(out).toString('hex'), kept.boot)
})

// Which programs the modelled parts are enough for. The older family uses two parts that are not modelled: the edges of outside pins
// (INTM, 40045B38), and in KSFL6 1.16 timer unit 0 (TM40, 40041D80). The run stops at the first use
test('the eleven programs from 2.03 on start and give their name and version; the older nine need parts that are not here', { skip }, () => {
  const names = {}, stops = {}
  for (const file of files.filter(f => !f.includes('Boot'))) {
    const m = battery(load(file), { below: load(boot) }), out = [], id = file.match(/_id(\d+)/)[1]
    m.parts.serial1.sent = b => out.push(b)
    try { run(m, 1.5); m.parts.serial1.feed(request('C1')); run(m, 0.1) } catch (e) { stops[id] = e.message; continue }
    const text = Buffer.from(Buffer.from(out).toString().slice(15, 47), 'hex').toString()                   // 16 letters, after the frame's first 15
    assert.equal(m.stopped, null, file); names[id] = text.split('-').at(-1)
  }
  assert.deepEqual(names, { 865: '1.18', 914: '2.03', 945: '2.14', 962: '3.04', 970: '3.14', 997: '3.16', 1012: '2.17', 1025: '3.17', 1032: '2.18', 1041: '3.18', 1049: '2.19' })
  assert.deepEqual(stops, { 863: 'nothing at 40041db6', ...Object.fromEntries([805, 814, 819, 836, 838, 853, 858, 860].map(id => [id, 'nothing at 40045b39'])) })
})

// Found on this chip, as the probe has no pull-ups: docs/bms/reference.md, "Chip wiring". Pins as in the table there, on a pack without a DVC1124
test('with PD04 high at the start 2.19 sets up other pins, and the last field of its measurements is 0', { skip }, () => {
  const m = start(), { pins, serial1 } = m.parts, out = []
  pins.drive('D', 4, 1); run(m, 1.5)
  assert.deepEqual(['B06', 'C00', 'C01', 'C08'].map(p => pins.driven(p[0], Number(p.slice(1))) !== null), [true, true, true, true])
  assert.deepEqual(['A04', 'C02', 'D05', 'D06'].map(p => pins.driven(p[0], Number(p.slice(1)))), [null, null, null, null])
  assert.equal(pins.read(0x40040024, 2), 4)                                                    // port C's pull-ups: PC02 alone
  serial1.sent = b => out.push(b); serial1.feed(request('42')); run(m, 0.5)
  const reply = Buffer.from(out).toString(), low = Buffer.from(kept.fast['42'], 'hex').toString()
  assert.equal(low.slice(-9, -5), '3C41'); assert.equal(reply.slice(0, -9), low.slice(0, -9)); assert.equal(reply.slice(-9, -5), '0000')
})

// Everything a run leaves: the processor, all of RAM, both flashes, and each byte sent with its time
function trace(machine, asks) {
  const { serial0, serial1, data, converter, interrupts } = machine.parts, sent = [], states = []
  for (const [n, serial] of [serial0, serial1].entries()) serial.sent = b => sent.push([n, machine.clock.now, b])
  for (const [steps, ask] of asks) {
    if (ask) serial1.feed(request(ask))
    machine.run(steps)
    const { ram, r, ...rest } = machine.core.state()
    states.push([machine.clock.now, createHash('sha256').update(ram).digest('hex'), [...r], rest, machine.taken.join(), converter.conversions, interrupts.counted.join()])
  }
  return { sent, states, data: createHash('sha256').update(data.bytes).digest('hex') }
}

test('passing over the idle loop changes nothing: every state in 2 s of it is the same as when each round is run', { skip }, () => {
  // Slices of odd lengths, so that the states are taken in the middle of the loop too, some with a request in them
  const asks = Array.from({ length: 1500 }, (_, i) => [1 + i * 7919 % 32_003, i % 200 === 150 ? ['42', '44', 'C1', 'C2'][i / 200 | 0] : null])
  const slow = start(), quick = start(); slow.parts.idle.on = false
  const a = trace(slow, asks), b = trace(quick, asks)
  assert.ok(a.sent.length > 300, `${a.sent.length}`); assert.deepEqual(b, a)
  assert.equal(slow.parts.idle.proofs, 0); assert.ok(quick.slept > 0.8 * quick.core.steps, `${quick.slept} of ${quick.core.steps}`)
  assert.ok(quick.parts.idle.proofs < 20, `${quick.parts.idle.proofs}`)
})
