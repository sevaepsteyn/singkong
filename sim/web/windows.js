// Lets every panel of the page be opened in a window of its own, and put back. The panel's own elements are moved into
// the new window, with the page's style sheets; the page's code keeps hold of them and goes on filling them in, and
// their buttons and sliders still call the page's code, so no panel is written twice. A panel is any `.panel` with an
// id and a heading: nothing here names one. The bookkeeping is in popout.js.
import { Outs, placement, features, read, zoom } from './popout.js'

const KEY = 'ks-sim-windows'                         // where the windows of this visit are kept for the next
const OUT = ['↗', 'Open in a window of its own'], BACK = ['↙', 'Put back in the page']

// Set the page's panels up. say(text): shows a short message in the page, or takes it away with null.
// Returns find(id): the element with this id, in the page or in a panel's window. With it, for what is made later, such as the
// drawing's cards (cards.js): find.add(element, how), find.out(id): its window, if it is in one, and find.dock(id)
export function popouts({ say = () => {} } = {}) {
  let store = null
  try { store = localStorage } catch { /* a browser that keeps nothing for this page: nothing is remembered */ }
  const keep = () => { try { store?.setItem(KEY, outs.write()) } catch { /* full, or not allowed */ } }
  const outs = new Outs(read(store?.getItem(KEY))), windows = new Map()       // id -> { child, slot, style, button }
  const buttons = new Map(), ways = new Map()        // id -> its ↗ button, and how it was added
  let leaving = false                                // the page itself is being closed: its windows go, and are kept for the next visit

  // Where a window is on the screen now, in the screen's units: its own page is zoomed as this one is
  const where = child => { const by = zoom(window); return { left: Math.round(child.screenX), top: Math.round(child.screenY), width: Math.round(child.innerWidth * by), height: Math.round(child.innerHeight * by) } }
  const mark = (id, out) => { const button = buttons.get(id), [sign, words] = out ? BACK : OUT; button.textContent = sign; button.title = words; button.setAttribute('aria-label', words) }

  // Open a panel in a window of its own, at a place or where the panel is now. False if the browser did not allow it
  function pop(panel, place) {
    const from = panel.ownerDocument.defaultView                       // a card can lie in the Architecture panel's own window
    place ??= placement(panel.getBoundingClientRect(), { screenX: from.screenX, screenY: from.screenY, outerHeight: from.outerHeight, innerHeight: from.innerHeight, zoom: zoom(from) }, from.screen)
    const id = panel.id, child = from.open('', `ks-panel-${id}`, features(place))
    if (!child) { say('The browser did not allow a new window. Allow pop-ups for this page, then try again.'); return false }
    const page = child.document
    page.head.replaceChildren(); page.body.replaceChildren(); page.body.className = 'popped'
    page.title = `${(panel.querySelector('h2 b') ?? panel.querySelector('h2')?.firstChild)?.textContent?.trim() ?? id} · S16 Pro simulator`
    // the page's own style sheets, by their full addresses: the new window has no address of its own to find them from
    for (const sheet of document.querySelectorAll('link[rel=stylesheet], style')) {
      const copy = page.importNode(sheet, true)
      if (sheet.href) copy.href = sheet.href
      page.head.append(copy)
    }
    const slot = document.createComment(`the ${id} panel is in a window of its own`)
    panel.before(slot)
    windows.set(id, { child, slot, style: panel.getAttribute('style') })
    panel.hidden = false; panel.classList.add('out')
    page.body.append(panel)
    if (ways.get(id).kept) { outs.open(id, place); keep() }
    mark(id, true)

    // Chrome takes its address bar out of the height that was asked for: a short card would be cut
    setTimeout(() => { const short = Math.round(place.height / zoom(window)) - child.innerHeight; if (!child.closed && short > 0) child.resizeBy(0, short) }, 200)
    // closed or reloaded: the panel goes back before its window's page is thrown away
    child.addEventListener('pagehide', () => gone(id))
    let settled = null
    child.addEventListener('resize', () => { clearTimeout(settled); settled = setTimeout(() => { if (windows.has(id)) { outs.move(id, where(child)); keep() } }, 300) })
    // the page's keys work here too: each is handed to the page, which leans the rider and holds the buttons
    const held = new Set()
    const hand = event => {
      if (event.target.closest?.('input, select, textarea')) return
      if (event.type === 'keydown') held.add(event.key); else held.delete(event.key)
      const copy = new KeyboardEvent(event.type, { key: event.key, code: event.code, repeat: event.repeat, metaKey: event.metaKey, ctrlKey: event.ctrlKey, altKey: event.altKey, cancelable: true })
      if (!window.dispatchEvent(copy)) event.preventDefault()
    }
    child.addEventListener('keydown', hand); child.addEventListener('keyup', hand)
    // a key still down when the window loses the keyboard would never be let go
    child.addEventListener('blur', () => { for (const key of held) window.dispatchEvent(new KeyboardEvent('keyup', { key })); held.clear() })
    return true
  }

  // Put a panel back where it was in the page, and close its window
  function dock(id) {
    const entry = windows.get(id)
    if (!entry) return
    windows.delete(id)
    if (leaving) { entry.child.close(); return }
    const page = entry.child.document, panel = page.getElementById(id)
    // cards that were opened in this window stay open, in the page
    for (const guest of [...page.body.children]) if (guest !== panel) document.body.append(guest)
    panel?.classList.remove('out')
    const there = entry.slot.ownerDocument === document || [...windows.values()].some(({ child }) => child.document === entry.slot.ownerDocument)
    if (panel) { if (there && entry.slot.isConnected) entry.slot.replaceWith(panel); else document.body.append(panel); if (entry.style === null) panel.removeAttribute('style'); else panel.setAttribute('style', entry.style) }
    else entry.slot.remove()
    entry.child.close()
    outs.dock(id); keep(); mark(id, false)
  }
  // A window was closed by hand, or went without saying so
  function gone(id) { if (!windows.has(id)) return; dock(id); if (!leaving) ways.get(id).gone?.() }

  // Let an element with an id and a heading be opened in a window of its own. kept: its window is offered again at the next
  // visit. gone(): called when its window was closed by hand, after the element is back in the page
  function add(panel, { kept = true, gone } = {}) {
    const heading = panel.querySelector('h2'), close = heading?.querySelector('.close')
    if (!heading) return
    ways.set(panel.id, { kept, gone })
    const button = document.createElement('button')
    button.className = 'pop'; buttons.set(panel.id, button); mark(panel.id, false)
    heading.insertBefore(button, close ?? null)
    button.addEventListener('click', () => { say(null); if (windows.has(panel.id)) dock(panel.id); else pop(panel) })
    close?.addEventListener('click', () => dock(panel.id))             // closing a panel that is out closes its window
  }
  for (const panel of document.querySelectorAll('.panel[id]')) {
    const heading = panel.querySelector('h2')
    if (!heading) continue
    // all but the heading goes into a body of its own, which alone scrolls: the buttons in the heading are always in sight
    const body = document.createElement('div')
    body.className = 'body'; heading.after(body)
    while (body.nextSibling) body.append(body.nextSibling)
    add(panel)
  }
  // the button that opens and closes a panel in the page brings its window to the front instead, while it is out
  document.addEventListener('click', event => {
    const entry = windows.get(event.target.closest?.('[data-panel]')?.dataset.panel)
    if (entry) { event.stopPropagation(); entry.child.focus() }
  }, true)
  // the page closed or loaded again: its windows go with it, and are kept as they are for the next visit
  addEventListener('pagehide', () => {
    for (const [id, { child }] of windows) if (!child.closed) outs.move(id, where(child))
    keep(); leaving = true
    for (const id of [...windows.keys()]) dock(id)
  })
  // a window that went without saying so
  setInterval(() => { for (const [id, { child }] of windows) if (child.closed) gone(id) }, 1000)

  // The windows of the last visit: a browser opens a window only on a click, so they are offered, not opened
  for (const id of outs.waiting) if (!buttons.has(id)) outs.forget(id)
  const nav = document.querySelector('nav')
  if (outs.waiting.length && nav) {
    const offer = document.createElement('span'), again = document.createElement('button'), no = document.createElement('button')
    offer.className = 'restore'; again.className = 'pill'; no.className = 'pill'; no.textContent = '×'; no.title = 'Forget the windows of the last visit'; no.setAttribute('aria-label', no.title)
    const label = () => { const n = outs.waiting.length; if (!n) offer.remove(); else again.textContent = `Restore ${n} window${n > 1 ? 's' : ''}` }
    again.addEventListener('click', () => {
      say(null)
      for (const id of outs.waiting) {
        if (windows.has(id)) { outs.forget(id); continue }
        // a browser may allow one new window for one click: the rest stay on offer
        if (!pop(document.getElementById(id), outs.place(id))) { say('The browser allowed no more windows for this click. Click again for the next, or allow pop-ups for this page.'); break }
      }
      label()
    })
    no.addEventListener('click', () => { for (const id of outs.waiting) outs.forget(id); keep(); label() })
    offer.append(again, no); nav.append(offer); label()
  }

  const find = id => {
    const here = document.getElementById(id)
    if (here) return here
    for (const { child } of windows.values()) { const there = child.document.getElementById(id); if (there) return there }
    return null
  }
  return Object.assign(find, { add, dock, out: id => windows.get(id)?.child })
}
