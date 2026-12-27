// KingSong's display programs on a machine of their own (displaychip.js), with the chip's parts modelled and the LED
// drivers and strips of leds.js on its pins.
// The expected settings are those the Python boot probe logged (sim/tests/test_display_probe.py; explained in
// docs/display/reference.md, "Chip wiring"). The rates are worked out from those settings. The pictures and colours are
// those of the recording that Unicorn made of the same program and story (display-boot.json, from sim/display_boot.py).
// Needs the display files. Run: node --test sim/engine/test/displaychip.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { each, runs } from './versions.js'
import { files, chosen, skip, image, send, status } from './display-jobs.js'
import { display, BASE, HZ } from '../displaychip.js'
import { Display, message } from '../display.js'

const JOBS = new URL('./display-jobs.js', import.meta.url)
let starts
const all = () => starts ??= each(JOBS, 'started', null, chosen)

test('every display version runs for 5 s on the modelled chip: nothing unknown is touched, nothing is refused', { skip }, async () => {
  for (const b of await all()) {
    // A register that no part owns would have ended the run with an error: there is no stand-in outside the three plain blocks
    assert.deepEqual([b.version, b.stopped, b.seconds, b.plain, b.answered, b.refused, b.underruns], [b.version, null, 5, [], [], 0, 0])
  }
  assert.deepEqual((await all()).map(b => b.version), [104, 105, 106, 107, 108, 108, 109, 110, 111, 112, 113].filter(v => runs(v, chosen)))
})

test('every version sets the chip up as the boot probe found', { skip }, async () => {
  for (const b of await all()) {
    assert.deepEqual([b.version, b.hz, b.tick, b.handlers, b.remap], [b.version, 64_000_000, 639_999, BASE, 0x02000000])
    assert.deepEqual([b.version, b.on], [b.version, [12, 14, 16, 28, 54]])
    assert.deepEqual([b.version, b.timer1, b.timer3], [b.version, [88, 0, 0x200, 0x20E, 0x6868, 0x6868, 0x3333], [88, 0, 0x200, 0x68, 0x303]])
    assert.deepEqual([b.version, b.timer2, b.timer6, b.spi], [b.version, [3200, 1], [16000, 1], [0x43, 3]])
    assert.deepEqual([b.version, b.portB], [b.version, [0x3333333B, 0xBBBB3344]])
    // The transfer channels: control and the register each serves; channel 1 moves one value, round and round
    assert.deepEqual([b.version, b.transfers.map(c => [c[0], c[2]])], [b.version, [[0x25A1, 0x4001244C], [0x1B3, 0x40012C4C], [0x83, 0x4000380C], [0x91, 0x4000380C], [0x1B3, 0x4000043C]]])
    assert.equal(b.transfers[0][1], 1)
  }
  const newest = (await all()).at(-1)
  assert.deepEqual(newest.portA, [0x33330333, 0x3884BBB3])
})

test('every version switches the supply on within 0.15 s and keeps its beats: tick, timers 6 and 2, a round to the strips', { skip }, async () => {
  for (const b of await all()) {
    assert.ok(b.supply > 0.1 && b.supply <= 0.15, `${b.version}: supply on at ${b.supply} s`)
    // In 2.5 s of 64 MHz: the tick every 640,000 cycles, timer 6 every 2 x 16,001, timer 2 every 2 x 3,201, and a round of
    // 2,121 periods of 89 counts to each strip timer. One more or less, for where the 2.5 s begin
    const expected = { 15: 250, 70: 2.5 * HZ / 32_002, 44: 2.5 * HZ / 6_402, 28: 2.5 * HZ / (89 * 2121), 32: 2.5 * HZ / (89 * 2121) }
    for (const [number, count] of Object.entries(expected)) assert.ok(Math.abs(b.taken[number] - count) <= 1, `${b.version}: interrupt ${number} came ${b.taken[number]} times, not ${count.toFixed(1)}`)
    assert.deepEqual([b.version, Object.keys(b.taken).map(Number).filter(n => n > 15)], [b.version, [28, 32, 44, 70]])
    assert.ok(b.frames.every(n => n > 1500) && b.extra.every(n => n === 0), `${b.version}: strips took ${b.frames} frames, ${b.extra} bits too many`)
  }
})

test('the microphone is converter input 3: its level is what the converter measures, 42,328 times a second, and what lands in the program\'s memory', { skip }, async () => {
  for (const b of await each(JOBS, 'sound', null, [files[0], files.at(-1)])) {
    assert.equal(b.stopped, null)
    assert.deepEqual([b.microphone, b.data], [3, 4095 << 4])     // the program asks for results aligned left: the full level is FFF0
    // The converter's clock is a sixth of 64 MHz; a reading takes 239.5 + 12.5 of its periods: 1,512 cycles. In a quarter second:
    assert.ok(Math.abs(b.results - HZ / 4 / 1512) <= 1, `${b.version}: ${b.results} readings`)
    assert.ok(b.address >= 0x20000000 && b.address < 0x20010000, `${b.version}: readings go to ${b.address.toString(16)}`)
    assert.equal(b.reading, 4095 << 4, `${b.version}`)           // one word, written over by each reading
    assert.equal(b.early, false, `${b.version}: the supply counts as on only when the program drives the pin`)
  }
})

