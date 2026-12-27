// The choices that sit on the Architecture drawing's boxes: which box carries which choice, what a box shows for each
// state of a choice, and what is said when a choice waits for the next ride or when no controller file was found.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { taking, carriers, label, plug, played, charged, told, fit, CHOICES } from '../choices.js'
import { PARTS } from '../architecture.js'
import { CHARGERS } from '../../engine/charger.js'

const page = readFileSync(new URL('../index.html', import.meta.url), 'utf8'), script = readFileSync(new URL('../app.js', import.meta.url), 'utf8')

test('which box carries which choice: the program its version, the display its kind, each pack what it reports as', () => {
  assert.deepEqual(carriers('controller').map(p => p.id), ['program'])
  assert.deepEqual(carriers('display').map(p => p.id), ['display', 'displayProgram'])        // one in each way the display is drawn
  assert.deepEqual(carriers('pack').map(p => p.id), ['pack3', 'pack4'])
  assert.deepEqual(carriers('charger').map(p => p.id), ['charger']); for (const n of [3, 4]) assert.deepEqual(carriers(`battery${n}`).map(p => p.id), [`battery${n}`])
  assert.deepEqual([...new Set(PARTS.flatMap(p => p.choice ?? []))].sort(), Object.keys(CHOICES).sort())
  // the line of the box's name that shows the choice is one the box has
  for (const p of PARTS) if (p.choice) assert.ok(p.line >= 1 && p.line < p.name.length, p.id)
})

