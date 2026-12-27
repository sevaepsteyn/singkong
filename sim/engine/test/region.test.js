// Tests for the display's faster code: whole regions of the program as one JavaScript function (region.js) and the two
// strip loops done in one go (strips.js). step() is the description of the processor; each test runs the same instructions
// both ways, from the same state, cut up in different ways, and everything must come out the same.
// The first test needs no firmware; the others need the display files. Run: node --test sim/engine/test/region.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Core } from '../core.js'
import { region } from '../region.js'
import { loop } from '../strips.js'
import { display, HZ } from '../displaychip.js'
import { files, skip, image } from './display-jobs.js'
import { Thumb } from './thumb.js'

const FLASH = 0x08000000, RAM = 0x20000000, FENCE = 6

// A generator of made-up numbers: whole ones below n, always the same for the same seed
function random(seed) { let s = seed >>> 0; return n => { s = (Math.imul(s, 1664525) + 1013904223) >>> 0; return Math.floor(s / 4294967296 * n) } }

// A core alone, whose bus answers with a number made from the address and the count of answers. `log` gets every use of the
// bus, and every look or write that meets the marks on RAM, each with the number of its instruction
function alone(flash, { quick, marks = [] }) {
  const log = []
  const core = new Core({ read: (a, size) => { log.push(`r ${a} ${size} ${core.steps}`); return Math.imul(a ^ log.length, 0x9E3779B1) >>> 0 }, write: (a, size, v) => { log.push(`w ${a} ${size} ${v} ${core.steps}`) } })
  new Uint8Array(core.flash.buffer).set(flash)
  core.fence = new Uint8Array(0x20000 >>> FENCE); core.glass = new Uint8Array(0x20000 >>> FENCE)
  for (const [piece, kind] of marks) { if (kind & 1) core.fence[piece] = 1; if (kind & 2) core.glass[piece] = 1 }
  core.fenced = (o, size) => log.push(`fence ${o} ${size} ${core.steps}`)
  core.looked = (o, size) => log.push(`look ${o} ${size} ${core.steps}`)
  if (quick) { core.regions = true; core.hot = 1 } else core.translating = false
  return { core, log }
}

// Everything a core holds, as text; RAM apart, as bytes
const told = core => { const s = core.state(); return [JSON.stringify({ ...s, r: [...s.r], ram: null, attention: null }), s.ram] }

// Run both cores `total` instructions, in pieces that next() gives. The program's flags for attention are cleared between, as the machine does.
// Returns the error that ended the run early, which must be the same for both
function both(slow, fast, total, next, what) {
  for (let left = total; left > 0;) {
    const count = Math.min(left, next())
    const go = ({ core }) => { let n = 0; try { while (n < count) { core.attention = false; n += core.run(count - n) } } catch (e) { return e.message } return null }
    const ends = go(slow), end = go(fast)
    assert.equal(end, ends, what)
    if (ends !== null) return ends
    left -= count
    const [a, ram] = told(slow.core), [b, other] = told(fast.core)
    assert.equal(b, a, `${what}, ${total - left} instructions on`)
    assert.equal(Buffer.compare(ram, other), 0, `${what}: RAM differs, ${total - left} instructions on`)
  }
  assert.deepEqual(fast.log, slow.log, what)
  return null
}

test('a region goes round its loops in one call, stops at the very instruction asked for, and is what step() is', () => {
  const at = 0x8008000
  // Two loops, one in the other, with stores to RAM and to a register of the chip
  const bytes = new Thumb().set(0, RAM + 0x3C0).set(1, 0x40000000).movs(2, 0).at('outer').movs(3, 5).at('inner').strb(2, 0, 0).str(3, 1, 4).adds(2, 1)
    .ldrb(4, 0, 0).add(5, 5, 4).adds(3, 255).bne('inner').b('outer').image(at)
  const flash = new Uint8Array(0x80000); flash.set(bytes, at - FLASH)
  for (const cut of [1, 2, 3, 7, 50, 1000]) {
    const slow = alone(flash, { quick: false }), fast = alone(flash, { quick: true })
    for (const { core } of [slow, fast]) core.reset(at)
    assert.equal(both(slow, fast, 3000, () => cut, `pieces of ${cut}`), null)
    assert.ok(fast.core.translated > 0 && fast.log.length > 100)
  }
  const { core } = alone(flash, { quick: false }), found = region(core.flash, at + 8)
  assert.ok(found.entries.length >= 3 && new Function('c', 'r', 'ram', 'flash', 'limit', found.source))
})

