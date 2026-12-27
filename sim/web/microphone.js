// The page's control for the microphone input of KingSong's display program: off (a fixed level), a test tone, a test
// sweep, this computer's microphone, or the sound of the tab itself, for the Music panel (music.js). It is self-contained:
// give it one element to fill and a way to send a message to the ride's worker, and tell it when a ride starts (ride()).
// It asks the browser for the microphone only when "this computer's microphone" is chosen, and to share the tab only
// when the tab's sound is; the browser then asks the person. The sound goes from the browser's
// audio to the worker's simulated chip and nowhere else: nothing is recorded, stored or sent, and nothing is played.
// Without a microphone, or without permission, the fixed level stays, and the control says so.
// The pure parts (shown) and the control with stand-ins for the browser are tested in test/microphone.test.js.
import { FEED, resampler } from '../engine/microphone.js'

// The kinds of sound, with the words of the list
export const SOUNDS = [['off', 'Off: a fixed level'], ['tone', 'Test tone, 1 kHz'], ['sweep', 'Test sweep, 200 to 4,000 Hz'], ['live', "This computer's microphone"], ['tab', "This tab's own sound, such as the Music panel's"]]
// Which of them listen to something real
const LISTENS = ['live', 'tab']
// What the browser is asked for a tab's sound: this tab first in its question, the sound untouched and still played by the
// speakers. A browser gives no sound without a picture, so the smallest is asked for, and switched off
const TAB = { audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false, suppressLocalAudioPlayback: false },
  video: { displaySurface: 'browser', width: 16, height: 16, frameRate: 1 }, preferCurrentTab: true, selfBrowserSurface: 'include', systemAudio: 'exclude', surfaceSwitching: 'exclude' }

// What is said for a state. real: the ride runs KingSong's display program. mode: the kind of sound. failed: why the
// computer's microphone or the tab's sound could not be used, if it could not; asked: which of the two that was. Returns box (for the Architecture drawing's box), whose
// (fixed, made up or yours), listening, and words for under the control
export function shown({ real, mode, failed = null, asked = 'live' }) {
  if (!real) return { box: 'a fixed level', whose: 'fixed', listening: false, words: "Only KingSong's display program listens: choose it at the display's box. The small emulated display has no music mode." }
  if (mode === 'live') return { box: 'yours: listening', whose: 'yours', listening: true, words: "Listening to this computer's microphone. Nothing is recorded, stored or sent: the sound goes only to the simulated display." }
  if (mode === 'tab') return { box: 'this tab: listening', whose: 'yours', listening: true, words: 'Listening to the sound of this tab: the music, and the page\'s own beeps. Nothing is recorded, stored or sent: the sound goes only to the simulated display.' }
  if (mode === 'tone') return { box: 'a test tone', whose: 'made up', listening: false, words: 'A made-up tone of 1 kHz, a fifth of the range.' }
  if (mode === 'sweep') return { box: 'a test sweep', whose: 'made up', listening: false, words: 'A made-up tone that rises from 200 to 4,000 Hz in 4 s, and again.' }
  return { box: 'a fixed level', whose: 'fixed', listening: false,
    words: failed ? `${asked === 'tab' ? "This tab's sound" : "This computer's microphone"} could not be used (${failed}): the fixed level stays.` : 'A fixed level: half of the range, so the display hears nothing.' }
}

const READY = 0.5                // seconds after the wheel's power-on until it is asked for the music light; made up (2.55 takes the command at once)

export class MicrophoneControl {
  mode = 'off'                   // the kind of sound now
  changed = null                 // called after every change, for whoever shows the state elsewhere
  #real = false                  // the ride runs KingSong's display program
  #failed = null                 // why the computer's microphone or the tab's sound could not be used
  #asked = 'live'                // which of the two was asked for last
  #choice = 0                    // counts the choices, so that a late answer of the browser is known as late
  #wish = null                   // the music light to ask for once the wheel is on, or null: a wheel that is off takes no command
  #on = null                     // when the wheel was switched on, in its own time; null while it is off
  #stream = null; #context = null; #node = null              // the browser's microphone or tab while listening
  #send; #light; #media; #Context

  // element: the element to fill. send(message): to the ride's worker. light(on): set the
  // wheel's music light, which is a setting of KingSong's app (settings.js, command 7D). The rest are the browser's own, unless a test gives stand-ins
  constructor(element, { send, light, document = globalThis.document, media = globalThis.navigator?.mediaDevices, Context = globalThis.AudioContext ?? globalThis.webkitAudioContext } = {}) {
    this.#send = send; this.#light = light; this.#media = media; this.#Context = Context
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
    this.music.addEventListener('change', () => this.lightUp(this.music.checked))
    this.#show()
  }

