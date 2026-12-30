from pathlib import Path


def write_depfile(depfile: Path, target: Path, directory: Path):
    """Makes Ninja rebuild the target when a file in the directory changes, or when one is added or removed"""
    paths = [directory, *sorted(directory.rglob("*"))]
    escaped = (path.as_posix().replace("$", "$$").replace(" ", "\\ ").replace("#", "\\#") for path in paths)
    depfile.write_text(f"{target.as_posix()}: " + " \\\n  ".join(escaped) + "\n", encoding="utf-8")
