// The external flash: the separate memory chip on the controller's SPI bus 3, selected by pin A15, where KingSong's program
// keeps its event log and its ride log (docs/controller/reference.md, "The external flash").
//
// Which chip a wheel has is not known. This is one of the common family that takes the commands the program sends, with the
// figures of Winbond's W25Q64JV, 8 MB (its datasheet, revision I: docs/sources.md [170]): the smallest common size that
// holds the highest address the program writes, 600000. The program asks for the identity and never looks at the answer.
//
// It hears the commands the program has: 90 identity, 05 status, 06 write enable, 03 read, 02 program, D8 erase 64 KB, C7 (or
// 60) erase all; and 04 write disable. Others are counted in `unknown` and do nothing. A program turns 1 bits into 0 inside
// one page of 256 bytes; an erase sets FF. Both need write enable just before, start when the select line goes high, and
// keep the chip busy for the datasheet's typical time; meanwhile it hears only 05.
// Simplified: the new contents are there at once and hidden by "busy", so a loss of power in the middle leaves the work
// done, where a real chip would leave it half done. A line nobody drives reads 0. No wear, no protection bits, no power-up time.

const BLOCK = 0x10000, PAGE = 0x100, READ = 3, PROGRAM = 2
// Typical times from the datasheet's table 9.6, in seconds. The longest it allows are 3 ms, 2 s and 100 s
export const TIMES = { program: 0.8e-3, block: 0.15, all: 20 }

export class ExternalFlash {
  selected = false
  bytes = 0; reads = 0; programs = 0; erases = 0       // bytes on the bus while selected; read, program and block-erase commands done
  refused = 0; unknown = 0                             // commands not done: without write enable, while busy or cut short; not in the list
  #blocks                                              // block number -> its bytes; a block that is not here is erased
  #enabled = false; #until = 0                         // the write enable latch, and when the work now in hand ends
  #command = 0; #count = 0; #address = 0; #deaf = false // of the transfer now going on
  #page = new Uint8Array(PAGE); #from = 0

  // clock, hz: the controller chip's. size: bytes. id: what 90 answers. contents: of an earlier life, from contents()
  constructor({ clock, hz, size = 0x800000, id = [0xEF, 0x16], contents = null }) {
    this.clock = clock; this.hz = hz; this.size = size; this.id = id
    this.#blocks = new Map([...contents ?? []].map(([n, bytes]) => [n, bytes.slice()]))
  }

  // A copy of all that is not erased, to give to the next life's chip: [block number, 65,536 bytes] each
  contents() { return [...this.#blocks].map(([n, bytes]) => [n, bytes.slice()]) }

  // Is a program or an erase still going on?
  get busy() { return this.clock.now < this.#until }

  // The byte at an address, without the bus: for the page and the tests
  at(address) { return this.#blocks.get(address >> 16)?.[address & BLOCK - 1] ?? 0xFF }

  // Whether a 64 KB block has never been written since its erase
  blank(block) { return !this.#blocks.has(block) }

  // The select line: low starts a command; high ends it, and starts the work of those that write
  select(level) {
    const selected = level === 0
    if (selected && !this.selected) { this.#count = 0; this.#deaf = false }
    if (!selected && this.selected && this.#count) this.#finish()
    this.selected = selected
  }

  // One byte each way on the bus
  exchange(byte) {
    if (!this.selected) return 0
    this.bytes++
    const n = this.#count++
    if (n === 0) { this.#command = byte; this.#address = 0; this.#deaf = byte !== 5 && this.busy; return 0 }
    if (this.#deaf) return 0
    const command = this.#command
    if (command === 5) return this.busy ? 3 : this.#enabled ? 2 : 0
    if (n <= 3) {
      this.#address = this.#address << 8 | byte
      if (n === 3) { this.#address %= this.size; if (command === READ) this.reads++; if (command === PROGRAM) { this.#page.fill(0xFF); this.#from = this.#address & PAGE - 1 } }
      return 0
    }
    if (command === READ) { const back = this.at(this.#address); this.#address = (this.#address + 1) % this.size; return back }
    if (command === PROGRAM) this.#page[this.#from++ & PAGE - 1] = byte
    if (command === 0x90) return this.id[(this.#address + n) & 1]
    return 0
  }

  // The select line has gone high: do what the command asked
  #finish() {
    const command = this.#command, n = this.#count
    if (this.#deaf) { this.refused++; return }
    switch (command) {
      case 3: case 5: case 0x90: return
      case 6: this.#enabled = true; return
      case 4: this.#enabled = false; return
      case PROGRAM: return this.#work(n > 4, TIMES.program, () => { this.programs++; this.#store() })
      case 0xD8: return this.#work(n === 4, TIMES.block, () => { this.erases++; this.#blocks.delete(this.#address >> 16) })
      case 0xC7: case 0x60: return this.#work(n === 1, TIMES.all, () => { this.erases++; this.#blocks.clear() })
    }
    this.unknown++
  }

  // Work that needs write enable: do it and be busy for its time. whole: whether the command had all its bytes and no more
  #work(whole, time, run) {
    if (!whole || !this.#enabled) { this.refused++; return }
    this.#enabled = false; this.#until = this.clock.now + Math.round(time * this.hz); run()
  }

  // Put the bytes of a program command into their page: only 1 bits can change
  #store() {
    const block = this.#address >> 16, start = this.#address & BLOCK - PAGE
    let bytes = this.#blocks.get(block)
    if (!bytes) this.#blocks.set(block, bytes = new Uint8Array(BLOCK).fill(0xFF))
    for (let i = 0; i < PAGE; i++) bytes[start + i] &= this.#page[i]
  }
}

// Put the chip on a board's SPI bus 3, with its select line on pin A15. The display on the same bus keeps its own place
// (spi3.exchange): the one whose select line is low is heard
export function connect(board, chip) {
  const { spi3, pinsA } = board.machine.parts
  spi3.second = chip
  pinsA.watch(15, level => chip.select(level))
  return chip
}
