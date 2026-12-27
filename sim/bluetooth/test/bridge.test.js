// The bridge between the simulated wheel's Bluetooth line and a radio: messages out are cut where the line goes quiet, what
// the controller says to its Bluetooth module is answered and kept from the phone, the phone's writes reach the line one
// at a time with a pause between, and the command that starts a controller update is held back.
// The first tests use a line made by hand; the last ones KingSong's controller 2.55, and need its decrypted file.
// Run: node --test sim/bluetooth/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Bridge } from '../bridge.js'
import { Board } from '../../engine/board.js'
import { prepared } from '../../engine/test/jobs.js'
import { files } from '../../engine/test/versions.js'

const text = s => [...s].map(c => c.charCodeAt(0))
// A phone's 20-byte command with nothing in it but its number
const command = n => [0xAA, 0x55, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, n, 0x14, 0x5A, 0x5A]
const ASK = [0xBC, 1, 0, 0, 0x13, 0]

// A line made by hand, with the parts of a board the bridge uses: the time, the serial line's "sent", and phone()
function line() {
  const serial1 = { sent: null }
  const board = { time: 0, fed: [], machine: { parts: { serial1 } }, phone(bytes) { this.fed.push([this.time, [...bytes]]) } }
  // the controller sends these bytes, 0.1 ms apart, starting now; the time moves on with them
  board.says = bytes => { for (const b of bytes) { serial1.sent(b); board.time += 0.0001 } }
  return board
}

test('a message is given out when the line has been quiet after it', () => {
  const board = line(), bridge = new Bridge(board)
  board.says([0xAA, 0x55, 1, 2])
  assert.deepEqual(bridge.step(), [], 'not while it may still be going on')
  board.time += 0.01
  assert.deepEqual(bridge.step(), [[0xAA, 0x55, 1, 2]])
  assert.deepEqual(bridge.step(), [], 'only once')
})

test('messages with a pause between them stay apart, in order', () => {
  const board = line(), bridge = new Bridge(board)
  board.says([1, 2, 3]); board.time += 0.08; board.says([4, 5]); board.time += 0.08; board.says([6])
  board.time += 0.01
  assert.deepEqual(bridge.step(), [[1, 2, 3], [4, 5], [6]])
})

test('the question to the Bluetooth module is answered on the line and kept from the phone', () => {
  const board = line(), bridge = new Bridge(board, { name: 'KSN-S16P-' })
  board.says(ASK); board.time += 0.01
  assert.deepEqual(bridge.step(), [], 'the phone does not see it')
  board.time += 0.02; bridge.step()
  assert.deepEqual(board.fed.map(f => f[1]), [[0xBC, 0, 0, 0, 0x13, ...text('KSN-S16P-'), 0]])
})

test('the name the controller sets, and its AT text, are kept from the phone too; the name is remembered', () => {
  const board = line(), bridge = new Bridge(board)
  board.says([0xBC, 9, 0, 0, 0x12, ...text('KSN-S16P-')]); board.time += 0.05
  board.says([...text('AT+ULKTE'), 0]); board.time += 0.05
  assert.deepEqual(bridge.step(), [])
  assert.equal(bridge.wanted, 'KSN-S16P-')
})

test('the phone\'s writes reach the line whole, one at a time, with a pause of the wheel\'s time between', () => {
  const board = line(), bridge = new Bridge(board, { pause: 0.01 })
  bridge.write(command(0x9B)); bridge.write(command(0x63)); bridge.write(command(0x88))
  assert.equal(bridge.waiting, 3)
  bridge.step()
  assert.deepEqual(board.fed.map(f => f[1][16]), [0x9B], 'one for now')
  bridge.step()
  assert.equal(board.fed.length, 1, 'no more while no time has passed')
  board.time += 0.005; bridge.step()
  assert.equal(board.fed.length, 1, 'nor after half the pause')
  board.time += 0.007; bridge.step()                 // the pause counts from when the write's 20 bytes have gone: 1.7 ms
  board.time += 0.012; bridge.step()
  assert.deepEqual(board.fed.map(f => f[1]), [command(0x9B), command(0x63), command(0x88)])
  assert.ok(board.fed[1][0] - board.fed[0][0] >= 0.01 && board.fed[2][0] - board.fed[1][0] >= 0.01)
  assert.equal(bridge.waiting, 0)
})

