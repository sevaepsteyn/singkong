// The page's microphone control (microphone.js): what it says in each state, what it sends to the worker, that it asks
// for the computer's microphone only when "this computer's microphone" is chosen, and that without one, or without
// permission, the fixed level stays and the page says so. The browser's parts are stood in for here: an element, a
// media source that grants or refuses, an audio context. No real microphone is asked for.
// Run: node --test sim/web/test/microphone.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { readFileSync } from 'node:fs'
import { SOUNDS, shown, MicrophoneControl } from '../microphone.js'
import { setting } from '../settings.js'
import { Remote } from '../remote.js'
import { FEED } from '../../engine/microphone.js'

// A stand-in for an element of the page: it keeps its children, its properties and its listeners
class Element {
  children = []; listeners = {}; hidden = false; disabled = false; textContent = ''; value = ''; checked = false; className = ''
  constructor(tag) { this.tag = tag }
  append(...more) { this.children.push(...more) }
  addEventListener(kind, run) { this.listeners[kind] = run }
  fire(kind) { return this.listeners[kind]?.({ target: this }) }
}
const page = { createElement: tag => new Element(tag) }

// A stand-in for the browser's media: it counts the askings, and grants a stream or refuses
function media(grant) {
  const asked = [], stopped = []
  return { asked, stopped, getUserMedia: async wanted => { asked.push(wanted); if (!grant) throw new Error('NotAllowedError'); return { getTracks: () => [{ stop: () => stopped.push(1) }] } } }
}

// A stand-in for an audio context at 48,000 samples a second: `hear(samples)` plays a piece of sound to whoever listens
function audio() {
  const made = { closed: 0, node: null }
  class Context {
    sampleRate = 48000; destination = {}
    createMediaStreamSource() { return { connect() {} } }
    createScriptProcessor() { return made.node = { connect() {}, disconnect() {}, onaudioprocess: null } }
    createGain() { return { gain: { value: 1 }, connect() {} } }
    close() { made.closed++ }
  }
  made.Context = Context
  made.hear = samples => made.node.onaudioprocess({ inputBuffer: { getChannelData: () => samples } })
  return made
}

function control({ grant = true } = {}) {
  const sent = [], lights = [], element = new Element('div'), sound = audio(), source = media(grant)
  const made = new MicrophoneControl(element, { send: message => sent.push(message), light: on => lights.push(on), document: page, media: source, Context: sound.Context })
  return { made, sent, lights, element, sound, source }
}

