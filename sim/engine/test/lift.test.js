// The lift switch (pin A11) and the wheel's stand: what KingSong's programs 2.54 and 2.55 do when the switch is pressed at
// a standstill, tilted or rolling, at which tilt they stop by themselves, and when they start again. The expected values
// are read in the code (docs/controller/reference.md, "The lift switch and the stand"); all 20 versions were run once by
// hand and did the same. Needs the decrypted controller files. Run: node --test sim/engine/test/lift.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, skip, image, names, value, version } from './versions.js'
import { prepared } from './made.js'
import { Board, SERIAL } from '../board.js'
import { Motor, Battery, S16 } from '../motor.js'
import { Drive } from '../drive.js'
import { STAND } from '../wheel.js'

const NEWEST = files.filter(file => version(file) >= 254)
const near = (a, b, by, what) => assert.ok(a !== null && Math.abs(a - b) <= by, `${what}: ${a}, expected ${b}`)

// A wheel wholly in a hand: its speed [km/h], its tilts [degrees] and how fast it is pitched [degrees a second] are the hand's doing
class Hand {
  kmh = 0; pitch = 0; roll = 0; rate = 0
  get speed() { return this.kmh / 3.6 / S16.radius }
  step(dt) { this.pitch += this.rate * dt }
  sensor() { const p = this.pitch * Math.PI / 180, r = this.roll * Math.PI / 180; return { accel: [Math.sin(p) * Math.cos(r), -Math.sin(r), Math.cos(p) * Math.cos(r)], gyro: [0, -this.rate, 0] } }
}

// The program switched on, upright, still and balancing, or tilted this far [degrees]. wait(seconds, met) gives the seconds until it holds, or null
function life(file, tilt = 0) {
  const board = new Board(prepared(file).flash), hand = new Hand(), { timer1, pinsB } = board.machine.parts, wheel = { board, hand, beeps: 0 }
  hand.pitch = tilt
  new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: hand })
  pinsB.watch(8, level => { if (level === 1) wheel.beeps++ })
  wheel.on = () => timer1.drives(1) && timer1.drives(2) && timer1.drives(3); wheel.off = () => !wheel.on()
  wheel.wait = (seconds, met) => { for (let i = 1; i <= Math.round(seconds * 100); i++) { board.run(0.01); if (met?.()) return i / 100 } return null }
  board.button(true); wheel.wait(1.5); board.button(false); wheel.wait(3); if (!tilt) assert.equal(wheel.on(), true); wheel.beeps = 0
  return wheel
}

