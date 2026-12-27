// Draws the ride with WebGL: a sky for the time of day, a road that runs on for ever, the wheel and its rider with its
// lights and display, a soft shadow.
// Our own small renderer, no library. Axes: x forward, y up, z to the rider's right.

import { pose, shadow, RADIUS, DISPLAY } from './model.js'
import { sky } from './sky.js'
import { box } from './shapes.js'
import { standing } from './dirtroad.js'
import { FIRST, PERIOD, PAVED, DIRT } from '../engine/track.js'
import { EDGE, FIRM, CELL, CELLS, WIDEST, RIM, PATCHES, desert } from '../engine/desert.js'
import { START, MOGULS, FIELDS, hills as hilly } from '../engine/hills.js'
import { sand, hills, grass, stones, bushes, middle } from './land.js'
import { multiply, translate, perspective, lookAt } from './matrix.js'

const SOLID_VERTEX = `
attribute vec3 position; attribute vec3 normal;
uniform mat4 model, camera;
varying vec3 vNormal, vPlace;
void main() { vec4 world = model * vec4(position, 1.0); vPlace = world.xyz; vNormal = mat3(model) * normal; gl_Position = camera * world; }`

const SOLID_FRAGMENT = `
precision mediump float;
uniform vec3 colour, eye, sun, sunLight, low, high, haze; uniform float glow;
varying vec3 vNormal, vPlace;
void main() {
  vec3 n = normalize(vNormal);
  float facing = max(dot(n, sun), 0.0), up = n.y * 0.5 + 0.5;
  vec3 light = mix(low, high, up) + sunLight * facing;
  vec3 seen = normalize(eye - vPlace);
  float rim = pow(1.0 - max(dot(n, seen), 0.0), 3.0) * 0.35;
  vec3 lit = colour * light + high * rim * 0.6;
  lit = mix(lit, colour * 1.6, glow);
  float far = clamp(distance(eye, vPlace) / 140.0, 0.0, 1.0);
  gl_FragColor = vec4(mix(lit, haze, far * far), 1.0);
}`

