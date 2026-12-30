# Build system

`tools/configure.py` generates `build.ninja`, and `ninja` runs the steps below. The structure comes from [zeldaret/ph](https://github.com/zeldaret/ph).

1. **Extract.** [`ds-rom`](https://github.com/AetiasHax/ds-rom) unpacks your ROM into `extract/usa/`: the ARM9 program with its ITCM and DTCM, the ARM9 overlays, the ARM7 program, the banner and the game's files. First, `tools/sha1.py` checks that your ROM is the supported one.
2. **Delink.** [`dsd`](https://github.com/AetiasHax/ds-decomp) splits each module into object files, following the `delinks.txt`, `symbols.txt` and `relocs.txt` files in `config/usa/`. Address ranges that no source file claims become `_dsd_gap` objects. The only ones left are the filler between the [BIOS calls](#bios-calls) and the game's keys for Nintendo's online service (`gDwcGameName` and `gDwcGameSecret`).
3. **Compile.** `mwccarm` compiles the C and C++ files in `src/`, `libs/` and `arm7/`, and `mwasmarm` assembles the `.s` files. `ninja objects` stops after this step and needs no ROM. `tools/build_scripts.py` compiles the [Lua scripts](scripts.md#source) and builds the [data tables](scripts.md#data-tables) from them.
4. **Link.** `dsd` writes a linker script, `tools/lcf_symbols.py` adds the symbols in `LCF_SYMBOLS` to it and changes it for the [exception index](#compiler) and the [BIOS calls](#bios-calls), and `mwldarm` links the objects in their original order. A file marked `complete` in `delinks.txt` is linked from its compiled source. Any other file is linked from its delinked object. The ARM7 program has [its own link](#arm7-program).
5. **Build the ROM.** `ds-rom` packs the linked modules and the files of the game into `rods_usa.nds`. `tools/rom_files.py` puts these files together in `build/usa/build/files/`: the compiled scripts, the data tables, and everything else from `extract/usa/files/`.
6. **Check.** `dsd` compares every module and symbol with the original, and `tools/sha1.py` checks the ROM. Any difference fails the build. `tools/check_sources.py` fails if a source file is in no `delinks.txt` or missing from `arm7/arm7.lcf`, and lists the files that are not marked `complete`. Without that list, a ROM could be right only because it contains the original code.

## Modules

The original DS has 4 MB of RAM for code, variables and loaded files. The main module takes 1.36 MB of it, including its uninitialized variables. The overlays add up to 1.34 MB, or 1.91 MB with their uninitialized variables, so the game only loads the ones it needs. See [overlays.md](overlays.md).

A module has these sections:

| Section | Contents |
| --- | --- |
| `.text` | Functions |
| `.init` | Static initializers, which construct global C++ objects |
| `.rodata` | Constants |
| `.ctor` | List of static initializers |
| `.data` | Initialized variables, strings, vtables and type info |
| `.bss` | Uninitialized variables |

Only the main module has a static initializer. It also has sections for the [BIOS calls](#bios-calls) in front of `.text`. The ITCM and DTCM are small, fast memories: the ITCM holds code, and the DTCM holds variables.

## Compiler

The game is compiled with mwccarm 2.0/sp2p2 and the flags in `tools/configure.py`. [provenance.md](provenance.md#compiler) explains how they were identified. `DIR_CC_FLAGS` and `DIR_MWCC_VERSIONS` set the flags and the compiler version of a directory, for libraries that were built differently.

Files that end in `.s` are assembled with mwasmarm, which comes with the compiler. The software floating point and 64-bit division routines of Metrowerks need it, because they have entry points in the middle of functions, and the inline assembler of the compiler cannot define those. `_drsb`, `_frsb`, `_drdiv` and `_frdiv` are labels in `symbols.txt` instead of functions, because `dsd` rejects functions that start with an `eor` instruction.

The linker removes unused functions and variables (`-dead`), as the original link did. Code that is present in the ROM must therefore be referenced from somewhere. If a module shrinks unexpectedly, look for a missing or wrong relocation.

The ROM contains the exception runtime of Metrowerks, but its exception index (`.exceptix`) is empty. The game was therefore probably linked with C++ exceptions off, and `-Cpp_exceptions off` in `LD_FLAGS` gives the same result. `dsd` always asks the linker to keep that section, so `tools/lcf_symbols.py` removes it from the `KEEP_SECTION` list of the linker script.

## Nitro libraries

The files under `libs/Nitro*` keep the names and the layout of Nintendo's libraries. They were changed where dsd links differently from Nintendo's linker script:

- The startup parameters at `0x02000ba0` (`BuildInfo`) and the version strings of the libraries after them are data, but they lie in the middle of `.text`, where dsd can't place another section. `BuildInfo` is therefore an asm function in `crt0.c` instead of an array, and `version.s` defines all five version strings. In Nintendo's libraries, each library defines its own string in a section `.version`, and the linker script puts these sections after `crt0`.
- dsd looks for the symbols `Entry`, `BuildInfo` and `AutoloadCallback`. `nitro/init/crt0.h` maps the SDK's names to them.
- `SDK_AUTOLOAD_DTCM_START` is `__DTCM_LO` in dsd's linker script. `LCF_SYMBOLS` in `tools/configure.py` defines the symbols for the stacks, the memory arenas and the signatures of the overlays, which dsd doesn't have.
- dsd links uninitialized DTCM variables from the section `.dtcm` of a source file of the main module, but it can't link initialized ones. The interrupt table (`OS_IRQTable`) is therefore in a file of its own, `os_irqTable_dtcm.c`, which belongs to the DTCM module.
- `DGTi_hash2_arm4_small` in `sha1s-arm4cw.c` loads the constants in front of it with fixed offsets, so the linker sees no reference to them. `-force_active` in `ARM9_LD_FLAGS` keeps them.

Source files that contain no code from the ROM were left out, and so were the headers that only they need.

## BIOS calls

The first 2 KB of the ARM9 code contain the BIOS calls of NitroSDK (`SVC_*`): 18 functions of two or three instructions with filler between them.

| Address | Bytes | Contents |
| --- | --- | --- |
| `0x02000000` | 14 | A fixed pattern. In the ROM, the first 8 bytes are an ID, which the BIOS checks and overwrites with the pattern. |
| `0x0200000e` | 2 | CRC-16 of the 2,032 bytes that follow, with the start value `0xffff` |
| `0x02000010` | 2,030 | The functions (78 bytes) and 19 pieces of filler (1,952 bytes) |
| `0x020007fe` | 2 | Zero |

The filler looks random. It is different in each of the nine games that were compared, and so is the order of the functions. Tests for repeated parts, linear congruential generators, shift registers and the Mersenne Twister found no pattern in it, and [GBATEK](https://problemkaputt.de/gbatek-ds-cartridge-secure-area.htm) doesn't know one either. The build therefore takes the filler from your ROM, and `secure.s` contains everything else.

Ten of the functions start at an address that isn't a multiple of 4, but the assembler, dsd and the linker align code to 4 bytes. They get there like this:

- In `delinks.txt`, each function is a section of its own, and so is each piece of filler (`.filler0` to `.filler18`). The filler is declared as `rodata`, because dsd aligns the pieces of all code sections to 4 bytes. The progress report therefore counts it as data that isn't built from source.
- `.option alignment off` in `secure.s` keeps the assembler from filling up each section to a multiple of 4 bytes.
- `tools/lcf_symbols.py` changes the alignment of these sections to 2 bytes in the linker script. It also adds them to the `KEEP_SECTION` list, because the linker would remove the filler, which nothing refers to.

## ARM7 program

`ninja check_arm7` builds the program of the second processor, `build/usa/build/arm7.bin`, and compares its SHA-1 with `config/usa/arm7/arm7.sha1`. It needs no ROM. `tools/rom_config.py` then makes the ROM use this file instead of the extracted one.

`dsd` has no part in it, because nothing is taken from the original program: all of it comes from the files in `arm7/`, and three division routines from `libs/msl`. The linker script `arm7/arm7.lcf` is therefore written by hand. It gives the order of the files, and these details matter:

- `* (.wram)` has to be a wildcard. If the files are listed one by one, the linker adds empty stubs in front of calls to these functions.
- The linker places the `.wram` sections in the order of the objects on the command line, so `tools/configure.py` sorts them like the linker script.
- A few functions of the wireless driver are in the WRAM and the rest in the main memory, so the script names them with `OBJECT`.

`arm7/` has its own copies of the NitroSDK files that both processors use, such as `os_thread.c`. Those in `libs/NitroSDK` only contain the ARM9 side.

## Secure area key

The ROM header holds a checksum of the *encrypted* secure area, so building the ROM needs the key table that the DS keeps in its ARM7 BIOS. `tools/download_tool.py` takes that table from the source code of [ndstool](https://github.com/devkitPro/ndstool) and writes it to `blowfish_key.bin`. No BIOS dump is needed.

## Tool versions

`tools/configure.py` sets the versions, and `tools/download_tool.py` holds the SHA-256 of each download. Update both together. wibo stays at 1.1.0 because sjiswrap 1.2.2, which converts source files to Shift JIS for the compiler, crashes under wibo 1.2.0 and 1.3.0.
