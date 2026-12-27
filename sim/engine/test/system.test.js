// Tests for the system block of the chip: which interrupt comes next (priorities and masks), the registers that control this,
// and the system tick. The rules are ARM's, for the Cortex-M3 (ARMv7-M manual, section B1.5 and B3). No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../clock.js'
import { System, PENDSV, SVCALL, TICK, IRQ } from '../system.js'

const ENABLE = 0xE000E100, DISABLE = 0xE000E180, PEND = 0xE000E200, UNPEND = 0xE000E280, PRIORITY = 0xE000E400
const ICSR = 0xE000ED04, VTOR = 0xE000ED08, AIRCR = 0xE000ED0C, SYSTEM_PRIORITY = 0xE000ED18
const TICK_CONTROL = 0xE000E010, TICK_RELOAD = 0xE000E014, TICK_VALUE = 0xE000E018

// A system block with a stand-in for the processor core: only the fields the block looks at
function setup() {
  const clock = new Clock(), core = { primask: 0, faultmask: 0, basepri: 0, ipsr: 0, vtor: 0, attention: false }
  const system = new System(clock, core)
  // Switch an outside interrupt on with a priority, and ask for it
  const ask = (n, priority) => { system.write(PRIORITY + n, 1, priority); system.write(ENABLE + (n >> 5) * 4, 4, 1 << (n & 31)); system.request(n) }
  return { clock, core, system, ask }
}

test('nothing is asked for, so nothing comes', () => {
  assert.equal(setup().system.next(), 0)
})

test('an outside interrupt comes only when it is both asked for and switched on', () => {
  const { system } = setup()
  system.request(5)
  assert.equal(system.next(), 0)
  system.write(ENABLE, 4, 1 << 5)
  assert.equal(system.next(), IRQ + 5)
  system.write(DISABLE, 4, 1 << 5)
  assert.equal(system.next(), 0)
  assert.equal(system.read(ENABLE, 4), 0)
})

test('the lower priority number wins; with equal numbers the lower interrupt number wins', () => {
  const { system, ask } = setup()
  ask(7, 0x40); ask(3, 0x80); ask(9, 0x40)
  assert.equal(system.next(), IRQ + 7)
  system.entered(IRQ + 7); system.returned(IRQ + 7)
  assert.equal(system.next(), IRQ + 9)
})

test('taking an interrupt ends the request for it', () => {
  const { system, ask } = setup()
  ask(2, 0)
  system.entered(IRQ + 2)
  assert.equal(system.read(PEND, 4), 0)
  system.returned(IRQ + 2)
  assert.equal(system.next(), 0)
})

test('a handler is interrupted only by something more urgent than itself', () => {
  const { system, ask, core } = setup()
  ask(1, 0x80); system.entered(IRQ + 1); core.ipsr = IRQ + 1
  ask(2, 0x80); assert.equal(system.next(), 0)             // equal: waits
  ask(3, 0xC0); assert.equal(system.next(), 0)             // less urgent: waits
  ask(4, 0x40); assert.equal(system.next(), IRQ + 4)       // more urgent: interrupts the handler
  system.entered(IRQ + 4)
  assert.equal(system.next(), 0)
  system.returned(IRQ + 4)
  assert.equal(system.next(), 0)                           // still inside the first handler
  system.returned(IRQ + 1)
  assert.equal(system.next(), IRQ + 2)
})

test('the masks hold interrupts back', () => {
  const { system, ask, core } = setup()
  ask(1, 0x40); ask(2, 0x80)
  core.primask = 1; assert.equal(system.next(), 0)
  core.primask = 0; core.faultmask = 1; assert.equal(system.next(), 0)
  core.faultmask = 0; core.basepri = 0x40; assert.equal(system.next(), 0)          // holds back 0x40 and everything less urgent
  core.basepri = 0x80; assert.equal(system.next(), IRQ + 1)
  core.basepri = 0; assert.equal(system.next(), IRQ + 1)
})

