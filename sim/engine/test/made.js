// The made chip that the long tests start from: a wheel that has been through the factory step. Apart from jobs.js, so
// that a test which needs only this does not count as reading the motor, the packs, the display and the charger.
import { createHash } from 'node:crypto'
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, dirname } from 'node:path'
import { fileURLToPath } from 'node:url'
import { image } from './versions.js'
import { factory } from '../board.js'

// The flash of a wheel that has been through the factory step, and what happened in it. It takes 12 s of the wheel's time,
// so it is kept in the computer's temporary folder, under a name made from the controller file and every engine file the board is
// built on: a change to either makes it again
const ENGINE = dirname(dirname(fileURLToPath(import.meta.url)))
let engineHash
// The engine files that this one is built on: itself and, in turn, every file it imports
function needed(file, found = []) {
  if (found.includes(file)) return found
  found.push(file)
  for (const [, other] of readFileSync(join(ENGINE, file), 'utf8').matchAll(/from '\.\/([\w.-]+\.js)'/g)) needed(other, found)
  return found
}
export function prepared(file, serial = '') {
  engineHash ??= needed('board.js').sort().reduce((h, f) => h.update(readFileSync(join(ENGINE, f))), createHash('sha256')).digest('hex')
  const bytes = image(file), key = createHash('sha256').update(engineHash).update(serial).update(bytes).digest('hex').slice(0, 24)
  const folder = join(tmpdir(), 'kingsong-sim'), path = join(folder, `${key}.bin`), facts = join(folder, `${key}.json`)
  if (existsSync(path) && existsSync(facts)) return { flash: new Uint8Array(readFileSync(path)), ...JSON.parse(readFileSync(facts)) }
  const made = factory(bytes, serial ? { serial } : {})
  mkdirSync(folder, { recursive: true }); writeFileSync(path, made.flash); writeFileSync(facts, JSON.stringify({ held: made.held, off: made.off }))
  return made
}
