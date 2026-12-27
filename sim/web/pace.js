// Small helpers that keep the page and the worker from waiting for nothing or doing the same work twice.

const channel = new MessageChannel(), waiting = []
channel.port1.onmessage = () => waiting.shift()?.()
channel.port1.unref?.()                              // Node only: a quiet channel does not keep a test run alive

// Run the work in a later turn, after messages that are already waiting, without a timer: browsers make a timer that
// keeps asking for itself wait 4 ms each time, even when asked for none.
// In Node (the tests) a channel that keeps writing to itself is emptied up to a thousand times before any other message
// is looked at, so a worker that is behind the clock did not hear the test for that long. Node has setImmediate for this.
export function soon(work) {
  if (typeof setImmediate === 'function') return void setImmediate(work)
  waiting.push(work); channel.port2.postMessage(0)
}

// Returns a function that says whether the value it is given is not the one it was given last time
export function differs() {
  let last = differs
  return value => value !== last && (last = value, true)
}

const OWED = 0.1                                     // the most a ride makes up after a stop, in seconds
// Keeps the wheel's time in step with the clock on the wall. What a slow computer, a hidden page or a restart of the chip
// cost beyond a tenth of a second is let go: made up, it would show as a ride in fast motion afterwards
export class Beat {
  // now: seconds on the clock; ridden: seconds of the ride at that moment
  constructor(now, ridden) { this.ahead = now - ridden }

  // Seconds until the ride is due to go on from here; 0 or less: it is due now
  wait(now, ridden) {
    const wait = ridden + this.ahead - now
    if (wait >= -OWED) return wait
    this.ahead = now - ridden - OWED
    return -OWED
  }
}
