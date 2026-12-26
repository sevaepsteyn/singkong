// The simulator's display: it must take the controller's 21-byte messages and answer in the next transfer with the bytes
// KingSong's own display program queues. The reference replies in display-frames.json come from that program, run in
// the emulator (sim/display_frames.py); tools/verify.py checks that they still do.
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { Display, message } from '../display.js'

const reference = JSON.parse(readFileSync(new URL('./display-frames.json', import.meta.url)))
const bytes = hex => hex.match(/../g).map(h => parseInt(h, 16))
const hex = list => list.map(b => b.toString(16).padStart(2, '0')).join('')
// one transfer: select low, the bytes one by one, select high. Returns what came back
const transfer = (display, out) => { display.select(0); const back = out.map(b => display.exchange(b)); display.select(1); return back }
const idle = new Array(21).fill(0)

test('a message is A5 55, 15 bytes, their sum with the low byte first, and two zeros', () => {
  assert.equal(hex(message([1, 2, 25, 80, 80])), reference['01'][0])
})

test('it answers each kind of message in the next transfer, with the bytes KingSong\'s display program queues', () => {
  for (const [kind, [sent, reply]] of Object.entries(reference)) {
    const display = new Display()
    assert.equal(hex(transfer(display, bytes(sent))), hex(idle), `type ${kind}: nothing comes back during the message itself`)
    assert.equal(hex(transfer(display, idle)).slice(0, 30), reply, `type ${kind}`)
  }
})

test('a reply is sent once: the transfer after it brings zeros', () => {
  const display = new Display()
  transfer(display, bytes(reference['01'][0])); transfer(display, idle)
  assert.equal(hex(transfer(display, idle)), hex(idle))
})

test('it keeps the last message and counts them', () => {
  const display = new Display()
  transfer(display, message([1, 2, 25, 80, 80, 0, 0, 0, 0, 3, 79]))
  assert.deepEqual([display.messages, display.last[0], display.last[2], display.last[10]], [1, 1, 25, 79])
  assert.deepEqual(display.status, { screen: 2, kmh: 25, amps: 3, volts: 79, error: 0 })
  transfer(display, message([1, 3, 31]))
  assert.deepEqual([display.messages, display.status.kmh], [2, 31])
})

test('it takes nothing from a message with a wrong sum, without the start mark, or sent while it is not selected', () => {
  const display = new Display(), good = bytes(reference['01'][0])
  transfer(display, good.with(5, good[5] + 1))
  transfer(display, good.with(0, 0xA4))
  for (const b of good) display.exchange(b)
  assert.equal(display.messages, 0)
  assert.equal(hex(transfer(display, idle)), hex(idle))
})

test('with music mode on, the last byte of the live-status reply is C8', () => {
  const display = new Display(); display.music = true
  transfer(display, bytes(reference['01'][0]))
  const back = transfer(display, idle)
  assert.deepEqual([back[12], back[13], back[14]], [0xC8, 0xD0, 0])
})

test('the version it reports can be set', () => {
  const display = new Display({ version: [1, 8] })
  transfer(display, bytes(reference['23'][0]))
  assert.deepEqual(transfer(display, idle).slice(3, 8), [0x23, 2, 0, 0x08, 1])
})

test('once its select line is high again it puts nothing on the bus, even in the middle of an answer', () => {
  const display = new Display()
  transfer(display, bytes(reference['01'][0]))
  assert.deepEqual(transfer(display, [0, 0]), [0, 0xA5])                        // the transfer is cut short after two bytes
  assert.equal(display.exchange(0), 0)
})
