// Measures how fast the simulator runs a ride in Node: see sim/bench.js. Needs the decrypted controller files.
// Run: node sim/bench.mjs [version, default 255] [seconds of riding, default 20] [cpu or wall] [display version, such as 113] [slow]
// With "slow" after the display version, the display chip's strip timers get a clock event for every period, as before
// they learned to work ahead (sim/engine/feed.js): the ride must end the same.
// With a display version, KingSong's display program runs too, on a second chip (needs the display files).
// With "cpu" it counts the processor time this program used, on all its threads, and not the time on the wall clock:
// that is the number to compare when the computer is busy with other work.
import { files, image } from './engine/test/versions.js'
import { bench, report } from './bench.js'
import { files as displays, image as displayImage } from './engine/test/display-jobs.js'

const wanted = process.argv[2] ?? '255', seconds = Number(process.argv[3] ?? 20), file = files.find(f => f.includes(`_v${wanted}`))
if (!file) { console.error(`no controller file for version ${wanted}`); process.exit(1) }
console.log(`${file}, Node ${process.version}`)
const cpu = process.argv[4] === 'cpu', used = () => { const { user, system } = process.cpuUsage(); return (user + system) / 1e6 }
if (cpu) console.log('times are processor time used, not the wall clock')
const shows = process.argv[5] && displays.find(f => f.includes(`_v${process.argv[5]}_`))
if (process.argv[5] && !shows) { console.error(`no display file for version ${process.argv[5]}`); process.exit(1) }
for (const line of report(bench(image(file), seconds, cpu ? used : undefined, shows ? displayImage(shows) : null, process.argv[6] === 'slow' ? { quick: false } : undefined))) console.log(line)
