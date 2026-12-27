// Riding on ground that is not level, for the dirt road: up and down slopes, off the ground, through the air and down again.
// Wheel (wheel.js) hands its step over to this while the wheel is on such ground or in the air above it; on the
// paved road nothing here runs. The suspension (suspension.js) is moved from here then, in the same small steps, because
// here it does act on the ride.
//
// Three bodies: the wheel (tyre, rim, the motor's turning part), and on the suspension the shell with the rider, which also tilts.
// On the ground, with u the speed along the level, h' the ground's slope and k = sqrt(1 + h'^2):
//
//   V = push of the suspension + wheel mass x (g + the wheel's acceleration upward)        what the ground carries
//   (m + M) u' + m l cos(a) p'' = torque k / r - V h' - resistance + m l sin(a) p'^2 - turning part
//   m l cos(a) u' + J p'' = m l (g + the shell's acceleration upward) sin(a) - torque
//
// which on level ground are wheel.js's equations. The ground can only push: when V would be below zero, or the wheel hangs at the end
// of the suspension's travel and the shell goes up faster than the ground, the wheel leaves the ground.
// In the air V is zero and nothing holds the tyre: the motor turns the wheel freely against the body's tilt, as KingSong's program
// drives it. The suspension pushes the wheel down until it hangs at the end of its travel, and both fall together.
// It lands when the wheel's lowest point meets the ground. The wheel's own fall ends there at once; the shell's goes into the suspension.
//
// Made up: the tyre does not give and grips at once at any speed (its spin and the ride's speed meet as in a clutch that shuts, so the
// spin is not lost); the rider is a stiff weight, with no knees to take the landing; in the air
// the wheel keeps its direction and its lean to the side goes on as it was. The shell's tilt does not move its weight up or down.

const SPREAD = 0.005                                 // seconds over which a jolt is felt by the tilting body and the motion sensor: a hard stop has no length here, a real one has. Made up

export class Dirt {
  air = 0                        // seconds since the wheel left the ground; 0 while it is on it
  time = 0                       // seconds that this has moved the suspension by: the page's worker moves it for the rest
  last = null                    // the last obstacle ridden over: see #note
  #on = false                    // this had the wheel in the last step
  #carried = 0                   // V: what the ground carried in the last step [N]
  #climb = 0                     // how fast the wheel went up in the last step [m/s]
  #slope = 0; #bend = 0          // the ground's slope along the way the wheel goes, and how fast that changes [1/s]
  #from = [0, 0]                 // where the wheel left the ground
  #hits = 0                      // how often the suspension had reached its stop when the last obstacle began

  // suspension: the Suspension between the wheel and the shell. track: on(z), ground(x, z), over(x), as in track.js
  constructor(suspension, track) { Object.assign(this, { suspension, track }) }

