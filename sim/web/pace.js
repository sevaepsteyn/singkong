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
