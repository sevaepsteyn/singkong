// Lets a test run the page's worker (../worker.js) in a Node worker thread: it gives the worker the two things a
// browser's worker has and Node's has not, `self` and `postMessage`. Not a test itself: worker.test.js starts it.
import { parentPort, workerData } from 'node:worker_threads'

globalThis.self = globalThis
globalThis.postMessage = message => parentPort.postMessage(message)
// With { breakable: true } the test can stop the controller's chip for good, as a fault in the emulated program would:
// { breakChip: true } stops it at the end of the board's next run. The worker itself never sees that message
let breakIt = false
if (workerData?.breakable) {
  const { Board } = await import('../../engine/board.js'), run = Board.prototype.run
  Board.prototype.run = function (seconds) { run.call(this, seconds); if (breakIt) { breakIt = false; this.machine.stop('stopped by the test') } }
}
parentPort.on('message', data => { if (data.breakChip) breakIt = true; else globalThis.onmessage({ data }) })
// The worker keeps the ride in step with the clock. With { hurry: 50 } its clock runs 50 times as fast, so the ride runs as
// fast as the computer can; what happens in the wheel's time is the same
if (workerData?.hurry) { const now = performance.now.bind(performance); performance.now = () => now() * workerData.hurry }
await import('../worker.js')
