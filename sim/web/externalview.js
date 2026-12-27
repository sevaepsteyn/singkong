// Draws what is in the external flash into its card of the Architecture panel: what the chip is, a map of its 64 KB blocks, the ride
// log and the event log as tables. The figures come from the worker (external.js), twice a second while the card is open.
import { BLOCK } from './external.js'
import { KINDS } from '../engine/ridelog.js'

const n = value => value.toLocaleString('en-US'), many = (count, word) => `${n(count)} ${word}${count === 1 ? '' : 's'}`
const address = value => value.toString(16).toUpperCase().padStart(6, '0')

// A time of the wheel's clock, in words: the day and the time as the clock was set, in no time zone
export const when = seconds => new Date(seconds * 1000).toISOString().slice(0, 19).replace('T', ' ')
// How long, in words
export const lasted = seconds => seconds < 0 ? 'clock set back' : seconds < 90 ? `${seconds} s` : seconds < 5400 ? `${Math.round(seconds / 60)} min` : `${(seconds / 3600).toFixed(1)} h`

// The columns of the two tables: a heading, and the text for one record
export const RIDES = [
  ['Switched on', r => when(r.start)], ['On for', r => lasted(r.end - r.start)], ['Distance', r => `${r.trip.toFixed(1)} km`], ['Odometer', r => `${(r.odometer / 1000).toFixed(1)} km`],
  ['Fastest, average', r => `${r.fastest}, ${r.average} km/h`], ['Battery: start, end, lowest', r => `${r.volts.start}, ${r.volts.end}, ${r.volts.lowest} V`], ['Most current, power', r => `${r.amps} A, ${n(r.power)} W`],
  ['Hottest: electronics, motor, battery', r => `${r.electronics.highest}, ${r.motor}, ${r.battery} °C`], ['Energy', r => `${n(r.energy.net)} Wh`],
]
export const EVENTS = [
  ['Time', e => when(e.time)], ['Event', e => KINDS[e.kind] ?? `Kind ${address(e.kind).slice(4)}`], ['Speed', e => `${e.kmh.toFixed(1)} km/h`], ['Battery', e => `${e.volts.toFixed(1)} V, ${e.amps.toFixed(1)} A`],
  ['Motor drive', e => `${Math.round(e.drive)} %`], ['Pitch, roll', e => `${e.pitch.toFixed(1)}, ${e.roll.toFixed(1)}°`], ['Electronics, motor', e => `${e.electronics}, ${e.motorTemperature} °C`],
]

export class LogView {
  #parts = null
  #key = ''

  // home: the document that makes the elements
  constructor(home) { this.element = home.createElement('div'); this.element.className = 'memory'; this.element.textContent = 'Reading the chip…' }

  #add(parent, name, kind, text = '') { const element = this.element.ownerDocument.createElement(name); element.className = kind; element.textContent = text; parent.append(element); return element }
  #put(element, text) { if (element.textContent !== text) element.textContent = text }

  // The parts of the card that stay
  #build(data) {
    const { element: root } = this, add = (...a) => this.#add(...a)
    root.replaceChildren()
    add(root, 'h3', '', `${data.size / 0x100000} MB, a made-up part of a likely kind`)
    const facts = add(root, 'p', 'now')
    // the logs first: they are what the chip is for
    const table = columns => { const title = add(root, 'h3', ''), frame = add(root, 'div', 'log'), whole = add(frame, 'table', ''), row = add(add(whole, 'thead', ''), 'tr', ''); for (const [name] of columns) add(row, 'th', '', name); return { title, frame, body: add(whole, 'tbody', ''), columns } }
    const logs = { rides: table(RIDES), events: table(EVENTS) }
    add(root, 'p', 'under', 'Times are by the wheel\'s own clock. A phone app sets it; until then it starts at 2015-01-14 17:42:55, here at each switch-on.')
    add(root, 'h3', '', 'What is where'); const pages = add(root, 'div', 'map pages')
    pages.setAttribute('role', 'img'); pages.setAttribute('aria-label', 'A map of the external flash: one square for each block of 64 KB. The list below says the same')
    const squares = data.used.map((_, k) => { const part = data.map.find(p => k * BLOCK < p.first + p.size), square = add(pages, 'i', `r-${part.id}`); add(square, 'b', ''); return square })
    add(root, 'p', 'under', 'Each square is a block of 64 KB, filled as far as it is used.')
    const list = add(root, 'ul', 'parts')
    for (const part of data.map) {
      const row = add(list, 'li', ''), head = add(row, 'div', 'head')
      add(head, 'i', `r-${part.id}`); add(head, 'b', '', part.name); add(head, 'code', '', address(part.first)); add(head, 'span', '', `${n(part.size / 1024)} KB`)
      if (part.what) add(row, 'p', '', part.what)
    }
    this.#parts = { facts, squares, ...logs }
  }

  // Write one table out again
  #rows({ title, frame, body, columns }, records, text) {
    this.#put(title, text); frame.hidden = !records.length; body.replaceChildren()
    for (const record of records) { const row = this.#add(body, 'tr', ''); for (const [, say] of columns) this.#add(row, 'td', '', say(record)) }
  }

  // Show these figures: what look() of external.js gave
  show(data) {
    if (!this.#parts) this.#build(data)
    const { facts, squares, rides, events } = this.#parts, { counts, totals } = data
    this.#put(facts, `In this ride: ${many(counts.reads, 'read')}, ${many(counts.programs, 'write')}, ${many(counts.erases, 'erase')} of 64 KB${data.busy ? ' · busy' : ''}`)
    squares.forEach((square, k) => { const height = `${data.used[k] ? Math.max(12, Math.round(data.used[k] / BLOCK * 100)) : 0}%`; if (square.firstChild.style.height !== height) square.firstChild.style.height = height })
    // the tables are written out again only when a log has changed
    const key = JSON.stringify([totals, data.rides[0], data.events[0]])
    if (key === this.#key) return
    this.#key = key
    this.#rows(rides, data.rides, totals.rides ? `Ride log: ${many(totals.rides, 'record')}, newest first` : 'Ride log: empty. The program writes a record when the wheel is switched off')
    this.#rows(events, data.events, totals.events ? `Event log: ${many(totals.events, 'event')}, newest first${totals.states ? `, and ${many(totals.states, 'record')} of the state just before a cut-off` : ''}` : 'Event log: empty. An event is written about 27 seconds after it, or at the switch-off')
  }
}
