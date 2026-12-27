// Tests for the external flash: first the chip by itself, with what Winbond's W25Q64JV datasheet says (docs/sources.md [170]:
// 8.2 for the commands, 7.1 for the status bits, 9.6 for the times), then with KingSong's program writing its logs to it.
// The program's side is from its code (docs/controller/reference.md, "The external flash").
// Run: node --test sim/engine/test/extflash.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, files, names, value, image } from './versions.js'
import { prepared } from './made.js'
import { Clock } from '../clock.js'
import { ExternalFlash } from '../extflash.js'
import { rides, events } from '../ridelog.js'
import { Board } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Pack, connect as plug } from '../pack.js'
import { Display, connect as show } from '../display.js'

const HZ = 72_000_000, MS = HZ / 1000

// A chip and a way to talk to it: send() selects it, sends bytes and gives back what came during each
function setup(more = {}) {
  const clock = new Clock(), chip = new ExternalFlash({ clock, hz: HZ, ...more })
  const send = (...bytes) => { chip.select(0); const back = bytes.map(b => chip.exchange(b)); chip.select(1); return back }
  const read = (address, n) => send(3, address >> 16, address >> 8 & 255, address & 255, ...new Array(n).fill(0xFF)).slice(4)
  const write = (address, ...data) => { send(6); send(2, address >> 16, address >> 8 & 255, address & 255, ...data); clock.advance(clock.now + 3 * MS) }
  const status = () => send(5, 0xFF)[1]
  return { clock, chip, send, read, write, status }
}

test('90 with address 0 gives the maker EF and the device 16, in turn', () => {
  assert.deepEqual(setup().send(0x90, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF).slice(4), [0xEF, 0x16, 0xEF, 0x16])
})

test('a new chip reads FF everywhere; what was programmed reads back, across a page and from the last address to the first', () => {
  const t = setup()
  assert.deepEqual(t.read(0x123456, 3), [255, 255, 255])
  t.write(0x1000FE, 1, 2); t.write(0x100100, 3)
  assert.deepEqual(t.read(0x1000FD, 5), [255, 1, 2, 3, 255])
  t.write(0x7FFFFF, 9); t.write(0, 8)
  assert.deepEqual(t.read(0x7FFFFF, 2), [9, 8])
})

test('nothing is programmed or erased without write enable, and each needs its own', () => {
  const t = setup()
  t.send(2, 0, 0, 0, 0x55); t.clock.advance(3 * MS)
  assert.deepEqual([t.read(0, 1), t.chip.programs, t.chip.refused], [[255], 0, 1])
  t.write(0, 0x55)
  assert.equal(t.status(), 0)                                  // the latch is clear again after the program
  t.send(2, 0, 0, 1, 0x55); t.send(0xD8, 0, 0, 0); t.clock.advance(3000 * MS)
  assert.deepEqual([t.read(0, 2), t.chip.erases], [[0x55, 255], 0])
  t.send(6); assert.equal(t.status(), 2)
  t.send(4); assert.equal(t.status(), 0)                       // write disable
})

test('a program can only turn 1 bits into 0', () => {
  const t = setup()
  t.write(16, 0b11001100); t.write(16, 0b10101010)
  assert.deepEqual(t.read(16, 1), [0b10001000])
})

test('a program that runs over the end of its 256-byte page goes on at the page\'s start; of more than 256 bytes the last 256 count', () => {
  const t = setup()
  t.write(0x2FE, 1, 2, 3)
  assert.deepEqual([t.read(0x2FE, 3), t.read(0x200, 2)], [[1, 2, 255], [3, 255]])
  t.write(0x400, ...new Array(256).fill(0), 7)
  assert.deepEqual(t.read(0x400, 2), [7, 0])
})

test('D8 sets the 64 KB block that holds the address to FF, and no other; C7 the whole chip', () => {
  const t = setup()
  for (const a of [0x1FFFF, 0x20000, 0x2FFFF, 0x30000]) t.write(a, 0)
  t.send(6); t.send(0xD8, 2, 0x12, 0x34); t.clock.advance(t.clock.now + 200 * MS)
  assert.deepEqual([0x1FFFF, 0x20000, 0x2FFFF, 0x30000].map(a => t.read(a, 1)[0]), [0, 255, 255, 0])
  t.send(6); t.send(0xC7); t.clock.advance(t.clock.now + 21000 * MS)
  assert.deepEqual([0x1FFFF, 0x30000].map(a => t.read(a, 1)[0]), [255, 255])
})

test('an erase cut short, or with a byte too many, is not done', () => {
  const t = setup(); t.write(0, 0)
  t.send(6); t.send(0xD8, 0, 0); t.send(0xD8, 0, 0, 0, 0)
  assert.deepEqual([t.read(0, 1), t.chip.erases], [[0], 0])
})