test('the page has the controls of every choice in the Architecture panel, under the ids the page\'s code uses', () => {
  const panel = page.slice(page.indexOf('id="built"'), page.indexOf('</section>', page.indexOf('id="built"')))
  for (const [choice, { controls }] of Object.entries(CHOICES)) {
    assert.match(panel, new RegExp(`class="choice" data-choice="${choice}"`), choice)
    assert.match(panel, new RegExp(`id="note-${choice}"`), choice)
    for (const id of controls) assert.match(panel, new RegExp(`id="${id}"`), `${choice}: ${id}`)
  }
  assert.match(panel, /id="ride"/)
  // the Firmware panel is gone, with its button
  assert.doesNotMatch(page, /data-panel="programs"|id="programs"/); assert.doesNotMatch(script, /programs'\)|panel=programs/)
})

test('label: a choice in a few words for the box, and in full for a sentence', () => {
  assert.deepEqual(label('controller', { name: '2.55 (KS-S16Pt)' }), { short: '2.55 (KS-S16Pt)', long: '2.55 (KS-S16Pt)' })
  assert.deepEqual(label('display', { kind: 'model', version: [1, 13] }), { short: 'emulated, as 1.13', long: 'emulated, reporting as 1.13' })
  assert.deepEqual(label('display', { kind: 'model', version: [1, 7] }), { short: 'emulated, as 1.07', long: 'emulated, reporting as 1.07' })
  assert.deepEqual(label('display', { kind: 'model' }), { short: 'emulated', long: 'emulated' })      // no list of versions in reach
  assert.deepEqual(label('display', { kind: 'real', file: '1.13 (KS-S16DIS)' }), { short: '1.13 (KS-S16DIS)', long: "Display firmware 1.13 (KS-S16DIS)" })
  assert.deepEqual(label('pack', { kind: 'model', version: [2, 19] }), { short: 'emulated, as 2.19', long: 'emulated, reporting as 2.19' })
  assert.equal(label('controller', {}), null); assert.equal(label('display', { kind: 'real' }), null)   // nothing chosen yet
})

test('told: with a ride running the box shows what the ride has', () => {
  const now = label('controller', { name: '2.55 (KS-S16Pt)' })
  assert.deepEqual(told('controller', { running: now, picked: now }), { text: '2.55 (KS-S16Pt)', note: '' })
  assert.deepEqual(told('controller', { running: now, picked: null }), { text: '2.55 (KS-S16Pt)', note: '' })
})

test('told: a choice that differs from the ride is said to wait for the next new ride, and the box still shows the ride', () => {
  const now = label('display', { kind: 'model', version: [1, 13] }), next = label('display', { kind: 'real', file: '1.13 (KS-S16DIS)' })
  assert.deepEqual(told('display', { running: now, picked: next }), { text: 'emulated, as 1.13', note: "Chosen: Display firmware 1.13 (KS-S16DIS). It applies from the next new ride." })
  assert.deepEqual(told('display', { running: next, picked: now }), { text: '1.13 (KS-S16DIS)', note: 'Chosen: emulated, reporting as 1.13. It applies from the next new ride.' })
})

test('told: before any ride the box shows the choice; with nothing to choose from it keeps its own words', () => {
  const next = label('pack', { kind: 'model', version: [2, 19] })
  assert.deepEqual(told('pack', { running: null, picked: next }), { text: 'emulated, as 2.19', note: 'It applies when a ride starts.' })
  assert.deepEqual(told('pack', { running: null, picked: null }), { text: null, note: '' })
})

test('told: with no controller file found, the controller\'s box says so and asks for one', () => {
  const none = told('controller', { running: null, picked: null })
  assert.equal(none.text, 'no file yet: click here'); assert.match(none.note, /No controller program was found here/); assert.match(none.note, /Choose a controller file/); assert.doesNotMatch(none.note, /crypt/i)
  // a file chosen by hand is a ride like any other
  const own = label('controller', { name: 'KS-S16Pt_v255-decrypted.bin' })
  assert.deepEqual(told('controller', { running: own, picked: null }), { text: 'KS-S16Pt_v255-decrypted.bin', note: '' })
})

test('the charger works at once: its box says which is plugged in, or none, and nothing waits for a new ride; the battery\'s box keeps its words', () => {
  assert.deepEqual(told('charger', { running: plug(true, CHARGERS[0]), picked: plug(true, CHARGERS[0]) }), { text: 'stock: in', note: '' })
  assert.deepEqual(told('charger', { running: plug(false), picked: plug(false) }), { text: 'not plugged in', note: '' })
  assert.deepEqual(told('battery3', { running: null, picked: null }), { text: null, note: '' })
  // the words fit the charger's box, and the box starts with the words for "not plugged in"
  const box = PARTS.find(p => p.id === 'charger')
  for (const words of [plug(false).short, ...CHARGERS.map(kind => plug(true, kind).short)]) assert.equal(fit(words, box.box[2]), words)
  assert.equal(box.name[box.line], plug(false).short)
})

test('the sound works at once: the beeper\'s box says whether its beeps are played or the sound is off, and the words fit', () => {
  assert.deepEqual(carriers('sound').map(p => p.id), ['beeper'])
  assert.deepEqual(told('sound', { running: played(true), picked: played(true) }), { text: 'played here', note: '' })
  assert.deepEqual(told('sound', { running: played(false), picked: played(false) }), { text: 'sound off', note: '' })
  const box = PARTS.find(p => p.id === 'beeper')
  for (const on of [true, false]) assert.equal(fit(played(on).short, box.box[2]), played(on).short)
  assert.equal(box.name[box.line], played(false).short)
})

test('the battery model\'s level works at once and is shown on its button; the words fit the box', () => {
  assert.deepEqual(told('battery3', { running: charged(0.6), picked: charged(0.6) }), { text: 'level 60 %', note: '' })
  const box = PARTS.find(p => p.id === 'battery3')
  assert.equal(fit(charged(1).short, box.box[2]), 'level 100 %'); assert.equal(box.name[1], 'made-up model', 'that it is made up stays on the box')
})

test('the lists of programs and models are written out as buttons in the card, from selects that have a name', () => {
  for (const id of ['version', 'screen-kind', 'screen', 'screen-file', 'pack-kind', 'pack']) assert.match(page, new RegExp(`<select data-list aria-label="[^"]+" id="${id}"`), id)
})

test('fit: a text too long for its box is cut, with a mark that it was', () => {
  assert.equal(fit('2.55 (KS-S16Pt)', 200), '2.55 (KS-S16Pt)')
  assert.equal(fit('emulated, as 1.13', 120), 'emulated, as 1.13')                       // 17 letters in the display's box
  const cut = fit('a-very-long-file-name-of-a-controller-program-decrypted.bin', 200)
  assert.equal(cut.length, 32); assert.ok(cut.endsWith('…')); assert.ok(cut.length * 5.9 <= 200 - 6)
  // every box that carries a choice of program or model has room for the shortest thing it may have to show
  // (the charger's box is checked with its own words above; the battery's box keeps its words)
  for (const p of PARTS) if (['controller', 'display', 'pack'].includes(p.choice)) assert.equal(fit('emulated, as 1.13', p.box[2]), 'emulated, as 1.13', p.id)
})

test('a battery that is out is said so on its box, and the last one cannot be taken out: the card says why', () => {
  assert.equal(charged(0.6, false).short, 'not fitted'); assert.equal(fit('not fitted', PARTS.find(p => p.id === 'battery4').box[2]), 'not fitted')
  const both = [{ line: 3, fitted: true }, { line: 4, fitted: true }], one = [{ line: 3, fitted: false }, { line: 4, fitted: true }]
  assert.deepEqual(taking(both, 3, true), { text: 'Take it out', can: true, note: '' }); assert.deepEqual(taking(one, 3, true), { text: 'Put it back', can: true, note: '' })
  const last = taking(one, 4, true); assert.deepEqual([last.text, last.can], ['Take it out', false]); assert.match(last.note, /last one stays in/)
  assert.equal(taking(both, 3, false).can, false); assert.equal(taking(undefined, 3, true).can, false)
})
