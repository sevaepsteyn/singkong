// Tests for the chip's analogue-to-digital converters. Expected values are worked out by hand from how the converter works
// (the chip's manual, RM0008 Rev 21, chapter 11): a conversion takes its sample time plus 12.5 periods of the converter's clock, which
// is 6 processor cycles here, as KingSong sets it. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { Converter } from '../converter.js'

const SR = 0x00, CR1 = 0x04, CR2 = 0x08, SMPR1 = 0x0C, SMPR2 = 0x10, JOFR1 = 0x14, SQR1 = 0x2C, SQR3 = 0x34, JSQR = 0x38, JDR1 = 0x3C, JDR2 = 0x40, DR = 0x4C
const BASE = 0x40012400, ON = 1, CONTINUOUS = 2, DMA = 0x100, LEFT = 0x800, SOFTWARE = 0x1E0000, START = 0x400000
const SHORT = 14 * 6, LONG = 252 * 6                        // cycles for the shortest (1.5 + 12.5) and the longest (239.5 + 12.5) conversion

// A converter on a clock. Input n reads n/20 of full scale, unless the test changes volts
function setup(quick = true) {
  const clock = new Clock(), asked = [], moved = [], volts = Array.from({ length: 18 }, (_, n) => n / 20)
  const counts = new Array(18).fill(0)
  const adc = new Converter({ clock, system: { request: n => asked.push([clock.now, n]) }, irq: 18, input: n => volts[n], period: 6, quick })
  adc.base = BASE
  const set = (offset, value) => adc.write(BASE + offset, 4, value), get = offset => adc.read(BASE + offset, 4)
  adc.transfer = () => moved.push([clock.now, get(DR)])
  adc.counted = n => { counts[n]++ }
  return { clock, adc, asked, moved, volts, set, get, counts }
}
const level = n => Math.floor(n / 20 * 4096)

test('one conversion: the result is the input as a part of 4,096, ready after the sample time plus 12.5 periods', () => {
  const t = setup()
  t.set(SQR3, 10); t.set(CR2, ON); t.set(CR2, ON | SOFTWARE | START)
  t.clock.advance(SHORT - 1); assert.equal(t.get(SR) & 2, 0)
  t.clock.advance(SHORT); assert.equal(t.get(SR) & 2, 2)
  assert.equal(t.get(DR), 2048)
  assert.equal(t.get(SR) & 2, 0)                            // reading the result clears "done"
  t.clock.advance(10_000); assert.equal(t.get(SR) & 2, 0)   // and it does not run again by itself
})

test('writing "on" again to a converter that is on also starts a conversion', () => {
  const t = setup()
  t.set(SQR3, 4); t.set(CR2, ON); t.clock.advance(1000)
  assert.equal(t.get(SR) & 2, 0)
  t.set(CR2, ON); t.clock.advance(1000 + SHORT)
  assert.equal(t.get(DR), level(4))
})

test('a result can be left-aligned, and the input is held between nothing and full scale', () => {
  const t = setup()
  t.set(SQR3, 10); t.set(CR2, ON | LEFT); t.set(CR2, ON | LEFT | SOFTWARE | START); t.clock.advance(SHORT)
  assert.equal(t.get(DR), 2048 << 4)
  for (const [volts, result] of [[1.5, 4095], [-0.2, 0], [1, 4095], [0.99999, 4095], [0.5001, 2048]]) {
    t.volts[10] = volts; t.set(CR2, ON); t.set(CR2, ON | SOFTWARE | START); t.clock.advance(t.clock.now + SHORT)
    assert.equal(t.get(DR), result, `input ${volts}`)
  }
})

test('the sample time of each input sets how long its conversion takes', () => {
  const t = setup()
  t.set(SMPR2, 7 << 3 * 9 | 2 << 3 * 2); t.set(SMPR1, 7 << 3 * 7)      // input 9 and 17: 239.5 periods; input 2: 13.5
  for (const [input, cycles] of [[9, LONG], [17, LONG], [2, 26 * 6], [3, SHORT]]) {
    t.set(SQR3, input); t.set(CR2, ON); t.set(CR2, ON | SOFTWARE | START)
    const from = t.clock.now
    t.clock.advance(from + cycles - 1); assert.equal(t.get(SR) & 2, 0, `input ${input}`)
    t.clock.advance(from + cycles); assert.equal(t.get(DR), level(input))
  }
})

