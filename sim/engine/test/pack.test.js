// The simulator's battery pack: it must answer the controller's requests with the bytes KingSong's own battery program
// sends. The reference replies in pack-frames.json come from that program, run in the emulator with every reading at
// zero (sim/pack_frames.py); tools/verify.py checks that they still do.
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { Pack, frame, FAULTS } from '../pack.js'

const reference = JSON.parse(readFileSync(new URL('./pack-frames.json', import.meta.url)))
const bytes = text => [...text].map(c => c.charCodeAt(0))
const text = list => String.fromCharCode(...list)
// a pack with every reading at zero, as the battery program's memory is at power-on: no volts, no amps, 0 kelvin
const zero = number => new Pack({ number, cells: new Array(20).fill(0), temperatures: new Array(8).fill(-273), ampHours: 0 })
// give a pack a whole message and return its answer as text
const ask = (pack, message) => { let answer = null; for (const b of bytes(message)) answer = pack.receive(b) ?? answer; return answer && text(answer) }

test('a message is ~, the text, a checksum that brings the sum of the text to zero, and a carriage return', () => {
  assert.equal(text(frame('250146', 0x42, [1])).slice(0, -5), '~25014642E00201')
  assert.equal(text(frame('250146', 0x42, [1])), reference.requests['42'][0])
})

test('with every reading at zero it answers each of the four requests exactly as KingSong\'s battery program does', () => {
  for (const [command, [request, reply]] of Object.entries(reference.requests)) assert.equal(ask(zero(2), request), reply, `command ${command}`)
})

test('its status message is the program\'s, healthy and with each fault flag', () => {
  assert.deepEqual(Object.keys(reference.status).filter(n => n !== 'healthy').sort(), [...FAULTS.keys()].sort())
  for (const [fault, message] of Object.entries(reference.status)) {
    const pack = zero(1); if (fault !== 'healthy') pack.faults.add(fault)
    assert.equal(text(pack.status()), message, fault)
  }
})

test('it answers nothing to a message with a wrong checksum, to half a message, or to a command it does not know', () => {
  const pack = zero(2)
  assert.equal(ask(pack, '~25014642E00201FD31\r'), null)
  assert.equal(ask(pack, '~25014642E00201FC30\r'), null)                                   // wrong in the checksum's high byte
  assert.equal(ask(pack, '~25014642E002'), null)
  assert.equal(ask(pack, reference.requests['42'][0]), reference.requests['42'][1])           // and it is ready for the next one
  assert.equal(ask(pack, text(frame('250146', 0x99, [1]))), null)
})

test('its measurements carry the cells in millivolts, the temperatures in tenths of a kelvin, then amperes and volts in hundredths', () => {
  const pack = new Pack({ number: 1, cells: new Array(20).fill(4.1), temperatures: new Array(8).fill(25) }); pack.amps = -12.5
  const reply = ask(pack, reference.requests['42'][0]), hex = (at, n) => parseInt(reply.slice(13 + at * 2, 13 + (at + n) * 2), 16)
  assert.equal(reply.slice(0, 13), '~25014642E0A8')
  assert.equal(hex(2, 1), 20); assert.equal(hex(3, 2), 4100); assert.equal(hex(41, 2), 4100)
  assert.equal(hex(43, 1), 8); assert.equal(hex(44, 2), 2980); assert.equal(hex(58, 2), 2980)
  assert.equal(hex(60, 2), 0x10000 - 1250); assert.equal(hex(62, 2), 8200)
})

test('it counts the sound requests it gets, by command', () => {
  const pack = zero(1)
  ask(pack, reference.requests['42'][0]); ask(pack, reference.requests['42'][0]); ask(pack, reference.requests['C1'][0]); ask(pack, '~25014642E00201FD31\r')
  assert.deepEqual([...pack.asked], [[0x42, 2], [0xC1, 1]])
})

test('a pack can report a battery model\'s state: its volts spread over the cells, a share of its current, its charge', () => {
  const pack = new Pack({ ampHours: 10 })
  pack.reads(72, -2.5, 0.5)
  assert.deepEqual(pack.cells, new Array(20).fill(3.6))
  assert.equal(pack.volts, 72); assert.equal(pack.amps, -2.5); assert.equal(pack.left, 5)
  // in the measurements message: cells in mV from byte 3; then, after the eight temperatures, current, volts and charge left in hundredths, and the capacity
  const text = String.fromCharCode(...pack.measurements()), data = text.slice(13, -5).match(/../g).map(h => parseInt(h, 16)), at = k => data[k] << 8 | data[k + 1]
  assert.equal(at(3), 3600); assert.equal(at(41), 3600)
  assert.deepEqual([at(60) << 16 >> 16, at(62), at(64), at(67)], [-250, 7200, 500, 1000])
})