test('only the top four bits of a priority exist on this chip', () => {
  const { system } = setup()
  system.write(PRIORITY + 6, 1, 0xFF)
  assert.equal(system.read(PRIORITY + 6, 1), 0xF0)
  system.write(PRIORITY + 8, 4, 0x12345678)
  assert.equal(system.read(PRIORITY + 8, 4), 0x10305070)
})

test('with priority grouping, the low part of a priority orders requests but does not interrupt a handler', () => {
  const { system, ask, core } = setup()
  system.write(AIRCR, 4, 0x05FA0500)                       // group = top two bits
  ask(1, 0x60); system.entered(IRQ + 1); core.ipsr = IRQ + 1
  ask(2, 0x40); assert.equal(system.next(), 0)             // same group (01), so it waits
  ask(3, 0x30); assert.equal(system.next(), IRQ + 3)       // group 00
  system.entered(IRQ + 3); system.returned(IRQ + 3); system.returned(IRQ + 1)
  assert.equal(system.next(), IRQ + 2)
})

test('the grouping register needs its key, and reads back', () => {
  const { system } = setup()
  system.write(AIRCR, 4, 0x00000300)
  assert.equal(system.read(AIRCR, 4), 0xFA050000)
  system.write(AIRCR, 4, 0x05FA0300)
  assert.equal(system.read(AIRCR, 4), 0xFA050300)
  assert.equal(system.resetAsked, false)
  system.write(AIRCR, 4, 0x05FA0304)
  assert.equal(system.resetAsked, true)
})

test('a request can be made and taken back through the registers', () => {
  const { system } = setup()
  system.write(ENABLE + 4, 4, 1 << 5)                      // interrupt 37
  system.write(PEND + 4, 4, 1 << 5)
  assert.equal(system.next(), IRQ + 37)
  assert.equal(system.read(PEND + 4, 4), 1 << 5)
  system.write(UNPEND + 4, 4, 1 << 5)
  assert.equal(system.next(), 0)
})

test('the task switch and the tick are asked for through the control register, with their own priorities', () => {
  const { system, core } = setup()
  system.write(ICSR, 4, 1 << 28)
  assert.equal(system.next(), PENDSV)
  assert.equal(system.read(ICSR, 4), (1 << 28 | PENDSV << 12 | 1 << 11) >>> 0)     // asked for; next; no handler running
  system.write(ICSR, 4, 1 << 26)
  assert.equal(system.next(), PENDSV)                      // equal priority: the lower number
  system.write(SYSTEM_PRIORITY + 10, 1, 0xFF)              // task switch to the least urgent
  assert.equal(system.read(SYSTEM_PRIORITY + 8, 4), 0x00F00000)
  assert.equal(system.next(), TICK)
  system.write(ICSR, 4, 1 << 25)                           // take the tick back
  assert.equal(system.next(), PENDSV)
  system.write(ICSR, 4, 1 << 27)
  assert.equal(system.next(), 0)
  core.ipsr = SVCALL
  assert.equal(system.read(ICSR, 4) & 0x1FF, SVCALL)
})

test('the address of the handler table goes to the core', () => {
  const { system, core } = setup()
  system.write(VTOR, 4, 0x08008000)
  assert.equal(core.vtor, 0x08008000)
  assert.equal(system.read(VTOR, 4), 0x08008000)
})

test('the tick counts down from its reload value and asks for its interrupt at zero', () => {
  const { system, clock } = setup()
  system.write(TICK_RELOAD, 4, 99); system.write(TICK_VALUE, 4, 0); system.write(TICK_CONTROL, 4, 7)
  clock.advance(99); assert.equal(system.next(), 0)
  clock.advance(100); assert.equal(system.next(), TICK)
  system.entered(TICK); system.returned(TICK)
  clock.advance(130)
  assert.equal(system.read(TICK_VALUE, 4), 99 - 30)
  clock.advance(1000)
  assert.equal(system.next(), TICK)                        // asked for once, however many periods went by
})

