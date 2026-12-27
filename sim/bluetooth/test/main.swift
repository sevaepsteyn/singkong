// Tests for Pipe.swift: the lines the helper speaks with the wheel's program, and how it cuts and queues messages.
// No radio is used. Run: sim/bluetooth/run.sh test
import Foundation

var failed = 0, passed = 0
// Compare two values and say which check it was
func check<T: Equatable>(_ name: String, _ got: T, _ want: T) {
    if got == want { passed += 1 } else { failed += 1; print("FAILED \(name): got \(got), want \(want)") }
}
// A phone's 20-byte command with nothing in it but its number
func command(_ n: UInt8) -> [UInt8] { [0xAA, 0x55] + [UInt8](repeating: 0, count: 14) + [n, 0x14, 0x5A, 0x5A] }

// A message longer than one notification carries
let long = [UInt8](0..<45)

// Hex text to bytes and back
check("hex to bytes", bytes(hex: "aa5500ff"), [0xAA, 0x55, 0x00, 0xFF])
check("odd hex is nothing", bytes(hex: "aa5"), nil)
check("bytes to hex", hex([0xAA, 0x05]), "aa 05")

// Cutting a message into pieces a notification can carry
check("short message is one piece", pieces([1, 2, 3], size: 20), [[1, 2, 3]])
check("45 bytes in 20s", pieces(long, size: 20).map(\.count), [20, 20, 5])
check("pieces join to the message", Array(pieces(long, size: 20).joined()), long)
check("exactly 20", pieces([UInt8](repeating: 7, count: 20), size: 20).count, 1)

// What a write from the phone is
check("command number", commandNumber(command(0x9B)), 0x9B)
check("too short is no command", commandNumber([0xAA, 0x55, 0x9B]), nil)
check("wrong start is no command", commandNumber([0x55, 0xAA] + command(0x9B).dropFirst(2)), nil)

// The queue to the radio: pieces go out in order, and wait when the radio is full
var box = Outbox(size: 20)
box.add([9]); box.add(long)
check("four pieces wait", box.waiting, 4)
var sent: [[UInt8]] = []
var room = 2
box.drain { piece in if room == 0 { return false }; room -= 1; sent.append(piece); return true }
check("two went, the radio is full", sent.map(\.count), [1, 20])
check("two still wait", box.waiting, 2)
room = 5
box.drain { piece in sent.append(piece); return true }
check("the rest went, in order", Array(sent.joined()), [9] + long)
check("none wait", box.waiting, 0)
// A queue that nobody empties does not grow for ever: the oldest whole messages are dropped
var full = Outbox(size: 20, most: 3)
for n in 1...5 { full.add([UInt8(n)]) }
check("only the newest three wait", full.waiting, 3)
var kept: [[UInt8]] = []
full.drain { kept.append($0); return true }
check("the newest three", kept, [[3], [4], [5]])

// The lines a program on the other end of the pipe gives the helper
check("a line to send", pipeMessage("send aa5501"), [0xAA, 0x55, 0x01])
check("with spaces and a line end", pipeMessage("send aa 55 01\r"), [0xAA, 0x55, 0x01])
check("another word is nothing", pipeMessage("stop aa55"), nil)
check("bad hex is nothing", pipeMessage("send aa5"), nil)
check("nothing to send is nothing", pipeMessage("send "), nil)
check("a line for the other end", pipeLine("write", [0xAA, 0x05]), "write aa05")

print("\(passed) passed, \(failed) failed")
exit(failed == 0 ? 0 : 1)
