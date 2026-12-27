// The custom rider: its limits, the two kinds of units, and what the browser keeps. Run: node --test sim/web/test/custom.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { LIMITS, feet, metres, pounds, kilograms, number, refused, heavy, named, same, keep, found } from '../custom.js'
import { RIDERS } from '../../engine/rider.js'

const near = (a, b, by = 1e-9) => assert.ok(Math.abs(a - b) <= by, `${a}, expected ${b}`)
const first = RIDERS.find(r => r.custom)
// A stand-in for the browser's store
const shelf = (text = null) => ({ text, getItem() { return this.text }, setItem(key, value) { this.text = value } })

test('feet, inches and pounds: 6 ft 1 in is 1.8542 m and 195 lb is 88.4505 kg, there and back', () => {
  near(metres(6, 1), 1.8542); assert.deepEqual(feet(1.8542), { feet: 6, inches: 1 })
  near(kilograms(195), 88.45051215); near(pounds(kilograms(195)), 195)
  // 162.6 cm = 64.016 in: 5 ft 4 in. 1.8285 m = 71.99 in, which rounds to 6 ft 0 in and never to 5 ft 12 in
  assert.deepEqual(feet(1.626), { feet: 5, inches: 4 }); assert.deepEqual(feet(1.8285), { feet: 6, inches: 0 }); assert.deepEqual(feet(1.7), { feet: 5, inches: 6.9 })
  // every height of a tenth of an inch comes back as it was typed
  for (let tenths = 560; tenths <= 820; tenths++) { const f = Math.floor(tenths / 120), i = tenths % 120 / 10; assert.deepEqual(feet(metres(f, i)), { feet: f, inches: i }) }
})

test('a field: a number, with a point or a comma; an empty one or a word is not a number, and not 0', () => {
  assert.equal(number(' 74.9 '), 74.9); assert.equal(number('74,9'), 74.9); assert.ok(Number.isNaN(number(''))); assert.ok(Number.isNaN(number('  '))); assert.ok(Number.isNaN(number('tall')))
})

test('the limits: 140 to 210 cm and 40 to 150 kg may be used, and outside them the words give the limits in both units', () => {
  assert.deepEqual(LIMITS, { height: [1.4, 2.1], mass: [40, 150] })
  for (const value of [1.4, 1.75, 2.1, 140 / 100, 210 / 100]) assert.equal(refused('height', value), null)
  for (const value of [40, 88.5, 150]) assert.equal(refused('mass', value), null)
  for (const value of [1.39, 2.11, 0, -1, NaN, 185]) assert.match(refused('height', value), /140 and 210 cm \(4 ft 8 in to 6 ft 10 in\)/)
  for (const value of [39.9, 150.1, 0, NaN]) assert.match(refused('mass', value), /40 and 150 kg \(89 to 330 lb\)/)
  // the US limits the words give may themselves be used
  for (const value of [metres(4, 8), metres(6, 10)]) assert.equal(refused('height', value), null)
  for (const value of [kilograms(89), kilograms(330)]) assert.equal(refused('mass', value), null)
  // every rider of the list may be entered as the custom one
  for (const r of RIDERS.filter(r => r.mass)) assert.deepEqual([refused('height', r.height), refused('mass', r.mass)], [null, null])
})

test('over the 120 kg load KingSong gives, it says so; at 120 kg and under it does not', () => {
  assert.equal(heavy({ mass: 120 }), null); assert.match(heavy({ mass: 121 }), /120 kg \(264 lb\)/); near(120, kilograms(264), 0.3)
})

test('the custom rider is found again on the next visit; what is broken, missing or outside the limits is not used', () => {
  const store = shelf(), mine = { ...first, build: 'male', mass: 88.45, height: 1.8542 }
  assert.equal(found(store), first); keep(store, mine); assert.deepEqual(found(store), mine)
  assert.deepEqual(JSON.parse(store.text), { build: 'male', mass: 88.45, height: 1.8542 })
  for (const text of ['', 'x', 'null', '{}', '{"build":"male","mass":"88","height":1.8}', '{"build":"male","mass":88,"height":18}', '{"build":"other","mass":88,"height":1.8}']) assert.equal(found(shelf(text)), first, text)
  assert.equal(found(null), first); keep(null, mine)
  const full = { getItem() { throw new Error('not allowed') }, setItem() { throw new Error('full') } }
  assert.equal(found(full), first); keep(full, mine)
})

test('riders are the same if weight, height and build are; a custom one is named with its figures', () => {
  assert.ok(same(first, RIDERS[0])); assert.ok(!same(first, { ...first, build: 'male' })); assert.ok(!same(first, { ...first, mass: 75 }))
  assert.equal(named(RIDERS[1]), 'Average male'); assert.equal(named({ ...first, mass: 88.45, height: 1.8542 }), 'Custom, 185 cm, 88.5 kg')
})
