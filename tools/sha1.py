#!/usr/bin/env python3

from pathlib import Path
import argparse
import hashlib
import sys


parser = argparse.ArgumentParser(description="Verifies a SHA1 checksum")
parser.add_argument('file', type=Path, help="Input file to verify")
parser.add_argument('-c', type=Path, dest='checksum_file', required=True, help='Checksum file')
parser.add_argument('--stamp', type=Path, help='File to write if the checksum matches')
args = parser.parse_args()

target_sha1 = args.checksum_file.read_text().split()[0]
matches = hashlib.sha1(args.file.read_bytes()).hexdigest() == target_sha1
print(f"{args.file}: {'OK' if matches else 'FAILED'}", file=sys.stderr)
if matches and args.stamp:
    args.stamp.parent.mkdir(parents=True, exist_ok=True)
    args.stamp.touch()
exit(0 if matches else 1)
