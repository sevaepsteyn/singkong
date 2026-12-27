// The suspension, up and down only: everything that rides on the wheel (shell, batteries, pedals, rider) as one weight on
// a spring and a damper, above a wheel that follows the road exactly. The tyre's own give is left out.
//
//   force up on the weight = preload + stiffness x used + damping x rate        (the damping differs in and out)
//   used: how far it is pushed in [m], from 0 (fully out) to `travel` (on the stop). rate: how fast it is pushed in [m/s]
//
// Given a `spring` (linkage.js: the shock behind its linkage), the spring's part of the force is what that says, in place
// of preload + stiffness x used.
//
// Both stops are hard and do not bounce. SPRUNG's numbers are not KingSong's; the ones KingSong publishes are in
// linkage.js. The controller's program knows nothing of the suspension, and in this simulator the suspension does not
// change what the motion sensor shows or how the wheel rides: it is for the picture and for trying settings.

export class Suspension {
  used = 0                       // metres pushed in
  hits = 0                       // how many times it reached the bottom stop
  #speed = 0                     // the weight's speed upward [m/s]
  #height = 0                    // the road under the wheel at the last step [m]
  #rate = 0; #down = false

  // mass [kg] carried; travel [m]; stiffness [N/m]; preload [N]: the spring's push when fully out;
  // compression, rebound [N s/m]: the damper's force for each m/s while going in, and while coming out;
  // spring: anything with force(used) [N] and sag(weight) [m], in place of stiffness and preload
  constructor({ mass, travel, stiffness = 0, preload = 0, compression = 0, rebound = 0, gravity = 9.81, spring = null }) {
    Object.assign(this, { mass, travel, stiffness, preload, compression, rebound, gravity, spring })
  }

  // How far it sits pushed in with the weight at rest [m]
  get sag() {
    if (this.spring) return this.spring.sag(this.mass * this.gravity)
    return Math.max(0, Math.min(this.travel, (this.mass * this.gravity - this.preload) / this.stiffness))
  }

  // How fast it is being pushed in [m/s]; negative while it comes out
  get rate() { return this.#rate }

  // How far the weight stands above its lowest place over the wheel [m]
  get rise() { return this.travel - this.used }

  // The weight's height above flat ground, measured from its lowest place over the wheel [m]
  get height() { return this.#height + this.rise }

  // Put it at rest where the spring carries the weight
  settle() { this.used = this.sag; this.#speed = 0; this.#rate = 0; this.#down = false }

  // Move on by dt seconds, with the road under the wheel now at this height [m]. Steps of a millisecond at most
  step(dt, height = 0) {
    const steps = Math.max(1, Math.ceil(dt / 0.001 - 1e-9)), h = dt / steps, climb = (height - this.#height) / dt, spring = this.spring
    for (let k = 0; k < steps; k++) {
      const rate = climb - this.#speed
      const force = (spring ? spring.force(this.used) : this.preload + this.stiffness * this.used) + (rate > 0 ? this.compression : this.rebound) * rate
      this.#speed += (force / this.mass - this.gravity) * h
      this.used += (climb - this.#speed) * h
      if (this.used >= this.travel) { this.used = this.travel; this.#speed = Math.max(this.#speed, climb); if (!this.#down) this.hits++; this.#down = true }
      else { this.#down = false; if (this.used <= 0) { this.used = 0; this.#speed = Math.min(this.#speed, climb) } }
      this.#rate = climb - this.#speed
    }
    this.#height = height
  }
}

// A spring and damper for an S16 Pro with the test rides' rider of wheel.js: 102 kg carried, 80 mm of travel. All made up.
// The page gives it the chosen rider's weight (rider.js)
export const SPRUNG = { mass: 102, travel: 0.08, stiffness: 25000, preload: 400, compression: 800, rebound: 1600 }

// Roads to try it on: the height of the road [m] at a place x metres ahead of the start. The same right across
export const ROADS = {
  smooth: () => 0,
  // a rounded bump 5 cm high and 0.6 m long every 20 m, the first at 10 m
  bumps: x => { const d = Math.abs(((x - 10) % 20 + 30) % 20 - 10); return d < 0.3 ? 0.025 * (1 + Math.cos(Math.PI * d / 0.3)) : 0 },
  // rough ground: two waves, 0.9 m and 0.36 m long, together within 1.5 cm
  rough: x => 0.0075 + 0.004 * Math.sin(x * 7) + 0.0035 * Math.sin(x * 17.3 + 1),
}
