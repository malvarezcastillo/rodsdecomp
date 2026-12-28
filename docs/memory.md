# Memory addresses

These addresses in the USA version come from public cheat codes ([libretro database](https://github.com/libretro/libretro-database/blob/master/cht/Nintendo%20-%20Nintendo%20DS/Ragnarok%20DS%20(USA).cht)). They are leads for naming code and data, not verified facts, unless a row says otherwise. None have been tested in a running game.

## Code

For each of these, the instruction that the cheat patches fits the description.

| Address | Function | Purpose |
| --- | --- | --- |
| `0x02008ea4` | `0x02008ea0` | Waits for an interrupt |
| `0x020753c6` | `0x020753a8` | Adds to a shop's friendship points and caps them |
| `0x020753ee` | `0x020753dc` | Same, for another shop |
| `0x02075446` | `0x02075434` | Same, for another shop |
| `0x0209416a` | `0x02094004` | Compares a random number from 0 to 99 with the success rate when forging |
| `0x02095610` | `0x020955c4` | Adds base experience |
| `0x020957d8` | `0x020956d4` | Adds job experience |
| `0x02095906` | `0x02095904` | Changes the number of skill points |

## Data

| Address | Contents |
| --- | --- |
| `0x0214b53c` | Pointer to the player's data: `+0x0` zeny, `+0xd90` number of each card, `+0xe21` total number of cards. `func_02091c20` returns it. |
| `0x021f4f64`, `0x021f4f6c`, `0x021f4f74` | Pointers to the three party members (heap) |
| `0x0220f078` | Zeny (heap) |
| `0x0220f082` | Item quantities, 8 bytes apart (heap) |

## Party members

The experience and skill point offsets match the code above, which works on the data 4 bytes into this object.

| Offset | Contents |
| --- | --- |
| `0x05` | Base level |
| `0x06` | Job level |
| `0x08`, `0x0c` | Current and maximum HP |
| `0x10`, `0x14` | Current and maximum SP |
| `0x18` | Base experience |
| `0x1c` | Job experience |
| `0x20` | Status points (`u16`) |
| `0x22` | Skill points (`u8`) |
| `0x24` | STR, INT, VIT, AGI, DEX and LUK (`u16` each) |

Job IDs: 0 Novice, 1 Swordsman, 2 Mage, 3 Archer, 4 Acolyte, 5 Thief, 6 Merchant, 7 Taekwon Kid, 8 Knight, 9 Wizard, 10 Hunter, 11 Priest, 12 Assassin, 13 Blacksmith, 14 Taekwon Master, 15 Shaman, 16 Dark Knight.
