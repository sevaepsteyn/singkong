// Saves a list of parts (the wheel, the rider or both) as a glTF 2.0 file, and reads such a file back. The page loads
// the wheel from models/s16-pro.gltf this way, and the same file can be opened in other 3D programs and pages.
// The format is the Khronos Group's open standard. It is written here from memory of that standard, which was not opened;
// the file was not tried in another program. Everything is put in one text file.

import { pose } from './model.js'
import { identity } from './matrix.js'

// Bytes as base64 text, in Node and in the browser alike
function base64(bytes) {
  let text = ''
  for (let i = 0; i < bytes.length; i += 0x8000) text += String.fromCharCode(...bytes.subarray(i, i + 0x8000))
  return btoa(text)
}

// A list of parts in a pose (see model.js) as a glTF document: a plain object, ready for JSON.stringify. Each group of
// parts is one node holding the group's place, with its parts under it; a shape used twice is stored once
export function gltf(state = {}, list = []) {
  const groups = pose(state), chunks = [], views = [], accessors = [], materials = [], meshes = [], nodes = [], roots = new Map(), stored = new Map()
  let offset = 0
  // put an array into the buffer, on a 4-byte boundary, and describe it
  const store = (array, target, describe) => {
    const bytes = new Uint8Array(array.buffer, array.byteOffset, array.byteLength), padded = Math.ceil(bytes.length / 4) * 4
    const chunk = new Uint8Array(padded); chunk.set(bytes); chunks.push(chunk)
    views.push({ buffer: 0, byteOffset: offset, byteLength: bytes.length, target }); offset += padded
    accessors.push({ bufferView: views.length - 1, ...describe }); return accessors.length - 1
  }
  // a shape's three lists in the buffer: where its corners, directions and triangles are
  const lists = ({ positions, normals, indices }) => {
    const low = [Infinity, Infinity, Infinity], high = [-Infinity, -Infinity, -Infinity]
    for (let i = 0; i < positions.length; i++) { low[i % 3] = Math.min(low[i % 3], positions[i]); high[i % 3] = Math.max(high[i % 3], positions[i]) }
    return { attributes: { POSITION: store(positions, 34962, { componentType: 5126, count: positions.length / 3, type: 'VEC3', min: low, max: high }),
      NORMAL: store(normals, 34962, { componentType: 5126, count: normals.length / 3, type: 'VEC3' }) },
      indices: store(indices, 34963, { componentType: 5123, count: indices.length, type: 'SCALAR' }) }
  }
  for (const item of list) {
    if (!stored.has(item.shape)) stored.set(item.shape, lists(item.shape))
    if (!roots.has(item.group)) { roots.set(item.group, nodes.length); nodes.push({ name: item.group, matrix: groups[item.group], children: [] }) }
    materials.push({ name: item.name, pbrMetallicRoughness: { baseColorFactor: [...item.colour, 1], metallicFactor: 0.1, roughnessFactor: 0.7 }, ...(item.glow ? { emissiveFactor: item.colour } : {}) })
    meshes.push({ name: item.name, primitives: [{ ...stored.get(item.shape), material: materials.length - 1 }] })
    nodes[roots.get(item.group)].children.push(nodes.length)
    nodes.push({ name: item.name, mesh: meshes.length - 1, matrix: item.place })
  }
  const all = new Uint8Array(offset); let at = 0
  for (const chunk of chunks) { all.set(chunk, at); at += chunk.length }
  return {
    asset: { version: '2.0', generator: 'kingsong simulator' },
    scene: 0, scenes: [{ name: 'wheel and rider', nodes: [...roots.values()] }],
    nodes, meshes, materials, accessors, bufferViews: views,
    buffers: [{ byteLength: offset, uri: `data:application/octet-stream;base64,${base64(all)}` }],
  }
}

// The parts in a glTF document, as model.js writes them down: the opposite of gltf(). It reads what gltf() writes and no
// more: one buffer inside the file, groups as the scene's top nodes with their parts under them, one colour a part,
// corners and directions as 32-bit numbers and triangles as 16-bit ones. The groups' own places are left out: the pose
// gives those
export function read(file) {
  const uri = file.buffers?.[0]?.uri ?? ''
  if (file.asset?.version !== '2.0' || !uri.startsWith('data:') || !uri.includes(';base64,')) throw new Error('not a glTF 2.0 file with its numbers inside')
  const text = atob(uri.slice(uri.indexOf(',') + 1)), bytes = new Uint8Array(text.length)
  for (let i = 0; i < text.length; i++) bytes[i] = text.charCodeAt(i)
  // one list of numbers, copied out of the buffer
  const numbers = (index, kind, type, width) => {
    const a = file.accessors[index], view = file.bufferViews[a.bufferView], from = (view.byteOffset ?? 0) + (a.byteOffset ?? 0)
    if (a.componentType !== kind || a.type !== type) throw new Error(`a list of numbers of a kind this does not read: ${a.componentType} ${a.type}`)
    const Kind = kind === 5126 ? Float32Array : Uint16Array
    return new Kind(bytes.buffer.slice(from, from + a.count * width * Kind.BYTES_PER_ELEMENT))
  }
  const shapes = new Map(), list = []
  for (const root of file.scenes[file.scene ?? 0].nodes) for (const child of file.nodes[root].children ?? []) {
    const node = file.nodes[child], { attributes, indices, material } = file.meshes[node.mesh].primitives[0], key = `${attributes.POSITION} ${attributes.NORMAL} ${indices}`
    if (!shapes.has(key)) shapes.set(key, { positions: numbers(attributes.POSITION, 5126, 'VEC3', 3), normals: numbers(attributes.NORMAL, 5126, 'VEC3', 3), indices: numbers(indices, 5123, 'SCALAR', 1) })
    const { pbrMetallicRoughness, emissiveFactor } = file.materials[material]
    list.push({ name: node.name, group: file.nodes[root].name, shape: shapes.get(key), colour: pbrMetallicRoughness.baseColorFactor.slice(0, 3), place: node.matrix ?? identity(), glow: emissiveFactor ? 1 : 0 })
  }
  return list
}
