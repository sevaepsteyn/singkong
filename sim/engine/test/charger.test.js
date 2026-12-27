// The charger model and its place between the board and the battery model. Values worked out by hand. No firmware needed.
// Run: node --test sim/engine/test/charger.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Charger } from '../charger.js'
import { Battery } from '../motor.js'

const near = (a, b, by = 1e-9) => assert.ok(Math.abs(a - b) <= by, `${a} is not ${b}`)

test('a charger that is not plugged in, or not let through, gives nothing', () => {
  const charger = new Charger({ volts: 84, amps: 5 })
  assert.equal(charger.plugged, false)
  assert.equal(charger.current(72, 0.12, true), 0)
  charger.plugged = true
  assert.equal(charger.current(72, 0.12, false), 0)
  assert.equal(charger.current(72, 0.12, true), 5)
})

test('a low battery takes the charger\'s full current; near the charger\'s voltage it takes what the difference drives through its resistance', () => {
  const charger = new Charger({ volts: 84, amps: 5 }); charger.plugged = true
  near(charger.current(83.4, 0.12, true), 5)                 // 0.6 V over 0.12 ohm is exactly the 5 A
  near(charger.current(83.7, 0.12, true), 2.5)               // 0.3 V over 0.12 ohm
  assert.equal(charger.current(84, 0.12, true), 0)
  assert.equal(charger.current(85, 0.12, true), 0)           // a charger takes nothing back
})

test('the made-up charger of the page: 84 V, the full voltage of 20 cells at 4.2 V', () => {
  const charger = new Charger()
  assert.deepEqual([charger.volts, charger.amps], [84, 5])
})

test('with that current the battery\'s terminals stand at the charger\'s voltage, and its charge rises by amperes times time', () => {
  const battery = new Battery({ cells: 20, full: 4.2, empty: 3.0, ampHours: 20, resistance: 0.12 })
  battery.charge = 0.99                                      // open: 20 x (3.0 + 1.2 x 0.99) = 83.76 V
  const charger = new Charger({ volts: 84, amps: 5 }); charger.plugged = true
  const amps = charger.current(battery.volts(0), battery.resistance, true)
  near(amps, 2)                                              // 0.24 V over 0.12 ohm
  near(battery.volts(-amps), 84)
  battery.step(36, -amps)                                    // 2 A for 36 s: 0.02 Ah of 20 Ah
  near(battery.charge, 0.991)
})
