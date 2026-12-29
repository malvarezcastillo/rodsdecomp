import argparse
import re
import subprocess
import sys
import tempfile
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from functools import cache, partial
from pathlib import Path
from typing import Callable, NamedTuple

from build_scripts import Function, compile_script, compress, read_chunk, write_chunk


# The scripts have no names of local variables, and nothing that says which registers held one. unluac then takes every
# register for a variable, so its output compiles to different code. But the compiler uses registers like a stack, and
# with that rule the code shows which values were variables. This tool adds them to the script as debug information
# before it runs unluac. In the end it compiles the result and compares it with the original.

OPCODES = ("MOVE LOADK LOADBOOL LOADNIL GETUPVAL GETGLOBAL GETTABLE SETGLOBAL SETUPVAL SETTABLE NEWTABLE SELF ADD SUB MUL "
           "DIV MOD POW UNM NOT LEN CONCAT JMP EQ LT LE TEST TESTSET CALL TAILCALL RETURN FORLOOP FORPREP TFORLOOP SETLIST "
           "CLOSE CLOSURE VARARG").split()
ARITHMETIC = {"ADD", "SUB", "MUL", "DIV", "MOD", "POW"}
COMPARISONS = {"EQ", "LT", "LE"}
TESTS = COMPARISONS | {"TEST", "TESTSET"}
STORES = {"SETTABLE", "SETGLOBAL", "SETUPVAL"}
JUMPS = {"JMP", "FORLOOP", "FORPREP"}
MAX_BX = 0x3ffff
NO_JUMP = MAX_BX >> 1
STRING = 4
MAX_DIRECT_CONSTANT = 255
EMPTY_BRANCH = b"EMPTY_BRANCH"


class Instruction(NamedTuple):
    op: str
    a: int
    b: int
    c: int
    bx: int

    @classmethod
    def decode(cls, code: int) -> "Instruction":
        return cls(OPCODES[code & 0x3f], code >> 6 & 0xff, code >> 23, code >> 14 & 0x1ff, code >> 14)

    def encode(self) -> int:
        return OPCODES.index(self.op) | self.a << 6 | self.bx << 14

    def constants(self) -> list[int]:
        if self.op in ("LOADK", "GETGLOBAL", "SETGLOBAL"):
            return [self.bx]
        if self.op in ("GETTABLE", "SELF"):
            operands = [self.c]
        elif self.op == "SETTABLE" or self.op in ARITHMETIC or self.op in COMPARISONS:
            operands = [self.b, self.c]
        else:
            operands = []
        return [operand - 256 for operand in operands if operand >= 256]


class Local:
    def __init__(self, register: int, start: int, end: int, name: str | None = None):
        self.register = register
        self.start = start
        self.end = end
        self.name = name


def float_byte(value: int) -> int:
    """How NEWTABLE stores the size of a table"""
    exponent = 0
    while value >= 16:
        value = (value + 1) >> 1
        exponent += 1
    return value if value < 8 else (exponent + 1) << 3 | (value - 8)


def register_use(i: Instruction, max_stack: int) -> tuple[list[int], list[int], list[int]]:
    """Registers that an instruction reads, those it reads that can only be temporary values, and those it writes"""
    op, a, b, c, _ = i
    if op in ("MOVE", "UNM", "NOT", "LEN", "TESTSET"):
        return [b], [], [a]
    if op in ("LOADK", "LOADBOOL", "GETUPVAL", "GETGLOBAL", "NEWTABLE", "CLOSURE"):
        return [], [], [a]
    if op == "LOADNIL":
        return [], [], list(range(a, b + 1))
    if op == "GETTABLE" or op in ARITHMETIC:
        return [r for r in (b, c) if r < 256], [], [a]
    if op in ("SETGLOBAL", "SETUPVAL", "TEST"):
        return [a], [], []
    if op == "SETTABLE":
        return [r for r in (a, b, c) if r < 256], [], []
    if op in COMPARISONS:
        return [r for r in (b, c) if r < 256], [], []
    if op == "CONCAT":
        return [], list(range(b, c + 1)), [a]
    if op == "CALL":
        return [], list(range(a, a + b if b else max_stack)), list(range(a, a + c - 1))
    if op == "RETURN":
        return ([a], [], []) if b == 2 else ([], list(range(a, a + b - 1 if b else max_stack)), [])
    if op == "FORPREP":
        return [], [a, a + 1, a + 2], []
    if op == "SETLIST":
        return [], list(range(a, a + b + 1 if b else max_stack)), []
    if op in ("JMP", "FORLOOP", "CLOSE"):
        return [], [], []
    raise NotImplementedError(f"{op}, which the scripts of the USA version don't use")


