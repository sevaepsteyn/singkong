// Turns the worker's counts into what the Architecture panel shows: how brightly a part or a link is lit, and how many a
// second pass. A count lights when its total has grown since the sample before; a level lights while it is on. The light
// is held until the next sample is due and then fades, so that a single message can be seen.

export class Activity {
  last = {}                      // the words of the newest sample: the kind of the last message on a line
  #samples = []                  // the newest samples, a little more than `span` seconds of the wheel's time
  #lit = new Map()               // name -> the time on the wall clock when it was last active
  #on = new Set()                // the levels that are on in the newest sample

  // hold: seconds a light stays full after it was last active; with a sample every 0.1 s a steady flow does not flicker.
  // fade: seconds in which it then falls to 1/e. span: seconds of the wheel's time that a rate is taken over.
  // thresholds: a level counts as on when it is further from zero than this; without one, when it is not zero
  constructor({ hold = 0.15, fade = 0.4, span = 1, thresholds = {} } = {}) { Object.assign(this, { hold, fade, span, thresholds }) }

  // Take a sample from the worker: { time, counts, levels, last }. now: seconds on the wall clock
  take(sample, now) {
    const before = this.#samples.at(-1)
    if (before && sample.time < before.time) this.#samples = []       // a new ride
    else if (before) for (const [name, total] of Object.entries(sample.counts)) if (total > (before.counts[name] ?? total)) this.#lit.set(name, now)
    for (const name of this.#on) this.#lit.set(name, now)             // on until now: one that goes off fades from here
    this.#on.clear()
    for (const [name, value] of Object.entries(sample.levels)) if (Math.abs(value) > (this.thresholds[name] ?? 0)) for (const lit of [name, name + (value > 0 ? '+' : '-')]) { this.#on.add(lit); this.#lit.set(lit, now) }
    this.#samples.push(sample); this.last = sample.last ?? {}
    while (this.#samples.length > 2 && this.#samples[1].time <= sample.time - this.span) this.#samples.shift()
  }

  // How brightly something with these signals is lit now, from 0 to 1: the brightest of them. A level's name with + or -
  // after it stands for the level while it is above zero, or below
  glow(names, now) {
    let most = 0
    for (const name of names) {
      if (this.#on.has(name)) return 1
      const at = this.#lit.get(name)
      if (at === undefined) continue
      const since = now - at - this.hold, light = since <= 0 ? 1 : Math.exp(-since / this.fade)
      if (light > most) most = light
    }
    return most < 0.02 ? 0 : most
  }

  // How much a count grows in a second of the wheel's time, over the last `span` seconds; null before there are two samples
  rate(name) {
    const first = this.#samples[0], newest = this.#samples.at(-1)
    if (!newest || newest === first || newest.time <= first.time) return null
    return ((newest.counts[name] ?? 0) - (first.counts[name] ?? 0)) / (newest.time - first.time)
  }

  // A count so far, in the newest sample
  total(name) { return this.#samples.at(-1)?.counts[name] }

  // A level in the newest sample
  level(name) { return this.#samples.at(-1)?.levels[name] }

  // Forget everything: for a new ride
  clear() { this.#samples = []; this.#lit.clear(); this.#on.clear(); this.last = {} }
}
