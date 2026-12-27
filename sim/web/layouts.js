// The layouts of the Architecture panel's drawing. A layout only says where things lie; what they are, how they are joined and what
// lights them is in architecture.js, once. `old` is the places written there, beside each part and link. `new` puts the inputs along
// the top, the outputs along the bottom, the chips in the middle and the other parts at the sides: its places are here.
//
// In every layout a box lies in the same place whichever display is chosen, and the picture is as large. The display firmware
// brings a second chip into room that is kept for it; the emulated display stands where that chip's program would, and the
// screen it draws on stays where it is. test/architecture.test.js checks each layout in both ways of drawing.
import { PARTS, LINKS, VIEW } from './architecture.js'

// view: left, top, width, height. boxes: id -> the box. marks: a chip's id -> where its marking starts. lines: id -> the side it leaves its first box by and how far
// along, the same for its second box, the bends between, then where its label and its live numbers are written
const NEW = {
  view: [-210, -24, 1716, 614],
  boxes: {
    // along the top: what goes in
    microphone: [-196, 0, 130, 42], button: [366, 0, 116, 44], lift: [496, 0, 116, 44], charger: [626, 0, 140, 44], light: [780, 0, 120, 44], fixed: [914, 0, 120, 44], lean: [1380, 0, 110, 42],
    // along the bottom: what comes out
    leds: [-200, 500, 150, 44], strips: [-27, 500, 150, 44], drawn: [180, 500, 136, 44], picture: [180, 500, 136, 44], headlight: [330, 500, 110, 44], hold: [450, 500, 116, 44], beeper: [576, 500, 110, 44],
    motor: [694, 500, 192, 44], wheel: [960, 493, 150, 58], suspension: [1180, 518, 110, 44],
    // between the two chips, and at the right
    memory: [190, 66, 110, 42], heard: [180, 180, 116, 42], phone: [166, 243, 150, 44], voice: [166, 330, 150, 44],
    pack3: [1090, 179, 150, 44], pack4: [1090, 237, 150, 44], imu: [1090, 303, 150, 42], battery3: [1280, 128, 120, 70], battery4: [1280, 222, 120, 70], join: [1280, 318, 120, 44],
    // the controller's chip: its pins in a column, inputs into the top and outputs out of the bottom
    chip: [396, 110, 604, 328], spi3: [428, 144, 90, 28], serial1: [428, 246, 86, 38], plain: [418, 374, 106, 34], pins: [534, 136, 116, 272],
    converters: [664, 136, 212, 38], program: [664, 186, 200, 66], core: [664, 258, 200, 36], transfers: [664, 300, 96, 32], timer5: [768, 300, 96, 32],
    ram: [664, 338, 36, 26], flash: [704, 338, 44, 26], watchdog: [752, 338, 62, 26], clocks: [818, 338, 46, 26], timer1: [664, 374, 92, 30], timer3: [768, 374, 92, 30],
    serial3: [880, 186, 86, 30], serial4: [880, 244, 86, 30], spi1: [876, 310, 90, 28],
    // the display: its chip, or in the same place the emulated one
    displayChip: [-200, 110, 340, 328], displaySound: [-188, 136, 114, 32], displaySpi: [16, 144, 90, 28], displayProgram: [-141, 180, 200, 66], display: [-141, 180, 200, 66], displayCore: [-141, 252, 200, 36],
    displayTransfers: [-141, 294, 96, 32], displayRest: [-37, 294, 96, 32], displayFlash: [67, 252, 62, 36], displayRam: [67, 294, 62, 32], displayPins: [-190, 370, 130, 28], displayStripTimers: [-4, 368, 104, 32],
  },
  marks: { chip: [471, 312], displayChip: [-31, 347] },
  lines: {
    pressed: { from: ['bottom'], to: ['top', 14 / 116], via: [[424, 70], [548, 70]], readings: [[430, 58, 'start']] },
    lifting: { from: ['bottom', 80 / 116], to: ['top', 42 / 116], readings: [[582, 58, 'start']] },
    port: { from: ['bottom', 20 / 140], to: ['top', 83 / 116], via: [[646, 78], [617, 78]], readings: [[652, 58, 'start'], [652, 70, 'start']] },
    chargeSense: { from: ['bottom', 114 / 140], to: ['top', 76 / 212] },
    daylight: { from: ['bottom', 16 / 120], to: ['top', 132 / 212] },
    levels: { from: ['bottom'], to: ['top', 184 / 212], via: [[974, 78], [848, 78]], label: [980, 60, 'start'] },
    charge3: { from: ['top', 84 / 140], to: ['top'], via: [[710, -11], [1340, -11]], readings: [[1334, 84, 'end']] },
    charge4: { from: ['top', 64 / 140], to: ['right', 48 / 70], via: [[690, -19], [1360, -19], [1360, 104], [1425, 104], [1425, 270]], readings: [[1366, 98, 'start']] },
    leaning: { from: ['bottom'], to: ['right', 12 / 58], via: [[1435, 505]], readings: [[1441, 78, 'start'], [1441, 92, 'start']] },
    sound: { from: ['bottom'], to: ['top'] },
    supply: { from: ['left'], to: ['right'], via: [[1260, 340], [1260, 155]], label: [1150, 150, 'middle'] },
    line1: { from: ['left'], to: ['right'], readings: [[322, 260, 'start']] },
    line3: { from: ['right'], to: ['left'], readings: [[1012, 194, 'start'], [1012, 216, 'start']], arrows: ['→ ', '← '] },
    line4: { from: ['right'], to: ['left'], readings: [[1012, 252, 'start'], [1012, 274, 'start']], arrows: ['→ ', '← '] },
    sensorBus: { from: ['right'], to: ['left'], readings: [[1012, 317, 'start']] },
    displayBus: { from: ['left'], to: ['right'], via: [[100, 158], [100, 213]], readings: [[250, 153, 'middle']] },
    displayWire: { from: ['left'], to: ['right'], readings: [[250, 153, 'middle']] },
    memoryBus: { from: ['top', 22 / 90], to: ['right', 22 / 42], via: [[450, 88]] },
    tap: { from: ['left', 19.5 / 28], to: ['right'], via: [[346, 163.5], [346, 201]] },
    words: { from: ['left'], to: ['top'], via: [[153, 201], [153, 470], [248, 470]] },
    told: { from: ['bottom'], to: ['top'], via: [[-41, 470], [248, 470]], label: [-35, 464, 'start'] },
    voicePins: { from: ['top', 110 / 130], to: ['left', 33.5 / 44], via: [[-80, 363.5]] },
    voiceTold: { from: ['bottom', 161 / 200], to: ['left', 21 / 44], via: [[20, 351]] },
    dots: { from: ['bottom'], to: ['top'], label: [-119, 478, 'start'] },
    pulses: { from: ['bottom'], to: ['top', 75 / 150], label: [54, 478, 'start'] },
    lit: { from: ['bottom'], to: ['bottom'], via: [[-125, 566], [248, 566]], label: [-119, 562, 'start'] },
    colours: { from: ['right'], to: ['left'], label: [150, 516, 'middle'] },
    holding: { from: ['bottom', 19 / 116], to: ['top', 103 / 116], readings: [[547, 488, 'end']] },
    beeping: { from: ['bottom', 97 / 116], to: ['top'] },
    lamp: { from: ['bottom'], to: ['top'], via: [[471, 463], [385, 463]], readings: [[391, 490, 'start']] },
    pwm: { from: ['bottom', 40 / 92], to: ['top', 10 / 192], label: [710, 470, 'start'] },
    hall: { from: ['top', 92 / 192], to: ['bottom', 18 / 92], label: [792, 470, 'start'] },
    phases: { from: ['top', 176 / 192], to: ['bottom', 206 / 212], label: [876, 470, 'start'] },
    torque: { from: ['right'], to: ['left'], label: [923, 516, 'middle'], readings: [[923, 537, 'middle']] },
    road: { from: ['right', 47 / 58], to: ['left'], label: [1145, 535, 'middle'] },
    motion: { from: ['top', 140 / 150], to: ['bottom', 10 / 150], label: [1106, 420, 'start'] },
    current3: { from: ['right', 32 / 70], to: ['right'], via: [[1415, 160], [1415, 340]] },
    current4: { from: ['bottom'], to: ['top'] },
    current: { from: ['bottom'], to: ['bottom'], via: [[1340, 578], [790, 578]], label: [1346, 400, 'start'], readings: [[1346, 414, 'start']] },
    reported3: { from: ['left', 62 / 70], to: ['right', 11 / 44] },
    reported4: { from: ['left', 37 / 70], to: ['right'] },
  },
}

// Parts and links with these places. A link knows the two parts it joins, as they lie here
function arrange({ view, boxes, marks, lines }) {
  const parts = PARTS.map(part => ({ ...part, box: boxes[part.id], ...marks[part.id] && { label: marks[part.id] } })), at = new Map(parts.map(part => [part.id, part]))
  return { view, parts, links: LINKS.map(link => {
    const { from, to, via, label, readings, arrows } = lines[link.id], ends = [at.get(link.from[0]), at.get(link.to[0])]
    return { ...link, from: [link.from[0], ...from], to: [link.to[0], ...to], via, joins: ends, ...link.label && { label: [label[0], label[1], link.label[2], label[2]] },
      ...link.readings && { readings: link.readings.map((what, k) => ({ ...what, at: readings[k], ...arrows && { before: arrows[k] } })) } }
  }) }
}

export const LAYOUTS = { new: arrange(NEW), old: { view: VIEW, parts: PARTS, links: LINKS } }
export const START = 'new'                           // the one that is shown until the person chooses