// The display's program at work: its flash, its state at a few moments, and the addresses it ran in a stretch after each
let known
function work() {
  if (known) return known
  const machine = display(image(files.at(-1)), { quick: false }), { core } = machine, states = [], places = new Set(), flash = new Uint8Array(core.flash.buffer)
  const step = core.step.bind(core)
  for (let k = 0; k < 4; k++) {
    machine.run(HZ / 8)
    states.push(core.state())
    core.translating = false; core.step = () => { places.add(core.r[15]); step() }
    machine.run(300_000)
    core.translating = true; delete core.step
  }
  return known = { flash, states, places: [...places].sort((a, b) => a - b) }
}

test('from any instruction that display 1.13 runs, with any registers, marks and pieces: the regions do what step() does', { skip }, () => {
  const { flash, states, places } = work(), next = random(20261227)
  assert.ok(places.length > 1000, `${places.length} places`)
  let clean = 0
  for (let k = 0; k < 400; k++) {
    const state = states[next(states.length)], marks = Array.from({ length: next(12) }, () => [next(0x3000 >>> FENCE), 1 + next(3)])
    const slow = alone(flash, { quick: false, marks }), fast = alone(flash, { quick: true, marks })
    const r = state.r.slice(); r[15] = places[next(places.length)]; r[14] = places[next(places.length)] | 1
    // Half of the registers hold small numbers, addresses in RAM or of the chip's parts, or anything; the rest is as it was
    for (let i = 0; i < 13; i++) if (next(2)) r[i] = [next(100), RAM + next(0x3000), 0x40000000 + 4 * next(64), next(2 ** 32)][next(4)]
    r[13] = RAM + 0x2000 + 8 * next(0x100)
    const flags = [next(2), next(2), next(2), next(2), 0]
    for (const { core } of [slow, fast]) core.restore({ ...state, r, flags, it: 0, ipsr: 0, control: 0 })
    if (both(slow, fast, 1500, () => 1 + next(next(2) ? 12 : 400), `run ${k} from ${r[15].toString(16)}`) === null) clean++
  }
  assert.ok(clean > 100, `only ${clean} of 400 runs went to their end`)      // the others ran into what is no instruction, both alike
})

test('the two strip loops, stopped after any number of instructions, with the buffer marked and not: as with step(), in every display file', { skip }, () => {
  for (const file of files) {
    const machine = display(image(file), { quick: false }), { core } = machine, flash = new Uint8Array(core.flash.buffer), found = new Map()
    for (let o = 0x4000; o < 0x10000; o += 2) { const one = loop(core.flash, FLASH + o); if (one) found.set(one.kind, FLASH + o) }
    assert.deepEqual([...found.keys()].sort(), ['one', 'three'], file)
    if (file !== files.at(-1) && file !== files[0]) continue            // the code is the same to the byte: loop() saw to that
    machine.run(HZ / 4)
    for (const [kind, place] of found) {
      const slowly = core.translating; core.translating = false
      for (let i = 0; core.r[15] !== place; i++) { assert.ok(i < 20_000_000, `${file}: the loop never ran`); machine.run(1) }
      core.translating = slowly
      const state = core.state(), next = random(7)
      // Colours of every kind, not only what the strips happen to show
      const from = kind === 'three' ? [0, 1, 2].map(i => new DataView(state.ram.buffer).getUint32(state.r[13] - RAM + 4 * i, true)) : [state.r[11]]
      for (const a of from) for (let i = 0; i < 240; i++) state.ram[a - RAM + i] = next(256)
      const to = (kind === 'three' ? 0x2A20 : 0x1B86) >>> FENCE
      for (const marks of [[], [[to + 3, 1], [to + 4, 1], [to + 9, 1]]]) {
        const slow = alone(flash, { quick: false, marks }), fast = alone(flash, { quick: true, marks })
        for (let k = 0; k < 150; k++) {
          const count = k < 90 ? 1 + k * 7 : 1 + next(90_000)
          for (const { core, log } of [slow, fast]) { core.restore(state); log.length = 0 }
          both(slow, fast, count, () => count, `${file}, ${kind}, ${count} instructions`)
        }
      }
    }
  }
})
