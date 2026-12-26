// Tests for the chip's clock control and its real-time clock, from the chip's manual (RM0008 Rev 21, chapters 7 and 18).
// No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Clocks, Calendar } from '../clocks.js'

const RCC = 0x40021000, CR = 0, CFGR = 4, BDCR = 0x20, CSR = 0x24
const RTC = 0x40002800, CRH = 0, CRL = 4, PRLH = 8, PRLL = 0xC, DIVL = 0x14, CNTH = 0x18, CNTL = 0x1C, ALRH = 0x20, ALRL = 0x24
const SECOND = 72_000_000

function setup(board = {}) {
  const clock = new Clock(), asked = []
  const clocks = new Clocks({ crystal: 8_000_000, slowCrystal: true, ...board }); clocks.base = RCC
  const calendar = new Calendar({ clock, system: { request: n => asked.push([clock.now, n]) }, irq: 3, hz: SECOND, source: () => clocks.calendarHz() }); calendar.base = RTC
  clocks.changed = () => calendar.retime()
  const set = (o, v) => clocks.write(RCC + o, 4, v), get = o => clocks.read(RCC + o, 4)
  const rset = (o, v) => calendar.write(RTC + o, 4, v), rget = o => calendar.read(RTC + o, 4)
  return { clock, clocks, calendar, asked, set, get, rset, rget }
}

test('after reset the chip runs from its own 8 MHz oscillator', () => {
  const t = setup()
  assert.deepEqual([t.get(CR) & 3, t.get(CFGR), t.get(CSR), t.clocks.hz()], [3, 0, 0x0C000000, 8_000_000])
})

test('a clock source that is switched on reports ready, and the chosen clock is reported as in use', () => {
  const t = setup()
  t.set(CR, t.get(CR) | 1 << 16); assert.equal(t.get(CR) >>> 17 & 1, 1)
  t.set(CR, t.get(CR) | 1 << 24); assert.equal(t.get(CR) >>> 25 & 1, 1)
  t.set(CFGR, 2); assert.equal(t.get(CFGR), 0xA)
})

test('as KingSong sets the clocks, the processor runs at 72 MHz from an 8 MHz crystal, with one bus at half speed', () => {
  const t = setup()
  t.set(CR, 0x01010083); t.set(CFGR, 0x001D840A)
  assert.deepEqual([t.clocks.hz(), t.clocks.busHz(1), t.clocks.busHz(2), t.clocks.converterHz()], [72_000_000, 36_000_000, 72_000_000, 12_000_000])
})

test('the other clock choices: the crystal alone, the crystal halved before it is multiplied, and the highest multiplier', () => {
  const other = setup({ crystal: 12_000_000 })
  other.set(CR, 0x00010083); other.set(CFGR, 1); assert.equal(other.clocks.hz(), 12_000_000)  // the crystal itself
  const t = setup()
  t.set(CR, 0x01010083); t.set(CFGR, 0x001F0002); assert.equal(t.clocks.hz(), 36_000_000)     // 8 MHz / 2 x 9
  t.set(CFGR, 0x003D0002); assert.equal(t.clocks.hz(), 128_000_000)                           // setting 15 is x 16, like setting 14
  t.set(CFGR, 0x003C0002); assert.equal(t.clocks.hz(), 64_000_000)                            // from the chip's own oscillator, halved
})

test('the real-time clock has no clock until it is enabled and its source is ready', () => {
  const t = setup()
  t.set(BDCR, 0x0103); assert.equal(t.clocks.calendarHz(), 0)                                 // chosen, not enabled
  t.set(BDCR, 0x8100); assert.equal(t.clocks.calendarHz(), 0)                                 // enabled, but the crystal is off
  t.set(BDCR, 0x8101); assert.equal(t.clocks.calendarHz(), 32_768)
})

test('a board without the crystal never reports it ready', () => {
  const t = setup({ crystal: 0, slowCrystal: false })
  t.set(CR, t.get(CR) | 1 << 16); t.set(BDCR, 1)
  assert.deepEqual([t.get(CR) >>> 17 & 1, t.get(BDCR)], [0, 1])
})

test('the slow crystal reports ready when switched on, and feeds the real-time clock once that is chosen and enabled', () => {
  const t = setup()
  assert.equal(t.clocks.calendarHz(), 0)
  t.set(BDCR, 1); assert.equal(t.get(BDCR), 3)
  t.set(BDCR, 0x8103); assert.equal(t.clocks.calendarHz(), 32_768)
  t.set(BDCR, 0x8203); t.set(CSR, 1)
  assert.deepEqual([t.clocks.calendarHz(), t.get(CSR) & 3], [40_000, 3])
  t.set(BDCR, 0x10000); assert.deepEqual([t.get(BDCR), t.clocks.calendarHz()], [0, 0])       // the reset bit clears the register
})

