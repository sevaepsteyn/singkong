// Tests for the lock-step check: the processor core repeats a run that the Python probe recorded (sim/trace.py), and must show the
// same processor states and register writes. The last tests need the decrypted controller files and the Python environment.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { execFileSync } from 'node:child_process'
import { existsSync, mkdtempSync, readFileSync, readdirSync, rmSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { pick, version } from './versions.js'
import { replay } from '../lockstep.js'

const ROOT = join(dirname(fileURLToPath(import.meta.url)), '../../..'), BASE = 0x8008000
const hex = s => Uint8Array.from(s.match(/../g), b => parseInt(b, 16))
// Waits for bit 1 of the register at 0x40021000, writes the shifted value to the next register, then loops (sim/tests/test_probe.py)
const WAIT = hex('0010002009800008' + '0248' + '0168' + '8a07' + 'fcd5' + '4260' + 'fee7' + '00100240')
const state = (pc, r = {}) => [...Array.from({ length: 13 }, (_, i) => r[i] ?? 0), 0x20001000, 0, pc, r.flags ?? 0x01000000]
// What the reference would record for that program when the bit is set at the second read
const GOOD = [
  ['c', 0, state(BASE + 8)],
  ['r', 0x40021000, 4, 0], ['r', 0x40021000, 4, 2],
  ['c', 7, state(BASE + 16, { 0: 0x40021000, 1: 2, 2: 0x80000000, flags: 0x81000000 })],
  ['w', 0x40021004, 4, 0x80000000],
  ['end', 20, 'limit'],
]
const changed = (index, entry) => GOOD.map((e, i) => i === index ? entry : e)

test('a run that matches is repeated to the end', () => {
  assert.deepEqual(replay(WAIT, BASE, GOOD), { steps: 20, states: 2, uses: 3, interrupts: 0 })
})

test('a different register value in a state is reported with its name and both values', () => {
  const bad = changed(3, ['c', 7, state(BASE + 16, { 0: 0x40021000, 1: 2, 2: 0x80000001, flags: 0x81000000 })])
  assert.throws(() => replay(WAIT, BASE, bad), /r2: core 80000000, reference 80000001.*instruction 7.*last state that agreed: instruction 0/s)
})

test('a register write with a different value is reported', () => {
  assert.throws(() => replay(WAIT, BASE, changed(4, ['w', 0x40021004, 4, 0x80000001])), /core wrote 80000000 to 40021004.*reference.*80000001/s)
})

test('a register use that the reference does not have is reported', () => {
  assert.throws(() => replay(WAIT, BASE, GOOD.filter((e, i) => i !== 2)), /core read 40021000.*reference has: state at instruction 7/s)
})

test('a register use that the core does not make is reported', () => {
  const bad = [...GOOD.slice(0, 5), ['w', 0x40021008, 4, 1], GOOD[5]]
  assert.throws(() => replay(WAIT, BASE, bad), /reference has.*40021008.*core did not/s)
})

test('the flags at the start are taken from the reference, as a real chip does not define them', () => {
  const events = [['c', 0, state(BASE + 8, { flags: 0x41000000 })], ['c', 1, state(BASE + 10, { 0: 0x40021000, flags: 0x41000000 })], ['end', 1, 'limit']]
  assert.equal(replay(WAIT, BASE, events).states, 2)
})

test('an interrupt in the reference is started at the same instruction', () => {
  // the program has no handler table beyond two entries, so the handler address read is 0x4802: enough to see that it was taken
  const events = [GOOD[0], GOOD[1], GOOD[2], ['x', 5, 14], ['end', 5, 'limit']]
  assert.deepEqual(replay(WAIT, BASE, events).interrupts, 1)
})

const FIRMWARE = join(ROOT, 'firmware/controller'), PYTHON = join(ROOT, '.venv/bin/python')
const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => f.endsWith('-decrypted.bin')).sort() : []
const ready = files.length === 20 && existsSync(PYTHON)
const read = file => readFileSync(file, 'utf8').trim().split('\n').map(line => JSON.parse(line))

