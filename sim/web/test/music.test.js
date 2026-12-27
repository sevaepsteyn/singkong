// The Music panel (music.js): what the bars still need, in words and buttons, and the player with stand-ins for the page
// and for SoundCloud's own script. Nothing is fetched here: no request goes to SoundCloud and no sound is played.
// Run: node --test sim/web/test/music.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { TRACK, API, playerAddress, needs, sentence, Player } from '../music.js'

const ready = { live: true, ready: true, real: true, offered: true, powered: true, light: 1, sound: 'tab' }
const row = (state, id) => needs({ ...ready, ...state }).find(n => n.id === id)

test('the player\'s address: SoundCloud\'s widget with this one track, which does not start by itself', () => {
  const address = new URL(playerAddress())
  assert.equal(address.origin + address.pathname, 'https://w.soundcloud.com/player/')
  assert.equal(address.searchParams.get('url'), 'https://soundcloud.com/tycho/transformation-burning-man')
  assert.equal(address.searchParams.get('auto_play'), 'false')
  assert.equal(API, 'https://w.soundcloud.com/player/api.js'); assert.equal(TRACK.artist, 'Tycho')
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

// A stand-in for a document whose elements keep what is put into them, with a window that has SoundCloud's script or gets it
function page() {
  const made = [], view = { focus() { view.focused = (view.focused ?? 0) + 1 } }
  const doc = { defaultView: view, activeElement: null, head: null, createElement(tag) {
    const element = { tag, ownerDocument: doc, children: [], attributes: {}, append(...more) { this.children.push(...more) }, replaceChildren(...more) { this.children = more }, remove() { this.gone = true }, setAttribute(name, value) { this.attributes[name] = value }, blur() {} }
    made.push(element); return element
  } }
  doc.head = doc.createElement('head'); made.length = 0
  return { doc, view, made, place: doc.createElement('div') }
}
// A stand-in for SoundCloud's script: a widget that keeps what it is told, and lets a test raise its events
function soundcloud() {
  const told = [], events = {}
  const Widget = () => ({ play: () => told.push('play'), pause: () => told.push('pause'), bind: (name, run) => { events[name] = run } })
  Widget.Events = { READY: 'ready', PLAY: 'play', PAUSE: 'pause', FINISH: 'finish', ERROR: 'error' }
  return { SC: { Widget }, told, events }
}

test('the player: nothing of SoundCloud\'s is asked for until it is opened, then its script and its frame, once', () => {
  const p = page(), player = new Player(p.place)
  assert.deepEqual(p.made.filter(e => e.src), [])
  player.open(); player.open()
  assert.deepEqual(p.made.filter(e => e.src).map(e => [e.tag, e.src]), [['iframe', playerAddress()], ['script', API]])
  assert.equal(p.made.find(e => e.tag === 'iframe').allow, 'autoplay')
})

test('the player: a press on play before it is ready is kept; its events say how it stands; the keyboard comes back to the ride', () => {
  const p = page(), sc = soundcloud(), player = new Player(p.place); let changes = 0
  player.changed = () => changes++
  player.toggle()                                            // opens it, and remembers the wish
  assert.equal(player.state, 'loading')
  p.view.SC = sc.SC; p.made.find(e => e.tag === 'script').onload()
  assert.deepEqual(sc.told, []); sc.events.ready(); assert.deepEqual(sc.told, ['play'])
  p.doc.activeElement = p.made.find(e => e.tag === 'iframe')
  sc.events.play(); assert.equal(player.state, 'playing'); assert.equal(p.view.focused, 1)
  player.toggle(); assert.deepEqual(sc.told, ['play', 'pause']); sc.events.pause(); assert.equal(player.state, 'paused')
  sc.events.play(); sc.events.finish(); assert.equal(player.state, 'paused'); assert.ok(changes >= 4)
})

test('the player: without SoundCloud it says so, and the next press tries again', () => {
  const p = page(), player = new Player(p.place)
  player.open(); p.made.find(e => e.tag === 'script').onerror()
  assert.equal(player.state, 'failed'); assert.equal(player.opened, false)
  player.toggle(); assert.equal(player.state, 'loading'); assert.equal(p.made.filter(e => e.tag === 'script').length, 2)
})

test('the player: moved into another window it starts afresh there, and the old one is not heard any more', () => {
  const p = page(), other = page(), sc = soundcloud(), player = new Player(p.place)
  p.view.SC = sc.SC; player.open(); sc.events.ready(); sc.events.play()
  assert.equal(player.follow(), false)                       // still where it was
  p.place.ownerDocument = other.doc
  assert.equal(player.follow(), true); assert.equal(player.state, 'closed')
  player.open(); sc.events.play(); assert.equal(player.state, 'loading')
  assert.deepEqual(other.made.filter(e => e.src).map(e => e.tag), ['iframe', 'script'])
})

test('the page: a play button in the corner opens the panel, and no file of the page asks SoundCloud for anything on its own', () => {
  const html = readFileSync(new URL('../index.html', import.meta.url), 'utf8')
  assert.match(html, /<button id="music-near" data-panel="music"/); assert.match(html, /<section class="panel" id="music"[^>]*hidden>/)
  assert.match(html, /href="https:\/\/soundcloud\.com\/tycho\/transformation-burning-man"/)
  assert.doesNotMatch(html, /src="https?:/)
})
