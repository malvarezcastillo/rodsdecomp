import argparse
import json
from pathlib import Path
import subprocess


parser = argparse.ArgumentParser(description="Writes objdiff.json with the compiler and flags of each source file, and without the "
                                 "gaps that have no object file. dsd lists a gap for each module, but writes no object when source "
                                 "files cover the whole module")
parser.add_argument("output", type=Path, help="Path to write objdiff.json to")
parser.add_argument("scratches", type=Path, help="JSON file with the compiler and flags of each source file")
parser.add_argument("command", nargs=argparse.REMAINDER, help="dsd command that prints objdiff.json")
args = parser.parse_args()

config = json.loads(subprocess.run(args.command, check=True, stdout=subprocess.PIPE, encoding="utf-8").stdout)
scratches = json.loads(args.scratches.read_text())
config["units"] = [
    unit for unit in config["units"]
    if not unit["metadata"].get("auto_generated") or Path(unit["target_path"]).exists()
]
for unit in config["units"]:
    source_path = unit["metadata"].get("source_path")
    if source_path in scratches:
        unit["scratch"].update(scratches[source_path])
    else:
        unit.pop("scratch", None) # Assembly files and gaps
args.output.write_text(json.dumps(config, indent=2) + "\n", encoding="utf-8")