test('busy for the typical 0.8 ms after a program and 150 ms after a block erase: the status says so and every other command is ignored', () => {
  const t = setup()
  t.send(6); t.send(2, 0, 0, 0, 0x11); assert.equal(t.status(), 3)
  t.clock.advance(790 * MS / 1000); assert.equal(t.status(), 3)
  assert.deepEqual(t.read(0, 1), [0]); t.send(6)                  // ignored: nobody drives the line, and it reads 0 here
  t.clock.advance(810 * MS / 1000); assert.equal(t.status(), 0); assert.deepEqual(t.read(0, 1), [0x11])
  const from = t.clock.now
  t.send(6); t.send(0xD8, 0, 0, 0)
  t.clock.advance(from + 149 * MS); assert.deepEqual(t.send(5, 0xFF, 0xFF).slice(1), [3, 3])
  t.clock.advance(from + 151 * MS); assert.equal(t.status(), 0); assert.deepEqual(t.read(0, 1), [255])
})

test('not selected it hears nothing', () => {
  const t = setup(); t.chip.exchange(6); assert.equal(t.status(), 0); assert.equal(t.chip.bytes, 2)
})

test('its contents carry over to a chip in the next life, and what that one changes leaves the copy alone', () => {
  const a = setup(); a.write(0x400000, 1, 2)
  const kept = a.chip.contents(), b = setup({ contents: kept }); b.write(0x400002, 3)
  assert.deepEqual([b.read(0x400000, 4), setup({ contents: kept }).read(0x400000, 4), a.read(0x400002, 1)], [[1, 2, 3, 255], [1, 2, 255, 255], [255]])
})

test('a log that has gone round is read from its oldest record: the first one after the erased part', () => {
  const t = setup(), record = (slot, time) => t.write(0x400000 + slot * 64, 0x90, 0x10, 0x45, 0x01, time)
  record(0, 3); record(0x7FFE, 1); record(0x7FFF, 2)
  assert.deepEqual(rides(t.chip).map(r => [r.slot, r.end]), [[0x7FFE, 0xFFFFFF01], [0x7FFF, 0xFFFFFF02], [0, 0xFFFFFF03]])
})

// ---- With KingSong's program ----

// Switch a wheel on, ride it up to speed and to a stop, switch it off. external: the chip's contents, or null for a board without it
function ride(file, external, ridden = true, during = () => {}) {
  const board = new Board(prepared(file).flash, { external }), wheel = new Wheel(RIDDEN), named = names(file), v = name => value(board.machine, named, name)
  show(board, new Display({})); for (const line of [3, 4]) plug(board, line, new Pack({}))
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  let fastest = 0
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5)
  if (ridden) {
    wheel.held = false
    // lean forward, then back until it stands, and hold it there
    for (let i = 0; i < 600; i++) { wheel.lean = (i < 200 ? 4 : -4) * Math.PI / 180; board.run(0.02); fastest = Math.max(fastest, wheel.velocity * 3.6); if (i > 200 && wheel.velocity <= 0.05) break }
    wheel.held = true; board.run(1.5)
  }
  during(board, wheel, v)
  const shown = { odometer: v('readoutmeter'), trip: v('currentmeter'), volts: v('TotalVol_show') / 100, kmh: fastest, metres: wheel.place[0] }
  board.button(true); board.run(3); board.button(false)
  while (!board.off && board.time < 40) board.run(0.05)
  return { board, wheel, shown }
}

const newest = files.at(-1)

test('after a ride and a switch-off one ride record is at 400000, with the ride\'s speed, distance and times, and the marks are never needed', { skip }, () => {
  const { board, wheel, shown } = ride(newest, undefined), chip = board.external
  assert.equal(board.off, true); assert.equal(wheel.fallen, false)
  const log = rides(chip)
  assert.equal(log.length, 1)
  const [r] = log
  assert.deepEqual([r.slot, r.kind], [0, 0xF0])
  // against the wheel's own model, not the program's: the program filters its speed, so its highest is a little lower
  assert.ok(shown.kmh > 8 && Math.abs(r.fastest - shown.kmh) <= 1.5, `${r.fastest} against ${shown.kmh} km/h`)
  assert.ok(Math.abs(r.trip * 1000 - shown.metres) <= 100 + 0.03 * shown.metres, `${r.trip} km against ${shown.metres} m`)
  // against what the program itself held at the end
  assert.deepEqual([r.odometer, Math.round(r.trip * 10)], [shown.odometer, Math.floor(shown.trip / 100)])
  assert.ok(Math.abs(r.volts.end - shown.volts) <= 1 && r.volts.lowest <= r.volts.end && r.volts.highest >= r.volts.end, JSON.stringify(r.volts))
  // the clock was never set, so it runs from the date in the program (0800de58): 2015-01-14 17:42:55, in seconds since 1970
  const epoch = Date.UTC(2015, 0, 14, 17, 42, 55) / 1000
  assert.ok(r.start >= epoch && r.start <= epoch + 2 && r.end > r.start + 5 && r.end <= epoch + board.time + 1, `${r.start} to ${r.end}, from ${epoch}`)
  assert.deepEqual([chip.erases, chip.refused], [0, 0])
})

