// The one sheet of blurred glass under all the open panels: its outline, and which panels lie over another
import test from 'node:test'
import assert from 'node:assert/strict'
import { outline, covering } from '../glass.js'

const box = (left, top, width, height) => ({ left, top, width, height })

test('no open panel leaves no outline', () => { assert.equal(outline([]), '') })

test('one rounded rectangle, worked by hand', () => {
  // 100 wide and 60 high at 10, 20 with corners of 22: straight pieces of 56 and 16
  assert.equal(outline([box(10, 20, 100, 60)], 22), 'M32 20h56a22 22 0 0 1 22 22v16a22 22 0 0 1 -22 22h-56a22 22 0 0 1 -22 -22v-16a22 22 0 0 1 22 -22z')
})

test('a corner is never larger than half the panel', () => {
  assert.equal(outline([box(0, 0, 100, 20)], 22), 'M10 0h80a10 10 0 0 1 10 10v0a10 10 0 0 1 -10 10h-80a10 10 0 0 1 -10 -10v0a10 10 0 0 1 10 -10z')
})

test('all panels go into one outline', () => { assert.equal(outline([box(0, 0, 50, 50), box(100, 0, 50, 50)]).match(/M/g).length, 2) })

test('of two panels that overlap, the later one lies over the earlier; touching edges do not count', () => {
  assert.deepEqual(covering([box(0, 0, 100, 100), box(50, 50, 100, 100), box(300, 0, 10, 10)]), [false, true, false])
  assert.deepEqual(covering([box(0, 0, 100, 100), box(100, 0, 100, 100)]), [false, false])
})