class LocalFinder:
    def __init__(self, function: Function):
        self.code = code = [Instruction.decode(i) for i in function.code]
        self.num_params = function.num_params
        self.use = [register_use(i, function.max_stack) for i in code]

        # The variables that a closure captures follow it as MOVE or GETUPVAL
        self.captures = [set() for _ in code]
        self.capture_count = [0] * len(code)
        self.is_capture = [False] * len(code)
        for pos, i in enumerate(code):
            if i.op == "CLOSURE":
                self.capture_count[pos] = function.functions[i.bx].num_upvalues
                for capture in range(pos + 1, pos + 1 + self.capture_count[pos]):
                    self.is_capture[capture] = True
                    self.use[capture] = [], [], []
                    if code[capture].op == "MOVE":
                        self.captures[pos].add(code[capture].b)

        # Constants that would be part of the next instruction if they were no variable. A string needs an index up to
        # 255 for that. For numbers, the function must not have more constants than that up to there.
        self.is_direct = [False] * len(code)
        num_constants = 0
        for pos, i in enumerate(code):
            if i.op == "LOADK":
                index = i.bx if function.constants[i.bx][0] == STRING else num_constants
                self.is_direct[pos] = index <= MAX_DIRECT_CONSTANT
            num_constants = max([num_constants, *(index + 1 for index in i.constants())])

        self.find_blocks()

        self.table_end = {pos: self.find_table_end(pos) for pos, i in enumerate(code) if i.op == "NEWTABLE"}
        self.is_field = [False] * len(code)
        '''Assignments that belong to a table constructor'''
        for start, end in self.table_end.items():
            for pos in range(start + 1, end + 1):
                if code[pos].op == "SETTABLE" and code[pos].a == code[start].a:
                    self.is_field[pos] = True

    def target(self, pos: int) -> int:
        return pos + 1 + self.code[pos].bx - NO_JUMP

    def is_condition(self, pos: int) -> bool:
        return self.code[pos].op == "JMP" and pos > 0 and self.code[pos - 1].op in TESTS

    def find_blocks(self):
        # The last RETURN comes after the end of the variables
        self.blocks = [(0, len(self.code) - 1)]
        condition_targets = {self.target(pos) for pos in range(len(self.code)) if self.is_condition(pos)}
        for pos, i in enumerate(self.code):
            if i.op == "FORPREP":
                self.blocks.append((pos + 1, self.target(pos)))
            elif i.op == "JMP":
                target = self.target(pos)
                if target <= pos:
                    self.blocks.append((target, pos)) # Loop
                elif self.is_condition(pos):
                    # The jump over the else branch, or back to the start of the loop, is not part of the block
                    has_jump = target - 1 > pos and self.code[target - 1].op == "JMP"
                    self.blocks.append((pos + 1, target - 1 if has_jump else target))
                elif pos + 1 in condition_targets:
                    self.blocks.append((pos + 1, target)) # Else branch

    def block_end(self, start: int) -> int:
        """End of the block for a variable that starts at this position. If a loop starts there too, it is outside"""
        return min([end for block, end in self.blocks if block < start <= end], default=len(self.code) - 1)

    def find_table_end(self, start: int) -> int:
        """Last instruction of a table constructor. The number of fields is only known roughly for more than 15"""
        _, table, num_items, num_fields, _ = self.code[start]
        end = start
        fields = 0
        if not num_items and not num_fields:
            return end
        for pos in range(start + 1, len(self.code)):
            i = self.code[pos]
            reads, temporaries, writes = self.use[pos]
            if i.op == "SETTABLE" and i.a == table:
                fields += 1
                if float_byte(fields) > num_fields:
                    break
                end = pos
            elif i.op == "SETLIST" and i.a == table:
                end = pos
            elif (table in reads or table in temporaries or table in writes or table in self.captures[pos]
                  or i.op in ("JMP", "RETURN", "FORPREP", "SETGLOBAL", "SETUPVAL") or i.op == "CALL" and i.c == 1):
                break
        return end

    def stored_register(self, pos: int) -> int | None:
        """Register of the value that an instruction assigns to a variable or field, or -1 for a constant"""
        i = self.code[pos]
        if i.op == "SETTABLE":
            return i.c if i.c < 256 else -1
        if i.op in ("SETGLOBAL", "SETUPVAL"):
            return i.a
        if i.op == "MOVE" and i.a < i.b:
            return i.b
        return None

    def is_multiple_assignment(self, start: int, register: int) -> bool:
        """Do the assignments from here on belong to one statement, such as a, b = c, d, that uses the register?"""
        value = None
        for pos in range(start + 1, len(self.code)):
            stored = self.stored_register(pos)
            # The values are assigned from the last one to the first
            if self.is_capture[pos] or stored is None or stored < 0 or value is not None and stored != value - 1:
                return False
            if value is None and self.code[start].op == "SETTABLE" and self.stored_register(start) > stored + 1:
                return False
            value = stored
            if register in self.use[pos][0]:
                return not (self.code[pos].op == "SETTABLE" and self.code[pos].a == register and stored <= register)
        return False

    def is_local(self, register: int, start: int, end: int) -> bool:
        """Is the value that the instructions from start to end put into the register a variable, and not temporary?"""
        used = False
        block_end = self.block_end(end + 1)
        for pos in range(end + 1, len(self.code)):
            i = self.code[pos]
            op, a, b, c, _ = i
            reads, temporaries, writes = self.use[pos]
            if register in self.captures[pos]:
                return True
            if register in temporaries:
                return used
            if register in reads:
                # A temporary value is used once, in the same block, by an instruction that puts its result into the
                # same register or a lower one, and before those in higher registers
                if used or pos > block_end or reads.count(register) > 1 or writes and writes[0] > register:
                    return True
                if op == "SETTABLE" and register in (b, c) and a > register:
                    return True
                if (op in ARITHMETIC or op == "GETTABLE") and c == register and register < b < 256:
                    return True
                # The compiler uses constants and other variables without a temporary copy
                if (self.is_direct[start] or self.code[start].op == "MOVE") and op not in ("MOVE", "RETURN"):
                    is_value = self.stored_register(pos) == register
                    if not (is_value and self.follows_assignment(pos, register)):
                        return True
                if register in writes:
                    return False
                used = True
                continue
            if used:
                if writes and min(writes) <= register:
                    return False
                continue
            # Another statement ends before the value is used
            if op == "CALL" and c == 1 or op in TESTS or op in ("JMP", "RETURN", "FORPREP", "FORLOOP", "CLOSE"):
                return True
            if op in STORES and not self.is_field[pos] or op == "MOVE" and a < register:
                if not self.is_multiple_assignment(pos, register):
                    return True
            if register in writes:
                return True
        return not used

    def follows_assignment(self, pos: int, register: int) -> bool:
        return (pos > 0 and not self.is_field[pos - 1] and self.stored_register(pos - 1) is not None
                and self.is_multiple_assignment(pos - 1, register))

    def is_overwritten_temporary(self, register: int, start: int) -> bool:
        """Is the value used like only a temporary one can be, so that a variable in this register has ended?"""
        for pos in range(start + 1 + self.capture_count[start], len(self.code)):
            i = self.code[pos]
            reads, temporaries, writes = self.use[pos]
            if register in temporaries:
                return True
            if (register in reads or register in writes or register in self.captures[pos] or i.op in ("JMP", "RETURN")
                    or i.op == "CALL" and i.a <= register):
                return False
        return False

    def find(self) -> list[Local]:
        result = []
        active: list[Local] = []
        pending: dict[int, int] = {}
        '''Temporary values that wait for their use, with the position after which they exist'''
        last_value: dict[int, int] = {}

        def add(register: int, start: int, end: int, name: str | None = None):
            local = Local(register, start, end, name)
            result.append(local)
            active.append(local)
            pending.pop(register, None)

        for register in range(self.num_params):
            add(register, 0, len(self.code) - 1)

        for pos, i in enumerate(self.code):
            while active and active[-1].end <= pos:
                active.pop()
            if self.is_capture[pos] or i.op == "FORLOOP":
                continue
            reads, temporaries, writes = self.use[pos]
            for register in reads + temporaries:
                # A table stays in its register until its constructor ends
                is_table = register == i.a and (self.is_field[pos] or i.op == "SETLIST")
                if register >= len(active) and not is_table:
                    pending.pop(register, None)
            if i.op == "FORPREP":
                target = self.target(pos)
                for offset, name in enumerate(("(for index)", "(for limit)", "(for step)")):
                    add(i.a + offset, pos, target + 1, name)
                add(i.a + 3, pos + 1, target)
            elif i.op == "CLOSE":
                while len(active) > i.a:
                    active.pop().end = pos

            end = self.table_end.get(pos, pos + self.capture_count[pos])
            for register in writes:
                if register < len(active):
                    if not self.is_overwritten_temporary(register, pos):
                        continue # Assignment to the variable
                    while len(active) > register:
                        active.pop().end = pos
                if pos == 0 and i.op == "LOADNIL":
                    # A declaration needs no instruction here, so this is an assignment after it
                    add(register, 0, self.block_end(0))
                    continue
                if i.op == "CALL" and len(writes) > 1:
                    is_local = any(self.is_local(r, pos, end) for r in writes if r >= register)
                else:
                    is_local = self.is_local(register, pos, end)
                # All registers below a variable or a new value are in use
                below = range(len(active), register)
                if is_local or any(r not in pending for r in below):
                    for r in below:
                        if r in pending:
                            add(r, pending[r] + 1, self.block_end(pending[r] + 1))
                            continue
                        if r in last_value and self.block_end(last_value[r] + 1) > pos:
                            start = last_value[r] + 1 # Used only once, but it kept its register
                        else:
                            start = max(block for block, block_end in self.blocks if block <= pos <= block_end)
                        add(r, start, min(e for s, e in self.blocks if s <= start <= e and e >= pos))
                if is_local:
                    add(register, end + 1, self.block_end(end + 1))
                else:
                    pending[register] = last_value[register] = end
        return result


