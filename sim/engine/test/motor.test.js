// Tests for the motor and battery models, against formulas: Ohm's law, the time constant of a coil, torque and voltage of a
// permanent-magnet motor, and the balance of power. No firmware is needed.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Motor, Battery, S16, PHASE_AMPS } from '../motor.js'

const near = (actual, expected, part = 1e-3, what = '') => assert.ok(Math.abs(actual - expected) <= Math.abs(expected) * part + 1e-9, `${what} ${actual} is not ${expected}`)
const R = 0.2, L = 0.0004, FLUX = 0.02, PAIRS = 30, DT = 1 / 16000
const motor = () => new Motor({ resistance: R, inductance: L, flux: FLUX, pairs: PAIRS })
// Phase voltages for a voltage of this size pointing at this electrical angle
const towards = (volts, angle) => [0, 1, 2].map(k => volts * Math.cos(angle - k * 2 * Math.PI / 3))

test('a motor held still is a coil and a resistor: the current rises to volts over ohms, 63.2% of the way in L/R seconds', () => {
  const m = motor(), steps = Math.round(L / R / DT * 8)
  let atTau = 0
  for (let k = 1; k <= steps * 12; k++) { m.step(DT / 8, towards(10, 0.7), 0); if (k === steps) atTau = Math.hypot(...m.vector()) }
  near(atTau, 10 / R * (1 - Math.exp(-1)), 2e-3)
  near(Math.hypot(...m.vector()), 10 / R, 1e-3)
  near(Math.atan2(m.vector()[1], m.vector()[0]), 0.7)
  near(m.currents().reduce((a, b) => a + b, 0) + 1, 1)          // the three phase currents add up to nothing
})

test('torque is 1.5 x pole pairs x flux x the current a quarter turn ahead of the magnets, and none from current along them', () => {
  const m = motor()
  m.angle = 1.1
  for (let k = 0; k < 2000; k++) m.step(DT, towards(4, 1.1 + Math.PI / 2), 0)
  near(m.torque(), 1.5 * PAIRS * FLUX * 4 / R)
  const along = motor(); along.angle = 1.1
  for (let k = 0; k < 2000; k++) along.step(DT, towards(4, 1.1), 0)
  assert.ok(Math.abs(along.torque()) < 1e-6)
})

test('turned with its wires open, each phase shows a voltage of flux x electrical speed, a quarter turn ahead of the magnets', () => {
  const m = motor(), speed = 20                               // radians a second at the wheel
  m.angle = 0.3
  const [a, b, c] = m.generated(speed)
  near(Math.hypot(a, (b - c) / Math.sqrt(3)), FLUX * PAIRS * speed)
  near(Math.atan2((b - c) / Math.sqrt(3), a), 0.3 + Math.PI / 2)
})

test('turning steadily, the power put in is the heat in the windings plus the power at the shaft', () => {
  const m = motor(), speed = 30
  let electrical = 0, heat = 0, shaft = 0, n = 0
  for (let k = 0; k < 96000; k++) {
    const volts = towards(25, m.angle + Math.PI / 2)            // always a quarter turn ahead: what the controller does
    m.step(DT / 64, volts, speed)
    if (k > 64000) { const i = m.currents(); electrical += volts.reduce((a, v, j) => a + v * i[j], 0); heat += R * i.reduce((a, x) => a + x * x, 0); shaft += m.torque() * speed; n++ }
  }
  near(electrical / n, (heat + shaft) / n, 2e-3)
  // steady state: what is left of the voltage after the generated one, over the resistance and what the coil adds at this speed
  const coil = PAIRS * speed * L, current = (25 - FLUX * PAIRS * speed) / (R + coil * coil / R)
  near(m.torque(), 1.5 * PAIRS * FLUX * current, 2e-3)
})

