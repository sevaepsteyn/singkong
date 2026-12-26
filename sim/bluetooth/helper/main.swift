// The radio for a simulated wheel: makes this Mac a Bluetooth device with the wheel's service (FFE0) and characteristic
// (FFE1), and replays messages that KingSong's controller program sent in the simulator (recording.json). An experiment:
// docs/bluetooth-feasibility.md says what it is for and how to use it. It talks to nothing but the phone that connects.
//   sim/bluetooth/run.sh start [--name KSN-S16P-SIM] [--unasked] [--piece 20] [--seconds N]
//   build/wheel --check        only says whether macOS lets this program use Bluetooth; uses no Bluetooth
// --unasked   start the status messages when a phone switches notifications on, without waiting for its model request
// --piece N   the most bytes in one notification (20, as a phone that has not asked for more would get)
// --seconds N stop by itself after this long
import CoreBluetooth
import Foundation

setlinebuf(stdout)
let began = ProcessInfo.processInfo.systemUptime
// Seconds on a clock that only goes forward
func now() -> Double { ProcessInfo.processInfo.systemUptime }
// One line of the log, with the seconds since the start
func say(_ text: String) { print(String(format: "%8.3f  ", now() - began) + text) }

// The value after an option, or nothing
func option(_ name: String) -> String? {
    let args = CommandLine.arguments
    guard let i = args.firstIndex(of: name), i + 1 < args.count else { return nil }
    return args[i + 1]
}

// What macOS says about this program and Bluetooth, in words
func permission() -> String {
    switch CBPeripheralManager.authorization {
    case .allowedAlways: return "allowed"
    case .denied: return "denied"
    case .restricted: return "restricted"
    case .notDetermined: return "not asked yet"
    @unknown default: return "unknown"
    }
}

if CommandLine.arguments.contains("--check") { print("Bluetooth permission: \(permission())"); exit(0) }

guard let path = option("--recording"), let data = FileManager.default.contents(atPath: path), let recording = try? Recording(json: data) else {
    print("needs --recording with the path of recording.json (made by: node sim/bluetooth/record.mjs)"); exit(2)
}
let name = option("--name") ?? "KSN-S16P-SIM"
let unasked = CommandLine.arguments.contains("--unasked")
let pieceSize = max(1, Int(option("--piece") ?? "") ?? 20)
let service = CBUUID(string: "FFE0"), characteristicID = CBUUID(string: "FFE1")

// The Bluetooth device: offers the service, takes the phone's writes, sends the answers and the recorded messages
final class Wheel: NSObject, CBPeripheralManagerDelegate {
    var manager: CBPeripheralManager!
    var characteristic: CBMutableCharacteristic!
    var replay: Replay
    var outbox = Outbox(size: pieceSize)
    var subscribers = 0
    var sent = 0, lastReport = 0.0

    init(_ recording: Recording) { replay = Replay(recording) }

    // Start: macOS may ask the user here whether the program may use Bluetooth
    func begin() { manager = CBPeripheralManager(delegate: self, queue: .main) }

    // The radio's state changed: when it is on, publish the service
    func peripheralManagerDidUpdateState(_ peripheral: CBPeripheralManager) {
        switch peripheral.state {
        case .poweredOn:
            say("Bluetooth is on (permission: \(permission())). Publishing service FFE0")
            characteristic = CBMutableCharacteristic(type: characteristicID, properties: [.read, .write, .writeWithoutResponse, .notify],
                                                     value: nil, permissions: [.readable, .writeable])
            let wheel = CBMutableService(type: service, primary: true)
            wheel.characteristics = [characteristic]
            peripheral.add(wheel)
        case .unauthorized:
            say("macOS does not let this program use Bluetooth (permission: \(permission())).")
            say("The owner must allow it: System Settings, Privacy & Security, Bluetooth: the terminal or app this was started from.")
            exit(3)
        case .poweredOff: say("Bluetooth is switched off on this Mac. Waiting for it to be switched on")
        case .unsupported: say("This Mac's Bluetooth cannot act as a device"); exit(4)
        default: say("Bluetooth state \(peripheral.state.rawValue) (permission: \(permission())). Waiting")
        }
    }

    // The service is in place: advertise the name and the service
    func peripheralManager(_ peripheral: CBPeripheralManager, didAdd service: CBService, error: Error?) {
        if let error { say("could not publish the service: \(error.localizedDescription)"); exit(5) }
        peripheral.startAdvertising([CBAdvertisementDataLocalNameKey: name, CBAdvertisementDataServiceUUIDsKey: [service.uuid]])
    }

