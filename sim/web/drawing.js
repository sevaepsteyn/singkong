// Puts the Architecture panel's drawing on the page: the boxes and lines of architecture.js as SVG, lit from an Activity,
// with the words for the part or line that is pointed at. The page calls light() for each picture while the panel is
// open; an element is written only when its light has changed by a step, so a quiet drawing costs nothing.
import { KINDS, PARTS, LINKS, VIEWS, shows, drawn, heads, trace, facts, as } from './architecture.js'

const SVG = 'http://www.w3.org/2000/svg'
const STEPS = 10                                     // a light has this many steps between dark and full
const CORNER = { kingsong: 9, model: 9, input: 24, absent: 9, outside: 24 }       // an input's box is rounded like a pill
const HELP = 'Point at a part or a line, or click one to keep it. A box marked ▾ carries a choice: click it to change the program or the model there. A line lights when something passes along it in the running simulator, a box when that part is at work; both fade in under a second. An arrowhead shows where things arrive; a line with one at each end passes something each way.'

// A new SVG element with these attributes, inside a parent
function make(parent, name, attributes = {}, text) {
  const element = document.createElementNS(SVG, name)
  for (const [key, value] of Object.entries(attributes)) element.setAttribute(key, value)
  if (text !== undefined) element.textContent = text
  return parent.appendChild(element)
}

// The two shapes of a link as SVG paths: its line and its arrowheads
const shapes = link => [trace(drawn(link)), heads(link).map(head => `${trace(head)}Z`).join('')]

export class Drawing {
  #lights = []                   // { glow: the element to light, names: its signals, step: the last step written }
  #lines = new Map()             // part id -> the text elements of its name
  #groups = new Map()            // id -> the group of a part or a link
  #details = new Map()           // id -> one more sentence for its words, set by the page
  #pointed = null; #chosen = null
  #svg; #variant = null
  #choices                       // the element that holds the controls of the choices, or none
  #linked = false                // whether the page's phone link is on: the phone and its line are then drawn as live
  #said = ''
  #title; #kind; #about; #facts