test('the angle advances by pole pairs x the wheel speed, and the Hall sensors step through 4, 5, 1, 3, 2, 6 once per electrical turn', () => {
  const m = motor(), seen = []
  for (let k = 0; k < 16000 / 2; k++) {                          // half a second at 2 turns of the wheel a second: 30 electrical turns
    m.step(DT, [0, 0, 0], 4 * Math.PI)
    const state = m.hall().reduce((a, bit, n) => a | bit << n, 0)
    if (state !== seen.at(-1)) seen.push(state)
  }
  near(m.turns, 30, 1e-6)
  assert.equal(seen.join('').slice(0, 13), '6451326451326')
  assert.equal(seen.length, 30 * 6 + 1)
})

test('the Hall sensors change where KingSong\'s program expects: its angle is a quarter turn behind the magnets', () => {
  // the program's own table gives each state the middle of its 60 degrees: 4 at -30, 5 at 30, 1 at 90, 3 at 150, 2 at 210, 6 at 270
  const middle = { 4: -30, 5: 30, 1: 90, 3: 150, 2: 210, 6: 270 }
  const m = motor()
  for (const [state, degrees] of Object.entries(middle)) for (const off of [-29, 0, 29]) {
    m.angle = (degrees + off + 90) * Math.PI / 180
    assert.equal(m.hall().reduce((a, bit, n) => a | bit << n, 0), Number(state), `${degrees + off} degrees`)
  }
})

test('backwards, the Hall sensors step the other way', () => {
  const m = motor(), seen = []
  for (let k = 0; k < 4000; k++) { m.step(DT, [0, 0, 0], -4 * Math.PI); const s = m.hall().reduce((a, bit, n) => a | bit << n, 0); if (s !== seen.at(-1)) seen.push(s) }
  assert.equal(seen.join('').slice(0, 7), '6231546')
})

test('with the bridge switched off the current is gone and there is no torque', () => {
  const m = motor()
  for (let k = 0; k < 200; k++) m.step(DT, towards(10, 0), 0)
  m.step(DT, null, 0)
  assert.ok(m.currents().every(i => i === 0) && m.torque() === 0)
})

test('a battery is a voltage that falls with the charge taken out and with the current drawn', () => {
  const b = new Battery({ cells: 20, full: 4.2, empty: 3.0, ampHours: 10, resistance: 0.1 })
  assert.equal(b.volts(0), 84)
  near(b.volts(50), 84 - 5)
  b.step(360, 50)                                              // 50 A for 6 minutes: 5 Ah, half the charge
  near(b.charge, 0.5); near(b.volts(0), 72); near(b.volts(-10), 73)
  b.step(3600, 50); assert.equal(b.charge, 0)                  // it cannot go below empty
})

test('the S16 Pro\'s motor values are the ones KingSong\'s program itself works with', () => {
  // from the program's settings (docs/controller/reference.md): a drive of 2 x 81 / volts for each unit of Hall speed, and of
  // 1.12 x 81 / volts for each unit of phase current; full drive is 32768 and gives a phase the battery voltage over the
  // square root of 3. The unit of phase current is the one that makes the program's own estimate of the battery current,
  // drive x phase current / 10,800 in units of 0.01 A, agree with the power going into the motor: about 0.035 A
  const unit = 0.01 / 10800 / (1.5 / Math.sqrt(3) / 32768)
  near(unit, 0.035, 1e-2); near(PHASE_AMPS, unit, 1e-9)
  const voltPerDrive = 81 / 32768 / Math.sqrt(3), radiansPerHallUnit = 72e6 / 401 / 100 / 65520 * 2 * Math.PI
  near(S16.motor.resistance, 1.12 * voltPerDrive / unit, 1e-6); near(S16.motor.resistance, 0.0456, 1e-2)
  near(S16.motor.flux, 2 * voltPerDrive / radiansPerHallUnit, 1e-6)
  assert.equal(S16.motor.pairs, 30)
  near(S16.radius * 2 * Math.PI, 1.439, 1e-3)                 // metres the wheel rolls in one turn, from the program's speed formula
})
