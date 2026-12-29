import argparse
import re
from pathlib import Path


parser = argparse.ArgumentParser(description="Makes the ROM config of dsd use the ARM7 program built from source, instead of the extracted one")
parser.add_argument("config", type=Path, help="Path to rom_config.yaml")
parser.add_argument("arm7_bin", help="Path to the ARM7 program, relative to rom_config.yaml")
args = parser.parse_args()

config, count = re.subn(r"^arm7_bin: .*$", lambda _: f"arm7_bin: {args.arm7_bin}", args.config.read_text(encoding="utf-8"), flags=re.MULTILINE)
if count != 1:
    print(f"Expected one arm7_bin in {args.config}")
    exit(1)
args.config.write_text(config, encoding="utf-8")
