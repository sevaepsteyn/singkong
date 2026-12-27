// Tests for a timer that works ahead of the clock (timer.js "Speed", feed.js) and for the fence over RAM that makes it
// safe (core.js, translate.js). The rule: nothing that can be seen may differ from a timer with a clock event for every
// period. So each test runs the same script on two machines, one with a feed and one without, and compares everything
// either one tells. The times in the first tests are worked out by hand. No firmware is needed.
// Run: node --test sim/engine/test/feed.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Machine } from '../machine.js'
import { Core } from '../core.js'
import { Timer } from '../timer.js'
import { Transfers } from '../transfer.js'
import { feeds } from '../feed.js'
import { translate, FENCE } from '../translate.js'
import { Thumb } from './thumb.js'

const TIMER = 0x40012C00, OTHER = 0x40000400, DMA = 0x40020000, RAM = 0x20000000, FLASH = 0x8008000
const CR1 = 0x00, CR2 = 0x04, SMCR = 0x08, DIER = 0x0C, SR = 0x10, EGR = 0x14, CCMR1 = 0x18, CCMR2 = 0x1C, CCER = 0x20, CNT = 0x24, PSC = 0x28, ARR = 0x2C, RCR = 0x30
const CCR1 = 0x34, CCR2 = 0x38, CCR3 = 0x3C, CCR4 = 0x40, DCR = 0x48, DMAR = 0x4C
const CONTROL = n => 0x08 + 20 * (n - 1), COUNT = n => CONTROL(n) + 4, REGISTER = n => CONTROL(n) + 8, MEMORY = n => CONTROL(n) + 12
const EN = 1, TCIE = 2, HTIE = 4, DIR = 0x10, CIRC = 0x20, MINC = 0x80, HALVES = 0x100
const BUFFER = RAM + 0x1B86, SECOND = RAM + 0x2A20       // where display 1.13 keeps its strips' bytes

// A machine with two timers and a transfer controller, as the display's chip has them: the first timer's requests go to
// channel 2 and the second's to channel 6. Nothing runs on the processor: the test is the program. `log` gets every
// interrupt asked for with its time; `periods` gets, for each timer, every period's compare values as the timer's
// `updated` sees them. The two timers' periods are kept apart: which of two timers is worked out first cannot be seen
function rig(quick, window) {
  const machine = new Machine({ hz: 64_000_000 }), { clock, bus, core } = machine, log = [], periods = { a: [], b: [] }
  const system = { request: n => log.push(`irq ${n} at ${clock.now}`) }
  const transfers = new Transfers({ system, bus, irqs: [11, 12, 13, 14, 15, 16, 17] })
  const timer = new Timer({ clock, system, update: 25 }), other = new Timer({ clock, system, update: 29, plain: true })
  bus.add(DMA, 0x400, transfers); bus.add(TIMER, 0x400, timer); bus.add(OTHER, 0x400, other)
  timer.ask = event => { if (event === 1) transfers.request(2) }
  other.ask = event => { if (event === 1) transfers.request(6) }
  timer.updated = () => periods.a.push(`${timer.compare(1)} ${timer.compare(2)} ${timer.compare(3)} ${timer.compare(4)}`)
  other.updated = () => periods.b.push(other.compare(3))
  const all = quick ? feeds(machine, transfers, [[timer, 2], [other, 6]], window) : null
  let events = 0
  const at = clock.at.bind(clock)
  clock.at = (time, run) => { events++; return at(time, run) }
  // The clock at this time, with the processor standing at the instruction that begins then, as a program's write would
  const to = time => { clock.advance(time); core.steps = (time - machine.start) / machine.cycles + 1 }
  return { machine, clock, bus, core, transfers, timer, other, log, periods, feeds: all, to, events: () => events,
    write: (address, value, size = 4) => bus.write(address, size, value), read: (address, size = 4) => bus.read(address, size) }
}