def mark_empty_branches(f: Function):
    """Puts a call into empty branches, because unluac takes them for loops"""
    finder = LocalFinder(f)
    empty = {pos + 1 for pos in range(len(finder.code)) if finder.is_condition(pos) and finder.code[pos].bx == NO_JUMP}
    if not empty:
        return
    all_locals = finder.find()
    name = len(f.constants)
    f.constants.append(bytes([STRING]) + (len(EMPTY_BRANCH) + 1).to_bytes(4, "little") + EMPTY_BRANCH + b"\0")
    code = []
    new_pos = []
    for pos, i in enumerate(finder.code):
        if pos in empty:
            register = sum(local.start <= pos < local.end for local in all_locals)
            f.max_stack = max(f.max_stack, register + 1)
            code.append(Instruction("GETGLOBAL", register, 0, 0, name))
            code.append(Instruction("CALL", register, 1, 1, 1 << 9 | 1))
        new_pos.append(len(code))
        code.append(i)
    for pos, i in enumerate(finder.code):
        if i.op in JUMPS:
            code[new_pos[pos]] = i._replace(bx=new_pos[finder.target(pos)] - new_pos[pos] - 1 + NO_JUMP)
    f.code = [i.encode() for i in code]


def add_debug_info(f: Function, counter: Counter):
    """Adds the local variables of a function and those inside it"""
    mark_empty_branches(f)
    finder = LocalFinder(f)
    f.code_lines = list(range(1, len(f.code) + 1)) # unluac ignores the variables without them
    found = sorted(finder.find(), key=lambda local: (local.start, local.register))
    for local in found:
        if local.name is None:
            kind = "arg" if local.start == 0 and local.register < f.num_params else "local"
            counter[kind] += 1
            local.name = f"{kind}{counter[kind]}"
    f.locals = [(local.name.encode(), local.start, max(local.start, local.end)) for local in found]

    for pos, i in enumerate(finder.code):
        if i.op == "CLOSURE":
            child = f.functions[i.bx]
            end = pos + 1 + child.num_upvalues
            for capture in finder.code[pos + 1:end]:
                if capture.op == "MOVE":
                    names = [local.name for local in found if local.register == capture.b and local.start <= end and local.end > pos]
                    child.upvalues.append(names[-1].encode())
                else:
                    child.upvalues.append(f.upvalues[capture.b])
            add_debug_info(child, counter)


