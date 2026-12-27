// Tests for the chip's timers. Expected values are worked out by hand from how such a timer counts, as the chip's manual
// describes it (RM0008 Rev 21, chapter 14): the sums are in the comments. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Timer } from '../timer.js'

const CR1 = 0x00, CR2 = 0x04, DIER = 0x0C, SR = 0x10, EGR = 0x14, CCMR1 = 0x18, CCMR2 = 0x1C, CCER = 0x20, CNT = 0x24, PSC = 0x28, ARR = 0x2C, RCR = 0x30, CCR1 = 0x34, CCR4 = 0x40, BDTR = 0x44
const BASE = 0x40012C00

// A timer on a clock, with a list of the interrupts it asked for and the triggers it sent
function setup() {
  const clock = new Clock(), asked = [], triggers = [], updates = []
  const timer = new Timer({ clock, system: { request: n => asked.push([clock.now, n]) }, update: 25 })
  timer.base = BASE
  timer.trigger = () => triggers.push(clock.now)
  timer.updated = () => updates.push(clock.now)
  const set = (offset, value) => timer.write(BASE + offset, 4, value), get = offset => timer.read(BASE + offset, 4)
  return { clock, timer, asked, triggers, updates, set, get }
}

// As KingSong sets up the motor timer: up and down to 2,250, an update on every second turn-round
function motor(t) {
  t.set(ARR, 2250); t.set(PSC, 0); t.set(RCR, 1); t.set(EGR, 1); t.set(SR, 0)
  t.set(CR1, 0x121)
}

test('counting up: an update each time the count passes the top, every (top + 1) x (divider + 1) cycles', () => {
  const t = setup()
  t.set(ARR, 999); t.set(PSC, 71); t.set(EGR, 1); t.updates.length = 0
  t.set(CR1, 1)
  t.clock.advance(72_000 * 3 + 5)
  assert.deepEqual(t.updates, [72_000, 144_000, 216_000])
})

test('the count can be read at any time', () => {
  const t = setup()
  t.set(ARR, 999); t.set(PSC, 71); t.set(CR1, 1)
  t.clock.advance(71); assert.equal(t.get(CNT), 0)
  t.clock.advance(72); assert.equal(t.get(CNT), 1)
  t.clock.advance(72 * 999 + 10); assert.equal(t.get(CNT), 999)
  t.clock.advance(72_000); assert.equal(t.get(CNT), 0)
})

test('counting up and down: the count goes to the top and back, and every turn-round is an update', () => {
  const t = setup()
  t.set(ARR, 2250); t.set(EGR, 1); t.updates.length = 0
  t.set(CR1, 0x21)
  for (const [time, count] of [[100, 100], [2250, 2250], [2300, 2200], [4499, 1], [4500, 0], [4600, 100]]) { t.clock.advance(time); assert.equal(t.get(CNT), count, `at ${time}`) }
  t.clock.advance(9000)
  assert.deepEqual(t.updates, [2250, 4500, 6750, 9000])
})

test('with a repeat count of 1 only every second turn-round is an update: 16,000 a second for the motor timer', () => {
  const t = setup()
  motor(t); t.updates.length = 0
  t.clock.advance(72_000_000 / 100)
  assert.equal(t.updates.length, 160)                       // 720,000 cycles / 4,500
  // KingSong forces an update before starting the timer. That loads the repeat count, so the first turn-round, at the top,
  // only counts down and the update comes at the bottom
  assert.deepEqual(t.updates.slice(0, 3), [4500, 9000, 13500])
})

test('an odd repeat count written before the start, with no forced update: the update is at the top, as the manual says', () => {
  // Manual, 14.3.3. The repeat count waits in its buffer, and the counter behind it is still 0 when the timer starts
  const t = setup()
  t.set(ARR, 2250); t.set(RCR, 1); t.set(CR1, 0x21)
  t.clock.advance(12_000)
  assert.deepEqual(t.updates, [2250, 6750, 11250])
  const u = setup()
  u.set(ARR, 100); u.set(RCR, 3); u.set(CR1, 0x21)
  u.clock.advance(1000)
  assert.deepEqual(u.updates, [100, 500, 900])               // then every fourth turn-round, always at the top
})

test('an update sets its flag; the interrupt is asked for only when it is switched on', () => {
  const t = setup()
  motor(t)
  t.clock.advance(4500)
  assert.equal(t.get(SR) & 1, 1)
  assert.deepEqual(t.asked, [])
  t.set(SR, 0xFFFF); assert.equal(t.get(SR) & 1, 1)         // writing 1 leaves a flag as it is
  t.set(SR, 0xFFFE); assert.equal(t.get(SR) & 1, 0)         // writing 0 clears it
  t.set(DIER, 1)
  t.clock.advance(9000)
  assert.deepEqual(t.asked, [[9000, 25]])
})

