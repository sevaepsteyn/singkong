// Tests for the parts of the battery's chip. Expected values are worked out by hand from the user manual of the sister chips
// BAT32A239 and BAT32A279 (docs/sources.md [140]; "manual" below, with its section) and the BAT32G157's datasheet ([61]). What the
// manual does not say, and is made up, is marked so. No firmware is needed.
// Run: node --test sim/engine/test/bat32.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Machine } from '../machine.js'
import { Interrupts } from '../bat32-interrupts.js'
import { Flash, DataFlash } from '../bat32-flash.js'
import { Pins } from '../bat32-pins.js'
import { Serial } from '../bat32-serial.js'
import { Transfers } from '../bat32-transfer.js'
import { Converter } from '../bat32-converter.js'
import { Timer } from '../bat32-timer.js'
import { Watchdog } from '../bat32-watchdog.js'
import { Thumb } from './thumb.js'
import { Idle } from '../bat32-idle.js'

const HZ = 48_000_000

// A machine with a program that starts at the label "main" and has one handler, at "handler", for the chip's interrupt 2, switched on
function chip(code) {
  const m = new Machine({ small: true }), base = 0x08000000, table = new Uint8Array(0x100), view = new DataView(table.buffer)
  view.setUint32(0, 0x20001000, true); view.setUint32(4, base + 0x100 + code.offset('main') | 1, true); view.setUint32(4 * 18, base + 0x100 + code.offset('handler') | 1, true)
  m.load(base, table); m.load(base + 0x100, code.image(0).slice(8)); m.reset(base); m.system.write(0xE000E100, 4, 4)
  return m
}

// ---- interrupts: manual 26.3 and 26.4.1 ------------------------------------------------------------------------------
const flags = () => { const asked = [], system = { request: n => asked.push(n), line: null }; return { asked, system, part: new Interrupts({ system }) } }

test('interrupts: a source asks only when its flag is up and its mask is off; sources n and n + 32 share interrupt n', () => {
  const { asked, part } = flags()
  part.raise(22); assert.deepEqual(asked, [])                                   // after reset everything is masked
  assert.equal(part.read(0x58, 1), 1); assert.equal(part.read(0x158, 1), 1)     // flag 22 at +58, its mask at +158
  part.write(0x158, 1, 0); assert.deepEqual(asked, [22])                        // allowed while the flag is up: it asks now
  part.write(0x58, 1, 0); assert.equal(part.read(0x58, 1), 0)                   // the program clears it
  part.write(0x159, 1, 0); part.raise(22 + 32); assert.deepEqual(asked, [22, 22])
  assert.equal(part.read(0x58, 4), 0x100)
  part.write(0x59, 1, 0); part.write(0x58, 1, 1); assert.deepEqual(asked, [22, 22, 22])      // the program may set a flag itself
})

test('interrupts: the line to the processor stays up while any of its flags is up, and asks once for each rise', () => {
  const { asked, part, system } = flags()
  part.write(0x104, 2, 0); part.raise(1); part.raise(33)
  assert.deepEqual(asked, [1]); assert.equal(system.line(1), true)
  part.write(0x4, 1, 0); assert.equal(system.line(1), true)                     // 33 is still up
  part.write(0x5, 1, 0); assert.equal(system.line(1), false); assert.deepEqual(asked, [1])
})

test('interrupts: a handler that does not clear its flag is started again; one that does runs once', () => {
  // The handler counts in RAM, and clears the flag at 40006008 only at a given visit
  const run = visits => {
    const m = chip(new Thumb().at('main').b('main').at('handler').set(0, 0x20000100).ldr(1, 0, 0).adds(1, 1).str(1, 0, 0).cmp(1, visits).bne('out')
      .set(2, 0x40006008).movs(3, 0).strb(3, 2, 0).at('out').leave())
    const part = new Interrupts({ system: m.system })
    m.bus.add(0x40006000, 0x180, part); m.run(10)
    part.write(0x40006108, 1, 0); part.raise(2); m.run(500)
    return m.core.read32(0x20000100)
  }
  assert.equal(run(1), 1); assert.equal(run(3), 3)
})

