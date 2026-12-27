// Draws the memory of an emulated chip into its two cards of the Architecture panel: flash as a map of its pages with a list of what is
// in it, and RAM as a map of small squares. The figures come from the worker (memory.js), twice a second while such a card is open.
// Every page of flash is a square of its own at any size, so there is nothing to zoom into: a card in a larger window has larger squares.
import { START, PAGE, RAM, CELL, hex } from './memory.js'
import { GROUPS, SETTINGS } from './settings.js'
import { held } from './store.js'

const FRESH = 1.5                                    // seconds that a page stays marked after it was written
const kb = bytes => `${(bytes / 1024).toLocaleString('en-US', { maximumFractionDigits: 1 })} KB`

// What is stored outside the controller's chip: nothing of it is read from the simulator, so it is said once and stays
const OUTSIDE = [
  ['External flash', 'A separate chip that holds the ride log and the event log. Its own card opens at its box, beside the display.'],
  ["Display's chip", 'Holds its own firmware. Version 1.13 saves nothing else. Its own Flash card opens on its chip while the display firmware runs.'],
  ['Battery packs', "A real pack keeps its settings in its own chip. The emulated packs keep nothing."],
]

// The settings of the Wheel settings panel that this version holds in RAM, by the panel's own groups and names: [group, names]
export function inRam(version) {
  const ids = version ? held(version) : []
  return GROUPS.map(group => [group, SETTINGS.filter(s => s.group === group && ids.includes(s.id)).map(s => s.name)]).filter(([, names]) => names.length)
}

// How long ago, in words
export const ago = seconds => seconds < 1 ? 'just now' : seconds < 90 ? `${Math.round(seconds)} s ago` : `${Math.round(seconds / 60)} min ago`

// What happened to a run of pages in this ride. data: one chip of Memories.look()
export function history(data, first, size) {
  const from = (first - START) / PAGE, to = from + size / PAGE, part = list => list.slice(from, to), total = list => part(list).reduce((a, b) => a + b, 0)
  const last = Math.max(...part(data.last).map(v => v ?? -1)), writes = total(data.writes), erases = total(data.erases)
  if (last < 0) return 'Not written in this ride'
  const by = part(data.byPage).some(Boolean), some = (n, word) => n ? `${n.toLocaleString('en-US')} ${word}${n > 1 ? 's' : ''}` : ''
  return `${[some(writes, 'write'), some(erases, 'erase')].filter(Boolean).join(', ') || 'Changed'}, last ${ago(data.time - last)}${by ? ', by this page' : ''}`
}

// How full a run of pages is, from 0 to 1
export const full = (data, first, size) => data.used.slice((first - START) / PAGE, (first - START + size) / PAGE).reduce((a, b) => a + b, 0) / size

// What both cards share: the element, and building it anew for each program
class View {
  #built = null
  data = null; kept = ''

  // home: the document that makes the elements
  constructor(home) { this.element = home.createElement('div'); this.element.className = 'memory'; this.element.textContent = 'Reading the chip…' }

  add(parent, name, kind, text = '') { const element = this.element.ownerDocument.createElement(name); element.className = kind; element.textContent = text; parent.append(element); return element }
  put(element, text) { if (element.textContent !== text) element.textContent = text }

  // Show these figures: one chip of Memories.look(). kept: a sentence on the chip that this browser keeps
  show(data, kept = '') {
    const key = `${data.kind} ${data.length} ${data.ram.cells.length} ${data.ram.version}`
    this.data = data; this.kept = kept
    if (this.#built !== key) { this.#built = key; this.element.replaceChildren(); this.build() }
    this.fill()
  }
}

// Flash: its pages, what is kept where, what was written in this ride, and what is kept elsewhere
export class FlashView extends View {
  #pointed = null; #parts

