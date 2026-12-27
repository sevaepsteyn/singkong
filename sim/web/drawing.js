// Puts the Architecture panel's drawing on the page: the boxes, lines and chips of architecture.js as SVG, and over them, on a
// canvas, the light that runs along the lines. The page calls light() for each picture while the panel is open. The
// canvas is drawn again PICTURES times a second; the SVG, which costs more, is written only where something has changed: a box's
// light by a step, a live number at most every quarter of a second. So nothing moves in the SVG itself.
//
// The drawing keeps its size whatever is clicked. The words and the choice of a clicked part are in a card beside it
// (cards.js), and what is pointed at is said in one line in the panel's heading.
//
// Where things lie comes from a layout (layouts.js), and the button "Layout" in the heading goes to the next one: everything in the SVG is then made anew. The
// parts and links of a layout are copies with places of their own; the cards and the pointing go by the ones in architecture.js.
import { KINDS, PARTS, LINKS, shows, drawn, heads, trace, as, ways, pace, reading, pinsOf, plainPins } from './architecture.js'
import { LAYOUTS, START } from './layouts.js'
import { whole, nearer, shifted, spot } from './viewport.js'
import { Cards, words } from './cards.js'
import { FlashView, RamView } from './memoryview.js'
import { numbers } from './voiceview.js'
import { alone } from './batteryview.js'
import { LogView } from './externalview.js'

const SVG = 'http://www.w3.org/2000/svg'
const STEPS = 10                                     // a box's light has this many steps between dark and full
const PICTURES = 30, WRITE = 0.25                    // pictures of the moving light a second, and seconds between two writings of the numbers
const DASH = 7                                       // a dash and the gap after it, each this long in the drawing's units
const LIT = '#fff0b8'
const CORNER = { kingsong: 9, model: 9, input: 24, absent: 9, outside: 24 }       // an input's box is rounded like a pill
const HELP = 'Point at a part for its numbers, click it for what it is. Scroll or + to come nearer, drag to move.'
const PACKS = PARTS.filter(part => part.runs).map(part => part.id)
const LEGEND = { kingsong: "KingSong's firmware", model: 'Emulated, or a model of ours', input: 'Input: yours, made up or fixed', absent: 'Not modelled or not connected', outside: 'Real, outside the simulator' }
const LEGENDS = [['lit', 'Lit: active, that way; faster for more']]

// A new SVG element with these attributes, inside a parent
function make(parent, name, attributes = {}, text) {
  const element = document.createElementNS(SVG, name)
  for (const [key, value] of Object.entries(attributes)) element.setAttribute(key, value)
  if (text !== undefined) element.textContent = text
  return parent.appendChild(element)
}

// A new element of the page in a parent, with a class and a text
function add(parent, name, kind, text) { const element = parent.appendChild(document.createElement(name)); element.className = kind; element.textContent = text; return element }

// The two shapes of a link as SVG paths: its line and its arrowheads
const shapes = link => [trace(drawn(link)), heads(link).map(head => `${trace(head)}Z`).join('')]

export class Drawing {
  #lights = []                   // { glow: the element to light, item, names: its signals, step: the last step written }
  #lanes = []                    // the ways of the links in this picture: { names, line, head: paths, at: how far its dashes have run }
  #numbers = []                  // the live numbers: { element, what: one of an item's `readings`, item, said }
  #lines = new Map()             // part id -> the text elements of its name
  #marks = new Map()             // part id -> the button on its box, for a part that carries a choice
  #groups = new Map()            // id -> the group of a part or a link
  #chips = new Map()             // a chip's id -> the group its pins are in
  #details = new Map()           // id -> one more sentence for its words, set by the page
  #blocked = []                  // where the names of pins lie: the light does not run over them
  #pointed = null
  #cards                         // the cards that were opened
  #memories = new Map(); #seen = []; #kept = ''      // a part's id -> { memory: its chip, view: what fills its card }; the newest figures; a sentence on the kept chip
  #activity = null; #riding = false                  // what light() was last given
  #parts                         // the elements of the panel, by their short names
  #layout; #shaped = null; #names = new Map()    // the layout that is drawn: { view, parts, links }; `id line` -> what the page wrote there, for a new layout
  #variant = null; #size = { width: 0, height: 0 }; #view = null; #moved = false
  #out = new Set()               // the ids of the parts that are taken out of the wheel: a battery and its pack
  #runs = false                  // whether both packs run KingSong's battery program in this ride
  #linked = false                // whether the page's phone link is on: the phone and its line are then drawn as live
  #drew = 0; #wrote = 0; #said = ''