// ---- flash: manual 35.3 and 35.4; times from the datasheet [61] ------------------------------------------------------
const flash = () => {
  const memory = new Uint8Array(0x1000).fill(0xFF), stalls = [], data = new DataFlash()
  const part = new Flash({ hz: HZ, data, stall: c => stalls.push(c), memory: { read8: a => memory[a - 0x08000000], load: (a, bytes) => memory.set(bytes, a - 0x08000000) } })
  data.controller = part
  const open = (first, second, kind = 0) => { part.write(0x0C, 4, kind); part.write(0x20, 4, 0xF1); part.write(0x04, 4, first); part.write(0x08, 4, second) }
  return { memory, stalls, data, part, open }
}

test('flash: a byte is written after the steps of the manual, stops the processor for 24 us, and "finished" must be cleared', () => {
  const { part, data, stalls, open } = flash()
  data.write(0x08500200, 1, 0x12); assert.equal(data.read(0x08500200, 1), 0xFF); assert.equal(part.refused, 1)
  open(0xAA, 0x55); data.write(0x08500200, 1, 0x12)
  assert.equal(data.read(0x08500200, 1), 0x12); assert.deepEqual(stalls, [1152])                 // 24 us x 48 MHz
  assert.equal(part.read(0, 4), 1)
  data.write(0x08500201, 1, 0x34); assert.equal(data.read(0x08500201, 1), 0xFF)                  // not cleared: nothing happens
  part.write(0, 4, 1); assert.equal(part.read(0, 4), 0)
  data.write(0x08500202, 2, 0xBEEF); assert.equal(data.read(0x08500200, 4), 0xBEEFFF12)
})

test('flash: a page of 512 bytes is erased in 4 ms, and only that page; the program flash works the same way', () => {
  const { part, data, memory, stalls, open } = flash()
  data.bytes.fill(0); open(0x55, 0xAA, 0x10); data.write(0x08500204, 4, 0xFFFFFFFF)
  assert.deepEqual([0x1FF, 0x200, 0x3FF, 0x400].map(o => data.bytes[o]), [0, 0xFF, 0xFF, 0]); assert.deepEqual(stalls, [192_000])
  part.write(0, 4, 1); memory.fill(0); part.program(0x08000200, 4, 0xFFFFFFFF)
  assert.deepEqual([0x1FF, 0x200, 0x3FF, 0x400].map(o => memory[o]), [0, 0xFF, 0xFF, 0])
})

test('flash: the two work registers can be written only while the protection is open with its key', () => {
  const { part, data } = flash()
  for (const key of [0, 0xF0, 0x01, 0xE1]) { part.write(0x20, 4, key); part.write(4, 4, 0xAA); part.write(8, 4, 0x55); data.write(0x08500200, 1, 0); assert.deepEqual([part.read(4, 4), part.read(8, 4)], [0, 0]) }
  assert.equal(part.refused, 4); assert.equal(data.read(0x08500200, 1), 0xFF)
})

test('flash: writing only turns 1 bits into 0 (general knowledge of flash, not the manual)', () => {
  const { part, data, open } = flash()
  open(0xAA, 0x55); data.write(0x08500200, 1, 0xF0); part.write(0, 4, 1); data.write(0x08500200, 1, 0x3C)
  assert.equal(data.read(0x08500200, 1), 0x30)
})

test('a stalled processor runs nothing for that time while the clock and its events go on, and an interrupt waits', () => {
  const m = chip(new Thumb().at('main').movs(0, 0).at('loop').adds(0, 1).b('loop').at('handler').leave()), seen = []
  m.run(100)
  const before = m.core.r[0], from = m.clock.now
  m.clock.after(500, () => { seen.push(m.clock.now - from); m.system.request(2) }); m.stall(1000)
  m.run(500); assert.equal(m.core.r[0], before); assert.equal(m.clock.now - from, 1000); assert.deepEqual(seen, [500]); assert.equal(m.taken[18], 0)
  m.run(11); assert.equal(m.taken[18], 1); assert.equal(m.core.r[0], before + 5)          // the handler's one instruction, then five rounds of two
})

