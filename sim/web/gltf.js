// Saves a list of parts (the wheel, the rider or both) as a glTF 2.0 file, so that the model can be opened in other 3D programs and pages.
// The format is the Khronos Group's open standard. It is written here from memory of that standard, which was not opened;
// the file was not tried in another program. Everything is put in one text file.

import { pose } from './model.js'
import { multiply } from './matrix.js'

// Bytes as base64 text, in Node and in the browser alike
function base64(bytes) {
  let text = ''
  for (let i = 0; i < bytes.length; i += 0x8000) text += String.fromCharCode(...bytes.subarray(i, i + 0x8000))
  return btoa(text)
}

// A list of parts in a pose (see model.js) as a glTF document: a plain object, ready for JSON.stringify
export function gltf(state = {}, list = []) {
  const groups = pose(state), chunks = [], views = [], accessors = [], materials = [], meshes = [], nodes = []
  let offset = 0
  // put an array into the buffer, on a 4-byte boundary, and describe it
  const store = (array, target, describe) => {
    const bytes = new Uint8Array(array.buffer, array.byteOffset, array.byteLength), padded = Math.ceil(bytes.length / 4) * 4
    const chunk = new Uint8Array(padded); chunk.set(bytes); chunks.push(chunk)
    views.push({ buffer: 0, byteOffset: offset, byteLength: bytes.length, target }); offset += padded
    accessors.push({ bufferView: views.length - 1, ...describe }); return accessors.length - 1
  }
  for (const item of list) {
    const { positions, normals, indices } = item.shape, low = [Infinity, Infinity, Infinity], high = [-Infinity, -Infinity, -Infinity]
    for (let i = 0; i < positions.length; i++) { low[i % 3] = Math.min(low[i % 3], positions[i]); high[i % 3] = Math.max(high[i % 3], positions[i]) }
    const position = store(positions, 34962, { componentType: 5126, count: positions.length / 3, type: 'VEC3', min: low, max: high })
    const normal = store(normals, 34962, { componentType: 5126, count: normals.length / 3, type: 'VEC3' })
    const index = store(indices, 34963, { componentType: 5123, count: indices.length, type: 'SCALAR' })
    materials.push({ name: item.name, pbrMetallicRoughness: { baseColorFactor: [...item.colour, 1], metallicFactor: 0.1, roughnessFactor: 0.7 }, ...(item.glow ? { emissiveFactor: item.colour } : {}) })
    meshes.push({ name: item.name, primitives: [{ attributes: { POSITION: position, NORMAL: normal }, indices: index, material: materials.length - 1 }] })
    nodes.push({ name: item.name, mesh: meshes.length - 1, matrix: multiply(groups[item.group], item.place) })
  }
  const all = new Uint8Array(offset); let at = 0
  for (const chunk of chunks) { all.set(chunk, at); at += chunk.length }
  return {
    asset: { version: '2.0', generator: 'kingsong simulator' },
    scene: 0, scenes: [{ name: 'wheel and rider', nodes: nodes.map((_, i) => i) }],
    nodes, meshes, materials, accessors, bufferViews: views,
    buffers: [{ byteLength: offset, uri: `data:application/octet-stream;base64,${base64(all)}` }],
  }
}
