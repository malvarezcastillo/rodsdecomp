import argparse
import hashlib
import re
import shutil
import struct
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass, field
from functools import cache, partial
from pathlib import Path

from script_tables import TableBuilder


# Lua 5.1, little-endian, with 32-bit int and size_t and 8-byte numbers
HEADER = b"\x1bLua\x51\x00\x01\x04\x04\x04\x08\x00"
# The files were stripped, except for the lines where each function starts and ends.
# The scripts have them in a comment behind the header of the function.
LINES = re.compile(rb"-- lines (\d+)-(\d+)$")


@dataclass
class Function:
    lines: tuple[int, int]
    num_upvalues: int
    num_params: int
    is_vararg: int
    max_stack: int
    code: list[int]
    constants: list[bytes]
    '''Encoded with their type'''
    functions: list["Function"]
    code_lines: list[int] = field(default_factory=list)
    locals: list[tuple[bytes, int, int]] = field(default_factory=list)
    '''Name, and the instructions where the scope starts and ends'''
    upvalues: list[bytes] = field(default_factory=list)


def read_chunk(data: bytes) -> Function:
    size_t = data[8]
    offset = len(HEADER)

    def take(count: int) -> bytes:
        nonlocal offset
        offset += count
        return data[offset - count:offset]

    def number(size: int = 4) -> int:
        return int.from_bytes(take(size), "little")

    def string() -> bytes:
        return take(number(size_t))

    def constant() -> bytes:
        kind = take(1)
        if kind == b"\x04":
            text = string()
            return kind + struct.pack("<I", len(text)) + text
        return kind + take({b"\x00": 0, b"\x01": 1, b"\x03": 8}[kind])

    def function() -> Function:
        string() # Name of the source file
        result = Function((number(), number()), *take(4), [number() for _ in range(number())],
                          [constant() for _ in range(number())], [function() for _ in range(number())])
        take(4 * number()) # The debug information is not read
        for _ in range(number()):
            string(), take(8)
        for _ in range(number()):
            string()
        return result

    return function()


def write_chunk(main: Function) -> bytes:
    def number(value: int) -> bytes:
        return struct.pack("<I", value)

    def string(text: bytes) -> bytes:
        return number(len(text) + 1) + text + b"\0"

    def function(f: Function) -> bytes:
        return b"".join([
            number(0), number(f.lines[0]), number(f.lines[1]), bytes((f.num_upvalues, f.num_params, f.is_vararg, f.max_stack)),
            number(len(f.code)), struct.pack(f"<{len(f.code)}I", *f.code),
            number(len(f.constants)), *f.constants,
            number(len(f.functions)), *map(function, f.functions),
            number(len(f.code_lines)), *map(number, f.code_lines),
            number(len(f.locals)), *(string(name) + number(start) + number(end) for name, start, end in f.locals),
            number(len(f.upvalues)), *map(string, f.upvalues),
        ])

    return HEADER + function(main)


@cache
def lua_compiler():
    from lupa import lua51

    return lua51.LuaRuntime(encoding=None).eval(b"function(source) return string.dump(assert(loadstring(source, '=script'))) end")


def compile_script(source: bytes) -> bytes:
    main = read_chunk(lua_compiler()(source))
    source_lines = source.split(b"\n")

    def set_lines(f: Function):
        for child in f.functions:
            match = LINES.search(source_lines[child.lines[0] - 1])
            if match is None:
                raise ValueError(f"line {child.lines[0]}: the function needs a comment such as '-- lines 994-1004'")
            child.lines = (int(match[1]), int(match[2]))
            set_lines(child)

    set_lines(main)
    return write_chunk(main)


def compress(data: bytes) -> bytes:
    """LZ10. Of several longest matches, the original compressor takes the farthest one"""
    out = bytearray(struct.pack("<I", len(data) << 8 | 0x10))
    positions = defaultdict(list)
    first = defaultdict(int)
    added = 0
    pos = 0
    while pos < len(data):
        flags_pos = len(out)
        out.append(0)
        for bit in range(8):
            if pos >= len(data):
                break
            # A match has to start at least two bytes back
            while added < pos - 1:
                positions[data[added:added + 3]].append(added)
                added += 1
            key = data[pos:pos + 3]
            candidates = positions[key] if len(key) == 3 else []
            while first[key] < len(candidates) and candidates[first[key]] < pos - 0x1000:
                first[key] += 1
            limit = min(18, len(data) - pos)
            best_length = best_pos = 0
            for i in range(first[key], len(candidates)):
                start = candidates[i]
                length = 3
                while length < limit and data[start + length] == data[pos + length]:
                    length += 1
                if length > best_length:
                    best_length, best_pos = length, start
                    if length == limit:
                        break
            if best_length:
                distance = pos - best_pos - 1
                out[flags_pos] |= 0x80 >> bit
                out += bytes(((best_length - 3) << 4 | distance >> 8, distance & 0xff))
                pos += best_length
            else:
                out.append(data[pos])
                pos += 1
    return bytes(out)


def write_compressed(path: Path, data: bytes) -> str:
    """Returns the SHA-1"""
    data = compress(data)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)
    return hashlib.sha1(data).hexdigest()


def build(source_dir: Path, output_dir: Path, name: str) -> tuple[str, str]:
    """Returns the SHA-1 and an error message"""
    try:
        data = compile_script((source_dir / name).with_suffix(".lua").read_bytes())
    except Exception as e:
        return "", str(e)
    return write_compressed(output_dir / name, data), ""


def main():
    parser = argparse.ArgumentParser(description="Compiles and compresses the Lua scripts, builds the data tables from them, and compares both with the SHA-1 digests of the original files")
    parser.add_argument("source_dir", type=Path)
    parser.add_argument("output_dir", type=Path)
    parser.add_argument("-c", type=Path, dest="checksum_file", required=True, help="Checksum file")
    parser.add_argument("--padding", type=Path, required=True, help="Contents of the unused bytes in the data tables")
    parser.add_argument("--stamp", type=Path, help="File to write if all files match")
    args = parser.parse_args()

    expected = {name: sha1 for sha1, name in (line.split() for line in args.checksum_file.read_text("utf-8").splitlines())}
    names = sorted(path.relative_to(args.source_dir).with_suffix(".lbn").as_posix() for path in args.source_dir.rglob("*.lua"))
    if args.output_dir.exists():
        shutil.rmtree(args.output_dir)
    with ProcessPoolExecutor() as executor:
        results = dict(zip(names, executor.map(partial(build, args.source_dir, args.output_dir), names, chunksize=8)))
    try:
        for name, data in TableBuilder(args.source_dir, args.padding).build().items():
            results[f"dbs/{name}.ldb"] = write_compressed(args.output_dir / "dbs" / f"{name}.ldb", data), ""
    except Exception as e:
        results["dbs"] = "", f"could not build the data tables: {e!r}"

    errors = [f"{name}: {error}" for name, (_, error) in results.items() if error]
    errors += [f"{name}: {'differs from the original' if name in expected else 'not in the ROM'}"
               for name, (sha1, error) in results.items() if not error and sha1 != expected.get(name)]
    errors += [f"{name}: no source" for name in expected if name not in results]
    print("\n".join([*errors, f"{len(expected) - len(errors)} of {len(expected)} scripts and tables match"]), file=sys.stderr)
    if errors:
        exit(1)
    if args.stamp:
        args.stamp.touch()


if __name__ == "__main__":
    main()