def decompress(data: bytes) -> bytes:
    size = int.from_bytes(data[1:4], "little")
    out = bytearray()
    pos = 4
    while len(out) < size:
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags & 0x80 >> bit:
                distance = ((data[pos] & 0xf) << 8 | data[pos + 1]) + 1
                for _ in range((data[pos] >> 4) + 3):
                    out.append(out[-distance])
                pos += 2
            else:
                out.append(data[pos])
                pos += 1
    return bytes(out)


def constants_right(source: bytes) -> bytes:
    """Writes 1 <= x as x >= 1. Both compile to the same instruction"""
    out = []
    pos = 0
    for match in re.finditer(rb"(?<=[ (])(-?[0-9][0-9.e+-]*) (<=?) (?=[A-Za-z_])", source):
        end = match.end()
        depth = 0
        while depth or source[end] not in b" \n)":
            depth += (source[end] in b"([") - (source[end] in b")]")
            end += 1
        if match.start() < pos or source[end:end + 2] in (b" +", b" -", b" *", b" /", b" %"):
            continue
        out += [source[pos:match.start()], source[match.end():end], match[2].replace(b"<", b" >"), b" ", match[1]]
        pos = end
    return b"".join([*out, source[pos:]])


def find_functions(lines: list[str]) -> list[tuple[int, int, str, list[str]]]:
    """First line, line of the end, name and arguments of each function"""
    result = []
    for start, line in enumerate(lines):
        if match := re.match(r"( *)(?:local )?function ([\w.]+)\((.*?)\)", line):
            end = lines.index(f"{match[1]}end", start)
            result.append((start, end, match[2], match[3].split(", ") if match[3] else []))
    return result


