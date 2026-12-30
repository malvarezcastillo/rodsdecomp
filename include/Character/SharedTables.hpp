#pragma once

#include "types.h"

// Tables that JobData.cpp defines for other files
extern u16 gEquipmentIcons[];
extern u16 gCardSlotSequences[4][5]; // By the number of slots and of cards
extern u16 gConsumptionIcons[];
extern u16 gSundriesIcons[];
extern u8 gMapCategories[]; // GameData::MapCategory, by GameData::MapType
extern u16 gCardArtIds[];
extern u16 gEventItemIcons[];
extern u16 gMapNameMessages[];
extern u16 gSkillIcons[];
extern u8 gFirstJobGrowth[][50][6]; // By job - 1, job level - 1 and stat
extern u8 gSecondJobGrowth[][99][6]; // By job - 8, job level - 1 and stat
