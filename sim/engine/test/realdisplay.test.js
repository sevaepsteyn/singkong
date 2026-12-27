// KingSong's display program on KingSong's controller's wire: two machines in a rig, each running its own program from
// power-on, joined by the SPI bus and its select line (rig.js, displaychip.js). Nothing is told to either by a script.
// Checked against: the pictures Unicorn recorded from the display program (display-boot.json), our display model
// listening on the same wire (display.js), the same display told the same messages without the wire, and the address
// where controller 2.55 reads the answer (docs/controller/reference.md).
// Needs the decrypted controller files and the display files. Run: node --test sim/engine/test/realdisplay.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { files as controllers, skip as noControllers, each } from './versions.js'
import { files as displays, chosen, skip as noDisplays } from './display-jobs.js'

const JOBS = new URL('./display-jobs.js', import.meta.url), skip = noControllers || noDisplays
const recording = JSON.parse(readFileSync(new URL('./display-boot.json', import.meta.url)))
const same = (a, b) => a.length === b.length && a.every((x, k) => x === b[k])

let newest
const pair = () => newest ??= each(JOBS, 'wired', { seconds: 8 }, [controllers.at(-1)]).then(r => r[0])

test('controller 2.55 and display 1.13 start together: the controller stands ready with no warning, the display keeps its supply on', { skip }, async () => {
  const r = await pair()
  assert.deepEqual([r.controller, r.display, r.stopped], [255, 113, [null, null]])
  assert.deepEqual([r.motionstep, r.warnings, r.powered], [4, 0, true])
  assert.equal(r.power.length, 1)
  assert.ok(r.power[0][1] && Math.abs(r.power[0][0] - recording.power[0][0]) <= 0.02, `supply: ${r.power}`)
})

test('the wire: 21 bytes every 20 ms, a message in every tenth transfer, the two ends set alike, no byte without an answer ready', { skip }, async () => {
  const r = await pair()
  assert.deepEqual(r.gaps, [20, 20])
  assert.ok(r.transfers >= 375 && r.transfers <= 385, `${r.transfers} transfers in 8 s`)
  assert.ok(r.sound >= 37 && r.sound <= 39, `${r.sound} messages`)
  assert.deepEqual(r.kinds, [1, 9])
  assert.deepEqual([r.skewed, r.underruns], [0, 0])
  assert.equal(r.bytes - r.unheard, r.transfers * 21)
})

test('the real display sends the bytes our model sends, but one transfer later: 40 ms after the message, not 20', { skip }, async () => {
  const r = await pair()
  assert.ok(r.answered >= 35)
  assert.equal(r.lags['1:2'] + r.lags['9:2'], r.answered)
  assert.deepEqual(Object.keys(r.lags).sort(), ['1:2', '9:2'])
  assert.deepEqual(r.answers, ['00a555010000000000000700000800', '00a555090000000000000700001000'])
})

test('between answers the real display sends zeros, with the last answer\'s sum left in place', { skip }, async () => {
  const r = await pair()
  // The sum of a live-status answer is 8, of a light-settings answer 0x10: bytes 13 and 14 of the 21
  assert.deepEqual(r.idle.sort(), ['000000000000000000000000000800000000000000', '000000000000000000000000001000000000000000'])
})

test('the display\'s answer ends up in the controller\'s memory at 20007769, where 2.55 reads it', { skip }, async () => {
  assert.equal((await pair()).found, 0x20007769)
})

test('the screen shows the recorded pictures of the start: "KS" being drawn, then "KS 16"; then the battery level', { skip }, async () => {
  const r = await pair(), seen = moment => r.passes.findIndex(pass => same(pass.rows, recording.moments[moment].rows))
  const drawing = seen(0), whole = seen(1)
  assert.ok(drawing > 150 && whole > drawing, `"KS" at pass ${drawing}, "KS 16" at pass ${whole}`)
  // The orange of the start, as recorded: green 33, red CC, blue 00. The recording has it on all 80 LEDs of each strip: its
  // made-up story sends no light-settings message, so the display keeps style 1 of the start-up effect, which fades all 80
  // in (08009354 in display 1.13). Controller 2.55 sends its saved styles first, and a new chip's are 2 for the start-up
  // effect (set in 080188d8, sent by 0801648c): a wipe that lights LEDs 0 to 16 of strip 2 and 0 to 64 of strip 4, then
  // 0 to 28 of strips 1 and 3, and no others (080093f0, read in the code). By "KS 16" it is over
  const styles = r.messages.map(([, bytes]) => bytes).find(bytes => bytes.startsWith('a555090000'))
  assert.equal(styles.slice(10, 30), '02020201020102010101')  // the styles of effects 1 to 10; the first is the start-up effect
  const lit = r.passes[whole].strips.map(strip => strip.match(/^((?:33cc00)*)(?:000000)*$/)?.[1].length / 6)
  assert.deepEqual(lit, [29, 17, 29, 65])
  // On its way the wipe only adds LEDs, and never more than those
  const counts = r.passes.slice(0, whole + 1).map(pass => pass.strips.map(strip => strip.match(/.{6}/g).filter(led => led !== '000000').length))
  for (let k = 1; k <= whole; k++) for (const strip of [0, 1, 2, 3]) assert.ok(counts[k][strip] >= counts[k - 1][strip] && counts[k][strip] <= lit[strip], `pass ${k}, strip ${strip + 1}`)
  const full = counts.findIndex(n => n[3] === 65)             // strip 4 is whole before strips 1 and 3 have more than their first LED
  assert.ok(full > 0 && counts[full][0] <= 1 && counts[full][2] <= 1 && counts[full][1] === 17, `${counts[full]}`)
  // From 5 s on the picture stands still: the battery picture in the lowest four rows, and digits above it
  const end = r.passes.at(-1).rows
  for (const pass of r.passes.slice(500)) assert.deepEqual(pass.rows.slice(12), end.slice(12))
  assert.ok(end.slice(12).every(row => row) && end.slice(0, 10).some(row => row))
  assert.deepEqual(r.extra, [0, 0, 0, 0])
})

