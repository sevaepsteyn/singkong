// Writes the wheel's model file, models/s16-pro.gltf, from the drawing in wheel.js, with the shell at its resting height.
// Run after changing wheel.js: node sim/web/models/build.mjs
import { writeFileSync } from 'node:fs'
import { wheelParts } from '../wheel.js'
import { gltf } from '../gltf.js'
import { REST } from '../model.js'

const file = new URL('./s16-pro.gltf', import.meta.url), list = wheelParts()
writeFileSync(file, JSON.stringify(gltf({ rise: REST }, list)) + '\n')
console.log(`${list.length} parts written to sim/web/models/s16-pro.gltf`)
