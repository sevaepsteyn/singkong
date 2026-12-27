// Lets a test run the page's worker (../worker.js) in a Node worker thread: it gives the worker the two things a
// browser's worker has and Node's has not, `self` and `postMessage`. Not a test itself: worker.test.js starts it.
import { parentPort, workerData } from 'node:worker_threads'

globalThis.self = globalThis
globalThis.postMessage = message => parentPort.postMessage(message)
parentPort.on('message', data => globalThis.onmessage({ data }))
// The worker keeps the ride in step with the clock. With { hurry: 50 } its clock runs 50 times as fast, so the ride runs as
// fast as the computer can; what happens in the wheel's time is the same
if (workerData?.hurry) { const now = performance.now.bind(performance); performance.now = () => now() * workerData.hurry }
await import('../worker.js')
