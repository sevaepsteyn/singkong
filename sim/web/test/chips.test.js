// The kept chips (chips.js): a chip is made once for a controller file, a serial number and a recipe, and a ride from a kept
// one is the same as a ride from one made fresh. The browser's own storage is replaced by one in memory: Node has none.
// The second half needs a controller file and takes about 10 s. Run: node --test sim/web/test/chips.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFile } from 'node:fs/promises'
import { files, image } from '../../engine/test/versions.js'
import { Board, factory } from '../../engine/board.js'
import { Drive } from '../../engine/drive.js'
import { Motor, Battery, S16 } from '../../engine/motor.js'
import { Wheel, RIDDEN } from '../../engine/wheel.js'
import { setting } from '../settings.js'
import { Chips, Memory, recipe } from '../chips.js'

const PROGRAM = new Uint8Array([1, 2, 3, 4])
// A maker that counts its calls and gives a flash of its own: the program, then the number of the call
function counting() { const make = (firmware, more) => { make.calls++; return { flash: new Uint8Array([...firmware, more.serial.length, make.calls]) } }; make.calls = 0; return make }

test('a chip is made once, and is the same the next time', async () => {
  const make = counting(), store = new Memory(), chips = new Chips({ store, make, recipe: 'r1' }), said = []
  const first = await chips.get(PROGRAM, { serial: 'A' }, () => said.push('making')), again = await chips.get(PROGRAM, { serial: 'A' }, () => said.push('making'))
  assert.equal(make.calls, 1); assert.deepEqual(said, ['making'])               // the page is told only when one is really made
  assert.equal(first.kept, false); assert.equal(again.kept, true); assert.deepEqual(again.flash, first.flash)
  assert.equal((await new Chips({ store, make, recipe: 'r1' }).get(PROGRAM, { serial: 'A' })).kept, true)      // another ride's worker
})

test('another program, serial number or recipe is another chip; chips of an old recipe are thrown away', async () => {
  const make = counting(), store = new Memory(), chips = new Chips({ store, make, recipe: 'r1' })
  await chips.get(PROGRAM, { serial: 'A' }); await chips.get(new Uint8Array([1, 2, 3, 5]), { serial: 'A' }); await chips.get(PROGRAM, { serial: 'B' })
  assert.equal(make.calls, 3); assert.equal((await store.keys()).length, 3)
  assert.equal((await new Chips({ store, make, recipe: 'r2' }).get(PROGRAM, { serial: 'A' })).kept, false)
  assert.equal(make.calls, 4); assert.equal((await store.keys()).length, 1)
})

test('what a ride does to its flash does not reach the kept chip', async () => {
  const chips = new Chips({ store: new Memory(), make: counting(), recipe: 'r1' }), clean = [1, 2, 3, 4, 1, 1]
  for (let ride = 0; ride < 3; ride++) { const { flash } = await chips.get(PROGRAM, { serial: 'A' }); assert.deepEqual([...flash], clean); flash.fill(0) }
})

test('a kept chip that is damaged is made again, and a storage that fails only costs the time', async () => {
  const make = counting(), store = new Memory(), chips = new Chips({ store, make, recipe: 'r1' })
  await chips.get(PROGRAM, { serial: 'A' })
  const [key] = await store.keys(), entry = await store.get(key); entry.flash[0] ^= 1; await store.put(key, entry)
  assert.equal((await chips.get(PROGRAM, { serial: 'A' })).kept, false); assert.equal((await chips.get(PROGRAM, { serial: 'A' })).kept, true)
  const broken = new Proxy({}, { get: () => async () => { throw new Error('no storage') } })
  assert.equal((await new Chips({ store: broken, make, recipe: 'r1' }).get(PROGRAM, { serial: 'A' })).kept, false)
  const silent = new Proxy({}, { get: () => () => new Promise(() => {}) }), guard = setTimeout(() => {}, 5000)
  assert.equal((await new Chips({ store: silent, make, recipe: 'r1', patience: 20 }).get(PROGRAM, { serial: 'A' })).kept, false); clearTimeout(guard)
  for (const none of [{ store: null, recipe: 'r1' }, { store, recipe: null }]) assert.equal((await new Chips({ ...none, make }).get(PROGRAM, { serial: 'A' })).kept, false)
})

test('the recipe is made from every engine file that the making is built on: a change in any of them changes it', async () => {
  const seen = [], read = change => async url => { const text = await readFile(url, 'utf8'); seen.push(url.pathname.split('/').pop()); return url.pathname.endsWith(change) ? text + ' ' : text }
  const plain = await recipe(read('-'))
  for (const name of ['board.js', 'controller.js', 'machine.js', 'core.js', 'translate.js', 'small.js', 'flash.js', 'sensor.js', 'clock.js', 'chips.js']) assert.ok(seen.includes(name), name)
  assert.ok(!seen.includes('wheel.js'))
  assert.equal(await recipe(read('-')), plain); assert.notEqual(await recipe(read('flash.js')), plain); assert.notEqual(await recipe(read('board.js')), plain)
  assert.equal(await recipe(async () => { throw new Error('not there') }), null)          // then no chip is kept
})

const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1), SERIAL = 'KSSE63SIMULATED00'

// Switch a chip on and ride it for a few seconds; the time to switch off when idle is changed on the way if asked. What it ends as, and its flash
function ride(flash, changed = false) {
  const board = new Board(flash), wheel = new Wheel(RIDDEN), drive = new Drive(board, { motor: new Motor(S16.motor), battery: new Battery(S16.battery), load: wheel })
  wheel.held = true; board.button(true); board.run(1.5); board.button(false); board.run(2.5); wheel.held = false
  if (changed) board.phone(setting('idle').write(5)[0])
  wheel.lean = 0.05; board.run(2)
  return { end: [wheel.velocity, wheel.place[0], wheel.pitch, wheel.rate, drive.torque, drive.volts, board.machine.core.steps, ...board.machine.core.r], flash: board.flash() }
}

test('a ride from a kept chip ends as a ride from a fresh one, to the last digit; a setting changed in a ride is not kept', { skip: !file && 'needs a controller file' }, async () => {
  const firmware = new Uint8Array(image(file)), chips = new Chips({ store: new Memory(), make: factory, recipe: 'r1' })
  const fresh = await chips.get(firmware, { serial: SERIAL }), untouched = fresh.flash.slice()
  const first = ride(fresh.flash, true)                                       // the first ride changes what the chip has saved
  assert.notDeepEqual(first.flash, untouched, 'the ride saved nothing: this test shows nothing')
  const kept = await chips.get(firmware, { serial: SERIAL })
  assert.equal(kept.kept, true); assert.deepEqual(kept.flash, untouched)
  const made = factory(firmware, { serial: SERIAL }).flash                      // made again from nothing
  assert.deepEqual(kept.flash, made); assert.deepEqual(ride(kept.flash), ride(made))
})