test('a list of inputs, over and over, each result passed on for a transfer', () => {
  const t = setup()
  t.set(SQR1, 2 << 20); t.set(SQR3, 9 | 8 << 5 | 16 << 10)  // three inputs: 9, 8, 16
  t.set(CR1, 0x100); t.set(CR2, ON | CONTINUOUS | DMA); t.set(CR2, ON | CONTINUOUS | DMA | SOFTWARE | START)
  t.clock.advance(SHORT * 7)
  assert.deepEqual(t.moved, [1, 2, 3, 4, 5, 6, 7].map(k => [SHORT * k, level([9, 8, 16][(k - 1) % 3])]))
  assert.deepEqual(t.asked, [])
})

test('without "scan" only the first input of the list is measured', () => {
  const t = setup()
  t.set(SQR1, 2 << 20); t.set(SQR3, 9 | 8 << 5 | 16 << 10)
  t.set(CR2, ON | CONTINUOUS | DMA); t.set(CR2, ON | CONTINUOUS | DMA | SOFTWARE | START)
  t.clock.advance(SHORT * 3)
  assert.deepEqual(t.moved.map(m => m[1]), [level(9), level(9), level(9)])
})

// As KingSong sets up the second converter: inputs 3 then 2, 13.5 periods of sampling, started by timer 1's trigger, interrupt when done
function injected(t, align = LEFT) {
  t.set(SMPR2, 2 << 6 | 2 << 9); t.set(JSQR, 1 << 20 | 3 << 10 | 2 << 15)
  t.set(CR1, 0x180); t.set(CR2, ON | align | 0x8000)
}

test('the second list runs when its trigger comes: two results, then the interrupt', () => {
  const t = setup()
  injected(t, 0)
  t.clock.advance(1000); t.adc.external(0)
  t.clock.advance(1000 + 2 * 26 * 6 - 1); assert.deepEqual([t.get(SR) & 4, t.asked.length], [0, 0])
  t.clock.advance(1000 + 2 * 26 * 6)
  assert.deepEqual(t.asked, [[1312, 18]])
  assert.equal(t.get(SR) & 4, 4)
  assert.deepEqual([t.get(JDR1), t.get(JDR2)], [level(3), level(2)])
  t.set(SR, ~4); assert.equal(t.get(SR) & 4, 0)             // the program clears "done" by writing 0 to it
})

test('a trigger is ignored when it is another source, when triggers are off, and when the converter is off', () => {
  const t = setup()
  injected(t)
  t.adc.external(1); t.clock.advance(1000)
  t.set(CR2, ON | LEFT); t.adc.external(0); t.clock.advance(2000)
  t.set(CR2, 0x8000); t.adc.external(0); t.clock.advance(3000)
  assert.deepEqual(t.asked, [])
})

test('without its interrupt switched on the second list still sets "done"', () => {
  const t = setup()
  injected(t); t.set(CR1, 0x100)
  t.adc.external(0); t.clock.advance(312)
  assert.deepEqual([t.get(SR) & 4, t.asked.length], [4, 0])
})

test('a result of the second list has its offset taken off and may be negative; left-aligned it is shifted by 3', () => {
  const t = setup()
  injected(t, 0); t.set(JOFR1, 1000); t.set(JOFR1 + 4, 409)
  t.adc.external(0); t.clock.advance(312)
  assert.deepEqual([t.get(JDR1), t.get(JDR2)], [(level(3) - 1000) & 0xFFFF, 0])      // 614 - 1000 = -386 as 16 bits; 409 - 409
  const u = setup()
  injected(u, LEFT); u.set(JOFR1, 1000)
  u.adc.external(0); u.clock.advance(312)
  assert.deepEqual([u.get(JDR1), u.get(JDR2)], [(level(3) - 1000) << 3 & 0xFFFF, level(2) << 3])
})

