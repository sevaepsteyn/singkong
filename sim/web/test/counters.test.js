// The counters the worker puts on a board for the Architecture panel. They are tried here on a real board with an empty
// program: nothing runs, and each part is used by hand, so that every count is known.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Counters, COUNTS, LEVELS } from '../counters.js'
import { Board } from '../../engine/board.js'
import { Display, connect as show, message } from '../../engine/display.js'
import { Pack, connect as plug, frame } from '../../engine/pack.js'
import { Suspension, SPRUNG } from '../../engine/suspension.js'
import { Rig } from '../../engine/rig.js'
import { attach } from '../../engine/displaychip.js'

// A board as the worker makes it, without a motor: the display, a pack on each line, and stand-ins for the rest
function made() {
  const board = new Board(new Uint8Array(64)), display = show(board, new Display({}))
  const packs = { 3: plug(board, 3, new Pack({})), 4: plug(board, 4, new Pack({})) }
  const drive = { torque: 0, current: 0, volts: 84 }, wheel = { velocity: 0, asked: 0 }, suspension = new Suspension(SPRUNG)
  return { board, display, packs, drive, wheel, suspension, parts: board.machine.parts }
}
const request = command => frame('250146', command, [])                // what the controller sends a pack, with a sound checksum

test('every count starts at nothing, and a sample holds every count and every level by name', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  const s = c.sample(1.5)
  assert.equal(s.time, 1.5)
  assert.deepEqual(Object.keys(s.counts).sort(), [...COUNTS].sort()); assert.deepEqual(Object.keys(s.levels).sort(), [...LEVELS].sort())
  for (const name of COUNTS) assert.equal(s.counts[name], 0, name)
  for (const name of LEVELS) assert.equal(typeof s.levels[name], 'number', name)
})

test('bytes on the serial lines: each byte the program sends, and each byte the far end puts on the line', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  for (const byte of request(0x42)) m.parts.serial3.sent(byte)          // the pack on line 3 hears a whole request and answers
  for (const byte of [1, 2, 3]) m.parts.serial1.sent(byte)              // nothing listens on the phone's line; it is counted all the same
  m.board.phone([9, 9])
  const s = c.sample(0), answer = new Pack({}).measurements().length
  assert.equal(s.counts.serial3Out, request(0x42).length); assert.equal(s.counts.serial3In, 0)   // the answer leaves the pack 5 ms later
  assert.equal(s.counts.pack3Requests, 1); assert.equal(s.last.pack3, '42')
  assert.equal(s.counts.serial1Out, 3); assert.equal(s.counts.serial1In, 2)
  assert.equal(s.counts.serial4Out, 0); assert.equal(s.counts.pack4Requests, 0); assert.equal(s.last.pack4, undefined)
  m.board.machine.clock.advance(m.board.machine.clock.now + 360_000)
  assert.equal(c.sample(0).counts.serial3In, answer)
  // the counters changed nothing: the pack was asked once, and its answer is on its way into the chip
  assert.equal(m.packs[3].asked.get(0x42), 1)
})

test('bytes on the two SPI buses: the motion sensor, the display while pin D2 is low, and whole messages with their kind', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  const { spi1, spi3 } = m.parts
  assert.equal(spi1.exchange(0xF5), 0); spi1.exchange(0)                // counted whether or not the sensor is selected
  m.display.select(0); for (const byte of message([0x23])) spi3.exchange(byte); m.display.select(1)
  spi3.exchange(0x90)                                                   // not for the display: its select pin is high
  const s = c.sample(0)
  assert.equal(s.counts.imuBytes, 2); assert.equal(s.counts.displayBytes, 21); assert.equal(s.counts.displayMessages, 1)
  assert.equal(s.last.display, '23'); assert.equal(s.counts.otherBytes, 1)
  assert.equal(m.display.messages, 1)                                   // the display still took its message
})

