// KingSong's controller programs on the whole board: power button, lift switch, Hall sensors, motion sensor and a phone.
// A new chip must go through what a new wheel goes through before it will balance: a first power-on, in which the program
// calibrates its motion sensor and switches itself off, and a serial number from the phone. After that every version must
// start balancing when it is switched on, upright and standing still.
// Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, skip, names, value, image, each } from './versions.js'
import { Board, SERIAL } from '../board.js'
import { prepared } from './made.js'

let lives
const all = () => lives ??= each(new URL('./jobs.js', import.meta.url), 'ready')

test('a new chip calibrates its motion sensor at the first power-on and then switches itself off', { skip }, async () => {
  for (const b of await all()) {
    assert.ok(b.off > 5 && b.off < 12, `${b.version}: switched off after ${b.off} s`)
    assert.equal(b.held, true, `${b.version}: it held its own power on before that`)
  }
})

test('with a serial number and its calibration saved, every version starts balancing when switched on upright', { skip }, async () => {
  for (const b of await all()) assert.deepEqual([b.version, b.motionstep, b.warnings, b.powered, b.drives], [b.version, 4, 0, true, [true, true, true]])
})

test('the serial number and the calibration are kept in flash: without the factory step the same power-on does not balance', { skip }, () => {
  const file = files.at(-1), named = names(file)
  const board = new Board(image(file))
  board.hall(1, 0, 1)
  board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  assert.notEqual(value(board.machine, named, 'motionstep'), 4)
})

test('lifted by its handle, the wheel does not start balancing; put down, it does', { skip }, () => {
  const file = files.at(-1), named = names(file), board = new Board(prepared(file).flash)
  board.hall(1, 0, 1); board.lifted(true)
  board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  assert.equal(value(board.machine, named, 'motionstep'), 2)
  board.lifted(false); board.run(1.5)
  assert.equal(value(board.machine, named, 'motionstep'), 4)
})

test('without a button press the program holds its power on for a moment and then lets go', { skip }, async () => {
  const board = new Board(prepared(files.at(-1)).flash)
  board.run(1.8); assert.equal(board.powered, true)
  board.run(1.2); assert.equal(board.powered, false)
})

test('the serial number used is made up, and is one the programs accept', () => {
  assert.match(SERIAL, /^KSSE6[1-9].{11}$/)
})