// ---- pins: the register list [60]; manual chapter 2 for what the registers do ----------------------------------------
test('pins: set, clear and read; port D is the upper half of the second word', () => {
  const pins = new Pins(), seen = []
  assert.equal(pins.read(0x10, 4), 0xFFFFFFFF); assert.equal(pins.read(0x52, 2), 0xFFF7)       // after reset: inputs, analog but for PB03
  assert.equal(pins.read(0x20, 4), 0x00080400); assert.equal(pins.read(0x24, 4), 0x00010000); assert.equal(pins.read(0x2C, 4), 0x00030000)       // and four pull-ups
  pins.watch('D', 9, level => seen.push(level))
  pins.write(0x56, 2, 0xFFFF & ~(1 << 9)); pins.write(0x16, 2, 0xFFFF & ~(1 << 9))             // digital, then output: it drives 0
  pins.write(0x66, 2, 1 << 9); assert.equal(pins.read(0x86, 2), 1 << 9); assert.equal(pins.read(0x06, 2), 1 << 9); assert.equal(pins.read(0x84, 4), 0x02000000)
  pins.write(0x76, 2, 1 << 9); assert.equal(pins.read(0x86, 2), 0)
  pins.write(0x16, 2, 0xFFFF); assert.deepEqual(seen, [0, 1, 0])                                // an input again: it drives nothing, and says nothing
})

test('pins: for a wire with a pull-up, a pin that becomes an input lets go: 1, where watch() says nothing', () => {
  const pins = new Pins(), seen = []; pins.write(0x56, 2, 0xFFFF & ~(1 << 9))
  pins.follow('D', 9, level => seen.push(level)); pins.write(0x16, 2, 0xFFFF & ~(1 << 9)); pins.write(0x16, 2, 0xFFFF); assert.deepEqual(seen, [0, 1])
  pins.write(0x66, 2, 1 << 9); pins.write(0x16, 2, 0xFFFF & ~(1 << 9)); assert.deepEqual(seen, [0, 1])                 // an output that is 1: no change
})

test('pins: an input reads what the board does, else its pull-up; an analog pin reads 0; an open drain lets go', () => {
  const pins = new Pins()
  pins.drive('D', 4, 1); assert.equal(pins.level('D', 4), 0)                                      // still analog
  pins.write(0x56, 2, 0xFFEF); assert.equal(pins.level('D', 4), 1); pins.drive('D', 4, 0); assert.equal(pins.level('D', 4), 0)
  pins.drive('D', 4, null); assert.equal(pins.level('D', 4), 0); pins.write(0x26, 2, 0x10); assert.equal(pins.level('D', 4), 1)
  pins.write(0x56, 2, 0xFFBF); pins.write(0x46, 2, 0x40); pins.write(0x66, 2, 0x40); pins.write(0x16, 2, 0xFFBF)
  assert.equal(pins.driven('D', 6), 1); assert.equal(pins.level('D', 6), 1)
  pins.drive('D', 6, 0); assert.equal(pins.level('D', 6), 0); assert.equal(pins.driven('D', 6), 1)
})

// ---- serial: manual chapter 19 ----------------------------------------------------------------------------------------
// A unit set up as KingSong's program does: 115,385 bits a second, or with another divider
function serial(divider = 103, mode = 0x22) {
  const clock = new Clock(), asked = [], out = [], part = new Serial({ clock, signal: s => asked.push([clock.now, s]), sources: ['st', 'sr', 'sre'] })
  part.sent = b => out.push([clock.now, b])
  part.write(0x14, 2, 3); part.write(0x16, 2, 1)
  part.write(0x08, 2, mode); part.write(0x0A, 2, 0x122); part.write(0x0C, 2, 0x8097); part.write(0x0E, 2, 0x4097)
  part.write(0x110, 2, divider << 9); part.write(0x112, 2, divider << 9); part.write(0x12, 2, 3)
  return { clock, asked, out, part }
}

test('serial: a byte takes ten bits of 2 x 2 x (103 + 1) cycles; "sent" asks after the stop bit; status bits follow', () => {
  const { clock, asked, out, part } = serial()
  assert.equal(part.read(0x10, 2), 3); assert.equal(part.byteTime, 4160)                          // 48 MHz / 416 = 115,385 (19.7.3)
  part.write(0x110, 1, 0x41); assert.equal(part.read(0, 2), 0x40)                                 // it went straight to the shift register
  part.write(0x110, 1, 0x42); assert.equal(part.read(0, 2), 0x60)                                 // this one waits
  clock.advance(4159); assert.deepEqual(out, [])
  clock.advance(4160); assert.deepEqual(out, [[4160, 0x41]]); assert.deepEqual(asked, [[4160, 'st']]); assert.equal(part.read(0, 2), 0x40)
  clock.advance(9000); assert.deepEqual(out, [[4160, 0x41], [8320, 0x42]]); assert.equal(asked.length, 2); assert.equal(part.read(0, 2), 0)
})

