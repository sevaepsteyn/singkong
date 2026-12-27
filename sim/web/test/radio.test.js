// The page's control for the phone link: the words it shows for each state of the link, and the key it takes from the
// page's address. Pure: no page, no socket. Run: node --test sim/web/test/radio.test.js
import test from 'node:test'
import assert from 'node:assert/strict'
import { words, keyFrom, keyIn, problem, linked, STEPS } from '../radio.js'

const status = more => ({ state: 'off', name: null, phones: 0, writes: 0, held: 0, fromPhone: 0, toPhone: 0, last: '', why: '', ...more })

test('each state of the link is said in plain words, with the bytes each way once a phone is there', () => {
  assert.match(words(null), /^Off\./); assert.match(words(status({})), /^Off\./)
  assert.match(words(status({ why: 'start a ride first' })), /start a ride first/)
  assert.match(words(status({ state: 'connecting' })), /Looking for the helper/)
  assert.match(words(status({ state: 'no helper', why: 'the helper went away' })), /No helper: the helper went away/)
  assert.match(words(status({ state: 'connected', name: 'KSN-S16P-SIM' })), /On the air as KSN-S16P-SIM\. No phone/)
  const busy = words(status({ state: 'phone', name: 'KSN-S16P-SIM', phones: 1, writes: 31, fromPhone: 620, toPhone: 12345 }))
  assert.match(busy, /A phone is connected/); assert.match(busy, /31 writes \(620 bytes\) from it/); assert.match(busy, /12,345 bytes to it/)
  assert.match(words(status({ state: 'phone', phones: 2 })), /2 phones are connected/)
  assert.match(words(status({ state: 'phone', phones: 1, held: 1, last: 'Held back, not passed to the wheel: 70' })), /Held back, not passed to the wheel: 70/)
})

test('the steps give the command to copy, and a missing or cut key gets a line that says what to do', () => {
  assert.ok(STEPS.some(([, command]) => command === 'sim/bluetooth/run.sh page'))
  const key = '8377.0123456789abcdef0123456789abcdef'
  assert.equal(problem(key), '')
  assert.match(problem(''), /^The key is missing\. Run sim\/bluetooth\/run\.sh page/)
  for (const bad of ['8377', key.slice(0, -1), key + '0', 'hello']) assert.match(problem(bad), /^That is not a whole key\. Run sim\/bluetooth\/run\.sh page/, bad)
  // the terminal prints the address too: pasting that is as good as the key
  assert.equal(keyIn(`http://localhost:8000/sim/web/#radio=${key}`), key); assert.equal(keyIn(` ${key}\n`), key); assert.equal(keyIn('hello'), 'hello')
})

test('the drawing shows a live link only while the helper is there', () => {
  assert.deepEqual(['off', 'connecting', 'no helper', 'connected', 'phone'].map(state => linked(status({ state }))), [false, false, false, true, true])
  assert.equal(linked(null), false)
})

test('the key comes from the page\'s address after #radio=, and only if it looks like one', () => {
  const token = '0123456789abcdef0123456789abcdef'
  assert.equal(keyFrom(`#radio=8377.${token}`), `8377.${token}`)
  assert.equal(keyFrom(`#x=1&radio=8377.${token}`), `8377.${token}`)
  for (const hash of ['', '#', '#radio=', '#radio=example.com', `#radio=8377.${token}zz`, '#radio=<script>']) assert.equal(keyFrom(hash), '', hash)
})
