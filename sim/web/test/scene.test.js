// The renderer without a browser: it draws to a stand-in for WebGL that notes what each drawing call would draw.
// Checks that every shape is drawn with its own numbers, and that the numbers are not handed over again for nothing.
// Run: node --test sim/web/test/
import test from 'node:test'
import assert from 'node:assert/strict'
import { Scene } from '../scene.js'
import { text } from '../screen.js'
import { wheelParts } from '../wheel.js'
import { riderParts } from '../rider.js'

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

test('every shape is drawn with its own corners, directions and triangles, in its own colour, two pictures running', () => {
  const { glass, view } = scene()
  view.shown = text('25'); view.bumps = true; view.lights = { left: [1, 0.6, 0], right: [0, 0, 0] }
  const items = [...view.parts, view.post, view.dot, view.bump, view.lamp], by = new Map(items.map(item => [item.indices, item]))
  for (let picture = 0; picture < 2; picture++) {
    glass.clear(); view.draw({ ...STATE, x: 3 + picture })
    assert.ok(glass.draws.length > view.parts.length + 80)
    for (const draw of glass.draws) {
      const item = by.get(draw.indices)
      assert.ok(item, 'triangles of a known shape')
      assert.equal(draw.positions, item.positions); assert.equal(draw.normals, item.normals); assert.equal(draw.count, item.count)
      if (!item.name?.endsWith('strip')) assert.deepEqual(draw.colour, item.colour)
    }
    const strip = name => glass.draws.find(draw => by.get(draw.indices).name === name)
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
  glass.clear(); view.draw(STATE)
  const shapes = view.parts.length + 3                                             // the parts, and a post, a lamp and a dot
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