test('serial: with the lowest mode bit set "sent" asks when the buffer is free, not at the end (19.3.3)', () => {
  const { clock, asked, part } = serial(103, 0x23)
  part.write(0x110, 1, 1); part.write(0x110, 1, 2); clock.advance(20_000)
  assert.deepEqual(asked, [[0, 'st'], [4160, 'st']])
})

test('serial: received bytes, the flag for an unread one, and clearing it (19.3.7, 19.3.8)', () => {
  const { clock, asked, part } = serial()
  part.feed([0x7E, 0x31]); clock.advance(4160)
  assert.deepEqual(asked, [[4160, 'sr']]); assert.equal(part.read(2, 2), 0x20); assert.equal(part.read(0x112, 1), 0x7E); assert.equal(part.read(2, 2), 0)
  part.feed([0x32]); clock.advance(3 * 4160)                                       // the second is not read before the third comes
  assert.equal(part.read(2, 2), 0x21); assert.equal(part.read(0x112, 1), 0x32); assert.equal(part.read(2, 2), 1)
  part.write(6, 2, 1); assert.equal(part.read(2, 2), 0); assert.equal(asked.length, 3)
})

test('serial: a third byte takes the place of the one that waits, with an error flag; stopping ends the byte on the wire (19.3.8, 19.3.10)', () => {
  const { clock, asked, out, part } = serial()
  for (const byte of [1, 2, 3]) part.write(0x110, 1, byte)
  assert.equal(part.read(0, 2), 0x61); clock.advance(10_000); assert.deepEqual(out.map(o => o[1]), [1, 3])
  part.write(0x110, 1, 4); clock.advance(11_000); part.write(0x14, 2, 1); clock.advance(30_000)
  assert.equal(out.length, 2); assert.equal(asked.length, 2); assert.equal(part.read(0, 2) & 0x60, 0)
})

test('serial: with its own error source chosen, an overrun asks for that and not for "received" (19.3.4)', () => {
  const { clock, asked, part } = serial()
  part.write(0x14, 2, 2); part.write(0x0E, 2, 0x4497); part.write(0x12, 2, 2)
  part.feed([1, 2]); clock.advance(9000); assert.deepEqual(asked.map(a => a[1]), ['sr', 'sre'])
})

test('serial: a channel that is stopped hears nothing; settings that are not modelled stop the run', () => {
  const { clock, asked, part } = serial()
  part.write(0x14, 2, 2); assert.equal(part.read(0x10, 2), 1); part.feed([1]); clock.advance(10_000); assert.deepEqual(asked, [])
  part.write(0x0E, 2, 0x4197); assert.throws(() => part.write(0x12, 2, 2), /not modelled/)          // parity
  const slow = serial(); slow.part.write(0x14, 2, 3); slow.part.write(0x16, 2, 5); slow.part.write(0x110, 2, 77 << 9); slow.part.write(0x12, 2, 3)
  assert.equal(slow.part.byteTime, 10 * 2 * 78 * 32)                                                  // 48 MHz / 4,992 = 9,615
})