  // svg: the element to draw in. words: the element for the words under it. legend: the element for the list of kinds.
  // choices: the element with a `.choice` for each choice a box can carry (choices.js)
  constructor(svg, words, legend, choices = null) {
    this.#svg = svg; this.#choices = choices
    for (const link of LINKS) {
      const group = make(svg, 'g', { class: 'link' }), [path, tips] = shapes(link)
      make(group, 'path', { class: 'wire', d: path }); make(group, 'path', { class: 'tip', d: tips })
      const glow = make(group, 'g', { class: 'glow' })                // the line and its arrowheads light as one
      make(glow, 'path', { class: 'run', d: path }); make(glow, 'path', { class: 'tips', d: tips })
      make(group, 'path', { class: 'hit', d: path })
      if (link.label) { const [x, y, text, at] = link.label; make(group, 'text', { class: 'tag', x, y, 'text-anchor': at }, text) }
      this.#listen(group, link); this.#lights.push({ glow, item: link, names: link.signals ?? [], step: 0 })
    }
    for (const part of PARTS) {
      const [x, y, width, height] = part.box, frame = Boolean(part.frame)
      const group = make(svg, 'g', { class: `part ${part.kind}${frame ? ' frame' : ''}` }), rx = frame ? 16 : CORNER[part.kind]
      if (frame) svg.prepend(group)                                  // the chip's frame lies under everything in it
      make(group, 'rect', { class: 'box', x, y, width, height, rx })
      const glow = frame ? null : make(group, 'rect', { class: 'glow', x, y, width, height, rx })
      // the name: its lines in the middle of the box, or for the chip's frame at the place given
      const [left, top] = part.label ?? [x + width / 2, y + height / 2 - (part.name.length - 1) * 6.5 + 4]
      this.#lines.set(part.id, part.name.map((line, k) => make(group, 'text', { x: left, y: top + k * 13, 'text-anchor': part.label ? 'start' : 'middle', class: k ? 'second' : '' }, line)))
      if (part.choice) make(group, 'text', { class: 'mark', x: x + width - 5, y: y + 13, 'text-anchor': 'end' }, '▾')
      this.#listen(group, part)
      if (glow) this.#lights.push({ glow, item: part, names: part.signals ?? [], step: 0 })
    }
    for (const [kind, text] of Object.entries(KINDS)) { const item = legend.appendChild(document.createElement('span')); item.className = `key ${kind}`; item.textContent = text }
    const lit = legend.appendChild(document.createElement('span')); lit.className = 'key lit'; lit.textContent = 'Lit: active now'
    const arrow = legend.appendChild(document.createElement('span')); arrow.className = 'key arrow'; arrow.textContent = 'Arrowhead: where it arrives'
    this.#title = words.appendChild(document.createElement('b')); this.#kind = words.appendChild(document.createElement('span'))
    this.#about = words.appendChild(document.createElement('p')); this.#facts = words.appendChild(document.createElement('p'))
    this.#kind.className = 'kind'; this.#facts.className = 'facts'
    svg.addEventListener('click', event => { if (!event.target.closest('.part, .link')) this.#choose(null) })
    this.show('model')
  }

  // Draw the display as a ride has it: 'model' for the small emulated display, 'real' for KingSong's program on its own chip. The parts
  // and links of the other way are taken out of the picture, and the picture takes the room its parts need
  show(variant) {
    if (variant === this.#variant) return
    this.#variant = variant
    this.#svg.setAttribute('viewBox', VIEWS[variant].join(' '))
    for (const item of [...PARTS, ...LINKS]) this.#groups.get(item.id).style.display = shows(item, variant) ? '' : 'none'
    // a chosen box that is not in this picture hands over to the box that carries the same choice here
    if (this.#chosen && !shows(this.#chosen, variant)) this.#choose(PARTS.find(part => this.#chosen.choice && part.choice === this.#chosen.choice && shows(part, variant)) ?? null)
    this.#pointed = null
  }

  // Pointing at a part or a link shows its words; a click keeps them, and a second click lets go
  #listen(group, item) {
    this.#groups.set(item.id, group)
    group.addEventListener('pointerenter', () => { this.#pointed = item })
    group.addEventListener('pointerleave', () => { if (this.#pointed === item) this.#pointed = null })
    group.addEventListener('click', event => { event.stopPropagation(); this.#choose(this.#chosen === item ? null : item) })
  }

  #choose(item) {
    if (this.#chosen) this.#groups.get(this.#chosen.id).classList.remove('chosen')
    this.#chosen = item
    if (item) this.#groups.get(item.id).classList.add('chosen')
    // the controls of the choice this box carries, if it carries one
    if (!this.#choices) return
    for (const choice of this.#choices.querySelectorAll('.choice')) choice.hidden = choice.dataset.choice !== item?.choice
    this.#choices.hidden = !item?.choice
  }

  // Keep a part's words and controls shown, as a click on its box does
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
        for (const line of group.querySelectorAll('.wire, .run, .hit')) line.setAttribute('d', path)
        for (const head of group.querySelectorAll('.tip, .tips')) head.setAttribute('d', tips)
      }
      this.#lines.get(item.id)?.forEach((line, k) => { line.textContent = now.name[k] ?? '' })
      for (const light of this.#lights) if (light.item === item) light.names = now.signals ?? []
    }
    this.#said = ''
  }

  // Change one line of a part's name: the controller program's version
  name(id, line, text) { this.#lines.get(id)[line].textContent = text }

  // One more sentence for a part's words, such as what a pack reports as; nothing takes it away again
  detail(id, text) { if (text) this.#details.set(id, text); else this.#details.delete(id) }

  // Light every part and link from the activity, at this time on the wall clock [s], and bring the words up to date
  light(activity, now, riding) {
    for (const light of this.#lights) {
      const step = light.names.length ? Math.round(activity.glow(light.names, now) * STEPS) : 0
      if (step !== light.step) { light.step = step; light.glow.style.opacity = step / STEPS }
    }
    const item = (this.#pointed ?? this.#chosen) && as(this.#pointed ?? this.#chosen, this.#linked)
    const lines = !item ? [] : !riding ? ['No ride is running.'] : facts(item, activity)
    const said = `${item?.id} ${this.#details.get(item?.id)} ${lines.join('|')}`
    if (said === this.#said) return
    this.#said = said
    this.#title.textContent = item ? item.title : 'How the simulator is put together'
    this.#kind.textContent = item?.kind ? KINDS[item.kind] : item ? `A link, ${item.flow === 'both' ? 'both ways' : 'one way'}` : ''
    this.#kind.className = `kind ${item?.kind ?? ''}`
    this.#about.textContent = item ? [item.about, this.#details.get(item.id)].filter(Boolean).join(' ') : HELP
    this.#facts.textContent = lines.join(' · ')
  }
}
