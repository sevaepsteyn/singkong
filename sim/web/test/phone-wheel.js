// For the tests of the phone's link: KingSong's controller 2.55 on a board with a display and a phone near it
import { files } from '../../engine/test/versions.js'
import { prepared } from '../../engine/test/jobs.js'
import { Board } from '../../engine/board.js'
import { Display, connect } from '../../engine/display.js'
import { Phone } from '../phone.js'
import { take } from '../settings.js'

export const file = files.find(f => f.includes('_v255')), skip = !file && 'needs the controller files'

// A wheel standing upright and switched on, with a phone near it. Without a motor, as it only has to answer
export function wheel(phone = new Phone(), flash = prepared(file).flash, display = new Display()) {
  const board = new Board(flash), known = {}, kinds = []
  connect(board, display); phone.attach(board); board.hall(1, 0, 1)
  const run = seconds => { for (let i = 0; i < Math.round(seconds / 0.02); i++) { board.run(0.02); for (const m of phone.step()) { kinds.push(m[16]); Object.assign(known, take(m)) } } }
  board.button(true); run(1.5); board.button(false); run(2.5)
  return { board, phone, known, kinds, run, read: (a, n = 2) => n === 1 ? board.machine.core.read8(a) : board.machine.core.read16(a) }
}
