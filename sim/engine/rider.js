// Riders, and what a rider's weight and height make of the wheel's ride.
//
// The body that tilts in wheel.js is two things taken as one stiff piece: the wheel's own shell (batteries, frame, pedals)
// and the rider standing on the pedals. This file puts the two together for a rider of a given weight and height:
//
//   mass      = shell + rider
//   height    = (shell x its centre's height + rider x the rider's centre's height) / mass          (above the axle)
//   inertia   = each one's own inertia, plus each one's mass x (its distance from the shared centre)^2
//   drag      = the drag of the 80 kg rider of wheel.js, x sqrt(weight x height / (80 kg x 1.75 m))
//
// The rider's own figures are simple and made up: the centre of the weight 0.56 of the height above the soles, the weight
// spread as if a quarter of the height from that centre (inertia = mass x (height / 4)^2), and a front that grows with
// height and girth. The wheel's are made up too, and are the ones wheel.js already uses: 30 kg, of which 8 kg turn.
// Only the two riders' weights and heights come from somewhere: see RIDERS.
//
// RIDDEN (wheel.js) and SPRUNG (suspension.js) are not made here and do not change: every test ride on the 20 controller
// versions uses them. These riders are for the page.

import { RIDDEN } from './wheel.js'

// The wheel's side of it. shell [kg]: what tilts and rides on the suspension without a rider; shellHeight [m]: its centre
// above the axle; shellInertia [kg m^2] about that centre; pedal [m]: the pedals' top above the axle. All made up
export const BODY = { ...RIDDEN, shell: 22, shellHeight: 0.1, shellInertia: 0.6, pedal: -0.05 }

const CENTRE = 0.56                                  // the centre of a standing rider's weight, as a part of the height above the soles
const SPREAD = 0.25                                  // the rider's weight sits as if this part of the height from that centre
const REFERENCE = { mass: 80, height: 1.75 }         // the rider whose drag is RIDDEN's

// The riders the page offers: mass [kg], height [m].
// The first: the mean weight and height of men aged 20 to 29 in the United States, measured 2015 to 2018 (CDC, Vital and
// Health Statistics 3(46), tables 5 and 11: 85.5 kg, 175.8 cm). Which country's average is meant was our choice.
// The second: 6 ft 1 in = 73 in x 0.0254 = 1.854 m; 195 lb x 0.4536 = 88.5 kg
export const RIDERS = [
  { name: 'Average man, aged 25', mass: 85.5, height: 1.758 },
  { name: 'Man, 6 ft 1 in, 195 lb', mass: 88.5, height: 1.854 },
]

// What a rider makes of the ride. Returns { wheel: the values Wheel takes, carried: the mass on the suspension [kg] }
export function ridden(rider, body = BODY) {
  const up = body.pedal + CENTRE * rider.height                   // the rider's centre above the axle
  const mass = body.shell + rider.mass
  const height = (body.shell * body.shellHeight + rider.mass * up) / mass
  const inertia = body.shellInertia + body.shell * (body.shellHeight - height) ** 2
    + rider.mass * (SPREAD * rider.height) ** 2 + rider.mass * (up - height) ** 2
  const drag = body.drag * Math.sqrt(rider.mass * rider.height / (REFERENCE.mass * REFERENCE.height))
  const { radius, wheelMass, wheelInertia, rolling, ground } = body
  return { wheel: { radius, wheelMass, wheelInertia, bodyMass: mass, height, bodyInertia: inertia, drag, rolling, ground }, carried: mass }
}
