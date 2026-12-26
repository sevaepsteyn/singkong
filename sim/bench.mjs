// Measures how fast the simulator runs a ride in Node: see sim/bench.js. Needs the decrypted controller files.
// Run: node sim/bench.mjs [version, default 255] [seconds of riding, default 20]
import { files, image } from './engine/test/versions.js'
import { bench, report } from './bench.js'

const wanted = process.argv[2] ?? '255', seconds = Number(process.argv[3] ?? 20), file = files.find(f => f.includes(`_v${wanted}`))
if (!file) { console.error(`no controller file for version ${wanted}`); process.exit(1) }
console.log(`${file}, Node ${process.version}`)
for (const line of report(bench(image(file), seconds))) console.log(line)