test('with nothing on its wire the screen stays dark from 1.06 on; 1.04 and 1.05 light it', { skip }, async () => {
  assert.deepEqual((await all()).filter(b => b.lit).map(b => b.version), [104, 105].filter(v => runs(v, chosen)))
})

// ---- 1.13 told the story of tools/boot_display.py: the pictures and colours must be the recording's -------------------

const recording = JSON.parse(readFileSync(new URL('./display-boot.json', import.meta.url)))
let run
const told = () => run ??= each(JOBS, 'told', 16, [files.at(-1)]).then(r => r[0])

test('1.13 on the JavaScript machine switches its supply and lights its first dot when it did in Unicorn', { skip }, async () => {
  const r = await told()
  assert.equal(r.stopped, null)
  assert.equal(r.power.length, 2)
  r.power.forEach(([time, on], k) => { assert.equal(on, recording.power[k][1]); assert.ok(Math.abs(time - recording.power[k][0]) <= 0.02, `supply ${on ? 'on' : 'off'} at ${time}, recorded ${recording.power[k][0]}`) })
  assert.ok(Math.abs(r.first - recording.first_light) <= 0.02, `first light at ${r.first}, recorded ${recording.first_light}`)
})

test('at each recorded moment the LED drivers show the recorded picture: "KS 16", the battery level, 25 km/h, the alarm, "16"', { skip }, async () => {
  const r = await told()
  for (const m of recording.moments) {
    const pass = r.passes[Math.round(m.time * 100) - 1]
    assert.deepEqual(pass.rows, m.rows, `rows at ${m.time} s`)
    assert.deepEqual([pass.lit, pass.brightness], [m.lit, m.brightness], `drivers at ${m.time} s`)
    assert.ok(m.rows.some(row => row), `the recording is dark at ${m.time} s`)
  }
})

test('the strips show the recorded colours within 0.1 s of each recorded moment', { skip }, async () => {
  const r = await told()
  // The colours fade from step to step, and the interrupts do not fall where they did in Unicorn: so not in the same pass
  for (const m of recording.moments) {
    const first = Math.round(m.time * 100) - 1, near = r.passes.slice(first - 10, first + 11)
    assert.ok(near.some(pass => pass.strips.every((strip, k) => strip === m.strips[k])), `strips near ${m.time} s: ${near[10].strips.map(s => s.slice(0, 12))} against ${m.strips.map(s => s.slice(0, 12))}`)
  }
  assert.ok(recording.moments.some(m => m.strips.some(strip => /[^0]/.test(strip))))
  assert.deepEqual(r.extra, [0, 0, 0, 0])
})

test('the pins\' picture is the program\'s own copy of the screen in 99 of 100 passes', { skip }, async () => {
  const r = await told()
  // A pass ends at a fixed time here, not when the program is idle as in Unicorn: now and then it ends in the middle of a redraw
  assert.ok(r.differ <= r.passes.length / 100, `${r.differ} of ${r.passes.length} passes differ`)
})

test('the reply to a live-status message is the one our display model sends', { skip }, async () => {
  const r = await told(), model = new Display({}), data = status({ screen: 3, battery: [86, 84], options: 0 })
  model.select(0); for (const byte of message(data)) model.exchange(byte); model.select(1)
  model.select(0); const answer = message(data).map(byte => model.exchange(byte)); model.select(1)
  assert.equal(r.replies.at(-1), answer.map(b => b.toString(16).padStart(2, '0')).join(''))
  assert.equal(r.underruns, 0)
  assert.ok(r.sent > 750)
})

test('a message with a wrong sum changes nothing on the screen; the same message with the right sum does', { skip }, () => {
  const machine = display(image(files.at(-1))), { spi2, pinsB } = machine.parts
  const standing = status({ screen: 3, battery: [86, 84], options: 0 }), riding = status({ screen: 3, speed: 45, battery: [86, 84], options: 0 })
  // Let 20 ms pass `times` times, with a message after each: sound, or with one bit of its sum turned over
  const tell = (data, times, sound = true) => {
    for (let k = 0; k < times; k++) {
      machine.run(HZ / 50)
      if (!data) continue
      const bytes = message(data)
      if (!sound) bytes[17] ^= 1
      pinsB.drive(12, 0); spi2.selected = true; for (const byte of bytes) spi2.clocked(byte); spi2.selected = false; pinsB.drive(12, 1)
    }
    return machine.screen.rows()
  }
  tell(null, 15)
  const before = tell(standing, 200)                         // 4 s: the start-up pictures are over, the battery level is shown
  assert.ok(before.some(row => row))
  assert.deepEqual(tell(standing, 25), before)
  assert.deepEqual(tell(riding, 25, false), before)
  assert.notDeepEqual(tell(riding, 25), before)
})
