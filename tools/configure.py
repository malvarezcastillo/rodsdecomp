#!/usr/bin/env python3

import json
import os
from pathlib import Path
import argparse
import re
import shlex
import sys
import subprocess
from typing import Any, Generator

import ninja_syntax
from get_platform import Platform, get_platform


DEFAULT_WIBO_PATH = "./wibo"


parser = argparse.ArgumentParser(description="Generates build.ninja")
parser.add_argument('-w', type=str, default=DEFAULT_WIBO_PATH, dest="wine", required=False, help="Path to Wine/Wibo (linux only)")
parser.add_argument("--compiler", type=Path, required=False, help="Path to pre-installed compiler root directory")
parser.add_argument("--no-extract", action="store_true", help="Skip extract step")
parser.add_argument("--dsd", type=Path, required=False, help="Path to pre-installed dsd CLI")
parser.add_argument('version', help='Game version')
args = parser.parse_args()


# Config
GAME = "rods"
DSD_VERSION = 'v0.12.1'
WIBO_VERSION = '1.1.0' # sjiswrap v1.2.2 crashes under wibo 1.2.0 and 1.3.0
SJISWRAP_VERSION = 'v1.2.2'
OBJDIFF_VERSION = 'v3.8.3'
NDSTOOL_COMMIT = '76e8b681bb225d945a48852821e03114e6c7ce1c' # Source of the key that encrypts the secure area
MWCC_VERSION = "2.0/sp2p2"
# Names of the compiler versions on decomp.me. Files with another version can't be sent there
DECOMP_ME_COMPILERS = {
    "1.2/sp2p3": "mwcc_20_82",
    "2.0/sp1p2": "mwcc_30_126",
    "2.0/sp1p5": "mwcc_30_131",
    "2.0/sp1p6": "mwcc_30_133",
    "2.0/sp2p2": "mwcc_30_137",
    "2.0/sp2p3": "mwcc_30_138",
}
CC_FLAGS = " ".join([
    "-O4,p",                # Optimize maximally for performance
    "-enum int",            # Use int-sized enums
    "-char signed",         # Char type is signed
    "-str reuse,pool",      # Merge equivalent strings and pool them per file
    "-proc arm946e",        # Target processor
    "-gccext,on",           # Enable GCC extensions
    "-fp soft",             # Compute float operations in software
    "-inline noauto",       # Inline only functions marked with 'inline'
    "-ipa file",            # Optimize across functions of the same file
    "-lang=c++",            # Set language to C++
    "-Cpp_exceptions off",  # Disable C++ exceptions
    "-RTTI on",             # Emit runtime type information
    "-interworking",        # Enable ARM/Thumb interworking
    "-w off",               # Disable warnings
    "-sym on",              # Debug info, including line numbers
    "-gccinc",              # Interpret #include "..." and #include <...> equally
    "-nolink",              # Do not link
    "-msgstyle gcc",        # Use GCC-like messages (some IDEs will make file names clickable)
])
# Nitro libraries and Metrowerks standard library, as Nintendo built them
SDK_CC_FLAGS = " ".join([
    "-O4,p",
    "-enum int",
    "-char signed",
    "-proc arm946e",
    "-gccext,on",
    "-inline on,noauto",    # Also inline functions defined inside a class or marked with 'inline'
    "-ipa file",
    "-lang=c99",
    "-Cpp_exceptions off",
    "-interworking",
    "-w off",
    "-sym on",
    "-gccinc",
    "-nolink",
    "-msgstyle gcc",
    "-DSDK_TS",             # Retail hardware
    "-DSDK_4M",             # 4 MB of main memory
    "-DSDK_ARM9",
    "-DSDK_CW",             # Built with CodeWarrior
    "-DSDK_CW_FORCE_EXPORT_SUPPORT",
    "-DSDK_CODE_ARM",
    "-DSDK_FINALROM",       # No debug output or assertions
    "-DNNS_FINALROM",
    "-DNDEBUG",
    "-D_NITRO",
])
NITRO_CC_FLAGS = f"{SDK_CC_FLAGS} -include nitro.h"
# In C99, string.h declares strcpy with restrict, and the compiler then doesn't expand strcpy(s, "")
NITRO_C90_CC_FLAGS = NITRO_CC_FLAGS.replace("-lang=c99", "-lang=c")
MSL_CC_FLAGS = f"{SDK_CC_FLAGS} -include PREFIX_NITRO.h"
MSL_RUNTIME_CC_FLAGS = f"{MSL_CC_FLAGS} -lang=c++ -Cpp_exceptions on -RTTI on -char unsigned"
AS_FLAGS = " ".join([
    "-proc arm5TE",         # Target architecture
    "-gccinc",              # Search for include files in the directory of the source file
    "-msgstyle gcc",
])
ARM7_AS_FLAGS = " ".join([
    "-proc arm4T",
    "-16",                  # Start in Thumb mode
    "-gccinc",
    "-msgstyle gcc",
    "-i arm7/include",
])
# mwccarm 1.2 has neither -ipa nor C99
CRYPTO_CC_FLAGS = NITRO_CC_FLAGS.replace("-ipa file ", "").replace("-lang=c99", "-lang=c")
# The program of the ARM7, with its own copies of the files and headers of NitroSDK
ARM7_CC_FLAGS = " ".join([
    "-O4,s",                # Optimize maximally for size
    "-enum int",
    "-char signed",
    "-proc arm7tdmi",
    "-gccext,on",
    "-fp soft",
    "-inline on,noauto",
    "-ipa file",
    "-lang=c99",
    "-Cpp_exceptions off",
    "-interworking",
    "-w off",
    "-sym on",
    "-gccinc",
    "-nolink",
    "-msgstyle gcc",
    "-DSDK_TS",
    "-DSDK_4M",
    "-DSDK_ARM7",
    "-DSDK_CW",
    "-DSDK_CW_FORCE_EXPORT_SUPPORT",
    "-DSDK_CODE_ARM",
    "-DSDK_FINALROM",
    "-DSDK_NOINIT",
    "-DSDK_PATCH3",         # Corrects the microphone samples
    "-DSP1P3_BUG_FOR_CONDITIONAL_ASM_INSTRUCTIONS", # The inline assembler of 2.0/sp1p2 needs branches instead
    "-include nitro.h",
])
# Flags for source files under these directories, instead of CC_FLAGS
DIR_CC_FLAGS = {
    "libs/lua": f"{CC_FLAGS} -str noreuse,nopool -lang=c",
    "libs/NitroSDK": NITRO_CC_FLAGS,
    "libs/NitroSystem": NITRO_CC_FLAGS,
    "libs/NitroWiFi": NITRO_CC_FLAGS,
    "libs/NitroDWC": NITRO_C90_CC_FLAGS,
    "libs/gamespy": NITRO_C90_CC_FLAGS,
    "libs/msl": MSL_CC_FLAGS,
    "libs/msl/src/MSL_Runtime": MSL_RUNTIME_CC_FLAGS,
    "libs/libcrypto": CRYPTO_CC_FLAGS,
    "arm7": ARM7_CC_FLAGS,
}
# Compiler version for source files under these directories, instead of MWCC_VERSION
DIR_MWCC_VERSIONS = {
    "libs/NitroSDK": "2.0/sp1p2",
    "libs/NitroSystem": "2.0/sp1p6",
    "libs/msl": "2.0/sp2p3",
    "libs/NitroWiFi": "2.0/sp1p2",
    "libs/NitroDWC/libraries/util": "2.0/sp1p5",
    "libs/gamespy": "2.0/sp2p3",
    "libs/libcrypto": "1.2/sp2p3",
    "arm7": "2.0/sp1p2",
}
# Passed to all modules and final arm9.o link
LD_FLAGS = " ".join([
    "-proc arm946e",        # Target processor
    "-dead",                # Strip unused code
    "-nostdlib",            # No C/C++ standard library
    "-interworking",        # Enable ARM/Thumb interworking
    "-Cpp_exceptions off",  # Leave out the exception tables of libraries built with exceptions
    "-map closure,unused",  # Generate map file
    "-msgstyle gcc",        # Use GCC-like messages (some IDEs will make file names clickable)
])
# Only passed to the module links
MODULE_LD_FLAGS = " ".join([
    "-library",             # Link as a static library
])
# Symbols that Nintendo's linker script defines and the one by dsd doesn't
LCF_SYMBOLS = {
    "SDK_IRQ_STACKSIZE": "0x800",   # Size of the IRQ stack
    "SDK_SYS_STACKSIZE": "0",       # The system stack takes the rest of the DTCM
    "SDK_SECTION_ARENA_ITCM_START": "ITCM_BSS_END",
    "SDK_SECTION_ARENA_DTCM_START": "DTCM_BSS_END",
    # Signatures of the overlays, after the data of the main module. The game has none, so the list is empty.
    "SDK_OVERLAY_DIGEST": "ARM9_DATA_END",
    "SDK_OVERLAY_DIGEST_END": "ARM9_DATA_END",
}
# Only passed to the final arm9.o link
ARM9_LD_FLAGS = " ".join([
    "-force_active Hash2Constants", # Keep code that is only used with fixed offsets
    "-m Entry",             # Set entry function
])
ARM7_LD_FLAGS = " ".join([
    "-proc arm7tdmi",
    "-dead",
    "-nostdlib",
    "-interworking",
    "-map closure,unused",
    "-msgstyle gcc",
    "-m _start",
])
DSD_OBJDIFF_ARGS = " ".join([
    "--scratch",                        # Metadata for creating decomp.me scratches
    "--custom-make ninja",              # Command for rebuilding files
])
DSD_BASE_FLAGS = " ".join([
    "--force-color", # Force color output
])


