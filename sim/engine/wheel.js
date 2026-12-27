// The wheel and its rider, forwards and backwards only: a pendulum standing on a wheel that rolls without slipping.
//
// Two bodies. The wheel: the tyre, the rim and the motor's turning part. The body: everything that tilts together, which is
// the shell, the batteries, the pedals and the rider standing on them, taken as one stiff piece that turns about the axle.
// The motor's torque pushes the wheel forward and the body back by the same amount.
//
//   M x'' + m l cos(a) p'' = torque / r - resistance + m l sin(a) p'^2
//   m l cos(a) x'' + J p'' = m g l sin(a) - torque
//
// x: place along the road. p: pitch of the shell, forward positive. a: p + lean, the angle of the body's centre of mass.
// M = m + wheel mass + wheel inertia / r^2. J = body inertia + m l^2. These are the textbook equations of a wheeled
// inverted pendulum; the tests check them against results worked out by hand.
//
// The rider steers the speed by `lean`: the angle by which the weight is ahead of the shell's own upright line. It is
// moved slowly, so its own speed is left out of the equations.
//
// A rider can also keep their own balance (`poise`, off unless it is set). Then they ride by `asked`, the angle of their weight ahead
// of the VERTICAL, and the wheel moves `lean` so that the weight is there whatever the pedals do, as ankles would: with a
// short delay, and only as far as the ankles bend. Without it, pedals that tilt take the rider's weight along with them.
// Standing upright at walking pace, such a rider also leans a little against the way the wheel rolls until it stands still. This is a made-up rider,
// not physics; the equations are the same.
//
// Sideways it is simpler, and less of it is physics. While the rider balances, the lean to the side (`roll`) follows the
// angle the rider asks for (`tip`) smoothly, and the wheel turns at the rate that keeps a rider in a banked turn from
// being pulled to either side: g tan(roll) / speed. Near standstill that turn fades out. When the rider stops balancing
// (`balancing = false`) everything falls over as one stiff piece about the point where the tyre touches the ground.
// Turning does not change the forwards-and-backwards equations here.
//
// With nobody on it and no motor (`loose`), the shell tips back until its rear rests on the road: its stand. `parked` is
// that rest, not a fall; `raise()` brings the wheel upright again by hand. How far it leans back there is `STAND`,
// the owner's word for a real S16 Pro. How it gets there is made up: the shell's weight
// is taken to sit `rear` behind the upright line while it is loose, so that it goes back and not forward, and it stops
// dead where it lands, without a bounce.
//
// Fits Drive as its load: `speed` is what the motor turns at, `step(dt, torque)` moves it on, `sensor()` is what the
// motion sensor shows.

import { S16 } from './motor.js'
import { SIDE } from './crash.js'

const DEGREES = 180 / Math.PI

// How far back the wheel leans on its stand [rad]: 64 degrees. The owner's word for a real S16 Pro (2026-12-27), and what the drawing of the
// parked wheel in KingSong's manual shows, measured on the picture (docs/simulator.md). The only place that holds this angle
export const STAND = 64 / DEGREES

export class Wheel {
  position = 0                   // metres along the road
  velocity = 0                   // metres a second
  pitch = 0                      // radians, forward positive: the shell's angle from upright
  rate = 0                       // radians a second
  lean = 0                       // radians: how far the weight is ahead of the shell's upright line
  asked = 0                      // radians: with `poise`, how far the rider wants the weight ahead of the vertical
  stopping = false               // with `poise`: the rider brings the wheel to a standstill, whatever `asked` says
  pushing = false                // with `poise`: the rider leans forward on purpose just now, also against pedals that tilt back
  poise = null                   // how the rider keeps their own balance (POISE in rider.js); null: stiff, `lean` stays as it is set
  acceleration = 0               // metres a second squared, in the last step
  held = false                   // a hand holds the wheel still and at its angle
  raising = 0                    // radians a second: how fast that hand is bringing it upright, 0 when it only holds
  loose = false                  // nobody is on it and the motor does not drive: it tips back onto its stand
  parked = false                 // it rests on its stand
  fallen = false                 // it went over as far as the ground allows, forwards, backwards or sideways
  roll = 0                       // radians: lean to the rider's right
  rollRate = 0                   // radians a second
  tip = 0                        // radians: the lean to the right that the rider asks for
  balancing = true               // the rider keeps the sideways balance; false: everything falls over sideways
  heading = 0                    // radians: turned to the right of the starting direction
  yawRate = 0                    // radians a second, to the right
  place = [0, 0]                 // metres on the ground: ahead of the start, and to its right
  quickness = 4                  // how fast the rider brings the lean to `tip` [1/s]: critically damped
  terrain = null                 // ground that is not level, with a way of its own to move the wheel on (dirt.js); null: level everywhere
  spun = null                    // radians a second: what the wheel spins at there, on a slope or in the air; null: as it rolls on the level
  felt = null                    // metres a second squared: gravity and the shell's own way up and down together, there; null: gravity
  crash = null                   // what it does once it has gone over (crash.js); null: it stops dead and lies as it fell
  slow = 1.5                     // metres a second: below about this speed leaning turns the wheel less and less

