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

// ---- a machine's own speed, and sleeping ----------------------------------------------------------------------------

// ALL with its loop changed to: wait for interrupt; b loop
const WAITS = hex(TABLE('6b800008', '67800008', '6f800008') + '0c484ff080510024002500260027016000bf00bf00df103607486321416007210160' + '30bf' + 'fde7013570470136704701377047000004ed00e010e000e0')
// ALL without its two requests, with interrupts masked first, and the loop: wait for interrupt; r4 += 1; b loop
const WAITS_MASKED = hex(TABLE('6b800008', '67800008', '6f800008') + '0c484ff08051002400250026002700bf72b600bf00bf00bf07486321416007210160' + '30bf0134fce7' + '70470136704701377047000004ed00e010e000e0')

// WAITS with the tick every 10 cycles: the wait then comes one instruction before the next tick
const WAITS_OFTEN = hex(Buffer.from(WAITS).toString('hex').replace('63214160', '09214160'))

// A machine with this program, which notes the cycle at which each handler starts
function noting(image, settings) {
  const machine = new Machine(settings), starts = [], entered = machine.core.watch.entered
  machine.core.watch.entered = n => { starts.push([n, machine.start + machine.core.steps * machine.cycles]); entered(n) }
  machine.load(BASE, image); machine.reset(BASE)
  return { machine, starts }
}

test('a machine has its own speed: cycles for each instruction, and cycles a second', () => {
  const usual = new Machine()
  assert.deepEqual([usual.cycles, usual.hz], [CYCLES_PER_STEP, 72_000_000])
  const m = new Machine({ cycles: 3, hz: 64_000_000 })
  m.load(BASE, ALL); m.reset(BASE)
  m.run(1000)
  assert.equal(m.clock.now, 3000)
  assert.equal(m.hz, 64_000_000)
  // The tick comes every 100 cycles: with 3 cycles an instruction, in 3,000 cycles it comes 29 or 30 times
  assert.ok(m.core.r[7] === 29 || m.core.r[7] === 30, `${m.core.r[7]} ticks`)
})

test('a machine that sleeps skips to the next event at "wait for interrupt": every interrupt starts at the same cycle as without', () => {
  const awake = noting(WAITS), asleep = noting(WAITS, { sleeps: true })
  assert.equal(awake.machine.run(10_000), 10_000)
  assert.equal(asleep.machine.run(10_000), 10_000)
  assert.ok(awake.starts.length >= 99, `${awake.starts.length} handlers`)
  assert.deepEqual(asleep.starts, awake.starts)
  assert.equal(asleep.machine.clock.now, awake.machine.clock.now)
  assert.equal(asleep.machine.core.r[7], awake.machine.core.r[7])
  assert.equal(awake.machine.slept, 0)
  // Each tick costs four instructions: the handler's two, the branch and the wait. The rest of the time is skipped
  assert.ok(asleep.machine.slept > 9_000 && asleep.machine.slept < 10_000 - 4 * 95, `${asleep.machine.slept} skipped`)
})

test('a machine of three cycles an instruction starts each tick at the first instruction boundary at or after its time', () => {
  const { machine, starts } = noting(ALL, { cycles: 3 })
  machine.run(4_000)
  const ticks = starts.filter(([number]) => number === 15).map(([, cycle]) => cycle)
  assert.ok(ticks.length >= 118, `${ticks.length} ticks`)
  assert.ok(ticks.every(cycle => cycle % 3 === 0))
  // The tick is due every 100 cycles from some cycle on; each start is less than one instruction after its due time
  assert.ok([0, 1, 2].some(late => ticks.every((cycle, k) => { const after = cycle - (ticks[0] - late + 100 * k); return after >= 0 && after < 3 })), `${ticks.slice(0, 6)}`)
})

test('a sleep that begins one instruction before the next interrupt skips no further than that', () => {
  const awake = noting(WAITS_OFTEN), asleep = noting(WAITS_OFTEN, { sleeps: true })
  awake.machine.run(2_000); asleep.machine.run(2_000)
  assert.ok(awake.starts.length > 300)
  assert.deepEqual(asleep.starts, awake.starts)
  assert.ok(asleep.machine.slept > 0)
})