# Paths
current_path     = Path(__name__)
root_path        = current_path.parent
build_ninja_path = root_path / "build.ninja"
config_path      = root_path / "config"
build_path       = root_path / "build"
src_path         = root_path / "src"
libs_path        = root_path / "libs"
arm7_path        = root_path / "arm7"
script_path      = root_path / "script"
extract_path     = root_path / "extract"
tools_path       = root_path / "tools"
mwcc_root        = args.compiler or tools_path / "mwccarm"
mwcc_path        = mwcc_root / MWCC_VERSION


# Includes
includes = [
    root_path / "include",
    libs_path / "lua" / "src",  # Lua keeps its headers next to its source
]
for root, dirs, _ in os.walk(libs_path):
    for dir in dirs:
        if dir == "include":
            includes.append(Path(root) / dir)
arm7_includes = [
    arm7_path / "include",
    arm7_path / "include" / "nitro_wl" / "ARM7",
    *sorted((arm7_path / "libraries").glob("*/include")),
    arm7_path / "libraries" / "wm" / "include" / "ARM7",
    libs_path / "msl" / "include",
]
# For GCC and Clang, which preprocess the context for decomp.me and check the code in the editor
GNU_FLAGS = [
    "-nostdinc",
    "-D__MWERKS__=0x4000",
    "-D__arm",
    "-D__option(x)=__option_##x", # 0 for all options except the ones below
]
CLANG_FLAGS = [
    "-target", "armv5te-none-eabi",
    "-fms-extensions",
    "-fno-exceptions",
    "-fshort-wchar",
    "-fno-short-enums",
    "-fsigned-char",
    "-Wno-c99-designator",
]