  // $: finds an element of the page by its id, wherever the panel is (windows.js)
  constructor($) {
    const svg = $('arch'), names = ['stage', 'marks', 'flow', 'zoom', 'legend', 'say']
    this.#parts = { svg, ...Object.fromEntries(names.map(name => [name, $(`arch-${name}`)])) }
    this.#cards = new Cards({
      home: svg.ownerDocument, windows: $, say: item => this.#about(item), choice: name => $('arch-choices').querySelector(`[data-choice="${name}"]`),
      more: item => { if (item.table) return { voice: numbers, battery: alone }[item.table](svg.ownerDocument); if (!item.memory) return null; const view = new ({ ram: RamView, flash: FlashView, log: LogView }[item.store])(svg.ownerDocument); this.#memories.set(item.id, { memory: item.memory, view }); this.#remember(); return view.element },
      changed: () => this.#mark(), ride: () => $('ride').click(), ready: () => !$('local').hidden,
    })
    for (const [kind, text] of [...Object.entries(LEGEND), ...LEGENDS]) add(this.#parts.legend, 'span', `key ${kind}`, text)
    this.#look(); this.#lay(START); this.show('model')
  }

  // Draw this layout: all parts and links in their places, with nothing yet of the way the display is drawn (show)
  #lay(name) {
    const { svg, marks } = this.#parts, { parts, links } = this.#layout = LAYOUTS[name]
    this.#shaped = null; this.#view = null
    svg.replaceChildren(); marks.replaceChildren()
    this.#lights = []; this.#numbers = []; for (const map of [this.#lines, this.#marks, this.#groups, this.#chips]) map.clear()
    for (const link of links) {
      const group = make(svg, 'g', { class: 'link' }), [path, tips] = shapes(link)
      make(group, 'path', { class: 'wire', d: path }); make(group, 'path', { class: 'tip', d: tips }); make(group, 'path', { class: 'hit', d: path })
      if (link.label) { const [x, y, text, at] = link.label; make(group, 'text', { class: 'tag', x, y, 'text-anchor': at }, text) }
      for (const what of link.readings ?? []) { const [x, y, at] = what.at; this.#numbers.push({ element: make(group, 'text', { class: 'number', x, y, 'text-anchor': at }), what, item: link, said: '' }) }
      this.#listen(group, link)
    }
    for (const part of parts) if (part.frame) this.#chip(part); else this.#box(part)
  }