// Set the first timer up as display 1.13 sets timer 1: 89 counts a period, channel 1's match (compare value 0) asking for
// three bytes through the burst address into compare values 2 to 4, from `count` bytes that go round
function strips(r, count = 6363, control = EN | TCIE | DIR | CIRC | MINC | HALVES) {
  for (let i = 0; i < count; i++) r.core.write8(SECOND + i, (i * 7 + 3) % 67)
  r.write(TIMER + ARR, 88); r.write(TIMER + CCMR1, 0x6868); r.write(TIMER + CCMR2, 0x6868); r.write(TIMER + CCER, 0x1110)
  r.write(TIMER + DCR, 0x020E); r.write(TIMER + DIER, 0x200); r.write(TIMER + EGR, 1)
  r.write(DMA + COUNT(2), count); r.write(DMA + REGISTER(2), TIMER + DMAR); r.write(DMA + MEMORY(2), SECOND); r.write(DMA + CONTROL(2), control)
  r.write(TIMER + CR1, 1)
}

// The second timer as display 1.13 sets timer 3: one byte a period, straight into compare value 3
function strip(r, count = 2121, control = EN | TCIE | DIR | CIRC | MINC | HALVES) {
  for (let i = 0; i < count; i++) r.core.write8(BUFFER + i, (i * 5 + 1) % 67)
  r.write(OTHER + ARR, 88); r.write(OTHER + CCMR2, 0x0068); r.write(OTHER + CCER, 0x0100); r.write(OTHER + DIER, 0x200); r.write(OTHER + EGR, 1)
  r.write(DMA + COUNT(6), count); r.write(DMA + REGISTER(6), OTHER + CCR3); r.write(DMA + MEMORY(6), BUFFER); r.write(DMA + CONTROL(6), control)
  r.write(OTHER + CR1, 1)
}

// Both machines' logs, and the registers a program could read, must be the same
function alike(quick, plain, what = '') {
  for (const r of [quick, plain]) {
    // Read first and log after: a read makes a timer that works ahead log the periods it still owed
    const read = [TIMER, OTHER].map(base => [SR, CNT, CCR1, CCR2, CCR3, CCR4, ARR, DIER].map(o => r.read(base + o)).join(' '))
    read.push([0, COUNT(2), COUNT(6), CONTROL(2), CONTROL(6)].map(o => r.read(DMA + o)).join(' '))
    r.log.push(...read)
  }
  assert.equal(quick.clock.now, plain.clock.now)
  // Interrupts that two parts ask for in the same cycle are put in one order: the processor looks only after both
  const settled = log => {
    const out = log.slice()
    for (let i = 0; i < out.length;) {
      let j = i
      if (out[i].startsWith('irq')) { const time = out[i].split(' at ')[1]; while (j + 1 < out.length && out[j + 1].startsWith('irq') && out[j + 1].split(' at ')[1] === time) j++ }
      if (j > i) out.splice(i, j - i + 1, ...out.slice(i, j + 1).sort())
      i = j + 1
    }
    return out
  }
  for (const [name, ahead, events] of [['log', settled(quick.log), settled(plain.log)], ['first timer', quick.periods.a, plain.periods.a], ['second timer', quick.periods.b, plain.periods.b]]) {
    if (ahead.length === events.length && ahead.every((line, i) => line === events[i])) continue
    const i = ahead.findIndex((line, k) => line !== events[k])
    assert.fail(`${what} ${name}: they differ at line ${i} of ${ahead.length} and ${events.length}:\n ahead: ${ahead.slice(Math.max(0, i - 3), i + 3).join(' | ')}\n plain: ${events.slice(Math.max(0, i - 3), i + 3).join(' | ')}`)
  }
}

