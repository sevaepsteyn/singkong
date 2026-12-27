# Battery bootloader: KSS16+Boot v28

Image: `firmware/bms/KSS16+Boot_v28_id763.bin`, 10,104 bytes, loads at `0x08000000`, dated 2023-11-11.
Static analysis only, nothing tested on hardware. KingSong lists it under KS-16S with the note
"S16/S19 large package with 448 bytes boot"; that S16 Pro packs ship with this exact build is an assumption.

## Flash map
| Region | Use |
|---|---|
| `0x08000000` - `0x08003000` | Bootloader |
| `0x08003000` - `0x0801C000` | Application (100 KB) |
| `0x0801C000` - `0x08035000` | Second copy, written during an update |
| `0x08500BE7` | Image length, 4 bytes |
| `0x08500BF1` | Update flag |

The second copy is erased and written, but never read by this bootloader or by BMS 1.91. No rollback was found.

## Start-up (`0x0800219C`)
1. Wait on port 0 pin 3 (PA03 by the chip maker's names, likely: see [reference.md](reference.md#chip-wiring)). If it stays low through several timeouts, remain in the bootloader (recovery path).
2. Read the update flag: `0xAA` (update requested) or `0x55` (update in progress) means stay in the bootloader.
3. Any other value: jump to the application (`0x08000828`).

Before jumping, the only check is that the application's initial stack pointer is a RAM address. The image is
not checksummed at boot. The application clears the flag itself once it starts, so an interrupted
update leaves the BMS in the bootloader. A hard fault in the bootloader also sets `AA` and restarts.

In the boot probe, with no program above it, the bootloader sets serial unit 1 to 115,200 baud, sends ` ff ff Ver=1c` there (hex 1c
is 28, its version) and stays in its loop. Run, v28, on a chip model whose answers are made up:
[reference.md](reference.md#chip-wiring).

## Frame format
`AA 55 | type | byte 3 | length | payload | XOR`

- Length is 2 bytes, big-endian, in the parser at `0x08001820`; 1 byte in the parser at `0x08001534`.
- XOR covers every preceding byte, starting from 0.

## Update commands
Current set, handler `0x08000A00`:

| Type | Action |
|---|---|
| `71` | Start |
| `72` | Image length, optional 16-bit checksum; erases both copies |
| `73` | Data: 4-byte offset plus data. Offsets must be sequential. Sets flag to `55` |
| `74` | Finish; jumps to the application if all data arrived |
| `75` | Reset |
| `77` | Jump to application |

An older set, `61`-`64`, `67`, `68`, is handled at `0x08001AB0`. It writes in 512-byte pages and has no
whole-image checksum. `70` changes serial speed and block size.

The block size reported for `72` is 448 bytes. Declared length must be below 101,888 bytes.

## What is verified
| Check | Present? |
|---|---|
| Per-frame XOR | Yes |
| Whole-image checksum | Optional: 16-bit sum of bytes, skipped if the sender gives none or zero |
| Read-back after writing | No separate whole-image compare in the current set; older set compares each page |
| Model or hardware match | None found |
| Version / downgrade check | None found |
| Signature or encryption | None found |

These checks catch accidental corruption only. They do not show who made an image or whether it suits the pack.

## How updates reach it
The main controller passes them on from Bluetooth, without checking who sent them. See [updates.md](../updates.md#battery-update).

## Open questions
- Which physical connector carries these serial ports, and what port 0 pin 3 (PA03) is wired to.
- Meaning of frame byte 3.