// The land: its colours at a place, and the light on it (time of day, the wheel's shadow, the headlight's pool, haze). Both the painted sheet below and
// the sand's own hills use these, so that the two look alike and meet without a line
const LAND = `
precision highp float;
uniform vec3 eye, haze; uniform vec4 shadow, beam; uniform vec2 other; uniform float ground, lamp; uniform sampler2D patches;
float hash(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }
// soft spots: the same between the corners of a square metre as at them
float spots(vec2 p) { vec2 i = floor(p), f = p - i; f = f * f * (3.0 - 2.0 * f); return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), f.x), mix(hash(i + vec2(0.0, 1.0)), hash(i + 1.0), f.x), f.y); }
// how soft the sand is, 0 to 1: the patch in the square p is in, from the engine's own table (engine/desert.js, bog)
float bog(vec2 p) {
  vec2 at = (p - vec2(0.0, ${FIRM.toFixed(1)})) / ${CELL.toFixed(1)}; if (at.y < 0.0) return 0.0;
  vec4 one = texture2D(patches, (floor(at) + 0.5) / ${CELLS.toFixed(1)});
  float t = clamp((one.b * ${WIDEST.toFixed(1)} - distance(fract(at) * ${CELL.toFixed(1)}, one.rg * ${CELL.toFixed(1)})) / ${RIM.toFixed(1)}, 0.0, 1.0);
  return one.a * t * t * (3.0 - 2.0 * t);
}
// p: metres ahead and to the right, off the paved road; fine: how much of that one dot of the picture covers
vec3 land(vec2 p, float fine) {
  float near = smoothstep(0.35, 0.03, fine);
  // grass: patches of lighter and darker green, and blades up close
  vec3 c = mix(vec3(0.045, 0.095, 0.03), vec3(0.085, 0.15, 0.045), 0.6 * spots(p * 0.23) + 0.4 * spots(p * 1.3));
  c *= 1.0 + near * 0.7 * (hash(floor(p * vec2(22.0, 60.0))) - 0.5);
  // moguls: dry, paler grass on their crests and darker in the hollows between, so that they can be seen from afar (engine/hills.js, field)
  if (p.y < ${START.toFixed(1)}) {
    float much = smoothstep(0.0, 1.0, 0.5 + 1.5 * (${FIELDS.map(w => `sin(dot(p, vec2(${w.x.toFixed(6)}, ${w.z.toFixed(6)})) + ${w.at.toFixed(3)})`).join(' + ')}));
    float bump = much * cos(p.x * ${(2 * Math.PI / MOGULS.along).toFixed(6)}) * cos(p.y * ${(2 * Math.PI / MOGULS.across).toFixed(6)}) * smoothstep(2.0, 0.3, fine) * smoothstep(${START.toFixed(1)}, ${(START - 15).toFixed(1)}, p.y);
    c = mix(c, vec3(0.17, 0.19, 0.06), 0.6 * smoothstep(0.15, 0.9, bump)) * (1.0 - 0.45 * smoothstep(0.15, 0.9, -bump));
  }
  // the dirt road: brown and blotchy, with a worn line in the middle and an edge that wanders into the grass
  float out3 = abs(p.y - ${DIRT.middle.toFixed(1)}), wander = 0.35 * (spots(p * vec2(1.7, 0.6)) - 0.4) + 0.12 * (spots(p * 7.0) - 0.5);
  vec3 earth = mix(vec3(0.17, 0.105, 0.06), vec3(0.24, 0.155, 0.09), 0.6 * spots(p * vec2(0.9, 2.2)) + 0.4 * hash(floor(p * 16.0)));
  earth *= 1.0 - 0.22 * smoothstep(0.55, 0.1, out3);
  c = mix(earth, c, smoothstep(-0.08, 0.08 + fine, out3 - ${DIRT.half.toFixed(1)} - wander));
  // the desert: sand with fine ripples across the wind. The ripples are paint only
  if (p.y > ${(EDGE - 0.6).toFixed(1)}) {
    vec3 dune = mix(vec3(0.25, 0.185, 0.11), vec3(0.31, 0.24, 0.15), 0.7 * spots(p * 0.35) + 0.3 * spots(p * 2.1));
    dune *= 1.0 + near * (0.10 * sin(p.x * 30.0 + 7.0 * spots(p * 0.8) + p.y * 9.0) + 0.12 * (hash(floor(p * 30.0)) - 0.5));
    // a patch of soft sand: paler and smooth, more so the deeper it is
    float soft = bog(p); dune = mix(dune, vec3(0.36, 0.3, 0.205), min(1.0, soft * 1.2));
    c = mix(c, dune, smoothstep(-0.08, 0.08 + fine, p.y - ${EDGE.toFixed(1)} - wander));
  }
  return c;
}
vec3 lit(vec3 c, vec3 p) {
  vec2 from = (p.xz - shadow.xy) / shadow.zw;
  c *= ground * (1.0 - 0.55 * smoothstep(1.0, 0.2, min(length(from), length((p.xz - other) / vec2(0.85, 0.85)))));
  // the headlight's pool of light on the ground ahead of the wheel
  vec2 out2 = p.xz - beam.xy; float along = dot(out2, beam.zw), across = abs(dot(out2, vec2(-beam.w, beam.z)));
  float pool = lamp * smoothstep(0.2, 1.2, along) * smoothstep(0.3 + 0.4 * along, 0.0, across) * exp(-along / 6.0);
  c += (c / ground * 7.0 + vec3(0.05, 0.047, 0.04)) * pool;
  float far = clamp(distance(eye, p) / 140.0, 0.0, 1.0);
  return mix(c, haze, far * far);
}`

// The sand's hills, and what lies or grows on the land (land.js): the land's own colour, or that of `tint`, brighter on the side towards the sun
const LAND_VERTEX = `
attribute vec3 position; attribute vec3 normal; uniform mat4 camera; varying vec3 vNormal, vPlace;
void main() { vPlace = position; vNormal = normal; gl_Position = camera * vec4(position, 1.0); }`
const LAND_FRAGMENT = `
uniform vec3 sun; uniform vec4 tint; varying vec3 vNormal, vPlace;
void main() {
  vec3 c = tint.a > 0.5 ? tint.rgb : land(vPlace.xz, fwidth(vPlace.x) + fwidth(vPlace.z));
  gl_FragColor = vec4(lit(c * clamp(1.0 + 2.0 * dot(normalize(vNormal).xz, sun.xz), 0.4, 1.7), vPlace), 1.0);
}`

// The sky and the ground are painted on one sheet that fills the screen: for each dot, the direction it looks in decides
// whether it sees sky or road, and where on the road
const WORLD_VERTEX = `
attribute vec2 corner; varying vec2 vCorner;
void main() { vCorner = corner; gl_Position = vec4(corner, 0.9999, 1.0); }`

