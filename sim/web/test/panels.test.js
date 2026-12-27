// Where a panel lies in the page: below the header, above the strip the notices use, and never with its heading, which
// holds the × and the pop-out arrow, out of sight. Expected values are worked by hand.
// Run: node --test sim/web/test/panels.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { lie, HEADING } from '../panels.js'

const room = { width: 1363, height: 732 }

test('a panel opens where it is meant to, or below the header if that is lower', () => {
  assert.deepEqual(lie({ left: 24, top: 200, width: 330, height: 280 }, { room, head: 114, foot: 54 }), { left: 24, top: 200, most: 478 })
  assert.deepEqual(lie({ left: 24, top: 84, width: 330, height: 280 }, { room, head: 114, foot: 54 }), { left: 24, top: 122, most: 556 })
})

test('a panel too tall for its place moves up, no higher than the header, and is then cut to the room there is', () => {
  assert.deepEqual(lie({ left: 380, top: 420, width: 340, height: 400 }, { room, head: 114, foot: 54 }), { left: 380, top: 278, most: 400 })
  assert.deepEqual(lie({ left: 380, top: 420, width: 340, height: 2000 }, { room, head: 114, foot: 54 }), { left: 380, top: 122, most: 556 })
})

test('a panel dragged by hand stays where it was put, and stops whole at the window\'s edges without changing its size', () => {
  const at = (left, top) => lie({ left, top, width: 380, height: 300 }, { room, head: 114, foot: 54, moved: true })
  assert.deepEqual(at(500, 40), { left: 500, top: 40, most: 300 })                       // over the header, if somebody wants it there
  assert.equal(at(1300, 40).left, 1363 - 380 - 8); assert.equal(at(-200, 40).left, 8)
  assert.deepEqual(at(500, 900), { left: 500, top: 732 - 300 - 8, most: 300 }); assert.equal(at(500, -50).top, 8)       // down: it stops, as at the sides
  // a panel taller than the room between header and strip keeps that height, and can still be moved up and down
  const tall = top => lie({ left: 500, top, width: 380, height: 2000 }, { room, head: 114, foot: 54, moved: true })
  assert.deepEqual(tall(900), { left: 500, top: 732 - 556 - 8, most: 556 }); assert.deepEqual(tall(20), { left: 500, top: 20, most: 556 })
})

test('in any window the heading of a panel of any size is inside it, with some of the body', () => {
  for (const width of [320, 700, 1363, 2560]) for (const height of [300, 480, 732, 1400]) for (const head of [70, 114, 400, 900]) for (const moved of [false, true]) {
    for (const own of [{ left: 0, top: 84, width: 300, height: 90 }, { left: 900, top: 520, width: width - 16, height: 3000 }, { left: -400, top: 2000, width: width - 16, height: 700 }]) {
      const { left, top, most } = lie(own, { room: { width, height }, head, foot: 54, moved }), say = JSON.stringify({ width, height, head, moved, own })
      assert.ok(left >= 0 && left + own.width <= width, say)                             // no wider than the window: style.css
      assert.ok(top >= 0 && most >= HEADING && top + most <= height, say)
    }
  }
})

test('every panel of the page has a heading with a ×, and it is the heading that stays while the body scrolls', () => {
  const page = readFileSync(new URL('../index.html', import.meta.url), 'utf8'), style = readFileSync(new URL('../style.css', import.meta.url), 'utf8')
  const panels = page.split('<section class="panel"').slice(1)
  assert.equal(panels.length, 15)                  // fifteen with the Music panel
  for (const panel of panels) assert.match(panel, /^[^>]*>\s*<h2>.*<button class="close" aria-label="Close">×<\/button><\/h2>/)
  assert.match(style, /\.panel \{[^}]*display: flex; flex-direction: column;[^}]*max-width: calc\(100vw - 16px\)[^}]*overflow: hidden/)
  assert.match(style, /\.panel > \.body \{[^}]*overflow: auto/)
})
