Ragnarok DS
=============

A matching decompilation of ***Ragnarok DS*** (Nintendo DS, USA release). It recreates C and C++ source code that compiles to the same bytes as the original game. The repository contains no game assets: you need your own copy of the game to build the ROM.

It builds this ROM:

| Version | Game code | SHA-1 |
| ------- | --------- | ----- |
| USA     | `YRBE`    | `b522065a9a9123fe86dd2219681f78073ad90bf2` |

The Japanese (`YRBJ`) and Korean (`YRBK`) versions are not supported yet.

## Status

The build reproduces the whole ROM. The programs of both processors of the DS are built from source, except for the BIOS calls and a few version strings of the ARM9, the main one. The parts:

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

Some functions only match with a trick, and some functions and members don't have a real name yet. See [Fake matches](docs/decompiling.md#fake-matches) and [CONTRIBUTING.md](CONTRIBUTING.md#names).

The build takes these parts from your ROM:

- Graphics, sound, texts and the other files of the game
- The BIOS calls and the version strings of the libraries
- Some data of the ARM9 program: a Shift JIS table of NitroSDK, the growth tables of the jobs, the settings for map models and 3D scenes, and the game's keys for Nintendo's online service

Run `ninja report` to write the current progress figures to `build/usa/report.json`. They only cover the ARM9 program.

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
