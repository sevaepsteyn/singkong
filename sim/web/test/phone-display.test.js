// What KingSong's controller program (2.55) passes on to the display after the App settings panel's commands.
// Needs the controller files; takes about 15 s. Run: node --test sim/web/test/phone-display.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Display } from '../../engine/display.js'
import { Phone } from '../phone.js'
import { setting } from '../settings.js'
import { skip, wheel } from './phone-wheel.js'

test('the program tells the display the colours, the styles, miles and side lights off', { skip, timeout: 120_000 }, () => {
  const display = new Display(), lights = {}; let last = null
  Object.defineProperty(display, 'last', { get: () => last, set: d => { last = d; if (d?.[0] === 9) lights[d[2]] = d.slice(3) } })     // every message, not only the last
  const w = wheel(new Phone(), undefined, display)
  assert.deepEqual(lights[3].slice(0, 7), [0xFF, 0, 0, 0, 0, 0xFF, 0]); assert.equal(display.status.miles, false); assert.equal(display.status.lightsOff, false)
  const change = (id, v, wait) => { w.phone.send(setting(id).write(v, w.known)); w.run(wait) }
  change('colours', ['#102030', '#405060', '#708090', '#a0b0c0'], 2.5)
  assert.deepEqual(lights[3].slice(0, 7), [0x10, 0x20, 0x30, 0, 0x40, 0x50, 0x60]); assert.deepEqual(lights[4].slice(0, 7), [0x70, 0x80, 0x90, 0, 0xA0, 0xB0, 0xC0])
  for (const [id, v] of [['idleStyle', 5], ['rideStyle', 7], ['miles', 1], ['ring', 1]]) change(id, v, 0.1)
  w.run(1)
  assert.equal(lights[0][2], 5); assert.equal(lights[0][5], 7)      // effect 3, idle, and effect 6, riding
  assert.equal(display.status.miles, true); assert.equal(display.status.lightsOff, true)
})
