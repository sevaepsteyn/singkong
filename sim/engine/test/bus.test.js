// Tests for the bus, which passes each address outside flash and RAM to the part of the chip that owns it, and for the plain
// register block that stands in for parts not yet modelled. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Bus, Registers } from '../bus.js'

// A part that logs what it is asked and answers reads with a fixed value
const part = (log, value = 0) => ({ read(a, size) { log.push(['r', a, size]); return value }, write(a, size, v) { log.push(['w', a, size, v]) } })

test('an address goes to the part whose range holds it', () => {
  const bus = new Bus(), a = [], b = []
  bus.add(0x40000000, 0x400, part(a, 5)); bus.add(0x40000400, 0x400, part(b, 6))
  assert.equal(bus.read(0x400003FC, 4), 5)
  assert.equal(bus.read(0x40000400, 2), 6)
  bus.write(0x40000404, 1, 9)
  assert.deepEqual([a, b], [[['r', 0x400003FC, 4]], [['r', 0x40000400, 2], ['w', 0x40000404, 1, 9]]])
})

test('an address with nothing behind it is an error that names the address', () => {
  const bus = new Bus()
  bus.add(0x40000000, 0x400, part([]))
  assert.throws(() => bus.read(0x60000000, 4), /nothing at 60000000/)
  assert.throws(() => bus.write(0x40000400, 4, 1), /nothing at 40000400/)
})

test('two parts may not share an address', () => {
  const bus = new Bus()
  bus.add(0x40000000, 0x400, part([]))
  assert.throws(() => bus.add(0x400003FC, 0x400, part([])), /already/)
})

test('the bus calls before() ahead of every use, so that the clock can catch up first', () => {
  const bus = new Bus(), order = []
  bus.before = () => order.push('before')
  bus.add(0x40000000, 0x400, { read() { order.push('read'); return 0 }, write() { order.push('write') } })
  bus.read(0x40000000, 4); bus.write(0x40000000, 4, 1)
  assert.deepEqual(order, ['before', 'read', 'before', 'write'])
})

test('a bit-band address reads and writes one bit of a register', () => {
  const bus = new Bus(), registers = new Registers()
  bus.add(0x40000000, 0x30000, registers)
  registers.write(0x40010C0C, 4, 0x00008001)
  const alias = bit => 0x42000000 + 0x10C0C * 32 + bit * 4
  assert.deepEqual([bus.read(alias(0), 4), bus.read(alias(1), 4), bus.read(alias(15), 4)], [1, 0, 1])
  bus.write(alias(1), 4, 1); bus.write(alias(15), 4, 0); bus.write(alias(31), 4, 0xFF); bus.write(alias(4), 4, 0xFE)   // only bit 0 of the value counts
  assert.equal(registers.read(0x40010C0C, 4), 0x80000003)
})

test('a bit-band address for RAM uses the memory the bus was given', () => {
  const bus = new Bus(), words = new Map([[0x20000100, 0x10]])
  bus.memory = { read32: a => words.get(a) ?? 0, write32: (a, v) => words.set(a, v >>> 0) }
  assert.equal(bus.read(0x22000000 + 0x100 * 32 + 4 * 4, 4), 1)
  bus.write(0x22000000 + 0x100 * 32 + 31 * 4, 4, 1)
  assert.equal(words.get(0x20000100), 0x80000010)
})

test('a plain register keeps what was written, in bytes, halves or words, and starts as 0 or as given', () => {
  const r = new Registers({ start: { 0x40010800: 0x44444444 } })
  assert.equal(r.read(0x40010800, 4), 0x44444444)
  assert.equal(r.read(0x40010804, 4), 0)
  r.write(0x40010801, 1, 0xAB); r.write(0x40010802, 2, 0xFFFF1234)
  assert.equal(r.read(0x40010800, 4), 0x1234AB44)
  assert.deepEqual([r.read(0x40010802, 2), r.read(0x40010803, 1)], [0x1234, 0x12])
  r.write(0x40010800, 4, 0xF0000000)
  assert.equal(r.read(0x40010800, 4), 0xF0000000)
})

test('a made-up answer changes what is read, an effect sees what was written, and both are noted as used', () => {
  const seen = []
  const r = new Registers({
    answers: { 0x40021000: (value, machine) => (value | 2 | machine.extra) >>> 0 },
    effects: { 0x40022010: (value, machine) => seen.push([value, machine.extra]) },
  })
  r.machine = { extra: 0x100 }
  r.write(0x40021000, 4, 1)
  assert.equal(r.read(0x40021000, 4), 0x103)
  assert.deepEqual([...r.used], [0x40021000])
  r.write(0x40022011, 1, 0x7F)
  assert.deepEqual(seen, [[0x7F00, 0x100]])                 // the written bits, in their place in the register
  assert.deepEqual([...r.used].sort(), [0x40021000, 0x40022010])
})

test('the register block lists every register that was touched, with its value', () => {
  const r = new Registers({ start: { 0x40010800: 4 } })
  r.write(0x40010C00, 4, 7); r.read(0x40011000, 4)
  assert.deepEqual(r.values(), new Map([[0x40010800, 4], [0x40010C00, 7]]))
  assert.equal(r.word(0x40010C00), 7)
})
