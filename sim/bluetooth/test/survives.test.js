// What a phone's commands change in the chip's flash, and what survives a power-off: controller 2.55 behind the bridge,
// with the display and both packs. The flash is compared before and after each command. Addresses are the chip's:
// the saved settings are a block of 272 bytes kept twice, at 0803C000 and 0803C800 (read: 0801881c writes it).
// docs/bluetooth-feasibility.md, "What a phone's commands change, and what survives". Takes about two minutes.
// Run: node --test sim/bluetooth/test/survives.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files } from '../../engine/test/versions.js'
import { prepared } from '../../engine/test/made.js'
import { Board } from '../../engine/board.js'
import { BASE } from '../../engine/controller.js'
import { Display, connect as show } from '../../engine/display.js'
import { Pack, connect as plug } from '../../engine/pack.js'
import { Bridge } from '../bridge.js'
import { isStatus, crc } from '../audit.js'

const file = files.find(f => f.includes('_v255')), skip = !file && 'needs the decrypted controller file of 2.55'
const ascii = text => [...text].map(c => c.charCodeAt(0))
const command = (n, data = [], tail = [0x14, 0x5A, 0x5A]) => [0xAA, 0x55, ...data, ...Array(14 - data.length).fill(0), n, ...tail]
const summed = (n, sub, data = []) => { const m = command(n, data, [sub, 0, 0]); const c = crc(m.slice(2, 18)); m[18] = c >> 8; m[19] = c & 255; return m }
const SETTINGS = [0x0803C000, 0x0803C800]            // the two copies
const ALARMS = 0x4E, LOCK = 0x90, PASSWORD = 0x92, IDLE = 0xA0, SERIAL = 0x62      // places in the block

// A wheel that is switched on, lifted, with a bridge that holds nothing back
function wheel() {
  const w = { bridge: null, board: null, last: null }
  // Power-on with this flash: a new board, as after the power was off
  w.power = flash => {
    w.board = new Board(flash); show(w.board, new Display()); for (const line of [3, 4]) plug(w.board, line, new Pack())
    if (w.bridge) w.bridge.attach(w.board); else w.bridge = new Bridge(w.board, { held: [] })
    w.board.lifted(true); w.board.button(true); w.run(1.5); w.board.button(false); w.run(2.5)
    w.send(command(0x9B))
  }
  w.run = seconds => { const out = []; for (let t = 0; t < seconds; t += 0.02) { w.board.run(0.02); out.push(...w.bridge.step()) } return out }
  // Write a command; the answers that are not status messages
  w.send = (bytes, seconds = 1) => { w.bridge.write(bytes); return w.run(seconds).filter(m => !isStatus(m)) }
  // The pages (by address) that differ from the last look, and the flash
  w.changed = () => {
    const now = w.board.flash(), pages = new Set()
    if (w.last) for (let i = 0; i < now.length; i++) if (now[i] !== w.last[i]) pages.add(BASE + i - i % 0x800)
    w.last = now
    return [...pages]
  }
  w.at = (address, n = 1) => [...w.board.flash().slice(address - BASE, address - BASE + n)]
  w.setting = (place, n = 1) => { const [a, b] = SETTINGS.map(page => w.at(page + place, n)); assert.deepEqual(a, b, 'the two copies agree'); return a }
  w.power(prepared(file, 'KSSE61SIMULATED00').flash); w.changed()
  return w
}