test('a round of a strip: the same periods, the interrupt at the same cycle, with two clock events for 64 periods and not two for each', () => {
  const quick = rig(true), plain = rig(false)
  for (const r of [quick, plain]) { r.to(1000); strip(r); r.to(1000 + 89 * 2121 + 10) }
  // The timer starts at cycle 1000 and turns round every 89 cycles; each turn-round brings one byte, so the 2,121st ends the round
  assert.deepEqual(plain.log.filter(line => line.startsWith('irq')), [`irq 16 at ${1000 + 89 * 2121}`])
  // The first period shows the compare value from before the start, each later one the byte the period before brought
  assert.equal(plain.periods.b.length, 2122)                 // the forced update at the start, and 2,121 turn-rounds
  assert.deepEqual(plain.periods.b.slice(0, 5), [0, 0, 1, 6, 11])
  alike(quick, plain)
  assert.ok(plain.events() > 2 * 2121, `${plain.events()} events without`)
  assert.ok(quick.events() < 2 * 2121 / 64 + 20, `${quick.events()} events with`)       // two for each 64: the last period's, and the plan after it
  assert.ok(quick.other.coasted > 2000 && plain.other.coasted === 0)
})

test('three strips on one timer: three bytes a period through the burst address, and a round that ends inside a period', () => {
  for (const count of [6363, 100, 7]) {                      // 100 and 7 are not whole periods: a period then takes bytes from two rounds
    const quick = rig(true), plain = rig(false)
    for (const r of [quick, plain]) { r.to(500); strips(r, count); r.to(500 + 89 * 2500) }
    if (count === 6363) assert.deepEqual(plain.log.filter(line => line.startsWith('irq')), [`irq 12 at ${500 + 89 * 2121}`])
    if (count === 7) assert.deepEqual(plain.log.filter(line => line.startsWith('irq')).slice(0, 3), [3, 5, 7].map(k => `irq 12 at ${500 + 89 * k}`))
    alike(quick, plain, `count ${count}:`)
    assert.ok(quick.timer.coasted > 2000 || count === 7, `${quick.timer.coasted} periods worked out late`)
  }
})

test('a byte the program writes is read by the periods after the write and not by those before, wherever it falls in the window', () => {
  for (const window of [2, 5, 64, 500]) {
    const quick = rig(true, window), plain = rig(false)
    for (const r of [quick, plain]) {
      r.to(0); strip(r, 300)
      // Period k (at cycle 89 k) brings byte k - 1. Write byte 40 one cycle before, at, and one cycle after its period: 41
      for (const [time, value] of [[89 * 41 - 2, 60], [89 * 41, 61], [89 * 41 + 2, 62], [89 * 100, 63]]) { r.to(time); r.core.write8(BUFFER + 40, value) }
      r.to(89 * 700)
    }
    // Compare value 61 would be read only if the write at the period's own cycle came first: an instruction that begins at
    // a cycle runs after the events of that cycle, so the period reads 60; a round later it reads 63
    const read = plain.periods.b
    assert.deepEqual([read[42], read[342], read[642]], [60, 63, 63])
    alike(quick, plain, `window ${window}:`)
    assert.ok(quick.feeds.hits >= 1, `window ${window}: ${quick.feeds.hits} writes met the fence`)
  }
})

test('a write far from what the timer is about to read does not meet the fence', () => {
  const quick = rig(true, 64)                                // the next 64 periods; without this number, the whole round
  quick.to(0); strip(quick, 2121); quick.to(89 * 10)
  quick.core.write8(BUFFER + 400, 9); quick.core.write32(RAM + 0x100, 5)
  assert.equal(quick.feeds.hits, 0)
  quick.core.write8(BUFFER + 12, 9)
  assert.equal(quick.feeds.hits, 1)
})