def normalize_function(lines: list[str], is_local: Callable[[str], bool]) -> str:
    """Text of a function with its local names replaced by numbers"""
    indent = len(lines[0]) - len(lines[0].lstrip())
    header = re.sub(r"^(local )?|( -- lines .*)?$", "", lines[0][indent:])
    names: dict[str, str] = {}
    return re.sub(r"(?<![\w.])[A-Za-z_]\w*", lambda match: names.setdefault(match[0], f"<{len(names)}>") if is_local(match[0]) else match[0],
                  "\n".join([header, *(line[indent:] for line in lines[1:])]))


@cache
def load_helpers() -> dict[str, tuple[str, list[str]]]:
    lines = Path(__file__).with_name("script_helpers.lua").read_text("utf-8").split("\n")
    helpers = {}
    for start, end, name, args in find_functions(lines):
        function = lines[start:end + 1]
        local_names = {"vars", name, *args, *re.findall(r"\blocal (\w+)", "\n".join(function))}
        helpers[normalize_function(function, local_names.__contains__)] = name, args
    return helpers


def name_helpers(source: bytes) -> bytes:
    """Gives names to the helper functions that many scripts have a copy of, and to their arguments"""
    text = source.decode("latin-1") # Keeps all bytes
    lines = text.split("\n")
    functions = find_functions(lines)
    names = {}
    used = Counter()
    for start, end, name, args in functions:
        helper = load_helpers().get(normalize_function(lines[start:end + 1], re.compile(r"(local|arg)\d+").fullmatch))
        if not helper:
            continue
        # Only functions inside the same one need different names
        parent = max((other for other, other_end, _, _ in functions if other < start and end < other_end), default=None)
        used[parent, helper[0]] += 1
        number = used[parent, helper[0]]
        names[name] = helper[0] + (str(number) if number > 1 else "")
        names |= zip(args, helper[1])
    return re.sub(r"\b(local|arg)\d+\b", lambda match: names.get(match[0], match[0]), text).encode("latin-1")


