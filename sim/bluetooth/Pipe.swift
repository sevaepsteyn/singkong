// The helper's logic, apart from the radio: the lines it speaks with the program that is the wheel (live.mjs or page.mjs),
// cutting a message into pieces, and the queue of pieces on their way to the radio. Tested in test/main.swift.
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

// Each line "send <hex>" on the helper's input is a message for the phone.
// Returns its bytes, or nothing for any other line
func pipeMessage(_ line: String) -> [UInt8]? {
    let parts = line.trimmingCharacters(in: .whitespacesAndNewlines).split(separator: " ", maxSplits: 1)
    guard parts.count == 2, parts[0] == "send", let message = bytes(hex: String(parts[1])), !message.isEmpty else { return nil }
    return message
}

// A line for the other end of the pipe: a word and bytes as hex without spaces
func pipeLine(_ word: String, _ bytes: [UInt8]) -> String { word + " " + bytes.map { String(format: "%02x", $0) }.joined() }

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
