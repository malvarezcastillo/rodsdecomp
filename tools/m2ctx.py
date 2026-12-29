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
DIRECTIVE_REGEX = r'^[ \t]*#[ \t]*(?!pragma)\w+(?:.*\\\n)*.*$'
# Macros that the compiler on decomp.me defines itself
BUILTIN_REGEX = r'#define (__cplusplus|__STDC\w*__|__MWERKS__|__arm|__option\(x\)|__option_wchar_type)( |$)'

contents = re.sub(COMMENT_REGEX, '', args.file.read_text('utf-8'), flags=re.MULTILINE)
directives = '\n'.join(re.findall(DIRECTIVE_REGEX, contents, flags=re.MULTILINE)) + '\n'

language = 'c++' if args.file.suffix == '.cpp' else 'c'
result = subprocess.run(
    ['gcc', '-E', '-P', '-undef', '-dD', *args.flags, f'-I{args.file.parent}', '-x', language, '-'],
    input=directives, stdout=subprocess.PIPE, encoding='utf-8'
)
if result.returncode != 0:
    exit(result.returncode)
lines = [line for line in result.stdout.splitlines(True) if not re.match(BUILTIN_REGEX, line.rstrip('\n'))]
args.out_file.parent.mkdir(parents=True, exist_ok=True)
args.out_file.write_text(''.join(lines), encoding='utf-8')
