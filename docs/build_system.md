# Build system

`tools/configure.py` generates `build.ninja`, and `ninja` runs the steps below. The structure comes from [zeldaret/ph](https://github.com/zeldaret/ph).

1. **Extract.** [`ds-rom`](https://github.com/AetiasHax/ds-rom) unpacks your ROM into `extract/usa/`: the ARM9 program with its ITCM and DTCM, the ARM9 overlays, the ARM7 program, the banner and the game's files. The ARM7 program is not decompiled in this project. First, `tools/sha1.py` checks that your ROM is the supported one.
2. **Delink.** [`dsd`](https://github.com/AetiasHax/ds-decomp) splits each module into object files, following the `delinks.txt`, `symbols.txt` and `relocs.txt` files in `config/usa/`. Address ranges that no source file claims become `_dsd_gap` objects.
3. **Compile.** `mwccarm` compiles the C and C++ files in `src/` and `libs/`, and `mwasmarm` assembles the `.s` files. `ninja objects` stops after this step and needs no ROM.
4. **Link.** `dsd` writes a linker script, `tools/lcf_symbols.py` adds the symbols in `LCF_SYMBOLS` to it and removes `.exceptix` from its `KEEP_SECTION` list, and `mwldarm` links the objects in their original order. A file marked `complete` in `delinks.txt` is linked from its compiled source. Any other file is linked from its delinked object.
5. **Build the ROM.** `ds-rom` packs the linked modules and the extracted files into `rods_usa.nds`.
6. **Check.** `dsd` compares every module and symbol with the original, and `tools/sha1.py` checks the ROM. Any difference fails the build. `tools/check_sources.py` fails if a source file is in no `delinks.txt`, and lists the files that are not marked `complete`. Without that list, a ROM could be right only because it contains the original code.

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

Only the main module has a static initializer. The ITCM and DTCM are small, fast memories: the ITCM holds code, and the DTCM holds variables.

## Compiler

The game is compiled with mwccarm 2.0/sp2p2 and the flags in `tools/configure.py`. [provenance.md](provenance.md#compiler) explains how they were identified. `DIR_CC_FLAGS` and `DIR_MWCC_VERSIONS` set the flags and the compiler version of a directory, for libraries that were built differently.

Files that end in `.s` are assembled with mwasmarm, which comes with the compiler. The software floating point and 64-bit division routines of Metrowerks need it, because they have entry points in the middle of functions, and the inline assembler of the compiler cannot define those. `_drsb`, `_frsb`, `_drdiv` and `_frdiv` are labels in `symbols.txt` instead of functions, because `dsd` rejects functions that start with an `eor` instruction.

The linker removes unused functions and variables (`-dead`), as the original link did. Code that is present in the ROM must therefore be referenced from somewhere. If a module shrinks unexpectedly, look for a missing or wrong relocation.

The ROM contains the exception runtime of Metrowerks, but its exception index (`.exceptix`) is empty. The game was therefore probably linked with C++ exceptions off, and `-Cpp_exceptions off` in `LD_FLAGS` gives the same result. `dsd` always asks the linker to keep that section, so `tools/lcf_symbols.py` removes it from the `KEEP_SECTION` list of the linker script.

## Nitro libraries

The files under `libs/Nitro*` keep the names and the layout of Nintendo's libraries. They were changed where dsd links differently from Nintendo's linker script:

- dsd only places code in `.text`. The startup parameters at `0x02000ba0` (`BuildInfo`) are therefore an asm function in `crt0.c` instead of an array, and the middleware version strings that follow stay in the original code.
- dsd looks for the symbols `Entry`, `BuildInfo` and `AutoloadCallback`. `nitro/init/crt0.h` maps the SDK's names to them.
- `SDK_AUTOLOAD_DTCM_START` is `__DTCM_LO` in dsd's linker script. `LCF_SYMBOLS` in `tools/configure.py` defines the symbols for the stacks and the memory arenas, which dsd doesn't have.
- dsd links uninitialized DTCM variables from the section `.dtcm` of a source file of the main module, but it can't link initialized ones. The interrupt table (`OS_IRQTable`) is therefore in a file of its own, `os_irqTable_dtcm.c`, which belongs to the DTCM module.
- `DGTi_hash2_arm4_small` in `sha1s-arm4cw.c` loads the constants in front of it with fixed offsets, so the linker sees no reference to them. `-force_active` in `ARM9_LD_FLAGS` keeps them.
- The BIOS calls (`SVC_*`, `0x0200008c` to `0x020007a8`) stay in the original code. They are 18 stubs of two or three instructions with filler bytes between them that differ from game to game. Half of the stubs start at an address that isn't a multiple of 4, where the linker can't place compiled code.

Source files that contain no code from the ROM were left out, but not all of the headers that only they need.

## Secure area key

The ROM header holds a checksum of the *encrypted* secure area, so building the ROM needs the key table that the DS keeps in its ARM7 BIOS. `tools/download_tool.py` takes that table from the source code of [ndstool](https://github.com/devkitPro/ndstool) and writes it to `blowfish_key.bin`. No BIOS dump is needed.

## Tool versions

`tools/configure.py` sets the versions, and `tools/download_tool.py` holds the SHA-256 of each download. Update both together. wibo stays at 1.1.0 because sjiswrap 1.2.2, which converts source files to Shift JIS for the compiler, crashes under wibo 1.2.0 and 1.3.0.
