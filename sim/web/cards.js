// The cards of the Architecture drawing: what a part or a line is, its numbers and its choice. Each card stands by itself: any
// number can be open, each can be dragged by its heading, and its ↗ opens it in a window of its own (windows.js). A card is
// filled the moment it opens, not with the next picture: a browser draws no pictures for a page that is out of sight, as
// the page is behind the Architecture panel's own window, and the card would stand there empty.
import { KINDS, facts } from './architecture.js'
import { spread } from './choices.js'
import { beside } from './viewport.js'
import { lie } from './panels.js'

const EDGE = 8, OVER = 500                           // between a card and the window's edge; cards lie over the panels and under the notices
const TALL = 460, TALLER = 560                       // no card in a page is taller, so that several have room: its body scrolls; the second is for a wide one (style.css has the same numbers)
const STRIP = 62                                     // the notices and the wheel's own buttons at the foot of the page: a card is not put over them

// The id of the card a part or a line has. Boxes that carry the same choice share one card, as the choice's controls exist once
export const cardOf = item => `card-${item.choice ? `choice-${item.choice}` : item.id}`

// What a card says. activity: nothing before the first picture of the page. more: one more sentence for this part
export function words(item, { activity = null, riding = false, more = '' } = {}) {
  return {
    title: item.title, kind: item.kind ? KINDS[item.kind] : `A link, ${item.flow === 'both' ? 'both ways' : 'one way'}`,
    facts: (riding && activity ? facts(item, activity) : ['No ride is running.']).join(' · '), about: [item.about, more].filter(Boolean).join(' '),
  }
}

export class Cards {
  #cards = new Map()             // id -> { root, item, title, kind, facts, about, choices, again, at: its place, moved: dragged, opener, size: what it was last placed for }
  #home; #windows; #say; #choice; #more; #changed; #ride; #ready; #front = 0

  // home: the page. windows: find() of windows.js. say(item): the words now. choice(name): the element with a choice's controls. more(item): one more
  // element for a part's card, over its words, or null; such a card is wider. changed(): a card
  // opened, closed or turned to another part. ride(): starts a new ride, if ready() says there is a program for it
  constructor({ home, windows, say, choice, more = () => null, changed = () => {}, ride = () => {}, ready = () => true }) {
    this.#home = home; this.#windows = windows; this.#say = say; this.#choice = choice; this.#more = more; this.#changed = changed; this.#ride = ride; this.#ready = ready
  }