const WORLD_FRAGMENT = `
uniform vec3 right, up, ahead, sun, sunLight, mid, zenith; uniform vec2 lens;
uniform float time, stars;
varying vec2 vCorner;
vec3 sky(vec3 d) {
  float h = clamp(d.y, 0.0, 1.0);
  vec3 c = mix(haze, mid, smoothstep(0.0, 0.22, h));
  c = mix(c, zenith, smoothstep(0.15, 0.75, h));
  float s = max(dot(d, sun), 0.0);
  c += sunLight * step(-0.05, sun.y) * (pow(s, 24.0) * 0.5 + pow(s, 600.0) * 2.0);
  vec2 cell = floor(d.xz / max(d.y, 0.05) * 60.0);
  float star = stars * step(0.9975, hash(cell)) * smoothstep(0.25, 0.7, h) * (0.6 + 0.4 * sin(time * 2.0 + hash(cell + 7.0) * 6.28));
  return c + star;
}
void main() {
  vec3 d = normalize(ahead + right * vCorner.x * lens.x + up * vCorner.y * lens.y);
  if (d.y >= -0.0005) { gl_FragColor = vec4(sky(d), 1.0); return; }
  float t = -eye.y / d.y; vec3 p = eye + d * t;
  // the road: 6 m wide along x, with a dashed middle line and edge lines; rough ground beside it
  float side = abs(p.z);
  vec3 c = mix(vec3(0.085, 0.085, 0.12), vec3(0.11, 0.105, 0.14), hash(floor(p.xz * 9.0)));
  float width = fwidth(p.z) + 0.004;
  float edge = smoothstep(width, 0.0, abs(side - 2.9) - 0.06);
  float dash = smoothstep(width, 0.0, side - 0.06) * step(0.5, fract(p.x / 6.0));
  c = mix(c, vec3(0.93, 0.86, 0.74), max(edge, dash) * 0.85);
  // (where the sand's hills are drawn over this sheet, which is for more than 100 m, its colour is not worked out here as well)
  float fine = fwidth(p.x) + fwidth(p.z);
  if (p.z > ${(EDGE + 0.4).toFixed(1)} && t < 100.0) c = vec3(0.28, 0.21, 0.13);
  else if (p.z < ${(START - 0.4).toFixed(1)} && t < 100.0) c = vec3(0.065, 0.12, 0.04);
  else if (side > ${PAVED.toFixed(1)}) c = land(p.xz, fine);          // to the left grass, for ever; to the right grass, the dirt road, and the desert
  // metre marks along the edge
  c = mix(c, vec3(0.98, 0.45, 0.2), smoothstep(width, 0.0, abs(fract(p.x / 10.0 + 0.5) - 0.5) * 10.0 - 0.05) * step(3.2, side) * step(side, 3.6));
  gl_FragColor = vec4(lit(c, p), 1.0);
}`

const DERIVATIVES = '#extension GL_OES_standard_derivatives : enable\n'

// Compile the two halves of a drawing program and look up its inputs
function program(gl, vertex, fragment, names, inputs) {
  const make = (kind, text) => { const s = gl.createShader(kind); gl.shaderSource(s, text); gl.compileShader(s); if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s)); return s }
  const p = gl.createProgram(); gl.attachShader(p, make(gl.VERTEX_SHADER, vertex)); gl.attachShader(p, make(gl.FRAGMENT_SHADER, fragment))
  inputs.forEach((name, k) => gl.bindAttribLocation(p, k, name)); gl.linkProgram(p)
  if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(p))
  return { p, at: Object.fromEntries(names.map(n => [n, gl.getUniformLocation(p, n)])) }
}

// The land's shapes, and the colour of each: red, green, blue and 1, or 0 for the land's own colour
const LAND_PARTS = [{ make: sand, tint: [0, 0, 0, 0] }, { make: hills, tint: [0, 0, 0, 0] }, { make: grass, tint: [0.085, 0.16, 0.045, 1] }, { make: stones, tint: [0.2, 0.165, 0.135, 1] }, { make: bushes, tint: [0.13, 0.12, 0.06, 1] }]

