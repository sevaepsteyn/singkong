// Which instructions a Cortex-M0+ has: the kind of processor the battery's chip has. The core (core.js) knows the Cortex-M3's
// instructions; those of the Cortex-M0+ are a part of them and do the same. Made as a small processor (new Core(bus,
// { small: true })), the core refuses every other one, as the real one would with a fault.
// From ARM's Cortex-M0+ Devices Generic User Guide (docs/sources.md [63]), table 3-1. Checked against the names Capstone
// gives to random codes (sim/fuzz.py, test/fuzz.test.js), but for the special registers, barriers and hints: those have tests by hand.

// The special registers an instruction may name: the flags and handler number in their combinations, the two stack
// pointers, PRIMASK (16) and CONTROL (20). Not BASEPRI and FAULTMASK, which a Cortex-M3 has besides
const special = n => n < 4 || (n >= 5 && n <= 9) || n === 16 || n === 20

// Does a Cortex-M0+ have this instruction? hw1: its first half; hw2: the second, of an instruction of 32 bits
export function small(hw1, hw2) {
  if (hw1 >= 0xE800) {
    if ((hw1 & 0xF800) !== 0xF000) return false
    if ((hw2 & 0xD000) === 0xD000) return true                                     // the call
    if ((hw1 & 0xFFF0) === 0xF380) return (hw2 & 0xFF00) === 0x8800 && special(hw2 & 0xFF)
    if (hw1 === 0xF3EF) return (hw2 & 0xF000) === 0x8000 && special(hw2 & 0xFF)
    return hw1 === 0xF3BF && (hw2 & 0xFFC0) === 0x8F40 && (hw2 & 0x30) !== 0x30   // the three barriers
  }
  switch (hw1 >> 8) {
    case 0x47: return (hw1 & 7) === 0
    case 0xB1: case 0xB3: case 0xB9: case 0xBB: return false                       // compare with zero and branch
    case 0xB6: return (hw1 & 0xEF) === 0x62                                        // interrupts off or on, by PRIMASK only
    case 0xBF: return (hw1 & 15) === 0                                             // a hint, but no conditional group
  }
  return true                                                                      // what no processor has, the core refuses itself
}
