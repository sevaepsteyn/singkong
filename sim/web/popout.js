// The bookkeeping of panels that are opened in their own windows: which are out, where each window is on the screen,
// what is kept for the next visit, and where a new window goes. Nothing here touches a window: windows.js does that.

export const MIN = [260, 160]                        // the smallest window worth having: width and height
const MOST = 20_000                                  // no screen is this many points across: a larger number was not written by us

// Where a panel's own window goes: where the panel is on the screen now, with its size, as whole numbers.
// rect: the panel in the page { left, top, width, height }. page: the page's window { screenX, screenY, outerHeight,
// innerHeight, zoom }; what the browser shows above the page is taken to be the difference of the two heights.
// zoom: how many of the screen's units one of the page's is (see zoom below); 1 if not given.
// screen: the screen the page is on { availLeft, availTop, availWidth, availHeight }, if known: the window starts on it
export function placement(rect, page, screen) {
  const by = page.zoom ?? 1
  let width = Math.max(MIN[0], Math.round(rect.width * by)), height = Math.max(MIN[1], Math.round(rect.height * by))
  let left = Math.round(page.screenX + rect.left * by), top = Math.round(page.screenY + (page.outerHeight - page.innerHeight * by) + rect.top * by)
  if (screen) {
    width = Math.min(width, screen.availWidth); height = Math.min(height, screen.availHeight)
    left = Math.max(screen.availLeft, Math.min(screen.availLeft + screen.availWidth - width, left))
    top = Math.max(screen.availTop, Math.min(screen.availTop + screen.availHeight - height, top))
  }
  return { left, top, width, height }
}

// How far a page is zoomed, from its window: the window's width on the screen over the page's own width, to the nearest
// twentieth. A window's edges make a few points' difference, which is not a zoom; and a ratio no browser zooms to, as
// with a side bar open beside the page, is taken as no zoom
export function zoom({ outerWidth, innerWidth }) {
  const ratio = outerWidth / innerWidth, near = Math.round(ratio * 20) / 20
  return near >= 0.25 && near <= 5 && Math.abs(ratio - 1) > 0.03 ? near : 1
}

// A place as the third argument of window.open
export const features = ({ left, top, width, height }) => `popup=yes,left=${left},top=${top},width=${width},height=${height}`

// What was kept from the last visit, from its text: { panel's id: place }. Anything that is not a place is left out
export function read(text) {
  let kept
  try { kept = JSON.parse(text ?? '') } catch { return {} }
  if (kept === null || typeof kept !== 'object' || Array.isArray(kept)) return {}
  const places = {}, whole = v => Number.isInteger(v) && Math.abs(v) <= MOST
  for (const [id, at] of Object.entries(kept)) {
    if (!/^[\w-]+$/.test(id) || at === null || typeof at !== 'object') continue
    const { left, top, width, height } = at
    if (![left, top, width, height].every(whole) || width <= 0 || height <= 0) continue
    places[id] = { left, top, width: Math.max(MIN[0], width), height: Math.max(MIN[1], height) }
  }
  return places
}

export class Outs {
  #out = new Map()               // id -> place: the panels that are in a window of their own now
  #kept                          // id -> place: windows of the last visit that have not been opened again

  // kept: what read() gave for the last visit
  constructor(kept = {}) { this.#kept = new Map(Object.entries(kept)) }

  // A panel's window has opened at this place
  open(id, place) { this.#out.set(id, place); this.#kept.delete(id) }

  // A window that is out was moved or resized
  move(id, place) { if (this.#out.has(id)) this.#out.set(id, place) }

  // A panel is back in the page: its window is not kept for the next visit
  dock(id) { this.#out.delete(id) }

  // Do not offer a window of the last visit again
  forget(id) { this.#kept.delete(id) }

  has(id) { return this.#out.has(id) }

  // Where a panel's window is, or was at the last visit
  place(id) { return this.#out.get(id) ?? this.#kept.get(id) }

  // The panels that are out, and those of the last visit that could be opened again
  get ids() { return [...this.#out.keys()] }
  get waiting() { return [...this.#kept.keys()] }

  // The text to keep for the next visit: the windows out now, and those still waiting
  write() { return JSON.stringify(Object.fromEntries([...this.#kept, ...this.#out])) }
}
