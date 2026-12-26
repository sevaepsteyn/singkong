// KingSong's controller programs on the machine with the modelled parts of the chip: the motor timer, the two converters and the
// transfer controllers. What must come out is known from the program's own settings (docs/controller/reference.md, "Board wiring"):
// one current measurement and one timer interrupt in every PWM period, and converter 1's nine inputs copied to memory.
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
const STEPS = 20_000_000, MORE = 3_600_000                  // 0.56 s to start, then exactly 0.1 s more
const CONVERTER = 16 + 18, TIMER = 16 + 25                  // the two interrupts, as the machine counts them
const INPUTS = [9, 8, 0, 15, 11, 13, 17, 10, 16]            // converter 1's list
const level = n => 0.03 + n * 0.05                          // a different level for every input

// Start one controller file with the parts, run it, and collect the facts the tests look at
function boot(file) {
  const machine = controller(readFileSync(join(FIRMWARE, file)))
  for (let n = 0; n < 18; n++) machine.analog[n] = level(n)
  const { timer1, converter2, transfers1 } = machine.parts, at = (part, offset) => part.read(part.base + offset, 4)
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

test('with the motor interrupts running the machine is still faster than the real chip', { skip }, () => {
  const rate = (STEPS + MORE) / Math.min(...all().map(b => b.seconds))
  console.log(`machine speed with 16,000 current measurements a second: ${(rate / 1e6).toFixed(0)} million instructions a second at best`)
  assert.ok(rate > 36e6, `${(rate / 1e6).toFixed(0)} million instructions a second`)
})