# Platform info
platform = get_platform()
if platform is None:
    exit(1)
EXE = platform.exe
WINE = args.wine if platform.system != "windows" else ""


def quote(path: str) -> str:
    '''Quotes a path for a command in build.ninja'''
    return subprocess.list2cmdline([path]) if EXE else shlex.quote(path)


DSD = str(args.dsd or os.path.join('.', str(root_path / f"dsd{EXE}")))
OBJDIFF = os.path.join('.', str(root_path / f"objdiff-cli{EXE}"))
SJISWRAP = os.path.join('.', "sjiswrap.exe")
LD = os.path.join('.', str(mwcc_path / "mwldarm.exe"))
AS = os.path.join('.', str(mwcc_path / "mwasmarm.exe"))
BLOWFISH_KEY = "blowfish_key.bin"
PYTHON = quote(sys.executable)
DSD_COMMAND = quote(DSD)
WINE_COMMAND = quote(WINE) if WINE else ""


def compiler_version(source_file: Path) -> str:
    version = MWCC_VERSION
    for dir, dir_version in DIR_MWCC_VERSIONS.items():
        if source_file.is_relative_to(root_path / dir):
            version = dir_version
    return version


def compiler_path(version: str) -> str:
    return os.path.join('.', str(mwcc_root / version / "mwccarm.exe"))


def compiler_flags(source_file: Path) -> str:
    flags = CC_FLAGS + (" -lang=c++" if is_cpp(source_file) else " -lang=c")
    for dir, dir_flags in DIR_CC_FLAGS.items():
        if source_file.is_relative_to(root_path / dir):
            flags = dir_flags
    return flags


def compiler_includes(source_file: Path) -> list[Path]:
    return arm7_includes if source_file.is_relative_to(arm7_path) else includes


def gnu_flags(source_file: Path, game_version: str) -> list[str]:
    '''The macros and included files among the compiler flags, for GCC and Clang'''
    flags = shlex.split(compiler_flags(source_file))
    macros = [flag for flag in flags if flag.startswith("-D")]
    headers = [arg for flag, header in zip(flags, flags[1:]) if flag == "-include" for arg in (flag, header)]
    options = ["-D__option_wchar_type=1"] if "-lang=c++" in flags else []
    return [*GNU_FLAGS, *(f"-I{include}" for include in compiler_includes(source_file)), *options, f"-D{game_version}", *macros, *headers]


