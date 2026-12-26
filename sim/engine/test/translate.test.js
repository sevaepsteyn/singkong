// Tests for the faster way to run the processor: code in flash turned into JavaScript functions (translate.js), which
// run() calls instead of step(). Whatever is run that way must come out exactly as with step() alone.
// The first tests need no firmware; the last two run KingSong's programs both ways and need the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Core } from '../core.js'
import { translate } from '../translate.js'
import { skip, each } from './versions.js'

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
