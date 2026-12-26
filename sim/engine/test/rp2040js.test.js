// The interrupt rules against a second opinion: rp2040js, another processor model written by other people. Each case in
// rp2040js.json is a small program and what rp2040js did after every instruction; our machine must do the same.
// sim/rp2040js_reference.mjs wrote the programs and the file, and says what this check cannot show.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { Machine } from '../machine.js'

const TABLE = 0x20000000, WATCHED = 0x20002000, MAIN_STACK = 0x20004000
const NAMES = [...Array.from({ length: 13 }, (_, i) => 'r' + i), 'sp', 'lr', 'pc', 'flags', 'handler', 'mask', 'control', 'main stack', 'process stack']
const cases = JSON.parse(readFileSync(new URL('./rp2040js.json', import.meta.url), 'utf8'))

// The same values as sim/rp2040js_reference.mjs records, in the same order
function state(core) {
  return [...core.r, core.n << 3 | core.z << 2 | core.c << 1 | core.v, core.ipsr, core.primask, core.control, core.msp >>> 0, core.psp >>> 0]
}

// Name the values that differ, in hex
function differences(ours, theirs) {
  return ours.flatMap((value, i) => value === theirs[i] ? [] : [`${NAMES[i]}: ours ${value.toString(16)}, rp2040js ${theirs[i].toString(16)}`])
}

test('the reference file has all the cases, and they are not empty', () => {
  assert.equal(cases.length, 11)
  for (const c of cases) assert.ok(c.steps.length > 15 && c.steps.filter(Boolean).some(s => s[17] !== 0), c.name)
})

for (const c of cases) test(c.name, () => {
  const machine = new Machine()
  machine.load(TABLE, Buffer.from(c.program, 'hex'))
  machine.reset(TABLE)
  c.steps.forEach((expected, i) => {
    machine.run(1)
    if (expected) assert.deepEqual(differences(state(machine.core), expected), [], `after instruction ${i + 1}`)
  })
  const memory = []
  for (let a = WATCHED; a < MAIN_STACK; a += 4) { const word = machine.core.read32(a); if (word) memory.push([a, word >>> 0]) }
  assert.deepEqual(memory, c.memory, 'the stacks')
  assert.equal(machine.system.read(0xE000E100, 4), c.enabled, 'interrupts switched on')
  assert.equal(machine.system.read(0xE000E200, 4), c.pending, 'interrupts asked for')
})
