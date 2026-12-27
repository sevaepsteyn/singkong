// The wheel's supply: its two batteries side by side, each 20 cells in a row behind a pack of its own. It stands where one Battery of motor.js
// can stand in a Drive. It shares the motor's and the charger's current out among the batteries by their voltages and resistances. A battery is
//   a Battery of motor.js, for the small emulated packs (pack.js): its way in and out is always open; or
//   a real pack (realpack.js): its cells hear their part of the current through the battery chip, and its path opens when KingSong's battery
//   program or its battery chip switches it off.
// Two that are alike do together what one of twice the size and half the resistance does. Either can be taken out of the wheel.
//
// KingSong's note for battery 1.92 speaks of "parallel batteries" (docs/bms/changelog.md), and each program counts 20 cells. How exactly they are joined, and how the
// two switches of a pack are wired, is not known (docs/bms/overview.md, "Not known"). Made up here, from what the program does
// with them: both packs' leads meet at the controller, without anything between; the output switch is in the pack's main lead, and lets
// current in even when it is off, through the diode that such a switch has (0.7 V), so that braking always finds a way; the charger has a
// lead of its own with the charge switch, and its current is shared equally by the packs that let it in.
// With no output on, the wheel has no supply: no motor drive, and the controller's chip stops when its reserve is used up (board.js).

import { Battery, S16 } from './motor.js'

const EVERY = 0.001              // real packs hear their current, and their switches are looked at, once in this time [s]
const DIODE = 0.7                // volts

// The wheel's two batteries as motor.js's figures for the whole make them: each half the size, with twice the resistance
export const halves = (whole = S16.battery) => [0, 1].map(() => new Battery({ ...whole, ampHours: whole.ampHours / 2, resistance: whole.resistance * 2 }))

export class Supply {
  live = true                    // whether any battery gives the wheel power
  #all                           // each battery with its state now
  #real                          // those that are real packs
  #rig
  #since = 0                     // seconds since the real packs were last told
  #due = false                   // they will be told at the rig's next beat

  // batteries: each a Battery or a pack from realPack(). rig: the rig that real packs run in
  constructor(batteries, rig = null) {
    this.#all = batteries.map(it => ({ it, pack: it.chip ? it : null, fitted: true, open: 0, ohms: 0, on: true, takes: true, main: 0, fed: 0, used: 0, joined: false }))
    this.#real = this.#all.filter(b => b.pack)
    this.into(rig)
    this.#look()
  }

  // Go on in another rig: the wheel's controller is made anew at each power-on, and the packs live on
  into(rig) { this.#rig = rig; this.#due = false; if (this.#real.length) rig.beats = true }

  // Tell each real pack its mean current since the last time, and see how it stands
  #tell() {
    this.#due = false
    for (const b of this.#real) { b.pack.chip.carry(b.used / this.#since); b.used = 0 }
    this.#since = 0
    this.#look()
  }

  // How each battery stands: its volts at rest, its ohms, its switches
  #look() {
    this.live = false
    for (const b of this.#all) {
      if (b.pack) {
        const { chip, cells } = b.pack
        chip.settle()
        b.open = cells.total(0); b.ohms = cells.count * cells.resistance; b.on = b.fitted && chip.output; b.takes = b.fitted && chip.charge
      } else { b.open = b.it.volts(0); b.ohms = b.it.resistance; b.on = b.takes = b.fitted }
      if (b.on) this.live = true
    }
  }

