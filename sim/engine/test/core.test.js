// Tests for the processor core with small programs whose results are known. They are the programs of the Python probe's tests
// (sim/tests/test_probe.py and test_exceptions.py have their assembly). No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Core } from '../core.js'

const BASE = 0x8008000, RCC_CR = 0x40021000, RCC_CFGR = 0x40021004, ICSR = 0xE000ED04
const hex = s => Uint8Array.from(s.match(/../g), b => parseInt(b, 16))
const TABLE = (svc, pendsv, systick) => '0010002041800008' + '00000000'.repeat(9) + svc + '0000000000000000' + pendsv + systick

const WAIT = hex('0010002009800008' + '0248' + '0168' + '8a07' + 'fcd5' + '4260' + 'fee7' + '00100240')
const CONDITIONAL = hex('0010002009800008074801210023012907bf016001220222032300f001f8fee7052406250726704700100240')
const ALL = hex(TABLE('6b800008', '67800008', '6f800008') + '0c484ff080510024002500260027016000bf00bf00df1036074863214160072101600134fde7013570470136704701377047000004ed00e010e000e0')
const SWITCH = hex(TABLE('00000000', '5f800008', '00000000') + '09480a4981614ff08071c1617721016080f3098806484ff080510160fee76ff0020e70470b26fee7000800206580000804ed00e0')

// A core with a program loaded, and a bus that keeps registers in a map and logs every use
function load(image, answers = {}) {
  const registers = new Map(), log = []
  const bus = {
    read(address, size) { const v = answers[address] ? answers[address](registers.get(address) ?? 0) : registers.get(address) ?? 0; log.push(['r', address, size, v]); return v },
    write(address, size, value) { registers.set(address, value); log.push(['w', address, size, value]) },
  }
  const core = new Core(bus)
  core.load(BASE, image); core.reset(BASE)
  return { core, log, registers }
}

test('reset takes the stack and the start address from the program', () => {
  const { core } = load(WAIT)
  assert.equal(core.r[13], 0x20001000)
  assert.equal(core.r[15], BASE + 8)
  assert.equal(core.steps, 0)
})

test('a loop that waits for a register bit ends when the bit is set', () => {
  let reads = 0
  const { core, log } = load(WAIT, { [RCC_CR]: () => ++reads < 5 ? 0 : 2 })
  core.run(100)
  assert.equal(reads, 5)
  assert.deepEqual(log.at(-1), ['w', RCC_CFGR, 4, 0x80000000])
  assert.equal(core.r[15], BASE + 18)                       // the final "b ." loop
  assert.equal(core.steps, 100)
})

test('a group of conditional instructions runs only the ones whose condition holds', () => {
  const { core, registers } = load(CONDITIONAL)
  core.run(100)
  assert.deepEqual([...core.r.slice(2, 7)], [1, 0, 5, 6, 7])
  assert.equal(registers.get(RCC_CR), 1)
})

test('a supervisor call runs its handler and comes back after the call', () => {
  const { core } = load(ALL)
  core.run(13)                                              // up to the two instructions after the call
  assert.equal(core.r[6], 17)
  assert.equal(core.ipsr, 0)
  assert.equal(core.r[13], 0x20001000)
})

test('an interrupt from outside runs its handler between two instructions and leaves the program as it was', () => {
  const { core } = load(ALL)
  core.run(40)
  const before = [...core.r], flags = core.xpsr
  core.enter(15)
  assert.equal(core.ipsr, 15)
  assert.equal(core.r[14], 0xFFFFFFF9)
  assert.equal(core.r[13], 0x20001000 - 32)
  core.run(2)
  assert.equal(core.r[7], before[7] + 1)
  before[7]++
  assert.deepEqual([...core.r], before)
  assert.equal(core.xpsr, flags)
})

test('an interrupt keeps the stack on a multiple of 8 and undoes that on return', () => {
  const { core } = load(ALL)
  core.run(40)
  core.r[13] -= 4                                           // as if the program had pushed one word
  const sp = core.r[13]
  core.enter(15)
  assert.equal(core.r[13], sp - 4 - 32)
  assert.equal(core.read32(core.r[13] + 28) >>> 9 & 1, 1)   // noted in the saved flags
  core.run(2)
  assert.equal(core.r[13], sp)
})

