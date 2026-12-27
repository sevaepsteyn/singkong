// Two faults of time, found by reading the engine and shown here on KingSong's programs and on a small one of our own:
//   - the motion sensor made up each byte of a message anew, so a value could have its high byte from one moment and its
//     low byte from the next. A real one of the MPU-6000 kind copies all its readings at once while nobody talks to it
//     (register map, revision 4.0, "Accelerometer Measurements": [68] in docs/sources.md);
//   - the controller's flash counted the time of a write from the last clock event, not from the instruction that writes.
// The rides need the decrypted controller files. Run: node --test sim/engine/test/latch.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, skip } from './versions.js'
import { prepared } from './jobs.js'
import { controller, BASE } from '../controller.js'
import { Board } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { Wheel, RIDDEN } from '../wheel.js'
import { Thumb } from './thumb.js'

// Ride for some seconds, leaning forward and back, and look at every message that carries readings: how many there were,
// in how many the readings are not those of one single moment, and how many of the 16-bit values never existed at all
function listen(file, seconds) {
  const board = new Board(prepared(file).flash), wheel = new Wheel(RIDDEN)
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  const { sensor } = board, select = sensor.select.bind(sensor), exchange = sensor.exchange.bind(sensor)
  const out = { messages: 0, mixed: 0, torn: 0 }
  // The six values of the present moment, as the program reads them at 2 g and 500 degrees a second
  const values = () => [...sensor.accel.map(a => a * 16384), ...sensor.gyro.map(g => g * 65.5)].map(x => Math.max(-32768, Math.min(32767, Math.round(x))))
  let bytes = [], moments = []
  sensor.select = level => {
    if (level === 1 && bytes.length === 15) {
      const got = [0, 1, 2, 3, 4, 5].map(k => (bytes[3 + 2 * k] << 8 | bytes[4 + 2 * k]) << 16 >> 16)      // after the register and the temperature
      out.messages++
      if (!moments.some(m => m.every((v, k) => v === got[k]))) out.mixed++
      out.torn += got.filter((v, k) => !moments.some(m => m[k] === v)).length
    }
    bytes = []; moments = level === 0 ? [values()] : []
    select(level)
  }
  sensor.exchange = byte => { moments.push(values()); const back = exchange(byte); bytes.push(back); return back }
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  Object.assign(out, { messages: 0, mixed: 0, torn: 0 })
  for (let i = 0; i < seconds * 50; i++) { wheel.lean = (Math.floor(i / 100) % 2 ? -3 : 3) * Math.PI / 180; board.run(0.02) }
  return { ...out, fallen: wheel.fallen }
}

for (const wanted of [255, 237]) {
  test(`${wanted}: in a ride of 12 s every message of the motion sensor holds the readings of one moment`, { skip }, () => {
    const r = listen(files.find(f => f.includes(`_v${wanted}`)), 12)
    assert.ok(r.messages > 5000, `${r.messages} messages`); assert.equal(r.fallen, false)
    assert.deepEqual([r.mixed, r.torn], [0, 0], `of ${r.messages} messages, ${r.mixed} mix two moments, and ${r.torn} values never existed`)
  })
}

// The program below unlocks flash, switches "program" on, counts down from 200 without using a register, and then writes
// a half-word into flash. By hand: the write must be busy for 55 millionths of a second, 3,960 cycles, from the instruction that writes
test('the controller: a write to flash takes its time from the instruction that writes, not from the last clock event', () => {
  const FLASH = 0x40022000, PLACE = 0x08030000, program = new Thumb()
  program.set(0, FLASH).set(1, 0x45670123).str(1, 0, 4).set(1, 0xCDEF89AB).str(1, 0, 4).movs(1, 1).str(1, 0, 0x10)
  program.set(2, PLACE).movs(3, 0x5A).movs(4, 200).at('wait').adds(4, 255).lsls(4, 4, 24).lsrs(4, 4, 24).bne('wait')
  program.strh(3, 2, 0).at('end').b('end')
  const machine = controller(program.image(BASE)), { core, clock, parts: { flash } } = machine
  let wrote = -1, done = -1
  const guard = core.flashGuard, load = core.load.bind(core)
  core.flashGuard = (address, size, value) => { wrote = machine.start + (core.steps - 1) * machine.cycles; return guard(address, size, value) }
  core.load = (address, bytes) => { done = clock.now; load(address, bytes) }                       // the flash controller puts the half-word in its place
  machine.run(10_000)                                         // in one go: nothing brings the clock up to date between the last register and the write
  assert.equal(flash.refused, 0)
  assert.equal(done - wrote, 3960)
  assert.equal(core.read16(PLACE), 0x5A)
})
