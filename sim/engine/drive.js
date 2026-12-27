// Joins the board to the motor, the battery and whatever the motor turns. Once in every PWM period it takes the three
// outputs of the motor timer as the bridge's voltages, moves the motor, the battery and the load on by that period, and
// gives the program back what its sensors would show: the three phase currents, the Hall sensors, the battery's current
// and voltage, and the temperatures. With a charger (charger.js) it also puts the charger's current into the battery.
//
// How the sensors are wired was found from the program itself (docs/controller/reference.md, "Motor"): the phase on timer
// output 1, 2, 3 is measured on converter input 3, 2, 1, and a reading falls as the current into the motor rises.
// The scales are the program's own, taking its unit of battery current to be 0.01 A and its unit of phase current to be
// the one in motor.js.

import { PHASE_AMPS } from './motor.js'

const HZ = 72_000_000
const PHASE_INPUT = [3, 2, 1]                        // converter input for the phase on timer output 1, 2, 3
const AMPS_FULL = 4096 * 16 * PHASE_AMPS             // phase amperes for the whole range of an input: 16 of the program's units a step, 4096 steps
const BUS_INPUT = 0, BUS_AMPS_FULL = 4096 * 0.0444, BUS_ZERO = 0.25    // battery current: 4.44 units of 0.01 A a step; the zero level is made up
// The charger's current, on converter input 10 (pin C0): the program takes 17 mA for each step of 4,096 above the level it
// found at rest (2.55, 08015c60). The level at rest is made up: half of the range, which the program accepts
const CHARGE_INPUT = 10, CHARGE_AMPS_FULL = 4096 * 0.017, CHARGE_ZERO = 0.5
const VOLTS_INPUT = 9, REFERENCE_INPUT = 17, REFERENCE = 1.2 / 3.3    // the chip's 1.2 V reference, measured against a 3.3 V supply

export class Drive {
  volts = 0                      // battery voltage now
  current = 0                    // battery current now, amperes
  torque = 0                     // motor torque now, N m
  charging = 0                   // current from the charger into the battery now, amperes
  #plugged = false
  #live = true                   // whether the battery gave power at the last look

  // board: a Board. motor: a Motor. battery: a Battery, or a Supply of real packs (supply.js), which can also be cut off. load: has speed [rad/s at the wheel] and step(dt, torque)
  // voltsFull: the battery voltage that the program's voltage input shows at the top of its range
  // charger: a Charger, or nothing. Its current goes into the battery while the program lets it through
  constructor(board, { motor, battery, load, voltsFull = VOLTS_FULL, charger = null }) {
    this.board = board; this.motor = motor; this.battery = battery; this.load = load; this.voltsFull = voltsFull; this.charger = charger
    this.volts = battery.live === false ? 0 : battery.volts(0)
    board.analog[REFERENCE_INPUT] = REFERENCE; board.analog[BUS_INPUT] = BUS_ZERO
    this.#sense()
    const tick = () => { this.#step(); board.machine.clock.after(this.#period(), tick, true) }
    board.machine.clock.after(this.#period(), tick, true)       // true: this goes on when the chip has no power
  }

  // Cycles in one PWM period: the timer counts up to its top and down again. 4,500 until the program has set the timer up
  #period() { const { timer1 } = this.board.machine.parts; return 2 * (timer1.read(timer1.base + 0x2C, 4) || 2250) }

  #step() {
    const { timer1 } = this.board.machine.parts, dt = this.#period() / HZ
    // a chip without power drives nothing, nor does a bridge without a battery, whatever its timer's registers still hold
    const live = this.battery.live !== false
    if (live !== this.#live) { this.#live = live; this.board.supplied(live) }
    const on = live && !this.board.machine.off && timer1.drives(1) && timer1.drives(2) && timer1.drives(3)
    const duty = on ? [timer1.duty(1), timer1.duty(2), timer1.duty(3)] : null
    const before = this.motor.sixth(), halls = this.motor.hall()
    this.motor.step(dt, duty && duty.map(d => d * this.volts), this.load.speed)
    this.#edge(before, this.motor.pairs * this.load.speed * dt / (Math.PI / 3), halls)
    this.torque = this.motor.torque()
    this.load.step(dt, this.torque)
    // a load that tilts, such as a wheel with its rider, also says what the motion sensor shows
    if (this.load.sensor) { const shown = this.load.sensor(); this.board.sensor.accel = shown.accel; this.board.sensor.gyro = shown.gyro }
    // each phase draws its current from the battery for the part of the period its output is high
    const phase = this.motor.currents()
    this.current = duty ? duty[0] * phase[0] + duty[1] * phase[1] + duty[2] * phase[2] : 0
    if (this.charger) this.#charge()
    this.battery.step(dt, this.current - this.charging, this.charging)
    this.volts = live ? this.battery.volts(this.current - this.charging, this.charging) : 0
    this.#sense(false)
  }

  // The charger: tell the board when it is plugged in or out, and work out its current for this period
  #charge() {
    const charger = this.charger
    if (charger.plugged !== this.#plugged) { this.#plugged = charger.plugged; this.board.charger(charger.plugged); this.battery.plug?.(charger.plugged) }
    this.charging = charger.current(this.battery.volts(this.current), this.battery.resistance, this.board.charging && this.battery.takes !== false)
  }

  // The Hall sensors change at the moment the rotor passes from one sixth of a turn to the next, not at the period's end.
  // before: where the rotor was, in sixths of an electrical turn. moved: how many sixths it turns in this period
  #edge(before, moved, halls) {
    const after = this.motor.hall()
    if (after[0] === halls[0] && after[1] === halls[1] && after[2] === halls[2]) return
    const part = before - Math.floor(before), into = moved > 0 ? (1 - part) / moved : part / -moved
    this.board.machine.clock.after(Math.max(0, Math.min(this.#period() - 1, Math.round(into * this.#period()))), () => this.board.hall(...after), true)
  }

  // Set the program's inputs from the state now
  #sense(halls = true) {
    const { analog } = this.board, phase = this.motor.currents(), level = x => Math.min(1, Math.max(0, x))
    for (let k = 0; k < 3; k++) analog[PHASE_INPUT[k]] = level(0.5 - phase[k] / AMPS_FULL)
    analog[BUS_INPUT] = level(BUS_ZERO + this.current / BUS_AMPS_FULL)
    analog[VOLTS_INPUT] = level(this.volts / this.voltsFull)
    if (this.charger) analog[CHARGE_INPUT] = level(CHARGE_ZERO + this.charging / CHARGE_AMPS_FULL)
    if (halls) this.board.hall(...this.motor.hall())
  }
}

// The battery voltage at the top of the voltage input's range, with the reference above: measured on KingSong's program
export const VOLTS_FULL = 155.2

// A wheel held in the air: only its own inertia [kg m2] and a little friction [N m s]
export class FreeWheel {
  speed = 0; angle = 0
  constructor({ inertia = 0.1, friction = 0.002 } = {}) { this.inertia = inertia; this.friction = friction }
  step(dt, torque) { this.speed += (torque - this.friction * this.speed) / this.inertia * dt; this.angle += this.speed * dt }
}

// A roller that turns the wheel at a set speed [rad/s], whatever the motor does: for measuring
export class Roller {
  speed = 0; angle = 0
  step(dt) { this.angle += this.speed * dt }
}
