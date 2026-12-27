// The external flash's card in the Architecture panel: the map's parts, what is told of the two logs, and how it is written out.
// The card's test needs no firmware: the records are put on the chip by hand, in the layout of docs/controller/reference.md.
// Run: node --test sim/web/test/external.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { Clock } from '../../engine/clock.js'
import { ExternalFlash } from '../../engine/extflash.js'
import { look, parts } from '../external.js'
import { LogView, when, lasted } from '../externalview.js'

// As much of a browser's page as the card uses
class Element {
  constructor(page) { Object.assign(this, { ownerDocument: page, children: [], style: {}, own: '', className: '' }) }
  append(child) { this.children.push(child) }
  replaceChildren(...children) { this.children = children; this.own = '' }
  setAttribute() {}
  get firstChild() { return this.children[0] }
  set textContent(text) { this.own = text; this.children = [] }
  get textContent() { return [this.own, ...this.children.map(c => c.textContent)].filter(Boolean).join(' ') }
  all(kind) { return [...this.className.split(' ').includes(kind) ? [this] : [], ...this.children.flatMap(c => c.all(kind))] }
}
const sheet = { createElement: () => new Element(sheet) }

const counts = { externalReads: 34, externalPrograms: 2, externalErases: 0 }
// A chip with these bytes at these addresses
function chip(writes = []) {
  const clock = new Clock(), flash = new ExternalFlash({ clock, hz: 72e6 }), send = bytes => { flash.select(0); for (const b of bytes) flash.exchange(b); flash.select(1) }
  for (const [address, bytes] of writes) { send([6]); send([2, address >> 16, address >> 8 & 255, address & 255, ...bytes]); clock.advance(clock.now + 72e3) }
  return flash
}
const u32 = v => [v & 255, v >> 8 & 255, v >> 16 & 255, v >>> 24], u16 = v => [v & 255, v >> 8 & 255], MARK = u32(0x01451090)
const START = Date.UTC(2026, 11, 27, 9, 0, 0) / 1000
// switched on for 30 minutes: 80 V to 74 V, 38 km/h, 12.3 km
const RIDE = [...MARK, ...u32(START + 1800), 0xF0, ...u32(START), 80, 74, 20, 55, 0, ...u16(2100), 38, 24, 29, ...u32(456_789), ...u16(123), ...u16(310), 0, 70, 81, 48, 31, ...u16(330), ...u16(20)]
const event = (kind, at, kmh) => [...MARK, ...u32(at), kind, 3, 4, 4, 0, 0, 0, 0, 0, 0, ...u16(7950), ...u16(1234), ...u16(kmh * 10), ...u16(15000), ...u16(900), ...u16(-25 & 0xFFFF), ...u16(31), 0, 0, 41, 39, 0, 0, 1]

test('the parts follow each other without a gap and make up the whole chip', () => {
  let next = 0
  for (const part of parts(0x800000)) { assert.equal(part.first, next, part.id); assert.ok(part.size > 0); next += part.size }
  assert.equal(next, 0x800000)
})

test('an empty chip says so of both logs; a chip with records shows them newest first, in a rider\'s units', () => {
  const view = new LogView(sheet)
  view.show(look(chip(), { ...counts, externalPrograms: 0 }))
  assert.equal(view.element.all('pages')[0].children.length, 128)
  for (const words of [/34 reads, 0 writes, 0 erases/, /Ride log: empty/, /Event log: empty/, /400000/]) assert.match(view.element.textContent, words)
  const data = look(chip([[0x400000, RIDE], [0, event(1, START, 0)], [64, event(0, START + 5, 30)], [128, event(0xE0, START + 9, 21.5)]]), counts)
  assert.deepEqual([data.used[0], data.used[0x40], data.used[0x20]], [192, 64, 0])
  view.show(data); const text = view.element.textContent
  for (const words of [/Ride log: 1 record,/, /2026-12-27 09:00:00/, /30 min/, /12\.3 km/, /456\.8 km/, /38, 24 km\/h/, /80, 74, 70 V/, /29 A, 2,100 W/, /55, 48, 31 °C/, /310 Wh/,
    /Event log: 2 events, newest first, and 1 records? of the state/, /Motor cut off.*21\.5 km\/h.*79\.5 V, 12\.3 A.*50 %.*3\.1, -2\.5°.*41, 39 °C.*Switched on/]) assert.match(text, words)
})

test('words: the clock\'s time as it was set, and how long', () => {
  assert.equal(when(Date.UTC(2015, 0, 14, 17, 42, 55) / 1000), '2015-01-14 17:42:55')
  assert.deepEqual([lasted(12), lasted(600), lasted(9000), lasted(-3)], ['12 s', '10 min', '2.5 h', 'clock set back'])
})