test('the "remove flags" bit clears the notes on why the chip last restarted', () => {
  const t = setup()
  t.set(CSR, 1 << 24); assert.equal(t.get(CSR), 0)
})

// The real-time clock set to count seconds from the slow crystal, as KingSong sets it
function seconds(t) { t.set(BDCR, 0x8103); t.rset(CRL, 0x10); t.rset(PRLH, 0); t.rset(PRLL, 0x7FFF); t.rset(CRL, 0) }

test('the real-time clock counts one each second, exactly, and sets its flag', () => {
  const t = setup()
  seconds(t)
  t.clock.advance(SECOND - 1); assert.deepEqual([t.rget(CNTL), t.rget(CRL) & 1], [0, 0])
  t.clock.advance(SECOND); assert.deepEqual([t.rget(CNTL), t.rget(CRL) & 1], [1, 1])
  t.clock.advance(100 * SECOND); assert.equal(t.rget(CNTL), 100)
  assert.deepEqual(t.asked, [])
})

test('with another divider the count keeps exact time over many counts', () => {
  const t = setup()
  t.set(BDCR, 0x8103); t.rset(CRL, 0x10); t.rset(PRLL, 2); t.rset(CRL, 0)       // 3 periods of 32,768 Hz: not a whole number of cycles
  t.clock.advance(SECOND * 3)
  assert.equal(t.rget(CNTL), 32_768)
})

test('the count and the alarm are set in two halves, in set-up mode only', () => {
  const t = setup()
  seconds(t)
  t.rset(CNTL, 99); assert.equal(t.rget(CNTL), 0)
  t.rset(CRL, 0x10); t.rset(CNTH, 0x0001); t.rset(CNTL, 0xFFFE); t.rset(ALRH, 1); t.rset(ALRL, 2); t.rset(CRL, 0)
  t.clock.advance(3 * SECOND)
  assert.deepEqual([t.rget(CNTH), t.rget(CNTL)], [2, 1])
})

test('the second, the alarm and the overflow each ask for the interrupt only when switched on', () => {
  const t = setup()
  seconds(t); t.rset(CRL, 0x10); t.rset(ALRH, 0); t.rset(ALRL, 2); t.rset(CRL, 0)       // the alarm starts at its highest value
  t.clock.advance(SECOND); assert.deepEqual(t.asked, [])
  t.rset(CRH, 2)
  t.clock.advance(3 * SECOND)
  assert.deepEqual(t.asked, [[2 * SECOND, 3]])                // the alarm, when the count reached 2
  assert.equal(t.rget(CRL) & 3, 3)
  t.rset(CRL, 0); assert.equal(t.rget(CRL) & 3, 0)            // flags are cleared by writing 0
  t.rset(CRH, 1); t.clock.advance(4 * SECOND)
  assert.deepEqual(t.asked.at(-1), [4 * SECOND, 3])
})

test('the "in step" flag comes back by itself after the program clears it, and "last write done" is always set', () => {
  const t = setup()
  seconds(t)
  t.clock.advance(5000); assert.equal(t.rget(CRL) & 0x28, 0x28)
  t.rset(CRL, 0); assert.equal(t.rget(CRL) & 0x28, 0x20)
  t.clock.advance(5000 + 2197); assert.equal(t.rget(CRL) & 0x28, 0x20)
  t.clock.advance(5000 + 2198); assert.equal(t.rget(CRL) & 0x28, 0x28)       // one period of the slow crystal later
})

test('without a clock the real-time clock stands still', () => {
  const t = setup()
  t.rset(CRL, 0x10); t.rset(PRLL, 0x7FFF); t.rset(CRL, 0)
  t.clock.advance(10 * SECOND)
  assert.deepEqual([t.rget(CNTL), t.rget(CRL) & 8], [0, 0])
  t.set(BDCR, 0x8103); t.clock.advance(11 * SECOND)
  assert.equal(t.rget(CNTL), 1)
})

test('the divider can be read on its way down', () => {
  const t = setup()
  seconds(t)
  t.clock.advance(SECOND / 4); assert.equal(t.rget(DIVL), 0x7FFF - 8192)
})