// ---- transfers: manual chapter 24, its example 24.4.2 (2) ---------------------------------------------------------------
test('transfers: a block goes out byte by byte as each "sent" asks; the last one switches the entry off and interrupts', () => {
  const m = new Machine({ small: true }), raised = [], { clock, bus, core } = m
  const part = new Transfers({ bus, raise: s => raised.push([clock.now, s]) }), out = []
  const line = new Serial({ clock, signal: s => part.signal(s), sources: [10, 11, 12] }); line.sent = b => out.push(b)
  bus.add(0x40005000, 0x40, part); bus.add(0x40041200, 0x120, line)
  for (const [o, v] of [[0x16, 1], [0x08, 0x22], [0x0C, 0x8097], [0x110, 103 << 9], [0x12, 1]]) line.write(0x40041200 + o, 2, v)
  const text = [0x7E, 0x31, 0x32, 0x0D], block = 0x20000040 + 5 * 16
  core.load(0x20000400, text); core.write8(0x2000000D, 5)                                    // entry 13 ("sent" of unit 1 [60]) uses block 5
  core.write16(block, 0x24); core.write16(block + 2, 1); core.write16(block + 4, 4); core.write16(block + 6, 4); core.write32(block + 8, 0x20000400); core.write32(block + 12, 0x40041310)
  part.write(0x40005008, 4, 0x200003FF); assert.equal(part.read(0x40005008, 4), 0x20000000)
  part.write(0x40005001, 1, 0x20)
  part.write(0x40005011, 1, 0x20); assert.equal(part.moves, 0)                               // without the key nothing is asked (made up from KingSong's use)
  part.write(0x4000500C, 4, 0xF1); part.write(0x40005011, 1, 0x20)
  assert.equal(core.read16(block + 4), 3); assert.equal(core.read32(block + 8), 0x20000401); assert.equal(core.read32(block + 12), 0x40041310)
  clock.advance(3 * 4160 - 1); assert.deepEqual(raised, []); assert.equal(part.read(0x40005000, 4), 0x2000)
  clock.advance(5 * 4160); assert.deepEqual(out, text); assert.equal(part.read(0x40005000, 4), 0)
  assert.deepEqual(raised, [[3 * 4160, 10], [4 * 4160, 10]])                                 // with the last move, and when the last byte has gone
  assert.equal(core.read16(block + 4), 0)
})

test('transfers: several units each time, 16 bits wide, to rising addresses; repeat mode stops the run', () => {
  const m = new Machine({ small: true }), raised = [], part = new Transfers({ bus: m.bus, raise: s => raised.push(s) }), { core } = m
  m.bus.add(0x40005000, 0x40, part)
  core.load(0x20000400, [1, 2, 3, 4, 5, 6, 7, 8]); core.write8(0x2000000A, 0)
  core.write16(0x20000040, 0x4C); core.write16(0x20000042, 2); core.write16(0x20000044, 2); core.write32(0x20000048, 0x20000400); core.write32(0x2000004C, 0x20000500)
  part.write(0x40005008, 4, 0x20000000); part.write(0x40005001, 1, 4)
  part.signal(22); assert.equal(core.read32(0x20000500), 0x04030201); assert.equal(core.read32(0x20000504), 0)
  part.signal(22); assert.equal(core.read32(0x20000504), 0x08070605); assert.deepEqual(raised, [22])
  part.signal(22); assert.deepEqual(raised, [22, 22])                                        // switched off: the processor gets it
  core.write16(0x20000040, 0x4D); part.write(0x40005001, 1, 4); assert.throws(() => part.signal(22), /not modelled/)
})

test('transfers: with neither address set to move on, every unit is read from the same place', () => {
  const m = new Machine({ small: true }), part = new Transfers({ bus: m.bus, raise: () => {} }), { core } = m
  m.bus.add(0x40005000, 0x40, part); core.load(0x20000400, [1, 2]); core.write8(0x2000000A, 0)
  core.write16(0x20000040, 8); core.write16(0x20000042, 2); core.write16(0x20000044, 2); core.write32(0x20000048, 0x20000400); core.write32(0x2000004C, 0x20000500)
  part.write(0x40005008, 4, 0x20000000); part.write(0x40005001, 1, 4); part.signal(22)
  assert.equal(core.read16(0x20000500), 0x0101); assert.equal(core.read32(0x20000048), 0x20000400); assert.equal(core.read32(0x2000004C), 0x20000502)
})