def add_lines(source: bytes, original: Function) -> bytes:
    """Writes the original lines of each function behind its header"""
    from build_scripts import lua_compiler

    lines = source.split(b"\n")

    def visit(new: Function, old: Function):
        for new_child, old_child in zip(new.functions, old.functions):
            lines[new_child.lines[0] - 1] += b" -- lines %d-%d" % old_child.lines
            visit(new_child, old_child)

    visit(read_chunk(lua_compiler()(source)), original)
    return b"\n".join(lines)


def decompile(unluac: Path, script_dir: Path, output_dir: Path, path: Path) -> str:
    """Returns an error message"""
    try:
        compressed = path.read_bytes()
        data = decompress(compressed)
        main = read_chunk(data)
        add_debug_info(main, Counter())
        with tempfile.TemporaryDirectory() as temp_dir:
            chunk = Path(temp_dir) / "script.luac"
            chunk.write_bytes(write_chunk(main))
            process = subprocess.run(["java", "-XX:-UsePerfData", "-Xmx1g", "-jar", unluac, "--rawstring", chunk], capture_output=True)
        if process.returncode:
            return f"{path}: {process.stderr.decode(errors='replace')}"
        source = re.sub(rb"\n *" + EMPTY_BRANCH + rb"\(\)(?=\n)", b"", process.stdout)
        source = re.sub(rb"^(local [^\n=]+)\ndo\n", rb"do\n  \1\n", source) # Variables without a value belong into the block
        source = re.sub(rb"[ \t]+$", b"", source, flags=re.MULTILINE)
        source = source.strip(b"\n") + b"\n" if source.strip() else b""

        matches = False
        for candidate in (constants_right(source), source):
            result = add_lines(name_helpers(candidate), read_chunk(data))
            if compress(compile_script(result)) == compressed:
                matches = True
                break
        output = (output_dir / path.relative_to(script_dir)).with_suffix(".lua")
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(result)
        return "" if matches else f"{path}: the result differs"
    except Exception as e:
        return f"{path}: {type(e).__name__}: {e}"


def main():
    parser = argparse.ArgumentParser(description="Decompiles the Lua scripts of the game with unluac")
    parser.add_argument("unluac", type=Path, help="Path to unluac.jar")
    parser.add_argument("script_dir", type=Path, help="Directory with .lbn files, such as extract/usa/files/script")
    parser.add_argument("output_dir", type=Path)
    args = parser.parse_args()

    paths = sorted(args.script_dir.rglob("*.lbn"))
    with ProcessPoolExecutor(8) as executor:
        errors = [error for error in executor.map(partial(decompile, args.unluac, args.script_dir, args.output_dir), paths) if error]
    print("\n".join([*errors, f"{len(paths) - len(errors)} of {len(paths)} scripts match"]), file=sys.stderr)
    exit(1 if errors else 0)


if __name__ == "__main__":
    main()
