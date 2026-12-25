# Main controller: how the files were decrypted

KingSong encrypts its controller updates. On 2026-12-25 a publicly known KingSong key decrypted all 20 S16 Pro files. The work
was offline; nothing was sent to a wheel. Battery and display files are not encrypted.

## The encryption
| Item | Value |
|---|---|
| Cipher | AES-256-CBC |
| Key | `11965c6c2a7d1a182b4ce22745d948bde2abca7f36e2b24a4bb23a292acf293f` |
| Starting value (IV) | 16 zero bytes |
| Padding | None to remove; decrypt the whole file |
| Load address | `0x8008000` |

To repeat it, run `python3 tools/decrypt_controller.py`. It needs only Python and `openssl`.

## How we know the key is right
| Check | Result |
|---|---|
| Built-in checksum, 2.37 | Matches exactly: `0x85C8EF8A` over 96,944 bytes. The other 19 files leave this field unfilled |
| The other way | Encrypting the decrypted files again gives all 20 published files exactly (`verify.py`) |
| Startup addresses | Valid in all 20; every file starts at `0x800820D` |
| Model name | All 20 contain `KS-S16P` (`KS-S16PB` in the `KS-S16PB` build) |
| Parameter names | Readable in all 20, such as `VehicleSpeed` and `LimitSpeed` |
| Randomness | Falls from 7.998 to about 6.9-7.0 bits per byte |
| Control: key with one byte changed, on 2.54 | Still random (7.998), no valid startup address |
| Decompiling | All 20 give readable code: 546 to 555 functions each. One function, which reads battery replies, needed its jump tables corrected: see [tools.md](../tools.md#controller) |

## Where the key came from
The bootloader that decrypts the updates must contain the key. Reading one chip is therefore enough. No S16 Pro chip was read.

1. **Scooter dump, December 2024.** Benjamin Soelberg published the full 64 KB flash of a Wilfa E-Way, a scooter with
   KingSong firmware [1]. It was read through the debug port with an ST-Link and OpenOCD. The dump script has no step
   to bypass read protection, so the chip was apparently unlocked.
2. **Key found.** The nstimofeev project [2] records the 32-byte key and decryption routine in that dump. It used the
   key on S22 and 16X files. How the key was first spotted is not published.
3. **S22 dump.** Jeremy Prater's project [3] (2023-24) has a 512 KB flash dump of an S22. nstimofeev analysed its
   bootloader in October 2026 and found the same decryption method.

We downloaded both dumps and found the key in each:

| Dump | Bootloader name and date | Key at file offset |
|---|---|---|
| Scooter | `KS-XE`, 2021-12-11 | `0x2610` |
| S22 | `KS-S22`, 2022-04-06 | `0x3198` |

The scooter dump's SHA-256 (`a3277fd1...67fec9e1`) matches the one nstimofeev recorded.

**Clues before the key was found:** file lengths were always a multiple of 16, the data looked random, and the original
2.37 filename contains `aes`. 2.51 and 2.52 were identical for 72,400 bytes and then completely different, which pointed to
CBC mode with a reused key and starting value. Decryption confirmed all of this.

## Other people's work
| Project | Covers |
|---|---|
| nstimofeev [2], in Russian | S22 (15 versions) and 16X (3): decrypted files, version comparisons, emulation tests, S22 bootloader. The closest guide for the S16 Pro |
| jeremy-prater [3] | S22 flash dump, board connections, Bluetooth protocol |
| s16-companion [4], in Portuguese | S16 Pro Bluetooth protocol and ride logs from a wheel on 2.54 |
| FreeWheel [5], EUC Planet [6] | KingSong Bluetooth protocol; FreeWheel has an S16 Pro page |

No published analysis of the S16 Pro's own controller, BMS or display firmware was found. Private groups were not
searched, and only a few Electric Unicycle Forum threads were read.

## Limits
- **The S16 Pro bootloader has not been seen.** That it holds this key and works like the S22's is inferred.
- **Being able to decrypt does not make modified firmware safe or accepted.** In the 2022 S22 bootloader, nstimofeev found
  only simple checks and no signature. The S16 Pro's checks are unknown.
- S22 and 16X addresses and settings must not be assumed to apply to the S16 Pro.

## Sources
Read on 2026-12-25. The full list for the whole study is in [sources.md](../sources.md).

- [1] [BenjaminSoelberg/kingsong-firmware](https://github.com/BenjaminSoelberg/kingsong-firmware)
- [2] [nstimofeev/euc_firmware_analysis](https://github.com/nstimofeev/euc_firmware_analysis)
- [3] [jeremy-prater/ks-s22-mods](https://github.com/jeremy-prater/ks-s22-mods)
- [4] [leandrosly/s16-companion](https://github.com/leandrosly/s16-companion)
- [5] [nathan234/FreeWheel](https://github.com/nathan234/FreeWheel/blob/HEAD/docs/verification-packs/kingsong-s16-pro.md)
- [6] [eried/eucplanet](https://github.com/eried/eucplanet/blob/HEAD/docs/protocols/kingsong.md)
