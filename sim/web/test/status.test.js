// Which version the page starts with, and what it calls each one. Run with: node --test sim/web/test/
// The expected values are from docs/controller/versions.md: KS-S16P is taken to be the riders' main list; the t of
// KS-S16Pt is a guess at "test"; KS-S16PB's own note says "test"; KingSong's server marks no file as stable or test.
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { standing, tag, preferred, WORDS } from '../status.js'
import { listed, programs } from '../firmware.js'

test('a list name gives a standing and says how it is known', () => {
  assert.deepEqual(standing('KS-S16P'), { status: 'stable', basis: 'main list' })
  assert.deepEqual(standing('KS-S16Pt'), { status: 'test', basis: 'guessed' })
  assert.deepEqual(standing('KS-S16PB'), { status: 'test', basis: "KingSong's note" })
  assert.deepEqual(standing('KS-S16Pdb'), { status: 'unknown', basis: 'side list' })
  assert.deepEqual(standing('KS-S16Pdig'), { status: 'unknown', basis: 'side list' })
  assert.deepEqual(standing('KS-S16DIS'), { status: 'stable', basis: 'main list' })
  assert.deepEqual(standing('KS-S16DISdb'), { status: 'unknown', basis: 'side list' })
  assert.deepEqual(standing('something'), { status: 'unknown', basis: 'not in a list we know' })
  assert.deepEqual(standing(undefined), { status: 'unknown', basis: 'not in a list we know' })
})

test('the tag never says more than the evidence', () => {
  assert.equal(tag('KS-S16P'), 'stable (main list)')
  assert.equal(tag('KS-S16Pt'), 'test (guessed)')
  assert.equal(tag('KS-S16PB'), "test (KingSong's note)")
  assert.equal(tag('KS-S16Pdb'), 'unknown (side list)')
  for (const words of Object.values(WORDS)) assert.ok(words.length > 20)          // each standing is explained in the page
  assert.match(WORDS.test, /guess/)
  assert.match(WORDS.stable, /KingSong does not/)
})

test('the preferred file is the newest that is stable', () => {
  const files = ['KS-S16Pt 255', 'KS-S16P 254', 'KS-S16Pt 253', 'KS-S16P 252'].map(text => ({ name: text.split(' ')[0] }))
  assert.equal(preferred(files), 1)
  assert.equal(preferred(files.slice(1)), 0)
  assert.equal(preferred([{ name: 'KS-S16Pt' }, { name: 'KS-S16Pdb' }]), 0)       // none stable: the newest, whatever it is
  assert.equal(preferred([{ name: 'x' }, { name: 'y' }]), 0)                      // no standing at all: the newest
  assert.equal(preferred([{}, {}]), 0)
  assert.equal(preferred([]), -1)
})

test("with this project's own lists that is 2.54 (the page itself starts with the newest, 2.55) and display 1.13", () => {
  const files = listed(readFileSync(new URL('../../../firmware/controller/manifest-decrypted.csv', import.meta.url), 'utf8'))
  assert.equal(files[0].label, '2.55 (KS-S16Pt)')
  assert.equal(files[preferred(files)].label, '2.54 (KS-S16P)')
  const screens = programs(readFileSync(new URL('../../../firmware/display/manifest.csv', import.meta.url), 'utf8'))
  assert.equal(screens[preferred(screens)].label, '1.13 (KS-S16DIS)')
})