  // What is to be said now: see shown()
  get state() { return shown({ real: this.#real, mode: this.mode, failed: this.#failed, asked: this.#asked }) }

  // Why the last listening did not come about or ended, or null
  get failure() { return this.#failed }

  // A ride has started, with KingSong's display program or without: its worker is told the sound that is chosen. With
  // the small emulated display nothing listens, so the microphone is let go. A new ride's wheel is off and has the music light on
  ride(real) {
    this.#real = real; this.#on = null; this.#wish = real && !this.music.checked ? false : null
    if (!real) { this.#choice++; this.#release(); this.mode = 'off' }
    else this.#send({ microphone: { mode: this.#kind } })
    this.#show()
  }

  // The kind of sound for the worker: to it all real sound is alike
  get #kind() { return LISTENS.includes(this.mode) ? 'live' : this.mode }

  // Switch the wheel's music light, by the tick here or from elsewhere in the page: the tick follows. Kept for later while the wheel is off
  lightUp(on) { this.music.checked = on; if (this.#on === null) this.#wish = on; else { this.#wish = null; this.#light(on) }; this.changed?.() }

  // Call this with every picture of the ride: the wheel's time [s], and whether it is on. What was asked for while it was off goes out
  wheel(time, powered) {
    if (!powered) { this.#on = null; return }
    this.#on ??= time
    if (this.#wish !== null && time - this.#on >= READY) { const on = this.#wish; this.#wish = null; this.#light(on) }
  }

  // Choose a kind of sound. Only 'live' asks the browser for the microphone, and only 'tab' for the tab's sound: both
  // must come from a click. view: the window that asks to share its tab, for a panel in a window of its own
  async choose(mode, view = globalThis) {
    const choice = ++this.#choice
    this.#release(); this.#failed = null
    if (LISTENS.includes(mode)) {
      this.#asked = mode
      try {
        const stream = await (mode === 'live' ? this.#hear() : this.#share(view))
        if (choice !== this.#choice) { letGo(stream); return }        // something else was chosen while the browser asked
        this.#listen(stream, mode === 'live' ? this.#Context : view.AudioContext ?? this.#Context)
      } catch (error) {
        if (choice !== this.#choice) return
        this.#release(); this.#failed = error?.name && error.name !== 'Error' ? error.name : error?.message ?? 'no sound'; mode = 'off'
      }
    }
    this.mode = mode
    this.#send({ microphone: { mode: this.#kind } })
    this.#show()
  }

  // Ask for the computer's microphone, as it comes: the browser's own echo and noise handling would change what the display hears
  async #hear() {
    if (!this.#media?.getUserMedia || !this.#Context) throw new Error('this browser gives no microphone here')
    return this.#media.getUserMedia({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } })
  }

  // Ask to share this tab with its sound. The picture that comes with it is switched off and never looked at
  async #share(view) {
    const media = view.navigator?.mediaDevices
    if (!media?.getDisplayMedia) throw new Error('this browser cannot share a tab; Chrome and Edge on a computer can')
    const stream = await media.getDisplayMedia(TAB)
    if (!stream.getAudioTracks().length) { letGo(stream); throw new Error("no sound came with it: choose this tab and leave \"Also share tab audio\" on; only Chrome and Edge offer that") }
    for (const picture of stream.getVideoTracks()) picture.enabled = false
    return stream
  }

  // Pass what a stream hears to the worker, at the rate the chip is fed
  #listen(stream, Context) {
    this.#stream = stream
    const context = this.#context = new Context(), resample = resampler(context.sampleRate, FEED)
    const node = this.#node = context.createScriptProcessor(2048, 1, 1), quiet = context.createGain()
    quiet.gain.value = 0                                     // the node only runs if it leads somewhere; nothing is played
    node.onaudioprocess = event => { const sound = resample(event.inputBuffer.getChannelData(0)); if (sound.length) this.#send({ sound: sound.slice() }) }
    context.createMediaStreamSource(stream).connect(node); node.connect(quiet); quiet.connect(context.destination)
    // the browser's own "Stop sharing", or a microphone that was unplugged
    for (const track of stream.getAudioTracks?.() ?? []) track.addEventListener('ended', () => { if (this.#stream === stream) this.#over() })
  }

  // The sound ended from outside: back to the fixed level, with the reason
  #over() {
    const why = this.mode === 'tab' ? 'the sharing was stopped' : 'it is gone'
    this.choose('off'); this.#failed = why; this.#show()
  }

  // Let the microphone or the tab go
  #release() {
    if (this.#node) { this.#node.onaudioprocess = null; this.#node.disconnect() }
    letGo(this.#stream)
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

// Stop everything a stream holds: the browser's sign that it listens goes away
function letGo(stream) { for (const track of stream?.getTracks() ?? []) track.stop() }
