// The linkage between the shock and the wheel, and the figures KingSong publishes for the S16's suspension.
//
// The shock (a coil spring over a damper) does not sit straight between the wheel and the shell: arms join them, so that
// the shock moves less than the wheel does. With `used` the wheel's movement and `shock` the shock's, both from fully out:
//
//   ratio(used) = d shock / d used                                  how far the shock moves for each metre at the wheel
//   push at the wheel = spring's force x ratio                      (the work at the wheel is the work at the shock)
//   spring's force    = rate x (preload + shock)
//
// so with an even leverage the wheel feels a spring of rate x ratio^2. KingSong gives the two ends, 88 mm and 51 mm, and
// not how the leverage changes between them. Here it changes in a straight line about its average:
//
//   ratio(used) = stroke / travel x (1 + progression x (2 used / travel - 1))
//
// progression 0: even (the default). Above 0 the suspension gets stiffer as it goes in; below 0 softer. The shock's whole
// movement is `stroke` whatever the progression. The shape is made up: the real linkage's was not measured.
//
// What "750 lb" measures KingSong does not say. It is taken as pounds of force for each inch, the way bicycle coil
// springs are marked: likely, not known. See docs/suspension-plan.md.

import { Suspension } from './suspension.js'

// One pound of force for each inch, in newtons a metre
export const POUND_INCH = 4.4482216152605 / 0.0254

// KingSong's figures: travel at the wheel [m], the shock's own travel [m] (given for the S16; likely the same in the
// S16 Pro), and the spring [N/m]
export const PUBLISHED = { travel: 0.088, stroke: 0.051, rate: 750 * POUND_INCH }

// Our damping at the wheel for the page [N s/m]. Made up: a quarter (going in) and a half (coming out) of the damping at
// which the default rider on this spring would just not bounce, as the older made-up values were for theirs
export const DAMPING = { compression: 1100, rebound: 2200 }

export class Linkage {
  // travel [m] at the wheel; stroke [m] at the shock; rate [N/m] of the spring; preload [m]: how far the spring is
  // squeezed with the suspension fully out; progression: see above, between -1 and 1
  constructor({ travel, stroke, rate, preload = 0, progression = 0 }) { Object.assign(this, { travel, stroke, rate, preload, progression }) }

  // How far the shock moves for each metre at the wheel, with the wheel pushed in this far [m]
  ratio(used) { return this.stroke / this.travel * (1 + this.progression * (2 * used / this.travel - 1)) }

  // How far the shock is pushed in [m] with the wheel pushed in this far [m]
  shock(used) { return this.stroke / this.travel * (used + this.progression * (used * used / this.travel - used)) }

  // The spring's push at the wheel [N]
  force(used) { return this.rate * (this.preload + this.shock(used)) * this.ratio(used) }

  // How much that push grows for each metre more [N/m]: the spring as the wheel feels it
  stiffness(used) {
    const ratio = this.ratio(used), bend = this.stroke / this.travel * this.progression * 2 / this.travel
    return this.rate * (ratio * ratio + (this.preload + this.shock(used)) * bend)
  }

  // How far the wheel sits pushed in under this weight [N], between fully out and the stop [m]. Found by halving
  sag(weight) {
    if (this.force(0) >= weight) return 0
    if (this.force(this.travel) <= weight) return this.travel
    let low = 0, high = this.travel
    for (let k = 0; k < 50; k++) { const middle = (low + high) / 2; if (this.force(middle) < weight) low = middle; else high = middle }
    return (low + high) / 2
  }
}

// The page's suspension for this mass [kg]: KingSong's figures on an even linkage, with our damping
export function suspended(mass, settings = {}) {
  return new Suspension({ mass, travel: PUBLISHED.travel, ...DAMPING, spring: new Linkage({ ...PUBLISHED, ...settings }) })
}
