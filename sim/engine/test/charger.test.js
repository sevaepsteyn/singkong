// The charger model and its place between the board and the battery model. Values worked out by hand. No firmware needed.
// Run: node --test sim/engine/test/charger.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Charger, CHARGERS, timeLeft } from '../charger.js'
import { Battery, S16 } from '../motor.js'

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

test('a charger with nothing said of it is the stock one: 5 A at 84 V, the full voltage of 20 cells at 4.2 V', () => {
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

test('the chargers to choose from: two stock ones give 10 A together, only the made-up strong one is above the 12 A of KingSong\'s program', () => {
  const together = Object.fromEntries(CHARGERS.map(kind => { const c = new Charger(); c.become(kind); c.plugged = true; return [kind.id, c.current(72, 0.12, true)] }))
  assert.deepEqual(together, { stock: 5, dual: 10, fast: 10, strong: 15 })
  assert.deepEqual(CHARGERS.filter(k => k.amps * k.count > 12).map(k => k.id), ['strong'])
  assert.deepEqual(CHARGERS.filter(k => !k.source).map(k => k.id), ['strong'])
  assert.ok(CHARGERS.every(k => k.volts === 84))
})

test('two stock chargers near full: together they give no more than the difference drives through', () => {
  const both = new Charger(); both.become(CHARGERS.find(k => k.id === 'dual')); both.plugged = true
  near(both.current(82.8, 0.12, true), 10)                   // 1.2 V over 0.12 ohm is exactly the 10 A
  near(both.current(83.7, 0.12, true), 2.5)                  // the same as one charger gives there
})

test('the time to full: by hand at the full current, and against the models stepped second by second to the end', () => {
  const battery = new Battery(S16.battery), charger = new Charger()
  battery.charge = 0.5; near(timeLeft(charger, battery, 0.75), 3600)          // 0.25 of 20 Ah at 5 A: an hour
  battery.charge = 0.9995; assert.equal(timeLeft(charger, battery), 0)
  charger.plugged = true
  for (const kind of CHARGERS) for (const from of [0, 0.5, 0.98]) {
    charger.become(kind); battery.charge = from
    const told = timeLeft(charger, battery)
    let seconds = 0
    while (battery.charge < 0.999) { battery.step(1, -charger.current(battery.volts(0), battery.resistance, true)); seconds++ }
    assert.ok(Math.abs(seconds - told) < 5, `${kind.id} from ${from}: ${told} s, stepped ${seconds} s`)
  }
  // from empty the stock charger takes 4.2 h, inside the 4 to 5 h that KingSong Europe gives
  battery.charge = 0; charger.become(CHARGERS[0]); const hours = timeLeft(charger, battery) / 3600
  assert.ok(hours > 4 && hours < 5, `${hours} h`)
  charger.volts = 83; assert.equal(timeLeft(charger, battery), null)          // it never gets there
})
