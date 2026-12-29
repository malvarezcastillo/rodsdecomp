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
- `config/`: [`dsd`](https://github.com/AetiasHax/ds-decomp) configuration files
- `docs/`: Documentation
- `extract/`: Game assets, extracted from your own ROM
- `include/`: Header files for the game
- `libs/`: Libraries used by the game
    - `c/`: C standard library headers, limited to what the project needs
    - `dlmalloc/`: Doug Lea's malloc 2.8.3
    - `gamespy/`: GameSpy SDK, for online play
    - `libcrypto/`: RC4 encryption
    - `lua/`: Lua 5.1.3
    - `NitroDWC/`, `NitroSDK/`, `NitroSystem/`, `NitroWiFi/`: Nintendo's libraries, in their original layout
- `src/`: Source files for the game
- `tools/`: Tools for this project
    - `compiler_check/`: Evidence for the compiler version
    - `mwccarm/`: Compiler toolchain
    - `configure.py`: Generates `build.ninja`
    - `mangle.py`: Shows mangled symbol names in a given C/C++ file
    - `requirements.txt`: Python libraries
- `*.sha1`: SHA-1 digests of the supported ROMs

## Decompiling
See [docs/decompiling.md](docs/decompiling.md).

A source file is only marked `complete` when the whole build passes with it. A function that matches in objdiff alone does not count.

## Names
Classes, vtables, type info and destructors are named after the C++ type information in the ROM, and library functions after matching library code. Keep those names. Everything else is our own naming. Leave a function as `func_<address>` until its purpose is clear, and see [docs/provenance.md](docs/provenance.md#names) for how each kind of name was obtained.

## Code style
This project has a `.clang-format` file, and all C/C++ files in `include/` and `src/` should follow it. Libraries keep their original formatting.
