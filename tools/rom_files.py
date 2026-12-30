import argparse
import os
import shutil
from pathlib import Path

from depfile import write_depfile


def link(source: str, target: str):
    try:
        os.link(source, target)
    except OSError: # For example on another drive
        shutil.copyfile(source, target)


parser = argparse.ArgumentParser(description="Puts the files of the ROM together: the extracted ones, and the scripts that this project builds")
parser.add_argument("extracted_dir", type=Path)
parser.add_argument("script_dir", type=Path, help="Directory with the built scripts")
parser.add_argument("output_dir", type=Path)
parser.add_argument("--stamp", type=Path, required=True, help="File to write at the end")
parser.add_argument("--depfile", type=Path, required=True, help="File to write the list of the extracted files to, for Ninja")
args = parser.parse_args()

args.stamp.unlink(missing_ok=True)
if args.output_dir.exists():
    shutil.rmtree(args.output_dir)
shutil.copytree(args.extracted_dir, args.output_dir, copy_function=link, ignore=shutil.ignore_patterns("*.lbn", "*.ldb"))
shutil.copytree(args.script_dir, args.output_dir / "script", copy_function=link, dirs_exist_ok=True)
write_depfile(args.depfile, args.stamp, args.extracted_dir)
args.stamp.touch()