test('the trigger output follows the update only when the program chooses that', () => {
  const t = setup()
  motor(t)
  t.clock.advance(4500); assert.deepEqual(t.triggers, [])
  t.set(CR2, 0x20)
  t.clock.advance(9000); assert.deepEqual(t.triggers, [9000])
})

test('stopping the timer freezes the count, and it goes on from there', () => {
  const t = setup()
  motor(t)
  t.clock.advance(1000); t.set(CR1, 0x120)
  t.clock.advance(5000); assert.equal(t.get(CNT), 1000)
  assert.equal(t.get(SR) & 1, 0)
  t.set(CR1, 0x121)
  t.clock.advance(5100); assert.equal(t.get(CNT), 1100)
})

test('the "update now" bit puts the count back to 0 and makes an update', () => {
  const t = setup()
  motor(t)
  t.clock.advance(1000); t.set(EGR, 1)
  assert.deepEqual([t.get(CNT), t.get(SR) & 1, t.get(EGR)], [0, 1, 0])
  t.clock.advance(1100); assert.equal(t.get(CNT), 100)
})

test('a new top value counts from the moment it is written', () => {
  const t = setup()
  t.set(ARR, 999); t.set(CR1, 1); t.updates.length = 0
  t.clock.advance(500); t.set(ARR, 599)
  t.clock.advance(2000)
  assert.deepEqual(t.updates, [600, 1200, 1800])
})

test('a PWM output is high for compare / top of the time; the other PWM mode is the reverse', () => {
  const t = setup()
  motor(t)
  t.set(CCMR1, 0x6060); t.set(CCMR2, 0x7060)                // channels 1 to 3 in mode 1, channel 4 in mode 2, no buffering
  t.set(CCR1, 1125); t.set(CCR1 + 4, 0); t.set(CCR1 + 8, 2250); t.set(CCR4, 2249)
  assert.deepEqual([1, 2, 3].map(n => t.timer.duty(n)), [0.5, 0, 1])
  assert.ok(Math.abs(t.timer.duty(4) - 1 / 2250) < 1e-12)
})

test('a buffered compare value takes effect at the next update', () => {
  const t = setup()
  motor(t)
  t.set(CCMR1, 0x6868); t.set(CCR1, 450)
  assert.equal(t.timer.duty(1), 0)
  assert.equal(t.get(CCR1), 450)                            // the program reads back what it wrote
  t.clock.advance(4500)
  assert.equal(t.timer.duty(1), 0.2)
})

test('an output drives its pin only when it is switched on and, on a motor timer, the main output is on', () => {
  const t = setup()
  motor(t)
  assert.equal(t.timer.drives(1), false)
  t.set(CCER, 0x0001); assert.equal(t.timer.drives(1), false)
  t.set(BDTR, 0x8000); assert.deepEqual([t.timer.drives(1), t.timer.drives(2)], [true, false])
})

test('registers keep what was written and are 16 bits wide', () => {
  const t = setup()
  t.set(ARR, 0x12345); t.set(BDTR, 0x8D15); t.set(0x08, 0x44)
  assert.deepEqual([t.get(ARR), t.get(BDTR), t.get(0x08)], [0x2345, 0x8D15, 0x44])
})

test('a compare output can be watched: its rising edge comes once a period, where the count meets the compare value', () => {
  // KingSong's channel 4: PWM mode 2 with compare 2,249. The output is high while the count is 2,249 or more: from one count
  // before the top to one count after it. It rises at cycle 2,249 of every 4,500
  const t = setup(), edges = []
  motor(t); t.set(CCMR2, 0x7000); t.set(CCR4, 2249)
  t.timer.watch(4, () => edges.push(t.clock.now))
  t.clock.advance(10_000)
  assert.deepEqual(edges, [2249, 6749])
})

test('in PWM mode 1 the output rises on the way down, and a new compare value moves the edge', () => {
  const t = setup(), edges = []
  motor(t); t.set(CCMR1, 0x0060); t.set(CCR1, 1000)         // high while the count is below 1,000: rises when it comes down to 999
  t.timer.watch(1, () => edges.push(t.clock.now))
  t.clock.advance(4200); assert.deepEqual(edges, [4500 - 999])
  t.set(CCR1, 500)                                          // the count is 300 and the output stays high
  t.clock.advance(9000); assert.deepEqual(edges, [3501, 9000 - 499])
})

test('an output that never changes has no edge, and a stopped timer has none', () => {
  const t = setup(), edges = []
  motor(t); t.set(CCMR1, 0x0060); t.set(CCR1, 0)
  t.timer.watch(1, () => edges.push(t.clock.now))
  t.clock.advance(10_000)
  t.set(CCR1, 1000); t.set(CR1, 0x120)
  t.clock.advance(20_000)
  assert.deepEqual(edges, [])
})