test('a write is not fed while the controller is sending, so that it never lands in the middle', () => {
  // (the two directions are separate wires; this only keeps the bridge's own module answers and the phone's writes in order)
  const board = line(), bridge = new Bridge(board)
  board.says(ASK); board.time += 0.01; bridge.step()
  bridge.write(command(0x9B))
  board.time += 0.02; bridge.step(); board.time += 0.02; bridge.step()
  assert.deepEqual(board.fed.map(f => f[1][0]), [0xBC, 0xAA], 'the module\'s answer first, then the phone\'s write')
})

test('the command that starts a controller update is held back and reported; the rest pass', () => {
  const dropped = []
  const board = line(), bridge = new Bridge(board, { report: (what, bytes) => dropped.push([what, bytes[16]]) })
  bridge.write(command(0x70)); bridge.write(command(0x5D)); bridge.write([1, 2, 3])
  for (let i = 0; i < 4; i++) { board.time += 0.02; bridge.step() }
  assert.deepEqual(board.fed.map(f => f[1]), [command(0x5D), [1, 2, 3]], 'lock commands and odd bytes pass: the line is the wheel\'s own')
  assert.deepEqual(dropped, [['held back', 0x70]])
  const open = new Bridge(line(), { held: [] })
  open.write(command(0x70)); assert.equal(open.waiting, 1, 'unless asked to let it through')
})

test('a queue nobody empties does not grow for ever', () => {
  const bridge = new Bridge(line(), { most: 5 })
  for (let i = 0; i < 9; i++) bridge.write(command(i))
  assert.equal(bridge.waiting, 5)
})

test('after a power cycle the bridge listens to the new board', () => {
  const first = line(), bridge = new Bridge(first)
  bridge.write(command(0x63))
  const second = line(); bridge.attach(second)
  assert.equal(bridge.waiting, 0, 'what waited for the old chip is gone')
  second.says([7]); second.time += 0.01
  assert.deepEqual(bridge.step(), [[7]])
})

const file = files.find(f => f.includes('_v255')), skip = !file && 'needs the decrypted controller file of 2.55'

test('controller 2.55: the model request through the bridge brings the model, then the status messages', { skip }, () => {
  const board = new Board(prepared(file).flash), bridge = new Bridge(board)
  const got = []
  const run = seconds => { for (let i = 0; i < seconds / 0.02; i++) { board.run(0.02); got.push(...bridge.step()) } }
  board.hall(1, 0, 1); board.button(true); run(1.5); board.button(false); run(2.5)
  assert.deepEqual(got, [], 'nothing for the phone before it asks: the module talk stays inside')
  assert.equal(bridge.wanted, null, 'the module had the right name, so the controller did not set one')
  bridge.write(command(0x9B)); run(2.1)
  assert.equal(String.fromCharCode(...got[0].slice(2, 14)), 'KS-S16P-0255')
  assert.ok(got.every(m => m[0] === 0xAA && m[1] === 0x55), 'every message for the phone starts AA 55')
  assert.deepEqual([...new Set(got.map(m => m.length))].sort((a, b) => a - b), [20, 71, 103])
  const count = n => got.filter(m => m[16] === n).length
  assert.ok([0xA9, 0xB9, 0xF5, 0xF6, 0xC9].every(n => count(n) === 4 || count(n) === 5), 'each kind twice a second, in 2.1 s')
})

test('controller 2.55: three requests written at once are all answered', { skip }, () => {
  const board = new Board(prepared(file).flash), bridge = new Bridge(board)
  const got = []
  const run = seconds => { for (let i = 0; i < seconds / 0.02; i++) { board.run(0.02); got.push(...bridge.step()) } }
  board.hall(1, 0, 1); board.button(true); run(1.5); board.button(false); run(2.5)
  bridge.write(command(0x63)); bridge.write(command(0x63)); bridge.write(command(0x63)); run(0.5)
  assert.equal(got.filter(m => m[16] === 0xB3).length, 3)
  bridge.write(command(0x70)); run(0.5)
  assert.ok(board.powered && !board.machine.stopped, 'the update command did not reach the chip')
})

