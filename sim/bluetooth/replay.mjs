// Starts the Swift helper with the recording (the replay: no simulator runs) and writes the audit log of what the phone
// does, from the helper's event lines. sim/bluetooth/run.sh start uses it. The helper's own log goes to the screen as before.
//   node sim/bluetooth/replay.mjs [the helper's options: --name, --unasked, --piece N, --seconds N]
// --helper FILE  another program in the helper's place, and --audit FILE for the audit log (the tests use these)
import { spawn } from 'node:child_process'
import { existsSync, mkdirSync, appendFileSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { createInterface } from 'node:readline'
import { Audit } from './audit.js'

const HERE = dirname(fileURLToPath(import.meta.url))
const args = process.argv.slice(2)
// Take an option and its value out of the arguments: the rest goes to the helper
const take = name => { const i = args.indexOf(name); return i < 0 ? undefined : args.splice(i, 2)[1] }
const program = take('--helper') ?? join(HERE, 'build/wheel'), auditFile = take('--audit') ?? join(HERE, 'log/audit.jsonl')
if (!existsSync(program)) { console.error('The helper is not built: run sim/bluetooth/run.sh build'); process.exit(1) }
mkdirSync(dirname(auditFile), { recursive: true })

// Seconds since this program started: the replay has no wheel whose time could be given
const began = performance.now(), now = () => (performance.now() - began) / 1000
const audit = new Audit({ append: line => appendFileSync(auditFile, line + '\n'), seconds: 'run' })
const bytes = text => (text ?? '').match(/../g)?.map(h => parseInt(h, 16)) ?? []
const name = args.includes('--name') ? args[args.indexOf('--name') + 1] : 'KSN-S16P-SIM'
audit.session({ mode: 'replay', recording: 'sim/bluetooth/recording.json', name })

const words = ['--recording', join(HERE, 'recording.json'), '--log', join(HERE, 'build/helper.log'), '--events', ...args]
const helper = program.endsWith('.mjs') ? spawn(process.execPath, [program, ...words], { stdio: ['ignore', 'pipe', 'inherit'] }) : spawn(program, words, { stdio: ['ignore', 'pipe', 'inherit'] })
createInterface({ input: helper.stdout }).on('line', line => {
  const [word, first, rest] = line.split(' ')
  if (word === 'write') audit.write(Number(first), bytes(rest), 'replay', now())
  else if (word === 'answer') audit.fromWheel(bytes(first), now())
  else if (word === 'subscribed') audit.event('subscribed', Number(first), now(), { most: Number(rest) })
  else if (word === 'unsubscribed' || word === 'read') audit.event(word, Number(first), now())
  else if (word === 'advertising') console.error(`The audit log: ${auditFile}`)
})
const timer = setInterval(() => audit.tick(now()), 100)
// Ctrl-C reaches the helper too, which stops cleanly: wait for it, so that the log gets its last lines
process.on('SIGINT', () => {}); process.on('SIGTERM', () => helper.kill('SIGTERM'))
helper.on('exit', code => { clearInterval(timer); audit.close(now()); process.exit(code ?? 0) })
