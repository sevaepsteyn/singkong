// KingSong's controller programs started from power-on on the machine, with plain registers for every part of the chip, as in the
// probe (test/chip.test.js has the run with the modelled parts). The board set-up they leave must be the one the Python
// probe found (sim/tests/test_controller.py; explained in docs/controller/reference.md, "Board wiring").
// Needs the decrypted controller files; the last test needs the Python environment too.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { execFileSync } from 'node:child_process'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { pick } from './versions.js'
import { controller, PLAIN_ANSWERS as ANSWERS, PLAIN_EFFECTS as EFFECTS, BASE } from '../controller.js'

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '../../..'), FIRMWARE = join(ROOT, 'firmware/controller'), PYTHON = join(ROOT, '.venv/bin/python')
const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => f.endsWith('-decrypted.bin')).sort() : []
const skip = files.length !== 20 && 'needs the controller files'
const STEPS = 20_000_000                                    // about 0.55 s of the wheel's time: all the set-up is done by then
const SPI_DATA = 0x4001300C, TICK_RELOAD = 0xE000E014, PWM_TOP = 0x40012C2C, PWM_REPEAT = 0x40012C30, PWM_MODE = 0x40012C00, ENABLE = 0xE000E100
const RATES = { USART1: 0x40013808, USART3: 0x40004808, UART4: 0x40004C08 }
const PINS = { 'A low': 0x40010800, 'A high': 0x40010804, 'B low': 0x40010C00, 'B high': 0x40010C04, 'C low': 0x40011000, 'C high': 0x40011004, 'D low': 0x40011400 }
const ORDER = [0x40012434, 0x40012430]                      // the first converter's list of inputs, 5 bits each

// Start one controller file on the machine and collect the facts the tests look at
function boot(file) {
  const sent = [], machine = controller(readFileSync(join(FIRMWARE, file)), { plain: true, effects: { [SPI_DATA]: value => sent.push(value) } })
  const started = process.cpuUsage().user                   // processor time, in microseconds: time spent waiting for other programs does not count
  machine.run(STEPS)
  const seconds = (process.cpuUsage().user - started) / 1e6, word = a => machine.registers.word(a)
  const on = []
  for (let n = 0; n < 64; n++) if (machine.system.read(ENABLE + (n >> 5) * 4, 4) >>> (n & 31) & 1) on.push(n)
  return {
    version: Number(file.match(/_v(\d+)/)[1]), seconds, machine, interrupts: on, sensor: sent.slice(0, 16).map(v => v.toString(16).padStart(2, '0')).join(''),
    grouping: machine.system.read(0xE000ED0C, 4) >>> 8 & 7, tickPriority: machine.system.read(0xE000ED23, 1), switchPriority: machine.system.read(0xE000ED22, 1),
    priorities: Object.fromEntries(on.map(n => [n, machine.system.read(0xE000E400 + n, 1) >> 4])),
    used: [...machine.registers.used].filter(a => a !== SPI_DATA).sort(), tick: machine.system.read(TICK_RELOAD, 4), handlers: machine.core.vtor,
    top: word(PWM_TOP), repeat: word(PWM_REPEAT), centred: word(PWM_MODE) >> 5 & 3,
    rates: Object.fromEntries(Object.entries(RATES).map(([n, a]) => [n, word(a)])),
    pins: Object.fromEntries(Object.entries(PINS).map(([n, a]) => [n, word(a).toString(16).padStart(8, '0')])),
    inputs: ORDER.flatMap(a => [0, 1, 2, 3, 4, 5].map(k => word(a) >> 5 * k & 31)).slice(0, 9),
  }
}

let boots
// the files that run: the newest, unless the KS_VERSIONS setting says otherwise (pick() in versions.js)
const all = () => boots ??= pick(files).map(boot)

test('every version starts: none stops for missing hardware, and each needs every made-up answer', { skip }, () => {
  const needed = [...Object.keys(ANSWERS), ...Object.keys(EFFECTS)].map(Number).sort()
  for (const b of all()) assert.deepEqual([b.version, b.used], [b.version, needed])
  assert.equal(all().at(-1).version, 255)
})