// What KingSong's iPhone app wrote when it connected to the replay helper on 2026-12-26, from the helper's log as the owner
// gave it: 20 bytes each. Those that end in a checksum (CRC-16, polynomial 1021, over bytes 2 to 17) are built here with
// it, and the test checks two of them against the bytes in the log, so the checksum is right.
const crc = data => { let c = 0; for (const x of data) { c ^= x << 8; for (let i = 0; i < 8; i++) c = (c & 0x8000 ? c << 1 ^ 0x1021 : c << 1) & 0xFFFF } return c }
const plain = (n, payload = []) => [0xAA, 0x55, ...payload, ...Array(14 - payload.length).fill(0), n, 0x14, 0x5A, 0x5A]
const summed = (n, sub, payload = []) => { const m = [0xAA, 0x55, ...payload, ...Array(14 - payload.length).fill(0), n, sub], c = crc(m.slice(2)); return [...m, c >> 8, c & 255] }
const CLOCK = [1, 0, 0xEA, 0x07, 12, 26, 14, 42, 46]                  // 2026-12-26 14:42:46, as the phone sent it

test('the checksum of the app\'s longer commands is the one in the log', () => {
  assert.deepEqual(summed(0xF9, 0x01, CLOCK).slice(17), [0x01, 0xF2, 0x66])
  assert.deepEqual(summed(0x74, 0x01, text('654321')).slice(17), [0x01, 0xBD, 0x39])
})

test('controller 2.55 answers the iPhone app\'s opening writes through the bridge', { skip }, async () => {
  const { Display, connect: show } = await import('../../engine/display.js')
  const { Pack, connect: plug } = await import('../../engine/pack.js')
  const board = new Board(prepared(file, 'KSSE61SIMULATED00').flash), bridge = new Bridge(board)
  show(board, new Display()); for (const n of [3, 4]) plug(board, n, new Pack())
  let got = []
  const run = seconds => { for (let i = 0; i < seconds / 0.02; i++) { board.run(0.02); got.push(...bridge.step()) } }
  board.hall(1, 0, 1); board.button(true); run(1.5); board.button(false); run(2.5)
  // the opening burst: all written at once, as the app does within a tenth of a second
  const burst = [plain(0x9B), plain(0x45), summed(0xF9, 0x01, CLOCK), plain(0x63), plain(0xE5), plain(0xE6),
                 plain(0x8A, [8]), plain(0x1B, [2]), summed(0x74, 0x01, text('654321')), summed(0x75, 0x01, text('654321')), plain(0x00)]
  for (const write of burst) bridge.write(write)
  run(3)
  const answer = (n, sub) => got.find(m => m.length === 20 && m[16] === n && (sub === undefined || m[17] === sub))
  const words = m => String.fromCharCode(...m.slice(2, 16), ...m.slice(17)).replace(/\0/g, '')
  assert.equal(words(answer(0xBB)).slice(0, 12), 'KS-S16P-0255', 'the model')
  assert.ok(answer(0x46), 'the answer to "is a password set"')
  assert.equal(String.fromCharCode(...answer(0xB3).slice(2, 16), ...answer(0xB3).slice(17)), 'KSSE61SIMULATED00', 'the serial number: one that is plainly made up')
  // the clock is asked a little later: asked 30 ms after it was set, it still gave the old time
  bridge.write(summed(0xF9, 0x01)); run(0.5)
  const clock = answer(0xF9, 0x01)
  assert.deepEqual(clock.slice(4, 9), [0xEA, 0x07, 12, 26, 14], 'the controller\'s clock gives back the date and hour the phone set')
  assert.deepEqual(clock.slice(18), [crc(clock.slice(2, 18)) >> 8, crc(clock.slice(2, 18)) & 255], 'with a right checksum')
  assert.match(String.fromCharCode(...answer(0xE5).slice(2, 16)), /^KSS16/, 'battery 1\'s version text, from the pack')
  assert.match(String.fromCharCode(...answer(0xE6).slice(2, 16)), /^KSS16/, 'battery 2\'s')
  assert.ok(answer(0x8A) && answer(0x1B), 'the two settings reads')
  assert.deepEqual([answer(0x74, 0x01).slice(2, 5), answer(0x75, 0x01).slice(2, 5)], [[1, 0, 1], [1, 0, 1]], 'the batteries\' unlock code was taken')
  assert.ok(got.filter(m => m[16] === 0xA9).length >= 5, 'and the status messages run')
  assert.ok(got.every(m => [20, 71, 103].includes(m.length)), 'no two messages ran together')
})
