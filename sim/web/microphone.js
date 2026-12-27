// The page's control for the microphone input of KingSong's display program: off (a fixed level), a test tone, a test
// sweep, or this computer's microphone. It is self-contained: give it one element to fill and a way to send a message
// to the ride's worker, and tell it when a ride starts (ride()). It asks the browser for the microphone only when "this
// computer's microphone" is chosen, never before; the browser then asks the person. The sound goes from the browser's
// audio to the worker's simulated chip and nowhere else: nothing is recorded, stored or sent, and nothing is played.
// Without a microphone, or without permission, the fixed level stays, and the control says so.
// The pure parts (shown, music) and the control with stand-ins for the browser are tested in test/microphone.test.js.
import { FEED, resampler } from '../engine/microphone.js'

// The kinds of sound, with the words of the list
export const SOUNDS = [['off', 'Off: a fixed level'], ['tone', 'Test tone, 1 kHz'], ['sweep', 'Test sweep, 200 to 4,000 Hz'], ['live', "This computer's microphone"]]

// What is said for a state. real: the ride runs KingSong's display program. mode: the kind of sound. failed: why the
// computer's microphone could not be used, if it could not. Returns box (for the Architecture drawing's box), whose
// (fixed, made up or yours), listening, and words for under the control
export function shown({ real, mode, failed = null }) {
  if (!real) return { box: 'a fixed level', whose: 'fixed', listening: false, words: "Only KingSong's display program listens: choose it for the display and start a new ride. Our model of the display has no music mode." }
  if (mode === 'live') return { box: 'yours: listening', whose: 'yours', listening: true, words: "Listening to this computer's microphone. Nothing is recorded, stored or sent: the sound goes only to the simulated display." }
  if (mode === 'tone') return { box: 'a test tone', whose: 'made up', listening: false, words: 'A made-up tone of 1 kHz, a fifth of the range.' }
  if (mode === 'sweep') return { box: 'a test sweep', whose: 'made up', listening: false, words: 'A made-up tone that rises from 200 to 4,000 Hz in 4 s, and again.' }
  return { box: 'a fixed level', whose: 'fixed', listening: false,
    words: failed ? `This computer's microphone could not be used (${failed}): the fixed level stays.` : 'A fixed level: half of the range, so the display hears nothing.' }
}

// The phone's command 7D to the controller: music light on or off (docs/app.md, docs/display/reference.md "Microphone")
export function music(on) { return [0xAA, 0x55, on ? 1 : 0, ...new Array(13).fill(0), 0x7D, 0x14, 0x5A, 0x5A] }

export class MicrophoneControl {
  mode = 'off'                   // the kind of sound now
  changed = null                 // called after every change, for whoever shows the state elsewhere
  #real = false                  // the ride runs KingSong's display program
  #failed = null                 // why the computer's microphone could not be used
  #stream = null; #context = null; #node = null              // the browser's microphone while listening
  #send; #media; #Context

  // element: the element to fill. send(message): to the ride's worker. The rest are the browser's own, unless a test gives stand-ins
  constructor(element, { send, document = globalThis.document, media = globalThis.navigator?.mediaDevices, Context = globalThis.AudioContext ?? globalThis.webkitAudioContext } = {}) {
    this.#send = send; this.#media = media; this.#Context = Context
    const make = (tag, set = {}) => Object.assign(document.createElement(tag), set)
    this.select = make('select', { className: 'pill small' })
    for (const [value, text] of SOUNDS) this.select.append(make('option', { value, textContent: text }))
    this.select.value = 'off'
    this.light = make('span', { className: 'listening', textContent: '● Listening', hidden: true })
    this.stop = make('button', { className: 'pill small', textContent: 'Stop', hidden: true })
    this.music = make('input', { type: 'checkbox', checked: true })
    const label = make('label', { className: 'row' }), lights = make('label', { className: 'row', title: "What KingSong's app sends as command 7D. The wheel has it on as it comes." })
    label.append('Microphone ', this.select); lights.append(this.music, ' Music light on the wheel')
    this.words = make('span', { className: 'quiet more' })
    element.append(label, this.light, this.stop, lights, this.words)
    this.select.addEventListener('change', () => this.choose(this.select.value))
    this.stop.addEventListener('click', () => this.choose('off'))
    this.music.addEventListener('change', () => { this.#send({ phone: music(this.music.checked) }); this.changed?.() })
    this.#show()
  }

  // What is to be said now: see shown()
  get state() { return shown({ real: this.#real, mode: this.mode, failed: this.#failed }) }

  // A ride has started, with KingSong's display program or without: its worker is told the sound that is chosen. With
  // our display model nothing listens, so the microphone is let go
  ride(real) {
    this.#real = real
    if (!real) { this.#release(); this.mode = 'off' }
    else {
      this.#send({ microphone: { mode: this.mode } })
      if (!this.music.checked) this.#send({ phone: music(false) })
    }
    this.#show()
  }

  // Choose a kind of sound. Only 'live' asks the browser for the microphone
  async choose(mode) {
    this.#release(); this.#failed = null
    if (mode === 'live') {
      try { await this.#listen() } catch (error) { this.#release(); this.#failed = error?.name && error.name !== 'Error' ? error.name : error?.message ?? 'no microphone'; mode = 'off' }
    }
    this.mode = mode
    this.#send({ microphone: { mode } })
    this.#show()
  }

  // Ask for the microphone and pass what it hears to the worker, at the rate the chip is fed
  async #listen() {
    if (!this.#media?.getUserMedia || !this.#Context) throw new Error('this browser gives no microphone here')
    // as it comes: the browser's own echo and noise handling would change what the display hears
    this.#stream = await this.#media.getUserMedia({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } })
    const context = this.#context = new this.#Context(), resample = resampler(context.sampleRate, FEED)
    const node = this.#node = context.createScriptProcessor(2048, 1, 1), quiet = context.createGain()
    quiet.gain.value = 0                                     // the node only runs if it leads somewhere; nothing is played
    node.onaudioprocess = event => { const sound = resample(event.inputBuffer.getChannelData(0)); if (sound.length) this.#send({ sound: sound.slice() }) }
    context.createMediaStreamSource(this.#stream).connect(node); node.connect(quiet); quiet.connect(context.destination)
  }

  // Let the microphone go
  #release() {
    if (this.#node) { this.#node.onaudioprocess = null; this.#node.disconnect() }
    for (const track of this.#stream?.getTracks() ?? []) track.stop()
    this.#context?.close()
    this.#stream = this.#context = this.#node = null
  }

  // Bring the control's own elements in line with the state
  #show() {
    const state = this.state
    this.select.value = this.mode; this.select.disabled = this.music.disabled = !this.#real
    this.light.hidden = !state.listening; this.stop.hidden = this.mode === 'off'
    this.words.textContent = state.words
    this.changed?.()
  }
}