  // Share the currents out: the motor's out of the batteries, the charger's into them. Leaves each one's in .main and .fed; returns the wheel's volts.
  // Worked from the first battery's voltage, so that nothing is lost to rounding when all have the same
  #share(motor, charging) {
    const all = this.#all
    let taking = 0, by = 0, over = 0, base = null, most = 0
    for (const b of all) if (b.takes) taking++
    for (const b of all) {
      b.fed = b.takes ? charging / taking : 0; b.joined = b.on
      const level = b.open + b.fed * b.ohms
      if (b.fitted) most = Math.max(most, level)
      if (b.on) { base ??= level; over += (level - base) / b.ohms; by += 1 / b.ohms }
    }
    if (!by) { for (const b of all) b.main = 0; return most }
    let volts = base + over / by - motor * (1 / by)
    // one that is off takes current when the others push the wheel's voltage above its own and its diode's
    for (const b of all) if (b.fitted && !b.joined && volts > b.open + b.fed * b.ohms + DIODE) {
      b.joined = true; over += (b.open + b.fed * b.ohms + DIODE - base) / b.ohms; by += 1 / b.ohms; volts = base + over / by - motor * (1 / by)
    }
    for (const b of all) b.main = b.joined ? (b.open + b.fed * b.ohms + (b.on ? 0 : DIODE) - volts) / b.ohms : 0
    return volts
  }

  // ---- as the one Battery of motor.js -------------------------------------------------------------------------------------

  // Volts at the wheel while this current [A] is drawn; charging: the charger's part of it, which `current` counts as negative.
  // Without any output on it is what a charger would find at the batteries
  volts(current, charging = 0) { return this.#share(current + charging, charging) }

  // Draw this current for dt seconds
  step(dt, current, charging = 0) {
    this.#share(current + charging, charging)
    for (const b of this.#all) if (b.pack) b.used += (b.main - b.fed) * dt; else { b.it.step(dt, b.main - b.fed); b.open = b.it.volts(0) }
    if (!this.#real.length) return
    this.#since += dt
    if (this.#since >= EVERY && !this.#due) { this.#due = true; this.#rig.post(() => this.#tell()) }
  }

  // Ohms between the wheel and its batteries: of those that are on, side by side; of all that are fitted, when none is on
  get resistance() {
    let by = 0
    for (const b of this.#all) if (b.on || !this.live && b.fitted) by += 1 / b.ohms
    return 1 / by
  }

  // Is there a battery that lets a charger's current in?
  get takes() { return this.#all.some(b => b.takes) }

  // A charger is put into the wheel or taken out: each real pack sees it on a pin of its own
  plug(plugged) { for (const { pack } of this.#real) pack.plug(plugged) }

  // The size and the charge of all batteries that are fitted, 1 being full. Setting the charge sets each battery, and makes its cells alike
  get cells() { return this.#whole.cells }
  get full() { return this.#whole.full }
  get empty() { return this.#whole.empty }
  get ampHours() { return this.#sum(b => b.pack ? b.pack.cells.ampHours : b.it.ampHours) }
  get charge() { return this.#sum(level) / this.#sum(() => 1) }
  set charge(to) { for (const b of this.#all) if (b.pack) b.pack.cells.charge.fill(to); else b.it.charge = to; this.#look() }
  get #whole() { const { pack, it } = this.#all[0]; return pack ? { cells: pack.cells.count, full: pack.cells.full, empty: pack.cells.empty } : it }
  #sum(of) { return this.#all.reduce((sum, b) => sum + (b.fitted ? of(b) : 0), 0) }

  // ---- each battery by itself -----------------------------------------------------------------------------------------------

  // Take a battery out of the wheel (n from 0), or put it back. What it has left stays in it. A real pack goes
  // with its battery, and is silent from then on; for a small one set pack.fitted
  fit(n, fitted) { const b = this.#all[n]; b.fitted = fitted; if (b.pack) b.pack.fitted = fitted; b.main = b.fed = 0; this.#look() }

  // Each battery's current out of it now [A]
  get amps() { return this.#all.map(b => b.main - b.fed) }

  // Each battery as a page shows it: fitted; on: its output is; volts at its terminals; amps out of it, negative while it is charged; level from 0 to 1.
  // main and fed: what amps is made of, the current out through its main lead, and the charger's current into it
  get shown() { return this.#all.map(b => ({ fitted: b.fitted, on: b.on, volts: b.open - (b.main - b.fed) * b.ohms, amps: b.main - b.fed, main: b.main, fed: b.fed, level: level(b) })) }
}

// The charge of one battery, from 0 to 1: of a real pack the mean of its cells
const level = ({ pack, it }) => pack ? pack.cells.charge.reduce((a, b) => a + b, 0) / pack.cells.count : it.charge
