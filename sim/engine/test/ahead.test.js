// The display's strip timers work ahead of the clock so that a ride with KingSong's display program is fast enough
// (feed.js; docs/simulator.md, "The display on its own chip"). That must change nothing. Here each of the 11 display
// programs rides with controller 2.55 twice, with and without the working ahead, and everything is compared at six
// moments; and the two benchmark rides must end where they end without it. The smaller cases, with times
// worked out by hand and made-up programs, are in feed.test.js.
// Needs the decrypted controller files and the display files. Run: .venv/bin/python tools/verify.py ahead
import test from 'node:test'
import assert from 'node:assert/strict'
import { files as controllers, skip as noControllers, image, each } from './versions.js'
import { files as displays, chosen, skip as noDisplays, image as displayImage } from './display-jobs.js'
import { bench } from '../../bench.js'

const JOBS = new URL('./display-jobs.js', import.meta.url), skip = noControllers || noDisplays

test('every display program with controller 2.55: the same ride, to the last bit, with the strip timers working ahead and without', { skip }, async () => {
  const rides = await each(JOBS, 'aheadOrNot', null, chosen)
  for (const r of rides) {
    assert.equal(r.with.moments.length, 6)
    r.with.moments.forEach((moment, k) => assert.deepEqual(moment, r.without.moments[k], `display ${r.version}, moment ${k}`))
    assert.deepEqual(r.with.stopped, [null, null], String(r.version))
    // Nearly every period was worked out late: 719,000 a second on each timer once the strips run, for some 5 s
    assert.ok(r.with.late.every(n => n > 3_000_000) && r.without.late.every(n => n === 0), `${r.version}: ${r.with.late} periods worked out late`)
    assert.ok(r.with.frames.every(n => n > 1000), `${r.version}: ${r.with.frames} rounds of the strips`)
  }
})

test('every display program: the same dots, strips, supply pin and messages the fast way and the slow way, with a tone on the microphone and through switching off', { skip }, async () => {
  for (const { version, quick, slow } of await each(JOBS, 'seenBothWays', null, chosen)) {
    assert.ok(slow.wire.length > 100, `${version}: ${slow.wire.length} messages`)
    assert.deepEqual(slow.off, [true, true], `${version}: the wheel did not switch off`)
    const first = (a, b) => a.findIndex((x, i) => JSON.stringify(x) !== JSON.stringify(b[i]))
    for (const what of ['seen', 'wire']) {
      const k = first(quick[what], slow[what])
      assert.equal(k, -1, `${version}: ${what}, place ${k}: ${quick[what][k]} and ${slow[what][k]}`)
      assert.equal(quick[what].length, slow[what].length)
    }
    assert.deepEqual([quick.off, quick.stopped, slow.late], [[true, true], null, 0], String(version))
    assert.ok(quick.late > 1_000_000, `${version}: ${quick.late}`)
    // The tone did something, at least in the newest program: else this would prove little about the microphone
    if (version === 113) assert.notEqual(slow.sounding, slow.silent)
  }
})

test('the benchmark rides end where they ended before: controller 2.55 alone, and with display 1.13', { skip }, () => {
  const controller = image(controllers.at(-1)), end = r => [r.end.kmh.toFixed(6), r.end.metres.toFixed(6), r.end.pitch.toFixed(9)]
  // The numbers of docs/simulator.md ("Speed of a ride"). They were measured with an event for every period and every
  // conversion, and moved once: when the motion sensor and the flash clock were put right (latch.test.js), not for speed
  assert.deepEqual(end(bench(controller, 20)), ['3.885876', '35.944176', '-0.013271735'])
  const ahead = bench(controller, 20, undefined, displayImage(displays.at(-1)))
  assert.deepEqual(end(ahead), ['3.893531', '35.959417', '-0.013263277'])
  assert.deepEqual(ahead.display.frames, [8094, 8094, 8094, 8094])
})
