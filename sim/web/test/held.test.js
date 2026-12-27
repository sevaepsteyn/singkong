// Which keys of the ride are held down: none stays held when its release cannot be heard, and a browser shortcut is none of them
import test from 'node:test'
import assert from 'node:assert/strict'
import { Held } from '../held.js'

const press = (key, more = {}) => ({ key, repeat: false, metaKey: false, ctrlKey: false, altKey: false, ...more })

test('a key is held from its press to its release, in capitals too; a repeat does not press it again', () => {
  const keys = new Held()
  assert.equal(keys.press(press('W')), 'w'); assert.equal(keys.has('w'), true)
  keys.release('W'); assert.equal(keys.has('w'), false)
  assert.equal(keys.press(press('w', { repeat: true })), 'w'); assert.equal(keys.has('w'), false)
})

test('a press with Cmd, Ctrl or Alt is a browser shortcut: it is no key of the ride', () => {
  for (const modifier of ['metaKey', 'ctrlKey', 'altKey']) for (const key of ['l', 'p', 'ArrowUp']) {
    const keys = new Held()
    assert.equal(keys.press(press(key, { [modifier]: true })), null); assert.equal(keys.has(key.toLowerCase()), false)
  }
})

test('with Cmd down a Mac tells of no release, so Cmd itself lets go of what is held; so does losing the window', () => {
  const keys = new Held()
  keys.press(press('l')); keys.press(press('Meta', { metaKey: true })); assert.equal(keys.has('l'), false)
  keys.press(press('w')); keys.press(press('p')); keys.clear(); assert.deepEqual([keys.has('w'), keys.has('p')], [false, false])
})