class Project:
    def __init__(self, game_version: str, *, platform: Platform, delinks_json: Any | None):
        self.game_version = game_version
        '''Version of the game'''
        self.game_config = config_path / game_version
        '''Root directory for dsd configs'''

        self.platform = platform
        '''Host platform information'''
        self.delinks_json = delinks_json
        '''Delinks JSON data from dsd'''

        self.game_build = build_path / game_version
        '''Path to build directory'''
        self.game_extract = extract_path / game_version
        '''Path to extract directory'''

        self.delinks_files = get_config_files(self.game_config, "delinks.txt")
        '''Paths to every delinks.txt file'''
        self.relocs_files = get_config_files(self.game_config, "relocs.txt")
        '''Paths to every relocs.txt file'''
        self.symbols_files = get_config_files(self.game_config, "symbols.txt")
        '''Paths to every symbols.txt file'''

    def dsd_configs(self) -> list[str]:
        return self.delinks_files + self.relocs_files + self.symbols_files

    def arm9_config_yaml(self) -> Path:
        return self.game_config / "arm9" / "config.yaml"

    def baserom(self) -> Path:
        return extract_path / f'baserom_{GAME}_{self.game_version}.nds'

    def build_rom(self) -> str:
        return f"{GAME}_{self.game_version}.nds"

    def baserom_config(self) -> Path:
        return self.game_extract / 'config.yaml'

    def build_rom_config(self) -> Path:
        return self.game_build / "build" / "rom_config.yaml"

    def source_files(self) -> Generator[Path, None, None]:
        yield from get_c_cpp_files([src_path, libs_path, arm7_path])

    def source_object_files(self) -> list[str]:
        files: list[str] = []
        for source_file in [*self.source_files(), *get_asm_files([src_path, libs_path, arm7_path])]:
            src_obj_path = self.game_build / source_file
            files.append(str(src_obj_path.with_suffix(".o")))
        return files

    def arm9_o(self) -> Path:
        return self.game_build / "arm9.o"

    def arm7_o(self) -> Path:
        return self.game_build / "arm7.o"

    def arm7_bin(self) -> Path:
        return self.game_build / "build" / "arm7.bin"

    def scripts_dir(self) -> Path:
        return self.game_build / "script"

    def scripts_sha1(self) -> Path:
        return self.game_build / "script.sha1"

    def rom_files_dir(self) -> Path:
        return self.game_build / "build" / "files"

    def rom_files_stamp(self) -> Path:
        return self.game_build / "build" / "files.ok"

    def arm9_disassembly_dir(self) -> Path:
        return self.game_build / "asm"

    def objdiff_report(self) -> Path:
        return self.game_build / "report.json"

    def files(self) -> list[dict[str, str]]:
        if self.delinks_json is None:
            return []
        return self.delinks_json['files']

    def delink_files(self) -> list[str]:
        # dsd also lists gaps that it doesn't write, because source files cover the whole module
        return sorted({file['delink_file'] for file in self.files() if not file['name'].startswith("_dsd_gap")})

    def scratch_file(self) -> Path:
        '''Compiler and flags of each source file, for objdiff.json'''
        return self.game_build / "scratch.json"

    def arm9_lcf_file(self) -> str:
        if self.delinks_json is None:
            return ""
        return self.delinks_json['arm9_lcf_file']

    def arm9_link_lcf_file(self) -> Path:
        '''Linker script with the changes of tools/lcf_symbols.py'''
        return self.game_build / "arm9_link.lcf"

    def arm9_objects_file(self) -> str:
        if self.delinks_json is None:
            return ""
        return self.delinks_json['arm9_objects_file']


def check_can_run_dsd() -> bool:
    try:
        output = subprocess.run([DSD, "--version"], capture_output=True, text=True, check=True)
        version = output.stdout.strip().split(" ")[-1]
        if not version.startswith("v"):
            version = "v" + version

        # If it's not the correct version, Ninja will download it and then rerun this script
        return version == DSD_VERSION or args.dsd is not None
    except subprocess.CalledProcessError:
        return False
    except FileNotFoundError:
        return False


