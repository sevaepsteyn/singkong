// The rider after the wheel went over (crash.js): slow enough, they run it out and stay on their feet; faster, they go down, slide,
// perhaps roll, and lie still. What the page draws of them comes from here (web/fallen.js).
//
// Going down, the rider is one stiff rod with a weight at its middle, that tips over in one upright plane: free in the air, and
// pushed up by the ground at the feet and at the shoulders, each a damped spring, with friction x push against the way the body goes.
// By hand: whatever the ground's push does in between, it carries the weight on average, so friction takes g x friction off the speed
// each second in all, and the way to a stop is speed^2 / (2 x friction x g) and a little more for the time in the air.
//
// MADE UP: the speed up to which a rider runs it out, how fast they slow and right themselves; the body as a rod; every bend of the limbs, and
// that a body turns across and rolls about its long axis, more often from a higher speed. The friction is a round figure from what tests
// of sliding people gave (docs/simulator.md, "A crash"). Rider and wheel do not hit one another. It is a picture: it says nothing of what a fall does to a person.

export const RUN = 3.5                               // up to this speed they run it out [m/s], 12.6 km/h: a jog
const SLOWING = 1.7                                  // how fast a runner slows down [m/s^2]
const RIGHTING = 4                                   // how fast a runner gets upright again [1/s]
const STEP = 0.75                                    // a runner's step [m]
export const FRICTION = 0.6                          // clothes on asphalt
const CENTRE = 0.56, SHOULDER = 0.82, SPREAD = 0.25  // as parts of the height: the weight's centre and the shoulders above the soles, and the spread (rider.js)
const THICK = 0.1                                    // half a body's thickness [m]
const STIFF = 400, DAMP = 24                         // the ground's push for each kilogram: [N/m], [N s/m]
const SLIP = 0.05                                    // friction has its full force from this speed on [m/s]
const GRAVITY = 9.81, FINEST = 5e-4                  // the longest step it is worked out in [s]
const PEDAL = 0.179                                  // the pedals above the road [m]

// How the limbs are bent, in radians. For the legs and the arms: [left, right]. hip and shoulder: forward from hanging straight down
// the body; out: the arm away to the side; knee and elbow: bent. Each named by what the body does
const POSES = {
  stands: { hip: [0.02, 0.02], knee: [0.05, 0.05], shoulder: [0.05, 0.05], out: [0.15, 0.15], elbow: [0.2, 0.2] },
  forward: { hip: [0.5, 0.2], knee: [0.8, 0.5], shoulder: [1.6, 1.9], out: [0.35, 0.3], elbow: [0.5, 0.3] },
  back: { hip: [0.8, 1], knee: [0.7, 0.9], shoulder: [-0.7, -0.5], out: [0.6, 0.7], elbow: [0.3, 0.5] },
  prone: { hip: [0.1, 0.02], knee: [0.5, 0.1], shoulder: [3.05, 3], out: [0.5, 0.9], elbow: [0.12, 0.15] },
  supine: { hip: [0.45, 0.1], knee: [0.8, 0.15], shoulder: [0.1, -0.1], out: [0.9, 1.1], elbow: [0.3, 0.6] },
  rolls: { hip: [0.2, 0.15], knee: [0.4, 0.3], shoulder: [2.9, 2.8], out: [0.25, 0.2], elbow: [0.4, 0.5] },
}

export class Faller {
  time = 0
  mode = 'falls'                 // 'runs', 'falls', 'slides', 'stands' or 'lies'
  settled = false
  gone = 0                       // metres covered since they left the wheel
  roll = 0                       // turned about the body's long axis [rad]
  stride = 0                     // where a runner is in the step: pi for each step
  #hit = 0                       // the speed at which the body came down
  #turns = 0                     // how often it rolls
  #still = 0

