# Contribution guide
- [Project structure](#project-structure)
- [Decompiling](#decompiling)
- [Names](#names)
- [Code style](#code-style)

## Project structure
- `build/`: Build output
    - `usa/`: Target version
        - `build/`: Linked ROM objects
        - `delinks/`: Objects delinked from the base ROM
        - `libs|src/`: Built C/C++ code
        - `arm9.o`: Linked ELF object
        - `arm9.o.xMAP`: Map file listing memory addresses for all symbols
- `arm7/`: The program of the ARM7, the second processor
- `config/`: [`dsd`](https://github.com/AetiasHax/ds-decomp) configuration files
- `docs/`: Documentation
- `extract/`: Game assets, extracted from your own ROM
- `include/`: Header files for the game
- `libs/`: Libraries used by the game
    - `dlmalloc/`: Doug Lea's malloc 2.8.3
    - `gamespy/`: GameSpy SDK, for online play
    - `libcrypto/`: RC4 encryption
    - `lua/`: Lua 5.1.3
    - `msl/`: Metrowerks C library and C++ runtime
    - `NitroDWC/`, `NitroSDK/`, `NitroSystem/`, `NitroWiFi/`: Nintendo's libraries, in their original layout
- `openspec/`: Settings and templates of [OpenSpec](https://github.com/Fission-AI/OpenSpec), for proposals that change more than the code, such as support for another version of the game. Matching and naming don't need one.
- `script/`: Lua scripts of the game
- `src/`: Source files for the game
- `tools/`: Tools for this project
    - `mwccarm/`: Compiler toolchain
    - `configure.py`: Generates `build.ninja`
    - `mangle.py`: Compiles a C/C++ file and shows the mangled names that it defines
    - `check_sources.py`: Finds source files that the ROM is not built from
    - `requirements.txt`: Python libraries
- `*.sha1`: SHA-1 digests of the supported ROMs

## Decompiling
See [docs/decompiling.md](docs/decompiling.md).

A source file is only marked `complete` when the whole build passes with it. A function that matches in objdiff alone does not count.

GitHub checks the format of each pull request, that all files compile and are marked `complete`, and that the ARM7 program and the Lua scripts match. It has no ROM, so it can't check whether the rest matches. Run `ninja` for that.

## Names
Classes, vtables, type info and destructors are named after the C++ type information in the ROM, and library functions after matching library code. Keep those names. Everything else is our own naming. See [docs/provenance.md](docs/provenance.md#names) for how each kind of name was obtained.

- Until its purpose is clear, a function stays `func_<address>`. A virtual function is `vfunc_<offset in the vtable>` and a member `mUnk_<offset>`, both in hexadecimal.
- The `c` or `C` at the start of a class name comes from the type info. Classes without type info get a name without it, such as `GameData`.

## Code style
This project has a `.clang-format` file, and all C/C++ files in `include/` and `src/` should follow it. The hooks leave the libraries alone. Most of the Nitro libraries have the formatting of the ntrtwl repositories, and the other libraries have that of their original source.
