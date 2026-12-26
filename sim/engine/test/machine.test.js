// Tests for the machine: processor, clock, bus and interrupt controller joined together. The small programs are those of the
// Python probe's tests (sim/tests/test_exceptions.py has their assembly) and one more, shown here. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Machine, CYCLES_PER_STEP } from '../machine.js'
import { Registers } from '../bus.js'

const BASE = 0x8008000
const hex = s => Uint8Array.from(s.match(/../g), b => parseInt(b, 16))
const TABLE = (svc, pendsv, systick) => '0010002041800008' + '00000000'.repeat(9) + svc + '0000000000000000' + pendsv + systick
const ALL = hex(TABLE('6b800008', '67800008', '6f800008') + '0c484ff080510024002500260027016000bf00bf00df1036074863214160072101600134fde7013570470136704701377047000004ed00e010e000e0')
const MASKED = hex(TABLE('00000000', '5b800008', '00000000') + '72b607484ff080510024002501600134322cfcd162b60134fde725467047000004ed00e0')
const SWITCH = hex(TABLE('00000000', '5f800008', '00000000') + '09480a4981614ff08071c1617721016080f3098806484ff080510160fee76ff0020e70470b26fee7000800206580000804ed00e0')

// reset:  r4-r7 = 0; priorities of the chip's interrupts 0, 1, 2 = 0x80, 0x40, 0xC0; switch all three on; ask for interrupt 0
// loop:   r3 += 1; b loop
// first:  ask for interrupts 1 and 2; nop; r4 = r6; r5 = r7; return
// second: r6 += 1; r8 = lr; r9 = number of the handler that is running; return
// third:  r7 += 1; r10 = lr; return
const NESTED = hex('001000204d800008' + '00000000'.repeat(14) + '6b8000087780000881800008' +
  '00240025002600270c480d4901600d48072101600c48012101600133fde70621016000bf34463d4670470136f046eff3058970470137f2467047000000e400e08040c00000e100e000e200e0')

// A machine with a program loaded and started
function start(image) {
  const machine = new Machine()
  machine.load(BASE, image); machine.reset(BASE)
  return machine
}

test('a task switch request and a supervisor call each run their handler once', () => {
  const m = start(ALL)
  assert.equal(m.run(60), 60)
  assert.deepEqual([m.core.r[5], m.core.r[6]], [1, 17])
})

test('a request is served right after the instruction that makes it', () => {
  const m = start(ALL)
  m.run(8)                                                  // seven instructions up to the request, then the handler's first
  assert.equal(m.core.ipsr, 14)
  assert.equal(m.core.r[5], 1)
})

test('the tick comes every 100 cycles once it is switched on, and no instruction is lost or run twice', () => {
  const m = start(ALL)
  m.run(10_000)
  const r = m.core.r, ticks = r[7], expected = 10_000 * CYCLES_PER_STEP / 100
  assert.ok(expected - 3 <= ticks && ticks <= expected, `${ticks} ticks`)
  assert.ok(Math.abs(10_000 - (20 + 2 * r[4] + 2 * ticks)) <= 2, `${r[4]} turns, ${ticks} ticks`)
})

test('the clock follows the processor: a fixed number of cycles for every instruction', () => {
  const m = start(ALL)
  m.run(1234)
  assert.equal(m.clock.now, 1234 * CYCLES_PER_STEP)
  assert.equal(m.core.steps, 1234)
})

test('with interrupts off a request waits, and is served right after they are switched on', () => {
  const m = start(MASKED)
  m.run(500)
  assert.equal(m.core.r[5], 50)
  assert.ok(m.core.r[4] > 100)
  assert.deepEqual([m.core.ipsr, m.core.r[0], m.core.r[13]], [0, 0xE000ED04, 0x20001000])
})

test('a handler can return to a task saved on the process stack', () => {
  const m = start(SWITCH)
  m.run(200)
  assert.deepEqual([m.core.r[6], m.core.r[0], m.core.r[13], m.core.control & 2, m.core.msp], [11, 0x77, 0x20000820, 2, 0x20000FE0])
})