for (const file of NEWEST) {
  const name = `${version(file) / 100}`
  test(`${name}: at a standstill the switch stops the motor after 41 counts of 10 ms, with one beep, and lets it start again as late, with two`, { skip }, () => {
    const wheel = life(file), { board, wait, on, off } = wheel
    board.lifted(true); wait(0.3); board.lifted(false); assert.equal(wait(0.5, off), null, 'a press of 0.3 s does nothing')
    wheel.beeps = 0; board.lifted(true); near(wait(2, off), 0.41, 0.03, 'off'); wait(3); assert.deepEqual([on(), wheel.beeps], [false, 1])
    board.lifted(false); near(wait(3, on), 0.41, 0.03, 'on again'); wait(1); assert.equal(wheel.beeps, 3)
    // let go at once: 200 counts must pass after the stop
    board.lifted(true); wait(2, off); board.lifted(false); near(wait(5, on), 2, 0.03, 'on again after a short stop')
  })

  test(`${name}: rolling at 5 km/h the press is refused until the switch has been let go; the tilt does not matter`, { skip }, () => {
    let wheel = life(file); wheel.hand.kmh = 5; wheel.wait(1.5)
    wheel.board.lifted(true); assert.equal(wheel.wait(1.5, wheel.off), null, 'refused')
    wheel.hand.kmh = 0; assert.equal(wheel.wait(2, wheel.off), null, 'still refused at a standstill')
    wheel.board.lifted(false); wheel.wait(1); wheel.board.lifted(true); near(wheel.wait(2, wheel.off), 0.41, 0.03, 'pressed again')
    wheel = life(file); wheel.hand.rate = -30; wheel.wait(1); wheel.hand.rate = 0
    wheel.board.lifted(true); near(wheel.wait(2, wheel.off), 0.41, 0.03, 'tilted 30 degrees back')
  })

  test(`${name}: by itself it keeps driving at 45 degrees back and stops at 48; it starts again within 10 degrees of level, also from the stand's 64`, { skip }, () => {
    const { hand, wait, on, off } = life(file)
    hand.rate = -45; wait(1); hand.rate = 0; assert.equal(wait(2, off), null, 'at 45 degrees')
    hand.rate = -10; wait(1, off); near(hand.pitch, -48, 0.6, 'stopped at'); hand.rate = 0; hand.pitch = -45; wait(3); assert.equal(on(), false)
    // on to the stand, as a wheel that nobody holds: it stays off there
    hand.rate = -20; wait(0.95); hand.rate = 0; near(hand.pitch, -64, 1e-6, 'on the stand'); assert.equal(wait(10, on), null, 'at 64 degrees')
    hand.rate = 20; wait(4, on); near(hand.pitch, -10, 0.6, 'started at')
  })

  test(`${name}: put on the stand with the switch held it stays off, with no beep but the 2 for letting go, and starts when raised; switched on there it waits`, { skip }, () => {
    const wheel = life(file), { board, hand, wait, on, off } = wheel
    board.lifted(true); wait(2, off); hand.rate = -64; wait(1); hand.rate = 0; near(hand.pitch, -64, 1e-6, 'on the stand'); wheel.beeps = 0
    assert.equal(wait(10, on), null, 'held'); board.lifted(false); assert.equal(wait(10, on), null, 'let go'); assert.ok(board.powered); assert.equal(wheel.beeps, 2)
    hand.rate = 45; wait(64 / 45); hand.rate = 0; assert.ok(on() || wait(1, on) !== null, 'raised as the page does it')
    const asleep = life(file, -64); assert.deepEqual([asleep.on(), asleep.board.powered], [false, true]); assert.equal(asleep.wait(5, asleep.on), null, 'switched on at 64 degrees')
    asleep.hand.rate = 45; asleep.wait(64 / 45); asleep.hand.rate = 0; assert.ok(asleep.on() || asleep.wait(3, asleep.on) !== null, 'raised after that')
  })

  // the calibration waits for readings of the sensor's own up and down above 2048 of 4096: half its weight, 60 degrees of tilt
  test(`${name}: a first power-on 45 degrees back takes that lean for level; on the stand, 64 degrees back, it waits, and calibrates once raised`, { skip }, () => {
    const at = (board, lean) => { board.sensor.accel = [Math.sin(lean), 0, Math.cos(lean)]; board.hall(1, 0, 1); return board }
    const press = board => { board.button(true); board.run(1.5); board.button(false); return board }, off = (board, most) => { while (board.powered && board.time < most) board.run(0.05); return board }
    const next = (board, lean) => { const later = press(at(new Board(board.flash()), lean)); later.run(0.5); later.serial(SERIAL); later.run(2.5); return later }
    const reads = board => value(board.machine, names(file), 'pintch') / 4096
    const tilted = next(off(press(at(new Board(image(file)), -Math.PI / 4)), 15), -Math.PI / 4)
    near(reads(tilted), 0, 0.5, 'its pitch'); assert.equal(tilted.machine.parts.timer1.drives(1), true, 'and balances there')
    const stand = press(at(new Board(image(file)), -STAND)); stand.run(12)
    assert.equal(value(stand.machine, names(file), 'motionstep'), 8, 'waits'); assert.equal(stand.powered, true)
    off(at(stand, 0), 25); assert.equal(stand.powered, false, 'calibrated once upright, and off')
    const level = next(stand, 0); near(reads(level), 0, 0.5, 'upright is level'); assert.equal(level.machine.parts.timer1.drives(1), true)
  })
}
