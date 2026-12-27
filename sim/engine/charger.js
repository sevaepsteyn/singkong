// Chargers on the wheel's two charging ports, as one supply: up to a set current together, and less as the battery's
// terminals come up to their set voltage. The volts and amperes are those that KingSong's importers and a shop give
// (docs/simulator.md, "Charging"); how the current falls off near full is made up. It takes nothing back, has no start-up, no
// ripple and no cut-off of its own.

// The chargers to choose from. volts and amps: of each one. count: how many are plugged in at once, one to a port.
// source: where the figures come from; null: made up
export const CHARGERS = [
  { id: 'stock', name: 'Stock charger', short: 'stock', volts: 84, amps: 5, count: 1, source: "84 V and 5 A: KingSong Europe's page for the S16 Pro" },
  { id: 'dual', name: 'Two stock chargers', short: 'two stock', volts: 84, amps: 5, count: 2, source: "84 V and 5 A each, one in each of the wheel's two ports: KingSong Europe's page for the S16 Pro" },
  { id: 'fast', name: 'Fast charger, 10 A', short: 'fast 10 A', volts: 84, amps: 10, count: 1, source: 'a FreeMotion 84 V, 10 A charger, as a shop lists it. Not sold as fitting the S16 Pro, and its plug is another kind (GX16; the wheel has GX12)' },
  { id: 'strong', name: 'Too strong, 15 A', short: '15 A', volts: 84, amps: 15, count: 1, source: null },
]

export class Charger {
  plugged = false                // whether it is in the wheel's charging port

  // volts: where it stops. amps: the most it gives
  constructor({ volts = 84, amps = 5 } = {}) { this.volts = volts; this.amps = amps }

  // Become one of CHARGERS: chargers of one voltage side by side act as one that gives the sum of their currents
  become({ volts, amps, count }) { this.volts = volts; this.amps = amps * count }

  // The current [A] into a battery whose terminals stand at `terminal` volts without it, behind `resistance` ohms.
  // through: whether the wheel lets the current pass
  current(terminal, resistance, through) {
    if (!this.plugged || !through) return 0
    return Math.min(this.amps, Math.max(0, (this.volts - terminal) / resistance))
  }
}

// Seconds until a battery (motor.js) that nothing else draws on is charged to `goal`, 1 being full: first at the charger's full
// current, then at a current that falls with what is left to fill. The battery model's voltage is a straight line, so
// both parts have an exact answer. null if the charger's voltage is too low to get there
export function timeLeft(charger, battery, goal = 0.999) {
  const span = battery.cells * (battery.full - battery.empty)               // volts between empty and full
  const top = (charger.volts - battery.cells * battery.empty) / span        // the level at which the current would be nothing
  if (battery.charge >= goal) return 0
  if (goal >= top) return null
  const store = battery.ampHours * 3600, bend = top - charger.amps * battery.resistance / span        // the level from which the current falls
  const steady = Math.max(0, Math.min(goal, bend) - battery.charge) * store / charger.amps
  if (goal <= bend) return steady
  return steady + battery.resistance * store / span * Math.log((top - Math.max(battery.charge, bend)) / (top - goal))
}
