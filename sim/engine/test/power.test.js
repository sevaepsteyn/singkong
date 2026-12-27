// The controller's power: the button gives it while it is pressed, the program holds it with pin A12, a charger gives it too,
// and when none of the three is left the chip has no power and runs nothing (board.js, machine.js, clock.js). What the
// programs do with the pin is run here; that a real board works like this is likely, not known.
// The tests with KingSong's programs need the decrypted controller files. Run: node --test sim/engine/test/power.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { skip, files, image, each } from './versions.js'
import { prepared } from './made.js'
import { files as displays, skip as noDisplays, image as displayImage } from './display-jobs.js'
import { Board, factory } from '../board.js'
import { Rig } from '../rig.js'
import { attach } from '../displaychip.js'
import { Clock } from '../clock.js'
import { Thumb } from './thumb.js'
import { BASE } from '../controller.js'

const JOBS = new URL('./jobs.js', import.meta.url)

test('the clock: after the cut the chip\'s events are gone and it can add none; the world\'s go on, in their order', () => {
  const clock = new Clock(), seen = [], note = name => () => seen.push([name, clock.now])
  clock.at(10, note('chip')); clock.at(20, note('world 1'), true); clock.at(20, note('world 2'), true); clock.every(5, note('beat'))
  const gone = clock.at(30, note('cancelled'), true); clock.cancel(gone)
  clock.advance(7); clock.cut()
  clock.after(1, note('chip')); clock.every(3, note('beat')); clock.after(8, note('world 0'), true)
  assert.equal(clock.next(), 15)
  clock.advance(100)
  assert.deepEqual(seen, [['beat', 5], ['world 0', 15], ['world 1', 20], ['world 2', 20]])
})

// A program of our own: it counts in r7 for ever, and does with pin A12 what the word at 20000100 says: 1 holds it, 0 lets go
function counting() {
  const p = new Thumb()
  p.set(0, 0x40010800).set(1, 0x20000100).set(2, 0x44414444).str(2, 0, 4).set(3, 0x1000).lsls(4, 3, 16)
  p.at('loop').adds(7, 1).ldr(5, 1, 0).cmp(5, 0).beq('low').str(3, 0, 0x10).b('loop').at('low').str(4, 0, 0x10).b('loop')
  const board = new Board(p.image(BASE)), hold = value => board.machine.core.write32(0x20000100, value)
  return { board, hold, count: () => board.machine.core.r[7], runs() { const before = this.count(); board.run(0.001); return this.count() !== before } }
}

test('the chip runs while the button, the program\'s pin or a charger gives it power, and stops when the last of them goes', () => {
  const t = counting()
  t.board.button(true); assert.equal(t.runs(), true)
  t.hold(1); assert.equal(t.runs(), true); assert.equal(t.board.powered, true)
  t.board.button(false); assert.equal(t.runs(), true)
  t.board.charger(true); t.hold(0); assert.equal(t.runs(), true); assert.equal(t.board.powered, false)   // the charger is left
  t.board.button(true); t.board.charger(false); assert.equal(t.runs(), true)                              // the button is left
  t.board.button(false); assert.equal(t.runs(), true); t.board.run(0.02); assert.equal(t.board.off, true)       // it runs on for the supply's reserve, 20 ms
  const time = t.board.time
  assert.equal(t.runs(), false); assert.ok(Math.abs(t.board.time - time - 0.001) < 1e-6)                 // time passes all the same
  t.board.button(true); t.board.charger(true); assert.equal(t.runs(), false)                              // a new life needs a new Board
})

test('a program that lets go of its pin stops there, with nothing more run', () => {
  const t = counting()
  t.board.button(true); t.hold(1); t.board.run(0.001); t.board.button(false); t.board.run(0.001); assert.equal(t.board.off, false)
  t.hold(0); t.board.run(0.001); assert.equal(t.board.off, false); t.board.run(0.02); assert.equal(t.board.off, true); assert.equal(t.runs(), false)
})

test('power that comes back within the reserve fills it again: the next loss has the whole 20 ms', () => {
  const t = counting()
  t.board.button(true); t.board.run(0.001); t.board.button(false); t.board.run(0.015)
  t.board.button(true); t.board.run(0.002); t.board.button(false)
  t.board.run(0.019); assert.equal(t.board.off, false)      // 36 ms after the first loss, 19 after the second
  t.board.run(0.002); assert.equal(t.board.off, true)
})

test('a button let go before the program holds the power: the wheel does not come on', { skip }, () => {
  const board = new Board(prepared(files.at(-1)).flash)
  board.button(true); board.run(0.3); board.button(false); board.run(0.021); assert.equal(board.off, true)
  board.run(3); assert.equal(board.powered, false)
})

test('every version: switched off with the button it stops for good, with the motor off and its flash written, and comes on again from that flash', { skip }, async () => {
  for (const r of await each(JOBS, 'switchedOff')) {
    assert.deepEqual([r.version, r.on, r.pressed], [r.version, { powered: true, driven: true, off: false }, { powered: true, off: false }])
    assert.ok(r.gone.time > 7 && r.gone.time < 12, `${r.version}: off at ${r.gone.time} s`)
    assert.deepEqual([r.version, r.gone.driven, r.gone.busy], [r.version, false, 0])
    assert.deepEqual([r.version, r.after.still, r.after.fallen, r.after.flash, r.after.off], [r.version, true, true, true, true])
    assert.ok(Math.abs(r.after.passed - 2) < 1e-6, `${r.after.passed} s passed`)
    assert.deepEqual([r.version, r.next], [r.version, { powered: true, off: false, stopped: null }])
    // so nothing is lost by stopping there: with its power left on, the program writes nothing, drives nothing and does not hold the power again
    assert.deepEqual([r.version, r.kept], [r.version, { time: r.gone.time, held: 0, drove: 0, flash: true }])
  }
})

test('KingSong\'s display on its own chip loses its power together with the controller, and shows nothing', { skip: skip || noDisplays }, () => {
  const board = new Board(prepared(files.at(-1)).flash), rig = new Rig(); rig.add(board.machine)
  const real = attach(rig, board, displayImage(displays.at(-1))), { core } = real.machine
  board.hall(1, 0, 1); board.button(true); rig.run(1.5); board.button(false); rig.run(2.5)
  assert.equal(real.picture().supply, true)
  board.button(true); rig.run(3); board.button(false); while (!board.off && rig.seconds < 15) rig.run(0.05)
  assert.equal(board.off, true)
  const at = [core.r[15], real.machine.strips.map(s => s.frames).join()]
  rig.run(1)
  assert.deepEqual([core.r[15], real.machine.strips.map(s => s.frames).join()], at)
  assert.equal(real.picture().supply, false); assert.ok(real.picture().rows.every(row => row === 0))
})

// Read in a trace of pin A12, all 20 versions: held from off, the program takes A12 at 0.55 s, lets go of it while the button
// is still held (2.1 s in 2.55), and takes it again 12 ms after the button's release
test('a long press from off: the wheel is on after the button is let go', { skip }, () => {
  const board = new Board(factory(new Uint8Array(image(files.findLast(f => f.includes('_v255')) ?? files.at(-1)))).flash)
  board.hall(1, 0, 1)
  board.button(true); board.run(4)
  assert.equal(board.powered, false)                 // the program has let go of A12, and the button alone feeds the chip
  board.button(false); board.run(1)
  assert.equal(board.off, false); assert.equal(board.powered, true)
})
