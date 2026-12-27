// The wheel's sounds in the page: a beep for each beep of the controller's beeper pin, and the voice messages.
// Both are stand-ins. The real beeper's pitch is not known. The wheel's speech is stored outside KingSong's programs, which
// send only a message number (docs/troubleshooting.md): here the browser's own voice says the number and what it is for.

const MESSAGES = {
  1: 'Switched on', 3: 'Beep asked for in the app', 4: 'Switching off', 6: 'Charger connected', 8: 'Charger disconnected',
  10: 'Hall sensor, battery or charging fault', 11: 'Third speed alarm, or low battery speed limit', 15: 'Too much current',
  16: 'Motor or electronics too hot', 23: 'Light switched with the button, likely on', 24: 'Light switched with the button, likely off',
  25: 'Moved while locked',
}

// What is said for a voice message number
export function spoken(number) { return MESSAGES[number] ? `Message ${number}. ${MESSAGES[number]}.` : `Message ${number}.` }

// Tells what is new in each state of the ride: how many beeps since the last one, and a voice message that has just appeared
export class Heard {
  #beeps = 0; #voice = 0

  // now: { beeps: the count so far, voice: the message number showing or 0 }. Returns { beeps, voice } of what is new
  take({ beeps = 0, voice = 0 }) {
    const fresh = { beeps: Math.max(0, beeps - this.#beeps), voice: voice !== this.#voice ? voice : 0 }
    this.#beeps = beeps; this.#voice = voice
    return fresh
  }
}

// The speakers the beeps can go to, from the browser's list of devices: [{ id, name }], with the computer's usual one
// first under the id ''. A browser gives the speakers' names only after it has been allowed to use a microphone
export function outputs(devices) {
  const found = [{ id: '', name: "This computer's usual speaker" }]
  for (const device of devices) {
    if (device.kind !== 'audiooutput' || !device.deviceId || device.deviceId === 'default') continue
    found.push({ id: device.deviceId, name: device.label || `Speaker ${found.length}` })
  }
  return found
}

// Plays them. Browsers allow sound only after a click, so this is made when sound is switched on. to: the id of the
// speaker for the beeps, '' for the computer's usual one
export class Speaker {
  constructor(to = '') { this.audio = new AudioContext(); this.routed = to ? this.route(to) : Promise.resolve(true) }

  // Send the beeps to another speaker. Gives false if this browser cannot, or the speaker is gone. The voice cannot be
  // sent anywhere: the browser's own voice always uses the computer's usual speaker
  async route(id) {
    if (!this.audio.setSinkId) return id === ''
    try { await this.audio.setSinkId(id); return true } catch { return false }
  }

  // n short beeps, one after the other
  beep(n = 1) {
    for (let k = 0; k < Math.min(n, 8); k++) {
      const tone = this.audio.createOscillator(), level = this.audio.createGain(), at = this.audio.currentTime + k * 0.12
      tone.type = 'square'; tone.frequency.value = 2700; level.gain.value = 0.06
      tone.connect(level).connect(this.audio.destination); tone.start(at); tone.stop(at + 0.08)
    }
  }

  // Say a voice message with the browser's own voice, if it has one
  say(number) { if (globalThis.speechSynthesis) { speechSynthesis.cancel(); speechSynthesis.speak(new SpeechSynthesisUtterance(spoken(number))) } }

  // Stop for good
  close() { globalThis.speechSynthesis?.cancel(); this.audio.close() }
}