def main():
    if platform is None:
        return

    if not (config_path / args.version).is_dir():
        print(f"Version '{args.version}' not recognized")
        exit(1)

    delinks_json = None
    can_run_dsd = check_can_run_dsd()
    if can_run_dsd:
        out = subprocess.run([
            DSD,
            "--force-color",
            "json",
            "delinks",
            "--config-path", config_path / args.version / "arm9" / "config.yaml"
        ], capture_output=True, text=True)
        if out.returncode != 0:
            print(f"Error running dsd:\n{out.stderr.strip()}")
            exit(1)
        delinks_json = json.loads(out.stdout)

    project = Project(args.version, platform=platform, delinks_json=delinks_json)
    write_scratch_file(project)

    with build_ninja_path.open("w", encoding="utf-8") as file:
        n = ninja_syntax.Writer(file)

        n.rule(
            name="download_tool",
            command=f'{PYTHON} tools/download_tool.py $tool $tag --path $path'
        )
        n.newline()

        n.rule(
            name="extract",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} rom extract --rom $in --output-path $output_path --arm7-bios {BLOWFISH_KEY}"
        )
        n.newline()

        n.rule(
            name="delink",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} delink --config-path $config_path"
        )
        n.newline()

        n.rule(
            name="disassemble",
            command=f"{PYTHON} tools/disassemble.py --dsd {DSD_COMMAND} --config-path $config_path --asm-path $output_path"
        )
        n.newline()

        # -MMD excludes all includes instead of just system includes for some reason, so use -MD instead.
        mwcc_cmd = f'{WINE_COMMAND} {SJISWRAP} "$cc" $cc_flags $includes -d $game_version -MD -c $in -o $basedir'
        mwcc_implicit = [SJISWRAP]
        if platform.system != "windows":
            transform_dep = "tools/transform_dep.py"
            mwcc_cmd += f" && {PYTHON} {transform_dep} $basefile.d $basefile.d"
            mwcc_implicit.append(transform_dep)
            if WINE == DEFAULT_WIBO_PATH:
                mwcc_implicit.append(WINE)
        n.rule(
            name="mwcc",
            command=mwcc_cmd,
            depfile="$basefile.d",
        )
        n.newline()

        n.rule(
            name="mwasm",
            command=f'{WINE_COMMAND} "{AS}" $as_flags -c $in -o $out'
        )
        n.newline()

        n.rule(
            name="lcf",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} lcf -c $config_path"
        )
        n.newline()

        lcf_symbols = " ".join(f"{name}={value}" for name, value in LCF_SYMBOLS.items())
        n.rule(
            name="lcf_symbols",
            command=f"{PYTHON} tools/lcf_symbols.py --no-keep .exceptix --end-symbol SDK_MAIN_ARENA_LO $in $out {lcf_symbols}"
        )
        n.newline()

        n.rule(
            name="mwld",
            command=f'{PYTHON} tools/link.py $out {WINE_COMMAND} "{LD}" {LD_FLAGS} $extra_ld_flags @$objects_file $lcf_file -o $out'
        )
        n.newline()

        n.rule(
            name="mwld_arm7",
            command=f'{PYTHON} tools/link.py $out {WINE_COMMAND} "{LD}" {ARM7_LD_FLAGS} @$out.txt $lcf_file -o $out',
            rspfile="$out.txt",
            rspfile_content="$in_newline",
        )
        n.newline()

        n.rule(
            name="scripts",
            command=f"{PYTHON} tools/build_scripts.py {script_path.name} $output_path --padding $padding_file --sha1 $out --depfile $out.d",
            depfile="$out.d",
        )
        n.newline()

        n.rule(
            name="check_scripts",
            command=f"{PYTHON} tools/check_scripts.py $in -c $sha1_file",
        )
        n.newline()

        n.rule(
            name="rom_files",
            command=f"{PYTHON} tools/rom_files.py $extracted_path $script_path $output_path --stamp $out --depfile $out.d",
            depfile="$out.d",
        )
        n.newline()

        n.rule(
            name="rom_config",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} rom config --elf $in --config $config_path && {PYTHON} tools/rom_config.py $out arm7_bin=$arm7_bin files_dir=$files_dir"
        )
        n.newline()

        n.rule(
            name="rom_build",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} rom build --config $in --rom $out --arm7-bios {BLOWFISH_KEY}"
        )
        n.newline()

        n.rule(
            name="objdiff",
            command=f"{PYTHON} tools/objdiff_config.py $out $scratch_file {DSD_COMMAND} {DSD_BASE_FLAGS} objdiff --stdout --config-path $config_path {DSD_OBJDIFF_ARGS}"
        )
        n.newline()

        n.rule(
            name="objdiff_report",
            command=f"{quote(OBJDIFF)} report generate -o $out"
        )
        n.newline()

        n.rule(
            name="m2ctx",
            command=f"{PYTHON} tools/m2ctx.py -f $out $in -- $flags"
        )
        n.newline()

        n.rule(
            name="check_modules",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} check modules --config-path $config_path --fail"
        )
        n.newline()

        n.rule(
            name="check_symbols",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} check symbols --config-path $config_path --elf-path $elf_path --fail --max-lines 20"
        )
        n.newline()

        n.rule(
            name="apply",
            command=f"{DSD_COMMAND} {DSD_BASE_FLAGS} apply --config-path $config_path --elf-path $elf_path"
        )
        n.newline()

        n.rule(
            name="sha1",
            command=f"{PYTHON} tools/sha1.py $in -c $sha1_file"
        )
        n.newline()

        n.rule(
            name="check_baserom",
            command=f"{PYTHON} tools/sha1.py $in -c $sha1_file --stamp $out"
        )
        n.newline()

        n.rule(
            name="check_sources",
            command=f"{PYTHON} tools/check_sources.py --dsd {DSD_COMMAND} --config-path $config_path"
        )
        n.newline()

        configure_cmdline = subprocess.list2cmdline(sys.argv[1:])
        n.rule(
            name="configure",
            command=f"{PYTHON} tools/configure.py {configure_cmdline}",
            generator=True
        )
        n.newline()

        create_compilation_database(project)

        add_download_tool_builds(n, project)
        add_configure_build(n, project)

        if can_run_dsd:
            add_extract_build(n, project)
            add_delink_and_lcf_builds(n, project)
            add_disassemble_builds(n, project)
            add_mwcc_builds(n, project, mwcc_implicit)
            add_mwasm_builds(n, project)
            add_arm7_builds(n, project)
            add_script_builds(n, project)
            add_mwld_and_rom_builds(n, project)
            add_check_builds(n, project)
            add_objdiff_builds(n, project)
            add_apply_build(n, project)

            n.default(["objdiff", "check", "sha1"])
        else:
            n.default(["download_tools"])