  build() {
    const { data, element: root } = this, add = (...a) => this.add(...a)
    const title = add(root, 'h3', ''), pages = add(root, 'div', 'map pages'), under = add(root, 'p', 'under')
    pages.setAttribute('role', 'img'); pages.setAttribute('aria-label', 'A map of flash: one square for each page of 2 KB. The list below says the same')
    const where = page => data.map.find(part => START + page * PAGE < part.first + part.size)
    const squares = data.used.map((_, page) => { const square = add(pages, 'i', `r-${where(page).id}`); add(square, 'b', ''); return square })
    const list = add(root, 'ul', 'parts'), rows = data.map.map(part => {
      const row = add(list, 'li', ''), head = add(row, 'div', 'head'); add(head, 'i', `r-${part.id}`); add(head, 'b', '', part.name); add(head, 'code', '', hex(part.first)); add(head, 'span', '', kb(part.size))
      const now = add(row, 'p', 'now'); add(row, 'p', '', part.what)
      const over = on => { for (let page = (part.first - START) / PAGE; page < (part.first + part.size - START) / PAGE; page++) squares[page].classList.toggle('over', on) }
      row.addEventListener('pointerenter', () => over(true)); row.addEventListener('pointerleave', () => over(false))
      return now
    })
    pages.addEventListener('pointerover', event => { const page = squares.indexOf(event.target.closest('.pages > i')); if (page >= 0) { this.#pointed = page; this.#under() } })
    pages.addEventListener('pointerleave', () => { this.#pointed = null; this.#under() })
    let kept = null
    if (data.kind === 'controller') {
      add(root, 'h3', '', 'Kept elsewhere'); const others = add(root, 'ul', '')
      const row = (name, what) => { const row = add(others, 'li', ''); add(row, 'b', '', name); return add(row, 'p', '', what) }
      kept = row('This browser', ''); for (const [name, what] of OUTSIDE) row(name, what)
    }
    this.#parts = { title, under, squares, rows, kept }; this.#pointed = null
  }

  // The line under the map: the page that is pointed at
  #under() {
    const { data } = this, first = START + this.#pointed * PAGE, part = data.map.find(p => first < p.first + p.size)
    this.put(this.#parts.under, this.#pointed === null ? 'Each square is a page of 2 KB, filled as far as it is used. Its edge lights when it is written.'
      : `${hex(first)} · ${part.name} · ${Math.round(full(data, first, PAGE) * 100)} % used · ${history(data, first, PAGE)}`)
  }

  fill() {
    const { data } = this, { title, squares, rows, kept } = this.#parts
    this.put(title, `The program ${kb(data.length)}, saved things and room, in ${kb(data.used.length * PAGE)}`)
    squares.forEach((square, page) => {
      // a few bytes in a page are drawn as an eighth, or they would not be seen
      const height = `${data.used[page] ? Math.max(12, Math.round(data.used[page] / PAGE * 100)) : 0}%`, fresh = data.last[page] !== null && data.time - data.last[page] < FRESH
      if (square.firstChild.style.height !== height) square.firstChild.style.height = height
      square.classList.toggle('fresh', fresh)
    })
    data.map.forEach((part, k) => this.put(rows[k], [part.now, part.id === 'program' ? `Starts at ${hex(data.ram.start)}` : '', history(data, part.first, part.size)].filter(Boolean).join(' · ')))
    this.#under()
    if (kept) this.put(kept, this.kept)
  }
}

// RAM: how much of it the program uses, what changes, how deep the stack has been, and a few values read live
const POWER = { on: '', off: 'The chip is off: this is what it held last. A real chip loses it with the power.', never: 'The chip has not been switched on in this ride: nothing is in it yet.' }
export class RamView extends View {
  #parts

  build() {
    const { data, element: root } = this, add = (...a) => this.add(...a)
    const title = add(root, 'h3', ''), power = add(root, 'p', 'now'), cells = add(root, 'div', 'map cells'), grid = [...data.ram.cells].map(() => add(cells, 'i', ''))
    cells.setAttribute('role', 'img'); cells.setAttribute('aria-label', `A map of RAM: one square for every ${CELL} bytes`)
    add(cells, 'span', 'legend', `One square for every ${CELL} bytes. Dark: still 0. Blue: in use. Yellow: changed in the last half second.`)
    const { ram: r } = data; let named = null
    if (data.kind === 'controller') {
      add(root, 'h3', '', 'Wheel settings')
      add(root, 'p', '', r.block ? `While the wheel is on, all that the Wheel settings panel shows is read from here. The program works with this copy: a block at ${hex(r.block)}, and the headlight's mode at ${hex(r.light)}. A change goes in as a command on serial line 1: the program puts it here, then saves it in flash.`
        : 'Where this program keeps the settings is not known, so the Wheel settings panel reads nothing.')
      named = add(root, 'ul', 'named')
      const list = add(root, 'ul', 'groups')
      for (const [group, names] of inRam(r.version)) { const row = add(list, 'li', ''); add(row, 'b', '', group); add(row, 'p', '', names.join(' · ')) }
    }
    this.#parts = { title, power, grid, named: named ?? add(root, 'ul', 'named'), facts: add(root, 'p', '') }
  }

  fill() {
    const { data, data: { ram: r } } = this, { title, power, grid, named, facts } = this.#parts
    this.put(title, `${kb(r.top - RAM)} in use by the program`); this.put(power, POWER[data.power])
    grid.forEach((cell, k) => { const kind = `c${r.cells[k]}`; if (cell.className !== kind) cell.className = kind })
    if (named.children.length !== r.named.length) {
      named.replaceChildren()
      for (const [name, address] of r.named) { const row = this.add(named, 'li', ''); this.add(row, 'span', '', name); this.add(row, 'code', '', hex(address)); this.add(row, 'b', '') }
    }
    r.named.forEach(([, , value], k) => this.put(named.children[k].lastChild, value))
    this.put(facts, [r.values === null ? '' : `${r.values.toLocaleString('en-US')} bytes get starting values and ${r.cleared.toLocaleString('en-US')} are set to 0 when the program starts`,
      `The main stack starts at ${hex(r.top)} and goes down${r.stack ? `; it has been at least ${r.stack} bytes deep` : ''}`].filter(Boolean).join('. ') + '.')
  }
}
