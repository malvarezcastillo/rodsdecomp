# Multiplayer protocol

Up to three players play together, and player 0 is the host. `Multiplayer` holds the connection: local wireless (`MODE_LOCAL`, data sharing of the WM library) or Nintendo Wi-Fi Connection (`MODE_WIFI`, NitroDWC). `Network` writes and reads the packets, which are the same in both modes. A single player uses them too: moves, attacks and events go through the send buffer and come back the same way.

## Buffers and packets

Each player sends one buffer of up to 168 bytes per exchange. Local wireless always sends all of it, and Wi-Fi only the used part. It holds a sequence number, the number of packets and up to 82 halfwords of packets. Packets that don't fit wait in a queue of 256 halfwords. The receiver has space for 32 packets, but does not check the number, and over Wi-Fi it ignores a buffer whose sequence number it has already seen.

The first halfword of a packet is `sender << 8 | type`. The type determines the length (`sPacketWords`, which includes the header), except for type 40, whose length varies. In the field, the sender is the slot of the unit that acts: 0 to 2 for players, 3 and up for enemies. Otherwise it is the ID of the player.

## Exchanges with a ready flag

Before the game (types 2 to 12) and for rolls and votes (14 and 15), all players repeat their packet. Its last halfword, or the third one in type 12, says whether they have the data of everyone else. When all are ready, the host sends the countdown (16), and everyone continues together.

## The next floor

Within a floor, the player who steps on an exit sends type 26, and everyone changes rooms. At the goal, the host creates the next floor. A client sends type 27 until the host answers with type 8. Types 8, 9 and 10 are then exchanged with the ready flag and the countdown, in the phases of `GameData::DungeonSyncPhase`. A client accepts a layout or a block of enemies only after receiving two equal packets. If a player disconnects in the meantime, each of the others creates the floor on its own.

## Lost packets

Nothing is acknowledged in the field. Instead, `cField::UpdateNetwork` sends the state again in a cycle of 15 calls, with at most one of these packets per call: the last map change (only over Wi-Fi), the state of the gimmicks, the message counters, and HP and SP or the position of the player's own character. The host adds those of the enemies in slots 3 to 7. Every five calls, the last event and the last skill are repeated. Both carry a sequence number, so the receiver can drop repeats.

## Packet types

The names are those of `Network::PacketType`, without `PACKET_`. They were chosen for this project.

| Type | Names (`PACKET_`) | Fields after the header | Sent by | Answer or effect |
| --- | --- | --- | --- | --- |
| 1 | PLAYER | name, bitmap of the players, start requested | all, lobby | names in the list; the start of the host closes the lobby |
| 2 | FLOOR_VOTE | highest option, vote, ready | all | all count the votes, 16 follows |
| 3-7 | APPEARANCE, STATS, ABILITIES, EQUIPMENT_FIRST_HALF, EQUIPMENT_SECOND_HALF | data of the own character, ready | all | 16 |
| 8-10 | DUNGEON_LAYOUT, FIRST_ENEMY_BLOCK, SECOND_ENEMY_BLOCK | 8: floor, type, room, gimmick, start, goal, 9 areas, 9 routes, 4 gimmick values; 9: enemies of rooms 0-4; 10: of rooms 5-8; ready | host, clients echo it with ready | 16 |
| 11 | EXCHANGE_TOKEN | DWC friend data, ready | all | 16; stored in the friend list |
| 12, 14 | LOTIN_ITEMS, LOTIN_ROLL | 12: count, ready, items (type, ID); 14: index, roll (0 = pass), ready | 12 host, clients echo; 14 all | 16 |
| 13 | MENU_TIME_LEFT | seconds of 300 | host | clients set their clock |
| 15 | VOTE | choice, ready | all | 16; continue or leave |
| 16 | COUNTDOWN | milliseconds left | host | all go on at zero |
| 17, 18 | HP_SP, POSITION | room, slot, HP (-1 = dead) and SP / position | owner, host for enemies | receiver corrects the unit in the same room |
| 19, 20 | GIMMICK_FLAGS, GIMMICK_DATA | room, 3 bits / index, value | all | receiver completes the gimmick |
| 21 | LAST_MAP_CHANGE | room, number of changes, next room, position | all | a player who is behind changes the room |
| 22 | MESSAGE_COUNTERS | 3 counters | all | a player whose message is missing sends 43 again |
| 23, 25, 34 | IDLE, WALK, COMMAND | duration / angle, duration / action, target, skill, level, duration | host for enemies, single player also for allies | every console carries it out |
| 24, 28, 29, 42 | MOVE, INTERACT, ATTACK, ITEM_USE | position / target / target / target, item, rate | player | every console carries it out |
| 26, 27 | MAP_CHANGE, DUNGEON_REQUEST | floor, room, position / none | the player at the exit / client | all change the room / host sends 8 |
| 30, 31 | EVENT, REGEN | sequence, target, type, flags, amount, direction, distance, condition, duration, HP, SP / HP, SP | attacker, host for enemies / owner | damage, healing, conditions, knock-back |
| 32, 33 | SPAWN, SUMMON | position, enemy; sender = running index | host when a map loads; the timed respawn does not check who is host | all create the enemy |
| 35-41 | TARGET_SKILL, POSITION_SKILL, LINE_SKILL, POINTS_SKILL, CIRCLE_SKILL; 36 and 38 are never sent | sequence, flag, skill, level, tier, then target / position / 3 points / count and points / centre and radius; 35 and 37 end with the charge | caster | the others start the skill |
| 43, 44 | MESSAGE, GAME_OVER_TIME_LEFT | first time, counter, 18 characters of text and 18 unused halfwords / time left | all / all when everyone is dead | shown in the chat / others start their clock |

Type 16 counts from 3,000 milliseconds for the rolls on items, from 500 for the change of floor and for the vote after a defeat, and from 300 everywhere else. Type 44 always counts from 3,000. A player who receives its time stores it, but `Multiplayer::GetTimeLeft` ignores it, so what this player sends on is longer.
