// A charger on the wheel's charging port: a supply that gives up to a set current, and less as the battery's terminals
// come up to its set voltage. Everything about it is made up: KingSong's charger was not looked at. It takes nothing back,
// has no start-up, no ripple and no cut-off of its own.

export class Charger {
  plugged = false                // whether it is in the wheel's charging port

  // volts: where it stops. amps: the most it gives
  constructor({ volts = 84, amps = 5 } = {}) { this.volts = volts; this.amps = amps }

  // The current [A] into a battery whose terminals stand at `terminal` volts without it, behind `resistance` ohms.
  // through: whether the wheel lets the current pass
  current(terminal, resistance, through) {
    if (!this.plugged || !through) return 0
    return Math.min(this.amps, Math.max(0, (this.volts - terminal) / resistance))
  }
}