test('the same display told the same messages without the wire ends on the same picture', { skip }, async () => {
  const r = await pair()
  const [again] = await each(JOBS, 'retold', { messages: r.messages, seconds: 8, at: 3.6 }, [displays.at(-1)])
  assert.equal(again.sent, r.sound)
  assert.deepEqual(again.rows, r.rows)
  assert.deepEqual(again.strips, r.passes[359].strips)        // 3.6 s: "KS 16" is shown and the strips stand still
  assert.ok(again.supply && again.lit.every(on => on))
})

// ---- every controller with the newest display, and every display with the newest controller -------------------------

let byController, byDisplay
const everyController = () => byController ??= each(JOBS, 'wired', { seconds: 6, passes: false })
const everyDisplay = () => byDisplay ??= each(JOBS, 'wiredTo', { seconds: 6, passes: false }, chosen)

test('all 20 controller versions with display 1.13: ready, no warning, every answer one transfer later than the model\'s, the screen lit', { skip }, async () => {
  for (const r of await everyController()) {
    const text = `${r.controller}: ${JSON.stringify({ ...r, strips: 0, messages: 0 })}`
    assert.deepEqual([r.stopped, r.motionstep, r.warnings, r.skewed, r.underruns], [[null, null], 4, 0, 0, 0], text)
    assert.ok(r.answered >= 20, text)
    assert.equal((r.lags['1:2'] ?? 0) + (r.lags['9:2'] ?? 0), r.answered, text)
    assert.ok(r.found !== null && r.rows.some(row => row), text)
    if (r.controller === 255) assert.equal(r.found, 0x20007769)
  }
})

test('all 11 display versions with controller 2.55: the controller stands ready with no warning, and the screen is lit', { skip }, async () => {
  for (const r of await everyDisplay()) {
    const text = `${r.display}: ${JSON.stringify({ ...r, strips: 0, messages: 0 })}`
    assert.deepEqual([r.stopped, r.motionstep, r.warnings, r.skewed, r.underruns], [[null, null], 4, 0, 0, 0], text)
    assert.ok(r.rows.some(row => row) && r.power.at(-1)[1], text)
  }
})

test('every display version answers a live-status message as 1.13 does, two transfers later', { skip }, async () => {
  for (const r of await everyDisplay()) {
    assert.ok(r.lags['1:2'] >= 15, `${r.display}: ${JSON.stringify(r.lags)}`)
    assert.ok(r.answers.includes('00a555010000000000000700000800'), `${r.display}: ${r.answers}`)
    assert.ok(Object.keys(r.lags).every(name => name === '1:2' || name.startsWith('9:')), `${r.display}: ${JSON.stringify(r.lags)}`)
  }
})

test('the light-settings message is answered in kind from 1.06 on; 1.04 and 1.05 answer it with the pattern 00 01 .. 09', { skip }, async () => {
  for (const r of await everyDisplay()) {
    const old = r.display < 106
    assert.deepEqual(Object.keys(r.lags).filter(name => name.startsWith('9:')), [old ? '9:never' : '9:2'], `${r.display}`)
    assert.equal(r.answers.includes('00a555000102030405060708092d00'), old, `${r.display}: ${r.answers}`)
    assert.equal(r.answers.includes('00a555090000000000000700001000'), !old, `${r.display}: ${r.answers}`)
  }
})

test('with the controller talking, 1.04 and 1.05 light the screen at 0.4 s, before the controller\'s first message; the others at 1.89 s', { skip }, async () => {
  for (const r of await everyDisplay()) assert.equal(r.first, r.display < 106 ? 0.4 : 1.89, `${r.display}`)
})

// ---- as the page builds it ------------------------------------------------------------------------------------------

test('a display attached to a board gives the page its picture, and the same run whatever the slice: 20 ms, 3.7 ms, all at once', { skip }, async () => {
  const [usual, odd, whole] = await Promise.all([0.02, 0.0037, 3.43].map(slice => each(JOBS, 'attached', { seconds: 3.43, slice }, [controllers.at(-1)]).then(r => r[0])))
  assert.deepEqual(odd, usual)
  assert.deepEqual(whole, usual)
  assert.deepEqual([usual.time, usual.steps], [3.43, [123_480_000, 109_760_000]])
  // At 3.43 s the letters have moved in and the screen shows "KS 16" as recorded, every strip has lit LEDs, and the status is what the controller said
  assert.deepEqual(usual.rows, recording.moments[1].rows)
  assert.ok(usual.supply && usual.strips.every(strip => strip.length === 480 && /^(33cc00)+(000000)*$/.test(strip)))
  assert.deepEqual(usual.follows, ['00', '11'])              // the display's select pin PB12 goes low and high with the controller's line
  assert.equal(usual.select, 1)                              // between transfers the controller holds the display's select pin PB12 high
  // With the supply pin low the page is given a dark screen and dark strips of the same length
  assert.deepEqual(usual.dark, { supply: false, rows: new Array(16).fill(0), strips: new Array(4).fill('00'.repeat(240)) })
  assert.deepEqual([usual.status.screen, usual.status.kmh], [3, 0])
  assert.ok(usual.status.volts >= 77 && usual.status.volts <= 79, `${usual.status.volts} V`)       // the board was given 79 V
})

