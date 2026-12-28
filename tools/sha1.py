#!/usr/bin/env python3

from pathlib import Path
import argparse
import hashlib
import sys

# Header fields that depend on the encrypted secure area, which can only be computed with an ARM7 BIOS dump:
# secure area CRC16 (0x6c) and the header CRC16 that covers it (0x15e).
BIOS_DEPENDENT_BYTES = (0x6C, 0x6D, 0x15E, 0x15F)


def eprint(*args, **kwargs):
    print(*args, file=sys.stderr, **kwargs)


def mask(data: bytes) -> bytes:
    masked = bytearray(data)
    for offset in BIOS_DEPENDENT_BYTES:
        masked[offset] = 0
    return bytes(masked)


parser = argparse.ArgumentParser(description="Computes and verifies a SHA1 checksum")
parser.add_argument('file', help="Input file to verify")
parser.add_argument('-c', type=str, dest='checksum_file', required=True, help='Checksum file')
parser.add_argument('-b', type=Path, dest='base_rom', help='Base ROM. If given, the ROM also passes when it differs from '
                    'the base ROM only in the CRC fields that need an ARM7 BIOS')
args = parser.parse_args()

file_path = Path(args.file)
data = file_path.read_bytes()

with Path(args.checksum_file).open('r') as file:
    target_sha1, _ = file.readline().split(' ', 1)

if hashlib.sha1(data).hexdigest() == target_sha1:
    eprint(f"{file_path}: OK")
    exit(0)

if args.base_rom is not None:
    base = args.base_rom.read_bytes()
    if hashlib.sha1(base).hexdigest() != target_sha1:
        eprint(f"{args.base_rom}: not the supported base ROM (expected SHA-1 {target_sha1})")
        exit(1)
    if mask(data) == mask(base):
        eprint(f"{file_path}: OK except for the secure area and header CRCs, which need arm7_bios.bin (see INSTALL.md)")
        exit(0)

eprint(f"{file_path}: FAILED")
exit(1)