// ---- converter: manual 15.2.2 (table 15-3), 15.3, 15.4.2 ------------------------------------------------------------------
test('converter: 45 periods of its clock, 12 bits, and the start bit clears itself in the single setting', () => {
  const clock = new Clock(), asked = [], levels = { 0: 0.5, 1: 0.25, 0x81: 1 }
  const part = new Converter({ clock, signal: s => asked.push([clock.now, s]), source: 22, input: n => levels[n] })
  part.write(2, 1, 8); part.write(8, 1, 1); part.write(0, 1, 0x29); part.write(0, 1, 0xA9)
  clock.advance(44); assert.deepEqual(asked, []); clock.advance(45); assert.deepEqual(asked, [[45, 22]])
  assert.equal(part.read(0x0E, 2), 1024); assert.equal(part.read(0x0F, 1), 4); assert.equal(part.read(0, 1), 0x29)
  part.write(8, 1, 0x81); part.write(0, 1, 0x81); clock.advance(45 + 45 * 32); assert.equal(part.read(0x0E, 2), 4095)       // the slowest clock
  part.write(0, 1, 0x80); clock.advance(100_000); assert.equal(asked.length, 2)                                             // not switched on: no start
  part.write(2, 1, 0x88); assert.throws(() => part.write(0, 1, 0xA9), /not modelled/)
})

test('converter: in the other setting it goes on by itself; another input or a new start ends the one that runs (15.4)', () => {
  const clock = new Clock(), asked = [], levels = { 0: 0.5, 1: 0.25 }
  const part = new Converter({ clock, signal: () => asked.push(clock.now), source: 22, input: n => levels[n] })
  part.write(2, 1, 0); part.write(0, 1, 0xA9); clock.advance(100); assert.deepEqual(asked, [45, 90]); assert.equal(part.read(0, 1), 0xA9)
  part.write(8, 1, 1); clock.advance(144); assert.equal(asked.length, 2); clock.advance(145); assert.deepEqual(asked, [45, 90, 145]); assert.equal(part.read(0x0E, 2), 1024)
})

// ---- timer: manual 6.3.2, 6.3.3, 6.8.1 -------------------------------------------------------------------------------------
test('timer: an interval is (data + 1) counts of the chosen clock; a new value counts from the next round', () => {
  const clock = new Clock(), asked = [], part = new Timer({ clock, signal: s => asked.push([clock.now, s]), sources: [27, 28, 29, 30, 59, 60, 61, 62] })
  part.write(0x36, 2, 0x0030); part.write(0x10, 2, 0x8000); part.write(0x198, 2, 9); part.write(0x32, 2, 1)       // the second clock: / 8
  assert.equal(part.read(0x30, 2), 1); assert.equal(part.read(0, 2), 9)
  clock.advance(8); assert.equal(part.read(0, 2), 8); clock.advance(79); assert.equal(part.read(0, 2), 0); assert.deepEqual(asked, [])
  clock.advance(80); assert.deepEqual(asked, [[80, 27]]); part.write(0x198, 2, 4); clock.advance(200); assert.deepEqual(asked, [[80, 27], [160, 27], [200, 27]])
  part.write(0x34, 2, 1); clock.advance(1000); assert.equal(asked.length, 3); assert.equal(part.read(0x30, 2), 0)
  part.write(0x1E8, 2, 0); part.write(0x18, 2, 1); part.write(0x32, 2, 0x10); clock.advance(1001)                 // channel 4, asking at the start too
  assert.deepEqual(asked.slice(3), [[1000, 59], [1001, 59]]); part.write(0x34, 2, 0x10)
  part.write(0x12, 2, 4); assert.throws(() => part.write(0x32, 2, 2), /not modelled/)
})

test('timer: the third clock is the processor\'s / 2, 4, 16 or 64, the fourth / 256 and up; a start while it runs does nothing (6.3.2, 6.3.6)', () => {
  const clock = new Clock(), asked = [], part = new Timer({ clock, signal: () => asked.push(clock.now), sources: [27, 28, 29, 30, 59, 60, 61, 62] })
  for (const [choice, mode, cycles] of [[0, 0x4000, 2], [0x100, 0x4000, 4], [0x200, 0x4000, 16], [0x300, 0x4000, 64], [0, 0xC000, 256], [0x1000, 0xC000, 1024], [0x2000, 0xC000, 4096], [0x3000, 0xC000, 16_384]]) {
    const from = clock.now; asked.length = 0
    part.write(0x36, 2, choice); part.write(0x12, 2, mode); part.write(0x19A, 2, 2); part.write(0x32, 2, 2)
    clock.advance(from + cycles); part.write(0x32, 2, 2)
    clock.advance(from + 3 * cycles); assert.deepEqual(asked, [from + 3 * cycles]); part.write(0x34, 2, 2)
  }
})

