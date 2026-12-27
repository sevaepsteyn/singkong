// The memory of the emulated chips, for the Architecture panel's memory cards: the map of flash, how the programs divide RAM, and
// what a ride writes. Addresses are those of docs/controller/reference.md and docs/display/reference.md, written here by hand.
// Needs KingSong's files for all but the first. Run: node --test sim/web/test/memory.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Worker } from 'node:worker_threads'
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { join } from 'node:path'
import { files, skip, image, ROOT } from '../../engine/test/versions.js'
import { prepared } from '../../engine/test/made.js'
import { Board } from '../../engine/board.js'
import { Memories, regions, layout, holds, depth, BASES, RAM, START, PAGE } from '../memory.js'
import { FlashView, RamView, history, full, ago, inRam } from '../memoryview.js'
import { PROGRAMS, Store } from '../store.js'
import { wind } from '../odometer.js'
import { SETTINGS } from '../settings.js'

const newest = files.at(-1), at = (map, id) => map.find(part => part.id === id), page = address => (address - START) / PAGE

test('flash: the parts follow each other without a gap, make up 256 KB, and lie where the docs say', () => {
  for (const [kind, length] of [['controller', 94720], ['controller', 97792], ['display', 28236]]) {
    const map = regions(kind, length); let next = 0x08000000
    for (const part of map) { assert.equal(part.first, next, part.id); assert.ok(part.size > 0 && part.size % 0x800 === 0, part.id); next += part.size }
    assert.equal(next, 0x08040000)
    assert.equal(at(map, 'program').first, BASES[kind]); assert.ok(at(map, 'program').size >= length)
  }
  const first = Object.fromEntries(regions('controller', 94720).map(part => [part.id, part.first]))
  assert.deepEqual([first.hours, first.values, first.settings, first.settings2, first.mark, first.odometer, first.odometer2], [0x0803A000, 0x0803B000, 0x0803C000, 0x0803C800, 0x0803D000, 0x0803E000, 0x0803F000])
  const display = Object.fromEntries(regions('display', 28236).map(part => [part.id, part.first]))
  assert.deepEqual([display.program, display.colours, display.mark], [0x08004000, 0x0803C000, 0x0803D000])
})

test('RAM: in every controller and display file the values, the cleared part and the stack end where the program puts its stack', { skip }, () => {
  const folder = join(ROOT, 'firmware/display'), screens = existsSync(folder) ? readdirSync(folder).filter(f => f.endsWith('.bin')).map(f => readFileSync(join(folder, f))) : []
  for (const [bytes, kind] of [...files.map(f => [image(f), 'controller']), ...screens.map(b => [b, 'display'])]) {
    const { values, cleared, top, start } = layout(bytes, BASES[kind])
    assert.equal(RAM + values + cleared, top); assert.ok(start > BASES[kind] && start < BASES[kind] + bytes.length)
  }
  // 2.55's own numbers, from its first two words and the linker's table
  assert.deepEqual(layout(image(newest), BASES.controller), { values: 0xA00, cleared: 0x8418, top: 0x20008E18, start: 0x0800820C })
})

