// What the wheel does from the moment it goes over: tips, bounces, slides, perhaps goes end over end, and lies still on a side.
// wheel.js hands its step over to this when it falls, if it was given one (`wheel.crash`); without one a fallen wheel stops dead, as before.
//
// The physics is one stiff body on the ground, in all three directions, with the tyre turning in it on its axle:
//
//   m v'  = the ground's pushes + weight
//   I w'  = their turning about the centre of the weight - w x (I w + J s) + the motor's torque on the shell        (Euler's equations)
//   J s'  = the motor's torque - the turning of the tyre's grip          s: the tyre's own turning, J its inertia
//
// The ground pushes at the tyre's lowest point and at the corners of the shell and the pedals (CORNERS). Each push is a stiff spring
// with a damper, never a pull, and rubs against the way the point slips: friction x push. So the tyre rolls, skids, or kicks the
// wheel over by itself, and energy only goes down but for what the motor puts in. Because the spinning tyre is in the equations, a
// wheel that lost its rider rolls on for a while before it goes down, as a coin does.
//
// Worked by hand or textbook: the equations. From wheel.js and rider.js: the weights. MADE UP: the corners (read off our own drawing),
// how soon a wheel with nobody on it veers and falls, and how much it digs in: both set so that it falls and stops as soon as the owner has seen real wheels do;
// how the inertia is shared out, all stiffness and damping, how the pedals fold, the bearing's drag, the small push the leaving rider gives. The friction is
// a round figure within what tests of sliding motorcycles gave (docs/simulator.md, "A crash"). The suspension is stiff here. The shell does not break.
// A picture of a fall, not a prediction of one.
//
// Axes on the ground: x ahead of the start, y up, z to the right; in the shell: ahead, up, to its right.

import { BODY } from './rider.js'
import { Faller } from './faller.js'

const TUBE = 0.038                                   // half the tyre's width [m]: its tread is round
const RISE = 0.082                                   // how far the suspension holds the shell up with nobody on it [m] (linkage.js: 88 mm less 5.6)
const REST = 0.063                                   // the same with a rider: BODY's heights are for this
const TYRE = { stiff: 1.5e5, damp: 500, grip: 0.8 }  // the tyre against the ground: [N/m], [N s/m], friction. Made up
const HARD = { stiff: 8e5, damp: 2500, grip: 0.45, catches: 2 }      // the shell and the pedals; a corner that strikes hard also catches on the road
const STRIKE = 3000                                  // from about this push on [N] it catches fully: ten times the wheel's weight. Without this a wheel would only skid on its nose. Made up
const WORN = 1000                                     // and the corners are ground round by rubbing: after this much work [J] they catch a third as well. Made up
const DENT = 0.06                                    // a corner gives and crumbles as the wheel turns over it: a push off the point by this much [m], against the turning. Made up
const SOFT = 1.3                                     // what the shell digs in besides its friction: a drag of this part of the ground's push, that does not turn the wheel. Made up, so that it stops as soon as the owner has seen real ones stop
const FADE = 1                                       // and slower than this it digs in less and less [m/s]
const FLAP = 40                                      // what a pedal takes to fold up [N], made up
const BEARING = 0.5                                  // what the hub's own drag takes from the tyre's spin [N m], made up
const SLIP = 0.05                                    // friction has its full force from this speed on [m/s]
const FINEST = 1e-4                                  // the longest step it is worked out in [s]
const KICK = 2                                       // how fast the leaving rider's feet tip the wheel to a side [rad/s], made up
const PUSH = 45                                      // and how much rider and wheel push one another aside [N s], at 3 m/s and faster; so that they do not lie on one spot. Made up
const SAND = { drag: 450, prop: 11, give: 0.12, twist: 1.3 }          // the deepest soft sand (desert.js) round the tyre of a wheel that got stuck: it holds the axle [N], and against leaning over [N m], in full after this lean [rad]; and slows its turning round [N m s]. Made up
const WRENCH = 4                                     // from this speed on [m/s] a rider who goes on without a stuck wheel kicks it to a side as hard as any other: slower, less. Made up
const VEER = 400                                     // how fast the pull to one side grows on a wheel that rolls on with nobody on it [rad/s^2 for each second]. Made up, so that it is down as soon as the owner has seen real ones go down
const LOOSE = 0.15                                   // and it starts as if the wheel had rolled alone for this long already [s]. Made up
const PAST = 0.14                                    // it counts as rolling on its tyre until the shell is tipped this much further than its stand lets it lean [rad], 8 degrees
const LYING = 0.8                                    // the wheel lies on its side when its axle stands this steep (1: straight up)
const LONG = 12                                      // seconds after which a fall is brought to an end by a growing drag: so that it always ends
export const SIDE = 0.75                                   // the lean to the side at which a ridden wheel counts as going over [rad]: 43 degrees, just past the 40 at which KingSong's program cuts the motor