test('a more urgent interrupt breaks into a handler; a less urgent one waits for it to end', () => {
  const m = start(NESTED)
  m.run(200)
  const r = m.core.r
  assert.deepEqual([r[4], r[5]], [1, 0])                    // seen by the first handler: the second had run, the third had not
  assert.deepEqual([r[6], r[7]], [1, 1])                    // each ran once
  assert.equal(r[8], 0xFFFFFFF1)                            // the second returned into another handler
  assert.equal(r[9], 17)
  assert.equal(r[10], 0xFFFFFFF9)                           // the third returned into normal code
  assert.deepEqual([m.core.ipsr, r[13]], [0, 0x20001000])
  assert.ok(r[3] > 50)
})

test('a part of the chip can ask for its interrupt from a clock event', () => {
  const m = start(NESTED)
  m.run(20)
  const before = m.core.r[6]
  m.clock.after(10, () => m.system.request(1))
  m.run(20)
  assert.equal(m.core.r[6], before + 1)
})

test('an event fires at its own time even in the middle of a long run', () => {
  const m = start(MASKED), seen = []
  m.clock.at(301, () => seen.push([m.clock.now, m.core.steps]))
  m.run(1000)
  assert.deepEqual(seen, [[301, 151]])                      // after the instruction during which its time came
})

test('a register read sees the clock at the time of the read', () => {
  const m = start(hex('0010002009800008' + '0148' + '0168' + 'fee7' + 'fee7' + '00000140'))   // r1 = [0x40010000]; b .
  const times = []
  m.bus.add(0x40010000, 0x400, { read: () => { times.push(m.clock.now); return 0 }, write() {} })
  m.run(50)
  assert.deepEqual(times, [CYCLES_PER_STEP])                // one instruction had finished before the read
})

test('two runs of the same program are the same, step for step, however the run is cut up', () => {
  const a = start(ALL), b = start(ALL)
  a.run(5000)
  for (let i = 0; i < 5000; i += 7) b.run(Math.min(7, 5000 - i))
  assert.deepEqual([...a.core.r], [...b.core.r])
  assert.equal(a.clock.now, b.clock.now)
})

test('parts added to the machine get their addresses, and an address with nothing behind it stops the run', () => {
  const m = start(hex('0010002009800008' + '0148' + '0168' + 'fee7' + 'fee7' + '00000140'))
  assert.throws(() => m.run(10), /nothing at 40010000/)
  const again = start(hex('0010002009800008' + '0148' + '0168' + 'fee7' + 'fee7' + '00000140'))
  again.bus.add(0x40000000, 0x30000, new Registers({ start: { 0x40010000: 0x55 } }))
  again.run(10)
  assert.equal(again.core.r[1], 0x55)
})

test('a part can stop the machine, as the watchdog does when the chip would restart', () => {
  const m = start(MASKED)
  m.clock.at(100, () => m.stop('watchdog'))
  assert.equal(m.run(1000), 50)
  assert.equal(m.stopped, 'watchdog')
  assert.equal(m.run(1000), 0)
})

test('a change of interrupt mask that changes nothing does not stop the processor, and the run is the same as if it did', () => {
  // the tick every 100 cycles; loop: interrupts off; r4 += 1; interrupts on; r5 += 1; b loop. The tick's handler: r6 += 1
  const image = hex(TABLE('00000000', '00000000', '55800008') + '0548' + '6321' + '4160' + '0721' + '0160' + '72b6' + '0134' + '62b6' + '0135' + 'fae7' + '0136' + '7047' + '10e000e0')
  const quick = start(image), plain = start(image)
  let stops = 0
  const ask = quick.core.masked
  quick.core.masked = () => { const must = ask(); if (must) stops++; return must }
  plain.core.masked = null                                 // the core then stops at every change of mask
  plain.clock.at(1001, () => plain.system.request(3)); quick.clock.at(1001, () => quick.system.request(3))
  for (let i = 0; i < 200; i++) {
    plain.run(97); quick.run(97)
    assert.deepEqual([[...quick.core.r], quick.clock.now, [...quick.taken]], [[...plain.core.r], plain.clock.now, [...plain.taken]])
  }
  assert.ok(quick.core.r[6] > 50 && quick.core.r[4] > 1000)                // the tick came many times between the changes of mask
  assert.ok(stops > 20 && stops < 500, String(stops))                      // and only then was the processor stopped
})
