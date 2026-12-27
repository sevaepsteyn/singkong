// The idle loop of KingSong's battery program, taken in one go. The program never waits for an interrupt: when no task has work it goes
// round a loop of 84 instructions, 285,000 times a second, that looks at a few flags and serves the watchdog. That is nearly all
// it does, and nearly all that a pack would cost.
// The loop is not looked for by its address or its instructions, but by what it does. Each time the watchdog is served, the
// processor's registers are compared with those of the time before. A round is known to change nothing when
//   the registers and flags are the same after it, as many instructions later as the round before,
//   the program used no register of the chip in it but the watchdog's,
//   the transfer controller, which changes RAM without an interrupt, moved nothing meanwhile, and
//   the whole of RAM was the same after it: this is looked at once for a loop with these registers, as it takes long.
// Then every further round does the same, until an interrupt comes, and that only comes with an event of the clock. So the machine
// may pass as many whole rounds as fit before the next event (machine.spin()). The watchdog is served in the rounds on either side.
// What rests on trust: that a loop with the same registers, the same length and the same single use of the chip, once seen
// to leave RAM alone, does so the next time too. The tests compare runs with and without this, to the last byte.

const SIZE = 0x8000              // bytes of RAM the chip has

export class Idle {
  on = true                      // false: every round is run, to compare
  uses = 0                       // uses of the chip's registers since the watchdog was last served
  proofs = 0                     // how often RAM was compared
  #machine
  #last = 0; #length = 0; #moves = 0                 // the last time the watchdog was served: when, how long after the time before, and the transfers made by then
  #state = new Uint32Array(20)   // the registers and flags then
  #known = new Uint32Array(20); #round = 0           // those of the loop that was proved to change nothing, and its length; 0 if none
  #ram; #before = new Uint32Array(SIZE >> 2); #held = false                          // RAM; a copy, while a round is being proved
  #rest = 0                      // times to wait before another try, after a round that did change RAM

  // moves(): how many transfers were made so far
  constructor(machine, moves) {
    this.#machine = machine; this.moves = moves
    const { bus, core: { ram } } = machine, before = bus.before
    this.#ram = new Uint32Array(ram.buffer, ram.byteOffset, SIZE >> 2)
    bus.before = () => { this.uses++; before() }
  }

  // Note the registers and flags. Returns whether they are as they were the last time
  #same() {
    const { core } = this.#machine, { r } = core, state = this.#state
    let same = true
    for (let i = 0; i < 15; i++) if (state[i] !== r[i] >>> 0) { state[i] = r[i]; same = false }
    const flags = core.n << 4 | core.z << 3 | core.c << 2 | core.v << 1 | core.primask
    if (state[15] !== flags) { state[15] = flags; same = false }
    return same
  }

  // Are the registers those of the loop that was proved?
  #proved() { for (let i = 0; i < 16; i++) if (this.#state[i] !== this.#known[i]) return false; return true }

  // Has RAM changed since the copy was taken?
  #changed() { const ram = this.#ram, before = this.#before; for (let i = 0; i < ram.length; i++) if (ram[i] !== before[i]) return true; return false }

  // The program is serving the watchdog now
  served() {
    if (!this.on) return
    const { core } = this.#machine, length = core.steps - this.#last, before = this.#length, moves = this.moves()
    const same = this.#same() && this.uses === 1 && moves === this.#moves
    this.#last = core.steps; this.#length = length; this.uses = 0; this.#moves = moves
    if (same && length === this.#round && this.#proved()) { this.#machine.spin(length); return }
    if (!same || length !== before) { this.#held = false; return }                   // two rounds alike are needed before a proof is worth trying
    if (this.#rest > 0) { this.#rest--; return }
    if (!this.#held) { this.#before.set(this.#ram); this.#held = true; return }
    this.#held = false; this.proofs++
    if (this.#changed()) { this.#rest = 1000; return }
    this.#known.set(this.#state); this.#round = length; this.#machine.spin(length)
  }
}