test('a handler can return to a task saved on the process stack', () => {
  const { core, log } = load(SWITCH)
  core.run(11)
  assert.deepEqual(log.at(-1), ['w', ICSR, 4, 0x10000000])
  core.enter(14)
  core.run(10)
  assert.deepEqual([core.r[6], core.r[0]], [11, 0x77])
  assert.equal(core.r[13], 0x20000820)
  assert.equal(core.control & 2, 2)
  assert.equal(core.msp, 0x20000FE0)                        // the main stack keeps the 32 bytes saved on it
})

test('the status register can be set and read back', () => {
  const { core } = load(WAIT)
  for (const value of [0xF9000000, 0x4100000E, 0x0700FC00, 0x01000000]) { core.xpsr = value; assert.equal(core.xpsr, value) }
  assert.deepEqual([core.n, core.z, core.c, core.v, core.q, core.it, core.ipsr], [0, 0, 0, 0, 0, 0, 0])
})

test('an exclusive store works only after an exclusive load of the same address, and reset forgets the load', () => {
  // ldrex r1, [r0]; strex r2, r1, [r0]; strex r3, r1, [r0]; b .   with r0 pointing into RAM
  const program = hex('0010002009800008' + '50e8001f' + '40e80012' + '40e80013' + 'fee7')
  const { core } = load(program)
  core.r[0] = 0x20000100; core.r[2] = core.r[3] = 9
  core.run(3)
  assert.deepEqual([core.r[2], core.r[3]], [0, 1])
  core.run(1); core.reset(BASE); core.r[0] = 0x20000100; core.r[15] = BASE + 12; core.r[2] = 9
  core.run(1)
  assert.equal(core.r[2], 1)
})

test('an instruction the core does not know stops the run and names it', () => {
  const { core } = load(hex('0010002009800008' + 'ffffffff'))
  assert.throws(() => core.run(1), /not known.*08008008/)
})

test('an address with nothing behind it is passed to the bus', () => {
  const { core, log } = load(hex('0010002009800008' + '0148' + '0168' + 'fee7' + 'fee7' + '00000060'))
  core.run(3)
  assert.deepEqual(log, [['r', 0x60000000, 4, 0]])
})

// Interrupts off, count to 50, interrupts on (sim/tests/test_exceptions.py has its assembly)
const MASKED = hex(TABLE('00000000', '5b800008', '00000000') + '72b607484ff080510024002501600134322cfcd162b60134fde725467047000004ed00e0')

test('a run stops early when something asks for attention, and says how far it got', () => {
  const { core } = load(ALL)
  core.bus.write = () => { core.attention = true }
  assert.equal(core.run(100), 7)                            // the seventh instruction writes a register
  assert.equal(core.steps, 7)
  core.attention = false
  assert.equal(core.run(3), 3)
})

test('changing an interrupt mask asks for attention: a waiting interrupt may now be due', () => {
  const { core } = load(MASKED)
  assert.equal(core.run(100), 1)                            // "interrupts off" is the first instruction
  assert.equal(core.primask, 1)
  core.attention = false
  core.r[0] = 0x40; core.r[15] = BASE + 0x80; core.load(BASE + 0x80, hex('80f31188'))    // msr basepri, r0
  assert.equal(core.run(100), 1)
  assert.equal(core.basepri, 0x40)
})

test('the core tells its watcher when a handler starts and when it ends', () => {
  const { core } = load(ALL)
  const seen = []
  core.watch = { entered: n => seen.push(['in', n, core.ipsr]), returned: n => seen.push(['out', n]) }
  core.run(13)
  assert.deepEqual(seen, [['in', 11, 11], ['out', 11]])
  core.enter(15); core.run(2)
  assert.deepEqual(seen.slice(2), [['in', 15, 15], ['out', 15]])
})