test('shown: what the Architecture box and the page say for each state, and whose the input is', () => {
  assert.deepEqual(SOUNDS.map(([mode]) => mode), ['off', 'tone', 'sweep', 'live', 'tab'])
  assert.deepEqual(shown({ real: true, mode: 'off' }), { box: 'a fixed level', whose: 'fixed', listening: false, words: 'A fixed level: half of the range, so the display hears nothing.' })
  assert.deepEqual([shown({ real: true, mode: 'tone' }).box, shown({ real: true, mode: 'tone' }).whose], ['a test tone', 'made up'])
  assert.deepEqual([shown({ real: true, mode: 'sweep' }).box, shown({ real: true, mode: 'sweep' }).whose], ['a test sweep', 'made up'])
  const live = shown({ real: true, mode: 'live' })
  assert.deepEqual([live.box, live.whose, live.listening], ['yours: listening', 'yours', true])
  assert.match(live.words, /Listening.*Nothing is recorded, stored or sent/)
  // with the small emulated display nothing listens, whatever was chosen
  const model = shown({ real: false, mode: 'tone' })
  assert.deepEqual([model.box, model.whose, model.listening], ['a fixed level', 'fixed', false])
  assert.match(model.words, /Only KingSong's display program listens/)
  // a refusal is said, and the level is the fixed one
  const refused = shown({ real: true, mode: 'off', failed: 'no permission' })
  assert.equal(refused.box, 'a fixed level'); assert.match(refused.words, /could not be used.*no permission.*fixed level stays/)
})

test('the music light\'s setting is the phone\'s command 7D as the controller takes it, with 1 for on and 0 for off', () => {
  // AA 55, 14 bytes of which the first is the value, the command, and the three bytes KingSong's app ends a message with
  assert.deepEqual(setting('music').write(1), [[0xAA, 0x55, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7D, 0x14, 0x5A, 0x5A]])
  const [off] = setting('music').write(0)
  assert.equal(off[2], 0); assert.equal(off.length, 20)
})

test('the control is off at first, asks for nothing, and is disabled with a reason while the small emulated display runs', () => {
  const c = control()
  assert.equal(c.made.mode, 'off'); assert.deepEqual(c.source.asked, []); assert.deepEqual(c.sent, [])
  assert.equal(c.made.select.disabled, true); assert.match(c.made.words.textContent, /Only KingSong's display program listens/)
  c.made.ride(true)
  assert.equal(c.made.select.disabled, false); assert.match(c.made.words.textContent, /fixed level/)
  assert.deepEqual(c.sent, [{ microphone: { mode: 'off' } }])
})

test('a test tone and a sweep are sent to the worker and need no microphone', async () => {
  const c = control(); c.made.ride(true); c.sent.length = 0
  await c.made.choose('tone'); await c.made.choose('sweep')
  assert.deepEqual(c.sent, [{ microphone: { mode: 'tone' } }, { microphone: { mode: 'sweep' } }])
  assert.deepEqual(c.source.asked, [])
  assert.equal(c.made.stop.hidden, false)
})

test('the computer\'s microphone is asked for only when chosen; its sound goes to the worker at the chip\'s rate; Stop ends it', async () => {
  const c = control(); c.made.ride(true); c.sent.length = 0
  await c.made.choose('live')
  assert.equal(c.source.asked.length, 1); assert.deepEqual(Object.keys(c.source.asked[0]), ['audio'])
  assert.deepEqual(c.sent, [{ microphone: { mode: 'live' } }])
  assert.equal(c.made.light.hidden, false); assert.match(c.made.words.textContent, /Listening/)
  c.sound.hear(new Float32Array(4800).fill(0.5))             // a tenth of a second at 48,000 a second
  assert.equal(c.sent.length, 2); assert.equal(c.sent[1].sound.length, FEED / 10); assert.ok(Math.abs(c.sent[1].sound[7] - 0.5) < 1e-6)
  c.made.stop.fire('click')
  assert.deepEqual(c.sent.at(-1), { microphone: { mode: 'off' } })
  assert.deepEqual([c.source.stopped.length, c.sound.closed, c.made.mode, c.made.light.hidden, c.made.select.value], [1, 1, 'off', true, 'off'])
})

// A stand-in for a tab that is shared: it counts the askings, and gives a picture, and a sound unless `sound` is false
function tab({ sound = true, wait = null } = {}) {
  const asked = [], stopped = [], track = kind => ({ kind, enabled: true, listeners: {}, stop() { stopped.push(kind) }, addEventListener(name, run) { this.listeners[name] = run } })
  const picture = track('video'), heard = track('audio'), tracks = sound ? [picture, heard] : [picture]
  return { asked, stopped, picture, heard, getDisplayMedia: async wanted => { asked.push(wanted); await wait; return { getTracks: () => tracks, getAudioTracks: () => tracks.filter(t => t.kind === 'audio'), getVideoTracks: () => [picture] } } }
}

test('the tab\'s own sound: asked for with the browser\'s sharing question, this tab first; it goes the microphone\'s way, and the picture is switched off', async () => {
  const c = control(), media = tab(), view = { navigator: { mediaDevices: media }, AudioContext: c.sound.Context }; c.made.ride(true); c.sent.length = 0
  await c.made.choose('tab', view)
  assert.deepEqual(c.source.asked, [])                       // the computer's microphone is not touched
  const [wanted] = media.asked
  assert.equal(wanted.preferCurrentTab, true); assert.equal(wanted.selfBrowserSurface, 'include'); assert.equal(wanted.audio.suppressLocalAudioPlayback, false); assert.ok(wanted.video)
  assert.equal(media.picture.enabled, false)
  assert.deepEqual([c.made.mode, c.made.light.hidden, c.made.state.box], ['tab', false, 'this tab: listening'])
  assert.match(c.made.words.textContent, /this tab.*Nothing is recorded, stored or sent/)
  assert.deepEqual(c.sent, [{ microphone: { mode: 'live' } }])          // to the worker it is live sound like any other
  c.sound.hear(new Float32Array(4800).fill(0.5)); assert.equal(c.sent.at(-1).sound.length, FEED / 10)
  // a new ride goes on listening
  c.sent.length = 0; c.made.ride(true); assert.deepEqual(c.sent, [{ microphone: { mode: 'live' } }])
  // the browser's own "Stop sharing" ends it, and the page says so
  media.heard.listeners.ended()
  assert.deepEqual([c.made.mode, media.stopped], ['off', ['video', 'audio']]); assert.deepEqual(c.sent.at(-1), { microphone: { mode: 'off' } })
  assert.match(c.made.words.textContent, /sharing was stopped/)
})

test('a tab shared without its sound, or a browser that cannot share, is told apart and leaves the fixed level', async () => {
  const c = control(), media = tab({ sound: false }); c.made.ride(true)
  await c.made.choose('tab', { navigator: { mediaDevices: media }, AudioContext: c.sound.Context })
  assert.equal(c.made.mode, 'off'); assert.deepEqual(media.stopped, ['video']); assert.match(c.made.words.textContent, /tab audio/)
  await c.made.choose('tab', { navigator: { mediaDevices: {} }, AudioContext: c.sound.Context })
  assert.equal(c.made.mode, 'off'); assert.match(c.made.words.textContent, /cannot share/)
})

test('an answer that comes after another sound was chosen is let go at once', async () => {
  let answer; const c = control(), media = tab({ wait: new Promise(done => { answer = done }) }); c.made.ride(true); c.sent.length = 0
  const asking = c.made.choose('tab', { navigator: { mediaDevices: media }, AudioContext: c.sound.Context })
  await c.made.choose('tone'); answer(); await asking
  assert.deepEqual([c.made.mode, media.stopped], ['tone', ['video', 'audio']]); assert.deepEqual(c.sent, [{ microphone: { mode: 'tone' } }])
  // and so it is when the ride has lost KingSong's display meanwhile
  let later; const slow = tab({ wait: new Promise(done => { later = done }) })
  const again = c.made.choose('tab', { navigator: { mediaDevices: slow }, AudioContext: c.sound.Context })
  c.made.ride(false); later(); await again
  assert.deepEqual([c.made.mode, slow.stopped], ['off', ['video', 'audio']])
})

test('without permission, or without a microphone, the fixed level stays and the page says so', async () => {
  const c = control({ grant: false }); c.made.ride(true); c.sent.length = 0
  await c.made.choose('live')
  assert.equal(c.made.mode, 'off'); assert.equal(c.made.select.value, 'off'); assert.equal(c.made.light.hidden, true)
  assert.match(c.made.words.textContent, /could not be used.*fixed level stays/)
  assert.deepEqual(c.sent, [{ microphone: { mode: 'off' } }])
  // a browser with no way to ask at all
  const none = new MicrophoneControl(new Element('div'), { send: () => {}, document: page, media: undefined, Context: undefined }); none.ride(true)
  await none.choose('live')
  assert.equal(none.mode, 'off'); assert.match(none.words.textContent, /could not be used/)
})

test('a new ride gets the sound that is chosen; a ride with the small emulated display stops the listening', async () => {
  const c = control(); c.made.ride(true); await c.made.choose('live'); c.sent.length = 0
  c.made.ride(true)                                          // a new worker, KingSong's display again
  assert.deepEqual(c.sent, [{ microphone: { mode: 'live' } }])
  c.made.ride(false)                                         // the small one: nothing listens, so the microphone is let go
  assert.deepEqual([c.made.mode, c.source.stopped.length, c.made.select.disabled], ['off', 1, true])
})

test('the music light switch asks for the setting, again in a new ride if it is off; a change is told to the page', async () => {
  const c = control(); let told = 0
  c.made.changed = () => told++
  c.made.ride(true); c.made.wheel(5, true); c.made.wheel(6, true); c.sent.length = 0
  c.made.music.checked = false; c.made.music.fire('change')
  assert.deepEqual([c.sent, c.lights], [[], [false]])
  c.made.ride(true); c.made.wheel(5, true); c.made.wheel(6, true); assert.deepEqual(c.lights, [false, false])          // a new ride's wheel has it on, so it is told again
  c.made.music.checked = true; c.made.music.fire('change'); c.made.ride(true); c.made.wheel(5, true); c.made.wheel(6, true)
  assert.deepEqual(c.lights, [false, false, true])                       // on is as the wheel comes: a new ride is told nothing
  // the Music panel's button asks the same way, and the tick follows
  c.made.music.checked = false; c.made.lightUp(true)
  assert.equal(c.made.music.checked, true); assert.equal(c.lights.at(-1), true)
  await c.made.choose('tone')
  assert.ok(told >= 2)
})

test('the music light set while the wheel is off is asked for half a second after it is switched on, once, and the last choice counts', () => {
  const c = control(), set = on => { c.made.music.checked = on; c.made.music.fire('change') }
  c.made.ride(true); c.made.wheel(1, false); set(false)
  assert.deepEqual(c.lights, [], 'a wheel that is off takes no command')
  c.made.wheel(2, false); c.made.wheel(3, true); c.made.wheel(3.4, true); assert.deepEqual(c.lights, [])
  c.made.wheel(3.6, true); c.made.wheel(5, true); assert.deepEqual(c.lights, [false])
  c.made.wheel(6, false); set(true); set(false); set(true); c.made.wheel(7, true); c.made.wheel(8, true)
  assert.deepEqual(c.lights, [false, true])
  c.made.wheel(9, false); c.made.wheel(10, true); c.made.wheel(11, true); assert.deepEqual(c.lights, [false, true], 'the wheel keeps it in its flash')
  set(false); c.made.ride(true); c.made.wheel(0, false); c.made.wheel(1, true); c.made.wheel(2, true); assert.deepEqual(c.lights, [false, true, false, false])
})

test('the page: the control has its place in the Architecture panel, the worker takes its two messages, and the switch goes the Wheel settings panel\'s way', () => {
  const html = readFileSync(new URL('../index.html', import.meta.url), 'utf8'), worker = readFileSync(new URL('../worker.js', import.meta.url), 'utf8')
  assert.match(html, /<div class="choice" data-choice="microphone" hidden>\s*<div id="microphone"><\/div>/)
  for (const message of ['data.microphone', 'data.sound']) assert.ok(worker.includes(message), message)
  // the switch sends nothing of its own: it is a change of the Wheel settings panel's "music", which goes out as that panel's do
  assert.match(readFileSync(new URL('../app.js', import.meta.url), 'utf8'), /new MicrophoneControl\([^\n]*light: on => remote\.set\('music', on \? 1 : 0, /)
  const out = []; new Remote(commands => out.push(...commands)).set('music', 0, 0)
  assert.deepEqual(out[0], setting('music').write(0)[0])
})