// ---- watchdog: manual 14.3.1, 14.4 -------------------------------------------------------------------------------------------
test('watchdog: it counts 2^16 of a 15 kHz clock from the start, a write of AC starts it again, any other value ends the run', () => {
  const setup = option => { const clock = new Clock(), why = [], part = new Watchdog({ clock, hz: HZ, option }); part.expired = w => why.push([clock.now, w]); return { clock, why, part } }
  const wait = 65_536 * 3200                                                                                       // 4.37 s
  const a = setup(0xFE); a.clock.advance(wait - 1); assert.equal(a.why.length, 0); a.part.write(1, 1, 0xAC)
  a.clock.advance(2 * wait - 2); assert.equal(a.why.length, 0); a.clock.advance(2 * wait - 1); assert.equal(a.why.length, 1); assert.equal(a.why[0][0], 2 * wait - 1)
  const b = setup(0xFE); b.part.write(1, 1, 0xAB); assert.equal(b.why.length, 1); assert.equal(b.part.read(1, 1), 0x9A)
  const c = setup(0xEE); c.clock.advance(10 * wait); assert.equal(c.why.length, 0)                                // switched off by its option bit
  const d = setup(0xF0); d.clock.advance(64 * 3200); assert.equal(d.why.length, 1)                               // the shortest wait
})

// ---- the idle loop -----------------------------------------------------------------------------------------------------
// A loop as the processor would run it: every round 84 instructions and one use of the chip, the watchdog's. odd(n) changes something in round n
function loop(rounds, odd = () => {}) {
  const spun = [], bus = { before() {} }, core = { ram: new Uint8Array(0x8000), r: new Uint32Array(16), n: 0, z: 1, c: 0, v: 0, primask: 0, steps: 1000 }
  const chip = { bus, core, moves: 0, more: 0 }, idle = new Idle({ bus, core, spin: length => spun.push([chip.round, length]) }, () => chip.moves)
  for (chip.round = 1; chip.round <= rounds; chip.round++) { chip.more = 0; odd(chip.round, chip); core.steps += 84 + chip.more; bus.before(); idle.served() }
  return { spun: spun.map(([round]) => round), lengths: new Set(spun.map(([, length]) => length)), proofs: idle.proofs }
}

test('idle loop: passed over from the fourth round on: two alike, then one in which RAM is seen to stay', () => {
  const { spun, lengths, proofs } = loop(8); assert.deepEqual(spun, [4, 5, 6, 7, 8]); assert.deepEqual([...lengths], [84]); assert.equal(proofs, 1)
})

test('idle loop: a round that changes a register, a flag, RAM, its length, a transfer or uses more of the chip is not passed over', () => {
  const always = {
    register: (n, { core }) => { core.r[3] = n }, 'a flag': (n, { core }) => { core.c = n & 1 }, 'interrupts masked': (n, { core }) => { core.primask = n & 1 }, RAM: (n, { core }) => { core.ram[0x7FFC] = n },
    length: (n, chip) => { chip.more = n % 2 * 3 }, transfer: (n, chip) => { chip.moves++ }, 'the chip': (n, { bus }) => bus.before(),
  }
  for (const [name, odd] of Object.entries(always)) assert.deepEqual(loop(20, odd).spun, [], name)
})

test('idle loop: once proved, it is passed over again as soon as it is back; another loop needs its own proof', () => {
  const work = (n, { core, bus }) => { core.r[2] = n === 10 ? 5 : 0; if (n === 10) bus.before() }
  assert.deepEqual(loop(13, work).spun, [4, 5, 6, 7, 8, 9, 12, 13]); assert.equal(loop(13, work).proofs, 1)
  const other = loop(14, (n, { core }) => { core.r[2] = n >= 10 ? 7 : 0 }); assert.equal(other.proofs, 2); assert.ok(!other.spun.includes(10) && !other.spun.includes(11))
})

test('idle loop: a round with the same registers but another length is not passed over', () => {
  assert.deepEqual(loop(12, (n, chip) => { chip.more = n === 10 ? 84 : 0 }).spun, [4, 5, 6, 7, 8, 9, 11, 12])
})
