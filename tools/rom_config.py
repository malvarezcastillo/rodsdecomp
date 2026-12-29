import argparse
import re
from pathlib import Path


parser = argparse.ArgumentParser(description="Makes the ROM config of dsd use files that this project builds, instead of the extracted ones")
parser.add_argument("config", type=Path, help="Path to rom_config.yaml")
parser.add_argument("paths", nargs="+", help="Key and new path, relative to rom_config.yaml. For example arm7_bin=arm7.bin")
args = parser.parse_args()

config = args.config.read_text(encoding="utf-8")
for entry in args.paths:
    key, path = entry.split("=", 1)
    config, count = re.subn(rf"^{key}: .*$", lambda _: f"{key}: {path}", config, flags=re.MULTILINE)
    if count != 1:
        print(f"Expected one {key} in {args.config}")
        exit(1)
args.config.write_text(config, encoding="utf-8")
