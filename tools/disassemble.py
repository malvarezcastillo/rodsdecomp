#!/usr/bin/env python3

from pathlib import Path
import argparse
import re
import shutil
import subprocess
import sys


parser = argparse.ArgumentParser(description="Disassembles the game with dsd")
parser.add_argument('--dsd', required=True, help="Command that runs the dsd CLI")
parser.add_argument('--config-path', type=Path, required=True, help="Path to dsd's config.yaml")
parser.add_argument('--asm-path', type=Path, required=True, help="Output directory, emptied first")
args = parser.parse_args()

# dsd fails on files that own a section in another module, such as the .itcm section of os_irqHandler.c. Leave those
# sections out of a copy of the config, so that their code ends up in the gap files of the ITCM and DTCM modules.
# config.yaml has relative paths, so the copy must be as deep in the project as the original.
config_dir = args.asm_path.parent / 'dis_config'
shutil.rmtree(config_dir, ignore_errors=True)
shutil.copytree(args.config_path.parent, config_dir)
for delinks_file in config_dir.rglob('delinks.txt'):
    delinks = delinks_file.read_text()
    delinks_file.write_text(re.sub(r'^[ \t]+\.[id]tcm[ \t].*\n', '', delinks, flags=re.MULTILINE))

# Gap files get new names as the decompilation progresses, so remove the old ones.
shutil.rmtree(args.asm_path, ignore_errors=True)

sys.exit(subprocess.run([
    args.dsd, '--force-color', 'dis', '--config-path', config_dir / args.config_path.name, '--asm-path', args.asm_path, '--ual',
]).returncode)
