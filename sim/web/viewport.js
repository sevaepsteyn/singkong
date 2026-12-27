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
// and always inside the stage
export function beside([x, y, wide, high], card, stage) {
  const within = (v, size, room) => Math.max(0, Math.min(Math.max(GAP, v), room - size - GAP))
  const top = within(y, card.height, stage.height), left = within(x, card.width, stage.width)
  if (x + wide + GAP + card.width <= stage.width - GAP) return { left: within(x + wide + GAP, card.width, stage.width), top }
  if (x - GAP - card.width >= GAP) return { left: within(x - GAP - card.width, card.width, stage.width), top }
  if (y + high + GAP + card.height <= stage.height - GAP) return { left, top: y + high + GAP }
  return { left, top: within(y - GAP - card.height, card.height, stage.height) }
}
