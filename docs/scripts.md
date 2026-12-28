# Scripts

The game embeds Lua 5.1.3 (`libs/lua`). It uses the core only: none of the standard libraries are linked.

## Files

- `script/**/*.lbn` (2,020 files): compiled Lua 5.1 chunks, compressed with the DS's LZ10 format (first byte `0x10`). They were stripped, so they contain no source paths, line numbers or local variable names.
- `script/**/*.ldb` (22 files): binary tables with the same compression. They are not Lua. Their format is unknown.

## Functions available to scripts

Scripts can call 198 native functions, named `Lua_<ScriptName>` in `symbols.txt`. The part after `Lua_` is the exact name that scripts use. There is no table of them: the functions below register them one by one with `lua_pushcclosure` and `lua_setfield`.

| Function | Registers | Contents |
| --- | --- | --- |
| `0x02086780` | 121 | Event scenes, a method of `CAdvScript` |
| `0x0208e334` | 57 | Common functions |
| `0x0208e9f8` | 12 | Multiplayer dungeons |
| `0x0208eb6c` | 5 | Game flags |
| `0x02060358` | 3 | `DPRINT`, `TraceOn` and `TraceOff`, which are empty in the retail ROM |

Retail scripts never use 23 of them, for example `SetMoney` and `GoToWorldMap`.

The code at `0x02060348`–`0x02060726` is a small wrapper around `lua_State`, written for this game. Its class has no virtual functions, so its name is unknown.
