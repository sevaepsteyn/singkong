// The rider's knees, for the dirt road (dirt.js): a spring and a damper between the shell and the rider, with a limited travel.
// The shell rides on the suspension, and the rider on these. On the paved road the rider is one stiff weight with the shell, as before.
//
//   push = stiffness x bent + damping x how fast they bend        never below zero: legs do not pull the body down
//   bent: 0 with straight legs; standing still the spring carries the rider's weight
//
// All of it scales with the rider's height and weight, and all of it is made up (docs/simulator.md, "The dirt road"): standing, the knees
// give 3 % of the height; they can bend by 10 % of it; the damping is half of what would stop the rider just without a bounce.
// Straight legs take the rider along with the pedals, as if the feet held on. At the end of the bend rider and shell go on as one: `struck`
// is how fast the rider was still coming down then.

const STANCE = 0.03, REACH = 0.1, DAMPED = 0.5, GRAVITY = 9.81

export class Knees {
  speed = 0                      // the rider's own speed upward [m/s]
  hits = 0                       // how often they were bent right through
  struck = 0                     // how fast the rider was still coming down at the last of those [m/s]
  #down = false

  // The rider { mass [kg], height [m] }, standing at rest
  constructor({ mass, height }) {
    this.mass = mass; this.stance = STANCE * height; this.reach = REACH * height
    this.stiffness = mass * GRAVITY / this.stance; this.damping = 2 * DAMPED * Math.sqrt(this.stiffness * mass)
    this.bent = this.stance; this.felt = GRAVITY
  }

  // The push on the rider, and down on the shell [N], with the shell going up this fast [m/s]
  push(shell) { return Math.max(0, this.stiffness * this.bent + this.damping * (shell - this.speed)) }

  // Move the rider on by dt under this push, over a shell of this mass [kg] that now goes up this fast. Returns the shell's speed: at an end
  // of the bend the two share what movement they have
  step(dt, push, shell, shellMass) {
    const before = this.speed
    this.speed += (push / this.mass - GRAVITY) * dt; this.bent += (shell - this.speed) * dt
    const straight = this.bent <= 0, through = this.bent >= this.reach
    if (straight || through) {
      if (through && !this.#down) { this.hits++; this.struck = shell - this.speed }
      this.bent = straight ? 0 : this.reach
      if (straight ? shell < this.speed : shell > this.speed) shell = this.speed = (this.mass * this.speed + shellMass * shell) / (this.mass + shellMass)
    }
    this.#down = through; this.felt = (this.speed - before) / dt + GRAVITY
    return shell
  }
}
