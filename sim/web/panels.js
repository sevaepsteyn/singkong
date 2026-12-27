// The page's panels: opened and closed from the buttons, dragged by the heading, and kept in the window. A panel is a
// heading, with its × and its pop-out arrow, and a body (windows.js puts the rest of the panel in it); only the body
// scrolls, so the two buttons are in sight at any size. A panel opens below the header as high as that is now, and ends
// above the strip at the bottom that has the notices and the wheel's own buttons (a panel with data-foot ends that many px above the
// window's bottom instead: the Display panel, which is open from the start in the bottom right corner).

export const HEADING = 110                           // as much of a panel as is always inside the window: its heading and a bit of the body
const EDGE = 8                                       // between a panel and the window's edge, or the header

// Where a panel lies: { left, top, most: the tallest it may be }. own: the place it is meant for and its size with all of
// its body { left, top, width, height }. room: the window's size. head: where the page's header ends, foot: how
// high the notices' strip is. moved: somebody dragged it, so it may lie over the header and the strip
export function lie(own, { room, head, foot, moved = false }) {
  const left = Math.max(0, Math.min(Math.max(EDGE, own.left), room.width - own.width - EDGE)), lowest = Math.max(0, room.height - HEADING - EDGE)
  // in a small window the header takes so much that a panel has to lie over the end of it
  const first = Math.min(head + EDGE, Math.round(room.height * 0.45), lowest), end = Math.max(room.height - foot, first + HEADING)
  // dragged, it stops at the window's bottom edge as it does at the sides, and keeps its height: no taller than it may be where it opens
  if (moved) { const tall = Math.min(own.height, end - first), top = Math.min(Math.max(EDGE, own.top), Math.max(EDGE, room.height - tall - EDGE), lowest); return { left, top, most: Math.min(Math.max(tall, HEADING), room.height - top - EDGE) } }
  const top = Math.min(Math.max(own.top, first), Math.max(first, end - own.height))
  return { left, top, most: end - top }
}

// Set up every panel that has a button in the page. $: finds an element by its id, in the page or in a window (windows.js)
export function panels($) {
  const header = document.querySelector('header'), notes = $('notes'), homes = new Map(), moved = new Map(), all = []
  // The panel that was opened or touched last lies over the others, so that a small one is not lost under a large one
  let front = 0
  const raise = panel => { if (Number(panel.style.zIndex) !== front || !front) panel.style.zIndex = ++front }
  const open = new Set()                             // the panels in sight: any code of the page may open one, and then it is raised here
  // Put a panel where it belongs now. Not one in a window of its own: that fills its window
  const settle = panel => {
    if (panel.hidden || panel.ownerDocument !== document) { open.delete(panel); return }
    if (!open.has(panel)) { open.add(panel); raise(panel) }
    const by = moved.get(panel), body = panel.querySelector('.body')
    if (!by) Object.assign(panel.style, homes.get(panel))
    const box = panel.getBoundingClientRect(), height = panel.offsetHeight - body.clientHeight + body.scrollHeight
    const own = { left: by?.left ?? box.left, top: by?.top ?? box.top, width: box.width, height }
    // the header ends with the lower of its two halves. The strip holds the speaker, the wheel's buttons and the notices, which can take more than one line
    const head = Math.max(...[...header.children].map(part => part.getBoundingClientRect().bottom))
    const { left, top, most } = lie(own, { room: { width: innerWidth, height: innerHeight }, head, foot: panel.dataset.foot ? Number(panel.dataset.foot) : Math.max(62, innerHeight - notes.getBoundingClientRect().top + EDGE), moved: Boolean(by) })
    Object.assign(panel.style, { left: `${left}px`, right: 'auto', top: `${top}px`, transform: 'none', maxHeight: `${most}px` })
  }
  const again = () => all.forEach(settle)
  // A size changed: settle the panels it concerns, but in the next picture and not inside the observer's own call. Settling there
  // changes a panel's height again, and the browser then logs "ResizeObserver loop completed with undelivered notifications"
  const due = new Set()
  let asked = false
  const later = panel => { due.add(panel); if (!asked) { asked = true; requestAnimationFrame(() => { asked = false; const now = due.has(null) ? all : [...due]; due.clear(); now.forEach(settle) }) } }
  const sizes = new ResizeObserver(entries => { for (const { target } of entries) later(target.closest('.panel')) })       // null: the header or the strip, which concerns every panel
  for (const button of document.querySelectorAll('[data-panel]')) {
    const panel = $(button.dataset.panel), mark = () => button.classList.toggle('on', !panel.hidden), heading = panel.querySelector('h2')
    const { left, right, top, transform } = panel.style
    homes.set(panel, { left, right, top, transform }); all.push(panel)
    button.addEventListener('click', () => { panel.hidden = !panel.hidden; mark(); settle(panel) })
    panel.addEventListener('pointerdown', () => raise(panel))
    panel.querySelector('.close').addEventListener('click', () => { panel.hidden = true; mark() })
    mark()
    heading.addEventListener('pointerdown', down => {
      if (down.target.closest('button') || panel.ownerDocument !== document) return      // not from a button, and not in a window of its own
      const box = panel.getBoundingClientRect(), dx = down.clientX - box.left, dy = down.clientY - box.top
      const move = e => { moved.set(panel, { left: e.clientX - dx, top: e.clientY - dy }); settle(panel) }
      heading.setPointerCapture(down.pointerId)
      heading.addEventListener('pointermove', move)
      for (const end of ['pointerup', 'pointercancel']) heading.addEventListener(end, () => heading.removeEventListener('pointermove', move), { once: true })
    })
    sizes.observe(panel); for (const part of panel.querySelector('.body').children) sizes.observe(part)       // what grows in a body that is cut off is not seen from outside
  }
  for (const part of header.children) sizes.observe(part)
  sizes.observe(notes); addEventListener('resize', again)
}
