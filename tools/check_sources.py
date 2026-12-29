#!/usr/bin/env python3

import argparse
import json
from pathlib import Path
import re
import subprocess


parser = argparse.ArgumentParser(description="Checks that every source file is linked, and lists the ones whose original code is linked")
parser.add_argument("--dsd", default="./dsd", help="Path to dsd")
parser.add_argument("--config-path", type=Path, required=True, help="Path to config.yaml")
parser.add_argument("--complete", action="store_true", help="Fail if the original code of a source file is linked")
args = parser.parse_args()

output = subprocess.run([args.dsd, "json", "delinks", "--config-path", args.config_path], check=True, stdout=subprocess.PIPE)
files = [file for file in json.loads(output.stdout)["files"] if not file["name"].startswith("_dsd_gap")]
names = {file["name"] for file in files}
incomplete = sorted({file["name"] for file in files if file["object_to_link"] == file["delink_file"]})

sources = [path for dir in ("src", "libs") for path in Path(dir).rglob("*") if path.suffix in (".c", ".cpp", ".s")]
# GameSpy compiles some of its source files by including them in another one
included = {name for path in sources for name in re.findall(r'^\s*#\s*include\s*"(?:.*/)?([^"/]+\.c)"', path.read_text("utf-8", "replace"), re.M)}
unlinked = sorted(path.as_posix() for path in sources if path.as_posix() not in names and path.name not in included)

# The linker script of the ARM7 program lists its source files
arm7_objects = set(re.findall(r"(\w+)\.o\b", Path("arm7/arm7.lcf").read_text("utf-8")))
arm7_unlinked = sorted(path.as_posix() for path in Path("arm7").rglob("*") if path.suffix in (".c", ".s") and path.stem not in arm7_objects)

print(f"{len(names) - len(incomplete)} of {len(names)} source files are linked")
for name in incomplete:
    print(f"The original code is linked, because the file is not marked complete: {name}")
for name in unlinked:
    print(f"Not in any delinks.txt: {name}")
for name in arm7_unlinked:
    print(f"Not in arm7/arm7.lcf: {name}")
exit(1 if unlinked or arm7_unlinked or args.complete and incomplete else 0)