  // radius [m]; wheelMass [kg], wheelInertia [kg m^2] of what turns; bodyMass [kg], height [m] of its centre of mass
  // above the axle, bodyInertia [kg m^2] about that centre; drag [kg/m]: half the air's density x drag coefficient x
  // frontal area; rolling: the tyre's rolling resistance as a part of the weight; ground [rad]: the pitch at which it lies
  // down; side [rad]: the lean to the side at which it lies down; stand [rad]: how far back it rests on its stand;
  // rear [rad]: how far behind the upright line the weight of a loose wheel sits
  constructor(shape) { this.carry(shape) }

  // Take on the weights of this shape, as when a rider steps on or off. Where the wheel is and how it moves stay
  carry({ radius, wheelMass, wheelInertia, bodyMass, height, bodyInertia, drag = 0, rolling = 0, ground = Math.PI / 2, side = 1.4, gravity = 9.81, stand = STAND, rear = Math.PI / 90 }) {
    Object.assign(this, { radius, drag, rolling, ground, side, gravity, stand, rear })
    Object.assign(this, { wheelMass, wheelInertia })
    this.along = bodyMass + wheelMass + wheelInertia / radius ** 2
    this.about = bodyInertia + bodyMass * height ** 2
    this.arm = bodyMass * height
    this.weight = (bodyMass + wheelMass) * gravity
    // falling sideways as one piece about the tyre's contact: weight x height of the centre of mass, over the inertia there
    const up = height + radius
    this.topple = (bodyMass * up + wheelMass * radius) * gravity / (bodyInertia + bodyMass * up ** 2 + wheelMass * radius ** 2 + wheelInertia / 2)
  }

  // Bring it upright by hand at this rate [rad/s], and hold it there: from its stand, or from any tilt
  raise(rate = Math.PI / 4) { this.held = true; this.parked = false; this.raising = rate }

  // What the motor turns at [rad/s]: the wheel's turning as seen from the shell
  get speed() { return this.fallen && this.crash ? this.crash.speed : this.held || this.fallen || this.parked ? 0 : (this.spun ?? this.velocity / this.radius) - this.rate }

  // The force that holds it back at this speed [N], against the direction of travel
  resistance(velocity) { return this.drag * velocity * Math.abs(velocity) + this.rolling * this.weight * Math.tanh(velocity / 0.01) }

