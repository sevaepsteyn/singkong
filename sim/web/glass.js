// The glass of the panels: one sheet that blurs the moving picture, cut to the shape of all the open panels. A blur for
// each panel and button costs the graphics card far more than one for all of them (docs/simulator.md, "What limits the drawing").
// The sheet lies under the panels, so it cannot blur one panel behind another: a panel over another gets the class
// `over`, for which the style sheet has a nearly solid ground.

const CORNER = 22                                    // the panels' rounded corners [px], as in style.css

// The outline of these boxes { left, top, width, height } as one SVG path of rounded rectangles
export const outline = (boxes, corner = CORNER) => boxes.map(({ left, top, width, height }) => {
  const r = Math.min(corner, width / 2, height / 2), w = width - 2 * r, h = height - 2 * r, turn = (x, y) => `a${r} ${r} 0 0 1 ${x} ${y}`
  return `M${left + r} ${top}h${w}${turn(r, r)}v${h}${turn(-r, r)}h${-w}${turn(-r, -r)}v${h && -h}${turn(r, -r)}z`
}).join('')

// For each box, in the order they are drawn: whether it lies over one drawn before it
export const covering = boxes => boxes.map((a, k) => boxes.slice(0, k).some(b =>
  a.left < b.left + b.width && b.left < a.left + a.width && a.top < b.top + b.height && b.top < a.top + a.height))

// Put the sheet on the page and keep it cut to the open panels: when one is opened, closed, moved, resized, or goes to
// a window of its own and back. Nothing is measured while nothing changes
export function glaze(page = document) {
  const panels = [...page.querySelectorAll('.panel')], sheet = page.createElement('div')
  sheet.id = 'glass'; page.querySelector('header').before(sheet)
  const cut = () => {                                // in the order they are drawn: panels.js raises the one touched last
    const open = panels.filter(panel => panel.ownerDocument === page && !panel.hidden).sort((a, b) => a.style.zIndex - b.style.zIndex), boxes = open.map(panel => panel.getBoundingClientRect()), over = covering(boxes)
    for (const panel of panels) panel.classList.toggle('over', over[open.indexOf(panel)] ?? false)
    sheet.hidden = !open.length; sheet.style.clipPath = `path("${outline(boxes)}")`
  }
  const moved = new MutationObserver(cut), sized = new ResizeObserver(cut)
  moved.observe(page.body, { childList: true })
  for (const panel of panels) { moved.observe(panel, { attributes: true, attributeFilter: ['style', 'hidden'] }); sized.observe(panel) }
  addEventListener('resize', cut); cut()
}
