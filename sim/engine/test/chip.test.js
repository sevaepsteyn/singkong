// KingSong's controller programs on the machine with the modelled parts of the chip: the motor timer, the two converters, the
// transfer controllers, the pins, the serial lines, the SPI bus, the watchdog, flash and the Hall timer. What must come out is known from the program's
// own settings (docs/controller/reference.md, "Board wiring"): one current measurement and one timer interrupt in every PWM
// period, converter 1's nine inputs copied to memory, and the same pins and first bytes to the motion sensor as in the probe.
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { controller, ANSWERS, EFFECTS, BASE } from '../controller.js'

const FIRMWARE = join(dirname(fileURLToPath(import.meta.url)), '../../../firmware/controller')
const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => f.endsWith('-decrypted.bin')).sort() : []
const skip = files.length !== 20 && 'needs the controller files'
const STEPS = 30_000_000, MORE = 3_600_000                  // 0.83 s to start, then exactly 0.1 s more
const CONVERTER = 16 + 18, TIMER = 16 + 25                  // the two interrupts, as the machine counts them
const INPUTS = [9, 8, 0, 15, 11, 13, 17, 10, 16]            // converter 1's list
const level = n => 0.03 + n * 0.05                          // a different level for every input

// Start one controller file with the parts, run it, and collect the facts the tests look at
function boot(file) {
  const machine = controller(readFileSync(join(FIRMWARE, file)))
  for (let n = 0; n < 18; n++) machine.analog[n] = level(n)
  const { timer1, timer3, converter2, transfers1, pinsA, pinsB, pinsC, pinsD, serial1, serial3, serial4, spi1, watchdog, flash } = machine.parts
  const at = (part, offset) => part.read(part.base + offset, 4), hex = value => value.toString(16).padStart(8, '0')
  const lines = { bluetooth: [], pack3: [], pack4: [] }, sensor = [], select = []
  serial1.sent = byte => lines.bluetooth.push([machine.clock.now, byte])
  serial3.sent = byte => lines.pack3.push([machine.clock.now, byte])
  serial4.sent = byte => lines.pack4.push([machine.clock.now, byte])
  spi1.exchange = byte => { sensor.push([byte, pinsA.level(4)]); return 0 }
  pinsA.watch(4, level => select.push(level))
  const erased = [], written = [], program = flash.program.bind(flash), order = flash.write.bind(flash)
  flash.program = (address, size, value) => { written.push(address); program(address, size, value) }
  flash.write = (address, size, value) => { if ((address & 0xFF) === 0x10 && value & 0x40) erased.push(at(flash, 0x14)); order(address, size, value) }
  const started = process.cpuUsage().user
  machine.run(STEPS)
  const before = [machine.taken[CONVERTER], machine.taken[TIMER]]
  machine.run(MORE)
  const seconds = (process.cpuUsage().user - started) / 1e6, table = at(transfers1, 0x14)
  return {
    version: Number(file.match(/_v(\d+)/)[1]), seconds, machine, table,
    converter: machine.taken[CONVERTER] - before[0], timer: machine.taken[TIMER] - before[1], total: [machine.taken[CONVERTER], machine.taken[TIMER]],
    top: at(timer1, 0x2C), currents: [at(converter2, 0x3C), at(converter2, 0x40)],
    copied: INPUTS.map((_, k) => machine.core.read16(table + 2 * k)),
    lines, sensor, select, served: watchdog.served, stopped: machine.stopped, erased, written, refused: flash.refused, flashLocked: at(flash, 0x10),
    hall: (() => { const before = at(timer3, 0x24); pinsC.drive(6, 1); return [before > 0, at(timer3, 0x10) & 2, at(timer3, 0x34) === before, at(timer3, 0x24) <= 1] })(),
    pins: { 'A low': hex(at(pinsA, 0)), 'A high': hex(at(pinsA, 4)), 'B low': hex(at(pinsB, 0)), 'B high': hex(at(pinsB, 4)), 'C low': hex(at(pinsC, 0)), 'C high': hex(at(pinsC, 4)), 'D low': hex(at(pinsD, 0)) },
    used: [...machine.registers.used].sort(), handler: machine.core.read32(BASE + 4 * CONVERTER) & ~1,
  }
}

let boots
const all = () => boots ??= files.map(boot)

test('every version runs with the parts, and still needs each made-up answer that is left', { skip }, () => {
  const needed = [...Object.keys(ANSWERS), ...Object.keys(EFFECTS)].map(Number).sort()
  for (const b of all()) assert.deepEqual([b.version, b.used], [b.version, needed])
})

test('the currents are measured and the timer interrupts once in every PWM period: 16,000 a second, 12,000 before 2.42', { skip }, () => {
  for (const b of all()) {
    const rate = b.version < 242 ? 1200 : 1600              // in a tenth of a second
    assert.deepEqual([b.version, b.top, b.converter, b.timer], [b.version, b.version < 242 ? 3000 : 2250, rate, rate])
    assert.ok(Math.abs(b.total[0] - b.total[1]) <= 1, `${b.version}: ${b.total}`)
  }
})

