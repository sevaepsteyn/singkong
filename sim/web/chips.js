// Keeps made chips, so that a new ride does not wait for one. A new chip's first power-on takes seconds: KingSong's program
// calibrates its motion sensor and saves that, and is given a serial number (factory() in engine/board.js). All that is left of
// it is the chip's flash, so that is kept, in this browser's own storage (IndexedDB), and nowhere else. It holds KingSong's program.
// What is kept is the chip as it was made: a ride works on a copy, and what it saves is not kept.
// A chip belongs to its controller file, what the maker was told (the serial number) and the recipe: a hash of the engine's
// files that the making is built on. After a change to any of them it is made again, and the chips of the old recipe are thrown away.

const START = new URL('../engine/board.js', import.meta.url)
const hex = buffer => [...new Uint8Array(buffer)].map(b => b.toString(16).padStart(2, '0')).join('')
// The SHA-256 of bytes or text, in hex
const hash = async data => hex(await crypto.subtle.digest('SHA-256', typeof data === 'string' ? new TextEncoder().encode(data) : data))
// A file of the page as text
const fetched = async url => { const answer = await fetch(url); if (!answer.ok) throw new Error(`${url}: ${answer.status}`); return answer.text() }

// The recipe: a hash of this file, engine/board.js and every file that it imports in turn; null when they cannot be read or
// this browser has no hash (it gives one only to a page from this computer or over https). read(url) gives a file's text
export async function recipe(read = fetched) {
  try {
    const texts = new Map(), follow = async url => {
      if (texts.has(url.href)) return
      texts.set(url.href, null); const text = await read(url); texts.set(url.href, text)
      await Promise.all([...text.matchAll(/\bfrom '(\.{1,2}\/[\w./-]+\.js)'/g)].map(([, other]) => follow(new URL(other, url))))
    }
    await Promise.all([follow(START), follow(new URL(import.meta.url))])
    return await hash([...texts].map(([url, text]) => `${url.split('/').pop()}\n${text}`).sort().join('\n'))
  } catch { return null }
}

// The browser's storage: a table of chips by key
export class Browser {
  #open = null
  // Run one request on the table and give its answer, once it is really stored
  async #ask(mode, run) {
    this.#open ??= new Promise((done, fail) => {
      const asked = indexedDB.open('simulator', 1)
      asked.onupgradeneeded = () => asked.result.createObjectStore('chips')
      asked.onsuccess = () => done(asked.result); asked.onerror = () => fail(asked.error)
    })
    const work = (await this.#open).transaction('chips', mode), request = run(work.objectStore('chips'))
    return new Promise((done, fail) => { work.oncomplete = () => done(request.result); work.onerror = work.onabort = () => fail(work.error) })
  }
  get(key) { return this.#ask('readonly', chips => chips.get(key)) }
  put(key, entry) { return this.#ask('readwrite', chips => chips.put(entry, key)) }
  keys() { return this.#ask('readonly', chips => chips.getAllKeys()) }
  delete(key) { return this.#ask('readwrite', chips => chips.delete(key)) }
  clear() { return this.#ask('readwrite', chips => chips.clear()) }
}

// The same in memory, for the tests: like the browser's it takes and gives copies
export class Memory {
  #chips = new Map()
  async get(key) { return structuredClone(this.#chips.get(key)) }
  async put(key, entry) { this.#chips.set(key, structuredClone(entry)) }
  async keys() { return [...this.#chips.keys()] }
  async delete(key) { this.#chips.delete(key) }
  async clear() { this.#chips.clear() }
}

// The storage of this browser, or null where there is none (Node, some private windows)
export const storage = () => globalThis.indexedDB ? new Browser() : null

export class Chips {
  // make(firmware, more) makes a chip, as factory() does. recipe: as recipe() gives it, or a promise of it.
  // Without a store or a recipe every chip is made afresh. patience: milliseconds to wait for the storage
  constructor({ store, make, recipe, patience = 2000 }) { Object.assign(this, { store, make, recipe, patience }) }

  // The storage's answer, or undefined if it fails or does not answer in time: it may cost time, but never a ride
  async #try(work) {
    let timer
    try { return await Promise.race([work(), new Promise(done => { timer = setTimeout(done, this.patience) })]) } catch { return undefined } finally { clearTimeout(timer) }
  }

  // The flash of a chip with this program, kept from before or made now, and whether it was kept: { flash, kept }.
  // making() is called before one is made
  async get(firmware, more = {}, making = () => {}) {
    const recipe = this.store && await this.recipe
    const key = recipe && `${recipe} ${await hash(`${await hash(firmware)} ${JSON.stringify(more)}`)}`
    const old = key && await this.#try(() => this.store.get(key))
    if (old && await hash(old.flash) === old.sum) return { flash: old.flash, kept: true }
    making()
    await new Promise(done => setTimeout(done))              // let the word of it out first: making a chip holds everything up
    const { flash } = this.make(firmware, more)
    if (key) await this.#try(async () => {
      for (const other of await this.store.keys()) if (!other.startsWith(recipe)) await this.store.delete(other)
      await this.store.put(key, { flash: flash.slice(), sum: await hash(flash) })
    })
    return { flash, kept: false }
  }
}
