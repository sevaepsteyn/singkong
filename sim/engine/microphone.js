// Sound for the display chip's microphone input: what displaychip.js's machine.sound gives the converter, as a level from
// 0 to 1 at the chip's own time. KingSong's display program measures that input 42,328 times a second and keeps one
// reading in every 0.1 ms (9,997 a second) for its spectrum (docs/display/reference.md, "Microphone").
//
// Three kinds of sound: a test tone, a test sweep, and samples handed in from outside, such as the page's microphone.
// Nothing here listens to anything, and nothing is kept longer than `limit` seconds.
// Made up: that silence is half of the converter's range and that the loudest sound just fills it. The real microphone's
// circuit was not seen. The resampling is a plain mean over each output sample's time: it lets some sound above half the
// output rate through, weakened, which the program then hears at a wrong pitch.

export const FEED = 10_000                           // samples a second handed to the chip: about the rate the program keeps
const REST = 0.5                                     // the level of silence, as a part of the converter's range

// A sample from -1 to 1 as a level of the converter input, from 0 to 1. gain 1: a full sample just reaches the ends
export function level(sample, gain = 1) {
  const value = REST + sample * gain / 2
  return value !== value ? REST : value < 0 ? 0 : value > 1 ? 1 : value
}

// The test tone at this time: a sine of `hz` and of size `amplitude`
export function tone(seconds, hz = 1000, amplitude = 0.2) { return amplitude * Math.sin(2 * Math.PI * hz * seconds) }

// The test sweep at this time: a sine whose pitch rises evenly from `from` to `to` Hz in `period` seconds, and again
export function sweep(seconds, { from = 200, to = 4000, period = 4, amplitude = 0.2 } = {}) {
  const t = seconds - Math.floor(seconds / period) * period
  return amplitude * Math.sin(2 * Math.PI * (from * t + (to - from) * t * t / (2 * period)))
}

// Makes a function that turns sound at `from` samples a second into sound at `to`, piece by piece: each output sample is
// the mean of the input over its own time. What is left of a piece waits for the next one
export function resampler(from, to) {
  const step = to / from                             // output samples in one input sample
  let filled = 0, sum = 0                            // how much of the output sample under way is filled, and with what
  return input => {
    const out = new Float32Array(Math.ceil((input.length + 1) * step) + 1)
    let n = 0
    for (let i = 0; i < input.length; i++) {
      let left = step                                // of this input sample, in output samples
      while (filled + left >= 1 - 1e-9) {
        const part = 1 - filled
        out[n++] = sum + input[i] * part
        left -= part; filled = 0; sum = 0
        if (left < 1e-9) { left = 0; break }
      }
      sum += input[i] * left; filled += left
    }
    return out.subarray(0, n)
  }
}

// Sound handed in at one clock's pace and asked for at another's: the page's microphone, and the chip's time. The first
// sample is played when the chip next asks, the rest follow at `rate` a second. If the chip runs out it gets silence
// until more comes; if it falls behind by more than `limit` seconds the oldest sound is dropped
export class Heard {
  dropped = 0                    // samples that were never played
  #ring; #first = 0; #count = 0  // the samples waiting, oldest first
  #start = null                  // the chip's time at which the oldest waiting sample is played, or null: at the next asking

  constructor({ rate = FEED, limit = 0.25 } = {}) {
    this.rate = rate; this.#ring = new Float32Array(Math.max(1, Math.round(rate * limit)))
  }

  // More sound, as samples from -1 to 1
  push(samples) {
    const ring = this.#ring, size = ring.length
    for (const sample of samples) {
      if (this.#count === size) { this.#first = (this.#first + 1) % size; this.#count--; this.dropped++; if (this.#start !== null) this.#start += 1 / this.rate }
      ring[(this.#first + this.#count++) % size] = sample
    }
  }

  // The sample for this time of the chip; 0 if there is none
  at(seconds) {
    if (this.#count === 0) { this.#start = null; return 0 }
    if (this.#start === null || seconds < this.#start) this.#start = seconds
    const skip = Math.min(this.#count - 1, Math.floor((seconds - this.#start) * this.rate + 1e-6))
    const late = Math.floor((seconds - this.#start) * this.rate + 1e-6) - skip       // asked for more than there is
    this.#first = (this.#first + skip) % this.#ring.length; this.#count -= skip; this.#start += skip / this.rate
    if (late > 0) { this.#count = 0; this.#start = null; return 0 }
    return this.#ring[this.#first]
  }

  // Forget what waits
  clear() { this.#count = 0; this.#start = null }
}

// The microphone input as a whole: off (the fixed level), a tone, a sweep, or sound pushed in from outside
export class Microphone {
  mode = 'off'
  gain = 1
  #heard = new Heard()
  #sound = null                  // the tone's or the sweep's settings

  // Choose the kind of sound: 'off', 'tone' ({ hz, amplitude }), 'sweep' ({ from, to, period, amplitude }) or 'live'
  set(mode, sound = {}) {
    if (!['off', 'tone', 'sweep', 'live'].includes(mode)) throw new RangeError(`no such sound: ${mode}`)
    this.mode = mode; this.#sound = sound; this.#heard.clear()
  }

  // Sound from outside, at FEED samples a second, from -1 to 1. Kept only while the mode is 'live'
  push(samples) { if (this.mode === 'live') this.#heard.push(samples) }

  // The level of the converter input at this time of the chip, from 0 to 1
  level(seconds) {
    switch (this.mode) {
      case 'tone': return level(tone(seconds, this.#sound.hz, this.#sound.amplitude), this.gain)
      case 'sweep': return level(sweep(seconds, this.#sound), this.gain)
      case 'live': return level(this.#heard.at(seconds), this.gain)
      default: return REST
    }
  }
}
