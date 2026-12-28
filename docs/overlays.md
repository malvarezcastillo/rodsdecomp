# Overlays

Overlays are code modules that the game loads when it needs them. Ragnarok DS has 64, and they share four address ranges, called slots here. Only one overlay can be loaded in each slot.

| Slot | Address | Overlays | Contents |
| --- | --- | --- | --- |
| 0 | `0x0214bb80` | 0–6 | Scenes |
| 1 | `0x021510c0` | 7–52 | Menus, shops and multiplayer screens |
| 2 | `0x0215a840` | 53–61 | Field menus |
| 3 | `0x02161380` | 62–63 | Wi-Fi library (62) and a `0x84800`-byte buffer (63) |

## Loading

`cOverlayManager::Load` takes a *logical ID*, not an overlay number. The `sOverlayNumbers` table translates it, and the two differ for logical IDs 4–6 and 9–31. `cOverlayManager::GetSlot` finds the slot from the logical ID, and loading an overlay unloads the previous one in its slot. See `src/Main/System/cOverlayManager.cpp`.

This matters when a relocation could refer to several overlays, which `dsd` writes as `module:overlays(...)`. Find the call to `Load` that runs before it, translate the logical ID with the table below, and replace it with `module:overlay(N)`. If an overlay has no references at all, the linker strips it and the build no longer matches.

## List

Each overlay is identified by the classes whose vtables it contains.

