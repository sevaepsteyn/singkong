// Stage 4 with a display on its bus: KingSong's controller programs must take the simulator's display for a real one,
// and what they tell it must fit the wheel's state. Needs the decrypted controller files.
// Run: node --test sim/engine/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, each } from './versions.js'

const JOBS = new URL('./jobs.js', import.meta.url)
let runs
const run = () => runs ??= each(JOBS, 'shown')
const text = r => JSON.stringify(r)

test('with a display answering, every version stands ready with no warning and sends it about five sound messages a second', { skip }, async () => {
  for (const r of await run()) {
    assert.deepEqual([r.version, r.motionstep, r.warnings], [r.version, 4, 0])
    assert.ok(r.messages >= 22 && r.messages <= 30, `${r.version}: ${r.messages} messages in ${r.time} s`)
  }
})

test('the live-status message shows the riding screen, no speed, no error, and the battery voltage the board was given, 79 V', { skip }, async () => {
  for (const r of await run()) {
    assert.ok(r.kinds.includes(1), `${r.version}: ${text(r)}`)
    assert.deepEqual([r.version, r.status.screen, r.status.kmh, r.status.error], [r.version, 3, 0, 0])
    assert.ok(r.status.volts >= 77 && r.status.volts <= 79, `${r.version}: ${r.status.volts} V`)
  }
})

test('the light-settings message is sent at start from 2.39 on, and not by 2.37 and 2.38', { skip }, async () => {
  for (const r of await run()) assert.equal(r.kinds.includes(9), r.version >= 239, `${r.version}: ${text(r.kinds)}`)
})

test('the display\'s answer ends up in the program\'s memory, byte for byte; in 2.55 at 20007769, where its code reads it', { skip }, async () => {
  for (const r of await run()) {
    assert.ok(r.found !== null, `${r.version}: the answer was not found`)
    if (r.version === 255) assert.equal(r.found, 0x20007769)
  }
})

test('on a ride with packs and display connected, every version keeps riding, and the display is told the model\'s speed and voltage', { skip }, async () => {
  for (const r of await each(JOBS, 'equipped')) {
    assert.deepEqual([r.version, r.motionstep, r.warnings, r.fallen], [r.version, 4, 0, false])
    assert.ok(r.kmh > 3 && r.shown.kmh <= r.kmh && r.kmh - r.shown.kmh < 1.6, `${r.version}: ${r.kmh} km/h, shown ${r.shown.kmh}`)
    assert.ok(Math.abs(r.shown.volts - r.volts) <= 1, `${r.version}: ${r.volts} V, shown ${r.shown.volts}`)
    assert.ok(r.asked.every(n => n >= 2), `${r.version}: ${text(r.asked)}`)
  }
})
