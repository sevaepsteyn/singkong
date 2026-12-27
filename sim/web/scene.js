// Draws the ride with WebGL: a sky for the time of day, a road that runs on for ever, the wheel and its rider with its
// lights and display, a soft shadow.
// Our own small renderer, no library. Axes: x forward, y up, z to the rider's right.

import { pose, shadow, RADIUS, DISPLAY } from './model.js'
import { sky } from './sky.js'
import { box } from './shapes.js'
import { standing } from './dirtroad.js'
import { FIRST, PERIOD, PAVED, DIRT } from '../engine/track.js'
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

// The sky and the ground are painted on one sheet that fills the screen: for each dot, the direction it looks in decides
// whether it sees sky or road, and where on the road
const WORLD_VERTEX = `
attribute vec2 corner; varying vec2 vCorner;
void main() { vCorner = corner; gl_Position = vec4(corner, 0.9999, 1.0); }`

const WORLD_FRAGMENT = `
precision highp float;
uniform vec3 eye, right, up, ahead, sun, sunLight, haze, mid, zenith; uniform vec2 lens; uniform vec4 shadow, beam; uniform vec2 other;
uniform float time, stars, ground, lamp;
varying vec2 vCorner;
float hash(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }
// soft spots: the same between the corners of a square metre as at them
float spots(vec2 p) { vec2 i = floor(p), f = p - i; f = f * f * (3.0 - 2.0 * f); return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), f.x), mix(hash(i + vec2(0.0, 1.0)), hash(i + 1.0), f.x), f.y); }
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
  if (side > ${PAVED.toFixed(1)}) {
    // grass on both sides
    c = mix(vec3(0.065, 0.105, 0.07), vec3(0.085, 0.13, 0.08), hash(floor(p.xz * 14.0)));
    // faint lines every 5 m, so that speed and turning show away from the road too
    vec2 grid = abs(fract(p.xz / 5.0 + 0.5) - 0.5) * 5.0, thin = fwidth(p.xz) + 0.01;
    c += vec3(0.05, 0.04, 0.07) * max(smoothstep(thin.x, 0.0, grid.x - 0.02), smoothstep(thin.y, 0.0, grid.y - 0.02));
    // the dirt road: brown and blotchy, with a worn line in the middle and an edge that wanders into the grass
    float out3 = abs(p.z - ${DIRT.middle.toFixed(1)}), rough = ${DIRT.half.toFixed(1)} + 0.35 * (spots(p.xz * vec2(1.7, 0.6)) - 0.4) + 0.12 * (spots(p.xz * 7.0) - 0.5);
    vec3 earth = mix(vec3(0.17, 0.105, 0.06), vec3(0.24, 0.155, 0.09), 0.6 * spots(p.xz * vec2(0.9, 2.2)) + 0.4 * hash(floor(p.xz * 16.0)));
    earth *= 1.0 - 0.22 * smoothstep(0.55, 0.1, out3);
    c = mix(earth, c, smoothstep(-0.08, 0.08 + fwidth(p.z), out3 - rough));
  }
  // metre marks along the edge, and the wheel's shadow
  c = mix(c, vec3(0.98, 0.45, 0.2), smoothstep(width, 0.0, abs(fract(p.x / 10.0 + 0.5) - 0.5) * 10.0 - 0.05) * step(3.2, side) * step(side, 3.6));
  vec2 from = (p.xz - shadow.xy) / shadow.zw;
  c *= ground * (1.0 - 0.55 * smoothstep(1.0, 0.2, min(length(from), length((p.xz - other) / vec2(0.85, 0.85)))));
  // the headlight's pool of light on the ground ahead of the wheel
  vec2 out2 = p.xz - beam.xy; float along = dot(out2, beam.zw), across = abs(dot(out2, vec2(-beam.w, beam.z)));
  float pool = lamp * smoothstep(0.2, 1.2, along) * smoothstep(0.3 + 0.4 * along, 0.0, across) * exp(-along / 6.0);
  c += (c / ground * 7.0 + vec3(0.05, 0.047, 0.04)) * pool;
  float far = clamp(t / 140.0, 0.0, 1.0);
  gl_FragColor = vec4(mix(c, haze, far * far), 1.0);
}`

// Compile the two halves of a drawing program and look up its inputs
function program(gl, vertex, fragment, names, inputs) {
  const make = (kind, text) => { const s = gl.createShader(kind); gl.shaderSource(s, text); gl.compileShader(s); if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s)); return s }
  const p = gl.createProgram(); gl.attachShader(p, make(gl.VERTEX_SHADER, vertex)); gl.attachShader(p, make(gl.FRAGMENT_SHADER, fragment))
  inputs.forEach((name, k) => gl.bindAttribLocation(p, k, name)); gl.linkProgram(p)
  if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(p))
  return { p, at: Object.fromEntries(names.map(n => [n, gl.getUniformLocation(p, n)])) }
}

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
    this.world = program(gl, WORLD_VERTEX, '#extension GL_OES_standard_derivatives : enable\n' + WORLD_FRAGMENT, ['eye', 'right', 'up', 'ahead', 'lens', 'shadow', 'time', 'sun', 'sunLight', 'haze', 'mid', 'zenith', 'stars', 'ground', 'lamp', 'beam', 'other'], ['corner'])
    this.sheet = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, this.sheet); gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 1, -1, -1, 1, 1, 1]), gl.STATIC_DRAW)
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
    const target = [x, aim, z], eye = [x - Math.cos(angle) * level, aim + Math.sin(this.above) * distance, z - Math.sin(angle) * level]
    eye[1] = Math.max(eye[1], 0.15)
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
    const [shade, other] = state.shades ?? [shadow(state)]
    gl.uniform4f(w.shadow, ...shade, 0.75, 0.45); gl.uniform2f(w.other, ...(other ?? [0, 1e4]))
    gl.bindBuffer(gl.ARRAY_BUFFER, this.sheet); gl.enableVertexAttribArray(0); gl.vertexAttribPointer(0, 2, gl.FLOAT, false, 0, 0); gl.disableVertexAttribArray(1)
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4)
    // solid things
    gl.enable(gl.DEPTH_TEST); gl.clear(gl.DEPTH_BUFFER_BIT); gl.enable(gl.CULL_FACE)
    gl.useProgram(this.solid.p); this.#last = {}
    gl.enableVertexAttribArray(0); gl.enableVertexAttribArray(1)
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
