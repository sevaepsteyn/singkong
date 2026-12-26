// The last stretch of a live ride, kept for the chart: rows of readings by the wheel's time. It answers as a recording
// does (engine/recording.js): length, row(i), range(name), duration, and start for the time of its first row.

export class History {
  #rows = []

  // seconds: how much of the ride to keep. gap: the least time between two rows [s]
  constructor(seconds = 60, gap = 0.05) { this.seconds = seconds; this.gap = gap }

  // A row of readings; it must have `time`. One that comes too soon after the last is left out
  add(row) {
    const last = this.#rows.at(-1)
    if (last && row.time - last.time < this.gap) return
    this.#rows.push(row)
    while (this.#rows[0].time < row.time - this.seconds - 1e-9) this.#rows.shift()
  }

  // Forget everything
  clear() { this.#rows = [] }

  get length() { return this.#rows.length }
  get start() { return this.#rows[0]?.time ?? 0 }
  get duration() { return this.#rows.length ? this.#rows.at(-1).time - this.#rows[0].time : 0 }
  row(i) { return this.#rows[i] }

  // The lowest and highest value of one reading; rows without it are passed over
  range(name) {
    let low = Infinity, high = -Infinity
    for (const row of this.#rows) if (row[name] !== undefined) { low = Math.min(low, row[name]); high = Math.max(high, row[name]) }
    return low <= high ? [low, high] : [0, 0]
  }
}