  // The parts whose cards are open now
  get items() { return [...this.#cards.values()].filter(card => !card.root.hidden).map(card => card.item) }
  shows(item) { return this.items.includes(item) }

  // A new card for a part, closed
  #make(item) {
    const add = (parent, name, kind, text = '') => { const element = this.#home.createElement(name); element.className = kind; element.textContent = text; parent.append(element); return element }
    const root = add(this.#home.body, 'section', 'card'), heading = add(root, 'h2', ''), said = add(heading, 'span', '')
    root.id = cardOf(item); root.hidden = true; root.setAttribute('role', 'dialog')
    const card = { root, item, title: add(said, 'b', ''), kind: add(said, 'small', 'kind'), at: null, moved: false, opener: null, size: '', tall: TALL }
    const close = add(heading, 'button', 'close', '×'); close.setAttribute('aria-label', 'Close the card')
    const body = card.body = add(root, 'div', 'body')
    if (item.choice) {
      card.choices = add(body, 'div', 'choices'); const controls = this.#choice(item.choice); controls.hidden = false; card.choices.append(controls)
      card.again = add(card.choices, 'button', 'pill small', 'Start a new ride'); card.again.addEventListener('click', () => this.#ride())
      card.choices.addEventListener('change', () => { this.lists(); this.#settle(card) })          // one choice can change the other lists
    }
    card.facts = add(body, 'p', 'facts')
    const more = this.#more(item)
    if (more) { root.className = 'card wide'; card.tall = TALLER; body.append(more) }
    card.about = add(body, 'p', 'about')
    close.addEventListener('click', () => this.#close(card, true))
    root.addEventListener('keydown', event => { if (event.key === 'Escape') { event.stopPropagation(); this.#close(card, true) } })
    root.addEventListener('pointerdown', () => this.#raise(card))
    heading.addEventListener('pointerdown', down => {
      if (down.target.closest('button') || this.#windows.out(root.id)) return
      const box = root.getBoundingClientRect(), dx = down.clientX - box.left, dy = down.clientY - box.top
      const move = event => { card.at = { left: event.clientX - dx, top: event.clientY - dy }; card.moved = true; this.#settle(card) }
      heading.setPointerCapture(down.pointerId); heading.addEventListener('pointermove', move)
      for (const end of ['pointerup', 'pointercancel']) heading.addEventListener(end, () => heading.removeEventListener('pointermove', move), { once: true })
    })
    // its window closed: the card is closed too, and nothing goes back into the page. Its ↙ puts it back
    this.#windows.add(root, { kept: false, gone: () => { root.hidden = true; this.#changed() } })
    this.#cards.set(root.id, card)
    return card
  }

  // Open the card of a part, or bring the one that is open to it. at: the box on the screen that it goes beside, in the
  // window it was clicked in (place, a document). opener: what the keyboard goes back to, and then it goes into the card
  open(item, at, place = this.#home, opener = null) {
    const card = this.#cards.get(cardOf(item)) ?? this.#make(item), { root } = card, out = this.#windows.out(root.id)
    const same = !root.hidden && root.ownerDocument === place
    card.item = item; card.opener = opener; root.hidden = false
    this.#fill(card); this.#list(card)
    if (out) out.focus()
    else {
      if (root.ownerDocument !== place) { place.body.append(root); card.moved = false }
      this.#raise(card)
      if (!same || !card.moved) this.#put(card, at)
    }
    card.body.scrollTop = 0; this.#changed()
    if (opener) this.#into(card)
  }

  // A click on a part: its card opens, or closes if it is open here. One in a window of its own comes to the front instead
  toggle(item, at, place, opener) {
    const card = this.#cards.get(cardOf(item))
    if (card && !card.root.hidden && card.item === item && card.root.ownerDocument === place) this.#close(card, false)
    else this.open(item, at, place, opener)
  }

  // Close a card, wherever it is. back: give the keyboard back to where the card was opened from
  #close(card, back) {
    card.root.hidden = true; this.#windows.dock(card.root.id); this.#changed()
    if (back) card.opener?.focus({ preventScroll: true })
  }

  close(item) { const card = this.#cards.get(cardOf(item)); if (card && card.item === item) this.#close(card, false) }

  // Close the card that lies over the others in this window. False if there is none
  closeFront(place) {
    const [card] = [...this.#cards.values()].filter(({ root }) => !root.hidden && root.ownerDocument === place && !this.#windows.out(root.id)).sort((a, b) => b.root.style.zIndex - a.root.style.zIndex)
    if (card) this.#close(card, true)
    return Boolean(card)
  }

  // An open card goes on with another part that carries the same choice, where it is
  turn(from, to) { const card = this.#cards.get(cardOf(from)); if (card?.item === from) { card.item = to; this.#fill(card); this.#changed() } }

  // The words and numbers of every open card as they are now, and its place if its size or its window's has changed
  tell() { for (const card of this.#cards.values()) if (!card.root.hidden) { this.#fill(card); this.#settle(card) } }

  // Write out the lists of the open choices again, as they are now
  lists() { for (const card of this.#cards.values()) if (!card.root.hidden) this.#list(card) }
  #list(card) {
    if (!card.choices) return
    for (const select of card.choices.querySelectorAll('select[data-list]')) spread(select)
    card.again.hidden = card.item.choice === 'microphone' || !this.#ready()       // the microphone works at once in the ride there is
  }

  #fill(card) {
    const now = this.#say(card.item), put = (element, text) => { if (element.textContent !== text) element.textContent = text }
    for (const name of ['title', 'kind', 'facts', 'about']) put(card[name], now[name])
    const kind = `kind ${card.item.kind ? now.colour ?? card.item.kind : ''}`
    if (card.kind.className !== kind) card.kind.className = kind
    if (card.root.getAttribute('aria-label') !== now.title) card.root.setAttribute('aria-label', now.title)
  }

  #raise(card) { if (!this.#front || Number(card.root.style.zIndex) !== OVER + this.#front) card.root.style.zIndex = OVER + ++this.#front }

  // Put a card beside a box, and off the other cards if there is room
  #put(card, at) {
    const { root } = card, place = root.ownerDocument, view = place.defaultView
    const others = [...this.#cards.values()].filter(other => other !== card && !other.root.hidden && other.root.ownerDocument === place).map(other => other.root.getBoundingClientRect())
    root.style.maxHeight = ''
    card.at = beside([at.left, at.top, at.width, at.height], { width: root.offsetWidth, height: root.offsetHeight }, { width: view.innerWidth, height: view.innerHeight - this.#foot(place) + EDGE }, others)
    card.moved = false; card.size = ''; this.#settle(card)
  }

  // How much of a window's foot is kept free: the strip is in the page only
  #foot(place) { return place === this.#home ? STRIP : EDGE }

  // Keep a card inside its window: the whole of it, or its heading if it was dragged
  #settle(card) {
    const { root, body } = card, view = root.ownerDocument.defaultView
    if (!view || !card.at || this.#windows.out(root.id)) return
    const height = Math.min(card.tall, root.offsetHeight - body.clientHeight + body.scrollHeight), size = [height, root.offsetWidth, view.innerWidth, view.innerHeight, card.at.left, card.at.top].join()
    if (size === card.size) return
    card.size = size
    const { left, top, most } = lie({ ...card.at, width: root.offsetWidth, height }, { room: { width: view.innerWidth, height: view.innerHeight }, head: 0, foot: this.#foot(root.ownerDocument), moved: card.moved })
    Object.assign(root.style, { left: `${left}px`, top: `${top}px`, maxHeight: `${Math.min(card.tall, most)}px` })
  }

  // Take the keyboard into the card: to its first control, or its ×
  #into({ root, choices }) { ([...choices?.querySelectorAll('button, select, input') ?? []].find(control => control.offsetParent && !control.disabled) ?? root.querySelector('.close')).focus() }
}