test('counting up only, mode 2 rises when the count reaches the compare value', () => {
  const t = setup(), edges = []
  t.set(ARR, 999); t.set(CCMR1, 0x0070); t.set(CCR1, 250); t.set(CR1, 1)
  t.timer.watch(1, () => edges.push(t.clock.now))
  t.clock.advance(2500)
  assert.deepEqual(edges, [250, 1250, 2250])
})

// As KingSong sets up timer 3 for the Hall sensors: the three inputs combined, every change restarts the count, and the count
// before the restart is kept (manual, 14.3.18). One count is 401 cycles
function hall(t) {
  t.set(PSC, 400); t.set(ARR, 0xF500); t.set(CR2, 0x80); t.set(0x08, 0x44); t.set(CCMR1, 0xF3); t.set(CCER, 3); t.set(EGR, 1); t.set(SR, 0)
  t.set(CR1, 5)
}

test('Hall mode: a change on the inputs keeps the count so far and starts the count again', () => {
  const t = setup()
  hall(t)
  t.clock.advance(401 * 1000 + 50); t.timer.edge()
  assert.deepEqual([t.get(CNT), t.get(SR)], [0, 2])         // "captured" is set; no update flag, as the program chose
  assert.equal(t.get(CCR1), 1000)
  assert.equal(t.get(SR), 0)                                // reading the kept count clears "captured"
  t.clock.advance(401 * 1000 + 50 + 401 * 250); t.timer.edge()
  assert.equal(t.get(CCR1), 250)
  assert.deepEqual(t.asked, [])
})

test('Hall mode: a count that was not read before the next change sets "missed"', () => {
  const t = setup()
  hall(t)
  t.clock.advance(5000); t.timer.edge(); t.clock.advance(9010); t.timer.edge()
  assert.equal(t.get(SR), 0x202)
  assert.equal(t.get(CCR1), 10)
})

test('Hall mode: with no change the count runs to the top and sets the update flag', () => {
  const t = setup()
  hall(t)
  t.clock.advance(401 * 0xF501)
  assert.deepEqual([t.get(SR), t.get(CNT)], [1, 0])
})

test('a change on the inputs does nothing to a timer that is not set to follow them', () => {
  const t = setup()
  motor(t); t.clock.advance(100); t.timer.edge()
  assert.deepEqual([t.get(CNT), t.get(SR)], [100, 0])
})

// ---- What KingSong's display program asks of its timers (docs/display/reference.md, "Chip wiring") ----------------------
// A plain timer, as timers 2, 3 and 6 are: no main-output switch
function plain(update) {
  const clock = new Clock(), asked = [], wanted = [], updates = []
  const timer = new Timer({ clock, system: { request: n => asked.push([clock.now, n]) }, update, plain: true })
  timer.base = 0x40000400
  timer.ask = event => wanted.push([clock.now, event])
  timer.updated = () => updates.push(clock.now)
  const set = (offset, value) => timer.write(0x40000400 + offset, 2, value), get = offset => timer.read(0x40000400 + offset, 2)
  return { clock, timer, asked, wanted, updates, set, get }
}
const DCR = 0x48, DMAR = 0x4C, CCR2 = 0x38, CCR3 = 0x3C

test('timer 6 as the display sets it: divider 1 and top 16,000 give an interrupt every 32,002 cycles, 0.5 ms at 64 MHz', () => {
  const t = plain(54)
  t.set(PSC, 1); t.set(ARR, 16000); t.set(EGR, 1); t.set(SR, 0); t.set(DIER, 1); t.set(CR1, 1)
  t.clock.advance(3 * 32_002 + 10)                           // (1 + 1) x (16,000 + 1) cycles for each round
  assert.deepEqual(t.asked, [[32_002, 54], [64_004, 54], [96_006, 54]])
  assert.equal(t.get(SR) & 1, 1)
  t.set(SR, 0xFFFE)                                         // how the display's handler clears the flag
  assert.equal(t.get(SR) & 1, 0)
  assert.equal(Math.round(32_002 / 64e6 * 1e6), 500)
})

test('timer 2 as the display sets it: divider 1 and top 3,200 give 9,997 interrupts a second at 64 MHz', () => {
  const t = plain(28)
  t.set(PSC, 1); t.set(ARR, 3200); t.set(DIER, 1); t.set(CR1, 1)
  t.clock.advance(64_000_000 / 100)
  assert.deepEqual([t.asked.length, t.asked[0]], [99, [6402, 28]])           // 640,000 / 6,402 = 99.97
})