// The shell's corners [ahead, up, out], for both sides: `up` from the axle with the suspension pushed right in. From web/wheel.js
const CORNERS = [
  [0.137, -0.113, 0.11], [-0.088, -0.093, 0.108], [0.115, 0.272, 0.109], [-0.172, 0.25, 0.109], [-0.176, 0.033, 0.114],       // the front leg, the battery box, its cap with the point at the back, the speaker
  [0.082, 0.315, 0.064], [-0.06, 0.315, 0.064], [0.134, 0.304, 0.057], [0.206, 0.235, 0.09], [0.176, 0.134, 0.101], [0.172, 0.02, 0.101],       // the top, the trolley handle, the front bar, the lamps
  [-0.253, -0.086, 0.07], [-0.286, -0.019, 0.07], [-0.295, 0.057, 0.054], [-0.241, 0.01, 0.042],       // the stand, the shock's lower end, the rear mudguard
]
const PEDAL = { up: -0.124, hinge: 0.125, long: 0.14, half: 0.12, thick: 0.011 }

const dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2]
const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
const DEGREES = 180 / Math.PI

export class Crash {
  who = null                     // the rider on the wheel, { mass, height }, or null: the page's worker keeps it up to date
  ground = () => [0, 0, 0]       // the ground at x, z: its height [m] and its slope ahead and to the right
  bog = () => 0                  // how soft the sand at x, z is, 0 to 1 (track.js)
  time = 0                       // seconds since the wheel went over
  settled = true                 // the wheel lies still
  stands = false                 // it does not lie: it stands, held up by the soft sand it is stuck in
  #leans = 0                     // the lean to the right that the sand round the tyre has taken on
  faller = null                  // the rider's own fall (faller.js), or null
  place = [0, 0, 0]              // the centre of the weight
  velocity = [0, 0, 0]
  turn = [1, 0, 0, 0]            // how the shell is turned, as a quaternion
  rates = [0, 0, 0]              // the shell's turning about its own axes: ahead, up, right [rad/s]
  spin = 0                       // the tyre's turning over the ground, forward positive [rad/s]
  turned = 0                     // the tyre's angle in the shell [rad]
  folds = [0, 0]                 // how far the left and the right pedal are folded up [rad]
  over = 0                       // how far the shell has gone round forwards (or backwards, negative) since it stood upright [rad]
  furthest = 0                   // the most of that, either way
  began = null                   // { kmh, way, thrown }: how it started
  slid = 0                       // metres covered since
  helped = 0                     // what the push that tips a balancing wheel to its side has put in [J]
  #accel = [0, 0, 1]
  #still = 0
  #worn = 0                      // what rubbing has taken off the shell's corners [J]
  #least = 0                     // how upright the shell of a wheel that rolls on its tyre is at least (1: straight up)
  #side = 1; #rolled = 0         // to which side a wheel that rolls on by itself veers (1: right), how strongly, and for how long it has rolled
  #tipping = 0; #balanced = 0    // to which side a wheel that stands on some edge is tipped over, and for how long already
  #axes = null

  // shape: the weights, as BODY in rider.js. corners: false for the bare tyre, for the tests
  constructor(shape = BODY) {
    const { radius, wheelMass, wheelInertia, shell, shellHeight, shellInertia } = shape, high = shellHeight + RISE - REST
    Object.assign(this, { radius, wheelInertia, mass: shell + wheelMass, gravity: 9.81 })
    this.up = shell * high / this.mass                                                                   // the centre of the weight above the axle
    const apart = shell * (high - this.up) ** 2 + wheelMass * this.up ** 2, disc = wheelInertia / 2
    // about the axes ahead, up and right. The shell's own: shellInertia about the axle's direction, and shared out as for a box 0.3 x 0.5 x 0.25 m
    this.inertia = [0.92 * shellInertia + apart + disc, 0.45 * shellInertia + disc, shellInertia + apart]
  }

