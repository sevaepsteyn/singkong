// The headlight: KingSong's programs set its brightness on timer 4's fourth output (pin B9), and step through its modes
// when the power button is pressed briefly. Needs the decrypted controller files. Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each } from './versions.js'
import { Board } from '../board.js'

const JOBS = new URL('./jobs.js', import.meta.url)
let runs
const run = () => runs ??= each(JOBS, 'lit')

test('the board gives the headlight as the part of the time its output is on, and nothing before the program sets the timer up', () => {
  const board = new Board(new Uint8Array(0x400)), registers = board.machine.registers
  assert.equal(board.headlight, 0)
  registers.write(0x4000082C, 2, 2000); registers.write(0x40000840, 2, 500); assert.equal(board.headlight, 0.25)
  registers.write(0x40000840, 2, 0xFFFF); assert.equal(board.headlight, 1)
  board.daylight(0.3); assert.equal(board.analog[15], 0.3)
})

test('switched on at a standstill the headlight is off, and it stays on the board through four short presses', { skip }, async () => {
  for (const r of await run()) { assert.equal(r.seen[0].light, 0, r.version); assert.equal(r.powered, true, r.version) }
})

test('short presses of the power button step it through on, half, off and on again, with voice message 23 for on and 24 for off', { skip }, async () => {
  for (const r of await run()) {
    const full = r.seen[1].light
    // the brightness setting after a reset is a third in 2.37 to 2.39 and full from 2.40
    assert.equal(full, Number(r.version) < 240 ? 0.333 : 1, r.version)
    assert.deepEqual(r.seen.map(s => s.light), [0, full, full / 2, 0, full], r.version)
    assert.deepEqual(r.seen.slice(1).map(s => s.voice), [23, 23, 24, 23], r.version)
  }
})