test('questions change nothing in flash; a setting, the lock and a password are written to both copies of the settings at once', { skip }, () => {
  const w = wheel()
  for (const n of [0x5E, 0x45, 0x98, 0x3F, 0x99, 0x63]) assert.equal(w.send(command(n)).length, 1, `${n.toString(16)} is answered`)
  assert.deepEqual(w.changed(), [], 'six questions: no byte of flash changed')

  assert.deepEqual(w.setting(ALARMS, 8), [18, 0, 19, 0, 20, 0, 20, 0], 'a new wheel: alarms at 18, 19, 20 km/h and tilt-back at 20')
  const [answer] = w.send(command(0x85, [20, 0, 25, 0, 30, 0, 35, 0, ...ascii('123456')]))
  assert.equal(answer[16], 0xA4, 'the alarm command is answered with A4')
  assert.deepEqual(w.changed(), SETTINGS, 'within a second, and only the two settings pages')
  assert.deepEqual(w.setting(ALARMS, 8), [20, 0, 25, 0, 30, 0, 35, 0])

  w.send(command(0x3F, [1, 0, 900 & 255, 900 >> 8]))
  assert.deepEqual([w.changed(), w.setting(IDLE, 2)], [SETTINGS, [900 & 255, 900 >> 8]], 'the idle time: 600 s on a new wheel, now 900')

  assert.equal(w.setting(LOCK)[0], 0)
  assert.deepEqual([...w.send(command(0x5D, [1]))[0].slice(2, 4), w.send(command(0x5E))[0][2]], [1, 0, 1], 'locked, and it says so')
  assert.deepEqual([w.changed(), w.setting(LOCK)], [SETTINGS, [1]])

  assert.deepEqual(w.setting(PASSWORD, 4), [255, 255, 255, 255], 'no password: four bytes FF')
  assert.equal(w.send(command(0x41, ascii('1234')))[0][16], 0x43, 'setting a password is answered with 43')
  assert.deepEqual([w.changed(), w.setting(PASSWORD, 4)], [SETTINGS, ascii('1234')], 'the password is in flash as plain text')

  // Power-off by the phone's command, then on again: a new board that has only the flash
  w.send(command(0x40), 3)
  assert.equal(w.board.powered, false, 'command 40 switches the wheel off')
  assert.deepEqual(w.changed(), [0x0803A000], 'switching off writes to one more page, 0803A000, and not to the settings')
  w.power(w.board.flash())
  assert.equal(w.send(command(0x45))[0][2], 1, 'a phone must now log in: the password is asked for')
  assert.deepEqual(w.send(command(0x5E)), [], 'and until it does, its other questions get no answer')
  const login = w.send(command(0x44, ascii('1234')))[0]
  assert.deepEqual([login[16], login[2]], [0x46, 0], 'logged in with the password')
  assert.equal(w.send(command(0x5E))[0][2], 1, 'still locked after the power was off')
  assert.deepEqual(w.send(command(0x3F))[0].slice(4, 6), [900 & 255, 900 >> 8], 'the idle time too')
  assert.deepEqual(w.send(command(0x98))[0].slice(4, 12), [20, 0, 25, 0, 30, 0, 35, 0], 'and the alarms')
})

test('factory settings (66) puts the settings back, lock and password included, and keeps the serial number', { skip }, () => {
  const w = wheel()
  w.send(command(0x85, [20, 0, 25, 0, 30, 0, 35, 0, ...ascii('123456')])); w.send(command(0x3F, [1, 0, 900 & 255, 900 >> 8]))
  w.send(command(0x5D, [1])); w.send(command(0x41, ascii('1234')))
  w.changed()
  assert.deepEqual(w.send(command(0x66), 3), [], 'the command is not answered')
  const pages = w.changed()
  for (const page of SETTINGS) assert.ok(pages.includes(page), 'both copies are rewritten')
  assert.deepEqual([w.setting(ALARMS, 8), w.setting(IDLE, 2), w.setting(LOCK), w.setting(PASSWORD, 4)], [[18, 0, 19, 0, 20, 0, 20, 0], [600 & 255, 600 >> 8], [0], [255, 255, 255, 255]])
  assert.equal(String.fromCharCode(...w.setting(SERIAL, 17)), 'KSSE61SIMULATED00', 'the serial number stays')
  assert.equal(w.send(command(0x5E))[0][2], 0, 'not locked any more: the reset took the lock off without the reply the unlock command needs')
  assert.equal(w.board.powered, true, 'the wheel stays on')
})

test('update starts, when the bridge does not hold them: the controller\'s mark, the battery file\'s start, the display\'s message', { skip }, () => {
  const w = wheel()
  // 70: the mark 55AAAA55 at 0803D000, no answer, and the program goes on; at the next start the program erases the mark
  assert.deepEqual(w.send(command(0x70), 2), [], '70 is not answered')
  assert.deepEqual([w.changed(), w.at(0x0803D000, 4)], [[0x0803D000], [0x55, 0xAA, 0xAA, 0x55]])
  assert.equal(w.send(command(0x9B))[0][16], 0xBB, 'the program still runs and answers')
  w.send(command(0x40), 3); w.power(w.board.flash())
  assert.deepEqual(w.at(0x0803D000, 4), [255, 255, 255, 255], 'with no bootloader in the simulator, the program starts as usual and erases the mark')
  w.changed()

  // 7A step 10: the start of a battery file; the controller answers step 30 and notes the file's length and sum at 08020800
  const [answer] = w.send(summed(0x7A, 0x10, [0x12, 0x34, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x00, 0x10]), 2)
  assert.deepEqual([answer[16], answer[17]], [0x7A, 0x30])
  assert.deepEqual(w.changed(), [0x08020800])

  // 1D step 10: passed on to the display as its B0; the model display does not answer, and flash stays as it is
  assert.deepEqual(w.send(summed(0x1D, 0x10), 2), [])
  assert.deepEqual(w.changed(), [])
})
