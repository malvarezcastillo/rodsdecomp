#!/usr/bin/env python3

import argparse
from pathlib import Path
import struct
import subprocess

parser = argparse.ArgumentParser(description='Compiles a source file and shows the mangled names that it defines')
parser.add_argument('file', type=Path, help='C/C++ source file in src/ or libs/')
parser.add_argument('--version', default='usa', help='Game version')
args = parser.parse_args()

root = Path(__file__).resolve().parent.parent
object_file = Path('build') / args.version / args.file.resolve().relative_to(root).with_suffix('.o')
if subprocess.run(['ninja', '--quiet', object_file.as_posix()], cwd=root).returncode != 0:
    exit(1)

# Read the symbol table of the ELF file
data = (root / object_file).read_bytes()
section_offset, = struct.unpack_from('<I', data, 0x20)
section_size, section_count, names_index = struct.unpack_from('<HHH', data, 0x2e)
sections = [struct.unpack_from('<10I', data, section_offset + i * section_size) for i in range(section_count)]


def string(table: int, offset: int) -> str:
    start = sections[table][4] + offset
    return data[start:data.index(b'\0', start)].decode('ascii', 'replace')


names: dict[str, list[str]] = {}
for section in sections:
    if section[1] != 2: # SHT_SYMTAB
        continue
    for offset in range(section[4], section[4] + section[5], 16):
        name, _, _, info, _, index = struct.unpack_from('<IIIBBH', data, offset)
        if info & 15 in (1, 2) and 0 < index < section_count: # Variables and functions
            symbol = string(section[6], name)
            if symbol and symbol[0] not in '@$.':
                names.setdefault(string(names_index, sections[index][0]), []).append(symbol)
for section_name, symbols in names.items():
    print(f'{section_name}:', *symbols, sep='\n    ')
