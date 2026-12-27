// The Music panel (music.js): what the bars still need, in words and buttons, and the player with stand-ins for the page
// and its window. Nothing is fetched here: no request goes to SoundCloud and no sound is played.
// Run: node --test sim/web/test/music.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { TRACK, playerAddress, needs, sentence, Player } from '../music.js'

const ready = { live: true, ready: true, real: true, offered: true, powered: true, light: 1, sound: 'tab' }
const row = (state, id) => needs({ ...ready, ...state }).find(n => n.id === id)

test('the player\'s address: SoundCloud\'s widget with this one track, which does not start by itself', () => {
  const address = new URL(playerAddress())
  assert.equal(address.origin + address.pathname, 'https://w.soundcloud.com/player/')
  assert.equal(address.searchParams.get('url'), 'https://soundcloud.com/tycho/transformation-burning-man')
  assert.equal(address.searchParams.get('auto_play'), 'false')
  assert.equal(TRACK.artist, 'Tycho')
})

test('needs: with everything in place nothing is asked for, and the bars are said to follow', () => {
  const all = needs(ready)
  assert.deepEqual(all.map(n => n.id), ['display', 'power', 'light', 'sound']); assert.ok(all.every(n => n.ok))
  assert.match(sentence(all), /follow the sound/)
})

test('needs: each missing thing has its own words and its button', () => {
  assert.deepEqual([row({ real: false }, 'display').ok, row({ real: false }, 'display').act], [false, "Use KingSong's display"])
  assert.match(row({ real: false }, 'display').text, /small emulated display.*no music bars/)
  // no display file in this copy: nothing to press
  assert.equal(row({ real: false, offered: false }, 'display').act, null); assert.match(row({ real: false, offered: false }, 'display').text, /no display program was found/i)
  assert.equal(row({ powered: false }, 'power').act, 'Switch it on')
  assert.equal(row({ powered: false, ready: false }, 'power').act, null)
  assert.equal(row({ light: 0 }, 'light').act, 'Turn it on')
  // the setting cannot be read: said, and not counted as missing
  assert.equal(row({ light: undefined }, 'light').ok, true); assert.match(row({ light: undefined }, 'light').text, /not known/)
  // off, a wheel takes no settings: the button waits
  assert.equal(row({ light: 0, powered: false }, 'light').act, null)
  for (const sound of ['off', 'tone', 'sweep']) assert.equal(row({ sound }, 'sound').ok, false, sound)
  assert.equal(row({ sound: 'live' }, 'sound').ok, true)
  // sound cannot be handed over while nothing listens
  assert.equal(row({ sound: 'off', real: false }, 'sound').act, null); assert.equal(row({ sound: 'off' }, 'sound').act, "Share this tab's sound")
  assert.match(sentence(needs({ ...ready, real: false, sound: 'off' })), /2 things/)
  assert.match(sentence(needs({ ...ready, sound: 'off' })), /1 thing /)
  assert.equal(needs({ ...ready, live: false, ready: false, real: false }).find(n => n.id === 'display').ok, false)
})

// A stand-in for a document whose elements keep what is put into them, with a window that keeps its listeners
function page() {
  const made = [], view = { listeners: {}, focused: 0, focus() { view.focused++ }, addEventListener(name, run) { view.listeners[name] = run }, setTimeout: run => run() }
  const doc = { defaultView: view, activeElement: null, createElement(tag) {
    const element = { tag, ownerDocument: doc, children: [], replaceChildren(...more) { this.children = more }, setAttribute() {}, blur() {} }
    made.push(element); return element
  } }
  const place = doc.createElement('div'); made.length = 0
  return { doc, view, made, place }
}

test('the player: nothing is asked of SoundCloud until it is opened, then one frame of theirs and no script', () => {
  const p = page(), player = new Player(p.place)
  assert.deepEqual(p.made, []); assert.equal(player.opened, false)
  player.open(); player.open()
  assert.deepEqual(p.made.map(e => [e.tag, e.src]), [['iframe', playerAddress()]]); assert.deepEqual(p.place.children, p.made)
})

test('the player: a click in the frame gives the keyboard back to the ride; the Tab key may stay in it', () => {
  const p = page(), player = new Player(p.place); player.open()
  const [frame] = p.made
  p.view.listeners.blur(); assert.equal(p.view.focused, 0)               // another window was chosen
  p.doc.activeElement = frame; p.view.listeners.blur(); assert.equal(p.view.focused, 1)
  p.view.listeners.keydown({ key: 'Tab' }); p.view.listeners.blur(); assert.equal(p.view.focused, 1)
  p.view.listeners.pointerdown(); p.view.listeners.blur(); assert.equal(p.view.focused, 2)
})

test('the player: moved into another window it is opened afresh there', () => {
  const p = page(), other = page(), player = new Player(p.place)
  player.open(); assert.equal(player.follow(), false)
  p.place.ownerDocument = other.doc
  assert.equal(player.follow(), true); assert.equal(player.opened, false)
  player.open(); assert.deepEqual(other.made.map(e => e.tag), ['iframe'])
})

test('the page: a play button in the corner opens the panel, and no file of the page asks SoundCloud for anything on its own', () => {
  const html = readFileSync(new URL('../index.html', import.meta.url), 'utf8')
  assert.match(html, /<button id="music-near" data-panel="music"/); assert.match(html, /<section class="panel" id="music"[^>]*hidden>/)
  assert.match(html, /href="https:\/\/soundcloud\.com\/tycho\/transformation-burning-man"/)
  assert.doesNotMatch(html, /src="https?:/)
  // nothing of SoundCloud's runs in this page: neither their script's address nor a way to add a script
  for (const file of ['music.js', 'app.js', 'index.html']) assert.doesNotMatch(readFileSync(new URL(`../${file}`, import.meta.url), 'utf8'), /player\/api\.js|createElement\('script'\)/, file)
})
