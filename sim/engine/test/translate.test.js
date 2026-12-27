// Tests for the faster way to run the processor: code in flash turned into JavaScript functions (translate.js), which
// run() calls instead of step(). Whatever is run that way must come out exactly as with step() alone.
// The first tests need no firmware; the last two run KingSong's programs both ways and need the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Core } from '../core.js'
import { translate, idle } from '../translate.js'
import { skip, each, files, image as controllerFile } from './versions.js'

const BASE = 0x8008000
const hex = s => Uint8Array.from(s.match(/../g), b => parseInt(b, 16))
const TABLE = (svc, pendsv, systick) => '0010002041800008' + '00000000'.repeat(9) + svc + '0000000000000000' + pendsv + systick
// Programs of core.test.js: one that uses registers and the supervisor call, one that masks interrupts and counts to 50
const ALL = hex(TABLE('6b800008', '67800008', '6f800008') + '0c484ff080510024002500260027016000bf00bf00df1036074863214160072101600134fde7013570470136704701377047000004ed00e010e000e0')
const MASKED = hex(TABLE('00000000', '5b800008', '00000000') + '72b607484ff080510024002501600134322cfcd162b60134fde725467047000004ed00e0')
// r4 = 0; loop: r4 += 1; b loop
const COUNT = hex('0010002009800008' + '0024' + '0134' + 'fde7')
// loop: r0 = the word after the code; r4 += r0; b loop
const CONSTANT = hex('0010002009800008' + '0148' + '2418' + 'fce7' + '00bf' + '01000000')

// A core with a program loaded and a bus that keeps registers in a map. hot: how soon it translates; 0 for never
function load(image, hot) {
  const registers = new Map()
  const core = new Core({ read: address => registers.get(address) ?? 0, write: (address, size, value) => { registers.set(address, value) } })
  core.load(BASE, image); core.reset(BASE)
  if (hot) core.hot = hot; else core.translating = false
  return core
}

// Everything a core holds, as text
const all = core => JSON.stringify({ ...core.state(), ram: [...core.state().ram.subarray(0, 0x1100)] })

test('translated code gives what step() gives, however the run is cut up', () => {
  for (const image of [ALL, MASKED, COUNT, CONSTANT]) {
    const plain = load(image, 0), quick = load(image, 1), cut = load(image, 2)
    for (let i = 0; i < 400; i++) {
      const count = 1 + (i * 37) % 61
      const ran = plain.run(count)
      assert.equal(quick.run(count), ran)
      for (let left = ran; left > 0;) left -= cut.run(Math.min(left, 1 + (i + left) % 9))
      plain.attention = quick.attention = cut.attention = false
      assert.equal(all(quick), all(plain)); assert.equal(all(cut), all(plain))
    }
    assert.ok(quick.translated > 0 && plain.translated === 0)
  }
})

test('a run never goes past the number of instructions asked for', () => {
  const core = load(COUNT, 1)
  core.run(100)
  for (let count = 1; count < 80; count++) { const from = core.steps; assert.equal(core.run(count), count); assert.equal(core.steps, from + count) }
  assert.equal(core.r[4], Math.floor((core.steps - 1) / 2) + (core.steps - 1) % 2)
})

test('when the program in flash is changed, the translated code is thrown away', () => {
  const core = load(COUNT, 1)
  core.run(1001)                                           // r4 = 0, then 500 times round the loop
  assert.equal(core.r[4], 500); assert.ok(core.translated > 0)
  core.load(BASE + 10, hex('0234'))                        // the loop now adds 2
  core.run(1000)
  assert.equal(core.r[4], 1500)
})

test('when a constant in flash is changed, the translated code that took it is thrown away', () => {
  const core = load(CONSTANT, 1)
  core.run(300)
  assert.equal(core.r[4], 100); assert.ok(core.translated > 0)
  core.load(BASE + 16, hex('05000000'))
  core.run(300)
  assert.equal(core.r[4], 600)
})

test('a write to flash by the program itself ends the translated function, so that the next instruction is read anew', () => {
  // r0 = address of `target`; r1 = the instruction "r4 += 2"; loop: store r1 at target as a halfword; target: r4 += 1; b loop
  const image = hex('0010002009800008' + '0248' + '0349' + '0180' + '0134' + 'fce7' + '00bf' + '0e800008' + '02340000')
  const plain = load(image, 0), quick = load(image, 1)
  for (let i = 0; i < 50; i++) { plain.run(7); quick.run(7); assert.equal(all(quick), all(plain)) }
  assert.equal(quick.r[4] > 30, true)
})

