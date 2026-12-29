#!/usr/bin/env python3

import argparse
from pathlib import Path
import re
import subprocess

parser = argparse.ArgumentParser(description="Generates a context for decomp.me: the preprocessed headers of a source file")
parser.add_argument('file', type=Path, help='Input file to preprocess')
parser.add_argument('-f', type=Path, dest='out_file', required=True, help='Output context file')
parser.add_argument('flags', nargs='*', help='Flags for GCC, after --')
args = parser.parse_args()

# Finds all line comments and multiline comments
COMMENT_REGEX = r'//.*$|/\*(?:.|\r|\n)+?\*/'
# Finds the preprocessor lines, because some #include lines are inside an #if
DIRECTIVE_REGEX = r'^[ \t]*#[ \t]*(?!pragma)\w+(?:.*\\\n)*.*$|^#pragma thumb on$'
# These headers only switch between ARM and Thumb
MODE_REGEX = r'^[ \t]*#[ \t]*include[ \t]*<nitro/code(16|32|reset)\.h>'
# Macros that the compiler on decomp.me defines itself
BUILTIN_REGEX = r'#define (__cplusplus|__STDC\w*__|__MWERKS__|__arm|__option\(x\)|__option_wchar_type)( |$)'

contents = re.sub(COMMENT_REGEX, '', args.file.read_text('utf-8'), flags=re.MULTILINE)
directives = []
has_code = False
end = 0
for match in re.finditer(DIRECTIVE_REGEX, contents, flags=re.MULTILINE):
    has_code = has_code or bool(contents[end:match.start()].strip())
    end = match.end()
    if re.match(MODE_REGEX, match[0]):
        continue
    header = re.match(r'[ \t]*#[ \t]*include[ \t]*"(.+\.hp*)"', match[0])
    path = next((dir / header[1] for dir in (args.file.parent, Path('include')) if (dir / header[1]).exists()), None) if header else None
    if has_code and path is not None:
        # A header after the first code contains functions or data that need this code, so only its own headers go into the context
        directives.extend(re.findall(r'^#include.*$', path.read_text('utf-8'), flags=re.MULTILINE))
    else:
        directives.append(match[0])

language = 'c++' if args.file.suffix == '.cpp' else 'c'
result = subprocess.run(
    ['gcc', '-E', '-P', '-undef', '-dD', *args.flags, f'-I{args.file.parent}', '-x', language, '-'],
    input='\n'.join(directives) + '\n', stdout=subprocess.PIPE, encoding='utf-8'
)
if result.returncode != 0:
    exit(result.returncode)
lines = [line for line in result.stdout.splitlines(True) if not re.match(BUILTIN_REGEX, line.rstrip('\n'))]
args.out_file.parent.mkdir(parents=True, exist_ok=True)
args.out_file.write_text(''.join(lines), encoding='utf-8')