  // Go over to a layout while a picture is shown: the names, the phone link and the open cards stay as they are
  layout(name) {
    if (!LAYOUTS[name] || LAYOUTS[name] === this.#layout) return
    const variant = this.#variant, linked = this.#linked
    this.#lay(name); this.#variant = null; this.#linked = false
    for (const [at, text] of this.#names) { const [id, line] = at.split(' '); this.#lines.get(id)[line].textContent = text }
    this.show(variant); this.link(linked); for (const id of new Set([...this.#out, ...PACKS])) this.#dress(id); this.#mark()
  }

  // The names of the layouts, and of the one that is drawn
  get layouts() { return Object.keys(LAYOUTS) }
  get drawn() { return this.layouts.find(name => LAYOUTS[name] === this.#layout) }

  // A part's box: its name, its live numbers under it, and a button at the line that shows its choice
  #box(part) {
    const [x, y, width, height] = part.box, group = make(this.#parts.svg, 'g', { class: `part ${part.kind}`, role: 'button', 'aria-label': part.title }), rx = CORNER[part.kind]
    make(group, 'rect', { class: 'box', x, y, width, height, rx })
    const glow = make(group, 'rect', { class: 'glow', x, y, width, height, rx }), rows = part.name.length + (part.readings?.length ?? 0), middle = x + width / 2
    // the lines in the middle of the box, or from its top with a button under them
    const top = part.choice ? y + 11 : y + height / 2 - (rows - 1) * 6.5 + 4, texts = part.name.filter((_, k) => !part.choice || k !== part.line)
    const lines = texts.map((line, k) => make(group, 'text', { x: middle, y: top + k * 13, 'text-anchor': 'middle', class: k ? 'second' : '' }, line))
    ;(part.readings ?? []).forEach((what, k) => this.#numbers.push({ element: make(group, 'text', { class: 'number', x: middle, y: top + (texts.length + k) * 13, 'text-anchor': 'middle' }), what, item: part, said: '' }))
    this.#listen(group, part); this.#lights.push({ glow, item: part, names: part.signals ?? [], step: 0 })
    if (!part.choice) { this.#lines.set(part.id, lines); group.setAttribute('tabindex', 0); return }
    // the box is reached by the keyboard at its button, so not a second time by itself
    const mark = add(this.#parts.marks, 'button', `pick ${part.kind}`, ''), said = add(mark, 'span', '', part.name[part.line])
    add(mark, 'i', '', '▾'); mark.type = 'button'; mark.setAttribute('aria-haspopup', 'dialog'); mark.setAttribute('aria-expanded', false)
    const own = PARTS.find(({ id }) => id === part.id), name = () => { mark.setAttribute('aria-label', `${part.title}: ${said.textContent}. Choose`); mark.title = said.textContent }
    name(); this.#marks.set(part.id, mark)
    this.#lines.set(part.id, part.name.map((_, k) => k === part.line ? { set textContent(text) { said.textContent = text; name() } } : lines[k < part.line ? k : k - 1]))
    mark.addEventListener('click', event => this.#toggle(own, event.detail === 0 ? mark : null))       // 0: pressed with a key, so go on in the card
    for (const [name, on] of [['pointerenter', true], ['pointerleave', false], ['focus', true], ['blur', false]]) mark.addEventListener(name, () => {
      if (name === 'focus' && !mark.matches(':focus-visible')) return
      if (on) { this.#point(own); if (name === 'focus') this.#reveal(own) } else if (this.#pointed === own) this.#point(null)
    })
  }

  // A chip as a package: its outline, a die with some lines (our own drawing, of no chip in particular), the dot at pin 1 and
  // the marking. Its pins depend on the picture: show() draws them
  #chip(part) {
    const { svg } = this.#parts, [x, y, width, height] = part.box, group = make(svg, 'g', { class: `part frame ${part.kind}`, tabindex: 0, role: 'button', 'aria-label': part.title })
    svg.prepend(group)                                               // it lies under everything in it
    this.#chips.set(part.id, make(group, 'g', { class: 'pins' }))
    make(group, 'rect', { class: 'box', x, y, width, height, rx: 7 })
    const die = make(group, 'g', { class: 'die' }), left = x + 40, top = y + 34, wide = width - 80, high = height - 68
    make(die, 'rect', { x: left, y: top, width: wide, height: high })
    let lines = ''
    for (let k = 1; k * 9 < high; k++) lines += `M${left} ${top + k * 9}h${wide * [0.32, 0.55, 0.21, 0.44][k % 4]}M${left + wide} ${top + k * 9}h${-wide * [0.27, 0.12, 0.38, 0.2][k % 4]}`
    for (let k = 1; k * 23 < wide; k++) lines += `M${left + k * 23} ${top}v${high * [0.2, 0.09, 0.3][k % 3]}M${left + k * 23} ${top + high}v${-high * [0.13, 0.28, 0.08][k % 3]}`
    make(die, 'path', { d: lines })
    make(group, 'circle', { class: 'dot', cx: x + 15, cy: y + 15, r: 5 })
    const [middle, first] = part.label
    this.#lines.set(part.id, part.name.map((line, k) => make(group, 'text', { x: middle, y: first + k * 13, 'text-anchor': 'middle', class: k ? 'second' : 'marking' }, line)))
    this.#listen(group, part)
  }

  // Draw the pins of a chip in this picture: a stub for each, a name for those that a line leaves by, and a bar across the
  // stubs that belong to one line. The names lie over the line, inside the edge
  #pins(chip, variant) {
    const { links } = this.#layout, group = this.#chips.get(chip.id), named = pinsOf(chip, variant, links), out = { left: [-6, 0], right: [6, 0], top: [0, -6], bottom: [0, 6] }
    group.replaceChildren(); this.#groups.get(chip.id).querySelector('.names')?.remove()
    const stubs = pins => pins.map(({ side, x, y }) => `M${x} ${y}l${out[side].join(' ')}`).join('')
    make(group, 'path', { class: 'stub', d: stubs(plainPins(chip, variant, links)) }); make(group, 'path', { class: 'stub named', d: stubs(named) })
    let bars = ''
    for (const link of new Set(named.map(pin => pin.link))) { const own = named.filter(pin => pin.link === link), [dx, dy] = out[own[0].side]; if (own.length > 1) bars += `M${own[0].x + dx} ${own[0].y + dy}L${own.at(-1).x + dx} ${own.at(-1).y + dy}` }
    make(group, 'path', { class: 'bar', d: bars })
    const names = make(this.#parts.svg, 'g', { class: 'pin-names' })
    for (const { name, side, x, y, turned } of named) {
      const wide = name.length * 5.6
      if (turned) { const foot = side === 'bottom' ? y - 4 : y + 4 + wide; make(names, 'text', { transform: `translate(${x + 3.4} ${foot}) rotate(-90)` }, name); this.#blocked.push([x - 5, foot - wide - 1, 10, wide + 2]); continue }
      const at = { left: [x + 4 + wide / 2, y + 3.4], right: [x - 4 - wide / 2, y + 3.4], top: [x, y + 12.5], bottom: [x, y - 5.5] }[side]
      make(names, 'text', { x: at[0], y: at[1], 'text-anchor': 'middle' }, name); this.#blocked.push([at[0] - wide / 2 - 1, at[1] - 8.5, wide + 2, 10])
    }
  }

  // Draw the display as a ride has it: 'model' for the small emulated display, 'real' for KingSong's program on its own chip. The parts
  // and links of the other way are taken out of the picture. Nothing else moves, and the view stays as it is
  show(variant) {
    if (variant === this.#variant) return
    this.#variant = variant
    const { svg } = this.#parts
    for (const item of [...PARTS, ...LINKS]) { this.#groups.get(item.id).style.display = shows(item, variant) ? '' : 'none'; const mark = this.#marks.get(item.id); if (mark) mark.hidden = !shows(item, variant) }
    this.#blocked = []; for (const names of svg.querySelectorAll('.pin-names')) names.remove()
    for (const part of this.#layout.parts) if (part.frame && shows(part, variant)) this.#pins(part, variant)
    this.#route()
    // a card whose box is not in this picture goes on with the box that carries the same choice here
    for (const item of this.#cards.items) if (!shows(item, variant)) {
      const other = PARTS.find(part => item.choice && part.choice === item.choice && shows(part, variant))
      if (other) this.#cards.turn(item, other); else this.#cards.close(item)
    }
    this.#pointed = null
  }

  // The ways the light can run in this picture, as paths for the canvas
  #route() {
    this.#lanes = this.#layout.links.filter(link => shows(link, this.#variant)).flatMap(link => ways(as(link, this.#linked))).map(({ names, points, head }) => ({ names, line: new Path2D(trace(points)), head: new Path2D(`${trace(head)}Z`), at: 0 }))
  }

  // Zooming and dragging: the wheel and the two buttons, and a drag from anywhere on the drawing. A drag is not a click
  #look() {
    const { stage, zoom } = this.#parts
    const place = event => { const box = stage.getBoundingClientRect(); return [event.clientX - box.left, event.clientY - box.top] }
    const zooms = (by, at) => { const view = nearer(this.#view, by, at, this.#layout.view, this.#size); this.#moved = view.scale > whole(this.#layout.view, this.#size).scale; this.#see(view) }
    stage.addEventListener('wheel', event => {
      if (!this.#view) return
      if (event.deltaY > 0 && !this.#moved) return                   // nothing further away to show: the panel may scroll instead
      event.preventDefault(); zooms(Math.exp(-event.deltaY * (event.deltaMode ? 16 : 1) * (event.ctrlKey ? 0.01 : 0.002)), place(event))
    }, { passive: false })
    const [, closer, further, all] = zoom.children, middle = () => [this.#size.width / 2, this.#size.height / 2]
    closer.addEventListener('click', () => zooms(1.4, middle())); further.addEventListener('click', () => zooms(1 / 1.4, middle())); all.addEventListener('click', () => zooms(0, middle()))
    let dragged = false
    stage.addEventListener('pointerdown', down => {
      dragged = false
      if (down.button || !this.#view) return
      const start = this.#view
      const move = event => {
        const by = [event.clientX - down.clientX, event.clientY - down.clientY]
        if (!dragged) { if (Math.hypot(...by) < 5 || !this.#moved) return; dragged = true; stage.setPointerCapture(down.pointerId) }
        this.#see(shifted(start, by, this.#layout.view, this.#size))
      }
      const end = () => { stage.removeEventListener('pointermove', move); for (const name of ['pointerup', 'pointercancel']) stage.removeEventListener(name, end) }
      stage.addEventListener('pointermove', move); for (const name of ['pointerup', 'pointercancel']) stage.addEventListener(name, end)
    })
    stage.addEventListener('click', event => { if (dragged) { dragged = false; event.stopPropagation() } }, true)
    stage.addEventListener('keydown', event => { if (event.key === 'Escape' && this.#cards.closeFront(stage.ownerDocument)) event.stopPropagation() })
  }

  // Show this part of the drawing
  #see(view) {
    const { svg, stage, marks } = this.#parts, { width, height } = this.#size
    this.#view = view; this.#drew = 0
    svg.setAttribute('viewBox', `${view.x} ${view.y} ${width / view.scale} ${height / view.scale}`)
    stage.classList.toggle('near', this.#moved)
    // the buttons are never smaller than can be read and pressed, however small the drawing; near by they grow a little. They lie at the foot of their boxes, and are hardly wider than those
    marks.style.fontSize = `${Math.round(11 * Math.max(1, Math.min(1.5, view.scale)) * 10) / 10}px`
    for (const [id, mark] of this.#marks) {
      const [x, y, wide, high] = this.#place(id), [left, foot] = spot(view, [x + wide / 2, y + high])
      mark.style.transform = `translate(${Math.round(left)}px, ${Math.round(foot - 3 * view.scale)}px) translate(-50%, -100%)`; mark.style.maxWidth = `${Math.max(40, Math.round(wide * view.scale + 10))}px`
    }
  }

  // A part's box in this layout
  #place(id) { return this.#layout.parts.find(part => part.id === id).box }

  // Move a box into sight that the keyboard has come to, if the view is a near one
  #reveal(part) {
    if (!this.#view || !this.#moved) return
    const [x, y, wide, high] = this.#place(part.id), [left, top] = spot(this.#view, [x, y]), { width, height } = this.#size, { scale } = this.#view
    if (left < 0 || top < 0 || left + wide * scale > width || top + high * scale > height) this.#see(shifted(this.#view, [width / 2 - left - wide * scale / 2, height / 2 - top - high * scale / 2], this.#layout.view, this.#size))
  }

  // The size of the stage, after a change. The canvas has a point for each point of the screen
  #fit() {
    const { stage, flow } = this.#parts, page = stage.ownerDocument, [, , wide, high] = this.#layout.view
    // the panel is as wide as the picture needs (style.css); said to the page the panel is in now, as it can be in a window of its own
    if (this.#shaped !== page) { this.#shaped = page; page.documentElement.style.setProperty('--aspect', wide / high) }
    const width = stage.clientWidth, height = stage.clientHeight, sharp = stage.ownerDocument.defaultView?.devicePixelRatio ?? 1
    if (!width || !height) return false
    if (flow.width !== Math.round(width * sharp) || flow.height !== Math.round(height * sharp)) { flow.width = Math.round(width * sharp); flow.height = Math.round(height * sharp) }
    if (width !== this.#size.width || height !== this.#size.height || !this.#view) { this.#size = { width, height }; this.#moved = false; this.#see(whole(this.#layout.view, this.#size)) }
    return true
  }

  // Pointing at a part or a link says its numbers; a click, or Enter with the keyboard on it, opens its card, and a second one closes it
  #listen(group, { id }) {
    const item = [...PARTS, ...LINKS].find(item => item.id === id)
    this.#groups.set(id, group)
    group.addEventListener('pointerenter', () => this.#point(item))
    group.addEventListener('pointerleave', () => { if (this.#pointed === item) this.#point(null) })
    group.addEventListener('focus', () => { if (group.matches(':focus-visible')) { this.#point(item); this.#reveal(item) } })
    group.addEventListener('blur', () => { if (this.#pointed === item) this.#point(null) })
    group.addEventListener('click', () => this.#toggle(item))
    group.addEventListener('keydown', event => { if (event.key === 'Enter') { event.preventDefault(); this.#toggle(item, group) } })
  }

  // Where a part is on the screen: its box, or a link's line. Read now, not kept from the last picture
  #where(item) { return this.#groups.get(item.id).querySelector('.box, .wire').getBoundingClientRect() }

  // A part or a link was clicked, or pressed with a key at `opener`: its card opens, or closes if it is open
  #toggle(item, opener = null) { this.#cards.toggle(item, this.#where(item), this.#parts.svg.ownerDocument, opener) }

  // Open a part's card, or bring it to the front
  choose(id) { const part = PARTS.find(part => part.id === id); this.#cards.open(part, this.#where(part), this.#parts.svg.ownerDocument) }

  // Whether any card is open, in the page or in a window: it is kept up to date then, also with the panel closed
  get open() { return this.#cards.items.length > 0 }

  // Whether a card with a chip's flash or RAM, or the external flash, is open
  get remembers() { return this.#cards.items.some(item => item.memory) }

  // What lies in the chips' memory now, from the worker (memory.js), and a sentence on the chip that this browser keeps
  memory(chips) { this.#seen = chips; this.#remember() }
  kept(text) { this.#kept = text; this.#remember() }
  #remember() { for (const { memory, view } of this.#memories.values()) { const data = this.#seen.find(chip => chip.kind === memory); if (data) view.show(data, this.#kept) } }

  // Light the outlines of the parts whose cards are open
  #mark() { for (const item of [...PARTS, ...LINKS]) { const on = this.#cards.shows(item); this.#groups.get(item.id).classList.toggle('chosen', on); this.#marks.get(item.id)?.setAttribute('aria-expanded', on) } }

  // What a card says of a part now, and the colour of its kind
  #about(item) { const now = this.#now(item); return { ...words(now, { activity: this.#activity, riding: this.#riding, more: this.#details.get(item.id) }), colour: now.kind } }

  // Something is pointed at, or nothing: said at once
  #point(item) { this.#pointed = item; this.#say() }

  // The page's phone link came on or went off: the parts and links that have another face for it (architecture.js,
  // `linked`) change their kind, their name and what lights them
  link(on) {
    if (on === this.#linked) return
    this.#linked = on
    for (const item of [...this.#layout.parts, ...this.#layout.links]) {
      if (!item.linked) continue
      const now = as(item, on), group = this.#groups.get(item.id)
      if (item.kind) { group.classList.remove(...Object.keys(KINDS)); group.classList.add(now.kind); for (const box of group.querySelectorAll('rect')) box.setAttribute('rx', CORNER[now.kind]) }
      else {                                                         // a link can pass things both ways then: other arrowheads
        const [path, tips] = shapes(now)
        for (const line of group.querySelectorAll('.wire, .hit')) line.setAttribute('d', path)
        group.querySelector('.tip').setAttribute('d', tips)
      }
      this.#lines.get(item.id)?.forEach((line, k) => { line.textContent = now.name[k] ?? '' })
      for (const light of this.#lights) if (light.item === item) light.names = now.signals ?? []
    }
    this.#route(); this.#said = ''
  }

  // A part or a link as it is now, with the face it has while the phone link is on or while it is out of the wheel
  #now(item) { return as(item, this.#linked, this.#out.has(item.id), this.#runs) }

  // The packs of this ride run KingSong's battery program, or are the emulated ones
  programs(on) { if (on !== this.#runs) { this.#runs = on; for (const id of PACKS) this.#dress(id); this.#said = '' } }

  // The battery on this line, with its pack, is in the wheel or taken out: then both are drawn as not there, in their places
  fitted(line, on) {
    for (const id of [`battery${line}`, `pack${line}`]) if (this.#out.has(id) === on) { if (on) this.#out.delete(id); else this.#out.add(id); this.#dress(id); this.#said = '' }
  }

  // Give a part the outline, the colour and the lights of the face it has now
  #dress(id) {
    const item = PARTS.find(part => part.id === id), now = this.#now(item), group = this.#groups.get(id), mark = this.#marks.get(id)
    for (const element of [group, mark]) if (element) { element.classList.remove(...Object.keys(KINDS)); element.classList.add(now.kind) }
    for (const box of group.querySelectorAll('rect')) box.setAttribute('rx', CORNER[now.kind])
    group.setAttribute('aria-label', now.title)
    for (const light of this.#lights) if (light.item.id === id) light.names = now.signals ?? []
  }

  // Change one line of a part's name, such as the controller program's version; a line that shows a choice is its button's
  name(id, line, text) { this.#names.set(`${id} ${line}`, text); this.#lines.get(id)[line].textContent = text; this.#cards.lists() }

  // One more sentence for a part's words, such as what a pack reports as; nothing takes it away again
  detail(id, text) { if (text) this.#details.set(id, text); else this.#details.delete(id); this.#said = '' }

  // Bring the drawing up to date with the activity, at this time on the wall clock [s]: the light, the numbers, the words
  light(activity, now, riding) {
    const since = now - this.#drew
    if (since >= 0 && since < 1 / PICTURES - 0.004) return
    this.#drew = now; this.#activity = activity; this.#riding = riding
    const seen = this.#fit(), write = !(now - this.#wrote >= 0 && now - this.#wrote < WRITE) || this.#said !== this.#key()
    if (write) { this.#wrote = now; this.#say(); this.#cards.tell() }
    if (!seen) return                                                // the panel is closed; its cards may be open
    this.#run(activity, now, Math.min(since, 0.1))
    for (const light of this.#lights) {
      const step = light.names.length ? Math.round(activity.glow(light.names, now) * STEPS) : 0
      if (step !== light.step) { light.step = step; light.glow.style.opacity = step / STEPS }
    }
    if (!write) return
    for (const number of this.#numbers) {
      const text = riding && !this.#out.has(number.item.id) ? reading(number.what, activity) : ''
      if (text !== number.said) { number.said = text; number.element.textContent = text }
    }
  }

  // What the line in the heading is about now
  #key() { return `about ${this.#pointed?.id}` }

  // The moving light: each way of each link that is lit, as a dim line with bright dashes running along it, and its arrowhead
  #run(activity, now, seconds) {
    const { flow } = this.#parts, c = flow.getContext('2d'), { x, y, scale } = this.#view, by = scale * flow.width / this.#size.width
    const still = flow.ownerDocument.defaultView?.matchMedia('(prefers-reduced-motion: reduce)').matches
    c.setTransform(1, 0, 0, 1, 0, 0); c.clearRect(0, 0, flow.width, flow.height)
    c.setTransform(by, 0, 0, by, -x * by, -y * by); c.strokeStyle = c.fillStyle = LIT
    for (const lane of this.#lanes) {
      const glow = activity.glow(lane.names, now)
      if (!glow) continue
      if (!still) lane.at = (lane.at + pace(lane.names, activity) * seconds) % (2 * DASH)
      c.globalAlpha = glow * 0.35; c.lineWidth = 3; c.setLineDash([]); c.stroke(lane.line)
      c.globalAlpha = glow; c.lineWidth = 2.4; c.setLineDash([DASH, DASH]); c.lineDashOffset = -lane.at; c.stroke(lane.line)
      c.fill(lane.head)
    }
    c.globalAlpha = 1
    for (const [left, top, wide, high] of this.#blocked) c.clearRect(left, top, wide, high)
  }

  // The line in the panel's heading: what is pointed at, with its numbers
  #say() {
    const { say } = this.#parts, near = this.#pointed && this.#about(this.#pointed), text = near ? [near.title, near.facts].filter(Boolean).join(' · ') : HELP
    this.#said = this.#key()
    if (say.textContent !== text) say.textContent = text
  }
}