test('all 20 controller versions: the first 20 million instructions after power-on match the reference', { skip: !ready && 'needs the controller files and .venv' }, () => {
  const folder = mkdtempSync(join(tmpdir(), 'lockstep-'))
  try {
    // the newest version only, unless the KS_VERSIONS setting says otherwise (pick() in versions.js)
    const run = pick(files), one = run.length === 1 && run[0]
    if (one) execFileSync(PYTHON, ['-m', 'sim.trace', String(version(one) / 100), '20000000', join(folder, one.replace('-decrypted.bin', '.jsonl')), '1000'], { cwd: ROOT })
    else execFileSync(PYTHON, ['-m', 'sim.trace', 'all', '20000000', folder, '1000'], { cwd: ROOT })
    let seconds = 0
    for (const file of one ? run : files) {
      const image = readFileSync(join(FIRMWARE, file)), events = read(join(folder, file.replace('-decrypted.bin', '.jsonl')))
      // processor time, not time on the clock: other tests run at the same moment and would slow the clock's figure
      const started = process.cpuUsage(), result = replay(image, BASE, events)
      seconds += process.cpuUsage(started).user / 1e6
      assert.ok(result.steps >= 20_000_000 && result.states > 15_000 && result.uses > 500 && result.interrupts > 50, `${file}: ${JSON.stringify(result)}`)
    }
    // The real chip runs about 36 million instructions a second (72 MHz at 2 cycles each). The core must be faster than that,
    // even with the checking. This is start-up and idle code only: riding code and the chip's parts will cost more
    const rate = (one ? 1 : files.length) * 20_000_000 / seconds
    console.log(`core speed with checking: ${(rate / 1e6).toFixed(0)} million instructions a second`)
    assert.ok(rate > 36e6, `${(rate / 1e6).toFixed(0)} million instructions a second`)
  } finally { rmSync(folder, { recursive: true }) }
})

test('controller 2.55: a state after every branch for the first 2 million instructions', { skip: !ready && 'needs the controller files and .venv' }, () => {
  const folder = mkdtempSync(join(tmpdir(), 'lockstep-')), file = join(folder, 'trace.jsonl')
  try {
    execFileSync(PYTHON, ['-m', 'sim.trace', '2.55', '2000000', file, '1'], { cwd: ROOT })
    const result = replay(readFileSync(join(FIRMWARE, 'KS-S16Pt_v255-decrypted.bin')), BASE, read(file))
    assert.ok(result.states > 300_000, JSON.stringify(result))
  } finally { rmSync(folder, { recursive: true }) }
})

const DISPLAY = join(ROOT, 'firmware/display/KS-S16DIS_v113_id41.bin')

test('display 1.13: the first 50 million instructions after power-on match the reference, with messages, timers and transfers', { skip: !(existsSync(DISPLAY) && existsSync(PYTHON)) && 'needs the display file and .venv' }, () => {
  // 1.56 s of the display's time, in the story of sim/display.py: start, live status, speed, alarm, light settings and a version query
  const folder = mkdtempSync(join(tmpdir(), 'lockstep-'))
  try {
    execFileSync(PYTHON, ['-m', 'sim.trace', 'display', '1.13', '50000000', join(folder, 'display.jsonl'), '1000'], { cwd: ROOT })
    const result = replay(readFileSync(DISPLAY), 0x8004000, read(join(folder, 'display.jsonl')))
    assert.equal(result.steps, 50_000_000)
    assert.ok(result.states >= 49_000 && result.interrupts > 10_000 && result.uses > 100_000, JSON.stringify(result))
  } finally { rmSync(folder, { recursive: true, force: true }) }
})


const BATTERY = join(ROOT, 'firmware/bms')
const battery = existsSync(BATTERY) ? readdirSync(BATTERY) : [], program = battery.find(f => f.includes('_v219_')), boot = battery.find(f => f.includes('Boot') && f.endsWith('.bin'))

test('battery 2.19: the first 40 million instructions match the reference on a core that has only the Cortex-M0+\'s instructions', { skip: !(program && boot && existsSync(PYTHON)) && 'needs the battery files and .venv' }, () => {
  // 1.67 s of the battery's time in the probe (sim/battery.py), with a request for the measurements at 1.25 s, which is answered
  const folder = mkdtempSync(join(tmpdir(), 'lockstep-'))
  try {
    execFileSync(PYTHON, ['-m', 'sim.trace', 'battery', '2.19', '40000000', join(folder, 'battery.jsonl'), '1000'], { cwd: ROOT })
    const below = readFileSync(join(BATTERY, boot)), result = replay(readFileSync(join(BATTERY, program)), 0x8003000, read(join(folder, 'battery.jsonl')), { small: true, below, plain: [0x08500000, 0x1000] })
    assert.ok(result.steps >= 40_000_000 && result.states > 35_000 && result.interrupts > 1_600 && result.uses > 500_000, JSON.stringify(result))
  } finally { rmSync(folder, { recursive: true, force: true }) }
})
