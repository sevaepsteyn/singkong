// Tests for a port of the chip's pins, from the chip's manual (RM0008 Rev 21, chapter 9). No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Pins } from '../pins.js'

const BASE = 0x40010800, CRL = 0, CRH = 4, IDR = 8, ODR = 0xC, BSRR = 0x10, BRR = 0x14, LCKR = 0x18
function setup(start) {
  const pins = new Pins(start); pins.base = BASE
  return { pins, set: (o, v) => pins.write(BASE + o, 4, v), get: o => pins.read(BASE + o, 4) }
}

test('after reset every pin is a floating input, unless the port is given other values', () => {
  const t = setup()
  assert.deepEqual([t.get(CRL), t.get(CRH), t.get(ODR), t.get(IDR)], [0x44444444, 0x44444444, 0, 0])
  assert.equal(setup({ high: 0x88844444 }).get(CRH), 0x88844444)
})

test('an output pin is set and cleared through the data register and the two short-cut registers', () => {
  const t = setup()
  t.set(CRL, 0x44434444)                                    // pin 4: push-pull output
  t.set(BSRR, 0x10); assert.deepEqual([t.get(ODR), t.pins.level(4), t.get(IDR)], [0x10, 1, 0x10])
  t.set(BRR, 0x10); assert.deepEqual([t.get(ODR), t.pins.level(4)], [0, 0])
  t.set(ODR, 0xFFFF); t.set(BSRR, 0x10 << 16); assert.equal(t.get(ODR), 0xFFEF)
  t.set(BSRR, 0x10 << 16 | 0x10); assert.equal(t.get(ODR) & 0x10, 0x10)      // set wins over clear
})

test('a watcher is told when an output pin changes, and only then', () => {
  const t = setup(), seen = []
  t.pins.watch(4, level => seen.push(level))
  t.set(BSRR, 0x10)                                         // still an input: nothing is driven
  t.set(CRL, 0x44434444); t.set(BRR, 0x10); t.set(BRR, 0x10); t.set(BSRR, 0x10); t.set(BSRR, 0x20)
  assert.deepEqual(seen, [1, 0, 1])
})

test('an input pin reads what is outside; with nothing outside, its pull resistor decides', () => {
  const t = setup()
  t.set(CRL, 0x44444488); t.set(ODR, 1)                     // pins 0 and 1: inputs with a pull, up for pin 0 and down for pin 1
  assert.equal(t.get(IDR) & 7, 1)
  t.pins.drive(0, 0); t.pins.drive(1, 1); t.pins.drive(2, 1)
  assert.equal(t.get(IDR) & 7, 6)
  t.pins.drive(0, null); assert.equal(t.get(IDR) & 7, 7)
  assert.equal(t.pins.level(2), 1)
})

test('the setting of a pin can be read, and the lock register keeps what was written', () => {
  const t = setup()
  t.set(CRH, 0x4444444B); t.set(LCKR, 0x10700)
  assert.deepEqual([t.pins.mode(8), t.pins.mode(9), t.get(LCKR)], [0xB, 4, 0x10700])
})

test('a listener is told when the board changes the level on a pin', () => {
  const t = setup(), seen = []
  t.pins.sense(6, level => seen.push(level))
  t.pins.drive(6, 1); t.pins.drive(6, 1); t.pins.drive(6, 0); t.pins.drive(7, 1); t.pins.drive(6, null)
  assert.deepEqual(seen, [1, 0])
})
