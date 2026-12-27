// Lets a test run the page's worker (sim/web/worker.js) in a Node worker thread with a stand-in for the browser's
// WebSocket: what the worker sends into the socket comes to the test as { socketSent }, and the test plays the relay
// with { socketOpen }, { socketIn: line } and { socketClose }. Not a test itself: worker-link.test.js starts it.
import { parentPort } from 'node:worker_threads'

let socket = null
globalThis.WebSocket = class {
  constructor(url) { socket = this; parentPort.postMessage({ socket: url }) }
  send(line) { parentPort.postMessage({ socketSent: line }) }
  close() { parentPort.postMessage({ socketClosed: true }); this.onclose?.() }
}
parentPort.on('message', data => {
  if (data.socketOpen) socket?.onopen?.()
  if (data.socketIn !== undefined) socket?.onmessage?.({ data: data.socketIn })
  if (data.socketClose) socket?.onclose?.()
})
await import('../../web/test/host.js')