  // The wheel goes over: take its place, speed, tilt and spin as they are, and let the rider go
  begin(wheel, thrown = false) {
    const { heading, pitch, roll } = wheel, dirt = wheel.terrain, flying = dirt?.air > 0
    this.time = this.slid = this.helped = this.#worn = this.#still = this.#tipping = this.#balanced = 0; this.#rolled = LOOSE; this.#least = Math.cos(wheel.stand + PAST); this.settled = false; this.#side = chance(wheel); this.folds = [0, 0]; this.over = this.furthest = pitch
    this.heading = heading; this.stands = false; this.#leans = Math.sin(roll)
    const stuck = dirt?.stuck ?? null, hard = stuck === null ? 1 : Math.min(1, stuck / WRENCH)       // stopped by soft sand: the rider goes on over it, straight ahead
    const half = (a, k) => { const q = [Math.cos(a / 2), 0, 0, 0]; q[k] = Math.sin(a / 2); return q }
    this.turn = product(product(half(-heading, 2), half(roll, 1)), half(-pitch, 3)); this.#turned()
    const [ahead, up, right] = this.#axes, [x, z] = wheel.place, base = flying ? dirt.suspension.bottom : this.ground(x, z)[0]
    const { velocity: v, rate, rollRate, yawRate } = wheel, spin = wheel.spun ?? v / wheel.radius
    const go = [Math.cos(heading), 0, Math.sin(heading)], aside = [-go[2], 0, go[0]]
    // turning: to the side about the way it goes, forwards about the axle, and round
    const world = [0, 1, 2].map(k => rollRate * go[k] - rate * right[k] + (k === 1 ? -yawRate : 0))
    const kick = this.who ? this.#kick(wheel) * hard : 0; if (kick) this.#side = Math.sign(kick) * Math.abs(this.#side)
    this.rates = [dot(world, ahead) + KICK * kick * Math.cos(pitch), dot(world, up) + KICK * kick * Math.sin(pitch), dot(world, right)]
    this.spin = spin; this.turned = wheel.position / wheel.radius - pitch
    // the wheel leans about the tyre's contact: where that puts the axle, and how fast the axle goes
    const { radius } = this, lean = [-Math.sin(heading) * Math.sin(roll), Math.cos(roll), Math.cos(heading) * Math.sin(roll)]
    const axle = [x + radius * lean[0], base + radius * lean[1], z + radius * lean[2]]
    const climb = flying ? dirt.suspension.climb : 0
    const going = [0, 1, 2].map(k => v * go[k] + rollRate * radius * (Math.cos(roll) * aside[k] - (k === 1 ? Math.sin(roll) : 0)) + (k === 1 ? climb : 0))
    this.place = axle.map((a, k) => a + this.up * up[k])
    const swing = cross(world, up.map(u => u * this.up)); this.velocity = going.map((a, k) => a + swing[k])
    // rider and wheel part: the rider to the side they fall to, or away from where the wheel tips
    const apart = Math.abs(roll) > 0.6 ? Math.sign(roll) : -kick, push = this.who?.mass && stuck === null ? PUSH * Math.min(1, Math.abs(v) / 3) : 0
    this.velocity = this.velocity.map((a, k) => a - apart * push / this.mass * aside[k])
    this.#free()
    const way = Math.abs(roll) > 0.6 ? (roll > 0 ? 'to the right' : 'to the left') : pitch < 0 ? 'backwards' : 'forwards'
    this.began = { kmh: (stuck ?? Math.abs(v)) * 3.6, way: thrown ? null : way, thrown, stuck: stuck !== null }
    this.faller = this.who?.mass ? new Faller(this.who, wheel, { ground: this.ground, high: base, climb, aside: apart, push }) : null
    this.#shown(wheel)
  }

  // Which way the leaving rider's feet push the wheel: the way it leans or turns already, or by chance. Made up
  #kick({ roll, yawRate }) { return Math.sign(Math.abs(roll) > 0.01 ? roll : Math.abs(yawRate) > 0.01 ? yawRate : this.#side) }