test('converter inputs: each measurement is counted under what is behind that input, and converter 2\'s input 0 apart', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  const { converter1, converter2 } = m.parts
  m.board.analog[9] = 0.25
  assert.equal(converter1.input(9), 0.25); converter1.counted(9)         // the level is passed on unchanged
  for (const n of [3, 2, 3, 1]) converter2.counted(n)                     // phase currents
  converter1.counted(0); converter1.counted(15); converter1.counted(15)
  for (let k = 0; k < 16; k++) converter2.counted(0)                      // the list that converter 2 runs through and the program does not read
  for (const n of [8, 10, 11, 13, 16, 17]) converter1.counted(n)                // 10 is the charger's current; the others stay at fixed levels
  const s = c.sample(0)
  assert.equal(s.counts.phaseSamples, 4); assert.equal(s.counts.batterySamples, 2); assert.equal(s.counts.lightSamples, 2); assert.equal(s.counts.fixedSamples, 5); assert.equal(s.counts.chargeSamples, 1); assert.equal(s.counts.spareSamples, 16)
})

test('Hall changes, flash writes, the watchdog, interrupts and instructions', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  m.board.hall(1, 0, 1); m.board.hall(1, 0, 0)
  m.parts.flash.program(0x0803B000, 2, 0x1234)                          // refused, as flash is locked, but the program asked
  m.parts.watchdog.set(0, 0xAAAA); m.parts.watchdog.set(0, 0xAAAA); m.parts.watchdog.set(0, 0xAAAA)
  // the machine counts handlers by the processor's numbering: the chip's interrupt 25 (timer 1's update) is number 16 + 25.
  // 14 and 15 are the processor's own task switch and tick, which belong to no part of the chip
  const { taken } = m.board.machine
  taken[16 + 25] += 7; taken[16 + 18] += 5; taken[16 + 50] += 2; taken[16 + 12] += 1; taken[16 + 59] += 3; taken[14] += 100; taken[15] += 100
  const s = c.sample(0)
  assert.equal(s.counts.hallEdges, 2); assert.equal(s.counts.flashWrites, 1); assert.equal(s.counts.watchdogServed, 3)
  assert.equal(s.counts.timer1Interrupts, 7); assert.equal(s.counts.converterInterrupts, 5); assert.equal(s.counts.beatInterrupts, 2); assert.equal(s.counts.transferInterrupts, 4)
  assert.equal(m.parts.flash.refused, 1)
})

test('what the worker itself sees is noted by name; an unknown name is a mistake', () => {
  const c = new Counters()
  c.note('beeps'); c.note('leanChanges'); c.note('leanChanges')
  assert.equal(c.totals.beeps, 1); assert.equal(c.totals.leanChanges, 2)
  assert.throws(() => c.note('nothing'), RangeError)
})

test('levels are read from the board and the models at the moment of the sample', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  m.board.button(true); m.board.lifted(true); m.board.daylight(0.05)
  Object.assign(m.drive, { torque: 12, current: 3.5, volts: 80.5 }); m.wheel.velocity = 5; m.wheel.asked = 0.1; m.wheel.tip = -0.2
  const { levels } = c.sample(0)
  assert.equal(levels.button, 1); assert.equal(levels.lifted, 1); assert.equal(levels.light, 0.05)
  assert.equal(levels.torque, 12); assert.equal(levels.amps, 3.5); assert.equal(levels.volts, 80.5); assert.equal(levels.kmh, 18); assert.equal(levels.lean, 0.1); assert.equal(levels.tip, -0.2)
  assert.equal(levels.driven, 0); assert.equal(levels.powered, 0); assert.equal(levels.headlight, 0)
})

test('the motion sensor\'s readings and the suspension count as moved only when they changed between two samples', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  assert.equal(c.sample(0).counts.motionChanges, 0)
  m.board.sensor.accel = [0.1, 0, 0.99]
  assert.equal(c.sample(0.1).counts.motionChanges, 1); assert.equal(c.sample(0.2).counts.motionChanges, 1)
  m.suspension.used += 0.001
  assert.equal(c.sample(0.3).counts.suspensionMoves, 1); assert.equal(c.sample(0.4).counts.suspensionMoves, 1)
})