| Overlay | Logical ID | Slot | Address | Code size | BSS size | Functions | Mode | Classes |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 | 0 | `0x0214bb80` | `0x3a0` | `0x0` | 8 | ARM | `cNewGame` |
| 1 | 1 | 0 | `0x0214bb80` | `0x2480` | `0x20` | 24 | Thumb | `cField::CharacterSize`, `cField` |
| 2 | 2 | 0 | `0x0214bb80` | `0x3ee0` | `0x20` | 52 | ARM | `cWorldMap` |
| 3 | 3 | 0 | `0x0214bb80` | `0x5540` | `0x0` | 62 | Thumb | `cNameEntryTask` |
| 4 | 6 | 0 | `0x0214bb80` | `0xa20` | `0x0` | 12 | ARM | `cMenuTask` |
| 5 | 4 | 0 | `0x0214bb80` | `0x4dc0` | `0x0` | 14 | ARM | `cTitle` |
| 6 | 5 | 0 | `0x0214bb80` | `0x1980` | `0x0` | 11 | ARM | `cCredit` |
| 7 | 7 | 1 | `0x021510c0` | `0x57a0` | `0x0` | 46 | ARM | `cMainCard` |
| 8 | 8 | 1 | `0x021510c0` | `0x7500` | `0x0` | 105 | Thumb | `cMainEffect` |
| 9 | 31 | 1 | `0x021510c0` | `0x1f40` | `0x0` | 24 | ARM | `cMainGuildKafraSelect` |
| 10 | 30 | 1 | `0x021510c0` | `0x2ec0` | `0x0` | 24 | ARM | `cMainGuildDataSave` |
| 11 | 29 | 1 | `0x021510c0` | `0x1fc0` | `0x0` | 18 | ARM | `cMainGuildMemberData` |
| 12 | 28 | 1 | `0x021510c0` | `0x49a0` | `0x0` | 23 | ARM | `cMainGuildDone` |
| 13 | 27 | 1 | `0x021510c0` | `0x4140` | `0x0` | 23 | ARM | `cMainGuildConfirm` |
| 14 | 26 | 1 | `0x021510c0` | `0x1d60` | `0x0` | 19 | ARM | `cMainGuildMenu` |
| 15 | 9 | 1 | `0x021510c0` | `0x5240` | `0x0` | 45 | ARM | `cMainEquip` |
| 16 | 10 | 1 | `0x021510c0` | `0x9780` | `0x0` | 76 | Thumb | `cMainHave` |
| 17 | 11 | 1 | `0x021510c0` | `0x47a0` | `0x0` | 30 | ARM | `cMainMenu` |
| 18 | 12 | 1 | `0x021510c0` | `0x2c00` | `0x0` | 34 | ARM | `cMainShortcut` |
| 19 | 13 | 1 | `0x021510c0` | `0x2f20` | `0x0` | 35 | ARM | `cMainSetShortcut` |
| 20 | 14 | 1 | `0x021510c0` | `0x3f00` | `0x0` | 43 | ARM | `cMainSkill` |
| 21 | 15 | 1 | `0x021510c0` | `0x45e0` | `0x0` | 28 | ARM | `cMainStatus` |
| 22 | 16 | 1 | `0x021510c0` | `0x2800` | `0x0` | 23 | ARM | `cMainCheckCard` |
| 23 | 17 | 1 | `0x021510c0` | `0x19e0` | `0x0` | 20 | ARM | `cMainOption` |
| 24 | 18 | 1 | `0x021510c0` | `0x2200` | `0x0` | 25 | ARM | `cMainInterrupt` |
| 25 | 19 | 1 | `0x021510c0` | `0x5220` | `0x0` | 45 | ARM | `cMainEquipSelect` |
| 26 | 20 | 1 | `0x021510c0` | `0x36c0` | `0x20` | 30 | ARM | `cMainQuest` |
| 27 | 21 | 1 | `0x021510c0` | `0x4540` | `0x0` | 49 | ARM | `cMainGuild` |
| 28 | 22 | 1 | `0x021510c0` | `0x3ca0` | `0x0` | 35 | ARM | `ItemShop::cItemShop` |
| 29 | 23 | 1 | `0x021510c0` | `0x57e0` | `0x0` | 50 | ARM | `WeaponShop::cWeaponShop` |
| 30 | 24 | 1 | `0x021510c0` | `0x3dc0` | `0x0` | 33 | ARM | `Smithy::cSmithy` |
| 31 | 25 | 1 | `0x021510c0` | `0x6e80` | `0x0` | 52 | ARM | `ItemShopSell::cItemShopSell` |
| 32 | 32 | 1 | `0x021510c0` | `0x4e40` | `0x0` | 28 | ARM | `MultiMenu::cMultiStart` |
| 33 | 33 | 1 | `0x021510c0` | `0x5bc0` | `0x0` | 34 | ARM | `MultiMenu::cMultiLobby` |
| 34 | 34 | 1 | `0x021510c0` | `0x1e40` | `0x0` | 21 | ARM | `MultiMenu::cMultiLobbySingle` |
| 35 | 35 | 1 | `0x021510c0` | `0x6280` | `0x0` | 55 | Thumb | `MultiMenu::cMultiLotin` |
| 36 | 36 | 1 | `0x021510c0` | `0x6880` | `0x0` | 47 | ARM | `MultiMenu::cMultiLotinSingle` |
| 37 | 37 | 1 | `0x021510c0` | `0x1720` | `0x0` | 18 | ARM | `MultiMenu::cMultiError` |
| 38 | 38 | 1 | `0x021510c0` | `0x4fa0` | `0x0` | 27 | ARM | `MultiMenu::cMultiCharMake` |
| 39 | 39 | 1 | `0x021510c0` | `0x1e60` | `0x0` | 23 | ARM | `MultiMenu::cMultiMsgEdit` |
| 40 | 40 | 1 | `0x021510c0` | `0x1a40` | `0x0` | 22 | ARM | `MultiMenu::cMultiWifiMenu` |
| 41 | 41 | 1 | `0x021510c0` | `0x4f60` | `0x0` | 39 | ARM | `MultiMenu::cMultiWifiFriend` |
| 42 | 42 | 1 | `0x021510c0` | `0x400` | `0x0` | 12 | ARM | `MultiMenu::cMultiWifiSeting` |
| 43 | 43 | 1 | `0x021510c0` | `0x3cc0` | `0x0` | 27 | ARM | `MultiMenu::cMultiWifiStart` |
| 44 | 44 | 1 | `0x021510c0` | `0x2300` | `0x0` | 34 | ARM | `MultiMenu::cMultiWifiLink` |
| 45 | 45 | 1 | `0x021510c0` | `0x42a0` | `0x0` | 55 | ARM | `MultiMenu::cMultiGameOver`, `MultiMenu::cMultiGameOverSingle` |
| 46 | 46 | 1 | `0x021510c0` | `0x4d20` | `0x0` | 48 | ARM | `TextInput::cMainTextInput` |
| 47 | 47 | 1 | `0x021510c0` | `0x2a40` | `0x0` | 24 | ARM | `cMainRestart` |
| 48 | 48 | 1 | `0x021510c0` | `0x3220` | `0x0` | 27 | ARM | `cMainDataLoad` |
| 49 | 49 | 1 | `0x021510c0` | `0x1720` | `0x0` | 18 | ARM | `cMainMemo` |
| 50 | 50 | 1 | `0x021510c0` | `0x4060` | `0x0` | 33 | ARM | `TownMenu::cTownMenu` |
| 51 | 51 | 1 | `0x021510c0` | `0x1fe0` | `0x0` | 18 | ARM | `cMainButterfly` |
| 52 | 52 | 1 | `0x021510c0` | `0x20a0` | `0x0` | 18 | ARM | `cMainPassword` |
| 53 | 53 | 2 | `0x0215a840` | `0x42a0` | `0x0` | 32 | Thumb | `cFieldMenu` |
| 54 | 54 | 2 | `0x0215a840` | `0x6b20` | `0x20` | 44 | ARM | `cFieldMenuMap` |
| 55 | 55 | 2 | `0x0215a840` | `0x1000` | `0x0` | 16 | ARM | `cFieldShortcut` |
| 56 | 56 | 2 | `0x0215a840` | `0x2260` | `0x0` | 17 | ARM | `cFieldQuest` |
| 57 | 57 | 2 | `0x0215a840` | `0x1500` | `0x0` | 16 | ARM | `cFieldGuild` |
| 58 | 58 | 2 | `0x0215a840` | `0x5660` | `0x20` | 59 | Thumb | `cFieldDetails` |
| 59 | 59 | 2 | `0x0215a840` | `0x20e0` | `0x0` | 17 | ARM | `FieldText::cFieldText` |
| 60 | 60 | 2 | `0x0215a840` | `0x14a0` | `0x0` | 17 | ARM | `TownMenu::cTownMenuSub` |
| 61 | 61 | 2 | `0x0215a840` | `0x10c0` | `0x0` | 16 | ARM | `cFieldButterfly` |
| 62 | 62 | 3 | `0x02161380` | `0x6e220` | `0x5a00` | 2614 | ARM, 158 Thumb |  |
| 63 | 63 | 3 | `0x02161380` | `0x20` | `0x84800` | 2 | ARM |  |