  // Lift the wheel until no hard corner is in the ground, so that no spring starts loaded
  #free() {
    let deep = 0
    this.#touching((point, arm, kind, ground, given) => { if (!given) deep = Math.max(deep, ground[0] - point[1]) })
    this.place[1] += deep
  }

  // Move on by dt seconds with this motor torque on the tyre [N m]; `wheel` is told how it is
  step(wheel, dt, torque) {
    const count = Math.max(1, Math.ceil(dt / FINEST - 1e-9)), h = dt / count
    this.time += dt
    if (this.faller && !this.faller.settled) this.faller.step(dt)
    for (let k = 0; k < count; k++) this.settled ? this.#hub(h, torque) : this.#move(h, torque)
    if (!this.settled) this.#rest(dt)
    this.#shown(wheel)
  }

  // What the motor turns at [rad/s]: the tyre's turning as seen from the shell
  get speed() { return this.spin + this.rates[2] }

  // Lying still: only the tyre still turns, on its bearing and with the motor
  #hub(h, torque) {
    const before = this.spin
    this.spin += torque / this.wheelInertia * h; this.spin -= Math.sign(this.spin) * Math.min(Math.abs(this.spin), BEARING / this.wheelInertia * h)
    this.turned += (before + this.spin) / 2 * h
  }

  // The shell's axes on the ground, from how it is turned: ahead, up, right
  #turned() {
    const [w, x, y, z] = this.turn
    this.#axes = [
      [1 - 2 * (y * y + z * z), 2 * (x * y + w * z), 2 * (x * z - w * y)],
      [2 * (x * y - w * z), 1 - 2 * (x * x + z * z), 2 * (y * z + w * x)],
      [2 * (x * z + w * y), 2 * (y * z - w * x), 1 - 2 * (x * x + y * y)],
    ]
  }

  // Every point that is in the ground now: met(point, from the axle, kind of surface, the ground there, side of a pedal that gives way or 0)
  #touching(met) {
    const [ahead, up, right] = this.#axes, [px, py, pz] = this.place, lift = this.up
    const axle = [px - lift * up[0], py - lift * up[1], pz - lift * up[2]]
    const floor = this.ground(axle[0], axle[2])[0]
    if (axle[1] > floor + 5) return
    // a point of the shell, by its place from the axle; nothing is made of one that is above the ground
    const look = (x, y, z, kind, side = 0) => {
      const high = axle[1] + x * ahead[1] + y * up[1] + z * right[1]
      if (high > floor + 1) return                   // no ground so near is as high as that
      const ax = x * ahead[0] + y * up[0] + z * right[0], az = x * ahead[2] + y * up[2] + z * right[2], ground = this.ground(axle[0] + ax, axle[2] + az)
      if (high < ground[0]) met([axle[0] + ax, high, axle[2] + az], [ax, high - axle[1], az], kind, ground, side)
    }
    // the tyre: down from the axle within the wheel's own plane, then straight down through the round of the tread
    const tall = Math.sqrt(1 - right[1] ** 2)
    if (tall > 0.05) { const d = (this.radius - TUBE) / tall + TUBE; look(-d * ahead[1], -d * up[1], -TUBE * right[1], TYRE) }
    for (const [x, y, z] of CORNERS) for (const side of [-1, 1]) look(x, y + RISE, side * z, HARD)
    for (const side of [-1, 1]) {
      // its root and its edge, on the underside. The ground pushing from below folds it up; from above it stands against its stop
      const fold = this.folds[(side + 1) / 2], c = Math.cos(fold), s = Math.sin(fold), y = PEDAL.up + RISE - PEDAL.thick * c, z = PEDAL.hinge + PEDAL.thick * s
      const gives = fold < Math.PI / 2 && up[1] * c - side * right[1] * s > 0
      for (const x of [-PEDAL.half, PEDAL.half]) { look(x, y, side * z, HARD); look(x, y + PEDAL.long * s, side * (z + PEDAL.long * c), HARD, gives ? side : 0) }
    }
  }

  // The ground's push [N] on a point that is this deep in it and moves at `going`
  #push(point, going, { stiff, damp, grip, catches = 0 }, [high, sx, sz], h) {
    const long = Math.hypot(sx, 1, sz), n = [-sx / long, 1 / long, -sz / long], into = dot(going, n)
    const press = stiff * (high - point[1]) * n[1] - damp * into
    if (press <= 0) return null
    const slip = [going[0] - into * n[0], going[1] - into * n[1], going[2] - into * n[2]], fast = Math.hypot(...slip)
    // the last limit: friction stops a slip, it never turns it round within one step
    const rub = fast ? Math.min((grip + catches * Math.exp(-this.#worn / WORN) * Math.min(1, (press / STRIKE) ** 2)) * press * Math.min(1, fast / SLIP), 2 * fast / h) / fast : 0
    if (catches) this.#worn += rub * fast * fast * h
    return [press * n[0] - rub * slip[0], press * n[1] - rub * slip[1], press * n[2] - rub * slip[2]]
  }

  // One small step of the equations at the top
  #move(h, torque) {
    const { mass, inertia, wheelInertia: disc, rates: w, velocity: v } = this, [ahead, up, right] = this.#axes
    const world = [0, 1, 2].map(k => w[0] * ahead[k] + w[1] * up[k] + w[2] * right[k]), offset = up.map(u => u * this.up)
    const force = [0, 0, 0], moment = [0, 0, 0]
    let dents = 0                                    // the pushes on hard corners together [N]
    let rolls = false                                // the tyre is on the ground
    let grip = 0                                     // the ground's turning of the tyre about its axle
    this.#touching((point, arm, kind, ground, side) => {
      const from = [arm[0] - offset[0], arm[1] - offset[1], arm[2] - offset[2]], going = cross(world, from), tyre = kind === TYRE
      for (let k = 0; k < 3; k++) going[k] += v[k]
      if (tyre) { rolls = true; const extra = cross(right, arm), more = -this.spin - w[2]; for (let k = 0; k < 3; k++) going[k] += more * extra[k] }      // the tyre turns by itself about the axle
      let push
      if (side) {
        const k = (side + 1) / 2
        this.folds[k] = Math.min(Math.PI / 2, this.folds[k] + (ground[0] - point[1]) / PEDAL.long * Math.min(1, h / 0.0005)); push = [0, going[1] < 0 ? FLAP : 0, 0]
      } else push = this.#push(point, going, kind, ground, h)
      if (!push) return
      if (!tyre && !side) dents += Math.abs(push[1])
      const turning = cross(from, push), axial = tyre ? dot(cross(arm, push), right) : 0
      grip += axial
      for (let k = 0; k < 3; k++) { force[k] += push[k]; moment[k] += turning[k] - axial * right[k] }
    })
    // digging in: against the way it goes. The tyre scrubs as much, but only along the way it rolls. Never more than half of that in one step
    const flat = Math.max(FADE, Math.hypot(v[0], v[2])), most = 0.25 * mass / h, soft = Math.min(SOFT * dents / flat, most), long = Math.hypot(right[0], right[2]) || 1
    const go = [right[2] / long, -right[0] / long], scrub = Math.min(SOFT * Math.max(0, force[1] - dents) / flat, most) * (v[0] * go[0] + v[2] * go[1])
    force[0] -= soft * v[0] + scrub * go[0]; force[2] -= soft * v[2] + scrub * go[1]
    const held = this.#sand(offset, world, force, moment)
    // the motor turns the tyre one way and the shell the other; the hub drags on both
    const drive = torque - BEARING * Math.tanh(this.speed / 0.5), late = this.stands ? 0 : Math.max(0, this.time - LONG)
    const m = [dot(moment, ahead), dot(moment, up), dot(moment, right) + drive]
    const l = [inertia[0] * w[0], inertia[1] * w[1], inertia[2] * w[2] - disc * this.spin], gyro = cross(w, l)
    const round = Math.hypot(...w), stops = DENT * dents / Math.max(1, round)
    const faster = [0, 1, 2].map(k => (m[k] - gyro[k] - Math.min(stops, 0.5 * inertia[k] / h) * w[k]) / inertia[k])
    // what a sensor at the axle feels: the pushes, and its own way round the centre of the weight
    const back = [0, -this.up, 0], one = cross(faster, back), two = cross(w, cross(w, back)), felt = [ahead, up, right].map((axis, k) => dot(force, axis) / mass + one[k] + two[k])
    this.#accel = [-felt[0] / this.gravity, felt[2] / this.gravity, felt[1] / this.gravity]
    const less = Math.max(0, 1 - 0.5 * late * h)
    this.velocity = [(v[0] + force[0] / mass * h) * less, v[1] + (force[1] / mass - this.gravity) * h, (v[2] + force[2] / mass * h) * less]
    this.place = this.place.map((p, k) => p + this.velocity[k] * h)
    this.rates = w.map((r, k) => (r + faster[k] * h) * less)
    this.spin = (this.spin + (drive - grip) / disc * h) * less; this.turned += this.speed * h
    // a wheel that rolls on with nobody on it does not stay up: a pull to one side grows, and it curves off that way and goes down (not one that soft sand holds)
    if (rolls && !held && up[1] > this.#least && !this.#tipping && Math.hypot(v[0], v[2]) > 1) { this.#rolled += h; this.#lean(-this.#side * VEER * this.#rolled * h, right) }
    else if (rolls) this.#rolled = 0
    // a wheel that stands still by itself on some edge is tipped over to the side, gently
    if (this.#tipping) this.#lean(this.#tipping * 160 * this.#balanced * h, right)
    const [a, b, c] = this.rates, q = this.turn, moved = product(q, [0, a, b, c]).map((d, k) => q[k] + d * h / 2), size = Math.hypot(...moved)
    this.turn = moved.map(d => d / size); this.#turned()
  }

  // Soft sand round the tyre: it holds the axle back, and props the wheel up like a wedge that gives way when it is pushed too hard. Returns whether it does
  #sand(offset, world, force, moment) {
    const [, up, right] = this.#axes, soft = up[1] > 0.3 ? this.bog(this.place[0] - offset[0], this.place[2] - offset[2]) : 0
    if (!soft || this.place[1] - offset[1] - this.radius > this.ground(this.place[0], this.place[2])[0] + 0.05) return false
    const by = cross(world, offset), going = [this.velocity[0] - by[0], 0, this.velocity[2] - by[2]], hold = soft * SAND.drag / Math.max(0.05, Math.hypot(...going))
    const drag = going.map(v => -hold * v), turned = cross(offset.map(o => -o), drag), lean = -right[1], give = SAND.give
    this.#leans = Math.max(lean - give, Math.min(lean + give, this.#leans))
    const prop = soft * SAND.prop * (lean - this.#leans) / give + soft * SAND.twist * this.rates[0], to = cross(right, [0, prop, 0])
    for (let k = 0; k < 3; k++) { force[k] += drag[k]; moment[k] += turned[k] + to[k] - (k === 1 ? soft * SAND.twist * world[1] : 0) }
    return true
  }

  // Turn faster to the side by this much [rad/s], positive to the left, and count the work
  #lean(push, right) {
    const to = cross(right, [0, push, 0])
    this.rates = this.rates.map((r, k) => { const more = dot(to, this.#axes[k]); this.helped += this.inertia[k] * (r + more / 2) * more; return r + more })
  }

  // Follow how far it went round and slid, and see whether it lies still: slow for a third of a second, on its side
  #rest(dt) {
    const slow = Math.hypot(...this.velocity) < 0.04 && Math.hypot(...this.rates) < 0.15, [ahead, up, right] = this.#axes
    this.slid += Math.hypot(this.velocity[0], this.velocity[2]) * dt
    if (Math.abs(right[1]) < 0.9) {                 // lying nearly flat there is no forwards round
      const now = Math.atan2(-ahead[1], up[1])
      this.over += Math.atan2(Math.sin(now - this.over), Math.cos(now - this.over))
      if (Math.abs(this.over) > Math.abs(this.furthest)) this.furthest = this.over
    }
    this.#still = slow ? this.#still + dt : 0
    // stuck in soft sand it may stand: then it is left standing, and moves as it will
    this.stands = Math.abs(right[1]) < 0.6 && up[1] > 0.6 && (this.stands || this.#still > 0.3) && this.bog(this.place[0] - this.up * up[0], this.place[2] - this.up * up[2]) > 0.2
    if (this.stands) { this.#tipping = this.#balanced = 0; return }
    // it stands on some edge: tipped to the side from now on, harder and harder, until it lies
    if (Math.abs(right[1]) >= LYING) this.#tipping = this.#balanced = 0
    else if (this.#tipping) this.#balanced += dt
    else if (this.#still > 0.2) this.#tipping = right[1] < 0 ? -1 : 1
    if (this.#still > 0.3 && Math.abs(right[1]) >= LYING) { this.settled = true; this.velocity = [0, 0, 0]; this.rates = [0, 0, 0]; this.#accel = [-ahead[1], right[1], up[1]] }
  }

  // Tell the wheel how it is: its place, speed over the ground, tilts and what its tyre turned
  #shown(wheel) {
    const [ahead, up, right] = this.#axes, [x, , z] = this.place, [vx, , vz] = this.velocity
    wheel.place = [x - this.up * up[0], z - this.up * up[2]]
    wheel.velocity = this.settled ? 0 : Math.hypot(vx, vz); wheel.acceleration = 0
    wheel.position = (this.turned + Math.atan2(-ahead[1], up[1])) * wheel.radius
    wheel.pitch = Math.atan2(-ahead[1], up[1]); wheel.roll = Math.asin(Math.max(-1, Math.min(1, -right[1])))
    wheel.rate = -this.rates[2]; wheel.rollRate = this.rates[0]; wheel.yawRate = -this.rates[1]
  }

  // What the motion sensor in the shell shows, in the chip's axes (wheel.js): back, right, up; in g and degrees a second
  sensor() { const [a, b, c] = this.rates; return { accel: this.#accel, gyro: [-a * DEGREES, c * DEGREES, b * DEGREES] } }

  // Energy of motion, of height and in the ground's springs [J]
  energy() {
    const { inertia, rates: w, velocity: v } = this
    let sum = this.mass * (dot(v, v) / 2 + this.gravity * this.place[1]) + inertia.reduce((e, i, k) => e + i * w[k] ** 2 / 2, 0) + this.wheelInertia * this.spin ** 2 / 2
    this.#touching((point, arm, { stiff }, ground, given) => { if (!given) sum += stiff * (ground[0] - point[1]) ** 2 / 2 })
    return sum
  }

  // Whether both the wheel and the rider are still
  get done() { return (this.settled || this.stands) && (!this.faller || this.faller.settled) }

  // How often it went end over end, in half turns: 1 is upside down and on
  get halves() { return Math.floor(Math.abs(this.furthest) / Math.PI) }

  // What the page draws: the axle, the shell's three axes (ahead, up, right), the tyre in it, the pedals' folds, and the rider
  shown() {
    const up = this.#axes[1]
    return { axle: this.place.map((p, k) => p - this.up * up[k]), axes: this.#axes, spin: this.turned, folds: [...this.folds], heading: this.heading, time: this.time, stands: this.stands, rider: this.faller?.shown() ?? null, done: this.done }
  }

  // What happened, in words, once both are still
  story() {
    const { began, halves, slid } = this, metres = d => `${d < 10 ? d.toFixed(1) : d.toFixed(0)} m`
    const how = began.thrown ? `The landing was too hard at ${began.kmh.toFixed(0)} km/h and threw the rider off.` : `The wheel went over ${began.way} at ${began.kmh.toFixed(0)} km/h.`
    const flip = halves < 1 ? '' : halves === 1 ? ' went over its top and' : ` went ${Math.floor(halves / 2) === 1 ? 'once' : Math.floor(halves / 2) === 2 ? 'twice' : `${Math.floor(halves / 2)} times`} end over end and`
    const rider = !this.faller ? '' : this.faller.ran ? ' The rider ran it out and stayed up.' : ` The rider went down and slid to a stop after ${metres(this.faller.gone)}.`
    if (began.stuck) return `Soft sand stopped the wheel, which went into it at ${began.kmh.toFixed(0)} km/h, and the rider went on without it. The wheel ${this.stands ? 'got stuck and still stands in the sand' : 'fell over'}.${rider} "Reset" starts again.`
    return `${how} ${began.thrown ? 'The wheel' : 'It'}${flip} came to rest after ${metres(slid)}.${rider} "Reset" starts again.`
  }
}

// To which side, 1 right or -1 left, and how strongly (0.7 to 1.3) this wheel veers: by chance as it looks, but always the same for the same fall
function chance({ position, velocity, rate, pitch, place: [x, z] }) {
  let mix = 2166136261
  for (const v of [position, velocity, rate, pitch, x, z]) { mix = Math.imul(mix ^ Math.round(v * 1000), 16777619); mix ^= mix >>> 15 }
  mix = Math.imul(mix, 2246822519); mix = (mix ^ mix >>> 13) >>> 0
  return (mix & 1 ? 1 : -1) * (0.7 + 0.6 * (mix >>> 1) / 2 ** 31)
}

// Two turns one after the other, the right one first, as quaternions
function product([a, b, c, d], [e, f, g, h]) {
  return [a * e - b * f - c * g - d * h, a * f + b * e + c * h - d * g, a * g - b * h + c * e + d * f, a * h + b * g - c * f + d * e]
}

