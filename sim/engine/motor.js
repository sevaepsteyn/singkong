// The motor and the battery, as formulas.
//
// The motor is a permanent-magnet motor with three windings and no saliency: each winding is a resistance and an
// inductance, and the turning magnets generate a voltage in it. The currents are kept as one vector in the plane of the
// windings (phase 1 points along the first axis). The angle is the electrical angle of the magnets: pole pairs times the
// wheel's angle. Left out: iron losses, saturation, cogging, the bridge's dead time and its diodes. With the bridge
// switched off the current is taken to be gone at once, so a wheel turned fast with the bridge off does not brake here.
//
// The Hall sensors are placed where KingSong's program expects them: its own angle is a quarter turn behind the magnets,
// and it gives each sensor state 60 degrees (docs/controller/reference.md, "Motor").

const THIRD = 2 * Math.PI / 3, SQRT3 = Math.sqrt(3)
// The Hall state (sensor 1 in bit 0) for each sixth of a turn of the program's angle, starting at -60 degrees
const HALL = [4, 5, 1, 3, 2, 6]

export class Motor {
  angle = 0                      // electrical angle of the magnets, radians
  turns = 0                      // electrical turns made since the start
  #alpha = 0; #beta = 0          // the current vector, amperes

  // resistance [ohm] and inductance [henry] of one winding, flux [weber] linked by one winding, pairs of poles
  constructor({ resistance, inductance, flux, pairs }) { this.resistance = resistance; this.inductance = inductance; this.flux = flux; this.pairs = pairs }

  // Advance by dt seconds with these three phase voltages (or null: bridge off) while the wheel turns at speed [rad/s]
  step(dt, volts, speed) {
    const electrical = this.pairs * speed, R = this.resistance, L = this.inductance
    if (!volts) { this.#alpha = 0; this.#beta = 0 }
    else {
      const mean = (volts[0] + volts[1] + volts[2]) / 3
      // what drives the current: the applied voltage less the generated one, which is a quarter turn ahead of the magnets
      const a = volts[0] - mean + this.flux * electrical * Math.sin(this.angle)
      const b = (volts[1] - volts[2]) / SQRT3 - this.flux * electrical * Math.cos(this.angle)
      // exact for a constant voltage over the step: the current moves towards volts / R with the time constant L / R
      const keep = Math.exp(-R * dt / L)
      this.#alpha = a / R + (this.#alpha - a / R) * keep
      this.#beta = b / R + (this.#beta - b / R) * keep
    }
    const moved = electrical * dt
    this.angle += moved; this.turns += moved / (2 * Math.PI)
    if (this.angle > Math.PI) this.angle -= 2 * Math.PI; else if (this.angle < -Math.PI) this.angle += 2 * Math.PI
  }

  // The current vector, and the three phase currents (into the motor)
  vector() { return [this.#alpha, this.#beta] }
  currents() { return [0, 1, 2].map(k => this.#alpha * Math.cos(k * THIRD) + this.#beta * Math.sin(k * THIRD)) }

  // Torque at the wheel [N m]
  torque() { return 1.5 * this.pairs * this.flux * (this.#beta * Math.cos(this.angle) - this.#alpha * Math.sin(this.angle)) }

  // The three phase voltages the magnets generate at this wheel speed
  generated(speed) {
    const size = this.flux * this.pairs * speed
    return [0, 1, 2].map(k => size * Math.cos(this.angle + Math.PI / 2 - k * THIRD))
  }

  // Where the rotor is for the Hall sensors: the program's angle counted from -60 degrees, in sixths of a turn, from 0 to 6
  sixth() {
    const program = (this.angle - Math.PI / 2 + Math.PI / 3) / (2 * Math.PI)
    return (program - Math.floor(program)) * 6
  }

  // The three Hall sensors, 0 or 1 each
  hall() {
    const state = HALL[Math.min(5, Math.floor(this.sixth()))]
    return [state & 1, state >> 1 & 1, state >> 2 & 1]
  }
}

// A battery: cells in series, each falling in a straight line from full to empty volts as charge is taken out, behind one
// resistance. A real cell's curve is not straight, and its resistance changes with charge and temperature
export class Battery {
  charge = 1                     // 1 = full, 0 = empty

  constructor({ cells, full, empty, ampHours, resistance }) { this.cells = cells; this.full = full; this.empty = empty; this.ampHours = ampHours; this.resistance = resistance }

  // Volts at the terminals while this current [A] is drawn (negative: charging)
  volts(current) { return this.cells * (this.empty + (this.full - this.empty) * this.charge) - current * this.resistance }

  // Draw this current for dt seconds
  step(dt, current) { this.charge = Math.min(1, Math.max(0, this.charge - current * dt / 3600 / this.ampHours)) }
}

// The S16 Pro, as far as it is known. The motor's resistance, flux and pole pairs, and the wheel's size, are the values
// KingSong's program itself works with, read from its settings and formulas (docs/controller/reference.md, "Motor").
// The inductance is made up. The battery is KingSong's published 84 V, 1,480 Wh; its resistance is made up.
//
// The program counts the battery's current in units taken to be 0.01 A. Its unit of phase current is not the same one:
// the program limits its drive by its own estimate of the battery current, drive x phase current / 10,800 (2.55,
// 080120e4), and that is the power going into the motor only if one unit of phase current is about 0.035 A
const VOLT_PER_DRIVE = 81 / 32768 / SQRT3                       // volts of phase voltage for one unit of drive, at 81 V
export const PHASE_AMPS = 0.01 / 10800 / (1.5 / SQRT3 / 32768)  // amperes in one of the program's units of phase current
const RADIANS_PER_HALL_UNIT = 72e6 / 401 / 100 / 65520 * 2 * Math.PI
export const S16 = {
  motor: { resistance: 1.12 * VOLT_PER_DRIVE / PHASE_AMPS, inductance: 0.0001, flux: 2 * VOLT_PER_DRIVE / RADIANS_PER_HALL_UNIT, pairs: 30 },
  radius: 70805 / 15000 / 3600 / (41 / 750 / 60) / (2 * Math.PI),             // metres: from the program's km/h and turns-a-minute formulas
  battery: { cells: 20, full: 4.2, empty: 3.0, ampHours: 1480 / 74, resistance: 0.12 },
}
