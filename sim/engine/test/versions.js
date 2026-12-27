// Helpers for tests that run every controller version: the list of files, each version's named variables, and a pool of
// worker threads so that 20 long runs take the time of a few. Not a test itself.
import { existsSync, readFileSync, readdirSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { Worker } from 'node:worker_threads'
import { availableParallelism } from 'node:os'

export const ROOT = join(dirname(fileURLToPath(import.meta.url)), '../../..'), FIRMWARE = join(ROOT, 'firmware/controller')
export const files = existsSync(FIRMWARE) ? readdirSync(FIRMWARE).filter(f => f.endsWith('-decrypted.bin')).sort() : []
export const skip = files.length !== 20 && 'needs the controller files'

// The version number in a file's name, as 255 for 2.55
export const version = file => Number(file.match(/_v(\d+)/)[1])

// The files that the long tests run, out of a list with the newest last: only the newest, unless the KS_VERSIONS setting
// says otherwise. "all" is every file, which `tools/verify.py --full` gives; "254,255" is the files with those version
// numbers, and the newest if the list has none of them. One version is the rule because 20 rides cost 20 times as much
export function pick(list, setting = process.env.KS_VERSIONS) {
  if (setting === 'all') return list
  const named = /^\d+(,\d+)*$/.test(setting ?? '') ? list.filter(f => setting.split(',').includes(String(version(f)))) : []
  return named.length ? named : list.slice(-1)
}
// The controller files that the long tests run
export const chosen = pick(files)
// Whether a version, as 254, is among the files that run: a test of one version's own behaviour is skipped without it
export const runs = (number, list = chosen) => list.some(f => version(f) === number)
// The reason to give for skipping such a test
export const without = (number, list = chosen) => !runs(number, list) && `needs version ${number}: set KS_VERSIONS=${number} or KS_VERSIONS=all`

// A controller file's bytes
export const image = file => readFileSync(join(FIRMWARE, file))

// The program's named variables for one controller file, as { name: [address, width] }. 2.48 has two analysis folders
export function names(file) {
  const [, model, number] = file.match(/KS-S16(\w+)_v(\d+)/)
  const text = `${number[0]}.${number.slice(1)}`
  const folder = join(ROOT, 'analysis/controller', number === '248' ? `${text}-${model === 'PB' ? 'B' : 'db'}` : text)
  return Object.fromEntries(JSON.parse(readFileSync(join(folder, 'params.json'))).map(r => [r.name, [Number(r.address), r.width]]))
}

// Read one named variable from a machine's memory
export function value(machine, named, name) {
  const [address, width] = named[name], core = machine.core
  return width === 1 ? core.read8(address) : width === 2 ? core.read16(address) << 16 >> 16 : core.read32(address) | 0
}

// How many worker threads to start for a number of runs: one for each processor but one, or the number in the KS_JOBS
// setting, which tools/verify.py gives so that several test files and several agents do not each take the whole computer
export function lanes(runs, setting, processors) {
  const asked = /^\d+$/.test(setting ?? '') ? Number(setting) : processors - 1
  return Math.max(1, Math.min(runs, asked))
}

// Run the function `job` exported by the module at `url` once for each file, in worker threads, and give the results in
// the files' order. With no list it is the chosen controller files: see pick(). The job gets (file, extra) and must return plain data
export function each(url, job, extra = null, list = chosen) {
  const results = new Array(list.length); let next = 0
  const lane = () => new Promise((done, failed) => {
    const worker = new Worker(new URL('./versions-worker.js', import.meta.url))
    const more = () => { if (next >= list.length) { worker.terminate(); done() } else { const k = next++; worker.postMessage({ k, url: String(url), job, file: list[k], extra }) } }
    worker.on('message', ({ k, result, error }) => { if (error) { worker.terminate(); failed(new Error(`${list[k]}: ${error}`)) } else { results[k] = result; more() } })
    worker.on('error', failed)
    more()
  })
  return Promise.all(Array.from({ length: lanes(list.length, process.env.KS_JOBS, availableParallelism()) }, lane)).then(() => results)
}
