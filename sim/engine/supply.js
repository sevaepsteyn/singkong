// The wheel's supply made of real packs (realpack.js): it stands where the small Battery of motor.js stands in a Drive. It shares the
// motor's and the charger's current out among the packs by their voltages and resistances, tells each pack's battery chip and cells
// its part, and opens a pack's path when KingSong's battery program or its battery chip switches that pack off.
//
// How the two switches of a pack are wired is not known (docs/bms/overview.md, "Not known"). Made up here, from what the program does
// with them: the output switch is in the pack's main lead, and lets current in even when it is off, through the diode that such a
// switch has (0.7 V), so that braking always finds a way; the charger has a lead of its own with the charge switch, and its current is
// shared equally by the packs that let it in.
// With no output on, the wheel has no supply: no motor drive, and the controller's chip stops when its reserve is used up (board.js).

const EVERY = 0.001              // the packs hear their current, and their switches are looked at, once in this time [s]
const DIODE = 0.7                // volts

export class Supply {
  live = true                    // whether any pack gives the wheel power
  #packs; #rig
  #since = 0                     // seconds since the packs were last told
  #due = false                   // they will be told at the rig's next beat

  // packs: from realPack(). rig: the rig they run in
  constructor(packs, rig) {
    this.#rig = rig
    this.#packs = packs.map(pack => ({ pack, open: 0, ohms: 0, on: false, takes: false, main: 0, fed: 0, used: 0 }))
    this.#look()
  }

  // Tell each pack its mean current since the last time, and see how it stands
  #tell() {
    this.#due = false
    for (const p of this.#packs) { p.pack.chip.carry(p.used / this.#since); p.used = 0 }
    this.#since = 0
    this.#look()
  }

  #look() {
    this.live = false
    for (const p of this.#packs) {
      const { chip, cells } = p.pack
      chip.settle()
      p.open = cells.total(0); p.ohms = cells.count * cells.resistance; p.on = chip.output; p.takes = chip.charge
      if (p.on) this.live = true
    }
  }

  // Share the currents out: the motor's out of the packs, the charger's into them. Leaves each pack's in .main and .fed; returns the wheel's volts
  #share(motor, charging) {
    const packs = this.#packs
    let taking = 0, over = -motor, by = 0, volts = 0
    for (const p of packs) if (p.takes) taking++
    for (const p of packs) {
      p.fed = p.takes ? charging / taking : 0; p.joined = p.on
      if (p.on) { over += (p.open + p.fed * p.ohms) / p.ohms; by += 1 / p.ohms }
    }
    if (!by) { for (const p of packs) { p.main = 0; volts = Math.max(volts, p.open + p.fed * p.ohms) } return volts }
    volts = over / by
    // a pack that is off takes current when the others push the wheel's voltage above its own and its diode's
    for (const p of packs) if (!p.joined && volts > p.open + p.fed * p.ohms + DIODE) {
      p.joined = true; over += (p.open + p.fed * p.ohms + DIODE) / p.ohms; by += 1 / p.ohms; volts = over / by
    }
    for (const p of packs) p.main = p.joined ? (p.open + p.fed * p.ohms + (p.on ? 0 : DIODE) - volts) / p.ohms : 0
    return volts
  }

  // ---- as the Battery of motor.js ---------------------------------------------------------------------------------------

  // Volts at the wheel while this current [A] is drawn; charging: the charger's part of it, which `current` counts as negative.
  // Without any output on it is what a charger would find at the packs
  volts(current, charging = 0) { return this.#share(current + charging, charging) }

  // Draw this current for dt seconds
  step(dt, current, charging = 0) {
    this.#share(current + charging, charging)
    for (const p of this.#packs) p.used += (p.main - p.fed) * dt
    this.#since += dt
    if (this.#since >= EVERY && !this.#due) { this.#due = true; this.#rig.post(() => this.#tell()) }
  }

  // Ohms between the wheel and its packs: of those that are on, side by side; of all, when none is
  get resistance() {
    let by = 0
    for (const p of this.#packs) if (p.on || !this.live) by += 1 / p.ohms
    return 1 / by
  }

  // Is there a pack that lets a charger's current in?
  get takes() { return this.#packs.some(p => p.takes) }

  // A charger is put into the wheel or taken out: each pack sees it on a pin of its own
  plug(plugged) { for (const { pack } of this.#packs) pack.plug(plugged) }

  // The size and the charge of all packs together, 1 being full. Setting the charge makes every cell alike
  get cells() { return this.#packs[0].pack.cells.count }
  get full() { return this.#packs[0].pack.cells.full }
  get empty() { return this.#packs[0].pack.cells.empty }
  get ampHours() { return this.#packs.reduce((sum, { pack }) => sum + pack.cells.ampHours, 0) }
  get charge() { return this.#packs.reduce((sum, { pack: { cells } }) => sum + cells.charge.reduce((a, b) => a + b, 0) / cells.count, 0) / this.#packs.length }
  set charge(level) { for (const { pack } of this.#packs) pack.cells.charge.fill(level); this.#look() }

  // Each pack's current out of it now [A]
  get amps() { return this.#packs.map(p => p.main - p.fed) }
}