def add_download_tool_builds(n: ninja_syntax.Writer, project: Project):
    downloads: list[str] = []

    if args.dsd is None:
        downloads.append(DSD)
        n.build(
            rule="download_tool",
            outputs=DSD,
            variables={
                "tool": "dsd",
                "tag": DSD_VERSION,
                "path": DSD,
            },
        )
        n.newline()

    downloads.append(OBJDIFF)
    n.build(
        rule="download_tool",
        outputs=OBJDIFF,
        variables={
            "tool": "objdiff",
            "tag": OBJDIFF_VERSION,
            "path": OBJDIFF,
        }
    )
    n.newline()

    if args.compiler is None:
        compilers = [compiler_path(version) for version in sorted({MWCC_VERSION, *DIR_MWCC_VERSIONS.values()})] + [LD, AS]
        downloads.extend(compilers)
        n.build(
            rule="download_tool",
            outputs=compilers,
            variables={
                "tool": "mwccarm",
                "tag": "latest",
                "path": str(tools_path),
            },
        )
        n.newline()

    if project.platform.system != "windows" and WINE == DEFAULT_WIBO_PATH:
        downloads.append(WINE)
        n.build(
            rule="download_tool",
            outputs=WINE,
            variables={
                "tool": "wibo",
                "tag": WIBO_VERSION,
                "path": WINE,
            },
        )
        n.newline()

    downloads.append(SJISWRAP)
    n.build(
        rule="download_tool",
        outputs=SJISWRAP,
        variables={
            "tool": "sjiswrap",
            "tag": SJISWRAP_VERSION,
            "path": SJISWRAP,
        }
    )

    n.newline()

    downloads.append(BLOWFISH_KEY)
    n.build(
        rule="download_tool",
        outputs=BLOWFISH_KEY,
        variables={
            "tool": "blowfish_key",
            "tag": NDSTOOL_COMMIT,
            "path": BLOWFISH_KEY,
        }
    )
    n.newline()

    n.build(
        inputs=downloads,
        rule="phony",
        outputs="download_tools",
    )
    n.newline()


def add_extract_build(n: ninja_syntax.Writer, project: Project):
    if not args.no_extract:
        baserom_check = str(project.game_build / "baserom.ok")
        n.build(
            inputs=str(project.baserom()),
            rule="check_baserom",
            outputs=baserom_check,
            variables={
                "sha1_file": str(Path(project.build_rom()).with_suffix(".sha1")),
            }
        )
        n.newline()

        n.build(
            inputs=str(project.baserom()),
            implicit=[DSD, BLOWFISH_KEY, baserom_check],
            rule="extract",
            outputs=str(project.baserom_config()),
            variables={
                "output_path": str(project.game_extract)
            }
        )
        n.newline()


def add_arm7_builds(n: ninja_syntax.Writer, project: Project):
    lcf_file = str(arm7_path / "arm7.lcf")
    sources = [*get_c_cpp_files([arm7_path]), *get_asm_files([arm7_path])]
    # The division routines are the same ones as in the ARM9 program
    sources += [libs_path / "msl" / "src" / "Mathlib" / f"{name}.s" for name in ("_ll_div", "_s32_div_f", "_u32_div_f")]
    # The linker places .wram sections in the order of the objects
    order = re.findall(r"(\w+)\.o \(\.text\)", (arm7_path / "arm7.lcf").read_text())
    sources.sort(key=lambda source: order.index(source.stem) if source.stem in order else len(order))
    n.build(
        inputs=[str((project.game_build / source).with_suffix(".o")) for source in sources],
        implicit=[lcf_file, LD, "tools/link.py", *([WINE] if WINE == DEFAULT_WIBO_PATH else [])],
        rule="mwld_arm7",
        outputs=str(project.arm7_o()),
        implicit_outputs=str(project.arm7_bin()),
        variables={
            "lcf_file": lcf_file,
        }
    )
    n.newline()

    n.build(
        inputs=str(project.arm7_bin()),
        rule="sha1",
        outputs="check_arm7",
        variables={
            "sha1_file": str(project.game_config / "arm7" / "arm7.sha1"),
        },
    )
    n.newline()


def add_script_builds(n: ninja_syntax.Writer, project: Project):
    sha1_file = str(project.game_config / "script.sha1")
    padding_file = str(project.game_config / "script_padding.json")
    n.build(
        implicit=["tools/build_scripts.py", "tools/script_tables.py", "tools/depfile.py", padding_file],
        rule="scripts",
        outputs=str(project.scripts_sha1()),
        variables={
            "output_path": str(project.scripts_dir()),
            "padding_file": padding_file,
        },
    )
    n.newline()

    n.build(
        inputs=str(project.scripts_sha1()),
        implicit=["tools/check_scripts.py", sha1_file],
        rule="check_scripts",
        outputs="check_scripts",
        variables={
            "sha1_file": sha1_file,
        },
    )
    n.newline()

    n.build(
        inputs=str(project.scripts_sha1()),
        implicit=["tools/rom_files.py", "tools/depfile.py", str(project.baserom_config())],
        rule="rom_files",
        outputs=str(project.rom_files_stamp()),
        variables={
            "extracted_path": str(project.game_extract / "files"),
            "script_path": str(project.scripts_dir()),
            "output_path": str(project.rom_files_dir()),
        },
    )
    n.newline()


