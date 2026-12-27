// What stands on the dirt road, as solid parts for the scene: its bumps and jumps, each in the very shape the wheel rides over
// (engine/track.js), and a sign beside each with its height in centimetres. The level dirt itself is painted with the ground (scene.js).

import { box } from './shapes.js'
import { SIGNS } from './screen.js'
import { SERIES, DIRT, shape, across } from '../engine/track.js'

const DOT = 0.05, SMALL = 0.022                      // the size of a dot of the figures on a sign, and of the "cm" under them [m]
const LETTERS = { c: '.## #.. #.. .##', m: '##.#. #.#.# #.#.# #.#.#' }
const EARTH = [0.3, 0.19, 0.105], CREST = [0.36, 0.23, 0.13], BOARD = { bump: [0.95, 0.72, 0.16], jump: [0.95, 0.38, 0.12] }, INK = [0.04, 0.04, 0.05]

// Several shapes as one, each moved to its place: list of [shape, x, y, z]
function together(list) {
  const positions = [], normals = [], indices = []
  for (const [s, x, y, z] of list) {
    const first = positions.length / 3
    for (let k = 0; k < s.positions.length; k += 3) positions.push(s.positions[k] + x, s.positions[k + 1] + y, s.positions[k + 2] + z)
    normals.push(...s.normals); for (const i of s.indices) indices.push(first + i)
  }
  return { positions: new Float32Array(positions), normals: new Float32Array(normals), indices: new Uint16Array(indices) }
}

// An obstacle as a skin over the ground, from x = 0 at its start, about z = 0 in the middle of the track
export function mound(o) {
  const rows = [], cols = [], p = [], n = [], i = [], lip = o.long - o.size, tiny = 1e-4
  for (let k = 0; k <= 40; k++) rows.push(o.kind === 'jump' ? k <= 32 ? lip * k / 32 : lip + o.size * (k - 32) / 8 : o.long * k / 40)
  for (let k = 0; k <= 6; k++) cols.push(-DIRT.half + DIRT.shoulder * k / 6)
  cols.push(...cols.map(z => -z).reverse())
  const high = (x, z) => shape(o, x) * across(z + DIRT.middle)[0]
  for (const x of rows) for (const z of cols) {
    // the slopes just before each place, so that a jump's ramp is lit as one up to its lip
    const ahead = (high(x, z) - high(x - tiny, z)) / tiny, side = (high(x, z + tiny) - high(x, z - tiny)) / (2 * tiny), size = Math.hypot(ahead, 1, side)
    p.push(x, high(x, z) + 0.004, z); n.push(-ahead / size, 1 / size, -side / size)
  }
  for (let r = 0; r < rows.length - 1; r++) for (let c = 0; c < cols.length - 1; c++) { const a = r * cols.length + c, b = a + cols.length; i.push(a, a + 1, b, b, a + 1, b + 1) }
  return { positions: new Float32Array(p), normals: new Float32Array(n), indices: new Uint16Array(i) }
}

// Dots of a sign's figures and letters as thin tiles on its face, which looks back along the road: rows of '#' and '.', their left end, top, and dot size
function dotted(text, left, top, size) {
  return text.split(' ').flatMap((line, row) => [...line].flatMap((dot, k) => dot === '#' ? [[box(0.01, size, size), -0.025, top - (row + 0.5) * size, left + (k + 0.5) * size]] : []))
}

// The parts of a sign: a post with a board, yellow at a bump and orange at a jump, and the figures on it
export function sign({ kind, size }) {
  const figures = [...String(Math.round(size * 100))], wide = figures.length * 5 * DOT - DOT
  const ink = [...figures.flatMap((f, k) => dotted(SIGNS[f], -wide / 2 + k * 5 * DOT, 1.45, DOT)), ...dotted(LETTERS.c, -4.5 * SMALL, 1.075, SMALL), ...dotted(LETTERS.m, -0.5 * SMALL, 1.075, SMALL)]
  return [
    { shape: together([[box(0.05, 1, 0.05), 0.03, 0.5, 0], [box(0.03, 0.56, 0.62), 0, 1.23, 0]]), colour: BOARD[kind], glow: 0.35 },
    { shape: together(ink), colour: INK, glow: 0 },
  ]
}

// Everything that stands on one series: { shape, colour, glow, at: from the start of the series [m], side: z on the ground [m] }
export const standing = () => SERIES.flatMap(o => [
  { shape: mound(o), colour: o.kind === 'jump' ? CREST : EARTH, glow: 0, at: o.at, side: DIRT.middle },
  ...sign(o).map(part => ({ ...part, at: o.at - 0.3, side: DIRT.middle + DIRT.half + 0.5 }))])
