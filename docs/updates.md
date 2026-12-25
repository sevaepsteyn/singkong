# How updates reach each part, and what is checked

The phone sends every update over Bluetooth to the main controller. The controller keeps its own updates and passes the
others on to the battery or display.

**In short:** the checks found catch damaged data. None of them shows who made or sent an update, or whether battery firmware suits
the pack. The controller and display bootloaders have not been seen, so they may check more.

| Part | File encrypted? | Checks found | Not checked, or not known |
|---|---|---|---|
| Controller | Yes | Unknown | Everything in its bootloader |
| Battery (BMS) | No | Message checksums; optional whole-file checksum | Signature, model and version: none found |
| Display | No | 16-bit sum on each message | Whatever its bootloader checks |

Whether the Bluetooth connection itself keeps strangers out was not tested.

## Controller's own update
This is inferred; the S16 Pro's bootloader has not been seen. The S22's 2022 bootloader works this way, according to nstimofeev
([controller/encryption.md](controller/encryption.md#sources)).

1. The app downloads the encrypted file and sends it over Bluetooth. It does not need the key.
2. The controller restarts into its bootloader, which receives the file in small packets.
3. The bootloader decrypts it with a key stored in the chip and writes it to flash, probably after some kind of check.
4. It starts the new firmware.

One S16 Pro stuck in its bootloader fits this. It identifies itself as `KS-S16P-0100`, asks for data using YMODEM (a common
file transfer protocol) and accepts a complete file [1]. A separate Bluetooth chip doing the decryption is not ruled out, but
no evidence for one was found.

## Battery update
What controller 2.55 does (`08010350`):

1. It accepts the update only if the wheel is ready or locked, not riding. The start step also needs speed under 1 km/h and
   low motor current. Each message must have a correct CRC-16.
2. It stores the whole file in its own flash at `0x08020800`.
3. It checks the length and a whole-file CRC-16, then sends the file to both packs.

An older direct route passes messages straight to the battery. Some of its messages need only low speed and low motor
current, not the ready or locked state.

The battery then restarts into its bootloader and writes the image. **It has no signature, model or version check**, so it
would accept firmware for the wrong pack. An interrupted update leaves it in the bootloader. Details:
[bms/bootloader.md](bms/bootloader.md).

## Display update
1. The controller passes each message on to the display. The wheel must be ready or locked, under 1 km/h and with low motor current.
2. A `B0` message puts the display into update mode. It checks only the message's sum.
3. The display restarts into its bootloader, which presumably receives the image. That code is not published.

Details: [display/reference.md](display/reference.md#update-entry).

## Source
All sources are listed in [sources.md](sources.md).

- [1] [KingSong S16 Pro stuck in bootloader, Electric Unicycle Forum](https://forum.electricunicycle.org/topic/42003-kingsong-s16-pro-stuck-in-bootloader-aup-0-ks-s16p-0100-firmware-transfers-fine-wheel-never-boots/), December 2026