test('a new board after a power-off goes on counting where the old one stopped', () => {
  const first = made(), c = new Counters(); c.attach(first.board, first)
  first.parts.serial4.sent(1); first.board.machine.taken[16 + 25] += 10; first.parts.watchdog.set(0, 0xAAAA)
  const second = made(); c.attach(second.board, second)                 // what the old board did since the last sample is not lost
  second.parts.serial4.sent(1); second.board.machine.taken[16 + 25] += 5
  const s = c.sample(0)
  assert.equal(s.counts.serial4Out, 2); assert.equal(s.counts.timer1Interrupts, 15); assert.equal(s.counts.watchdogServed, 1)
})

// A board with the display's own chip beside it, as the worker makes it when a display file is chosen: here with an empty program
function twoChips() {
  const board = new Board(new Uint8Array(64)), rig = new Rig()
  rig.add(board.machine)
  const real = attach(rig, board, new Uint8Array(64))
  const packs = { 3: plug(board, 3, new Pack({})), 4: plug(board, 4, new Pack({})) }
  const drive = { torque: 0, current: 0, volts: 84 }, wheel = { velocity: 0, asked: 0 }, suspension = new Suspension(SPRUNG)
  return { board, real, display: real.heard, packs, drive, wheel, suspension, parts: board.machine.parts }
}

test('with the display\'s own chip: its instructions, handlers, strip rounds, pin changes to the screen and microphone readings are counted', () => {
  const m = twoChips(), c = new Counters(); c.attach(m.board, m)
  const chip = m.real.machine, before = chip.screen.rows()
  for (const name of COUNTS) assert.equal(c.sample(0).counts[name], 0, name)
  chip.core.steps += 640; chip.strips[0].frames += 2; chip.strips[3].frames += 1
  chip.taken[16 + 12] += 3; chip.taken[16 + 16] += 4; chip.taken[16 + 28] += 5; chip.taken[16 + 54] += 6; chip.taken[15] += 100
  chip.screen.pin('A', 15, 0); chip.screen.pin('A', 15, 1)                // the call is passed on to the LED drivers unchanged
  assert.deepEqual(chip.screen.rows(), before)
  chip.parts.converter.counted(chip.microphone); chip.parts.converter.counted(5); chip.parts.converter.counted(chip.microphone, 4)      // four put off and told at once
  chip.parts.flash.program(0x0803D000, 2, 0xAA55)
  const s = c.sample(0.1)
  assert.equal(s.counts.displaySteps, 640); assert.equal(s.counts.displayFlashWrites, 1); assert.equal(s.counts.stripRounds, 3); assert.equal(s.counts.screenEdges, 2); assert.equal(s.counts.micSamples, 5)
  assert.equal(s.counts.displayTransferInterrupts, 7); assert.equal(s.counts.displaySoundInterrupts, 5); assert.equal(s.counts.displayBeatInterrupts, 6)
  assert.equal(s.counts.steps, 0); assert.equal(s.counts.transferInterrupts, 0)       // the controller's own counts are not touched
  assert.equal(s.levels.supply, 0)
})

test('with the display\'s own chip: the bytes on the wire and the controller\'s messages are counted through the model that listens', () => {
  const m = twoChips(), c = new Counters(); c.attach(m.board, m)
  const { spi3 } = m.parts, pin = level => m.real.wire.select(level)
  // the wire tells the listening model of each change of the select line and of each byte; the line is moved by hand here
  spi3.exchange(0)
  pin(0); for (const byte of message([0x01])) spi3.exchange(byte); pin(1)
  const s = c.sample(0)
  assert.equal(s.counts.otherBytes, 1); assert.equal(s.counts.displayBytes, 21); assert.equal(s.counts.displayMessages, 1); assert.equal(s.last.display, '01')
  assert.equal(m.real.wire.bytes, 22)                                   // every byte still went down the wire to the display's chip
})

test('without the display\'s own chip its counts stay at nothing and its supply level is 0', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  const s = c.sample(0)
  for (const name of ['displaySteps', 'displayFlashWrites', 'screenEdges', 'stripRounds', 'micSamples', 'displayTransferInterrupts', 'displaySoundInterrupts', 'displayBeatInterrupts']) assert.equal(s.counts[name], 0, name)
  assert.equal(s.levels.supply, 0)
})