test('a write to flash goes to the flash guard, if there is one; loading a program does not', () => {
  const { core } = load(hex('0010002009800008' + '0148' + '0080' + 'fee7' + 'fee7' + '00f00308'))    // r0 = 0x0803F000; strh r0, [r0]; b .
  const seen = []
  core.flashGuard = (address, size, value) => seen.push([address, size, value])
  core.run(3)
  assert.deepEqual(seen, [[0x0803F000, 2, 0xF000]])
  assert.equal(core.read16(0x0803F000), 0xFFFF)
  core.load(0x0803F000, [0x34, 0x12])
  assert.equal(core.read16(0x0803F000), 0x1234)
})

// The Cortex-M0+ of the battery's chip. Which instructions it has: ARM's user guide for it (docs/sources.md [63]), table 3-1. The bytes are from
// the instructions' formats; test/fuzz.test.js covers the ones that are not listed here
test('as the small processor the core has the special registers, barriers and hints of a Cortex-M0+, and no others', () => {
  const runs = { 'msr primask, r0': [0xF380, 0x8810], 'msr control, r0': [0xF380, 0x8814], 'msr psp, r0': [0xF380, 0x8809], 'msr apsr, r0': [0xF380, 0x8800], 'mrs r1, msp': [0xF3EF, 0x8108], 'mrs r1, ipsr': [0xF3EF, 0x8105],
    'dsb': [0xF3BF, 0x8F4F], 'dmb': [0xF3BF, 0x8F5F], 'isb': [0xF3BF, 0x8F6F], 'cpsid i': [0xB672], 'cpsie i': [0xB662], 'nop': [0xBF00], 'wfe': [0xBF20], 'wfi': [0xBF30], 'sev': [0xBF40] }
  const refused = { 'msr basepri, r0': [0xF380, 0x8811], 'msr basepri_max, r0': [0xF380, 0x8812], 'msr faultmask, r0': [0xF380, 0x8813], 'mrs r1, basepri': [0xF3EF, 0x8111], 'mrs r1, faultmask': [0xF3EF, 0x8113],
    'cpsid f': [0xB671], 'cpsie if': [0xB663], 'clrex': [0xF3BF, 0x8F2F], 'it eq': [0xBF08], 'cbz r0': [0xB100], 'cbnz r0': [0xB900], 'b.w': [0xF000, 0xB800], 'mrs of a number with no register': [0xF3EF, 0x8104], 'a fourth barrier': [0xF3BF, 0x8F7F], 'bx with a stray bit': [0x4701], 'nop.w': [0xF3AF, 0x8000] }
  const once = (small, words) => {
    const core = new Core({ read: () => 0, write() {} }, { small })
    words.forEach((w, i) => core.write16(0x08001000 + 2 * i, w)); core.r[13] = 0x20001000; core.r[15] = 0x08001000
    core.step(); return core
  }
  for (const [name, words] of Object.entries(runs)) assert.equal(once(true, words).r[15], 0x08001000 + 2 * words.length, name)
  for (const [name, words] of Object.entries(refused)) {
    assert.throws(() => once(true, words), /instruction not known/, name)
    assert.doesNotThrow(() => once(false, words), name)                      // the core as a Cortex-M3 runs them all
  }
})

test('the small processor stops at an address that is not a multiple of the size, stepping and translated', () => {
  const ldr = 0x6808, strh = 0x8008, ldm = 0xC903, stm = 0xC101              // ldr r0, [r1]; strh r0, [r1]; ldm r1, {r0, r1}; stm r1!, {r0}
  for (const [word, address, good] of [[ldr, 0x20000102, 0x20000104], [strh, 0x20000101, 0x20000102], [ldm, 0x20000102, 0x20000100], [stm, 0x20000103, 0x20000100]]) for (const hot of [1, 1e9]) {
    const core = new Core({ read: () => 0, write() {} }, { small: true }); core.hot = hot
    core.write16(0x08001000, word); core.write16(0x08001002, 0xBE00)         // then one that is never translated
    const go = a => { for (let i = 0; i < 3; i++) { core.r[1] = a; core.r[15] = 0x08001000; core.run(1) } }
    go(good); assert.equal(core.translated > 0, hot === 1)
    assert.throws(() => go(address), /is not a multiple of/)
  }
})
