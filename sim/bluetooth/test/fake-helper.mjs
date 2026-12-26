// Stands in for the Swift helper in live.test.js: speaks the same lines over the pipe, with no radio. It plays a phone
// that switches notifications on after a second, asks for the model and the serial number, and later sends the command
// that starts a controller update. When its input closes it writes what it was told to send to the file after --log.
import { writeFileSync } from 'node:fs'
import { createInterface } from 'node:readline'

const log = process.argv[process.argv.indexOf('--log') + 1], name = process.argv[process.argv.indexOf('--name') + 1]
const command = n => 'aa55' + '00'.repeat(14) + n + '145a5a'
const sent = []
console.log(`advertising ${name}`)
setTimeout(() => console.log('subscribed 182'), 1000)
setTimeout(() => { console.log(`write ${command('9b')}`); console.log(`write ${command('63')}`) }, 1200)
setTimeout(() => console.log(`write ${command('70')}`), 2500)
createInterface({ input: process.stdin }).on('line', line => sent.push(line)).on('close', () => { writeFileSync(log, JSON.stringify(sent)); process.exit(0) })
