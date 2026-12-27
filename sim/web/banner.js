// The orange bar at the bottom of the page. It has what the ride says (what to do next), and over that, for a while, a notice from
// the page itself, such as a file that was refused. The ride's words come back when the notice goes.

export class Banner {
  #ride = null; #notice = null; #waiting = null; #show; #after; #cancel

  // show(text): puts the text on the page, null for none. after and cancel: a timer, for the tests
  constructor(show, { after = (fn, ms) => setTimeout(fn, ms), cancel = id => clearTimeout(id) } = {}) { this.#show = show; this.#after = after; this.#cancel = cancel }

  // What the ride says now, or null
  ride(text) { this.#ride = text ?? null; this.#draw() }

  // A notice over it: for so many seconds, or until the next one if no time is given. null takes it away
  notice(text, seconds) {
    this.#cancel(this.#waiting); this.#notice = text ?? null; this.#draw()
    if (text && seconds) this.#waiting = this.#after(() => this.notice(null), seconds * 1000)
  }
  #draw() { this.#show(this.#notice ?? this.#ride) }
}
