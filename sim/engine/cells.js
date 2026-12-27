// The cells of one battery pack: groups of cells in a row, each with a charge of its own and a resistance.
// All figures are made up but the pack's size, 20 groups: the wheel's published 1,480 Wh at 74 V is 20 Ah, half of it in each of two packs.
// A cell's voltage without current is a straight line from empty (3.0 V) to full (4.2 V), as in the small Battery of motor.js, so
// that the two can be compared; a real cell's is a curve. The resistance is that Battery's, shared out: 0.12 ohm for both packs
// side by side is 0.24 for one, 0.012 for a cell.
// Current out of the pack counts as positive.

export class Cells {
  constructor({ count = 20, ampHours = 10, resistance = 0.012, full = 4.2, empty = 3.0, charge = 1, bleed = 40 } = {}) {
    Object.assign(this, { count, ampHours, resistance, full, empty, bleed })
    this.charge = new Float64Array(count).fill(charge)                 // of each cell: 1 = full, 0 = empty
  }

  // Volts of one cell while this current is drawn
  volts(n, amps = 0) { return this.empty + (this.full - this.empty) * this.charge[n] - amps * this.resistance }

  // Volts of the whole row
  total(amps = 0) { let sum = 0; for (let n = 0; n < this.count; n++) sum += this.volts(n, amps); return sum }

  // Set a cell so that it shows this voltage without current: for tests and for a page's sliders
  set(n, volts) { this.charge[n] = (volts - this.empty) / (this.full - this.empty) }

  // Draw this current for dt seconds. drain: a bit for each cell that is being emptied through its resistor of `bleed` ohms
  step(dt, amps, drain = 0) {
    for (let n = 0; n < this.count; n++) {
      const out = amps + (drain >>> n & 1 ? this.volts(n) / this.bleed : 0)
      this.charge[n] -= out * dt / 3600 / this.ampHours
    }
  }
}
