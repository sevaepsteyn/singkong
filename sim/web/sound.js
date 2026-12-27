// The wheel's sounds in the page: a beep for each beep of the controller's beeper pin, and the voice messages.
// Both are stand-ins. The real beeper's pitch is not known. The wheel's speech is stored outside KingSong's programs, which
// send only a message number (docs/troubleshooting.md): here the browser's own voice says the number and what it is for.

// The numbers whose use is known, as in docs/troubleshooting.md. known: 'run' if a run of the controller's program sent it for that,
// 'part' if a run did for only one of the things named (10: charging faults, 11: the speed alarm), 'read' if it was only read in the code. What the wheel's voice says for any of them is not known
const run = when => ({ when, known: 'run' }), part = when => ({ when, known: 'part' }), read = when => ({ when, known: 'read' })
export const NUMBERS = {
  1: run('Switched on'), 3: read('Beep asked for in the app'), 4: read('Switching off'), 6: run('Charger connected'), 8: run('Charger disconnected'),
  10: part('Hall sensor, battery or charging fault'), 11: part('Third speed alarm, or low battery speed limit'), 15: read('Too much current'),
  16: read('Motor or electronics too hot'), 23: run('Light on'), 24: run('Light off'), 25: read('Moved while locked'),
}

// What is said for a voice message number
export function spoken(number) { return NUMBERS[number] ? `Message ${number}. ${NUMBERS[number].when}.` : `Message ${number}.` }

// Tells what is new in each state of the ride: how many beeps since the last one, and the number of a voice message that has come since
export class Heard {
  #beeps = 0; #voice = 0

  // now: { beeps: the count so far, voice: { number: of the last message, count: so far } }. Returns { beeps, voice: a number or 0 } of what is new.
  // The count comes from one place: the voice chip on the display's pins while the display firmware runs, else the controller's messages (counters.js)
  take({ beeps = 0, voice: { number = 0, count = 0 } = {} }) {
    const fresh = { beeps: Math.max(0, beeps - this.#beeps), voice: count > this.#voice ? number : 0 }
    this.#beeps = beeps; this.#voice = count
    return fresh
  }
}

// The speakers the beeps can go to, from the browser's list of devices: [{ id, name }], with the computer's usual one
// first under the id ''. A browser gives the speakers' names only after it has been allowed to use a microphone
export function outputs(devices) {
  const found = [{ id: '', name: "Default speaker" }]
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