test('the event log has the switch-on, the start of balancing and the switch-off, each with the state of that moment', { skip }, () => {
  const { board } = ride(newest, undefined), log = events(board.external)
  assert.deepEqual(log.map(e => e.kind).filter(k => k !== 3), [0x01, 0x04, 0xF0])
  const off = log.find(e => e.kind === 0xF0)
  assert.ok(Math.abs(off.kmh) < 3 && off.volts > 70 && off.volts < 84.5, JSON.stringify(off))
  assert.ok(log.every((e, i) => i === 0 || e.time >= log[i - 1].time))
})

test('a fall writes the 27 seconds before it: the state every 0.42 s', { skip }, () => {
  const { board, wheel } = ride(newest, undefined, false, (board, wheel) => { board.run(30); wheel.held = false; wheel.balancing = false; wheel.roll = 0.02; board.run(6) })
  assert.equal(wheel.fallen, true)
  const log = events(board.external), at = log.findIndex(e => e.kind === 0xE0)
  assert.ok(at >= 0, 'no record of the cut-off')
  assert.ok(Math.abs(log[at].roll) >= 38 && Math.abs(log[at].roll) < 75,                       // the program cuts the motor from 40 degrees at a stand
    JSON.stringify(log[at]))
  const before = log.filter(e => e.kind === 0 && e.time <= log[at].time)
  assert.ok(before.length >= 55 && before.length <= 64, `${before.length} records before it`)
  assert.ok(Math.abs(log[at].time - before[0].time - 27) <= 2, `${log[at].time - before[0].time} s`)
})

test('the next power-on finds the end of both logs and adds to them', { skip }, () => {
  const first = ride(newest, undefined, false), second = ride(newest, first.board.external.contents(), false)
  assert.deepEqual(rides(second.board.external).map(r => [r.slot, r.kind]), [[0, 0xF0], [1, 0xF0]])
  assert.ok(events(second.board.external).length > events(first.board.external).length)
  assert.equal(second.board.external.erases, 0)
})

// A 20-byte message F9 with this sub-command: the data, then the check sum of the battery commands (CRC-16, polynomial 1021)
function asked(sub, ...data) {
  const bytes = [0xAA, 0x55, ...data, ...new Array(14 - data.length).fill(0), 0xF9, sub]; let sum = 0
  for (const byte of bytes.slice(2)) { sum ^= byte << 8; for (let i = 0; i < 8; i++) sum = (sum & 0x8000 ? sum << 1 ^ 0x1021 : sum << 1) & 0xFFFF }
  return [...bytes, sum >> 8, sum & 255]
}

test('a phone reads both logs with F9: 23 and 61 for the events, A3 and E1 for the rides; 10 and 90 with a date clear them', { skip }, () => {
  const kept = ride(newest, undefined, false).board.external.contents(), board = new Board(prepared(newest).flash, { external: kept }), out = []
  board.hall(1, 0, 1); board.button(true); board.run(1.5); board.button(false); board.run(2)
  board.machine.parts.serial1.sent = byte => out.push(byte)
  const say = (message, seconds = 1) => { out.length = 0; board.phone(message); board.run(seconds); return Buffer.from(out).toString('hex').split(/(?=aa55)/).filter(m => m.slice(32, 34) === 'f9') }
  const chip = board.external, inHex = (address, n) => Array.from({ length: n }, (_, i) => chip.at(address + i).toString(16).padStart(2, '0')).join('')
  say([0xAA, 0x55, ...new Array(14).fill(0), 0x9B, 0x14, 0x5A, 0x5A])                        // the model request, with which every app starts
  const [r] = rides(chip), list = events(chip)
  assert.match(say(asked(0x23))[0], new RegExp(`^aa55${(list.length - 1).toString(16).padStart(2, '0')}00`))      // the number of the oldest, counted back from the newest, 0
  assert.deepEqual(say(asked(0x61), 2).map(m => m.slice(34, 36) + m.slice(40)), list.map(e => `8b${inHex(e.slot * 64, 64)}`))
  assert.equal(say(asked(0xA3))[0].slice(4, 8), '0000')
  assert.deepEqual(say(asked(0xE1)).map(m => m.slice(34, 36) + m.slice(40)), [`7b${inHex(0x400000 + r.slot * 64, 64)}`])
  const date = [1, 0, 0x07, 0xEA, 12, 27, 3, 4, 5]
  say(asked(0x90, ...date), 7); assert.deepEqual([rides(chip).length, events(chip).length, inHex(0x600000, 4)], [0, list.length, '90104501'])
  say(asked(0x10, ...date), 7); assert.deepEqual([events(chip).length, inHex(0x200000, 4), chip.erases], [0, '90104501', 66])
})

test('without the chip every byte reads 0: the program takes the logs for full, sends its erases and goes on', { skip }, () => {
  const { board } = ride(newest, null, false)
  assert.equal(board.external, null); assert.equal(board.off, true); assert.equal(board.machine.stopped, null)
})
