// The wheel as solid parts: our own drawing of an electric unicycle of the S16 Pro's size, made of simple shapes.
// Axes and groups: see model.js.

import { box, cylinder, ring, limb } from './shapes.js'
import { translate, turnZ } from './matrix.js'
import { part, RADIUS, PEDAL, FOOT, DISPLAY } from './model.js'

// The wheel's parts. The view changes the colours of the strips and lights as it draws
export function wheelParts() {
  return [
    part('tyre', 'wheel', ring(RADIUS - 0.042, 0.042), 'tyre'),
    part('rim', 'wheel', cylinder(0.155, 0.075), 'rim'),
    ...[0, 1, 2, 3, 4].map(k => part(`spoke ${k + 1}`, 'wheel', box(0.3, 0.035, 0.085), 'trim', turnZ(k * Math.PI / 5))),
    part('body', 'shell', box(0.4, 0.3, 0.19), 'shell', translate(0, 0.17, 0)),
    part('top', 'shell', box(0.3, 0.06, 0.15), 'shell', translate(0, 0.35, 0)),
    part('handle', 'shell', box(0.2, 0.025, 0.05), 'trim', translate(0, 0.4, 0)),
    part('left side', 'shell', box(0.34, 0.26, 0.02), 'shell', translate(0, 0.02, -0.105)),
    part('right side', 'shell', box(0.34, 0.26, 0.02), 'shell', translate(0, 0.02, 0.105)),
    part('headlight', 'shell', box(0.02, 0.05, 0.12), 'light', translate(0.205, 0.22, 0), 1),
    part('tail light', 'shell', box(0.02, 0.04, 0.12), 'tail', translate(-0.205, 0.22, 0), 1),
    part('left strip', 'shell', box(0.36, 0.014, 0.01), 'strip', translate(0, 0.27, -0.101), 1),
    part('right strip', 'shell', box(0.36, 0.014, 0.01), 'strip', translate(0, 0.27, 0.101), 1),
    part('display', 'shell', box(0.064, 0.004, 0.064), 'screen', translate(DISPLAY[0], DISPLAY[1], 0)),
    part('left slider', 'fork', limb(0.014, 0.3), 'rim', translate(0, 0, -0.127)),
    part('right slider', 'fork', limb(0.014, 0.3), 'rim', translate(0, 0, 0.127)),
    part('left pedal', 'shell', box(0.25, 0.02, 0.13), 'pedal', translate(0, PEDAL, -FOOT)),
    part('right pedal', 'shell', box(0.25, 0.02, 0.13), 'pedal', translate(0, PEDAL, FOOT)),
  ]
}
