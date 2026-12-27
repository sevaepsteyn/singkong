// The one queue into serial line 1: messages go whole and one after another, whoever writes them. First on a line made by
// hand; then on controller 2.55 with a phone behind the bridge and the Wheel settings panel's commands at the same time.
// Run: node --test sim/bluetooth/test/inbox.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Inbox } from '../inbox.js'
import { Bridge } from '../bridge.js'
import { Board } from '../../engine/board.js'
import { prepared } from '../../engine/test/made.js'
import { files } from '../../engine/test/versions.js'

const file = files.find(f => f.includes('_v255')), skip = !file && 'needs the decrypted controller file of 2.55'
const command = (n, ...data) => [0xAA, 0x55, ...data, ...Array(14 - data.length).fill(0), n, 0x14, 0x5A, 0x5A]
// A line made by hand: the time, and what was put on it
const line = () => ({ time: 0, fed: [], machine: { parts: { serial1: {} } }, phone(bytes) { this.fed.push([this.time, bytes]) } })

test('two writers\' messages go in the order they came, each after the one before has gone and a pause', () => {
  const board = line(), inbox = new Inbox(board, { pause: 0.01 }), a = {}, b = {}
  inbox.put([1, 1], { owner: a }); inbox.put([2, 2], { owner: b }); inbox.put([3, 3], { owner: a }); inbox.put([9], { first: true })
  for (let i = 0; i < 100; i++) { inbox.step(); board.time += 0.001 }
  assert.deepEqual(board.fed.map(f => f[1]), [[9], [1, 1], [2, 2], [3, 3]])
  for (let k = 1; k < 4; k++) assert.ok(board.fed[k][0] - board.fed[k - 1][0] >= 0.01 + board.fed[k - 1][1].length * 10 / 115200)
})

test('a writer that goes takes only its own waiting messages along; a new board starts empty; the oldest go when too many wait', () => {
  const board = line(), inbox = new Inbox(board, { most: 3 }), a = {}, lost = []
  inbox.put([1], { owner: a }); inbox.put([2]); inbox.forget(a); inbox.step()
  assert.deepEqual(board.fed.map(f => f[1]), [[2]])
  for (const k of [1, 2, 3, 4, 5]) inbox.put([k], { dropped: bytes => lost.push(bytes[0]) })
  assert.deepEqual([inbox.waiting, lost], [3, [1, 2]])
  inbox.attach(line()); assert.equal(inbox.waiting, 0)
})

test('a bridge on a shared queue leaves the stepping to its owner, and close() drops only the phone\'s writes', () => {
  const board = line(), inbox = new Inbox(board), bridge = new Bridge(board, { inbox, wire: false })
  bridge.write(command(0x63)); inbox.put(command(0x88)); bridge.step()
  assert.equal(board.fed.length, 0); assert.equal(inbox.waiting, 2)
  bridge.close(); inbox.step(); assert.deepEqual(board.fed.map(f => f[1][16]), [0x88])
})

test('controller 2.55: a phone and the settings panel write at once, and every message is taken', { skip }, () => {
  const board = new Board(prepared(file).flash), inbox = new Inbox(board), bridge = new Bridge(board, { inbox }), got = []
  const run = seconds => { for (let i = 0; i < seconds / 0.02; i++) { board.run(0.02); got.push(...bridge.step()); inbox.step() } }
  board.hall(1, 0, 1); board.button(true); run(1.5); board.button(false); run(2.5)
  // ten idle times from the panel among ten questions for the serial number from the phone. 3F answers with the time it set
  for (let k = 0; k < 10; k++) { bridge.write(command(0x63)); inbox.put(command(0x3F, 1, 0, 100 + k, 0)) }
  run(1)
  assert.equal(got.filter(m => m[16] === 0xB3).length, 10)
  assert.deepEqual(got.filter(m => m[16] === 0x3F).map(m => m[4]), Array.from({ length: 10 }, (_, k) => 100 + k))
})
