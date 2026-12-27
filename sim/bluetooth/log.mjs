// Prints a summary of the audit log: the sessions, the phone's commands by kind with counts, and in full every write that
// changes the wheel or may (lock, passwords, settings, power-off, reset, clock, update attempts, unknown ones).
//   sim/bluetooth/run.sh log [--last] [FILE]      --last: only the last session. FILE: another log than log/audit.jsonl
import { existsSync, readFileSync } from 'node:fs'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { summary } from './audit.js'

const args = process.argv.slice(2), last = args.includes('--last')
const file = args.find(a => !a.startsWith('--')) ?? join(dirname(fileURLToPath(import.meta.url)), 'log/audit.jsonl')
if (!existsSync(file)) { console.log(`No audit log yet: ${file}`); process.exit(0) }
let records = [], bad = 0
for (const line of readFileSync(file, 'utf8').split('\n')) if (line.trim()) { try { records.push(JSON.parse(line)) } catch { bad++ } }
if (last) { const id = records.findLast(r => r.event === 'session')?.session; records = records.filter(r => r.session === id) }
console.log(`${file}${last ? ' (the last session)' : ''}\n` + summary(records) + (bad ? `\n${bad} lines could not be read` : ''))