test('a compare match asks for a transfer when that is switched on: once in each round, where the count equals the value', () => {
  const t = plain(29)
  t.set(ARR, 88); t.set(CCR1, 0); t.set(CR1, 0x81)
  t.clock.advance(300)
  assert.deepEqual(t.wanted, [])                             // not switched on: nothing is asked
  t.set(DIER, 0x200)                                         // channel 1's match asks for a transfer
  t.clock.advance(600)                                       // the count is 0 at 356, 445 and 534: 89 cycles a round
  assert.deepEqual(t.wanted, [[356, 1], [445, 1], [534, 1]])
  assert.equal(t.get(SR) & 2, 2)                             // and the match sets channel 1's flag
})

test('a match in the middle of the round; a compare value above the top never matches', () => {
  const t = plain(29)
  t.set(ARR, 88); t.set(CCR2, 10); t.set(CR1, 1)
  t.clock.advance(5); t.set(DIER, 0x400)                     // switched on while counting: the match at 10 already asks
  t.clock.advance(200)
  assert.deepEqual(t.wanted, [[10, 2], [99, 2], [188, 2]])
  t.set(CCR2, 50)                                           // not buffered: the new value counts at once. The count is 22 now
  t.clock.advance(300)
  assert.deepEqual(t.wanted.slice(3), [[228, 2]])           // 178 + 50, and not at 277 where the old value would match
  t.set(CCR2, 89); t.clock.advance(1000)
  assert.equal(t.wanted.length, 4)
})

test('with "ask at the update" chosen the transfer is asked for at the update, not at the match; an update can ask too', () => {
  const t = plain(29)
  t.set(ARR, 88); t.set(CCR2, 10); t.set(DIER, 0x400); t.set(CR1, 1)
  t.clock.advance(5); t.set(CR2, 8)                          // chosen while counting, before the first match at 10
  t.clock.advance(200)
  assert.deepEqual(t.wanted, [[89, 2], [178, 2]])
  const u = plain(29)
  u.set(ARR, 88); u.set(DIER, 0x100); u.set(CR1, 1)
  u.clock.advance(200)
  assert.deepEqual(u.wanted, [[89, 'update'], [178, 'update']])
})

test('a buffered compare value fetched at a match is used from the next update on: one round later', () => {
  const t = plain(29), next = [66, 22, 66], seen = []
  t.timer.ask = () => { if (next.length) { t.set(CCR3, next.shift()); assert.notEqual(t.timer.compare(3), t.get(CCR3)) } }     // written, not yet in use
  t.timer.updated = () => seen.push([t.clock.now, t.timer.compare(3)])
  t.set(ARR, 88); t.set(CCMR2, 0x68); t.set(CCER, 0x100); t.set(DIER, 0x200); t.set(CR1, 0x81)
  t.clock.advance(89 * 4 + 1)
  // The first match is at 89, with the first update: 66 is fetched then, and counts from the update at 178
  assert.deepEqual(seen, [[89, 0], [178, 66], [267, 22], [356, 66]])
  assert.equal(t.timer.duty(3), 66 / 89)
})

test('a burst: one match brings three values, which go to compare 2, 3 and 4 through the burst address', () => {
  const t = plain(27), values = [1, 2, 3, 4, 5, 6, 7], asks = []
  t.timer.ask = event => { asks.push([t.clock.now, event]); if (values.length) t.set(DMAR, values.shift()) }
  t.set(ARR, 88); t.set(DCR, 0x20E); t.set(DIER, 0x200); t.set(CR1, 1)      // 3 transfers from register 14: compare 2
  t.clock.advance(100)
  assert.deepEqual([t.get(CCR2), t.get(CCR3), t.get(CCR4), asks], [1, 2, 3, [[89, 1], [89, 1], [89, 1]]])
  t.clock.advance(180)
  assert.deepEqual([t.get(CCR2), t.get(CCR3), t.get(CCR4), asks.length], [4, 5, 6, 6])
  t.clock.advance(270)                                       // only one value is left: the burst stops short
  assert.deepEqual([t.get(CCR2), t.get(CCR3), t.get(CCR4), asks.length], [7, 5, 6, 8])
  t.set(DMAR, 99)                                           // the program's own write is no part of the burst that stopped
  assert.deepEqual([t.get(CCR2), t.get(CCR3)], [99, 5])
  values.push(8, 9, 10); t.clock.advance(360)                // the next match starts at compare 2 again
  assert.deepEqual([t.get(CCR2), t.get(CCR3), t.get(CCR4)], [8, 9, 10])
})

test('the program\'s own write to the burst address goes to the first register of the burst', () => {
  const t = plain(27)
  t.set(DCR, 0x20E); t.set(DMAR, 44); t.set(DMAR, 55)
  assert.deepEqual([t.get(CCR2), t.get(CCR3)], [55, 0])
  t.set(DCR, 17); t.set(DMAR, 0x8000)                       // register 17 is the one at 0x44
  assert.equal(t.get(BDTR), 0x8000)
})