test('the half-way interrupt, a channel that stops at its end, and one switched off and on again', () => {
  const scripts = [
    r => { strip(r, 500, EN | TCIE | HTIE | DIR | CIRC | MINC | HALVES); r.to(89 * 1300) },
    r => { strip(r, 500, EN | TCIE | DIR | MINC | HALVES); r.to(89 * 1300) },                 // not round and round: it ends after 500
    r => {
      strips(r, 600); r.to(89 * 77 + 30)
      r.write(DMA + CONTROL(2), 0); r.to(89 * 300)                                         // off: the timer goes on, and nothing is copied
      r.write(DMA + COUNT(2), 90); r.write(DMA + CONTROL(2), EN | TCIE | DIR | CIRC | MINC | HALVES); r.to(89 * 900)
    },
    r => { strip(r, 500, EN | TCIE | DIR | CIRC | HALVES); r.to(89 * 1300) },                 // every copy from the same byte
    r => { strip(r, 500, EN | TCIE | CIRC | MINC | HALVES); r.to(89 * 700) },                 // the other way: the compare value into memory
  ]
  scripts.forEach((script, k) => {
    const quick = rig(true), plain = rig(false)
    for (const r of [quick, plain]) { r.to(0); script(r) }
    assert.ok(plain.log.some(line => line.startsWith('irq')), `script ${k} asked for no interrupt`)
    alike(quick, plain, `script ${k}:`)
  })
})

test('a timer set in a way that cannot be worked out late keeps to one event a period, and gives the same', () => {
  const scripts = [
    r => { strip(r); r.write(OTHER + DIER, 0x201) },                                       // with the update interrupt
    r => { strip(r); r.write(OTHER + CCR1, 5) },                                           // the match not at the turn-round
    r => { strip(r); r.write(OTHER + RCR, 2); r.write(OTHER + EGR, 1) },                   // an update only every third turn-round
    r => { strip(r); r.write(OTHER + CR1, 0x21) },                                         // counting up and down
    r => { strip(r); r.write(OTHER + DIER, 0x600) },                                       // a second channel asking
    r => { strip(r); r.write(OTHER + CR2, 8) },                                            // asking at the update, not at the match
    r => { strip(r); r.write(DMA + CONTROL(6), 0); r.write(DMA + REGISTER(6), OTHER + ARR); r.write(DMA + CONTROL(6), EN | DIR | CIRC | MINC | HALVES) },   // transfers into the top value
    r => { strips(r); r.write(TIMER + DCR, 0x020D) },                                      // the burst reaches compare value 1
  ]
  scripts.forEach((script, k) => {
    const quick = rig(true), plain = rig(false)
    for (const r of [quick, plain]) { r.to(0); script(r); r.to(89 * 400) }
    alike(quick, plain, `script ${k}:`)
    assert.ok(quick.other.coasted + quick.timer.coasted < 5, `script ${k}: ${quick.other.coasted + quick.timer.coasted} periods were worked out late`)
  })
})