test('the charger: whether it is in, its current, and whether the program stops it with pin C1', () => {
  const m = made(), c = new Counters(), charger = { plugged: false }
  c.attach(m.board, { ...m, charger })
  assert.deepEqual((({ plugged, chargeAmps, chargeStopped }) => [plugged, chargeAmps, chargeStopped])(c.sample(0).levels), [0, 0, 0])
  charger.plugged = true; m.drive.charging = 4.5
  m.parts.pinsC.set(0, 0x10, 0xF0); m.parts.pinsC.set(0x10, 2, 2)       // pin C1 an output, and high
  assert.deepEqual((({ plugged, chargeAmps, chargeStopped }) => [plugged, chargeAmps, chargeStopped])(c.sample(0.1).levels), [1, 4.5, 1])
  const bare = made(), d = new Counters(); d.attach(bare.board, bare)   // a ride without a charger model
  assert.deepEqual((({ plugged, chargeAmps }) => [plugged, chargeAmps])(d.sample(0).levels), [0, 0])
})

// A live-status message with this voice number
const speaks = number => message([1, 0, 0, 0, 0, 0, 0, number, 0, 0, 0, 0, 0, 0, 0, 0])
test('voice messages with the emulated display: each message of the controller that carries a number is one, and its number is kept', () => {
  const m = made(), c = new Counters(); c.attach(m.board, m)
  const send = data => { m.display.select(0); for (const byte of data) m.parts.spi3.exchange(byte); m.display.select(1) }
  for (const number of [0, 23, 0, 11, 11, 0]) send(speaks(number))
  send(message([0x23])); assert.deepEqual(c.voice, { number: 11, count: 3 })
  const s = c.sample(0); assert.equal(s.counts.voiceMessages, 3); assert.equal(s.counts.voicePulses, 0, 'no pins, so no pulses'); assert.equal(s.levels.voiceNumber, 11)
})

test('voice messages with the display\'s own chip: only what its pins say counts, not the controller\'s message, so nothing counts twice', () => {
  const m = twoChips(), c = new Counters(); c.attach(m.board, m)
  m.display.select(0); for (const byte of speaks(6)) m.parts.spi3.exchange(byte); m.display.select(1)
  assert.equal(m.display.status.voice, 6); assert.deepEqual(c.voice, { number: 0, count: 0 }, 'the listening model heard it; the chip on the pins has not')
  let now = 0; const { voice } = m.real; voice.seconds = () => now
  voice.enable(1); for (let k = 0; k < 3; k++) { voice.data(1); now += 0.012; voice.data(0); now += 0.012 } voice.enable(0)
  assert.deepEqual(c.voice, { number: 6, count: 1 }); assert.equal(c.sample(0).counts.voicePulses, 8)
  // a power-on brings a new chip; the count goes on
  const next = twoChips(); c.attach(next.board, next); next.real.voice.played(8); assert.deepEqual(c.voice, { number: 8, count: 2 })
})

test('the two batteries: each one\'s volts, current, share of the charger\'s current and level are levels of its own', async () => {
  const { Supply, halves } = await import('../../engine/supply.js'), battery = new Supply(halves()), m = made(), c = new Counters()
  battery.charge = 0.5; m.drive.battery = battery; c.attach(m.board, m)
  battery.step(0.001, 10); let { levels } = c.sample(0)                  // 10 A drawn: alike, so half each
  assert.ok(Math.abs(levels.main3 - 5) < 1e-9 && Math.abs(levels.amps4 - 5) < 1e-9); assert.deepEqual([levels.fed3, levels.fitted3, levels.fitted4], [0, 1, 1]); assert.ok(Math.abs(levels.level3 - 0.5) < 1e-4)
  battery.fit(0, false); battery.step(0.001, -4, 4); levels = c.sample(1).levels             // one out, 4 A from a charger: all of it into the other, and none of that over the lead to the motor
  assert.deepEqual([levels.fitted3, levels.amps3, levels.fed3, levels.main3], [0, 0, 0, 0]); assert.ok(Math.abs(levels.fed4 - 4) < 1e-9 && Math.abs(levels.amps4 + 4) < 1e-9 && Math.abs(levels.main4) < 1e-9)
})
