// The renderer without a browser: it draws to a stand-in for WebGL that notes what each drawing call would draw.
// Checks that every shape is drawn with its own numbers, and that the numbers are not handed over again for nothing.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Scene } from '../scene.js'
import { text } from '../screen.js'
import { wheelParts } from '../wheel.js'
import { riderParts } from '../rider.js'
import { mound, sign, standing } from '../dirtroad.js'
import { SERIES, DIRT, profile } from '../../engine/track.js'
import { PATCHES, CELLS } from '../../engine/desert.js'

// A WebGL that does nothing but count its calls, and list for each drawElements the buffers and the colour in use
function standIn() {
  const counts = {}, draws = [], bound = {}, pointers = {}, uniforms = {}
  let made = 0
  const does = {
    getShaderParameter: () => true, getProgramParameter: () => true, getExtension: () => ({}), createShader: () => ({}), createProgram: () => ({}),
    createBuffer: () => ++made, getUniformLocation: (program, name) => name,
    bindBuffer: (target, buffer) => { bound[target] = buffer },
    vertexAttribPointer: input => { pointers[input] = bound.ARRAY_BUFFER },
    uniform3fv: (name, value) => { uniforms[name] = [...value] }, uniform1f: (name, value) => { uniforms[name] = value },
    uniformMatrix4fv: (name, transpose, value) => { uniforms[name] = [...value] },
    drawElements: (mode, count) => draws.push({ count, indices: bound.ELEMENT_ARRAY_BUFFER, positions: pointers[0], normals: pointers[1], colour: uniforms.colour, glow: uniforms.glow, model: uniforms.model }),
  }
  const gl = new Proxy({}, { get: (_, name) => /^[A-Z_0-9]+$/.test(name) ? name : (...all) => { counts[name] = (counts[name] ?? 0) + 1; return does[name]?.(...all) } })
  return { gl, counts, draws, clear() { for (const name in counts) delete counts[name]; draws.length = 0 } }
}

// A scene on the stand-in, with a canvas of a size, showing the wheel and the rider
function scene() {
  globalThis.devicePixelRatio = 2
  const glass = standIn()
  const view = new Scene({ getContext: () => glass.gl, clientWidth: 800, clientHeight: 600 })
  view.show([...wheelParts(), ...riderParts()])                                    // a scene is empty until it is given its parts
  return { glass, view }
}
const STATE = { x: 3, z: 0.2, heading: 0.1, roll: 0.02, pitch: 0.03, lean: 0.05, spin: 1, ground: 0, rise: 0.04 }

test('the soft patches are painted from the engine\'s own table', () => {
  const glass = standIn(), sent = []; const gl = new Proxy(glass.gl, { get: (on, name) => name === 'texImage2D' ? (...all) => sent.push(all) : on[name] })
  globalThis.devicePixelRatio = 2; new Scene({ getContext: () => gl, clientWidth: 800, clientHeight: 600 })
  assert.equal(sent.length, 1); assert.equal(sent[0].at(-1), PATCHES); assert.equal(sent[0][3], CELLS); assert.equal(PATCHES.length, 4 * CELLS * CELLS); assert.equal(CELLS & CELLS - 1, 0)       // WebGL repeats a picture only if its size is a power of two
})

test('every shape is drawn with its own corners, directions and triangles, in its own colour, two pictures running', () => {
  const { glass, view } = scene()
  view.shown = text('25'); view.bumps = true; view.lights = { left: [1, 0.6, 0], right: [0, 0, 0] }
  const items = [...view.parts, view.post, view.dot, view.bump, view.lamp, ...view.standing], by = new Map(items.map(item => [item.indices, item]))
  view.draw(STATE); const land = new Map(view.lying.map(({ item }) => [item.indices, item])); assert.equal(land.size, 5)      // the sand, the hills, grass, stones and bushes, in a program of their own
  for (let picture = 0; picture < 2; picture++) {
    glass.clear(); view.draw({ ...STATE, x: 3 + picture })
    assert.ok(glass.draws.length > view.parts.length + 80)
    for (const draw of glass.draws) {
      const item = by.get(draw.indices) ?? land.get(draw.indices)
      assert.ok(item, 'triangles of a known shape')
      assert.equal(draw.positions, item.positions); assert.equal(draw.normals, item.normals); assert.equal(draw.count, item.count)
      if (by.has(draw.indices) && !item.name?.endsWith('strip')) assert.deepEqual(draw.colour, item.colour)
    }
    const strip = name => glass.draws.find(draw => by.get(draw.indices)?.name === name)
    assert.deepEqual(strip('left strip').colour, [1, 0.6, 0]); assert.equal(strip('left strip').glow, 1)
    assert.equal(strip('right strip').glow, 0)
    assert.equal(glass.draws.filter(draw => by.get(draw.indices) === view.dot).length, [...text('25')].reduce((n, row) => n + row.toString(2).replace(/0/g, '').length, 0))
    assert.ok(glass.draws.filter(draw => by.get(draw.indices) === view.dot).every(draw => draw.glow === 1))
    assert.equal(new Set(glass.draws.map(draw => draw.indices + draw.model.join())).size, glass.draws.length)       // each in its own place
  }
})

