# Provenance

What the USA ROM reveals about how the game was built, and where the names in this project come from. "Verified" means that it was checked against the ROM. Everything else says what it is based on.

- [ROM](#rom)
- [Developer](#developer)
- [SDK](#sdk)
- [Compiler](#compiler)
- [Libraries](#libraries)
- [Names](#names)
- [Symbols and prototypes](#symbols-and-prototypes)
- [Related projects](#related-projects)

## ROM

| | |
| --- | --- |
| Title, game code, maker | `RAGNAROKDS`, `YRBE`, `XJ`, revision 0 |
| Size | 134,217,728 bytes |
| SHA-1 | `b522065a9a9123fe86dd2219681f78073ad90bf2` |
| SHA-256 | `478860e8af8bb8962c6336c3a87b22367243725c5ad93448ffc1a7318053cebe` |
| MD5 | `a8287405f1f1e7e881a1a4cedc89ae31` |

The SHA-1 matches the No-Intro entry. No-Intro lists one USA version and no demos or prototypes.

The ROM still contains two debug files: `/debug/linkdate.txt`, which says `2009/11/04 12:01`, and `/debug/DebugFont_bmp.bin`, a debug font. According to TCRF, the Japanese and Korean versions say `2008/10/30 00:32`.

## Developer

The credits, as listed on MobyGames, name GungHo Works for product development, TOSE for development cooperation and Gravity for supervision. The programmers are listed after TOSE, so TOSE probably wrote the code. This is an inference: in a 2008 [GAME Watch interview](https://game.watch.impress.co.jp/docs/20081029/rods.htm), all of the development is said to have been done at GungHo Works. TCRF also reports a `linkdate.txt` in other DS games credited to TOSE.

The binary contains no source paths, user names or studio names.

## SDK

Verified from the version word in the ARM9 program (`0x04027539`) and the library tags next to it:

| Component | Version |
| --- | --- |
| NitroSDK | 4.2, build 30009 |
| NitroDWC (Nintendo Wi-Fi Connection) | `DWC3.1.30006.20090131.2222_DWC_3_1_PLUS6` |
| NitroWiFi | `WiFi2.1.30003.0709200229` |
| Ubiquitous CPS and SSL | No version |
| Backup library | `[SDK+NINTENDO:BACKUP]`, no version |

NitroSystem is linked too, but has no version tag.

The ARM7 program is `ichneumon`, a standard component of NitroSDK. Verified: the ntrtwl source gives the same bytes, after changes to the power management (`pm`), `detect_main_memory_size`, `OS_ResetSystem` and `WMSP_Reset`. The changes follow the disassembly. The power management commands in it are the ones that `pm.c` of the ARM9 sends.

## Compiler

**The game was compiled with mwccarm 2.0/sp2p2 (build 137).** It is the only version that reproduces the whole game:

| Code | Functions | Match with sp1p7 and sp2 | Match with sp2p2 | Match with sp2p3 and sp2p4 |
| --- | --- | --- | --- | --- |
| Game | 5,261 | 5,186 | 5,261 | 5,248 |
| Lua | 338 | 337 | 338 | 338 |
| dlmalloc | 22 | 22 | 22 | 20 |

The source of the game was written with sp2p2, so some of its differences may only reflect that. Lua and dlmalloc don't have this problem, because their source is the original. `luaV_execute` rules out the versions before sp2p2. `dlmalloc` and `init_mparams` rule out those after it, if the allocator was compiled with the same version as the game. The first version for the DSi, `dsi/1.1`, rejects 16 of the source files.

To repeat the comparison, change `MWCC_VERSION` in `tools/configure.py`, run `ninja report` and compare the number of matching functions.

The flags are in `tools/configure.py`:

- Verified by changing one at a time: `-O4,p`, `-ipa file`, `-inline noauto`, `-char signed`, `-interworking`, `-enum int` and `-str reuse,pool`. Lua uses `-str noreuse,nopool`.
- RTTI is on, since the vtables point to type info. Exceptions are off, since the `.exceptix` section is empty. With exceptions on, 74 of the 204 source files of the game don't even compile.
- Each source file is either ARM or Thumb, except that inline functions from headers are ARM in both. This is an inference from the long runs of functions in the same mode, and from the overlays, where only the Wi-Fi library mixes both. Single ARM functions in the middle of Thumb code are nearly always virtual functions of a class, and `cSkillDatabase.cpp` and `cItemDatabase.cpp` match with such functions in them.
- `-proc`, `-fp` and `-gccext` come from zeldaret/ph and were not varied.

The SDK was prebuilt by Nintendo, and its functions fit 2.0/sp1 to sp1p2, while those of NitroSystem fit sp1p6 to sp2. The limits rest on few functions. `STD_TVSNPrintf` in NitroSDK only matches up to sp1p2, and the start-up code in `crt0.c` from sp1 on. `RTC_ConvertDateTimeToSecond` and `OS_Sleep` in NitroSDK, and `getTransData_` and `getScaleData_` in NitroSystem, multiply 64-bit integers in a way that sp2p2 no longer does. `DIR_MWCC_VERSIONS` in `tools/configure.py` therefore builds NitroSDK with sp1p2 and NitroSystem with sp1p6.

The ARM7 program is built with 2.0/sp1p2 and `-O4,s`. Of the ten 2.0 versions tried, from the first one to sp2p4, only this one and sp1 give the same bytes.

NitroWiFi only matches completely with 2.0/sp1 and sp1p2, and is built with sp1p2. `check_frag` in `network.c` differs from sp1p5 on and `CPS_Startup` also with sp2p2. With the first release of 2.0, four functions in `network.c`, two in `ssl.c` and `WcmCountBits` differ.

The RC4 library after it (`libs/libcrypto`) was built with an older compiler: `CRYPTO_RC4Init` matches with 1.2/base, sp2 and sp2p3, but not with 1.2/sp3, 1.2/sp4 or any 2.0 version tried. `CRYPTO_RC4Encrypt` was written in assembly, according to pokeplatinum and the name of its object, `rc4s-arm4cw`.

`get48bits_2`, `get48bits_3` and `get64bits` in `biginteger.c` are also assembly functions, which is an inference. They join halfwords into a 64-bit number without a single redundant instruction. For the first one, all 20 ways to write it in C that were tried left at least one, with both 2.0/sp1 and sp1p2.

The GameSpy SDK was built with 2.0/sp2p3 or sp2p4. The two builds give the same code for it, and `DIR_MWCC_VERSIONS` uses sp2p3. The evidence is how the compiler addresses large variables: up to sp2p2 it gathers them in a pool, which changes `CheckNatifyStatus` in `natneg.c` and the data of `gstats.c`. The other 618 functions also match with sp2p2. Unlike the Nitro libraries, it was probably not compiled as C99: there, `string.h` declares `strcpy` with `restrict`, and the compiler then no longer expands `strcpy(s, "")`, as it does in `gpiSendLogin` and three other functions.

NitroDWC, except its library `util`, fits 2.0/sp2p2 to sp2p4, and is built with sp2p2. `DWCi_GetMathRand32` in `dwc_common.c` multiplies 64-bit integers in the way that is new in sp2p2, and the versions before sp1p6 change between 2 and 8 other functions. It was probably not compiled as C99 either, for the same reason as the GameSpy SDK: `DWCi_SendSBMsgCommand` in `dwc_match.c` differs.
The library `util`, the program for the connection settings, was compiled with an older version. It fits 2.0/sp1 to sp1p5, and is built with sp1p5. The first 2.0 build changes 19 of its 1,108 functions, sp1p6 to sp2 change `UtilAoss_ExportConfig` and `UtilAterm_FindSetupAp`, and sp2p2 changes these two and three more.

The Metrowerks standard library was prebuilt too, with 2.0/sp2p3 or later: those versions give the collation table in `locale.c` a section of its own, which puts it after the strings as in the ROM, while earlier versions keep it next to the structures that use it. `DIR_MWCC_VERSIONS` builds it with sp2p3. Its C++ runtime was compiled with exceptions, since functions such as `__cxa_vec_ctor` contain catch handlers, with RTTI, since its vtables point to type info, and with an unsigned `char`, which changes `__SetupFrameInfo` and most of the exception handler. The software floating point and 64-bit integer routines were written in assembly.

The source of the Nitro libraries comes from the [ntrtwl](https://github.com/ntrtwl) reconstructions of NitroSDK 4.2 build 30001, NitroSystem, NitroWiFi 2.1 and NitroDWC 2.2. The game has a later SDK build, so some functions differ. The reconstruction of NitroWiFi has no SSL library, so `libs/NitroWiFi/libraries/ssl` was written from the disassembly. Three functions in `ssl.c` for the server side (`CPSi_SslListen`, `ssl_listen_try` and `send_server_hello`) are not in the ROM, because the linker removes unused functions. They follow the older version in pokediamond, and are there because one of them has a static variable that still takes up space.

In the version of NitroDWC used here, the reconstruction has C source for `account` and `base`, and only disassembly for `bm`. It includes `ac`, `auth` and `util` as compiled archives. These four libraries and `dwc_common.c` were therefore written from the disassembly of the game. Newer versions have C source for `bm` too.

## Libraries

| Library | Status |
| --- | --- |
| Lua 5.1.3 | Built from source, 338 functions. The only change to the original is in `llex.c`: the decimal separator is always `.`. |
| dlmalloc 2.8.3 | Built from source, 22 functions. Its configuration was recovered from the ROM. |
| NitroSDK | Built from source. 912 of 914 functions identified. |
| ARM7 program (`arm7`) | Built from source, including the BIOS calls. |
| NitroSystem | Built from source. All 539 functions identified. |
| Metrowerks C library and runtime | Built from source. 174 of 176 functions identified. |
| GameSpy SDK | Built from source, 619 functions. The version is from about August 2007. See below. |
| NitroDWC, without GameSpy | Built from source, 1,624 functions. 379 functions identified. Most of the others only have address labels in other projects. |
| NitroWiFi, including CPS and SSL | Built from source, 367 functions. |
| RC4 (`libcrypto`) | Built from source, 2 functions. The name of the library comes from pokeplatinum. |

[evidence/library_ranges.tsv](evidence/library_ranges.tsv) lists the address range of each library object. The three objects called `?` in NitroDWC are unknown.

Some parts differ from the versions in other projects: power management (`pm.c`) was mostly rewritten, and there is a streaming decompression block (`mi_uncomp_stream.c`) that the Pokémon games don't have.

The [open-source GameSpy SDK](https://github.com/nitrocaster/GameSpy) is newer than the version in the game. Its changelogs date the difference: the game has the CD key registration that GP gained in July 2007, but not the uniquenick search over several namespaces (September 2007), the blocked list (October 2007) or the changes to server browsing and NAT negotiation from November 2007. The source in `libs/gamespy` leaves these out. The packet structures of `natneg` use byte arrays for unaligned fields, because mwccarm ignores the `#pragma pack` of the original.

### Sources and licences

The licence of this repository (CC0) only covers the project's own work. The libraries and the scripts belong to their authors:

| Library | Source | Licence |
| --- | --- | --- |
| NitroSDK, NitroSystem, NitroWiFi, NitroDWC, ARM7 program | [ntrtwl](https://github.com/ntrtwl), changed for this game. The parts without source there were written here. | None given. Reconstructions of Nintendo's code. |
| Metrowerks C library and runtime | Parts from [pret/pokeplatinum](https://github.com/pret/pokeplatinum) (`subprojects/msl` until August 2023). The rest was written here, with the PowerPC versions in other decompilation projects as a guide. | None given. Some mathematical functions have a notice of Sun Microsystems that allows copying. |
| GameSpy SDK | [nitrocaster/GameSpy](https://github.com/nitrocaster/GameSpy), taken back to the version of the game | [libs/gamespy/license.txt](../libs/gamespy/license.txt). The MD5 code has a notice of RSA Data Security. |
| Lua | [lua.org](https://www.lua.org/) | MIT, see [libs/lua/COPYRIGHT](../libs/lua/COPYRIGHT) |
| dlmalloc | Doug Lea | Public domain |
| Lua scripts of the game (`script`) | Decompiled from the ROM with `tools/decompile_scripts.py` | None given. They belong to the authors of the game. |
| RC4 (`libcrypto`) | Follows `lib/crypto` in [pret/pokeplatinum](https://github.com/pret/pokeplatinum) | None given |

`tools/ninja_syntax.py` comes from Ninja and has the Apache License 2.0, see [tools/ninja_syntax.LICENSE.txt](../tools/ninja_syntax.LICENSE.txt).

## Names

| Names | Source |
| --- | --- |
| Classes, inheritance, vtables, type info | Verified. RTTI in the ROM. See [classes.md](classes.md). |
| Destructors (`D0`, `D1`) | Verified. Usually the first entries of a vtable, checked by the call to `operator delete`. |
| `Lua_*` | Verified. The name each function is registered with. See [scripts.md](scripts.md). |
| Helper functions in the Lua scripts, such as `MoveCameraToUnit` | Chosen for this project, from what the code does. All of them are in `tools/script_helpers.lua`. |
| Lua, dlmalloc and the GameSpy SDK | Verified. Compiled from source. |
| Other library functions and variables | Matched with other decompilation projects and the open-source GameSpy SDK. See below. |
| Members with an offset in their name, such as `mUnk_3AC` | Unknown. The code only declares or writes most of them, and reads a few in a way that does not show their purpose. |
| Everything else, such as the methods of `cOverlayManager` | Chosen for this project, from what the code does. Some are [guesses](#guesses). |

[evidence/library_names.tsv](evidence/library_names.tsv) gives the evidence for the library names, except for 67 functions whose names come directly from the matching source. Most functions are unique matches of the machine code, ignoring relocations. The rest were identified by the functions that call them, or by their position between identified functions. Names with low certainty, which only rest on similarity to code that has changed, are not used in `symbols.txt` until the source confirms them.

The names from pokeheartgold include some errors. Four were corrected here, and others may remain among names that come only from that project. The file shows the source of each name.

Six names in the digest library of NitroSDK were chosen for this project, because no source for them is known: `IndexTable` and `SineTable` in `hash1.c`, `test_messages`, `test_repeats` and `test_digests` in `hash2.c`, and `Hash2Constants` in `sha1s-arm4cw.c`. `PMi_WaitBusyFunc`, `PMi_WaitBusyInIrq` and `PMi_WaitBusyInIrqOrDisabled` in `pm.c`, and `PMi_MakeResult`, `PMi_ReturnResult`, `PM_UTIL_SET_AMP_GAIN`, `PM_UTIL_GET_REGISTER`, `PM_UTIL_SET_REGISTER` and most `PM_UTIL_PARAM_*` constants in the ARM7 program were chosen too, from what the code does. The function `TestHash2` in `hash2.c` is also a reconstruction. It only exists to keep data that Nintendo's version had, and the linker drops it. The file `version.s` belongs to this project, because Nintendo's libraries each define their own version string.

In the SSL library of NitroWiFi, `session_count` and `no_certificate_alert` in `ssl.c` and `count_digits` in `biginteger.c` were chosen for this project, and so were the names of constants, structure members that no header had, parameters and local variables.

In NitroDWC, the file names in `ac`, `auth`, `bm` and `util` come from the disassembly of version 2.2. Files without a counterpart there have the prefix `unk_` and their address: eight certificates and one variable in `auth`, a queue for outgoing packets in `base`, and two scenes in `util`. The structures in `dwc_ac_private.h`, `wds.h`, `dwc_backup.h` and `util_private.h` were named for this project, and so was `s_bClosingStatsConnection` in `dwc_friend.c`, which version 2.2 does not have. Most functions and variables in `ac`, `auth` and `util`, and a few in `base`, `bm` and `account`, also have names that were chosen for this project, from what the code does. Those of `util` start with `Util` and the name of the file. Only `DWCi_MOV_WH_StateInStartParentKeyShare`, `DWCi_MOV_WH_StateInEndParent`, `DWCi_MOV_WH_StepDataSharing` and `DWCi_MOV_WH_Finalize` are original, from error messages in the program. The other names in `dwc_mov_wh.c` and `dwc_mov_mbp.c` follow them. The two scenes without a file name are called after the messages they show. Five empty functions and one unused variable keep their address, because nothing shows their purpose. `DWC_SimpleNetcheckAsync` in `dwc_netcheck.c` has its name and prototype from a header, but its body is a reconstruction. The linker drops it, but one of the variables is only in the right place if the function exists.

In the Metrowerks C++ runtime, the file names `cxxabi_vec.cpp` and `cxxabi_dynamic_cast.cpp` were chosen for this project, by analogy with `cxxabi_rtti.cpp`, and so were the functions `__destroy_elements` and `__search_base_classes` in them.

`operator new` takes a heap index and two more parameters that are always 0. Its declaration in `include/System/Memory.hpp` assumes that these are a file name and a line number.

### Guesses

The code shows what these functions, members and constants do, but not clearly what they are for. A better name is welcome.

| Area | Names |
| --- | --- |
| Network | `SetSent`, `WasSent`, `SendLastMapChange`, `ReadLastMapChange`, `SendDungeonRequest`, `ClearBuffers`, `IsBusy`, `IsReady`, `UpdateTimeouts`, `GetNextDungeonNo`, `GetNextPosition` |
| Field and map | `BoxApf`, `UpdateOverlayHeap`, `mExitRequest`, `mPaused`, `FLAG_QUEST_CLEARED`, `FLAG_RETURN_TO_TOWN_MENU`, `FLAG_FLY_WING_USED`, `mHideWorld`, `mMapLoaded` |
| Characters | `UpdateStates`, `StorePartyMember`, `SaveNetworkUnit`, `ActivateEnemy`, `GetRetreatRange`, `IsStanding`, `HasMotionFlag`, `SetMotionFlag`, `TurnTo`, `UpdateThink`, `SelectHighestPriority`, `GetSkillMessage`, `GetSkillDetailMessage`, `mRebirthCount`, `mInitialStatusPoints`, `mHitCooldown`, `mMotionSet`, `FLAG_OWN_COLOR`, `FLAG_CAST_PENDING`, `REVERSED_BLESSING`, `mActive`, `mManual`, `mGaugeTime`, `mCommandsPaused`, `mCommandFlags`, `mSkipFlags`, `mAvoidSkills`, `mAvoidSupportSkills`, `mSupportSkillDelay`, `mRuleSkillDelay`, `mShownAilment` |
| Skills | `IsTargetedMagic`, `CreateFinalAttack`, `StrikePositions`, `StrikeLine`, `ShootMagic`, `CastAreaMagic`, `mValue`, `mValue2`, `mChargedValue`, `CATEGORY_PHYSICAL_BUFF`, `CATEGORY_MAGIC_BUFF`, `CATEGORY_PHYSICAL_DEBUFF`, `CATEGORY_MAGIC_DEBUFF` |
| Menus | `CancelShortcutSkill`, `mCanSelectCharacter`, `mHasEventPosition`, `mSlotOverride`, `mCardMode`, `DrawStatusText`, `mNewCharacter`, `mButtonsEnabled` |
| Wi-Fi settings | `DWCi_Acc_SetMutualBuddy`, `DWCi_AC_GetCompleteResult`, `UtilAoss_ParsePassphraseProfile`, `UtilAoss_SendCompletion`, `UtilAoss_HandleCompletionReply`, `UtilMain_GetMoveLanguage`, and the empty functions `UtilScene*_UpdateInput`, `*_UpdateAfterInput` and `*_HandleSelection`, which are named after the position of their call |
| System and graphics | `GetMovementScale`, `SetMovementScale`, `IsBg0As3D`, `GetPhysicalType`, `AllocateBlock`, `InitScene`, `mTaskUpdated` |

## Symbols and prototypes

A search of TCRF, No-Intro, Hidden Palace, GitHub and the web in December 2026 found no debug symbols, linker map, prototype, demo dump or debug menu for any version of the game. GBAtemp and GameFAQs could not be read directly.

## Related projects

- [Itadaki Street DS disassembly](https://github.com/GamingFanboy365/itadakistreetds-disasm), another game linked to TOSE. A comparison of all functions with 10 or more instructions found common code in the SDK, NitroSystem and the C library, but none in the game engine.
- [zeldaret/ph](https://github.com/zeldaret/ph), the source of this project's structure and tools.
- [pret/pokeheartgold](https://github.com/pret/pokeheartgold), [pret/pokeplatinum](https://github.com/pret/pokeplatinum), [pret/pokediamond](https://github.com/pret/pokediamond) and [pret/pmd-sky](https://github.com/pret/pmd-sky), the main sources of library names.