test('the second list breaks into the first, which then starts its conversion again', () => {
  const t = setup()
  injected(t)
  t.set(SQR3, 10); t.set(CR2, ON | LEFT | 0x8000 | CONTINUOUS | DMA); t.set(CR2, ON | LEFT | 0x8000 | CONTINUOUS | DMA | SOFTWARE | START)
  t.clock.advance(SHORT + 10); t.adc.external(0)
  t.clock.advance(1000)
  assert.deepEqual(t.moved.slice(0, 3).map(m => m[0]), [SHORT, SHORT + 10 + 312 + SHORT, SHORT + 10 + 312 + 2 * SHORT])
  assert.equal(t.moved.length, 8)                           // 84, then 490 and every 84 after it, up to 1,000
})

// Converter 2 as KingSong's controller leaves it (2.55, 0800b18c; docs/controller/reference.md, "Board wiring"): the first
// list was given a length of 0, which the set-up routine turns into 16 places, and no inputs, so all 16 are input 0. In
// every PWM period the timer's handler writes the trigger choice again (080087a8). By the manual (11.3.1, 11.12.3) a write
// that leaves "on" set and changes no other bit starts the first list; one that changes a bit does not
test('KingSong\'s converter 2: a write that changes nothing runs a list of 16 measurements of input 0; a write that changes a bit runs none', () => {
  const t = setup(false)                                    // one event for each measurement, so that they can be counted
  let measured = []
  const input = t.adc.input; t.adc.input = n => { measured.push(n); return input(n) }
  t.set(CR2, ON); t.set(CR1, 0x100); t.set(CR2, ON | LEFT | 0xE0000); t.set(SQR1, 0xFF00000)
  injected(t); t.set(CR2, ON | LEFT | 0xE0000 | 0x1000 | 0x8000)
  t.clock.advance(5000); assert.deepEqual(measured, [])
  t.set(CR2, ON | LEFT | 0xE0000 | 0x1000)                  // the converter's handler switches the trigger off: a change
  t.clock.advance(10_000); assert.deepEqual(measured, [])
  t.set(CR2, ON | LEFT | 0xE0000 | 0x1000)                  // the timer's handler chooses the trigger again: no change
  t.clock.advance(10_000 + 16 * SHORT - 1); assert.equal(measured.length, 15)
  t.clock.advance(10_000 + 16 * SHORT); assert.deepEqual(measured, new Array(16).fill(0))
  t.set(CR2, ON | LEFT | 0xE0000 | 0x1000 | 0x8000)         // and switches the trigger on: a change
  t.clock.advance(30_000); assert.equal(measured.length, 16)
  assert.deepEqual(t.asked, []); assert.deepEqual(t.moved, [])   // no interrupt and no transfer: nothing tells the program
  assert.equal(t.get(DR), 0)                                // input 0 is at 0 V here
})

test('calibration is over as soon as it is asked for, and "start" reads back as 0', () => {
  const t = setup()
  t.set(CR2, ON); t.set(CR2, ON | 8); assert.equal(t.get(CR2), ON)
  t.set(CR2, ON | 4); assert.equal(t.get(CR2), ON)
  t.set(CR2, ON | SOFTWARE | START); assert.equal(t.get(CR2), ON | SOFTWARE)
})

// ---- one clock event for a list whose results go nowhere ----

test('KingSong\'s list of 16 takes one clock event, and leaves the same result and flags as 16 events do', () => {
  const ends = [true, false].map(quick => {
    const t = setup(quick); let events = 0
    const at = t.clock.at.bind(t.clock); t.clock.at = (time, run) => at(time, () => { events++; run() })
    t.set(CR1, 0x100); t.set(SQR1, 0xFF00000); t.set(SQR3, 4); t.set(CR2, ON); t.volts[0] = 0.25
    t.set(CR2, ON); t.clock.advance(16 * SHORT - 1); t.volts[0] = 0.75; t.clock.advance(16 * SHORT)
    return { events, flags: t.get(SR), result: t.get(DR) }
  })
  assert.deepEqual(ends[0], { events: 1, flags: 18, result: 3072 })
  assert.deepEqual(ends[1], { events: 16, flags: 18, result: 3072 })
})