test('the newest version sets the board up as the probe found', { skip }, () => {
  const b = all().at(-1)
  assert.equal(b.tick, 719_999)
  assert.deepEqual(b.rates, { USART1: 625, USART3: 3750, UART4: 3750 })
  assert.equal(b.handlers, BASE)
  assert.deepEqual(b.interrupts, [12, 14, 18, 25, 37, 39, 52, 59])
  assert.equal(b.sensor, 'f5ff6b806b0019001a001c001b083801')
  assert.deepEqual(b.pins, { 'A low': 'bbb30000', 'A high': '88834bbb', 'B low': '8b484400', 'B high': '33388b43', 'C low': '44040400', 'C high': '44848b44', 'D low': '44444344' })
  assert.deepEqual(b.inputs, [9, 8, 0, 15, 11, 13, 17, 10, 16])
})

test('the motor timer\'s interrupt is the most urgent and the task switch the least; any more urgent one may break into a handler', { skip }, () => {
  const b = all().at(-1)
  assert.deepEqual(b.priorities, { 25: 0, 18: 1, 39: 1, 52: 1, 14: 2, 37: 2, 12: 5, 59: 5 })
  assert.deepEqual([b.grouping, b.tickPriority, b.switchPriority], [3, 0, 0xF0])
})

test('the motor timer counts to 2,250 (3,000 before 2.42); everything else is the same in all 20 versions', { skip }, () => {
  const newest = all().at(-1)
  for (const b of all()) {
    assert.deepEqual([b.version, b.top, b.repeat, b.centred], [b.version, b.version < 242 ? 3000 : 2250, 1, 1])
    for (const key of ['interrupts', 'sensor', 'tick', 'rates', 'pins', 'inputs', 'priorities', 'grouping', 'tickPriority', 'switchPriority']) assert.deepEqual([b.version, b[key]], [b.version, newest[key]])
  }
})

test('the tick comes 100 times a second of the made-up clock', { skip }, () => {
  const b = all().at(-1), ticks = b.machine.taken[15]
  assert.equal(b.machine.clock.now, STEPS * 2)
  assert.ok(ticks >= 50 && ticks <= Math.floor(STEPS * 2 / 720_000), `${ticks} ticks`)      // 55 at most: the tick starts a little after power-on
})

test('the whole machine runs faster than the real chip', { skip }, () => {
  // The real chip runs about 36 million instructions a second (72 MHz at 2 cycles each). Start-up and idle code only, and no
  // chip parts yet: riding code and the parts will cost more. The quickest of the 20 runs is taken: the others show how busy
  // the computer was with other work, not how fast the machine is
  const rate = STEPS / Math.min(...all().map(b => b.seconds)), mean = all().length * STEPS / all().reduce((sum, b) => sum + b.seconds, 0)
  console.log(`machine speed: ${(rate / 1e6).toFixed(0)} million instructions a second at best, ${(mean / 1e6).toFixed(0)} on average`)
  assert.ok(rate > 36e6, `${(rate / 1e6).toFixed(0)} million instructions a second`)
})

test('controller 2.55: every chip register ends with the value the probe ends with', { skip: skip || (!existsSync(PYTHON) && 'needs .venv') }, () => {
  const script = 'import json, sys; from sim.probe import Probe, controller_image; from sim.controller import *\n' +
    'p = Probe(controller_image("2.55"), BASE, ANSWERS, EFFECTS, START); p.run(int(sys.argv[1]))\n' +
    'print(json.dumps({a: v for a, v in p.registers.items() if 0x40000000 <= a < 0x40030000}))'
  const reference = JSON.parse(execFileSync(PYTHON, ['-c', script, String(STEPS)], { cwd: ROOT, encoding: 'utf8' }))
  const ours = all().at(-1).machine.registers.values(), differ = []
  for (const [a, v] of Object.entries(reference)) if ((ours.get(Number(a)) ?? 0) !== v) differ.push(`${Number(a).toString(16)}: machine ${(ours.get(Number(a)) ?? 0).toString(16)}, probe ${v.toString(16)}`)
  for (const [a, v] of ours) if (!(a in reference) && v !== 0) differ.push(`${a.toString(16)}: machine ${v.toString(16)}, probe has none`)
  assert.deepEqual(differ, [])
  assert.ok(Object.keys(reference).length > 100)
})