def add_mwld_and_rom_builds(n: ninja_syntax.Writer, project: Project):
    n.comment("Run linker")
    objects_to_link = [file['object_to_link'] for file in project.files() if not file['name'].startswith("_dsd_gap")]
    elf_file = str(project.arm9_o())
    lcf_file = str(project.arm9_link_lcf_file())
    objects_file = project.arm9_objects_file()
    if len(objects_to_link) > 0:
        n.build(
            inputs=[*objects_to_link, lcf_file, objects_file],
            implicit=[LD, "delink", "tools/link.py", *([WINE] if WINE == DEFAULT_WIBO_PATH else [])],
            rule="mwld",
            outputs=elf_file,
            variables={
                'extra_ld_flags': ARM9_LD_FLAGS,
                'lcf_file': lcf_file,
                'objects_file': str(objects_file),
            }
        )
        n.newline()

    n.build(
        inputs=elf_file,
        rule="phony",
        outputs="arm9",
    )
    n.newline()

    rom_config_file = str(project.build_rom_config())
    n.build(
        inputs=elf_file,
        implicit=[DSD, "tools/rom_config.py"],
        rule="rom_config",
        outputs=rom_config_file,
        variables={
            "arm7_bin": project.arm7_bin().name,
            "files_dir": project.rom_files_dir().name,
            "config_path": str(project.arm9_config_yaml()),
        }
    )
    n.newline()

    rom_file = project.build_rom()
    n.build(
        inputs=rom_config_file,
        implicit=[DSD, BLOWFISH_KEY, str(project.arm7_bin()), str(project.rom_files_stamp())],
        rule="rom_build",
        outputs=rom_file,
    )
    n.newline()

    n.build(
        inputs=rom_file,
        rule="phony",
        outputs="rom",
    )
    n.newline()

    n.build(
        inputs=rom_file,
        rule="sha1",
        variables={
            "sha1_file": str(Path(rom_file).with_suffix(".sha1")),
        },
        outputs="sha1",
    )
    n.newline()


def add_mwcc_builds(n: ninja_syntax.Writer, project: Project, mwcc_implicit: list[str]):
    for source_file in project.source_files():
        src_obj_path = project.game_build / source_file
        cc = compiler_path(compiler_version(source_file))
        n.build(
            inputs=str(source_file),
            implicit=[cc, *mwcc_implicit],
            rule="mwcc",
            outputs=str(src_obj_path.with_suffix(".o")),
            variables={
                "cc": cc,
                "game_version": project.game_version,
                "cc_flags": compiler_flags(source_file),
                "includes": " ".join(f"-i {include}" for include in compiler_includes(source_file)),
                "basedir": os.path.dirname(src_obj_path),
                "basefile": str(src_obj_path.with_suffix("")),
            },
        )
        n.newline()

        extension = source_file.suffix
        ctx_file = str(src_obj_path.with_suffix(f".ctx{extension}"))
        n.build(
            inputs=str(source_file),
            implicit="tools/m2ctx.py",
            rule="m2ctx",
            outputs=ctx_file,
            variables={
                "flags": " ".join(map(quote, gnu_flags(source_file, project.game_version))),
            },
        )
        n.newline()


def add_mwasm_builds(n: ninja_syntax.Writer, project: Project):
    implicit = [AS]
    if platform.system != "windows" and WINE == DEFAULT_WIBO_PATH:
        implicit.append(WINE)
    implicit += map(str, sorted([*libs_path.rglob("*.inc"), *arm7_path.rglob("*.inc")]))
    for source_file in get_asm_files([src_path, libs_path, arm7_path]):
        n.build(
            inputs=str(source_file),
            implicit=implicit,
            rule="mwasm",
            outputs=str((project.game_build / source_file).with_suffix(".o")),
            variables={
                "as_flags": ARM7_AS_FLAGS if source_file.is_relative_to(arm7_path) else AS_FLAGS,
            },
        )
        n.newline()


def get_asm_files(dirs: list[Path]):
    for dir in dirs:
        yield from dir.rglob("*.s")


def get_c_cpp_files(dirs: list[Path]):
    for dir in dirs:
        for root, _, files in os.walk(dir):
            root = Path(root)
            for file in files:
                if is_cpp(file) or is_c(file):
                    yield root / file


def is_cpp(name: str | Path):
    return Path(name).suffix in [".cpp"]


def is_c(name: str | Path):
    return Path(name).suffix in [".c"]


def add_delink_and_lcf_builds(n: ninja_syntax.Writer, project: Project):
    rom_config = str(project.baserom_config())
    delink_files = project.delink_files()
    if len(delink_files) > 0:
        n.comment("Delink ELF binaries when any delinks.txt file is modified")
        n.build(
            inputs=project.dsd_configs() + [rom_config],
            implicit=DSD,
            rule="delink",
            outputs=delink_files,
            variables={
                "config_path": str(project.arm9_config_yaml()),
            }
        )
        n.newline()

        n.build(
            inputs=delink_files,
            rule="phony",
            outputs="delink"
        )
        n.newline()

    lcf_file = project.arm9_lcf_file()
    objects_file = project.arm9_objects_file()
    n.build(
        inputs=project.delinks_files + [str(rom_config)],
        implicit=DSD,
        rule="lcf",
        outputs=[lcf_file, objects_file],
        variables={
            "config_path": str(project.arm9_config_yaml()),
        }
    )
    n.newline()

    n.build(
        inputs=lcf_file,
        implicit="tools/lcf_symbols.py",
        rule="lcf_symbols",
        outputs=str(project.arm9_link_lcf_file()),
    )
    n.newline()