export class Scene {
  around = 0.45                  // the camera's place: angle around the wheel [rad], 0 = straight behind
  above = 0.22                   // angle above the ground [rad]
  distance = 4.6                 // metres from the wheel
  aim = 0.95                     // the height the camera looks at [m]
  time = 0
  hour = 17.6                    // the time of day, 0 to 24 (sky.js)
  headlight = 0                  // the headlight's brightness, 0 to 1
  lights = null                  // the light strips' colours: { left, right } (screen.js), or null for dark
  shown = null                   // the display's dots: 16 rows of 16 bits (screen.js), or null for dark
  braking = false                // the tail light is brighter
  bumps = false                  // draw the bumps of the bumpy road

  constructor(canvas) {
    const gl = this.gl = canvas.getContext('webgl', { antialias: true })
    if (!gl) throw new Error('This browser has no WebGL')
    gl.getExtension('OES_standard_derivatives')
    this.canvas = canvas
    this.solid = program(gl, SOLID_VERTEX, SOLID_FRAGMENT, ['model', 'camera', 'colour', 'eye', 'glow', 'sun', 'sunLight', 'low', 'high', 'haze'], ['position', 'normal'])
    this.world = program(gl, WORLD_VERTEX, DERIVATIVES + LAND + WORLD_FRAGMENT, ['eye', 'right', 'up', 'ahead', 'lens', 'shadow', 'time', 'sun', 'sunLight', 'haze', 'mid', 'zenith', 'stars', 'ground', 'lamp', 'beam'], ['corner'])
    this.land = program(gl, LAND_VERTEX, DERIVATIVES + LAND + LAND_FRAGMENT, ['camera', 'eye', 'sun', 'haze', 'shadow', 'beam', 'other', 'ground', 'lamp', 'tint'], ['position', 'normal'])
    this.sheet = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, this.sheet); gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 1, -1, -1, 1, 1, 1]), gl.STATIC_DRAW)
    // the desert's soft patches, as they are in the engine: one dot of four numbers for each square, the same again for ever. The only picture the drawing uses, so it stays in its place
    gl.bindTexture(gl.TEXTURE_2D, gl.createTexture()); gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, CELLS, CELLS, 0, gl.RGBA, gl.UNSIGNED_BYTE, PATCHES)
    for (const name of ['TEXTURE_MIN_FILTER', 'TEXTURE_MAG_FILTER']) gl.texParameteri(gl.TEXTURE_2D, gl[name], gl.NEAREST)
    this.parts = []
    this.post = { colour: [0.98, 0.45, 0.2], ...this.#load(box(0.06, 0.9, 0.06)) }
    this.dot = { colour: [1, 1, 1], ...this.#load(box(DISPLAY[2] * 0.8, 0.002, DISPLAY[2] * 0.8)) }
    this.bump = { colour: [0.98, 0.45, 0.2], ...this.#load(box(0.5, 0.05, 6.2)) }
    this.standing = standing().map(part => ({ ...part, ...this.#load(part.shape) }))      // the dirt road's bumps, jumps and signs
    this.lamp = { colour: [1, 0.9, 0.7], ...this.#load(box(0.1, 0.1, 0.1)) }
  }

  // Draw these parts (wheel.js, rider.js) from now on, in place of the ones shown before
  show(list) {
    for (const old of this.parts) for (const name of ['positions', 'normals', 'indices']) this.gl.deleteBuffer(old[name])
    this.parts = list.map(part => ({ ...part, ...this.#load(part.shape) }))
  }

  lying = LAND_PARTS.map(part => ({ ...part, at: null, item: null }))       // the land's shapes round the wheel (land.js), each with the middle it was made for

  // Bring the land's shapes up to where the wheel is: all at once in the first picture, later one in each, as making one takes some milliseconds
  #lay(x, z) {
    const [mx, mz] = middle(x, z), first = !this.lying.some(part => part.at)
    for (const part of this.lying) {
      if (part.at?.[0] === mx && part.at[1] === mz) continue
      const { gl } = this, shape = part.make(mx, mz)
      if (part.item) for (const name of ['positions', 'normals', 'indices']) gl.deleteBuffer(part.item[name])
      part.at = [mx, mz]; part.item = shape?.indices.length ? this.#load(shape) : null
      if (!first) return
    }
  }

  // Draw them: the sand's hills over the painted sheet, then what is strewn about
  #ground({ x, z, heading }, [shade, other], camera, eye, light) {
    const gl = this.gl, { at } = this.land
    this.#lay(x, z)
    if (!this.lying.some(part => part.item)) return
    gl.useProgram(this.land.p); gl.uniformMatrix4fv(at.camera, false, camera)
    gl.uniform3fv(at.eye, eye); gl.uniform3fv(at.sun, light.sun); gl.uniform3fv(at.haze, light.haze); gl.uniform1f(at.ground, light.ground); gl.uniform1f(at.lamp, this.headlight)
    gl.uniform4f(at.beam, x, z, Math.cos(heading), Math.sin(heading)); gl.uniform4f(at.shadow, ...shade, 0.75, 0.45); gl.uniform2f(at.other, ...other)
    for (const { item, tint } of this.lying) {
      if (!item) continue
      gl.uniform4f(at.tint, ...tint)
      gl.bindBuffer(gl.ARRAY_BUFFER, item.positions); gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 0, 0)
      gl.bindBuffer(gl.ARRAY_BUFFER, item.normals); gl.vertexAttribPointer(1, 3, gl.FLOAT, false, 0, 0)
      gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, item.indices); gl.drawElements(gl.TRIANGLES, item.count, gl.UNSIGNED_SHORT, 0)
    }
  }

  // Put a shape's numbers on the graphics card
  #load(shape) {
    const gl = this.gl, make = (target, data) => { const b = gl.createBuffer(); gl.bindBuffer(target, b); gl.bufferData(target, data, gl.STATIC_DRAW); return b }
    return { positions: make(gl.ARRAY_BUFFER, shape.positions), normals: make(gl.ARRAY_BUFFER, shape.normals), indices: make(gl.ELEMENT_ARRAY_BUFFER, shape.indices), count: shape.indices.length }
  }

  #last = {}                     // the shape, colour and glow of the last thing drawn: not sent again while they stay the same

  // Draw one loaded shape where the matrix puts it; glow 1 shines by itself, whatever the light
  #draw(item, model, glow = item.glow ?? 0, colour = item.colour) {
    const gl = this.gl, { at } = this.solid, last = this.#last
    gl.uniformMatrix4fv(at.model, false, model)
    if (last.colour !== colour) { gl.uniform3fv(at.colour, colour); last.colour = colour }
    if (last.glow !== glow) { gl.uniform1f(at.glow, glow); last.glow = glow }
    if (last.item !== item) {
      gl.bindBuffer(gl.ARRAY_BUFFER, item.positions); gl.vertexAttribPointer(0, 3, gl.FLOAT, false, 0, 0)
      gl.bindBuffer(gl.ARRAY_BUFFER, item.normals); gl.vertexAttribPointer(1, 3, gl.FLOAT, false, 0, 0)
      gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, item.indices); last.item = item
    }
    gl.drawElements(gl.TRIANGLES, item.count, gl.UNSIGNED_SHORT, 0)
  }

  // Draw one picture of the ride in this state (see model.js for the state). In a crash the page also gives (fallen.js) `groups`: where the parts
  // are; `view`: what the camera looks at; and `shades`: where the shadows of the wheel and the rider are
  draw(state) {
    const gl = this.gl, canvas = this.canvas
    const wide = Math.round(canvas.clientWidth * devicePixelRatio), high = Math.round(canvas.clientHeight * devicePixelRatio)
    if (canvas.width !== wide || canvas.height !== high) { canvas.width = wide; canvas.height = high }
    gl.viewport(0, 0, wide, high)
    const { x = 0, z = 0, heading = 0, further = 0, lower = 0 } = state.view ?? state, aim = this.aim - lower, distance = this.distance + further, light = sky(this.hour)
    // the camera circles the wheel, measured from the way the wheel is going
    const angle = this.around + heading, level = Math.cos(this.above) * distance
    const base = z > EDGE ? desert(x, z, 2)[0] : hilly(x, z, true)[0]                            // it goes up and down with the dunes and the hills, not with every bump
    const target = [x, base + aim, z], eye = [x - Math.cos(angle) * level, base + aim + Math.sin(this.above) * distance, z - Math.sin(angle) * level]
    eye[1] = Math.max(eye[1], eye[2] > EDGE ? 0.15 + desert(eye[0], eye[2])[0] : 0.15 + hilly(eye[0], eye[2], true)[0] + 0.5 * Math.min(1, hilly(eye[0], eye[2], true)[0]))      // over the hills by half a metre more: they are steep
    const fov = 0.8, aspect = wide / high, view = lookAt(eye, target), camera = multiply(perspective(fov, aspect, 0.1, 400), view)
    gl.disable(gl.DEPTH_TEST); gl.disable(gl.CULL_FACE)
    // sky and ground
    gl.useProgram(this.world.p)
    const w = this.world.at, t = Math.tan(fov / 2)
    gl.uniform3fv(w.eye, eye); gl.uniform3f(w.right, view[0], view[4], view[8]); gl.uniform3f(w.up, view[1], view[5], view[9]); gl.uniform3f(w.ahead, -view[2], -view[6], -view[10])
    gl.uniform2f(w.lens, t * aspect, t); gl.uniform1f(w.time, this.time)
    for (const name of ['sun', 'sunLight', 'haze', 'mid', 'zenith']) gl.uniform3fv(w[name], light[name])
    gl.uniform1f(w.stars, light.stars); gl.uniform1f(w.ground, light.ground); gl.uniform1f(w.lamp, this.headlight)
    gl.uniform4f(w.beam, x, z, Math.cos(heading), Math.sin(heading))
    const [shade, second] = state.shades ?? [shadow(state)], other = second ?? [0, 1e4]
    gl.uniform4f(w.shadow, ...shade, 0.75, 0.45); gl.uniform2f(w.other, ...other)
    gl.bindBuffer(gl.ARRAY_BUFFER, this.sheet); gl.enableVertexAttribArray(0); gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0); gl.disableVertexAttribArray(1)
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4)
    // solid things
    gl.enable(gl.DEPTH_TEST); gl.clear(gl.DEPTH_BUFFER_BIT); gl.enableVertexAttribArray(0); gl.enableVertexAttribArray(1)
    this.#ground({ x, z, heading }, [shade, other], camera, eye, light)
    gl.enable(gl.CULL_FACE); gl.useProgram(this.solid.p); this.#last = {}
    gl.uniformMatrix4fv(this.solid.at.camera, false, camera); gl.uniform3fv(this.solid.at.eye, eye)
    for (const name of ['sun', 'sunLight', 'low', 'high', 'haze']) gl.uniform3fv(this.solid.at[name], light[name])
    const groups = state.groups ?? pose(state)
    const lit = colour => colour && colour.some(v => v > 0.02)
    for (const part of this.parts) {
      const at = multiply(groups[part.group], part.place)
      // the lights: a strip in its colour or dark, the headlight on or off, the tail light brighter when braking
      if (part.name.endsWith('strip')) { const colour = this.lights?.[part.name.split(' ')[0]]; lit(colour) ? this.#draw(part, at, 1, colour) : this.#draw(part, at, 0, [0.05, 0.05, 0.07]) }
      else if (part.name.endsWith('headlight')) this.#draw(part, at, 0.1 + 0.9 * this.headlight)
      else if (part.name === 'tail light') this.#draw(part, at, this.braking ? 1 : 0.35)
      else this.#draw(part, at)
    }
    // the display's lit dots, on top of the shell: row 0 at the front, column 0 on the rider's left
    if (this.shown) for (let row = 0; row < 16; row++) for (let column = 0; column < 16; column++) if (this.shown[row] >> column & 1)
      this.#draw(this.dot, multiply(groups.shell, translate(DISPLAY[0] + (7.5 - row) * DISPLAY[2], DISPLAY[1] + 0.002, (column - 7.5) * DISPLAY[2])), 1)
    // the bumps of the bumpy road: one every 20 m
    if (this.bumps) for (let bx = Math.floor((x - 60) / 20) * 20 + 10; bx < x + 140; bx += 20) this.#draw(this.bump, translate(bx, 0, 0), 0.25)
    // the dirt road's bumps, jumps and signs: the series over and over
    for (let from = FIRST + Math.floor((x - 60 - FIRST) / PERIOD) * PERIOD; from < x + 140; from += PERIOD)
      for (const part of this.standing) if (from + part.at > x - 60 && from + part.at < x + 140) this.#draw(part, translate(from + part.at, 0, part.side))
    // posts every 10 m on both sides of the road, each with a small lamp, so that speed can be seen
    // (all the posts, then all the lamps: a shape drawn many times running is handed over once)
    const first = Math.floor((x - 60) / 10) * 10
    for (let px = first; px < x + 140; px += 10) for (const pz of [-3.4, 3.4]) this.#draw(this.post, translate(px, 0.45, pz), 0.15)
    for (let px = first; px < x + 140; px += 10) for (const pz of [-3.4, 3.4]) this.#draw(this.lamp, translate(px, 0.95, pz), 1)
  }
}

export { RADIUS }
