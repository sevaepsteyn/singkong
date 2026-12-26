// A recording of a ride: rows of values over time. Made by a run of the simulator, kept as a small file, played back by
// the browser view. The first column is always the time in seconds.

const round = x => typeof x === 'number' ? Math.round(x * 1e5) / 1e5 || 0 : x

export class Recording {
  #rows = []

  // fields: the names of the values in every row. about: anything worth knowing about the run
  constructor(fields, about = {}) { this.fields = [...fields]; this.about = about }

  get length() { return this.#rows.length }

  // Seconds from the first row to the last
  get duration() { return this.#rows.length ? this.#rows.at(-1)[0] - this.#rows[0][0] : 0 }

  // Add a row: the time and an object with every field
  add(time, values) {
    if (this.#rows.length && time < this.#rows.at(-1)[0]) throw new Error('time cannot go backwards')
    for (const name of this.fields) if (!(name in values)) throw new Error(`missing field ${name}`)
    this.#rows.push([time, ...this.fields.map(name => values[name])])
  }

  // Row number i as an object
  row(i) { return this.#object(this.#rows[i]) }

  #object(row) { const out = { time: row[0] }; this.fields.forEach((name, k) => { out[name] = row[k + 1] }); return out }

  // The values at a time: numbers in a straight line between the two rows around it, anything else from the earlier row
  at(time) {
    const rows = this.#rows
    if (time <= rows[0][0]) return this.#object(rows[0])
    if (time >= rows.at(-1)[0]) return this.#object(rows.at(-1))
    let low = 0, high = rows.length - 1
    while (high - low > 1) { const mid = low + high >> 1; if (rows[mid][0] <= time) low = mid; else high = mid }
    const a = rows[low], b = rows[high], part = (time - a[0]) / (b[0] - a[0])
    return this.#object(a.map((x, k) => k === 0 ? time : typeof x === 'number' && typeof b[k] === 'number' ? x + (b[k] - x) * part : x))
  }

  // The lowest and highest value of a field
  range(name) {
    const k = this.fields.indexOf(name) + 1; let low = Infinity, high = -Infinity
    for (const row of this.#rows) { low = Math.min(low, row[k]); high = Math.max(high, row[k]) }
    return [low, high]
  }

  // As plain data for a file, numbers cut to five decimals
  toJSON() { return { about: this.about, fields: this.fields, rows: this.#rows.map(row => row.map(round)) } }

  // Back from plain data
  static from(data) {
    const recording = new Recording(data.fields, data.about)
    for (const row of data.rows) recording.#rows.push([...row])
    return recording
  }
}
