# Scripts

The game embeds Lua 5.1.3 (`libs/lua`). It uses the core only: none of the standard libraries are linked.

## Files

- `script/**/*.lbn` (2,020 files): compiled Lua 5.1 chunks, compressed with the DS's LZ10 format (first byte `0x10`). They were stripped, so they contain no source paths, names of local variables or line numbers of instructions. 1,729 of the functions in them still have the lines where their definition starts and ends. The format is the standard one of Lua 5.1 for 32-bit little-endian machines, with 8-byte numbers, so a decompiler such as [unluac](https://sourceforge.net/projects/unluac/) can read them.
- `script/dbs/*.ldb` (22 files): binary tables with the same compression. They are not Lua. Some have one file per language, with the suffix that `GameData::GetLanguageSuffix` returns.

The `Load` functions of these classes show the format of each table:

| Files | Read by | Contents |
| --- | --- | --- |
| `item*.ldb` | `cItemDatabase` | Items |
| `skill.ldb`, `skill_h.ldb`, `skill_u.ldb` | `cSkillDatabase` | Skills |
| `enemylist*.ldb` | `cEnemyData` | Enemies |
| `param.ldb` | `cChrParam` | Experience tables, the units a game starts with, and parameters of the jobs |
| `fnpc.ldb` | `cFnpcParamDatabase` | How the stats of recruits grow |
| `chr_think01.ldb` to `chr_think09.ldb`, `enm_think.ldb` | `cThinkData` | Decisions of characters and enemies that the game controls |
| `skilltree.ldb` | Nothing | Unused. The game reads the skill trees from `script/skilltree/*.lbn` |

## Functions available to scripts

Scripts can call 198 native functions, named `Lua_<ScriptName>` in `symbols.txt`. The part after `Lua_` is the exact name that scripts use. There is no table of them: the functions below register them one by one with `lua_pushcclosure` and `lua_setfield`.

| Function | Registers | Contents |
| --- | --- | --- |
| `CAdvScript::Init` | 121 | Event scenes |
| `CommonScript::Register` | 57 | Common functions |
| `CommonScript::RegisterMultiDungeon` | 12 | Multiplayer dungeons |
| `CommonScript::RegisterFlags` | 5 | Game flags |
| `LuaScript::Open` | 3 | `DPRINT`, `TraceOn` and `TraceOff`, which are empty in the retail ROM |

Retail scripts never use 23 of them, for example `SetMoney` and `GoToWorldMap`.

`LuaScript` is a small wrapper around `lua_State`, written for this game. It has no virtual functions, so its original name is unknown.
