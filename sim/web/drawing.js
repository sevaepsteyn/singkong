// Puts the Architecture panel's drawing on the page: the boxes, lines and chips of architecture.js as SVG, and over them, on a
// canvas, the light that runs along the lines. The page calls light() for each picture while the panel is open. The
// canvas is drawn again PICTURES times a second; the SVG, which costs more, is written only where something has changed: a box's
// light by a step, a live number at most every quarter of a second. So nothing moves in the SVG itself.
//
// The drawing keeps its size whatever is clicked. The words and the choice of the clicked part are in a card beside it
// (viewport.js places it), and what is pointed at is said in one line in the panel's heading.
import { KINDS, PARTS, LINKS, VIEWS, shows, drawn, heads, trace, facts, as, ways, pace, reading, pinsOf, plainPins } from './architecture.js'
import { whole, nearer, shifted, spot, beside } from './viewport.js'
import { spread } from './choices.js'

const SVG = 'http://www.w3.org/2000/svg'
const STEPS = 10                                     // a box's light has this many steps between dark and full
const PICTURES = 30, WRITE = 0.25                    // pictures of the moving light a second, and seconds between two writings of the numbers
const DASH = 7                                       // a dash and the gap after it, each this long in the drawing's units
const LIT = '#fff0b8'
const CORNER = { kingsong: 9, model: 9, input: 24, absent: 9, outside: 24 }       // an input's box is rounded like a pill
const HELP = 'Point at a part for its numbers, click it for what it is. Scroll or + to come nearer, drag to move.'
const LEGEND = { kingsong: "KingSong's own program", model: 'Emulated, or a model of ours', input: 'Input: yours, made up or fixed', absent: 'Not modelled or not connected', outside: 'Real, outside the simulator' }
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
  #pointed = null; #chosen = null; #opener = null
  #parts                         // the elements of the panel, by their short names
  #variant = null; #size = { width: 0, height: 0 }; #view = null; #moved = false
  #linked = false                // whether the page's phone link is on: the phone and its line are then drawn as live
  #drew = 0; #wrote = 0; #said = ''; #placed = ''

  // $: finds an element of the page by its id, wherever the panel is
  constructor($) {
    const svg = $('arch'), names = ['stage', 'marks', 'flow', 'zoom', 'card', 'head', 'words', 'legend', 'choices', 'say', 'more']
    this.#parts = { svg, ...Object.fromEntries(names.map(name => [name, $(`arch-${name}`)])) }
    for (const link of LINKS) {
      const group = make(svg, 'g', { class: 'link' }), [path, tips] = shapes(link)
      make(group, 'path', { class: 'wire', d: path }); make(group, 'path', { class: 'tip', d: tips }); make(group, 'path', { class: 'hit', d: path })
      if (link.label) { const [x, y, text, at] = link.label; make(group, 'text', { class: 'tag', x, y, 'text-anchor': at }, text) }
      for (const what of link.readings ?? []) { const [x, y, at] = what.at; this.#numbers.push({ element: make(group, 'text', { class: 'number', x, y, 'text-anchor': at }), what, item: link, said: '' }) }
      this.#listen(group, link)
    }
    for (const part of PARTS) if (part.frame) this.#chip(part); else this.#box(part)
    for (const [kind, text] of [...Object.entries(LEGEND), ...LEGENDS]) add(this.#parts.legend, 'span', `key ${kind}`, text)
    this.#look(); this.show('model')
  }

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
    const name = () => { mark.setAttribute('aria-label', `${part.title}: ${said.textContent}. Choose`); mark.title = said.textContent }
    name(); this.#marks.set(part.id, mark)
    this.#lines.set(part.id, part.name.map((_, k) => k === part.line ? { set textContent(text) { said.textContent = text; name() } } : lines[k < part.line ? k : k - 1]))
    mark.addEventListener('click', event => {
      const close = this.#chosen === part
      this.#choose(close ? null : part, event.detail === 0 ? mark : null)
      if (!close && event.detail === 0) this.#into()                 // pressed with a key: go on in the card
    })
    for (const [name, on] of [['pointerenter', true], ['pointerleave', false], ['focus', true], ['blur', false]]) mark.addEventListener(name, () => {
      if (name === 'focus' && !mark.matches(':focus-visible')) return
      if (on) { this.#pointed = part; if (name === 'focus') this.#reveal(part) } else if (this.#pointed === part) this.#pointed = null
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
    const group = this.#chips.get(chip.id), named = pinsOf(chip, variant), out = { left: [-6, 0], right: [6, 0], top: [0, -6], bottom: [0, 6] }
    group.replaceChildren(); this.#groups.get(chip.id).querySelector('.names')?.remove()
    const stubs = pins => pins.map(({ side, x, y }) => `M${x} ${y}l${out[side].join(' ')}`).join('')
    make(group, 'path', { class: 'stub', d: stubs(plainPins(chip, variant)) }); make(group, 'path', { class: 'stub named', d: stubs(named) })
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
  // and links of the other way are taken out of the picture, and the picture takes the room its parts need
  show(variant) {
    if (variant === this.#variant) return
    this.#variant = variant; this.#view = null
    const { svg, stage } = this.#parts
    stage.parentElement.closest('.panel').dataset.variant = variant  // the panel is as wide as the picture needs (style.css)
    for (const item of [...PARTS, ...LINKS]) { this.#groups.get(item.id).style.display = shows(item, variant) ? '' : 'none'; const mark = this.#marks.get(item.id); if (mark) mark.hidden = !shows(item, variant) }
    this.#blocked = []; for (const names of svg.querySelectorAll('.pin-names')) names.remove()
    for (const part of PARTS) if (part.frame && shows(part, variant)) this.#pins(part, variant)
    this.#route()
    // a chosen box that is not in this picture hands over to the box that carries the same choice here
    if (this.#chosen && !shows(this.#chosen, variant)) this.#choose(PARTS.find(part => this.#chosen.choice && part.choice === this.#chosen.choice && shows(part, variant)) ?? null)
    this.#pointed = null
  }

  // The ways the light can run in this picture, as paths for the canvas
  #route() {
    this.#lanes = LINKS.filter(link => shows(link, this.#variant)).flatMap(link => ways(as(link, this.#linked))).map(({ names, points, head }) => ({ names, line: new Path2D(trace(points)), head: new Path2D(`${trace(head)}Z`), at: 0 }))
  }

  // Zooming and dragging: the wheel and the two buttons, and a drag from anywhere on the drawing. A drag is not a click
  #look() {
    const { stage, zoom, card, head, choices } = this.#parts
    const place = event => { const box = stage.getBoundingClientRect(); return [event.clientX - box.left, event.clientY - box.top] }
    const zooms = (by, at) => { const view = nearer(this.#view, by, at, VIEWS[this.#variant], this.#size); this.#moved = view.scale > whole(VIEWS[this.#variant], this.#size).scale; this.#see(view) }
    stage.addEventListener('wheel', event => {
      if (!this.#view || event.target.closest('#arch-card')) return
      if (event.deltaY > 0 && !this.#moved) return                   // nothing further away to show: the panel may scroll instead
      event.preventDefault(); zooms(Math.exp(-event.deltaY * (event.deltaMode ? 16 : 1) * (event.ctrlKey ? 0.01 : 0.002)), place(event))
    }, { passive: false })
    const [closer, further, all] = zoom.children, middle = () => [this.#size.width / 2, this.#size.height / 2]
    closer.addEventListener('click', () => zooms(1.4, middle())); further.addEventListener('click', () => zooms(1 / 1.4, middle())); all.addEventListener('click', () => zooms(0, middle()))
    let dragged = false
    stage.addEventListener('pointerdown', down => {
      dragged = false
      if (down.button || !this.#view || down.target.closest('#arch-card')) return
      const start = this.#view
      const move = event => {
        const by = [event.clientX - down.clientX, event.clientY - down.clientY]
        if (!dragged) { if (Math.hypot(...by) < 5 || !this.#moved) return; dragged = true; stage.setPointerCapture(down.pointerId) }
        this.#see(shifted(start, by, VIEWS[this.#variant], this.#size))
      }
      const end = () => { stage.removeEventListener('pointermove', move); for (const name of ['pointerup', 'pointercancel']) stage.removeEventListener(name, end) }
      stage.addEventListener('pointermove', move); for (const name of ['pointerup', 'pointercancel']) stage.addEventListener(name, end)
    })
    stage.addEventListener('click', event => {
      if (dragged) { dragged = false; event.stopPropagation(); return }
      if (!event.target.closest('.part, .link, .pick, #arch-card')) this.#choose(null)
    }, true)
    head.querySelector('.close').addEventListener('click', () => this.#shut())
    stage.addEventListener('keydown', event => { if (event.key === 'Escape' && this.#chosen) { event.stopPropagation(); this.#shut() } })
    // a choice in the card can change the other lists and the card's height
    choices.addEventListener('change', () => { this.#lists(); this.#placed = '' })
    new ResizeObserver(() => { this.#placed = '' }).observe(card)
  }

  // Close the card and give the keyboard back to where it was opened from
  #shut() { const back = this.#opener; this.#choose(null); back?.focus({ preventScroll: true }) }

  // Take the keyboard into the card: to its first control, or its ×
  #into() { const { card, choices } = this.#parts; ([...choices.querySelectorAll('button, select, input')].find(control => control.offsetParent && !control.disabled) ?? card.querySelector('.close')).focus() }

  // Show this part of the drawing
  #see(view) {
    const { svg, stage, marks } = this.#parts, { width, height } = this.#size
    this.#view = view; this.#drew = 0; this.#placed = ''
    svg.setAttribute('viewBox', `${view.x} ${view.y} ${width / view.scale} ${height / view.scale}`)
    stage.classList.toggle('near', this.#moved)
    // the buttons are never smaller than can be read and pressed, however small the drawing; near by they grow a little. They lie at the foot of their boxes, and are hardly wider than those
    marks.style.fontSize = `${Math.round(11 * Math.max(1, Math.min(1.5, view.scale)) * 10) / 10}px`
    for (const [id, mark] of this.#marks) {
      const [x, y, wide, high] = PARTS.find(part => part.id === id).box, [left, foot] = spot(view, [x + wide / 2, y + high])
      mark.style.transform = `translate(${Math.round(left)}px, ${Math.round(foot - 3 * view.scale)}px) translate(-50%, -100%)`; mark.style.maxWidth = `${Math.max(40, Math.round(wide * view.scale + 10))}px`
    }
  }

  // Move a box into sight that the keyboard has come to, if the view is a near one
  #reveal(part) {
    if (!this.#view || !this.#moved) return
    const [x, y, wide, high] = part.box, [left, top] = spot(this.#view, [x, y]), { width, height } = this.#size, { scale } = this.#view
    if (left < 0 || top < 0 || left + wide * scale > width || top + high * scale > height) this.#see(shifted(this.#view, [width / 2 - left - wide * scale / 2, height / 2 - top - high * scale / 2], VIEWS[this.#variant], this.#size))
  }

  // The size of the stage and the card's place, after a change of either. The canvas has a point for each point of the screen
  #fit() {
    const { stage, flow, card } = this.#parts, width = stage.clientWidth, height = stage.clientHeight, sharp = stage.ownerDocument.defaultView?.devicePixelRatio ?? 1
    if (!width || !height) return false
    if (flow.width !== Math.round(width * sharp) || flow.height !== Math.round(height * sharp)) { flow.width = Math.round(width * sharp); flow.height = Math.round(height * sharp) }
    if (width !== this.#size.width || height !== this.#size.height || !this.#view) { this.#size = { width, height }; this.#moved = false; this.#see(whole(VIEWS[this.#variant], this.#size)) }
    if (this.#chosen && this.#placed !== this.#chosen.id) {
      this.#placed = this.#chosen.id
      const [x, y, wide, high] = this.#chosen.box ?? this.#around(this.#chosen), { scale } = this.#view, [left, top] = spot(this.#view, [x, y])
      const at = beside([left, top, wide * scale, high * scale], { width: card.offsetWidth, height: card.offsetHeight }, this.#size)
      card.style.left = `${at.left}px`; card.style.top = `${at.top}px`
    }
    return true
  }

  // The room a link's line takes
  #around(link) { const { x, y, width, height } = this.#groups.get(link.id).querySelector('.wire').getBBox(); return [x, y, width, height] }

  // Pointing at a part or a link says its numbers; a click, or Enter with the keyboard on it, opens its card, and a second one closes it
  #listen(group, item) {
    this.#groups.set(item.id, group)
    group.addEventListener('pointerenter', () => { this.#pointed = item })
    group.addEventListener('pointerleave', () => { if (this.#pointed === item) this.#pointed = null })
    group.addEventListener('focus', () => { if (group.matches(':focus-visible')) { this.#pointed = item; this.#reveal(item) } })
    group.addEventListener('blur', () => { if (this.#pointed === item) this.#pointed = null })
    group.addEventListener('click', () => this.#choose(this.#chosen === item ? null : item))
    group.addEventListener('keydown', event => { if (event.key === 'Enter') { event.preventDefault(); this.#choose(this.#chosen === item ? null : item, group); if (this.#chosen) this.#into() } })
  }

  // Open the card of a part or a link, or close it with null. opener: what the keyboard goes back to
  #choose(item, opener = null) {
    const mark = part => this.#marks.get(part?.id)
    if (this.#chosen) { this.#groups.get(this.#chosen.id).classList.remove('chosen'); mark(this.#chosen)?.setAttribute('aria-expanded', false) }
    this.#chosen = item; this.#opener = opener; this.#placed = ''; this.#said = ''
    if (item) { this.#groups.get(item.id).classList.add('chosen'); mark(item)?.setAttribute('aria-expanded', true) }
    const { card, choices, more } = this.#parts
    for (const choice of choices.querySelectorAll('.choice')) choice.hidden = choice.dataset.choice !== item?.choice      // the controls of the choice this box carries
    choices.hidden = !item?.choice; card.hidden = !item; more.scrollTop = 0; this.#lists()
  }

  // Write out the lists of the open choice again, as they are now
  #lists() { for (const select of this.#parts.choices.querySelectorAll('.choice:not([hidden]) select[data-list]')) spread(select) }

  // Open a part's card, as a click on its box does
  choose(id) { this.#choose(PARTS.find(part => part.id === id) ?? null) }

  // The page's phone link came on or went off: the parts and links that have another face for it (architecture.js,
  // `linked`) change their kind, their name and what lights them
  link(on) {
    if (on === this.#linked) return
    this.#linked = on
    for (const item of [...PARTS, ...LINKS]) {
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

  // Change one line of a part's name, such as the controller program's version; a line that shows a choice is its button's
  name(id, line, text) { this.#lines.get(id)[line].textContent = text; if (this.#chosen?.id === id) this.#lists() }

  // One more sentence for a part's words, such as what a pack reports as; nothing takes it away again
  detail(id, text) { if (text) this.#details.set(id, text); else this.#details.delete(id); this.#said = '' }

  // Bring the drawing up to date with the activity, at this time on the wall clock [s]: the light, the numbers, the words
  light(activity, now, riding) {
    const since = now - this.#drew
    if (since >= 0 && since < 1 / PICTURES - 0.004) return
    this.#drew = now
    if (!this.#fit()) return
    this.#run(activity, now, Math.min(since, 0.1))
    for (const light of this.#lights) {
      const step = light.names.length ? Math.round(activity.glow(light.names, now) * STEPS) : 0
      if (step !== light.step) { light.step = step; light.glow.style.opacity = step / STEPS }
    }
    if (now - this.#wrote >= 0 && now - this.#wrote < WRITE && this.#said === this.#key()) return
    this.#wrote = now
    for (const number of this.#numbers) {
      const text = riding ? reading(number.what, activity) : ''
      if (text !== number.said) { number.said = text; number.element.textContent = text }
    }
    this.#words(activity, riding)
  }

  // What the words are about now
  #key() { return `${this.#pointed?.id} ${this.#chosen?.id}` }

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

  // The words: one line for what is pointed at, in the panel's heading, and the card of what was clicked
  #words(activity, riding) {
    const { say, head, words } = this.#parts, put = (element, text) => { if (element.textContent !== text) element.textContent = text }
    const numbers = item => riding ? facts(item, activity) : ['No ride is running.']
    this.#said = this.#key()
    const near = this.#pointed && as(this.#pointed, this.#linked), item = this.#chosen && as(this.#chosen, this.#linked)
    put(say, near ? [near.title, ...numbers(near)].join(' · ') : HELP)
    if (!item) return
    const [title, kind] = head.querySelectorAll('b, small')
    put(title, item.title); put(kind, item.kind ? KINDS[item.kind] : `A link, ${item.flow === 'both' ? 'both ways' : 'one way'}`)
    kind.className = `kind ${item.kind ?? ''}`
    put(words.querySelector('.facts'), numbers(item).join(' · ')); put(words.querySelector('.about'), [item.about, this.#details.get(item.id)].filter(Boolean).join(' '))
  }
}
