import argparse
import sys
from pathlib import Path


def read_digests(path: Path) -> dict[str, str]:
    return {name: sha1 for sha1, name in (line.split() for line in path.read_text("utf-8").splitlines())}


parser = argparse.ArgumentParser(description="Compares the SHA-1 digests of the built scripts and data tables with those of the original files")
parser.add_argument("built", type=Path, help="Digests written by tools/build_scripts.py")
parser.add_argument("-c", type=Path, dest="checksum_file", required=True, help="Checksum file")
args = parser.parse_args()

built = read_digests(args.built)
expected = read_digests(args.checksum_file)
errors = [f"{name}: {'differs from the original' if name in expected else 'not in the ROM'}"
          for name, sha1 in built.items() if sha1 != expected.get(name)]
errors += [f"{name}: no source" for name in expected if name not in built]
matching = sum(built.get(name) == sha1 for name, sha1 in expected.items())
print("\n".join([*errors, f"{matching} of {len(expected)} scripts and tables match"]), file=sys.stderr)
exit(1 if errors else 0)