// A made-up program's doings, drawn from a seeded generator: waits, writes into and around the buffers, reads and writes of
// both timers' and both channels' registers, some of them settings that end the working ahead and some that start it again
function storm(r, seed, steps) {
  let s = seed >>> 0
  const next = n => { s = (Math.imul(s, 1664525) + 1013904223) >>> 0; return Math.floor(s / 4294967296 * n) }
  const pick = list => list[next(list.length)]
  let time = 0
  const sizes = [pick([6363, 300, 100]), pick([2121, 250])]
  r.to(0); strips(r, sizes[0]); strip(r, sizes[1])
  for (let i = 0; i < steps; i++) {
    time += 2 * (1 + next(pick([4, 40, 400, 4000])))
    r.to(time)
    const [base, channel, buffer, count] = next(2) ? [TIMER, 2, SECOND, sizes[0]] : [OTHER, 6, BUFFER, sizes[1]]
    const kind = next(100)
    if (kind < 30) {                                         // a write into the buffer, most often just ahead of where it is read
      // Where the channel reads now, if nothing has been changed: worked out from the time, since the channel's own count
      // is behind on the machine that works ahead until something looks at it
      const reading = Math.floor(time / 89) * (base === TIMER ? 3 : 1)
      const place = next(3) ? (reading + next(12)) % Math.max(1, count) : next(Math.max(1, count))
      const size = pick([1, 1, 1, 2, 4]), address = buffer + place - next(size)
      if (size === 1) r.core.write8(address, next(89)); else if (size === 2) r.core.write16(address, next(65536)); else r.core.write32(address, next(2 ** 32))
    }
    else if (kind < 45) r.log.push(`read ${r.read(base + pick([SR, CNT, CCR2, CCR3, CCR4, CCR1, ARR, DIER]))} after ${r.periods[base === TIMER ? 'a' : 'b'].length}`)
    else if (kind < 55) r.log.push(`dma ${r.read(DMA + pick([0, COUNT(channel), CONTROL(channel), MEMORY(channel)]))} after ${r.periods.a.length} ${r.periods.b.length}`)
    else if (kind < 62) r.write(base + SR, pick([0, 0xFFFE, 0xFFFD]))
    else if (kind < 68) r.write(DMA + 4, pick([0xF << 4 * (channel - 1), 2 << 4 * (channel - 1), 4 << 4 * (channel - 1)]))
    else if (kind < 72) r.write(base + pick([CCR2, CCR3, CCR4]), next(89))
    else if (kind < 75) r.write(base + DIER, pick([0x200, 0x200, 0x201, 0x600, 0x300, 0]))
    else if (kind < 78) r.write(base + pick([ARR, ARR, PSC]), pick([88, 88, 43, 200, 0, 1]))
    else if (kind < 80) r.write(base + CR1, pick([1, 1, 0, 0x21]))
    else if (kind < 82) r.write(base + CCR1, pick([0, 0, 7]))
    else if (kind < 84) r.write(base + pick([CCMR1, CCMR2]), pick([0x6868, 0x6060]))
    else if (kind < 86) r.write(base + pick([EGR, CNT, RCR, CR2, DCR, SMCR]), pick([1, 0, 0, 3, 8, 0x020E, 0x44]))
    else if (kind < 87) (base === TIMER ? r.timer : r.other).edge()
    else if (kind < 93) {                                    // the channel switched off, set up again and switched on
      r.write(DMA + CONTROL(channel), 0)
      if (next(2)) r.write(DMA + COUNT(channel), pick([count, 50, 7, 1]))
      if (next(4) === 0) r.write(DMA + REGISTER(channel), base + pick([DMAR, CCR3, CCR2, CCR1, ARR]))
      r.write(DMA + CONTROL(channel), pick([EN | TCIE | DIR | CIRC | MINC | HALVES, EN | TCIE | HTIE | DIR | CIRC | MINC | HALVES, EN | TCIE | DIR | MINC, EN | DIR | CIRC | MINC | 0x200, EN | TCIE | CIRC | MINC]))
    }
    else if (kind < 96) r.write(DMA + CONTROL(channel), r.read(DMA + CONTROL(channel)) ^ pick([EN, TCIE, HTIE, CIRC]))
    else r.log.push(`compare ${r.timer.compare(2)} ${r.other.compare(3)} duty ${r.timer.duty(3)}`)
  }
  r.to(time + 2 * next(5000))
}

test('200 made-up programs that write into the buffers and change the settings at any moment: the same either way', () => {
  let late = 0, hits = 0
  for (let seed = 1; seed <= 200; seed++) {
    const quick = rig(true, [64, 64, 3, 700][seed % 4]), plain = rig(false)
    storm(quick, seed, 300); storm(plain, seed, 300)
    alike(quick, plain, `seed ${seed}:`)
    late += quick.timer.coasted + quick.other.coasted; hits += quick.feeds.hits
  }
  assert.ok(late > 500_000, `only ${late} periods were worked out late`)
  assert.ok(hits > 500, `only ${hits} writes met the fence`)
})

