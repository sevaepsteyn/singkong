// The bookkeeping of panels that are opened in their own windows: which are out, where each window is, what is kept for
// the next visit, and where a new window goes. The windows themselves are in windows.js and are looked at by eye.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Outs, placement, features, read, zoom, MIN } from '../popout.js'

const place = (left, top, width, height) => ({ left, top, width, height })

test('a new window lies where the panel was on the screen, with the panel\'s size', () => {
  // the page's window is at 100, 50 on the screen, and its tabs and address bar take 1000 - 900 = 100 at the top
  const page = { screenX: 100, screenY: 50, outerHeight: 1000, innerHeight: 900 }
  assert.deepEqual(placement({ left: 24, top: 132, width: 330, height: 280 }, page), place(124, 282, 330, 280))
  assert.deepEqual(placement({ left: 24.4, top: 132.6, width: 329.5, height: 280.2 }, page), place(124, 283, 330, 280))      // whole numbers
})

test('a new window is never smaller than can be used, and starts on the screen the page is on', () => {
  const page = { screenX: 0, screenY: 0, outerHeight: 800, innerHeight: 800 }
  assert.deepEqual(placement({ left: 10, top: 10, width: 40, height: 20 }, page), place(10, 10, MIN[0], MIN[1]))
  const screen = { availLeft: 1920, availTop: 0, availWidth: 1280, availHeight: 700 }                  // a second screen to the right
  assert.deepEqual(placement({ left: 1100, top: 600, width: 400, height: 300 }, { ...page, screenX: 1920 }, screen), place(2800, 400, 400, 300))
  assert.deepEqual(placement({ left: -500, top: -90, width: 400, height: 300 }, { ...page, screenX: 1920 }, screen), place(1920, 0, 400, 300))
  assert.deepEqual(placement({ left: 0, top: 0, width: 5000, height: 3000 }, { ...page, screenX: 1920 }, screen), place(1920, 0, 1280, 700))    // no larger than that screen
})

test('a page that is zoomed: the panel\'s size in the page is not its size on the screen', () => {
  // at 110 % a page 1339 wide fills a window 1473 wide; a window is asked for in the screen's units
  const page = { screenX: 100, screenY: 50, outerHeight: 1000, innerHeight: 800, zoom: 1.1 }
  assert.deepEqual(placement({ left: 100, top: 200, width: 1000, height: 500 }, page), place(210, 390, 1100, 550))     // above the page: 1000 - 800 x 1.1 = 120
  assert.equal(zoom({ outerWidth: 1473, innerWidth: 1339 }), 1.1)
  assert.equal(zoom({ outerWidth: 1339, innerWidth: 1339 }), 1); assert.equal(zoom({ outerWidth: 1355, innerWidth: 1339 }), 1)    // a window's edge is not a zoom
  assert.equal(zoom({ outerWidth: 1200, innerWidth: 1600 }), 0.75)
  assert.equal(zoom({ outerWidth: 0, innerWidth: 0 }), 1); assert.equal(zoom({ outerWidth: 3000, innerWidth: 200 }), 1)            // nonsense, or a side bar: taken as none
})

test('features writes a place as window.open wants it', () => {
  assert.equal(features(place(124, 282, 330, 280)), 'popup=yes,left=124,top=282,width=330,height=280')
})

test('read takes what was kept, and leaves out anything that is not a place', () => {
  assert.deepEqual(read(JSON.stringify({ built: place(1, 2, 300, 400), charts: place(-1500, 20, 380, 300) })), { built: place(1, 2, 300, 400), charts: place(-1500, 20, 380, 300) })
  assert.deepEqual(read(null), {}); assert.deepEqual(read(''), {}); assert.deepEqual(read('not json'), {}); assert.deepEqual(read('[1,2]'), {}); assert.deepEqual(read('"text"'), {})
  assert.deepEqual(read(JSON.stringify({ a: place(1, 2, 300, '400'), b: { left: 1 }, c: null, d: place(1, 2, 3e9, 400), e: place(1.5, 2, 300, 400), f: place(0, 0, 300, 400) })), { f: place(0, 0, 300, 400) })
  // a name is only ever used to look an element up, but a strange one is left out all the same
  assert.deepEqual(read(JSON.stringify({ '<img onerror=x>': place(1, 2, 300, 400), ok_1: place(1, 2, 300, 400) })), { ok_1: place(1, 2, 300, 400) })
  // sizes are brought into what a window can be
  assert.deepEqual(read(JSON.stringify({ a: place(0, 0, 10, 10) })), { a: place(0, 0, MIN[0], MIN[1]) })
})

test('Outs: a panel is out from when its window opens until it is put back', () => {
  const outs = new Outs()
  assert.equal(outs.has('built'), false); assert.deepEqual(outs.ids, [])
  outs.open('built', place(1, 2, 300, 400)); outs.open('charts', place(5, 6, 380, 300))
  assert.equal(outs.has('built'), true); assert.deepEqual(outs.ids, ['built', 'charts'])
  outs.dock('built')
  assert.equal(outs.has('built'), false); assert.deepEqual(outs.ids, ['charts'])
  outs.dock('never out')                                                // nothing happens
  assert.deepEqual(outs.ids, ['charts'])
})

test('Outs: what is written holds the windows that are out, where they were last, and not those put back', () => {
  const outs = new Outs()
  outs.open('built', place(1, 2, 300, 400)); outs.open('charts', place(5, 6, 380, 300))
  outs.move('built', place(900, 40, 1200, 800)); outs.move('not out', place(1, 1, 300, 300))
  outs.dock('charts')
  assert.deepEqual(read(outs.write()), { built: place(900, 40, 1200, 800) })
})

test('Outs: windows kept from the last visit wait to be opened again; they are not out', () => {
  const kept = { built: place(900, 40, 1200, 800), alone: place(10, 10, 340, 400) }
  const outs = new Outs(kept)
  assert.deepEqual(outs.ids, []); assert.deepEqual(outs.waiting, ['built', 'alone']); assert.deepEqual(outs.place('built'), kept.built)
  assert.deepEqual(read(outs.write()), kept)                            // still kept if this visit ends without opening them
  outs.open('built', kept.built)
  assert.deepEqual(outs.waiting, ['alone']); assert.deepEqual(outs.ids, ['built'])
  outs.forget('alone')                                                  // the owner did not want it back, or the panel is gone
  assert.deepEqual(outs.waiting, []); assert.deepEqual(read(outs.write()), { built: kept.built })
  outs.dock('built')
  assert.equal(outs.write(), '{}')
})
