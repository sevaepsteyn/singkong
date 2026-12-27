// Which keys of the ride are held down, apart from the page so that it can be tested. A browser does not always tell when a
// key comes up: not after its window has lost the keyboard, and on a Mac not while Cmd is down. So a key is let go then.

export class Held {
  #down = new Set()

  // A key went down (a keydown event). Returns its name in small letters, or null for a browser shortcut: with Cmd, Ctrl or
  // Alt a press is not the ride's, and everything held is let go. A repeat presses nothing again
  press({ key, repeat, metaKey, ctrlKey, altKey }) {
    if (metaKey || ctrlKey || altKey) { this.clear(); return null }
    const name = key.toLowerCase()
    if (!repeat) this.#down.add(name)
    return name
  }
  // A key came up. Returns its name
  release(key) { const name = key.toLowerCase(); this.#down.delete(name); return name }
  // Let go of every key
  clear() { this.#down.clear() }
  has(name) { return this.#down.has(name) }
}
