// The radio for a simulated wheel: makes this Mac a Bluetooth device with the wheel's service (FFE0) and characteristic
// (FFE1). Another program is the wheel and starts this one: live.mjs or page.mjs (sim/bluetooth/run.sh live, or page).
// It talks to nothing but that program and the phone that connects. docs/bluetooth-feasibility.md says what it is for.
//   build/wheel --pipe [--name KSN-S16P-SIM] [--log FILE]
//   build/wheel --check        only says whether macOS lets this program use Bluetooth; uses no Bluetooth
// Lines in: "send HEX", a message for the phone. The helper stops when its input closes, so it is never left advertising.
// Lines out, with P the phone's number in this run: advertising NAME, subscribed P MOST, unsubscribed P, read P, write P HEX
// The phone's own identifier is in no line and in no log: phones are numbered in the order they are first seen
// The log goes to the error output, and with --log also to the file
import CoreBluetooth
import Foundation

setlinebuf(stdout)
let began = ProcessInfo.processInfo.systemUptime
// Seconds on a clock that only goes forward
func now() -> Double { ProcessInfo.processInfo.systemUptime }
var logFile: FileHandle? = nil
// One line of the log, with the seconds since the start: to the error output (the normal output belongs to the other
// program) and to the log file if there is one
func say(_ text: String) {
    let line = String(format: "%8.3f  ", now() - began) + text + "\n"
    FileHandle.standardError.write(Data(line.utf8))
    logFile?.write(Data(line.utf8))
}
// A line for the program on the other end of the pipe
func tell(_ line: String) { FileHandle.standardOutput.write(Data((line + "\n").utf8)) }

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
if !CommandLine.arguments.contains("--pipe") {
    print("This is only the radio: another program starts it. Use sim/bluetooth/run.sh page or sim/bluetooth/run.sh live"); exit(2)
}

if let path = option("--log") {
    FileManager.default.createFile(atPath: path, contents: nil)
    logFile = FileHandle(forWritingAtPath: path)
}
let name = option("--name") ?? "KSN-S16P-SIM"
let pieceSize = 20   // the most bytes in one notification, as a phone that has not asked for more would get
let service = CBUUID(string: "FFE0"), characteristicID = CBUUID(string: "FFE1")

// The Bluetooth device: offers the service, passes on the phone's writes, sends the wheel's messages
final class Wheel: NSObject, CBPeripheralManagerDelegate {
    var manager: CBPeripheralManager!
    var characteristic: CBMutableCharacteristic!
    var outbox = Outbox(size: pieceSize)
    var subscribers = 0
    var phones: [UUID: Int] = [:]

    // The number of this phone in this run: 1 for the first one seen, and so on. Its identifier goes nowhere else
    func number(_ central: CBCentral) -> Int {
        if let n = phones[central.identifier] { return n }
        phones[central.identifier] = phones.count + 1
        return phones.count
    }
    var sent = 0, lastReport = 0.0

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
        tell("advertising \(name)")
        say("The wheel is the program on the other end of the pipe")
    }

    // A phone switched notifications on
    func peripheralManager(_ peripheral: CBPeripheralManager, central: CBCentral, didSubscribeTo characteristic: CBCharacteristic) {
        subscribers += 1
        say("Phone \(number(central)) switched notifications on: takes up to \(central.maximumUpdateValueLength) bytes in one")
        tell("subscribed \(number(central)) \(central.maximumUpdateValueLength)")
    }

    // A phone switched notifications off, or went away
    func peripheralManager(_ peripheral: CBPeripheralManager, central: CBCentral, didUnsubscribeFrom characteristic: CBCharacteristic) {
        subscribers = max(0, subscribers - 1)
        say("Phone \(number(central)) switched notifications off or left. \(sent) bytes were sent")
        tell("unsubscribed \(number(central))")
        if subscribers == 0 { outbox = Outbox(size: pieceSize) }
    }

    // A phone read the characteristic: a wheel has nothing to give that way
    func peripheralManager(_ peripheral: CBPeripheralManager, didReceiveRead request: CBATTRequest) {
        say("Phone \(number(request.central)) read FFE1: answered with nothing")
        tell("read \(number(request.central))")
        request.value = Data()
        peripheral.respond(to: request, withResult: .success)
    }

    // A phone wrote: log it and pass it on
    func peripheralManager(_ peripheral: CBPeripheralManager, didReceiveWrite requests: [CBATTRequest]) {
        for request in requests {
            let write = [UInt8](request.value ?? Data())
            let number = commandNumber(write).map { String(format: "command %02X", $0) } ?? "not a 20-byte command"
            let phone = self.number(request.central)
            tell(pipeLine("write \(phone)", write))
            say("Phone \(phone) wrote \(write.count) bytes (\(number)): \(hex(write))")
        }
        if let first = requests.first { peripheral.respond(to: first, withResult: .success) }
        flush()
    }

    // The radio has room again
    func peripheralManagerIsReady(toUpdateSubscribers peripheral: CBPeripheralManager) { flush() }

    // Called 50 times a second: send what waits, and report every five seconds
    func tick() {
        flush()
        if subscribers > 0 && now() - lastReport >= 5 { lastReport = now(); say("\(sent) bytes sent so far, \(outbox.waiting) pieces waiting") }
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

    // A message from the program on the other end of the pipe, for the phone
    func send(_ message: [UInt8]) { if subscribers > 0 { outbox.add(message); flush() } }

    // Stop advertising and take the service away
    func end() {
        if manager?.state == .poweredOn { manager.stopAdvertising(); manager.removeAllServices() }
        say("Stopped. \(sent) bytes were sent")
    }
}

let wheel = Wheel()
say("Permission before starting: \(permission()). If macOS now asks whether this may use Bluetooth, the owner must answer")
wheel.begin()

let timer = DispatchSource.makeTimerSource(queue: .main)
timer.schedule(deadline: .now(), repeating: .milliseconds(20))
timer.setEventHandler { wheel.tick() }
timer.resume()

// Read the other program's lines; when it closes the pipe or dies, stop, so that the helper is never left advertising
var rest = Data()
FileHandle.standardInput.readabilityHandler = { handle in
    let data = handle.availableData
    DispatchQueue.main.async {
        if data.isEmpty { say("The other program has gone"); wheel.end(); exit(0) }
        rest.append(data)
        while let end = rest.firstIndex(of: 0x0A) {
            let line = String(decoding: rest[rest.startIndex..<end], as: UTF8.self)
            rest.removeSubrange(rest.startIndex...end)
            if let message = pipeMessage(line) { wheel.send(message) }
        }
    }
}

// Ctrl-C or a kill: stop cleanly
var stoppers: [DispatchSourceSignal] = []
for sig in [SIGINT, SIGTERM] {
    signal(sig, SIG_IGN)
    let source = DispatchSource.makeSignalSource(signal: sig, queue: .main)
    source.setEventHandler { wheel.end(); exit(0) }
    source.resume(); stoppers.append(source)
}
dispatchMain()
