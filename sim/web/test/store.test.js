// The settings read from the chip's memory (store.js), against the program's own answers to a phone, in all 20 controller versions; and
// commands put on serial line 1 while nothing answers the program's question for the Bluetooth module's name.
// Needs the controller files; takes about a minute. Run: node --test sim/web/test/store.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { files, chosen, skip, image, each } from '../../engine/test/versions.js'
import { Store, PROGRAMS, crc32 } from '../store.js'
import { SETTINGS, same } from '../settings.js'
import { CHANGES, wheel } from './settings-wheel.js'
import { prepared } from '../../engine/test/made.js'
import { Board } from '../../engine/board.js'

const NEWER = ['strength', 'assist', 'load']           // from 2.54 on

test('the checksum is the one of zip files', () => {
  assert.equal(crc32([...'123456789'].map(c => c.charCodeAt(0))), 0xCBF43926)      // the check value published with CRC-32
})

test('a program that is not one of the 20 is not read at all, nor is one changed in a single byte', { skip }, () => {
  assert.deepEqual([Object.keys(PROGRAMS).length, files.every(f => new Store(image(f)).known)], [20, true])
  const changed = new Uint8Array(image(files[0])); changed[1000] ^= 1
  for (const bytes of [new Uint8Array(100), changed]) { const store = new Store(bytes); assert.deepEqual([store.known, store.version, store.read(null)], [false, null, null]) }
})

test('nothing is read before the program has loaded its settings; a factory reset is seen, though the panel did not ask for it', { skip }, () => {
  const w = wheel(), fresh = { ...w.has }
  w.send(SETTINGS.find(s => s.id === 'idle').write(30, w.has)); w.run(0.2); assert.equal(w.has.idle, 30)
  w.board.phone([0xAA, 0x55, ...Array(14).fill(0), 0x66, 0x14, 0x5A, 0x5A]); w.run(0.5)
  assert.deepEqual(w.has, fresh)
  // 5D locks, 41 sets a connection password: as docs/bluetooth-feasibility.md, section 10, found in flash
  w.board.phone([0xAA, 0x55, 1, ...Array(13).fill(0), 0x5D, 0x14, 0x5A, 0x5A]); w.run(0.2)
  w.board.phone([0xAA, 0x55, 0x31, 0x32, 0x33, 0x34, ...Array(10).fill(0), 0x41, 0x14, 0x5A, 0x5A]); w.run(0.2)
  assert.deepEqual([fresh.lock, fresh.password, w.has.lock, w.has.password], [0, false, 1, true])
  const core = w.board.machine.core, blank = { powered: true, machine: { core: { read16: a => a < 0x20000000 ? core.read16(a) : 0, read32: () => 0, read8: () => 0 } } }
  assert.equal(w.store.read(blank), null)
})

test('all 20 versions: a made chip that was never switched on again has settings in flash to show', { skip, timeout: chosen.length > 1 ? 900_000 : 60_000 }, () => {
  for (const f of chosen) { const has = new Store(image(f)).read(new Board(prepared(f).flash)); assert.deepEqual([f, has?.limit, has?.alarm1, has?.headlight], [f, 20, 18, undefined]) }
})

test('all 20 versions: memory says what the program answers, before and after every change, and commands are taken with nothing on the line', { skip, timeout: chosen.length > 1 ? 900_000 : 60_000 }, async () => {
  for (const r of await each(new URL('./settings-wheel.js', import.meta.url), 'settle')) {
    const has = id => r.version >= '2.54' || !NEWER.includes(id)
    assert.deepEqual(r.taken, r.taken.map(() => true), `${r.version}: a command close to the question for the module's name was lost`)
    assert.equal(r.others, 0, `${r.version}: the line had something besides the question and the answers`)
    for (const [when, all] of Object.entries({ before: r.before, after: r.after })) for (const [id, [answered, read]] of Object.entries(all)) {
      if (!has(id)) assert.deepEqual([answered, read], [null, null], `${r.version}: ${id}, which it does not have`)
      else assert.ok(answered !== null && same(answered, read), `${r.version}, ${when}: ${id}: answered ${answered}, read ${read}`)
    }
    for (const [id, value] of Object.entries(CHANGES)) if (has(id)) assert.ok(same(r.after[id][1], value), `${r.version}: ${id} is ${r.after[id][1]}, wanted ${value}`)
    // switched off: what flash kept, without the two that the program does not keep
    for (const [id, value] of Object.entries(CHANGES)) assert.ok(same(r.off[id], has(id) && !['headlight', 'flash'].includes(id) ? value : undefined), `${r.version}, off: ${id} is ${r.off[id]}`)
  }
})