test('a buffer that starts at the edge of a piece fences the piece before it too, for a word that reaches in from there', () => {
  // Translated code asks only about the piece a store starts in (translate.js), so a word stored at the buffer's start
  // less 3 must find that piece fenced; two pieces before, nothing is
  const r = rig(true), start = 0x1C00, piece = start >>> FENCE
  r.to(0)
  r.write(OTHER + ARR, 88); r.write(OTHER + CCMR2, 0x0068); r.write(OTHER + CCER, 0x0100); r.write(OTHER + DIER, 0x200); r.write(OTHER + EGR, 1)
  r.write(DMA + COUNT(6), 300); r.write(DMA + REGISTER(6), OTHER + CCR3); r.write(DMA + MEMORY(6), RAM + start); r.write(DMA + CONTROL(6), EN | TCIE | DIR | CIRC | MINC | HALVES)
  r.write(OTHER + CR1, 1)
  r.to(89 * 3)
  assert.ok(r.core.fence[piece] > 0, 'the buffer itself is fenced')
  assert.ok(r.core.fence[piece - 1] > 0, 'and the piece before it')
  assert.equal(r.core.fence[piece - 2], 0)
  const before = r.feeds.hits
  r.core.write32(RAM + start - 3, 0x11223344)
  assert.equal(r.feeds.hits, before + 1)
})

// ---- the fence itself ---------------------------------------------------------------------------------------------

// A core with a program and a fence over one piece of RAM. told gets, for every write that meets the fence, the number of
// the instruction and what the byte at `watched` still holds
function fenced(image, hot, pieces, watched) {
  const core = new Core({ read: () => 0, write: () => {} }), told = []
  core.fence = new Uint8Array(0x20000 >>> FENCE)
  for (const piece of pieces) core.fence[piece] = 1
  core.fenced = () => told.push([core.steps, core.read8(watched)])
  core.load(FLASH, image); core.reset(FLASH)
  if (hot) core.hot = hot; else core.translating = false
  return { core, told }
}

test('a store into a fenced piece of RAM is told first, by step() and by translated code alike; other stores are not', () => {
  // r0 = an address; loop: store a byte, a half and a word from there on, move on 7 bytes, and again
  const image = new Thumb().set(0, RAM + 0x3C0).movs(1, 0xAB).at('loop').strb(1, 0, 0).str(1, 0, 4).adds(0, 7).adds(1, 1).b('loop').image(FLASH)
  const piece = 0x400 >>> FENCE, watched = RAM + 0x400
  const slow = fenced(image, 0, [piece], watched), fast = fenced(image, 1, [piece], watched), open = fenced(image, 1, [], watched)
  for (const c of [slow, fast, open]) c.core.run(400)
  assert.ok(fast.core.translated > 0 && slow.core.translated === 0)
  assert.deepEqual(fast.told, slow.told)
  assert.equal(open.told.length, 0)
  // The first write that is told finds the byte at 400 still 0: it is told before it is made
  assert.equal(slow.told[0][1], 0)
  assert.ok(slow.told.length >= 10 && slow.told.length <= 30, `${slow.told.length} told`)
  const ram = c => Buffer.from(c.core.state().ram.subarray(0, 0x1000)).toString('hex')
  assert.equal(ram(fast), ram(slow)); assert.equal(ram(open), ram(slow))
  assert.deepEqual([...fast.core.r], [...slow.core.r])
})

test('a core without a fence gets the very same translated functions as before', () => {
  const image = new Thumb().set(0, RAM + 0x3C0).movs(1, 0xAB).at('loop').strb(1, 0, 0).str(1, 0, 4).adds(0, 7).b('loop').image(FLASH)
  const core = new Core({ read: () => 0, write: () => {} })
  core.load(FLASH, image)
  const plain = translate(core.flash, FLASH + 8).source, guarded = translate(core.flash, FLASH + 8, undefined, false, true).source
  assert.ok(!plain.includes('fence') && !/\bf\[/.test(plain))
  assert.ok(guarded.includes('c.fence') && /\bf\[o >>> 6\] === 0/.test(guarded))
})
