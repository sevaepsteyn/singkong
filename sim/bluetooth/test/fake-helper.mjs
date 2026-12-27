// Stands in for the Swift helper in live.test.js: speaks the same lines over the pipe, with no radio. It plays a phone
// that switches notifications on after a second, asks for the model and the serial number, and later sends the command
// that starts a controller update, then what the test asks for, and reads the characteristic once. When its input closes it writes what it was told to send to the file after --log.
import { writeFileSync } from 'node:fs'
import { createInterface } from 'node:readline'

const log = process.argv[process.argv.indexOf('--log') + 1], name = process.argv[process.argv.indexOf('--name') + 1]
const command = n => 'aa55' + '00'.repeat(14) + n + '145a5a'
const sent = []
console.log(`advertising ${name}`)
setTimeout(() => console.log('subscribed 1 182'), 1000)
setTimeout(() => { console.log(`write 1 ${command('9b')}`); console.log(`write 1 ${command('63')}`) }, 1200)
setTimeout(() => console.log(`write 1 ${command('70')}`), 2500)
// more writes, from the test: hex without spaces, separated by commas, one every 0.4 s from 3 s on
;(process.env.FAKE_WRITES ?? '').split(',').filter(Boolean).forEach((write, i) => setTimeout(() => console.log(`write 1 ${write}`), 3000 + 400 * i))
setTimeout(() => console.log('read 1'), 3500)
// as the replay (--events): the recording's answer follows the write, and the stand-in stops by itself
if (process.argv.includes('--events')) {
  setTimeout(() => console.log(`answer aa554b532d533136502d303235350000bb1431fd`), 1250)
  setTimeout(() => { console.log('unsubscribed 1'); process.exit(0) }, 4000)
}
if (!process.argv.includes('--events')) createInterface({ input: process.stdin }).on('line', line => sent.push(line)).on('close', () => { writeFileSync(log, JSON.stringify(sent)); process.exit(0) })
