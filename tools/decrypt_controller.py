"""Decrypt KingSong controller update files (AES-256-CBC, zero IV, no padding removed).

Usage: python3 decrypt_controller.py [input_dir] [output_dir]
Default: firmware/controller, with output next to the input. Files already ending in -decrypted.bin are skipped.
Needs the `openssl` command. Inputs are only read.
Writes <name>-decrypted.bin and manifest-decrypted.csv. See docs/controller/encryption.md.
"""
import csv, hashlib, pathlib, struct, subprocess, sys

KEY = '11965c6c2a7d1a182b4ce22745d948bde2abca7f36e2b24a4bb23a292acf293f'
BASE = 0x8008000


# Decrypt one file with the openssl command
def decrypt(data):
    return subprocess.run(['openssl', 'enc', '-d', '-aes-256-cbc', '-nopad', '-K', KEY, '-iv', '0' * 32],
                          input=data, stdout=subprocess.PIPE, check=True).stdout


# The reverse: gives KingSong's published file again
def encrypt(data):
    return subprocess.run(['openssl', 'enc', '-e', '-aes-256-cbc', '-nopad', '-K', KEY, '-iv', '0' * 32],
                          input=data, stdout=subprocess.PIPE, check=True).stdout


def check(b):
    """Return the checksum result; raise if this does not look like a controller image."""
    sp, reset = struct.unpack_from('<2I', b)
    if not (0x20000000 <= sp < 0x20020000 and reset & 1 and BASE <= reset < BASE + len(b)):
        raise ValueError('no valid startup addresses: wrong key or not a controller file')
    size, total, _ = struct.unpack_from('<3I', b, 0x314)
    if size == 0:
        return 'not filled in'
    if size % 4 or 0x320 + size > len(b):
        raise ValueError('bad size field')
    if sum(struct.unpack_from('<%dI' % (size // 4), b, 0x320)) & 0xffffffff != total:
        raise ValueError('checksum mismatch')
    return 'matches'


# Decrypt and check every .bin file, then write the list of hashes
def main():
    fw = pathlib.Path(__file__).resolve().parent.parent / 'firmware'
    src = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else fw / 'controller'
    dst = pathlib.Path(sys.argv[2]) if len(sys.argv) > 2 else src
    rows = []
    for p in sorted(src.glob('*.bin')):
        if p.stem.endswith('-decrypted'):
            continue
        enc = p.read_bytes(); b = decrypt(enc); result = check(b)
        rows.append([p.stem + '-decrypted.bin', len(b), hashlib.sha256(b).hexdigest(), p.name,
                     hashlib.sha256(enc).hexdigest(), result])
        dst.mkdir(parents=True, exist_ok=True)
        (dst / rows[-1][0]).write_bytes(b)
        print(p.name, 'ok, checksum', result)
    if not rows:
        sys.exit('no .bin files found')
    with open(dst / 'manifest-decrypted.csv', 'w', newline='') as f:
        csv.writer(f).writerows([['file', 'bytes', 'sha256', 'source_file', 'source_sha256', 'checksum']] + rows)


if __name__ == '__main__':
    main()
