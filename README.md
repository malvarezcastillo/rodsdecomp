Ragnarok DS
=============

A matching decompilation of ***Ragnarok DS*** (Nintendo DS, USA release). It recreates C and C++ source code that compiles to the same bytes as the original game. The repository contains no game assets: you need your own copy of the game to build the ROM.

It builds this ROM:

| Version | Game code | SHA-1 |
| ------- | --------- | ----- |
| USA     | `YRBE`    | `b522065a9a9123fe86dd2219681f78073ad90bf2` |

The Japanese (`YRBJ`) and Korean (`YRBK`) versions are not supported yet.

## Status

The build reproduces the whole ROM. The programs of both processors of the DS, the ARM9 and the ARM7, are built completely from source, apart from the exceptions in [Known issues](#known-issues). The parts:

- NitroSDK and NitroSystem, Nintendo's libraries for hardware access, 2D and 3D graphics and sound (`libs/NitroSDK`, `libs/NitroSystem`)
- NitroWiFi, the wireless connection, TCP/IP and SSL (`libs/NitroWiFi`), and an RC4 library (`libs/libcrypto`)
- The GameSpy SDK, used for online play (`libs/gamespy`)
- NitroDWC, Nintendo Wi-Fi Connection (`libs/NitroDWC`)
- The Metrowerks C library and C++ runtime (`libs/msl`)
- Lua 5.1.3, the script engine (`libs/lua`)
- Doug Lea's malloc 2.8.3, the allocator (`libs/dlmalloc`)
- The game itself (`src`)
- The 2,020 Lua scripts that control maps, events, quests and shops (`script`), and the tables of items, skills and enemies that are built from them. See [Scripts](docs/scripts.md).
- The program of the ARM7, the second processor (`arm7`). It is a standard component of NitroSDK, not code of the game.

The build takes the graphics, sound, texts and other files of the game from your ROM.

Run `ninja report` to write the current progress figures to `build/usa/report.json`. They only cover the ARM9 program.

## Known issues

What is not built from source, or not understood:

- **Download Play program.** To move the Wi-Fi settings to another DS, the game sends it a small program with its own ARM9 and ARM7 code. It is a file in the archive `dwc/utility.bin`, and the build copies it from your ROM.
- **Fake matches.** 23 places only match with code that the original programmers surely didn't write. 12 of them stand in for code that the original linker dropped, so it can't be recovered from the ROM. The other 11 are unsolved. See [Fake matches](docs/decompiling.md#fake-matches).
- **Unexplained bytes.** 1,952 bytes of filler between the BIOS calls and 4,961 unused bytes in the data tables look like random data or old memory contents. The repository contains them as constants. See [BIOS calls](docs/build_system.md#bios-calls) and [Data tables](docs/scripts.md#data-tables).
- **Names.** About 250 members are still called `mUnk_<offset>`, and a few functions and variables `func_<address>` or `data_<address>`. Most other names were chosen for this project, and some are [guesses](docs/provenance.md#guesses). The names of local variables in the Lua scripts are lost.
- **Progress figures.** objdiff shows `_fdiv` and some data below 100%, although their bytes are identical. The checks of `ninja` are the reliable ones.

What to know before you change the game:

- **Checks.** `ninja` fails for a changed game, because it compares everything with the original. Use `ninja rom`. See [Changing the game](docs/decompiling.md#changing-the-game).
- **Save files.** The save slots have a fixed size and place, so `SaveData` can't grow beyond its unused space. A change in its layout also makes old saves unreadable.
- **Bugs of the original game.** The source keeps them, and marks those that were found. See [Bugs of the original game](docs/decompiling.md#bugs-of-the-original-game).

The build is only tested on x86-64 Linux. Changed versions of the game were built, but not played.

## How to install
See [INSTALL.md](INSTALL.md).

## How to contribute
See [CONTRIBUTING.md](CONTRIBUTING.md) and [docs/decompiling.md](docs/decompiling.md).

## Documentation
- [Provenance](docs/provenance.md): what the binary reveals about its SDK, compiler, libraries and developer, and where names come from
- [Build system](docs/build_system.md)
- [Overlays](docs/overlays.md)
- [Class hierarchy](docs/classes.md)
- [Scripts](docs/scripts.md)
- [Multiplayer protocol](docs/network.md)

## Credits
The project structure and build tools come from [zeldaret/ph](https://github.com/zeldaret/ph) (CC0), which is built on [ds-decomp](https://github.com/AetiasHax/ds-decomp), [ds-rom](https://github.com/AetiasHax/ds-rom), [objdiff](https://github.com/encounter/objdiff) and [wibo](https://github.com/decompals/wibo).

The source of the Nitro libraries comes from the [ntrtwl](https://github.com/ntrtwl) repositories, and parts of the Metrowerks library from [pret/pokeplatinum](https://github.com/pret/pokeplatinum). The GameSpy SDK comes from [nitrocaster/GameSpy](https://github.com/nitrocaster/GameSpy). Many library names come from the projects of [pret](https://github.com/pret). See [Sources and licences](docs/provenance.md#sources-and-licences).
