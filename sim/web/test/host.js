// Lets a test run the page's worker (../worker.js) in a Node worker thread: it gives the worker the two things a
// browser's worker has and Node's has not, `self` and `postMessage`. Not a test itself: worker.test.js starts it.
import { parentPort } from 'node:worker_threads'

globalThis.self = globalThis
globalThis.postMessage = message => parentPort.postMessage(message)
parentPort.on('message', data => globalThis.onmessage({ data }))
await import('../worker.js')