def add_disassemble_builds(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=project.dsd_configs(),
        implicit=[DSD, "tools/disassemble.py", str(project.baserom_config())],
        rule="disassemble",
        outputs="dis",
        variables={
            "config_path": str(project.arm9_config_yaml()),
            "output_path": str(project.arm9_disassembly_dir()),
        }
    )
    n.newline()


def add_check_builds(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=str(project.arm9_o()),
        rule="check_modules",
        outputs="check_modules",
        variables={
            "config_path": str(project.arm9_config_yaml()),
        },
    )
    n.newline()

    n.build(
        inputs=str(project.arm9_o()),
        rule="check_symbols",
        outputs="check_symbols",
        variables={
            "config_path": str(project.arm9_config_yaml()),
            "elf_path": str(project.arm9_o()),
        },
    )
    n.newline()

    n.build(
        inputs=project.delinks_files,
        implicit=[DSD, "tools/check_sources.py"],
        rule="check_sources",
        outputs="check_sources",
        variables={
            "config_path": str(project.arm9_config_yaml()),
        },
    )
    n.newline()

    n.build(
        inputs=project.source_object_files(),
        rule="phony",
        outputs="objects",
    )
    n.newline()

    n.build(
        inputs=["check_modules", "check_symbols", "check_sources", "check_arm7", "check_scripts"],
        rule="phony",
        outputs="check",
    )
    n.newline()


def add_objdiff_builds(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=project.dsd_configs(),
        implicit=[DSD, "tools/objdiff_config.py", str(project.scratch_file())] + project.delink_files(),
        rule="objdiff",
        outputs="objdiff.json",
        variables={
            "scratch_file": str(project.scratch_file()),
            "config_path": str(project.arm9_config_yaml()),
        }
    )
    n.newline()

    n.build(
        inputs="objdiff.json",
        rule="phony",
        outputs="objdiff",
    )
    n.newline()

    delink_files = project.delink_files()
    n.build(
        inputs=["objdiff.json"],
        implicit=[OBJDIFF] + delink_files + project.source_object_files(),
        rule="objdiff_report",
        outputs=str(project.objdiff_report()),
    )
    n.newline()

    n.build(
        inputs=str(project.objdiff_report()),
        rule="phony",
        outputs="report",
    )
    n.newline()


def add_configure_build(n: ninja_syntax.Writer, project: Project):
    this_file = str(Path(__file__).resolve())
    n.build(
        outputs="build.ninja",
        rule="configure",
        implicit=[
            this_file,
            # Require dsd to exist when rerunning configure.py
            DSD,
            *project.dsd_configs(),
            str(arm7_path / "arm7.lcf"),
        ]
    )


def add_apply_build(n: ninja_syntax.Writer, project: Project):
    n.build(
        inputs=project.dsd_configs() + [str(project.arm9_o())],
        implicit=DSD,
        rule="apply",
        outputs="apply",
        variables={
            "config_path": str(project.arm9_config_yaml()),
            "elf_path": str(project.arm9_o()),
        }
    )
    n.newline()


def get_config_files(game_config: Path, name: str) -> list[str]:
    return [
        f"{root}/{file}"
        for root, _, files in os.walk(game_config)
        for file in files
        if file == name
    ]


def write_scratch_file(project: Project):
    scratches = {}
    for source_file in project.source_files():
        compiler = DECOMP_ME_COMPILERS.get(compiler_version(source_file))
        if compiler is None:
            continue
        # The context for decomp.me already has the contents of the included header
        flags = re.sub(r"-include \S+ ?", "", compiler_flags(source_file)).strip()
        scratches[source_file.as_posix()] = {
            "compiler": compiler,
            "c_flags": flags,
        }
    contents = json.dumps(scratches, indent=2)
    path = project.scratch_file()
    if not path.exists() or path.read_text() != contents:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(contents)


def create_compilation_database(project: Project):
    db_path = root_path / "compile_commands.json"
    db: list[dict] = []
    abs_root_path = root_path.absolute()
    for src_file in project.source_files():
        cpp = "-lang=c++" in compiler_flags(src_file)
        db.append({
            "directory": str(abs_root_path),
            "arguments": [
                "clang", *CLANG_FLAGS, *gnu_flags(src_file, project.game_version),
                "-x", "c++" if cpp else "c", "-std=gnu++98" if cpp else "-std=gnu99", "-c", str(src_file)
            ],
            "file": str(src_file)
        })
    with db_path.open("w") as f:
        f.write(json.dumps(db))


if __name__ == "__main__":
    main()