test('a ride: switching on saves no settings, a changed one is counted on both copies, and the page\'s own odometer is marked as its own', { skip }, () => {
  const file = newest, program = image(file), memories = new Memories(program); let ridden = 0
  const board = new Board(prepared(file).flash), run = seconds => { board.run(seconds); ridden += seconds }
  memories.attach({ controller: board.machine }, () => ridden); board.hall(1, 0, 1)
  const look = () => memories.look(ridden)[0], told = (data, id) => at(data.map, id).now
  let data = look()
  assert.equal(history(data, 0x0803C000, PAGE), 'Not written in this ride'); assert.equal(told(data, 'settings'), 'The two copies are the same')
  assert.equal(told(data, 'mark'), 'Empty: no update was started'); assert.equal(told(data, 'boot'), 'Empty'); assert.match(told(data, 'values'), /^9 numbers in the first page$/)
  assert.ok(full(data, BASES.controller, at(data.map, 'program').size) > 0.8); assert.equal(full(data, START, 0x8000), 0)
  board.button(true); run(1.5); board.button(false); run(1); data = look()
  assert.deepEqual([data.writes[page(0x0803C000)], data.erases[page(0x0803C000)]], [0, 0], 'switching on saves no settings')
  assert.equal(data.ram.named.length, 4); assert.deepEqual(data.ram.named.map(([, address]) => address), [0x20003128, 0x2000312C, 0x20003130, 0x20003138])
  const counters = new Store(program).counters(board); assert.equal(data.ram.named[0][2], `${counters.odometer} m`); assert.equal(data.ram.named[3][2], `${counters.all} s`)
  assert.ok(data.ram.stack > 0 && data.ram.stack < 0x1000)
  // idle time to 30 minutes, 1,800 s: command 3F, as the panel sends it
  board.phone([0xAA, 0x55, 1, 0, 1800 & 0xFF, 1800 >> 8, ...Array(10).fill(0), 0x3F, 0x14, 0x5A, 0x5A]); run(1.5); data = look()
  for (const first of [0x0803C000, 0x0803C800]) assert.deepEqual([data.writes[page(first)], data.erases[page(first)]], [136, 1], 'one erase, and 272 bytes two at a time')
  assert.match(history(data, 0x0803C000, PAGE), /^136 writes, 1 erase, last /)
  assert.equal(wind(board, 1_234_000), true); memories.wound(ridden); data = look()
  assert.match(told(data, 'odometer'), /^1 record in the first page, the last 1234\.00 km$/); assert.match(history(data, 0x0803E000, 0x1000), /by this page$/)
  assert.doesNotMatch(history(data, 0x0803C000, PAGE), /by this page/)
})

test('counts go on over a power-off; a chip without memory to look at yet is left out', { skip }, () => {
  const memories = new Memories(image(newest)), { flash } = prepared(newest); let time = 1
  assert.deepEqual(memories.look(0), [])
  for (let life = 0; life < 2; life++) { const board = new Board(flash); memories.attach({ controller: board.machine, display: null }, () => time); board.hall(1, 0, 1); board.button(true); board.run(1.5); time++ }
  // each start clears the empty page of the odometer's second pair once (run: docs/controller/reference.md, "Chip")
  assert.equal(memories.look(9)[0].erases[page(0x0803F800)], 2)
})

test('the stack: as deep as the deepest place that is not 0, and no look past a long stretch of 0', () => {
  const words = new Map([[0x20000FF0, 5], [0x20000F80, 7], [0x20000100, 9]]), core = { read32: a => words.get(a) ?? 0 }
  assert.equal(depth(core, 0x20001000), 0x80); assert.equal(depth({ read32: () => 0 }, 0x20001000), 0)
})

test('words: how long ago, and a damaged odometer record is said so', () => {
  assert.deepEqual([ago(0.2), ago(12.4), ago(180)], ['just now', '12 s ago', '3 min ago'])
  const bytes = new Uint8Array(0x1000).fill(0xFF); bytes.set([0, 0]); bytes.set([15, 0, 0, 0, 1], 4)
  const view = new DataView(bytes.buffer), core = { read8: a => view.getUint8(a), read16: a => view.getUint16(a, true), read32: a => view.getUint32(a, true) }
  assert.equal(holds('odometer', 0, core), '1 record in the first page, the last damaged')
  assert.equal(Object.keys(PROGRAMS).length, 20)
})

test('the worker sends it only while a card is open, and marks an odometer that the page has set', { skip, timeout: 60_000 }, async t => {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50 } }), told = []; let state = null, check = null
  t.after(() => worker.terminate())
  worker.on('message', data => { if (data.state) state = data.state; if (data.memory) told.push(data.memory); check?.() })
  const failed = new Promise((_, fail) => worker.on('error', fail)), wait = met => Promise.race([failed, new Promise(done => { check = () => { if (met()) { check = null; done() } }; check() })])
  worker.postMessage({ firmware: new Uint8Array(image(newest)), rider: { mass: 80, height: 1.75 } })
  await wait(() => state?.time > 2); assert.equal(told.length, 0)
  worker.postMessage({ memory: true }); await wait(() => told.length > 2)
  assert.deepEqual(told[0].map(chip => chip.kind), ['controller', 'external']); assert.equal(at(told[0][0].map, 'odometer').now, '1 record in the first page, the last 0.00 km')
  worker.postMessage({ odometer: 5_000 }); await wait(() => at(told.at(-1)[0].map, 'odometer').now.endsWith('5.00 km'))
  assert.match(history(told.at(-1)[0], 0x0803E000, 0x1000), /^Changed, last .*, by this page$/)
  worker.postMessage({ memory: false }); let from = state.time; await wait(() => state.time > from + 0.5); const count = told.length
  from = state.time; await wait(() => state.time > from + 2); assert.equal(told.length, count, 'closed: nothing more is sent')
})