test('a shape drawn many times running hands its numbers over once: the posts, the lamps and the display\'s dots', () => {
  const { glass, view } = scene()
  view.shown = text('888')
  view.draw(STATE); glass.clear(); view.draw(STATE)                                // the land's shapes are made in the first picture
  // what stands on the dirt road within 60 m behind and 140 m ahead: the first series starts at 50 m, the one before it 280 m earlier
  const near = [50, -230].flatMap(from => view.standing.filter(part => from + part.at > STATE.x - 60 && from + part.at < STATE.x + 140)).length
  const shapes = view.parts.length + 3 + near + 5                                  // the parts, and a post, a lamp and a dot, and the land's five
  assert.ok(glass.draws.length > shapes + 100, `${glass.draws.length} drawn`)
  assert.equal(glass.counts.vertexAttribPointer, 1 + 2 * shapes)                   // 1: the sheet for the sky and the ground
  assert.equal(glass.counts.bindBuffer, 1 + 3 * shapes)
  assert.ok(glass.counts.uniform3fv < 20 + shapes + 10, `${glass.counts.uniform3fv} colours and lights sent`)
})

test('a scene draws the parts it was last given: the wheel alone has no rider, and the old parts\' numbers are let go', () => {
  const { glass, view } = scene(), both = view.parts.length, old = new Set(view.parts.map(part => part.indices))
  glass.clear(); view.show(wheelParts())
  assert.equal(view.parts.length, wheelParts().length); assert.ok(view.parts.length < both)
  assert.equal(glass.counts.deleteBuffer, 3 * both)
  view.draw(STATE)
  assert.ok(view.parts.every(part => part.group !== 'rider') && glass.draws.every(draw => !old.has(draw.indices)))
  // the four headlights follow the headlight's brightness, each a part whose name ends in "headlight"
  view.headlight = 1; glass.clear(); view.draw(STATE)
  const lamps = view.parts.filter(part => part.name.endsWith('headlight')), lit = glass.draws.filter(draw => lamps.some(lamp => lamp.indices === draw.indices))
  assert.equal(lamps.length, 4); assert.deepEqual(lit.map(draw => draw.glow), [1, 1, 1, 1])
})

test('the land round the wheel is made anew in the next square, one shape in a picture, and the old numbers are let go; far to the left there is no sand', () => {
  const { glass, view } = scene(), made = () => view.lying.map(part => part.item?.indices)
  view.draw(STATE); const first = made(); view.draw({ ...STATE, x: 3.5 }); assert.deepEqual(made(), first)
  for (let k = 1; k <= 5; k++) { glass.clear(); view.draw({ ...STATE, x: 11 }); assert.equal(made().filter((item, i) => item !== first[i]).length, k); assert.equal(glass.counts.deleteBuffer, 3) }
  glass.clear(); view.draw({ ...STATE, x: 11 }); assert.equal(glass.counts.deleteBuffer ?? 0, 0)
  for (let k = 0; k < 5; k++) view.draw({ ...STATE, z: -400 })
  assert.deepEqual(made().map(Boolean), [false, true, true, false, false])
})

// A triangle's way out by its winding, dotted with the direction its corners give
const facing = (s, k) => {
  const at = c => [0, 1, 2].map(d => s.positions[s.indices[k + c] * 3 + d]), [a, b, c] = [at(0), at(1), at(2)], u = b.map((v, d) => v - a[d]), w = c.map((v, d) => v - a[d])
  const out = [u[1] * w[2] - u[2] * w[1], u[2] * w[0] - u[0] * w[2], u[0] * w[1] - u[1] * w[0]]
  return out.reduce((sum, v, d) => sum + v * s.normals[s.indices[k] * 3 + d], 0)
}

test('the dirt road: each bump and jump is drawn in the shape that is ridden, face up, with a sign of its height before it', () => {
  for (const o of SERIES) {
    const s = mound(o); let top = 0
    for (let k = 0; k < s.positions.length; k += 3) {
      const [x, y, z] = s.positions.slice(k, k + 3); top = Math.max(top, y)
      if (Math.abs(z) <= DIRT.half - DIRT.shoulder && x > 0.01 && x < o.long - 0.01) assert.ok(Math.abs(y - 0.004 - profile(50 + o.at + x)) < 1e-5)
      if (Math.abs(z) > DIRT.half - 1e-6) assert.ok(y < 0.005)
    }
    assert.ok(Math.abs(top - o.size) < 0.006, `${top}`)
    for (let k = 0; k < s.indices.length; k += 3) assert.ok(facing(s, k) >= -1e-9)
  }
  // the figures are tiles of 24 corners each, and in front of the board, on the side the rider comes from
  const [board, ink] = sign({ kind: 'jump', size: 0.26 })
  assert.equal(board.shape.indices.length, 2 * 36); assert.ok(ink.shape.positions.length / 72 > 30 && ink.shape.positions.length / 72 < 60)
  for (let k = 0; k < ink.shape.positions.length; k += 3) assert.ok(ink.shape.positions[k] < -0.015)
  const parts = standing(); assert.equal(parts.length, 3 * SERIES.length)
  assert.ok(parts.every(p => p.side === DIRT.middle || p.side > DIRT.middle + DIRT.half))
})
