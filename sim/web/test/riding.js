// A ride in the page's worker for a test to steer, with KingSong's program 2.55. Not a test itself: park.test.js, charging.test.js and swap.test.js use it.
import { Worker } from 'node:worker_threads'
import { files, image } from '../../engine/test/versions.js'

export const file = files.findLast(f => f.includes('_v255')) ?? files.at(-1)
export const more = { skip: !file && 'needs a controller file', timeout: 90_000 }
export const RIDER = { mass: 80, height: 1.75 }, NOBODY = { mass: 0, height: 0 }, DEGREES = 180 / Math.PI

// A ride in the worker, for `body` to steer: send(message), until(what holds for the latest state), pass(seconds). Its
// clock runs fast, so a ride is as quick as the computer; every state, every word to the page, every answer to a change of rider and,
// in `told`, what the Wheel settings panel is sent are kept
// host: more for host.js, such as { breakable: true }
// start: more for the message that starts the ride, such as { parts: { packFile, packBoot } }
export async function ride(rider, body, on = true, host = {}, start = {}) {
  const worker = new Worker(new URL('./host.js', import.meta.url), { workerData: { hurry: 50, ...host } }), states = [], says = [], swaps = [], told = [], activity = []
  let check = null, fail
  const failed = new Promise((_, no) => { fail = no; worker.on('error', no) }); failed.catch(() => {})
  worker.on('message', data => { if (data.say) says.push(data.say); if (data.state) states.push(data.state); if (data.swapped) swaps.push(data.swapped); if (data.activity) activity.push(data.activity); if (data.settings || data.wound) told.push(data); check?.() })
  const last = () => states.at(-1), send = message => worker.postMessage(message)
  // wait for it, for at most this many seconds of the wheel's time
  const until = (met, within = 20) => { const end = (last()?.time ?? 0) + within
    return Promise.race([failed, new Promise(done => { check = () => { if (last() && met(last())) { check = null; done(last()) } else if (last()?.time > end) fail(new Error(`did not happen within ${within} s: ${met}`)) }; check() })]) }
  const pass = seconds => { const to = last().time + seconds; return until(s => s.time >= to, seconds + 1) }
  try {
    send({ on, firmware: new Uint8Array(image(file)), rider, ...start })
    if (on) { await until(s => s.driven); await pass(1) } else await until(() => true)
    await body({ send, until, pass, last, states, says, swaps, told, activity })
  } finally { await worker.terminate() }
}