  // The two accelerations [x'', p''] in this state with this motor torque
  #accelerations(velocity, pitch, rate, torque) {
    const a = pitch + (this.loose ? -this.rear : this.lean), c = this.arm * Math.cos(a)
    const push = torque / this.radius - this.resistance(velocity) + this.arm * Math.sin(a) * rate * rate
    const turn = this.arm * this.gravity * Math.sin(a) - torque
    const d = this.along * this.about - c * c
    return [(push * this.about - c * turn) / d, (this.along * turn - c * push) / d]
  }

  // Move on by dt seconds with this motor torque [N m]. Fourth-order Runge-Kutta
  step(dt, torque) {
    if (this.fallen && this.crash) { this.terrain?.leave(this); this.crash.step(this, dt, torque); return }
    if (this.held || this.fallen || this.parked) {
      this.velocity = 0; this.rate = 0; this.acceleration = 0; this.rollRate = 0; this.yawRate = 0
      if (this.held && this.raising) this.#raised(dt)
      if (this.terrain) this.terrain.leave(this)
      return
    }
    if (this.poise && !this.loose) this.#balance(dt)
    if (this.terrain?.takes(this)) {                 // on the dirt road: it moves the wheel in its own way, and the rest goes on as here
      const moved = this.terrain.roll(this, dt, torque)
      if (this.terrain.air) this.#adrift(dt, moved); else this.#sideways(dt, moved)
      this.terrain.follow(this, dt); this.#down(); return
    }
    const f = (v, p, w) => { const [dv, dw] = this.#accelerations(v, p, w, torque); return [v, dv, w, dw] }
    const { position: x, velocity: v, pitch: p, rate: w } = this
    const k1 = f(v, p, w)
    const k2 = f(v + k1[1] * dt / 2, p + k1[2] * dt / 2, w + k1[3] * dt / 2)
    const k3 = f(v + k2[1] * dt / 2, p + k2[2] * dt / 2, w + k2[3] * dt / 2)
    const k4 = f(v + k3[1] * dt, p + k3[2] * dt, w + k3[3] * dt)
    const sum = i => (k1[i] + 2 * k2[i] + 2 * k3[i] + k4[i]) * dt / 6
    this.position = x + sum(0); this.velocity = v + sum(1); this.pitch = p + sum(2); this.rate = w + sum(3)
    this.acceleration = this.#accelerations(this.velocity, this.pitch, this.rate, torque)[0]
    this.#sideways(dt, this.position - x)
    this.#down()
  }

  // Whether it has come to rest on its stand or gone over, after a step. On its way back to the stand a loose wheel passes `ground`,
  // where the pedal of a ridden one would touch: that is no fall
  #down() {
    const over = !(this.loose && this.pitch < 0)
    if (this.crash) {                                // sideways on the paved road, on grass and on sand the crash begins where a rider can no longer hold it; on the dirt road as ever
      const { terrain } = this, thrown = this.fallen, side = terrain && (terrain.air || terrain.track.on(this.place[1]) && !terrain.track.soft?.(this.place[1])) ? this.side : SIDE
      if (thrown || (over && Math.abs(this.pitch) >= this.ground) || Math.abs(this.roll) >= side) { this.fallen = true; this.crash.begin(this, thrown); return }
    }
    if (this.loose && this.pitch <= -this.stand) { this.parked = true; this.pitch = -this.stand }
    else if (Math.abs(this.pitch) >= this.ground && over) { this.fallen = true; this.pitch = Math.sign(this.pitch) * this.ground }
    if (Math.abs(this.roll) >= this.side) { this.fallen = true; this.roll = Math.sign(this.roll) * this.side }
    if (this.fallen || this.parked) { this.velocity = 0; this.rate = 0; this.acceleration = 0; this.rollRate = 0; this.yawRate = 0 }
  }

  // The hand's part of a step: turned towards upright, and only held once it is there
  #raised(dt) {
    const way = -Math.sign(this.pitch), by = this.raising * dt
    if (Math.abs(this.pitch) <= by) { this.pitch = 0; this.raising = 0 } else { this.pitch += way * by; this.rate = way * this.raising }
  }

  // The rider's own balance over dt: the lean from the shell follows what puts the weight where the rider wants it
  #balance(dt) {
    const { quickness, reach, still, creep, straight, brake, heed, fast } = this.poise, v = this.velocity
    if (this.stopping) { this.#towards(Math.max(-brake, Math.min(brake, -still * v)), quickness, reach, dt); return }
    // upright and slow: against the way it rolls, less and less towards the speed `creep` and the lean `straight`
    const calm = Math.max(0, 1 - (v / creep) ** 2) * Math.max(0, 1 - Math.abs(this.asked) / straight)
    // at speed, pedals that tilt back are heeded: a lean that is only kept gives way, all of it once they are back by `heed`
    const kept = this.asked > 0 && v > fast && !this.pushing ? Math.max(0, Math.min(1, 1 + this.pitch / heed)) : 1
    this.#towards(this.asked * kept - still * v * calm, quickness, Math.max(reach, Math.abs(this.asked)), dt)       // on level pedals any lean can be asked for
  }

  // Bring the weight towards this angle ahead of the vertical, with ankles that bend no further than `most`
  #towards(weight, quickness, most, dt) {
    const want = Math.max(-most, Math.min(most, weight - this.pitch))
    this.lean += (want - this.lean) * Math.min(1, quickness * dt)
  }

  // The lean to the side, the turn it gives and the place on the ground, moved on by dt. moved: metres ridden in this step
  #sideways(dt, moved) {
    const w = this.quickness
    const pull = (roll, rate) => this.balancing ? w * w * (this.tip - roll) - 2 * w * rate : this.topple * Math.sin(roll)
    // midpoint rule: the push half way through the step moves the whole step
    const half = this.rollRate + pull(this.roll, this.rollRate) * dt / 2, middle = this.roll + this.rollRate * dt / 2
    this.roll += half * dt; this.rollRate += pull(middle, half) * dt
    const v = this.velocity
    this.yawRate = this.gravity * Math.tan(this.roll) * v / (v * v + this.slow * this.slow) || 0
    const facing = this.heading + this.yawRate * dt / 2
    this.place = [this.place[0] + moved * Math.cos(facing), this.place[1] + moved * Math.sin(facing) || 0]
    this.heading += this.yawRate * dt
  }

  // The same in the air: nothing pushes sideways there, so it goes straight on and its lean goes on as it was
  #adrift(dt, moved) {
    this.roll += this.rollRate * dt; this.yawRate = 0
    this.place = [this.place[0] + moved * Math.cos(this.heading), this.place[1] + moved * Math.sin(this.heading)]
  }

  // Energy of motion and of height together [J]
  energy() {
    const a = this.pitch + this.lean
    return this.along * this.velocity ** 2 / 2 + this.about * this.rate ** 2 / 2 + this.arm * Math.cos(a) * this.velocity * this.rate + this.arm * this.gravity * Math.cos(a)
  }

  // What a motion sensor at the axle shows: the pull along its three axes in g, and the turning rates in degrees a second.
  // The sensor's axes are taken to be: x backwards, y to the right, z up, as the wheel stands. That is the one flat mounting
  // which gives the signs KingSong's program reads as "pitched forward": x up for a forward tilt, y turning negative
  sensor() {
    if (this.fallen && this.crash) return this.crash.sensor()
    const g = this.gravity, sp = Math.sin(this.pitch), cp = Math.cos(this.pitch), sr = Math.sin(this.roll), cr = Math.cos(this.roll)
    const ahead = this.acceleration, across = this.velocity * this.yawRate           // speeding up, and the pull towards the middle of a turn
    const down = (this.felt ?? g) * cr + across * sr                                                // what presses the rider into the pedals
    const accel = [(down * sp - ahead * cp) / g || 0, (across * cr - (this.felt ?? g) * sr) / g || 0, (down * cp + ahead * sp) / g]
    const gyro = [-(this.rollRate * cp + this.yawRate * cr * sp) * DEGREES || 0, (this.yawRate * sr - this.rate) * DEGREES || 0, (this.rollRate * sp - this.yawRate * cr * cp) * DEGREES || 0]
    return { accel, gyro }
  }
}

// An S16 Pro with a rider, for the test rides. Only the radius is from KingSong's program (motor.js). The rest is made up
// to be plausible: a rider of 80 kg on a wheel of about 30 kg, of which 8 kg turn; the centre of the tilting weight 0.75 m
// above the axle; a standing person's drag; a soft tyre's rolling resistance; the pedal touches the road at about 45 degrees.
// Not the page's riders (rider.js), and on purpose: with the default rider's 35 kg m^2 here in place of 12, the versions up
// to 2.53 swing their pedals by several degrees from about 18 km/h on, and the rides behind the findings move. See
// "Wheel and rider" in docs/simulator.md before changing these
export const RIDDEN = { radius: S16.radius, wheelMass: 8, wheelInertia: 0.2, bodyMass: 102, height: 0.75, bodyInertia: 12, drag: 0.4, rolling: 0.01, ground: Math.PI / 4 }
