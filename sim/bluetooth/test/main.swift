// Tests for Replay.swift: what the helper answers, when it sends the recorded messages, and how it cuts and queues them.
// No radio is used. Run: sim/bluetooth/run.sh test
import Foundation

var failed = 0, passed = 0
// Compare two values and say which check it was
func check<T: Equatable>(_ name: String, _ got: T, _ want: T) {
    if got == want { passed += 1 } else { failed += 1; print("FAILED \(name): got \(got), want \(want)") }
}
// A phone's 20-byte command with nothing in it but its number
func command(_ n: UInt8) -> [UInt8] { [0xAA, 0x55] + [UInt8](repeating: 0, count: 14) + [n, 0x14, 0x5A, 0x5A] }

// A small recording made by hand: two seconds, three messages, one of them long
let long = [UInt8](0..<45)
let small = Recording(answers: [0x9B: [0xAA, 0x55, 0xBB], 0x63: [0xAA, 0x55, 0xB3]], seconds: 2,
                      messages: [(0.5, [1]), (1.0, long), (1.5, [3])])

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

// Nothing is sent before the phone has asked, as with the controller
var replay = Replay(small)
check("quiet before a command", replay.due(at: 10).count, 0)
check("serial number request: its answer", replay.received(command(0x63), at: 10), [[0xAA, 0x55, 0xB3]])
check("which does not start the messages", replay.due(at: 20).count, 0)
check("an unknown command: no answer", replay.received(command(0x88), at: 20), [])
check("a broken write: no answer", replay.received([1, 2, 3], at: 20), [])

// The model request answers and starts the messages, at the recording's own times, round and round
check("model request: its answer", replay.received(command(0x9B), at: 100), [[0xAA, 0x55, 0xBB]])
check("running", replay.running, true)
check("nothing yet at 0.4 s", replay.due(at: 100.4), [])
check("first message at 0.5 s", replay.due(at: 100.5), [[1]])
check("not twice", replay.due(at: 100.6), [])
check("two at once when late", replay.due(at: 101.7), [long, [3]])
check("second round", replay.due(at: 102.6), [[1]])
check("third round, after a round with every message", replay.due(at: 104.6), [long, [3], [1]])
// After a long stall it does not send the backlog: it picks up where the recording is now
check("after a stall", replay.due(at: 200.2), [])
check("and goes on", replay.due(at: 201.1), [[1], long])
// A second model request answers again and does not restart the ride
check("asked again", replay.received(command(0x9B), at: 201.2), [[0xAA, 0x55, 0xBB]])
check("goes on as before", replay.due(at: 201.6), [[3]])
// Starting without being asked, for apps that wait for the wheel to speak first
var unasked = Replay(small)
unasked.start(at: 5)
check("started by hand", unasked.due(at: 5.5), [[1]])
unasked.stop()
check("stopped", unasked.due(at: 9).count, 0)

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

// The recording file: text to a recording
let text = #"{"about":{"version":255},"answers":{"9b":"aa55bb","63":"aa55b3"},"seconds":2,"messages":[[0.5,"01"],[1.5,"0203"]]}"#
let read = try! Recording(json: Data(text.utf8))
check("answers read", read.answers[0x9B], [0xAA, 0x55, 0xBB])
check("seconds read", read.seconds, 2)
check("messages read", read.messages.map(\.1), [[1], [2, 3]])
check("times read", read.messages.map(\.0), [0.5, 1.5])
check("a file without messages is refused", (try? Recording(json: Data(#"{"answers":{},"seconds":2}"#.utf8))) == nil, true)

// The real recording, if it is there (the argument is its path): made by the simulator, so check its shape
if CommandLine.arguments.count > 1, let data = FileManager.default.contents(atPath: CommandLine.arguments[1]) {
    let real = try! Recording(json: data)
    check("recording: answer to 9B is the model message", real.answers[0x9B].map { [$0.count, Int($0[16])] }, [20, 0xBB])
    check("recording: answer to 63 is the serial number message", real.answers[0x63].map { [$0.count, Int($0[16])] }, [20, 0xB3])
    check("recording: every message starts AA 55", real.messages.allSatisfy { $0.1.starts(with: [0xAA, 0x55]) }, true)
    check("recording: lengths are 20, 71 or 103", Set(real.messages.map(\.1.count)).isSubset(of: [20, 71, 103]), true)
    check("recording: times rise and stay inside", zip(real.messages, real.messages.dropFirst()).allSatisfy { $0.0 < $1.0 } && real.messages.last!.0 < real.seconds, true)
    let speeds = real.messages.filter { $0.1.count == 20 && $0.1[16] == 0xA9 }.map { Int($0.1[4]) | Int($0.1[5]) << 8 }
    check("recording: the wheel moves", speeds.max()! > 500, true)
}

// The lines a program on the other end of the pipe gives the helper (--pipe)
check("a line to send", pipeMessage("send aa5501"), [0xAA, 0x55, 0x01])
check("with spaces and a line end", pipeMessage("send aa 55 01\r"), [0xAA, 0x55, 0x01])
check("another word is nothing", pipeMessage("stop aa55"), nil)
check("bad hex is nothing", pipeMessage("send aa5"), nil)
check("nothing to send is nothing", pipeMessage("send "), nil)
check("a line for the other end", pipeLine("write", [0xAA, 0x05]), "write aa05")

print("\(passed) passed, \(failed) failed")
exit(failed == 0 ? 0 : 1)
