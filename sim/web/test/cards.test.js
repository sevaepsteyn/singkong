// The Architecture drawing's cards. Run: node --test sim/web/test/cards.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { PARTS, LINKS } from '../architecture.js'
import { Cards, cardOf, words } from '../cards.js'

// As much of a browser's page as the cards use: elements that hold text and each other
class Element {
  constructor(page) { Object.assign(this, { ownerDocument: page, children: [], style: {}, textContent: '', className: '', hidden: false, attributes: {}, on: {}, offsetWidth: 330, offsetHeight: 200, clientHeight: 100, scrollHeight: 100 }) }
  append(child) { child.parent?.children.splice(child.parent.children.indexOf(child), 1); child.parent = this; this.children.push(child); const own = e => { e.ownerDocument = this.ownerDocument; e.children.forEach(own) }; own(child) }
  setAttribute(name, value) { this.attributes[name] = value }
  getAttribute(name) { return this.attributes[name] ?? null }
  addEventListener(name, act) { this.on[name] = act }
  getBoundingClientRect() { return { left: parseFloat(this.style.left), top: parseFloat(this.style.top), width: 330, height: 200 } }
  querySelectorAll() { return [] }
}
function sheet() { const page = { defaultView: { innerWidth: 1400, innerHeight: 900 }, createElement: () => new Element(page) }; page.body = new Element(page); return page }
const part = id => PARTS.find(p => p.id === id), box = { left: 100, top: 100, width: 120, height: 40 }

// Cards on such a page, with the windows they are in kept in a map
function setup() {
  const home = sheet(), outs = new Map(), gone = new Map(), docked = []
  const windows = { add: (root, { gone: act }) => gone.set(root.id, act), out: id => outs.get(id), dock: id => { docked.push(id); outs.delete(id) } }
  const controls = new Map(), cards = new Cards({ home, windows, say: item => words(item), choice: name => { if (!controls.has(name)) controls.set(name, new Element(home)); return controls.get(name) } })
  const root = id => home.body.children.find(card => card.id === cardOf(part(id)))
  return { home, outs, gone, docked, cards, root }
}

test('a card has its title and its words the moment it opens, with no picture drawn after the click', () => {
  const { cards, home, root } = setup()
  for (const item of [...PARTS, ...LINKS]) {
    cards.open(item, box, home)
    const card = home.body.children.find(c => c.id === cardOf(item)), [heading, body] = card.children
    assert.equal(heading.children[0].children[0].textContent, item.title); assert.ok(item.title, item.id)
    assert.ok(heading.children[0].children[1].textContent, item.id)
    assert.equal(body.children.at(-1).textContent, item.about); assert.ok(item.about, item.id)
    assert.ok(parseFloat(card.style.left) >= 0 && parseFloat(card.style.top) >= 0, item.id)
  }
  assert.equal(root('lean').hidden, false)
})

test('cards are independent: opening one leaves the others, a second click closes only its own', () => {
  const { cards, home, root } = setup()
  for (const id of ['program', 'pack3', 'lean']) cards.toggle(part(id), box, home)
  assert.deepEqual(cards.items.map(i => i.id), ['program', 'pack3', 'lean'])
  cards.toggle(part('pack3'), box, home)
  assert.deepEqual(cards.items.map(i => i.id), ['program', 'lean']); assert.equal(root('pack3').hidden, true)
})

test('boxes with the same choice share a card, which turns to the box that was clicked', () => {
  const { cards, home } = setup()
  assert.equal(cardOf(part('pack3')), cardOf(part('pack4'))); assert.equal(cardOf(part('display')), cardOf(part('displayProgram')))
  cards.toggle(part('pack3'), box, home); cards.toggle(part('pack4'), box, home)
  assert.deepEqual(cards.items.map(i => i.id), ['pack4'])
  const apart = [...PARTS, ...LINKS].filter(i => !i.choice).map(cardOf)
  assert.equal(new Set(apart).size, apart.length)
})

test('a card in a window of its own: a click on its box brings it to the front, and its window closed closes it', () => {
  const { cards, home, outs, gone, root } = setup(), id = cardOf(part('charger')); let fronts = 0
  cards.toggle(part('charger'), box, home)
  const child = sheet(); child.body.append(root('charger')); outs.set(id, { focus: () => { fronts++ } })
  const card = child.body.children[0]
  cards.toggle(part('charger'), box, home); cards.toggle(part('lean'), box, home)
  assert.equal(fronts, 1); assert.equal(card.hidden, false); assert.equal(card.ownerDocument, child)
  assert.deepEqual(cards.items.map(i => i.id), ['charger', 'lean'])
  outs.delete(id); gone.get(id)()
  assert.deepEqual(cards.items.map(i => i.id), ['lean'])
})

test('the boxes for numbers do not ask the browser for old entries: its list can come up with nothing in it', () => {
  const page = readFileSync(new URL('../index.html', import.meta.url), 'utf8')
  for (const [input] of page.matchAll(/<input type="number"[^>]*>/g)) assert.match(input, /autocomplete="off"/)
})
