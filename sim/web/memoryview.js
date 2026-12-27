// Draws the memory of an emulated chip into its card of the Architecture panel: flash as a map of its pages, a list of what is
// in it, and RAM as a map of small squares. The figures come from the worker (memory.js), twice a second while the card is open.
// Every page of flash is a square of its own at any size, so there is nothing to zoom into: a card in a larger window has larger squares.
import { START, PAGE, RAM, CELL, hex } from './memory.js'

const FRESH = 1.5                                    // seconds that a page stays marked after it was written
const kb = bytes => `${(bytes / 1024).toLocaleString('en-US', { maximumFractionDigits: 1 })} KB`

// What is stored outside the controller's chip: nothing of it is read from the simulator, so it is said once and stays
const OUTSIDE = [
  ['Memory chip', 'Holds the ride log on a wheel. Not modelled here: no log is kept.'],
  ["Display's chip", 'Holds its own firmware. Version 1.13 saves nothing else. Open its own memory card while the display firmware runs.'],
  ['Battery packs', "A real pack keeps its settings in its own chip. The emulated packs keep nothing."],
]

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

export class MemoryView {
  #root; #parts = null; #data = null

  // home: the document that makes the elements
  constructor(home) { this.#root = home.createElement('div'); this.#root.className = 'memory'; this.#root.textContent = 'Reading the chip…' }
  get element() { return this.#root }

  #add(parent, name, kind, text = '') { const element = this.#root.ownerDocument.createElement(name); element.className = kind; element.textContent = text; parent.append(element); return element }

  // The elements for a chip with these parts, once for each program
  #build(data) {
    const root = this.#root, add = (...a) => this.#add(...a)
    root.replaceChildren()
    const flash = add(root, 'h3', ''), pages = add(root, 'div', 'map pages'), under = add(root, 'p', 'under')
    pages.setAttribute('role', 'img'); pages.setAttribute('aria-label', 'A map of flash: one square for each page of 2 KB. The list below says the same')
    const where = page => data.map.find(part => START + page * PAGE < part.first + part.size)
    const squares = data.used.map((_, page) => { const square = add(pages, 'i', `r-${where(page).id}`); add(square, 'b', ''); return square })
    const list = add(root, 'ul', 'parts'), rows = data.map.map(part => {
      const row = add(list, 'li', ''), head = add(row, 'div', 'head'); add(head, 'i', `r-${part.id}`); add(head, 'b', '', part.name); add(head, 'code', '', hex(part.first)); add(head, 'span', '', kb(part.size))
      const now = add(row, 'p', 'now'); add(row, 'p', '', part.what)
      const over = on => { for (let page = (part.first - START) / PAGE; page < (part.first + part.size - START) / PAGE; page++) squares[page].classList.toggle('over', on) }
      row.addEventListener('pointerenter', () => over(true)); row.addEventListener('pointerleave', () => over(false))
      return { part, now }
    })
    pages.addEventListener('pointerover', event => { const page = squares.indexOf(event.target.closest('.pages > i')); if (page >= 0) { this.#parts.pointed = page; this.#under() } })
    pages.addEventListener('pointerleave', () => { this.#parts.pointed = null; this.#under() })
    const ram = add(root, 'h3', ''), cells = add(root, 'div', 'map cells'), grid = [...data.ram.cells].map(() => add(cells, 'i', ''))
    cells.setAttribute('role', 'img'); cells.setAttribute('aria-label', `A map of RAM: one square for every ${CELL} bytes`)
    this.#parts = { flash, under, squares, rows, ram, grid, facts: add(root, 'p', 'now'), named: add(root, 'ul', 'named'), kept: add(root, 'p', ''), pointed: null, key: MemoryView.#key(data) }
    if (data.kind === 'controller') {
      add(root, 'h3', '', 'Kept outside this chip'); const others = add(root, 'ul', '')
      for (const [name, what] of OUTSIDE) { const row = add(others, 'li', ''); add(row, 'b', '', name); add(row, 'p', '', what) }
    }
    add(cells, 'span', 'legend', 'Dark: still 0. Blue: in use. Bright: changed in the last half second.')
  }

  static #key(data) { return `${data.kind} ${data.length} ${data.ram.cells.length}` }

  // The line under the map: the page that is pointed at
  #under() {
    const { under, pointed } = this.#parts, data = this.#data
    if (pointed === null) { under.textContent = `Each square is a page of 2 KB, filled as far as it is used. Its edge lights when it is written.`; return }
    const first = START + pointed * PAGE, part = data.map.find(p => first < p.first + p.size)
    under.textContent = `${hex(first)} · ${part.name} · ${Math.round(full(data, first, PAGE) * 100)} % used · ${history(data, first, PAGE)}`
  }

  // Show these figures. kept: a sentence on the chip that this browser keeps
  show(data, kept = '') {
    if (this.#parts?.key !== MemoryView.#key(data)) this.#build(data)
    this.#data = data
    const put = (element, text) => { if (element.textContent !== text) element.textContent = text }, { flash, squares, rows, ram, grid, facts, named } = this.#parts, r = data.ram
    put(flash, `Flash: the program ${kb(data.length)}, saved things and room, in ${kb(data.used.length * PAGE)}`)
    squares.forEach((square, page) => {
      const height = `${data.used[page] ? Math.max(12, Math.round(data.used[page] / PAGE * 100)) : 0}%`, fresh = data.last[page] !== null && data.time - data.last[page] < FRESH
      // a few bytes in a page are drawn as an eighth, or they would not be seen
      if (square.firstChild.style.height !== height) square.firstChild.style.height = height
      square.classList.toggle('fresh', fresh)
    })
    for (const { part, now } of rows) put(now, [data.map.find(p => p.id === part.id).now, part.id === 'program' ? `Starts at ${hex(r.start)}` : '', history(data, part.first, part.size)].filter(Boolean).join(' · '))
    this.#under()
    put(ram, `RAM: ${kb(r.top - RAM)} in use by the program`)
    grid.forEach((cell, k) => { const kind = `c${r.cells[k]}`; if (cell.className !== kind) cell.className = kind })
    put(facts, [r.values === null ? '' : `${r.values.toLocaleString('en-US')} bytes get starting values and ${r.cleared.toLocaleString('en-US')} are set to 0 when the program starts`,
      `The main stack starts at ${hex(r.top)} and goes down; it has been at least ${r.stack} bytes deep`, r.block ? `The working copy of the settings is at ${hex(r.block)}` : ''].filter(Boolean).join('. ') + '.')
    if (named.children.length !== r.named.length) named.replaceChildren(...r.named.map(([name, address]) => { const row = this.#root.ownerDocument.createElement('li'); this.#add(row, 'span', '', name); this.#add(row, 'code', '', hex(address)); this.#add(row, 'b', ''); return row }))
    r.named.forEach(([, , value], k) => put(named.children[k].lastChild, value))
    put(this.#parts.kept, kept)
  }
}
