// Measures how fast the simulator runs a ride in Node: see sim/bench.js. Needs the decrypted controller files.
// Run: node sim/bench.mjs [version, default 255] [seconds of riding, default 20] [cpu]
// With "cpu" it counts the processor time this program used, on all its threads, and not the time on the wall clock:
// that is the number to compare when the computer is busy with other work.
import { files, image } from './engine/test/versions.js'
import { bench, report } from './bench.js'

const wanted = process.argv[2] ?? '255', seconds = Number(process.argv[3] ?? 20), file = files.find(f => f.includes(`_v${wanted}`))
if (!file) { console.error(`no controller file for version ${wanted}`); process.exit(1) }
console.log(`${file}, Node ${process.version}`)
const cpu = process.argv[4] === 'cpu', used = () => { const { user, system } = process.cpuUsage(); return (user + system) / 1e6 }
if (cpu) console.log('times are processor time used, not the wall clock')
for (const line of report(bench(image(file), seconds, cpu ? used : undefined))) console.log(line)