test('a result read in the middle of such a list is the last one done, and from then on each conversion has its event', () => {
  const t = setup()
  t.set(CR1, 0x100); t.set(SQR1, 3 << 20); t.set(SQR3, 1 | 2 << 5 | 3 << 10 | 4 << 15); t.set(CR2, ON); t.set(CR2, ON)
  t.clock.advance(SHORT - 1); assert.equal(t.get(SR), 16)   // begun, nothing done
  t.clock.advance(2 * SHORT); assert.equal(t.get(DR), level(2)); assert.equal(t.get(SR), 16)
  t.clock.advance(3 * SHORT); assert.equal(t.get(SR), 18); t.volts[3] = 0; assert.equal(t.get(DR), level(3))    // measured when it ended
  t.clock.advance(4 * SHORT); assert.equal(t.get(DR), level(4))
  t.clock.advance(9 * SHORT); assert.equal(t.get(SR), 16)
})

// A made-up program that does anything to a converter at any time, once with an event for each conversion and once
// without. Each input keeps its level, so a result says which conversion it is from. The random numbers are always the same
test('any use of the converter gives the same with one event for a list as with one for each conversion', () => {
  let seed = 1
  const random = n => { seed = Math.imul(seed, 1664525) + 1013904223 >>> 0; return Math.floor(seed / 2 ** 32 * n) }
  let read = 0, saved = 0
  for (let round = 0; round < 3000; round++) {
    const pair = [setup(true), setup(false)], events = [0, 0], reads = round % 3 === 0              // two thirds never read a result
    const planned = new Set()                                 // the times at which the slow converter has a conversion end
    pair.forEach((t, i) => { const at = t.clock.at.bind(t.clock); t.clock.at = (time, run) => { if (i) planned.add(time); return at(time, () => { events[i]++; run() }) } })
    const both = run => { const [a, b] = pair.map(run); assert.deepEqual(a, b, `round ${round}, at ${pair[0].clock.now}`) }
    const write = (offset, value) => both(t => t.set(offset, value))
    const control = () => ON | (random(4) ? 0 : CONTINUOUS) | (random(12) ? 0 : DMA) | (random(3) ? 0 : LEFT) | 0x1E0000 | (random(2) ? 0x8000 : 0)
    let kept = control()
    write(CR1, (random(8) ? 0x100 : 0) | (random(2) ? 0x80 : 0) | (random(12) ? 0 : 0x20))
    write(SQR1, random(16) << 20 | random(18)); write(SQR3, random(2 ** 29)); write(0x30, random(2 ** 29)); write(SMPR2, random(3) ? 0 : random(2 ** 29))
    write(JSQR, random(4) << 20 | 3 << 10 | 2 << 15); write(CR2, ON); write(CR2, kept)
    for (let step = 0; step < 30; step++) {
      const to = pair[0].clock.now + random(random(4) ? 400 : 4000)
      both(t => t.clock.advance(to))
      switch (random(12)) {
        case 0: case 1: case 2: write(CR2, kept); break                                             // changes nothing: starts the list
        case 3: kept ^= 0x8000; write(CR2, kept); break                                             // the trigger on or off, as KingSong does
        case 4: kept = control(); write(CR2, kept | (random(2) ? START : 0)); break
        // a trigger that no conversion's end falls together with: see the top of converter.js
        case 5: case 6: if (!planned.has(to)) both(t => t.adc.external(0)); break
        case 7: write(SR, random(32)); break
        case 8: both(t => t.get(SR)); break
        case 9: if (reads) { both(t => t.get(DR)); read++ } break
        case 10: if (!random(4)) write([SQR1, SQR3, SMPR2, CR1][random(4)], random(2 ** 24)); break
        case 11: if (!random(6)) { write(CR2, 0); write(CR2, ON); write(CR2, kept) } else both(t => t.get(JDR1)); break
      }
      both(t => [t.asked, t.moved])
    }
    both(t => t.get(SR)); both(t => t.get(DR)); both(t => t.clock.now)
    both(t => t.counts)                                       // and nobody's count of the measurements misses one
    assert.ok(events[0] <= events[1]); saved += events[1] - events[0]
  }
  assert.ok(read > 2000 && saved > 10_000, `${read} reads, ${saved} events saved`)
})
