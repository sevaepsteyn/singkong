// Riders, and what a rider's weight and height make of the wheel's ride.
//
// The body that tilts in wheel.js is two things taken as one stiff piece: the wheel's own shell (batteries, frame, pedals)
// and the rider standing on the pedals. This file puts the two together for a rider of a given weight and height:
//
//   mass      = shell + rider
//   height    = (shell x its centre's height + rider x the rider's centre's height) / mass          (above the axle)
//   inertia   = each one's own inertia, plus each one's mass x (its distance from the shared centre)^2
//   drag      = the drag of an 80 kg rider of 1.75 m, x sqrt(weight x height / (80 kg x 1.75 m))
//
// The rider's own figures are simple and made up: the centre of the weight 0.56 of the height above the soles, the weight
// spread as if a quarter of the height from that centre (inertia = mass x (height / 4)^2), and a front that grows with
// height and girth. Only the averages' weights and heights, the wheel's radius and its weight come from somewhere: see
// RIDERS and BODY. A rider's build, female or male, changes the figure drawn (web/rider.js) and nothing here: the same weight
// and height ride the same.
//
// With no rider only the shell tilts. The sideways balance of wheel.js stays as it is, though it stands for what a rider
// does: a real wheel with nobody on it would likely fall over sideways.
//
// RIDDEN (wheel.js) and SPRUNG (suspension.js) are not made here: the test rides on the 20 controller versions keep
// their own rider of 80 kg on a 30 kg wheel. Putting a rider from here in their place was tried and held back: see
// "Wheel and rider" in docs/simulator.md. These riders are for the page. This file takes nothing from wheel.js.

import { S16 } from './motor.js'

// The wheel's side of it. Only the radius is from KingSong's program (motor.js). The weight, 33 kg, is a review's figure
// for the S16 (73 lb), used here for the S16 Pro; KingSong's page gives none. How it is split is made up: wheelMass [kg]
// is what turns (motor, rim, tyre) and wheelInertia [kg m^2] its inertia; shell [kg] is the rest, which tilts and rides
// on the suspension without a rider; shellHeight [m]: its centre above the axle; shellInertia [kg m^2] about that centre;
// pedal [m]: the pedals' top above the axle; drag: a standing rider's of 80 kg and 1.75 m; rolling: a soft tyre's
// resistance; ground: the pedal touches the road at about 45 degrees; shellDrag: the drag of the wheel with nobody on
// it. All of those are made up
export const BODY = { radius: S16.radius, wheelMass: 8, wheelInertia: 0.2, drag: 0.4, rolling: 0.01, ground: Math.PI / 4,
                      shell: 25, shellHeight: 0.1, shellInertia: 0.6, shellDrag: 0.1, pedal: -0.05 }

const CENTRE = 0.56                                  // the centre of a standing rider's weight, as a part of the height above the soles
const SPREAD = 0.25                                  // the rider's weight sits as if this part of the height from that centre
const REFERENCE = { mass: 80, height: 1.75 }         // the rider whose drag is BODY's

// The riders the page offers, in the owner's order, the first by default: mass [kg], height [m], and the build that is drawn.
// The two averages are the same kind of figure: the mean weight and height of women and of men aged 20 to 29 in the United
// States, measured 2015 to 2018, in one report (CDC, Vital and Health Statistics 3(46): tables 3 and 9, 74.9 kg and
// 162.6 cm; tables 5 and 11, 85.5 kg and 175.8 cm). The country was our choice, kept by the owner.
// Custom starts as the first; what somebody enters in its place is in web/custom.js.
// The last: nobody on the wheel. A mass of 0 means no rider, here and in the page
export const RIDERS = [
  { name: 'Average female', build: 'female', mass: 74.9, height: 1.626 },
  { name: 'Average male', build: 'male', mass: 85.5, height: 1.758 },
  { name: 'Custom', custom: true, build: 'female', mass: 74.9, height: 1.626 },
  { name: 'No rider', mass: 0, height: 0 },
]

// How a rider on the page keeps their own balance forwards and backwards (`poise` in wheel.js). All of it is made up:
// quickness [1/s]: how fast the ankles answer pedals that tilt; reach [rad]: how far they bend, 12 degrees, so pedals that
// tilt back further take the rider's weight back with them; still [rad for each m/s]: upright at walking pace, how much they
// lean against the way the wheel rolls; creep [m/s]: at and above this speed they do not; straight [rad]: a lean asked for of half a degree or more is no longer upright;
// brake [rad]: how far back the rider leans at most when asked to stop (`stopping`), 5 degrees;
// heed [rad]: how far the pedals tilt back, above the speed `fast` [m/s] (15 km/h), before a forward lean that is only kept has given way altogether, 4 degrees
export const POISE = { quickness: 4, reach: Math.PI / 15, still: 0.08, creep: 1.4, straight: Math.PI / 360, brake: Math.PI / 36, heed: Math.PI / 45, fast: 15 / 3.6 }

// What a rider makes of the ride. Returns { wheel: the values Wheel takes, carried: the mass on the suspension [kg] }.
// With no rider (mass 0) it is the shell alone, with the shell's own drag
export function ridden(rider, body = BODY) {
  const up = body.pedal + CENTRE * rider.height                   // the rider's centre above the axle
  const mass = body.shell + rider.mass
  const height = (body.shell * body.shellHeight + rider.mass * up) / mass
  const inertia = body.shellInertia + body.shell * (body.shellHeight - height) ** 2
    + rider.mass * (SPREAD * rider.height) ** 2 + rider.mass * (up - height) ** 2
  const drag = rider.mass ? body.drag * Math.sqrt(rider.mass * rider.height / (REFERENCE.mass * REFERENCE.height)) : body.shellDrag
  const { radius, wheelMass, wheelInertia, rolling, ground } = body
  return { wheel: { radius, wheelMass, wheelInertia, bodyMass: mass, height, bodyInertia: inertia, drag, rolling, ground }, carried: mass }
}