test('the current measurement is of inputs 3 and 2, and its interrupt goes to the handler that runs the motor code', { skip }, () => {
  for (const b of all()) assert.deepEqual([b.version, b.currents], [b.version, [3, 2].map(n => Math.floor(level(n) * 4096) << 3)])
  assert.equal(all().at(-1).handler, 0x0800863c)
})

test('converter 1 measures its nine inputs over and over, and each lands in the table in memory', { skip }, () => {
  for (const b of all()) assert.deepEqual([b.version, b.copied], [b.version, INPUTS.map(n => Math.floor(level(n) * 4096) << 4)])
  assert.equal(all().at(-1).table, 0x20003350)
})

test('the pins are set up as the probe found, in every version', { skip }, () => {
  for (const b of all()) assert.deepEqual([b.version, b.pins], [b.version, { 'A low': 'bbb30000', 'A high': '88834bbb', 'B low': '8b484400', 'B high': '33388b43', 'C low': '44040400', 'C high': '44848b44', 'D low': '44444344' }])
})

test('the motion sensor gets the same first bytes as in the probe, each pair with its select pin held low', { skip }, () => {
  for (const b of all()) {
    assert.deepEqual([b.version, b.sensor.slice(0, 16).map(s => s[0].toString(16).padStart(2, '0')).join('')], [b.version, 'f5ff6b806b0019001a001c001b083801'])
    assert.ok(b.sensor.every(s => s[1] === 0), `${b.version}: a byte went out with the sensor not selected`)
    // the select pin goes low when it is made an output and then high; after that, low and high once for each pair of bytes
    assert.deepEqual([b.version, b.select], [b.version, Array.from({ length: b.sensor.length + 2 }, (_, k) => k & 1)])
  }
})

test('each battery line sends 60 bytes at 9,600 baud soon after power-on; the Bluetooth line stays quiet', { skip }, () => {
  const pattern = [...Array(11).fill(0xFF), ...Array(9).fill(0)], BYTE = 10 * 3750 * 2        // cycles for one byte
  for (const b of all()) {
    for (const name of ['pack3', 'pack4']) {
      const line = b.lines[name]
      assert.deepEqual([b.version, name, line.map(l => l[1])], [b.version, name, [...pattern, ...pattern, ...pattern]])
      assert.equal(line.at(-1)[0] - line[0][0], 59 * BYTE, `${b.version} ${name}: the bytes follow one another without a gap`)
    }
    assert.deepEqual([b.version, b.lines.bluetooth.length], [b.version, 0])
  }
})

test('with no motion sensor the program never serves the watchdog, which would restart the chip 4.44 s after it was started', { skip }, () => {
  for (const b of all()) assert.deepEqual([b.version, b.served, b.stopped], [b.version, 1, null])        // the one reload is before the start
  let started = 0
  // run a fresh machine to see when the watchdog is started, then on until it stops
  const fresh = controller(readFileSync(join(FIRMWARE, files.at(-1)))), dog = fresh.parts.watchdog, original = dog.write.bind(dog)
  dog.write = (address, size, value) => { if (value === 0xCCCC) started = fresh.clock.now; original(address, size, value) }
  while (!fresh.stopped && fresh.core.steps < 250_000_000) fresh.run(10_000_000)
  assert.equal(fresh.stopped, 'watchdog')
  assert.ok(started > 0 && Math.abs(fresh.clock.now - started - 2778 * 64 * 1800) <= 2, `started ${started}, stopped ${fresh.clock.now}`)
  assert.equal(dog.served, 1)
})

test('on a blank chip the program erases its six settings pages and writes a few half-words, all by the rules', { skip }, () => {
  for (const b of all()) {
    assert.deepEqual([b.version, b.erased], [b.version, [0x0803B000, 0x0803B800, 0x0803E000, 0x0803E800, 0x0803F000, 0x0803F800]])
    assert.deepEqual([b.version, b.refused, b.flashLocked], [b.version, 0, 0x80])                // nothing refused, and locked again when done
    assert.ok(b.written.length > 10 && b.written.every(a => (a >= 0x0803B000 && a < 0x08040000) || (a >= 0x08008300 && a < 0x08008308)), `${b.version}: ${b.written.map(a => a.toString(16))}`)
  }
})

test('a change on a Hall pin keeps timer 3\'s count and starts it again', { skip }, () => {
  for (const b of all()) assert.deepEqual([b.version, b.hall], [b.version, [true, 2, true, true]])
})

test('with the motor interrupts running the machine is still faster than the real chip', { skip }, () => {
  const rate = (STEPS + MORE) / Math.min(...all().map(b => b.seconds))
  console.log(`machine speed with 16,000 current measurements a second: ${(rate / 1e6).toFixed(0)} million instructions a second at best`)
  assert.ok(rate > 36e6, `${(rate / 1e6).toFixed(0)} million instructions a second`)
})