// As much of a browser's page as the cards' contents use
class Element {
  constructor(page) { const set = new Set(); Object.assign(this, { ownerDocument: page, children: [], style: {}, own: '', className: '', classList: { toggle: (name, on) => on ? set.add(name) : set.delete(name), contains: name => set.has(name) } }) }
  append(child) { this.children.push(child) }
  replaceChildren(...children) { this.children = children; this.own = '' }
  setAttribute() {}
  addEventListener() {}
  get firstChild() { return this.children[0] }
  get lastChild() { return this.children.at(-1) }
  set textContent(text) { this.own = text; this.children = [] }
  get textContent() { return [this.own, ...this.children.map(c => c.textContent)].filter(Boolean).join(' ') }
  all(kind) { return [...this.className.split(' ').includes(kind) ? [this] : [], ...this.children.flatMap(c => c.all(kind))] }
}
const sheet = { createElement: () => new Element(sheet) }

test('two cards: flash has the pages, the writes and what is kept elsewhere; RAM has its squares, the stack and the live values', { skip }, () => {
  const board = new Board(prepared(newest).flash), memories = new Memories(image(newest)); let time = 0
  memories.attach({ controller: board.machine }, () => time)
  const flash = new FlashView(sheet), ram = new RamView(sheet), show = () => { const [data] = memories.look(time); flash.show(data, 'The browser keeps 1 made chip.'); ram.show(data, ''); return data }
  show(); assert.match(ram.element.textContent, /not been switched on in this ride/); assert.equal(ram.element.all('c1').length, 0)
  board.hall(1, 0, 1); board.button(true); board.run(1.5); board.button(false); board.run(1); time = 2.5; const data = show()
  assert.equal(flash.element.all('pages')[0].children.length, 128); assert.equal(flash.element.all('parts')[0].children.length, 12)
  for (const words of [/Bootloader/, /Odometer/, /Not written in this ride/, /1 erase, last/, /The browser keeps 1 made chip/, /External flash/, /Battery packs/]) assert.match(flash.element.textContent, words)
  assert.doesNotMatch(flash.element.textContent, /stack|Trip/)
  assert.equal(ram.element.all('cells')[0].children.length, Math.ceil(0x8E18 / 0x100) + 1)      // a square for every 256 bytes up to 20008E18, and the key under them
  for (const words of [/35\.5 KB/, /20008E18/, /Odometer/, /Trip/, /Switched on for/]) assert.match(ram.element.textContent, words)
  assert.doesNotMatch(ram.element.textContent, /Bootloader|made chip|not been switched on|is off/); assert.match(data.ram.cells, /[12]/)
  // which settings of the Wheel settings panel lie where: each by its name in RAM, and in flash that it is the saved copy
  for (const { name } of SETTINGS) assert.ok(ram.element.textContent.includes(name), name)
  for (const words of [/200031BC/, /200003AC/, /command on serial line 1/]) assert.match(ram.element.textContent, words)
  assert.match(flash.element.textContent, /Wheel settings panel reads this copy while the wheel is off/); assert.match(flash.element.textContent, /headlight's mode and flashing are not kept/)
  board.machine.cut(); show(); assert.match(ram.element.textContent, /The chip is off/)
})

test('settings in RAM: the three that came with 2.54 are named only there, and a program that is not known names none', () => {
  const names = version => inRam(version).flatMap(([, list]) => list)
  assert.equal(names('2.55').length, SETTINGS.length); assert.deepEqual(SETTINGS.map(s => s.name).filter(name => !names('2.53').includes(name)), ['Pedal strength', 'Acceleration assist', 'Tilt-back by motor load'])
  assert.deepEqual(inRam(null), [])
})