  // who: { mass, height }. wheel: a Wheel as it goes over. ground(x, z): as in crash.js; high: the ground's height under the wheel, or the
  // wheel's lowest point in the air; climb: how fast that goes up; aside: to which side they part from the wheel, and `push` with how much [N s]
  constructor({ mass, height }, wheel, { ground = () => [0, 0, 0], high = 0, climb = 0, aside = 1, push = 0 } = {}) {
    const { heading, velocity } = wheel, ahead = wheel.pitch + wheel.lean, right = wheel.roll, tilt = Math.hypot(ahead, right)
    Object.assign(this, { mass, height, ground, heading, aside, tilt })
    // the upright plane in which the body tips: towards where it leans, or the way it goes
    this.toward = heading + (tilt > 0.02 ? Math.atan2(right, ahead) : velocity < 0 ? Math.PI : 0)
    this.rate = tilt > 0.02 ? (ahead * wheel.rate + right * wheel.rollRate) / tilt : Math.abs(wheel.rate)
    const up = PEDAL + CENTRE * height, [tx, tz] = [Math.cos(this.toward), Math.sin(this.toward)], out = Math.sin(tilt) * up, part = aside * push / mass
    this.place = [wheel.place[0] + out * tx, high + Math.cos(tilt) * up, wheel.place[1] + out * tz]
    const swing = this.rate * up
    this.velocity = [velocity * Math.cos(heading) + swing * Math.cos(tilt) * tx - part * Math.sin(heading), climb - swing * Math.sin(tilt), velocity * Math.sin(heading) + swing * Math.cos(tilt) * tz + part * Math.cos(heading)]
    this.inertia = mass * (SPREAD * height) ** 2
    this.ran = this.speed <= RUN; if (this.ran) this.mode = 'runs'
    this.bends = copy(POSES.stands)
  }

  // How fast they go over the ground [m/s]
  get speed() { return Math.hypot(this.velocity[0], this.velocity[2]) }

  // Move on by dt seconds
  step(dt) {
    if (this.settled) return
    const count = Math.ceil(dt / FINEST - 1e-9), h = dt / count, from = this.place
    this.time += dt
    for (let k = 0; k < count; k++) this.ran ? this.#run(h) : this.#fall(h)
    this.gone += Math.hypot(this.place[0] - from[0], this.place[2] - from[2])
    if (!this.ran) this.#sprawl(dt)
    this.#bend(dt)
  }