test('the tick has a flag that reading clears, and can run without its interrupt', () => {
  const { system, clock } = setup()
  system.write(TICK_RELOAD, 4, 9); system.write(TICK_CONTROL, 4, 5)
  assert.equal(system.read(TICK_CONTROL, 4), 5)
  clock.advance(10)
  assert.equal(system.next(), 0)
  assert.equal(system.read(TICK_CONTROL, 4), 5 | 1 << 16)
  assert.equal(system.read(TICK_CONTROL, 4), 5)
  system.write(TICK_CONTROL, 4, 0)
  clock.advance(100)
  assert.equal(system.read(TICK_CONTROL, 4), 0)
})

test('any change that could let an interrupt through asks the core for attention', () => {
  const { system, core, clock } = setup()
  const changes = [() => system.request(1), () => system.write(ENABLE, 4, 2), () => system.write(PRIORITY + 1, 1, 0), () => system.write(ICSR, 4, 1 << 28),
    () => system.entered(PENDSV), () => system.returned(PENDSV), () => { system.write(TICK_RELOAD, 4, 9); system.write(TICK_CONTROL, 4, 7); core.attention = false; clock.advance(10) }]
  for (const change of changes) { core.attention = false; change(); assert.equal(core.attention, true, String(change)) }
})

// The same block as the Cortex-M0+ of the battery's chip has it: ARM's user guide for that processor (docs/sources.md [63]), sections 2.3.5, 4.2 and 4.3
const smallBlock = () => {
  const core = { primask: 0, faultmask: 0, basepri: 0, ipsr: 0, vtor: 0, attention: false }
  return { core, system: new System(new Clock(), core, { small: true }) }
}

test('small processor: four levels of urgency, and the rest of a priority reads as zero', () => {
  const { system } = smallBlock()
  system.write(PRIORITY, 4, 0xFF7F3FC0)
  assert.equal(system.read(PRIORITY, 4), 0xC04000C0)                 // the guide: writing 255 saves 192
  system.write(0xE000ED20, 4, 0xFF << 16 | 0x40 << 24)
  assert.equal(system.read(0xE000ED20, 4), 0x40C00000)
})

test('small processor: 0x7F and 0x40 are the same level, so neither interrupts the other', () => {
  const { system } = smallBlock()
  system.write(PRIORITY, 4, 0x7F | 0x40 << 8 | 0x3F << 16); system.write(ENABLE, 4, 7)
  system.request(0); system.entered(IRQ)
  system.request(1); assert.equal(system.next(), 0)
  system.request(2); assert.equal(system.next(), IRQ + 2)            // level 0
})

test('small processor: a write to the priority grouping changes nothing; the restart request still works', () => {
  const { system } = smallBlock()
  system.write(PRIORITY, 4, 0x80 | 0x40 << 8); system.write(ENABLE, 4, 3)
  system.write(AIRCR, 4, 0x05FA0700)                                 // on a Cortex-M3: no priority interrupts any other
  assert.equal(system.read(AIRCR, 4), 0xFA050000)
  system.request(0); system.entered(IRQ); system.request(1)
  assert.equal(system.next(), IRQ + 1)
  system.write(AIRCR, 4, 0x05FA0004); assert.equal(system.resetAsked, true)
})

test('small processor: 32 interrupts, no list of running handlers, and its own constants', () => {
  const { system } = smallBlock()
  for (const a of [ENABLE + 4, DISABLE + 4, PEND + 4, UNPEND + 4, PRIORITY + 32, 0xE000ED18, 0xE000ED14]) system.write(a, 4, 0xC0C0C0C0)
  for (const a of [ENABLE + 4, PEND + 4, PRIORITY + 32, 0xE000ED18]) assert.equal(system.read(a, 4), 0, a.toString(16))
  system.request(3); system.entered(IRQ + 3)
  assert.equal(system.read(0xE000E300, 4), 0)
  assert.deepEqual([system.read(0xE000ED00, 4), system.read(0xE000ED14, 4)], [0x410CC601, 0x204])
})