test('a change of interrupt mask stops the run unless the core is told that it need not', () => {
  const stopping = load(MASKED, 1), going = load(MASKED, 1), plain = load(MASKED, 0)
  let asked = 0
  going.masked = () => { asked++; return false }; plain.masked = () => false
  assert.equal(stopping.run(100), 1)                       // "interrupts off" is the first instruction
  for (let i = 0; i < 30; i++) { assert.equal(going.run(100), 100); plain.run(100); assert.equal(all(going), all(plain)) }
  assert.ok(asked >= 2 && going.attention === false && going.translated > 0)
})

test('an instruction that is not translated is left to step()', () => {
  const core = load(ALL, 1)
  assert.equal(translate(core.flash, BASE + 0x40 + 20), null)        // the supervisor call
  assert.ok(translate(core.flash, BASE + 0x40).source.includes('return'))
})

// KingSong's idle loop, as in 2.55 at 0800d82c, behind two instructions that make r4 = 20000000: the loop at 0C calls
// "interrupts off" at 24, adds 1 to the word at r4 + 1C, calls "interrupts as before" at 2C and an empty function at 32
const IDLE = '0010002009800008' + '20242406' + '00f00af8' + 'e169' + '491c' + 'e161' + '00f009f8' + '00f00af8' + 'f5e7' + '00bf00bf' + 'eff3108072b67047' + '80f310887047' + '7047', LOOP = BASE + 0x0C

test('rounds of the idle loop taken in one go leave what the same number of instructions leaves, however the run is cut up', () => {
  for (const [count, primask] of [[0, 0], [0x7FFFFFC0, 0], [0xFFFFFFA0, 0], [0xFFFFFFFF, 1]]) {
    const plain = load(hex(IDLE), 0), quick = load(hex(IDLE), 1)
    let asked = 0
    plain.masked = () => false; quick.masked = () => { asked++; return false }
    for (const core of [plain, quick]) { core.write32(0x2000001C, count); core.primask = primask }
    for (let i = 0; i < 300; i++) {
      const steps = 1 + (i * 37) % 211
      assert.equal(quick.run(steps), plain.run(steps)); assert.equal(all(quick), all(plain), `from ${count}, run ${i}`)
    }
    const before = asked
    assert.equal(quick.run(13 * 100_000), 13 * 100_000); plain.run(13 * 100_000); assert.equal(all(quick), all(plain))
    assert.ok(asked - before < 20, `${asked - before} looks for 100,000 rounds`)               // and not two for each round
  }
})

test('the idle loop is not taken in one go when an interrupt may come, when nobody can say, or when its word is not in RAM', () => {
  for (const change of [core => { core.masked = () => true }, core => { core.masked = null }, core => { core.masked = () => false; core.r[4] = 0x40000000 }, core => { core.masked = () => false; core.r[4] = 0x20000001 }]) {
    const plain = load(hex(IDLE), 0), quick = load(hex(IDLE), 1)
    for (const core of [plain, quick]) { core.run(2); change(core) }
    for (let i = 0; i < 200; i++) {
      assert.equal(quick.run(50), plain.run(50)); quick.attention = plain.attention = false
      assert.equal(all(quick), all(plain)); assert.equal(quick.bus.read(0x4000001C), plain.bus.read(0x4000001C))
    }
  }
})

test('only the very instructions of the idle loop are taken for it', () => {
  const flash = bytes => load(bytes, 0).flash
  assert.ok(idle(flash(hex(IDLE)), LOOP))
  for (let at = LOOP - BASE; at < 0x34; at++) {
    if (at >= 0x20 && at < 0x24) continue                    // between the loop and the functions it calls
    for (let bit = 0; bit < 8; bit++) {
      const bytes = hex(IDLE); bytes[at] ^= 1 << bit
      assert.equal(idle(flash(bytes), LOOP), null, `with bit ${bit} at ${at.toString(16)} changed`)
    }
  }
})

test('every version has this loop, in one place', { skip }, () => {
  for (const file of files) {
    const bytes = controllerFile(file), { flash } = load(bytes, 0), found = []
    for (let at = BASE; at < BASE + bytes.length - 20; at += 2) if (idle(flash, at)) found.push(at)
    assert.equal(found.length, 1, file)
  }
})

let compared, both
test('every translated function of every version does what step() does, on a new chip and on a ride', { skip }, async () => {
  compared ??= await each(new URL('./jobs.js', import.meta.url), 'translated')
  for (const r of compared) {
    assert.equal(r.different, null, `${r.version}: ${JSON.stringify(r.different, null, 1)}`)
    assert.ok(r.compared > 1500, `${r.version}: only ${r.compared} compared`)
  }
})

test('a ride of every version is the same the fast way as with step() alone and a stop at every change of interrupt mask', { skip }, async () => {
  both ??= await each(new URL('./jobs.js', import.meta.url), 'bothWays')
  for (const r of both) {
    assert.deepEqual(r.with.moments, r.without.moments, String(r.version))
    assert.ok(r.with.translated > 100 && r.without.translated === 0, String(r.version))
  }
})