    // Advertising has started, or failed
    func peripheralManagerDidStartAdvertising(_ peripheral: CBPeripheralManager, error: Error?) {
        if let error { say("could not advertise: \(error.localizedDescription)"); exit(5) }
        say("Advertising as \"\(name)\" with service FFE0, characteristic FFE1 (read, write, write without response, notify)")
        say("Status messages start \(unasked ? "when a phone switches notifications on" : "when a phone sends the model request (9B), as on the controller")). Ctrl-C stops")
    }

    // A phone switched notifications on
    func peripheralManager(_ peripheral: CBPeripheralManager, central: CBCentral, didSubscribeTo characteristic: CBCharacteristic) {
        subscribers += 1
        say("A phone switched notifications on: \(central.identifier), takes up to \(central.maximumUpdateValueLength) bytes in one")
        if unasked { replay.start(at: now()); say("Status messages started, unasked") }
    }

    // A phone switched notifications off, or went away
    func peripheralManager(_ peripheral: CBPeripheralManager, central: CBCentral, didUnsubscribeFrom characteristic: CBCharacteristic) {
        subscribers = max(0, subscribers - 1)
        say("A phone switched notifications off or left: \(central.identifier). \(sent) bytes were sent")
        if subscribers == 0 { replay.stop(); outbox = Outbox(size: pieceSize) }
    }

    // A phone read the characteristic: a wheel has nothing to give that way
    func peripheralManager(_ peripheral: CBPeripheralManager, didReceiveRead request: CBATTRequest) {
        say("A phone read FFE1: answered with nothing")
        request.value = Data()
        peripheral.respond(to: request, withResult: .success)
    }

    // A phone wrote: log it, answer as the recording says, and start the status messages on a model request
    func peripheralManager(_ peripheral: CBPeripheralManager, didReceiveWrite requests: [CBATTRequest]) {
        for request in requests {
            let write = [UInt8](request.value ?? Data())
            let number = commandNumber(write).map { String(format: "command %02X", $0) } ?? "not a 20-byte command"
            let wasRunning = replay.running
            let answers = replay.received(write, at: now())
            say("Phone wrote \(write.count) bytes (\(number)): \(hex(write))" + (answers.isEmpty ? "   no recorded answer" : ""))
            for answer in answers { say("  answer: \(hex(answer))"); outbox.add(answer) }
            if replay.running && !wasRunning { say("Status messages started") }
        }
        if let first = requests.first { peripheral.respond(to: first, withResult: .success) }
        flush()
    }

    // The radio has room again
    func peripheralManagerIsReady(toUpdateSubscribers peripheral: CBPeripheralManager) { flush() }

    // Called 50 times a second: queue the recorded messages that are due, and send
    func tick() {
        for message in replay.due(at: now()) { outbox.add(message) }
        flush()
        if replay.running && now() - lastReport >= 5 { lastReport = now(); say("\(sent) bytes sent so far, \(outbox.waiting) pieces waiting") }
    }

    // Send what waits, until the radio is full
    func flush() {
        guard subscribers > 0 else { return }
        outbox.drain { piece in
            let ok = manager.updateValue(Data(piece), for: characteristic, onSubscribedCentrals: nil)
            if ok { sent += piece.count }
            return ok
        }
    }

    // Stop advertising and take the service away
    func end() {
        if manager?.state == .poweredOn { manager.stopAdvertising(); manager.removeAllServices() }
        say("Stopped. \(sent) bytes were sent")
    }
}

let wheel = Wheel(recording)
say("Permission before starting: \(permission()). If macOS now asks whether this may use Bluetooth, the owner must answer")
wheel.begin()

let timer = DispatchSource.makeTimerSource(queue: .main)
timer.schedule(deadline: .now(), repeating: .milliseconds(20))
timer.setEventHandler { wheel.tick() }
timer.resume()

// Ctrl-C, a kill, or the time given with --seconds: stop cleanly
var stoppers: [DispatchSourceSignal] = []
for sig in [SIGINT, SIGTERM] {
    signal(sig, SIG_IGN)
    let source = DispatchSource.makeSignalSource(signal: sig, queue: .main)
    source.setEventHandler { wheel.end(); exit(0) }
    source.resume(); stoppers.append(source)
}
if let seconds = Double(option("--seconds") ?? "") {
    DispatchQueue.main.asyncAfter(deadline: .now() + seconds) { wheel.end(); exit(0) }
}
dispatchMain()