test('a sleeping machine sleeps in translated code as well', () => {
  const stepped = noting(WAITS, { sleeps: true }), translated = noting(WAITS, { sleeps: true })
  stepped.machine.core.translating = false; translated.machine.core.hot = 2
  stepped.machine.run(10_000); translated.machine.run(10_000)
  assert.ok(translated.machine.core.translated > 0)
  assert.deepEqual(translated.starts, stepped.starts)
  assert.equal(translated.machine.slept, stepped.machine.slept)
})

test('a reset wakes a sleeping machine', () => {
  const { machine } = noting(WAITS, { sleeps: true })
  machine.run(1_000)
  const slept = machine.slept
  assert.ok(slept > 0)
  machine.reset(BASE)
  machine.run(3)
  assert.equal(machine.slept, slept)
  assert.equal(machine.core.r[15], BASE + 0x40 + 2 + 4 + 2)       // three instructions on from the start: two short ones and a long one
})

test('a machine that has woken stays awake through events that ask for no interrupt', () => {
  const awake = noting(WAITS), asleep = noting(WAITS, { sleeps: true })
  for (const { machine } of [awake, asleep]) machine.clock.every(6, () => {})      // an event every three instructions, for nothing
  awake.machine.run(2_000); asleep.machine.run(2_000)
  assert.ok(awake.starts.length >= 19, `${awake.starts.length} handlers`)
  assert.deepEqual(asleep.starts, awake.starts)
  assert.deepEqual([...asleep.machine.core.r].slice(0, 15), [...awake.machine.core.r].slice(0, 15))   // all but the place in the waiting loop
  assert.ok(asleep.machine.slept > 1_500)
})

test('a sleeping machine run in pieces gives the same as in one run', () => {
  const whole = noting(WAITS, { sleeps: true }), pieces = noting(WAITS, { sleeps: true })
  whole.machine.run(5_000)
  let done = 0
  for (const n of [1, 7, 49, 50, 51, 300, 1, 1, 4540]) done += pieces.machine.run(n)
  assert.equal(done, 5_000)
  assert.deepEqual(pieces.starts, whole.starts)
  assert.equal(pieces.machine.slept, whole.machine.slept)
  assert.deepEqual([...pieces.machine.core.r], [...whole.machine.core.r])
})

test('an interrupt that is asked for but masked ends the sleep without starting its handler', () => {
  const { machine, starts } = noting(WAITS_MASKED, { sleeps: true })
  machine.run(1_000)
  assert.deepEqual(starts, [])
  // The tick is switched on by instruction 16, which begins at cycle 30, so it comes at cycle 130: instruction time 65.
  // The wait is instruction 17, so 48 are skipped. After that the tick stays asked for, and the wait no longer sleeps
  assert.equal(machine.slept, 65 - 17)
  assert.equal(machine.core.r[4], Math.ceil((1_000 - 65) / 3))
})

test('what ends a sleep: a request that could start if no mask held every interrupt back; one below the priority floor does not', () => {
  const { machine } = noting(WAITS, { sleeps: true }), { core, system } = machine
  assert.equal(system.wakes(), false)                      // nothing is asked for
  system.write(0xE000ED20, 4, 0x80000000)                    // the tick's priority: 0x80
  system.write(0xE000ED04, 4, 1 << 26)                       // ask for the tick
  assert.equal(system.wakes(), true)
  core.primask = 1
  assert.deepEqual([system.next(), system.wakes()], [0, true])
  core.primask = 0; core.basepri = 0x40                    // the floor: only priorities more urgent than 0x40 may start
  assert.deepEqual([system.next(), system.wakes()], [0, false])
  core.basepri = 0xC0
  assert.deepEqual([system.next(), system.wakes()], [15, true])
})

test('a machine with the small processor joins its parts: a compare-and-branch is refused, and four levels of priority are kept', () => {
  const m = new Machine({ small: true, sleeps: true, hz: 48_000_000 })
  m.load(BASE, hex('0010002009800008' + '00b1'))                            // cbz r0
  m.reset(BASE)
  assert.throws(() => m.run(1), /not known: b100 at 08008008/)
  m.system.write(0xE000E400, 4, 0xFF); assert.equal(m.system.read(0xE000E400, 4), 0xC0)
  assert.equal(m.bus.bands, false)
})