  // Running it out: slower and slower, and upright again
  #run(h) {
    const fast = this.speed, left = Math.max(0, fast - SLOWING * h)
    this.velocity = this.velocity.map((v, k) => k === 1 ? 0 : fast ? v * left / fast : 0)
    this.place[0] += this.velocity[0] * h; this.place[2] += this.velocity[2] * h
    this.tilt -= this.tilt * RIGHTING * h; this.stride += Math.PI * left / STEP * h
    const stand = this.ground(this.place[0], this.place[2])[0] + CENTRE * this.height * Math.cos(this.tilt)
    this.place[1] += (stand - this.place[1]) * Math.min(1, 8 * h)
    if (!left) { this.mode = 'stands'; if (this.tilt < 0.01 && this.time > 1) { this.#still += h; if (this.#still > 0.5) this.settled = true } }
  }

  // One small step of the rod: its weight, and the ground at its two ends
  #fall(h) {
    const { height, mass, tilt } = this, s = Math.sin(tilt), c = Math.cos(tilt), [tx, tz] = [Math.cos(this.toward), Math.sin(this.toward)]
    let lift = 0, turning = 0, down = false
    const fast = this.speed
    for (const long of [-CENTRE * height, (SHOULDER - CENTRE) * height]) {
      const [x, y, z] = this.place, deep = this.ground(x + long * s * tx, z + long * s * tz)[0] + THICK * Math.abs(s) - (y + long * c)
      if (deep <= 0) continue
      const press = mass * (STIFF * deep - DAMP * (this.velocity[1] - long * s * this.rate))
      if (press <= 0) continue
      if (long > 0) down = true
      lift += press; turning -= press * long * s
      const rub = fast ? Math.min(FRICTION * press * Math.min(1, fast / SLIP), mass * fast / h / 2) : 0
      if (fast) { const along = (this.velocity[0] * tx + this.velocity[2] * tz) / fast; turning -= rub * along * long * c; this.velocity[0] -= rub * this.velocity[0] / fast / mass * h; this.velocity[2] -= rub * this.velocity[2] / fast / mass * h }
    }
    this.velocity[1] += (lift / mass - GRAVITY) * h; this.rate += turning / this.inertia * h
    this.place = this.place.map((p, k) => p + this.velocity[k] * h); this.tilt += this.rate * h
    if (down && this.mode === 'falls') { this.mode = 'slides'; this.#hit = fast; this.#turns = Math.max(0, Math.round((fast - 3.5) / 5)); this.#from = this.toward }
    const slow = this.mode !== 'falls' && this.speed < 0.05 && Math.abs(this.velocity[1]) < 0.05 && Math.abs(this.rate) < 0.1
    this.#still = slow ? this.#still + h : 0
    if (this.#still > 0.3) { this.mode = 'lies'; if (this.#still > 1) { this.settled = true; this.velocity = [0, 0, 0]; this.rate = 0 } }
  }
  #from = 0; #down = 0           // the way it fell, and seconds since it came down

  // While sliding the body turns across the way it goes, and rolls: by how much of the slide is done
  #sprawl(dt) {
    if (this.mode === 'falls') return
    this.#down += dt
    const done = this.#hit ? 1 - Math.min(1, this.speed / this.#hit) ** 2 : 1, early = Math.min(1, 2 * done), smooth = early * early * (3 - 2 * early)
    this.toward = this.#from + this.aside * (this.#turns ? 1.2 : 0.35) * smooth
    this.roll = this.aside * 2 * Math.PI * this.#turns * done
  }

  // Whether the body came down on its back: 1 on the chest, -1 on the back, in between on a side
  get facing() { return Math.cos(this.#from - this.heading) }

  // One that came down on a side turns onto the chest, or the back if that is nearer, in half a second: how far so far [rad]
  get #turning() {
    const off = Math.atan2(Math.sin(this.#from - this.heading), Math.cos(this.#from - this.heading)), part = Math.min(1, 2 * this.#down)
    return (this.facing >= -0.3 ? off : off - Math.sign(off) * Math.PI) * part * part * (3 - 2 * part)
  }

  // The limbs go to what the body does now, in about an eighth of a second
  #bend(dt) {
    const front = this.mode === 'falls' ? Math.cos(this.toward - this.heading) >= -0.3 : this.facing >= -0.3
    let to = this.mode === 'stands' ? POSES.stands : this.mode === 'falls' ? (front ? POSES.forward : POSES.back)
      : this.#turns && this.mode === 'slides' && this.speed > 0.35 * this.#hit ? POSES.rolls : front ? POSES.prone : POSES.supine
    if (this.mode === 'runs') {
      const swing = Math.min(1, 0.35 + this.speed / 4), leg = [Math.sin(this.stride), -Math.sin(this.stride)], bent = [Math.cos(this.stride), -Math.cos(this.stride)]
      to = { hip: leg.map(v => 0.15 + 0.6 * swing * v), knee: bent.map(v => 0.25 + 0.9 * swing * Math.max(0, v)), shoulder: leg.map(v => -0.6 * swing * v), out: [0.3, 0.3], elbow: [1.2, 1.2] }
    }
    const part = Math.min(1, 8 * dt)
    for (const name in to) for (const k of [0, 1]) this.bends[name][k] += (to[name][k] - this.bends[name][k]) * part
  }

  // Energy of motion and height of the rod [J]
  energy() { const [x, y, z] = this.velocity; return this.mass * ((x * x + y * y + z * z) / 2 + GRAVITY * this.place[1]) + this.inertia * this.rate ** 2 / 2 }

  // For the drawing: place of the weight's centre, how far the body is tipped and towards where, the way it faces, its roll, how it moves
  // and how its limbs are bent; `low`: how far its lowest point is above the ground
  shown() {
    const { place, height, tilt } = this, s = Math.sin(tilt), c = Math.cos(tilt)
    const ends = [-CENTRE * height, (SHOULDER - CENTRE) * height].map(long => place[1] + long * c - THICK * Math.abs(s) - this.ground(place[0] + long * s * Math.cos(this.toward), place[2] + long * s * Math.sin(this.toward))[0])
    return { place: [...place], tilt, toward: this.toward, heading: this.heading + (this.mode === 'falls' || this.ran ? 0 : this.toward - this.#from + this.#turning), roll: this.roll, mode: this.mode, speed: this.speed, low: this.ran ? 0 : Math.max(0, Math.min(...ends)), ground: this.ground(place[0], place[2])[0], bends: copy(this.bends) }
  }
}

const copy = bends => Object.fromEntries(Object.entries(bends).map(([name, pair]) => [name, [...pair]]))