  // Whether the wheel's next step is for this: it is on this ground, or still in the air
  takes(wheel) {
    if (this.air > 0 || this.track.on(wheel.place[1])) { if (!this.#on) this.#enter(wheel); return true }
    if (this.#on) this.leave(wheel)
    return false
  }

  // Take the wheel over, on the ground and as it rides
  #enter(wheel) {
    this.#on = true; this.air = 0; this.#climb = 0; this.#bend = 0
    this.#slope = this.#along(wheel)[1]; this.#carried = wheel.weight; wheel.felt = wheel.gravity
  }

  // Give the wheel back: it stands, has fallen, or is on other ground
  leave(wheel) { this.#on = false; this.air = 0; wheel.felt = wheel.spun = null }

  // The ground under the wheel: its height, and its slope along the way the wheel faces
  #along(wheel) {
    const [high, ahead, right] = this.track.ground(wheel.place[0], wheel.place[1])
    return [high, ahead * Math.cos(wheel.heading) + right * Math.sin(wheel.heading)]
  }

  // The first half of a step: speed, tilt and spin. Returns the metres moved along the level
  roll(wheel, dt, torque) {
    const { arm, about, radius } = wheel, turning = wheel.wheelInertia / radius ** 2, mass = wheel.along - turning
    const a = wheel.pitch + (wheel.loose ? -wheel.rear : wheel.lean), c = arm * Math.cos(a), swing = arm * Math.sin(a) * wheel.rate ** 2
    const turn = arm * wheel.felt * Math.sin(a) - torque, u = wheel.velocity
    let along = mass, push = swing - wheel.drag * u * Math.abs(u)
    if (!this.air) {
      const k = 1 + this.#slope ** 2
      along = mass + turning * k
      push = swing + torque / radius * Math.sqrt(k) - wheel.resistance(u) - this.#carried * this.#slope - turning * u * this.#slope * this.#bend
    }
    const d = along * about - c * c
    wheel.acceleration = (push * about - c * turn) / d
    wheel.rate += (along * turn - c * push) / d * dt; wheel.pitch += wheel.rate * dt
    wheel.velocity += wheel.acceleration * dt
    if (this.air) wheel.spun += torque / wheel.wheelInertia * dt; else wheel.spun = this.#rolling(wheel)
    wheel.position += wheel.spun * radius * dt
    return wheel.velocity * dt
  }

  // What the wheel spins at [rad/s] as it rolls up or down this slope without slipping
  #rolling(wheel) { return wheel.velocity * Math.sqrt(1 + this.#slope ** 2) / wheel.radius }

  // The second half, with the wheel at its new place: up and down, leaving the ground and landing
  follow(wheel, dt) {
    const { suspension } = this, [high, slope] = this.#along(wheel), climb = slope * wheel.velocity, own = wheel.wheelMass
    this.time += dt
    this.#note(wheel)
    if (!this.air) {
      const rising = (climb - this.#climb) / dt
      if (suspension.pushes(climb) + own * (wheel.gravity + rising) < 0 || suspension.leaves(climb)) { suspension.set(suspension.bottom, this.#climb); this.#from = [...wheel.place] }
      else {
        suspension.step(dt, high)
        this.#carried = suspension.mass * suspension.felt + own * (wheel.gravity + rising)
        this.#bend = (slope - this.#slope) / dt; this.#slope = slope; this.#climb = climb
        this.#feel(wheel, dt); return
      }
    }
    this.air += dt
    suspension.fly(dt, own)
    if (suspension.bottom <= high && suspension.climb <= climb) this.#land(wheel, high, slope, dt)
    this.#feel(wheel, dt)
  }

  // Down again: the wheel stops falling, and its spin and the ride's speed become one
  #land(wheel, high, slope, dt) {
    const { arm, about, radius } = wheel, turning = wheel.wheelInertia / radius ** 2, k = Math.sqrt(1 + slope ** 2)
    const c = arm * Math.cos(wheel.pitch + (wheel.loose ? -wheel.rear : wheel.lean)), body = wheel.along - turning - c * c / about
    const before = wheel.velocity, falling = this.suspension.climb, { last } = this
    if (last && this.air > last.air) Object.assign(last, { air: this.air, far: Math.hypot(wheel.place[0] - this.#from[0], wheel.place[1] - this.#from[1]) })
    if (last) last.down = Math.max(last.down, slope * before - falling)
    wheel.velocity = (body * before + k * turning * wheel.spun * radius) / (body + turning * k * k)
    wheel.rate -= c / about * (wheel.velocity - before)
    this.#slope = slope; this.#bend = 0; this.#climb = slope * wheel.velocity
    this.suspension.set(high, this.#climb); this.air = 0
    this.#carried = this.suspension.pushes(this.#climb) + wheel.wheelMass * (wheel.gravity + (this.#climb - falling) / dt)
    wheel.spun = this.#rolling(wheel)
  }

  // What the shell feels of up and down, for the tilting body and the motion sensor
  #feel(wheel, dt) { wheel.felt += (this.suspension.felt - wheel.felt) * Math.min(1, dt / SPREAD) }

  // Keep what the last obstacle did: { kind, size [m], start, kmh: the speed onto it, air [s] and far [m]: the longest flight,
  // down [m/s]: the fastest landing, used [m]: the most the suspension was pushed in, hits: how often it reached the stop }
  #note(wheel) {
    const over = this.track.over(wheel.place[0]), { suspension } = this
    if (over && over.start !== this.last?.start) {
      this.last = { kind: over.kind, size: over.size, start: over.start, kmh: wheel.velocity * 3.6, air: 0, far: 0, down: 0, used: 0, hits: 0 }
      this.#hits = suspension.hits
    }
    if (!this.last) return
    this.last.used = Math.max(this.last.used, suspension.used); this.last.hits = suspension.hits - this.#hits
  }
}
