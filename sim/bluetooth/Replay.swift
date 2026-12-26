// The helper's logic, apart from the radio: the recording of a simulated wheel's messages, what to answer to a phone's
// command, when each recorded message is due, and the queue of pieces on their way to the radio. Tested in test/main.swift.
// It follows what KingSong's controller 2.55 did in the simulator (docs/bluetooth-feasibility.md): nothing is sent until the
// phone asks for the model (command 9B); from then on the status messages come without further asking.
import Foundation

// Hex text, with or without spaces, as bytes. Nothing if it is not hex
func bytes(hex text: String) -> [UInt8]? {
    let digits = Array(text.filter { !$0.isWhitespace })
    guard digits.count % 2 == 0 else { return nil }
    var out: [UInt8] = []
    for i in stride(from: 0, to: digits.count, by: 2) {
        guard let byte = UInt8(String(digits[i...i + 1]), radix: 16) else { return nil }
        out.append(byte)
    }
    return out
}

// Bytes as hex text for the log
func hex(_ bytes: [UInt8]) -> String { bytes.map { String(format: "%02x", $0) }.joined(separator: " ") }

// A message cut into pieces of at most `size` bytes, the most one notification carries
func pieces(_ message: [UInt8], size: Int) -> [[UInt8]] {
    stride(from: 0, to: message.count, by: size).map { Array(message[$0..<min($0 + size, message.count)]) }
}

// The number of a phone's command: 20 bytes that start AA 55, with the number at byte 16. Nothing for anything else
func commandNumber(_ write: [UInt8]) -> UInt8? {
    write.count == 20 && write[0] == 0xAA && write[1] == 0x55 ? write[16] : nil
}

// With --pipe another program is the wheel: each line "send <hex>" on the helper's input is a message for the phone.
// Returns its bytes, or nothing for any other line
func pipeMessage(_ line: String) -> [UInt8]? {
    let parts = line.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: " ", maxSplits: 1)
    guard parts.count == 2, parts[0] == "send", let message = bytes(hex: String(parts[1])), !message.isEmpty else { return nil }
    return message
}

// A line for the other end of the pipe: a word and bytes as hex without spaces
func pipeLine(_ word: String, _ bytes: [UInt8]) -> String { word + " " + bytes.map { String(format: "%02x", $0) }.joined() }

struct BadRecording: Error { let why: String }

// What sim/bluetooth/record.mjs wrote: the answers to single commands, and the status messages of a ride with their times
struct Recording {
    var answers: [UInt8: [UInt8]]            // by command number
    var seconds: Double                      // the ride's length; the messages repeat after it
    var messages: [(Double, [UInt8])]        // seconds into the ride, and the message

    init(answers: [UInt8: [UInt8]], seconds: Double, messages: [(Double, [UInt8])]) {
        self.answers = answers; self.seconds = seconds; self.messages = messages
    }

    // Read the recording file's text
    init(json data: Data) throws {
        guard let top = try JSONSerialization.jsonObject(with: data) as? [String: Any],
              let answers = top["answers"] as? [String: String],
              let seconds = (top["seconds"] as? NSNumber)?.doubleValue, seconds > 0,
              let rows = top["messages"] as? [[Any]], !rows.isEmpty else { throw BadRecording(why: "answers, seconds or messages missing") }
        self.answers = [:]
        for (number, text) in answers {
            guard let n = UInt8(number, radix: 16), let message = bytes(hex: text) else { throw BadRecording(why: "answer \(number)") }
            self.answers[n] = message
        }
        self.seconds = seconds
        self.messages = try rows.map { row in
            guard row.count == 2, let t = (row[0] as? NSNumber)?.doubleValue, let text = row[1] as? String, let message = bytes(hex: text)
            else { throw BadRecording(why: "a message row") }
            return (t, message)
        }
    }
}

// Plays a recording against the clock. Times are seconds on any clock that only goes forward
struct Replay {
    let recording: Recording
    private var began: Double? = nil         // when the ride started, or nil while the wheel is quiet
    private var sentUntil = 0.0              // every message due up to this moment has been given out
    static let stall = 5.0                   // after a pause longer than this, the backlog is skipped

    init(_ recording: Recording) { self.recording = recording }

    var running: Bool { began != nil }

    // Start the status messages, as the model request does. Does nothing if they already run
    mutating func start(at now: Double) { if began == nil { began = now; sentUntil = now } }

    // Stop them, as when the phone has gone
    mutating func stop() { began = nil }

    // A write from the phone. Returns the messages to send back at once. The model request also starts the status messages
    mutating func received(_ write: [UInt8], at now: Double) -> [[UInt8]] {
        guard let number = commandNumber(write), let answer = recording.answers[number] else { return [] }
        if number == 0x9B { start(at: now) }
        return [answer]
    }

    // The recorded messages whose time has come since the last call, in order. The ride repeats for ever
    mutating func due(at now: Double) -> [[UInt8]] {
        guard let began else { return [] }
        if now - sentUntil > Replay.stall { sentUntil = now; return [] }
        var out: [[UInt8]] = []
        var round = ((sentUntil - began) / recording.seconds).rounded(.down)
        while began + round * recording.seconds <= now {
            for (t, message) in recording.messages {
                let at = began + round * recording.seconds + t
                if at > sentUntil && at <= now { out.append(message) }
            }
            round += 1
        }
        sentUntil = now
        return out
    }
}

// Pieces waiting for the radio, in order. The radio takes some and then says "full"; the rest wait for its "ready"
struct Outbox {
    let size: Int                            // the most bytes in one piece
    let most: Int                            // the most pieces to keep waiting
    private var groups: [[[UInt8]]] = []     // one group of pieces for each message
    private var begun = false                // part of the first group has gone: it must not be dropped

    init(size: Int, most: Int = 400) { self.size = size; self.most = most }

    var waiting: Int { groups.reduce(0) { $0 + $1.count } }

    // Queue a message. If too much waits, the oldest whole messages are dropped, never the rest of one that has begun
    mutating func add(_ message: [UInt8]) {
        groups.append(pieces(message, size: size))
        while waiting > most && groups.count > (begun ? 2 : 1) { groups.remove(at: begun ? 1 : 0) }
    }

    // Give pieces to `send` until it says no (false) or none are left. A piece that was refused stays first in line
    mutating func drain(_ send: ([UInt8]) -> Bool) {
        while let piece = groups.first?.first {
            if !send(piece) { return }
            groups[0].removeFirst(); begun = true
            if groups[0].isEmpty { groups.removeFirst(); begun = false }
        }
    }
}
