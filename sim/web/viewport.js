// Which part of the Architecture drawing is in sight, and where a small card goes on it. A view is { x, y, scale }: the
// drawing's point in the stage's top left corner, and how many points of the screen one unit of the drawing takes. The
// stage keeps its size whatever is clicked; only zooming and dragging change the view. Pure functions: drawing.js uses them.

export const NEAREST = 4                             // the most the drawing is enlarged
const GAP = 8

// The whole of a picture [left, top, width, height] in the middle of the stage
export function whole([left, top, wide, high], stage) {
  const scale = Math.min(stage.width / wide, stage.height / high)
  return { x: left + wide / 2 - stage.width / scale / 2, y: top + high / 2 - stage.height / scale / 2, scale }
}

// Where a point of the drawing lies on the stage
export const spot = (view, [x, y]) => [(x - view.x) * view.scale, (y - view.y) * view.scale]

// Nearer (by more than 1) or further away, with the drawing's point under `at` staying there. Never smaller than the whole
export function nearer(view, by, at, picture, stage) {
  const all = whole(picture, stage), scale = Math.min(Math.max(NEAREST, all.scale), view.scale * by)
  if (scale <= all.scale) return all
  return shifted({ x: view.x + at[0] / view.scale - at[0] / scale, y: view.y + at[1] / view.scale - at[1] / scale, scale }, [0, 0], picture, stage)
}

// Moved with the pointer by this much on the stage. The middle of the stage stays on the picture, so that it cannot be lost
export function shifted(view, [dx, dy], [left, top, wide, high], stage) {
  const halfWide = stage.width / view.scale / 2, halfHigh = stage.height / view.scale / 2, within = (v, a, b) => Math.max(a, Math.min(b, v))
  return { x: within(view.x - dx / view.scale, left - halfWide, left + wide - halfWide), y: within(view.y - dy / view.scale, top - halfHigh, top + high - halfHigh), scale: view.scale }
}

// Where a card of this size goes for a box on the stage [left, top, width, height]: beside it, or below or above it,
// and always inside the stage. others: the cards that lie there already { left, top, width, height }: it covers as little
// of them as it can
export function beside([x, y, wide, high], card, stage, others = []) {
  const within = (v, size, room) => Math.max(0, Math.min(Math.max(GAP, v), room - size - GAP))
  const top = within(y, card.height, stage.height), left = within(x, card.width, stage.width)
  const right = x + wide + GAP, before = x - GAP - card.width, below = y + high + GAP, above = y - GAP - card.height, columns = [], rows = []
  if (right + card.width <= stage.width - GAP) columns.push(within(right, card.width, stage.width))
  if (before >= GAP) columns.push(within(before, card.width, stage.width))
  if (below + card.height <= stage.height - GAP) rows.push(within(below, card.height, stage.height))
  if (above >= GAP) rows.push(within(above, card.height, stage.height))
  const places = [...columns.map(v => ({ left: v, top })), ...rows.map(v => ({ left, top: v }))]
  if (!places.length) return { left, top: within(above, card.height, stage.height) }
  // the same sides again, moved along to just past another card
  for (const other of others) {
    for (const v of [other.top + other.height + GAP, other.top - GAP - card.height]) if (v === within(v, card.height, stage.height)) places.push(...columns.map(c => ({ left: c, top: v })))
    for (const v of [other.left + other.width + GAP, other.left - GAP - card.width]) if (v === within(v, card.width, stage.width)) places.push(...rows.map(r => ({ left: v, top: r })))
  }
  // and at the box's height, just past another card, if that does not cover the box: for wide cards side by side
  for (const other of others) for (const v of [other.left + other.width + GAP, other.left - GAP - card.width]) {
    if (v === within(v, card.width, stage.width) && (v >= x + wide || v + card.width <= x)) places.push({ left: v, top })
  }
  const covers = at => others.reduce((sum, o) => sum + Math.max(0, Math.min(at.left + card.width, o.left + o.width) - Math.max(at.left, o.left)) * Math.max(0, Math.min(at.top + card.height, o.top + o.height) - Math.max(at.top, o.top)), 0)
  return places.reduce((best, at) => covers(at) < covers(best) ? at : best)
}
