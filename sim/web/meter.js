// Measures how fast something goes: readings of a count against the clock, and their rate over the last few seconds.
// Used for pictures a second, and for how fast the wheel's time runs against the clock on the wall.

export class Meter {
  #readings = []

  // seconds: how far back the rate looks
  constructor(seconds = 2) { this.seconds = seconds }

  // A reading: the clock [s] and the count at that moment
  add(time, value) {
    this.#readings.push([time, value])
    while (this.#readings[0][0] < time - this.seconds - 1e-9) this.#readings.shift()
  }

  // Forget everything
  clear() { this.#readings = [] }

  // The count's rise for each second, or null with fewer than two readings
  get rate() {
    const first = this.#readings[0], last = this.#readings.at(-1)
    return this.#readings.length > 1 && last[0] > first[0] ? (last[1] - first[1]) / (last[0] - first[0]) : null
  }
}
