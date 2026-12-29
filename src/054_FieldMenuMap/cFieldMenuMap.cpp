#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cEnemyData.hpp"
#include "Graphics/FadeManager.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/cFile.hpp"
#include "System/cTaskManager.hpp"

#include <stdio.h>
#include <string.h>

extern u8 gMapCategories[];

#define LABEL(x, y, tile)                                    \
    {                                                        \
        {GX_OAM_SHAPE_32x16 | ((x) << 16) | (y)}, {{tile,0}} \
    }
static const GXOamAttr sNameObjects[]  = {LABEL(10, 2, 0),   LABEL(34, 2, 8),   LABEL(58, 2, 16), LABEL(82, 2, 24),
                                          LABEL(106, 2, 32), LABEL(130, 2, 40), LABEL(154, 2, 48)};
static const GXOamAttr sSkillObjects[] = {LABEL(138, 122, 0), LABEL(162, 122, 8), LABEL(186, 122, 16), LABEL(210, 122, 24),
                                          LABEL(224, 122, 32)};
#undef LABEL
static const GXOamAttr sWarningObject[] = {{{GX_OAM_SHAPE_32x8 | (88 << 16) | 23}, {{0, 0}}}};

struct DungeonLabels {
    /* 00 */ const char *mWarpCondition;
    /* 04 */ const char *mAreaInfo;
    /* 08 */ const char *mGimmicks[13];
    /* 3C */ const char *mMonstersLeft;
    /* 40 */ const char *mSwitchesLeft;
    /* 44 */ const char *mFindWarp;
    /* 48 */ const char *mHurry;
    /* 4C */ const char *mWarpOpened;
    /* 50 */ const char *mLeftParty;
    /* 54 */
};

struct FieldMessages {
    /* 00 */ const char *mFormats[16];
    /* 40 */ const DungeonLabels *mDungeon;
    /* 44 */
};

static char sFormatJp14[]   = "%s\xe3\x81\xaf\xef\xbc\xaa\xef\xbd\x8f\xef\xbd\x82\xe3\x83\xac\xe3\x83\x99\xe3\x83\xab\xe3\x82"
                              "\xa2\xe3\x83\x83\xe3\x83\x97\xef\xbc\x81";
static s32 sMessageColors[] = {1, 1, 1, 6, 1, 12, 3, 12, 9, 12, 12, 1, 1, 1, 1, 1, 1, 12, 1, 1, 1, 1, 1, 1};
static char sFormatEn01[]   = ".";

// Field messages and skill gesture labels are UTF-8.
static char sInputEn00[]  = "";
static char sFormatJp01[] = "\xe3\x82\x92\xe5\x85\xa5\xe6\x89\x8b";
static char sFormatEn02[] = "%s's ";
static char sFormatJp00[] = "";
static char sFormatEn12[] = "%s was harvested!";
static char sAreaEn11[]   = "The monster is invincible!";
static char sAreaEn15[]   = "Monsters Left: %d";
static char sFormatKr07[] = "\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe6\x9e\xa0\xe3\x81\xab\xe7\xa9\xba\xe3\x81\x8d"
                            "\xe3\x81\x8c\xe3\x81\x82\xe3\x82\x8a\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93";
static char sFormatKr08[] = "%s\xe6\x89\x80\xe6\x8c\x81\xe6\x95\xb0\xe3\x81\x8c\xe9\x99\x90\xe7\x95\x8c";
static char sFormatKr09[] = "PT\xe3\x81\xaf%"
                            "d\xe3\x81\xae\xef\xbc\xa2\xef\xbd\x81\xef\xbd\x93\xef\xbd\x85\xe7\xb5\x8c\xe9\xa8\x93\xe5\x80\xa4"
                            "\xe3\x82\x92\xe5\xbe\x97\xe3\x81\x9f\xef\xbc\x81";
static char sFormatKr10[] = "PT\xe3\x81\xaf%"
                            "d\xe3\x81\xae\xef\xbc\xaa\xef\xbd\x8f\xef\xbd\x82\xe7\xb5\x8c\xe9\xa8\x93\xe5\x80\xa4\xe3\x82\x92"
                            "\xe5\xbe\x97\xe3\x81\x9f\xef\xbc\x81";
static char sFormatJp11[] = "%s\xe3\x82\x92\xe5\x80\x92\xe3\x81\x97\xe3\x81\x9f\xef\xbc\x81";
static char sAreaJp20[]   = "%s\xe3\x81\x8c\xe9\x80\x80\xe5\x87\xba\xe3\x81\x97\xe3\x81\xbe\xe3\x81\x97\xe3\x81\x9f";
static char sFormatJp13[] = "%s\xe3\x81\xaf\xef\xbc\xa2\xef\xbd\x81\xef\xbd\x93\xef\xbd\x85\xe3\x83\xac\xe3\x83\x99\xe3\x83"
                            "\xab\xe3\x82\xa2\xe3\x83\x83\xe3\x83\x97\xef\xbc\x81";
static char sFormatEn07[] = "There is no room in your inventory.";
static char sAreaEn18[]   = "Hurry to the Warp Point!";
static char sFormatEn00[] = "Got ";
static s16 sSkillStride   = 20;
static char sFormatKr02[] = "%s\xe3\x81\xae";
static char sFormatEn03[] = ".";
static char sInputKr18[]  = "\xe3\x81\xa9\xe3\x81\x93\xe3\x81\x8b\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81";
static char sInputJp05[]  = "\xe5\x91\xb3\xe6\x96\xb9\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputEn07[]  = "Charge Self";
static char sFormatKr14[] = "%s\xe3\x81\xaf\xef\xbc\xaa\xef\xbd\x8f\xef\xbd\x82\xe3\x83\xac\xe3\x83\x99\xe3\x83\xab\xe3\x82"
                            "\xa2\xe3\x83\x83\xe3\x83\x97\xef\xbc\x81";
static char sFormatKr11[] = "%s\xe3\x82\x92\xe5\x80\x92\xe3\x81\x97\xe3\x81\x9f\xef\xbc\x81";
static char sAreaKr00[] =
    "\xec\x9b\x8c\xed\x94\x84 \xed\x8f\xac\xec\x9d\xb8\xed\x8a\xb8 \xec\xb6\x9c\xed\x98\x84 \xec\xa1\xb0\xea\xb1\xb4";
static char sAreaKr15[] =
    "\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe6\xae\x8b\xe6\x95\xb0\xef\xbc\x9a%d\xe5\x8c\xb9";
static char sInputJp13[]  = "\xe6\x95\xb5\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sFormatJp06[] = "%s\xe3\x81\x8c\xe3\x83\xaa\xe3\x82\xbf\xe3\x82\xa4\xe3\x82\xa2";
static char sFormatJp04[] = "%s\xe3\x81\xae\xe7\x8a\xb6\xe6\x85\x8b\xe5\xa4\x89\xe5\x8c\x96";
static char sInputKr13[]  = "\xe6\x95\xb5\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sAreaKr20[]   = "%s\xe3\x81\x8c\xe9\x80\x80\xe5\x87\xba\xe3\x81\x97\xe3\x81\xbe\xe3\x81\x97\xe3\x81\x9f";
static char sFormatKr00[] = "";
static char sAreaKr01[]   = "\xe3\x82\xa8\xe3\x83\xaa\xe3\x82\xa2\xe6\x83\x85\xe5\xa0\xb1";
static char sFormatJp02[] = "%s\xe3\x81\xae";
static char sFormatJp03[] = "";
static char sFormatEn13[] = "%s's Base Lv. up!";
static char sAreaJp16[] = "\xe3\x82\xb9\xe3\x82\xa4\xe3\x83\x83\xe3\x83\x81\xe6\xae\x8b\xe6\x95\xb0\xef\xbc\x9a%d\xe5\x80\x8b";
static char sFormatEn08[] = "%s Inventory Full";
static char sFormatJp07[] = "\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe6\x9e\xa0\xe3\x81\xab\xe7\xa9\xba\xe3\x81\x8d"
                            "\xe3\x81\x8c\xe3\x81\x82\xe3\x82\x8a\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93";
static char sAreaEn00[]   = "Warp Point Condition";
static char sFormatJp09[] = "PT\xe3\x81\xaf%"
                            "d\xe3\x81\xae\xef\xbc\xa2\xef\xbd\x81\xef\xbd\x93\xef\xbd\x85\xe7\xb5\x8c\xe9\xa8\x93\xe5\x80\xa4"
                            "\xe3\x82\x92\xe5\xbe\x97\xe3\x81\x9f\xef\xbc\x81";
static char sFormatJp10[] = "PT\xe3\x81\xaf%"
                            "d\xe3\x81\xae\xef\xbc\xaa\xef\xbd\x8f\xef\xbd\x82\xe7\xb5\x8c\xe9\xa8\x93\xe5\x80\xa4\xe3\x82\x92"
                            "\xe5\xbe\x97\xe3\x81\x9f\xef\xbc\x81";
static char sAreaEn16[]   = "Switches Left: %d";
static char sFormatKr12[] = "%s\xe3\x82\x92\xe5\x88\x88\xe3\x82\x8a\xe5\x8f\x96\xe3\x81\xa3\xe3\x81\x9f\xef\xbc\x81";
static char sFormatKr13[] = "%s\xe3\x81\xaf\xef\xbc\xa2\xef\xbd\x81\xef\xbd\x93\xef\xbd\x85\xe3\x83\xac\xe3\x83\x99\xe3\x83"
                            "\xab\xe3\x82\xa2\xe3\x83\x83\xe3\x83\x97\xef\xbc\x81";
static s32 sMarkerSequences[] = {7, 9, 11, 13, 15, 17, 19, 21, 5};
static char sInputJp19[] = "\xe6\x9c\x80\xe5\xa4\xa7\xe3\x81\xbe\xe3\x81\xa7\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8";
static char sInputJp00[] = "";
static char sInputKr01[] = "\xe8\x87\xaa\xe5\x8b\x95\xe7\x99\xba\xe5\x8b\x95";
static char sInputKr15[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr12[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe9\x81\xb8\xe3\x81\xb6 ";
static char sInputJp03[] = "\xe9\x81\xb8\xe3\x82\x93\xe3\x81\xa7\xe9\x80\xa3\xe7\xb6\x9a\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr05[] = "\xe5\x91\xb3\xe6\x96\xb9\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp02[] = "\xe6\x95\xb5\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputJp09[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp04[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe8\xa4\x87\xe6\x95\xb0\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputJp17[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe5\x86\x86\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sAreaEn19[]  = "A Warp Point appeared!";
static char sInputJp07[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp08[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe5\xbc\xbe\xe3\x81\x8f ";
static char sInputKr14[] = "\xe7\xbd\xa0\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sFormatEn14[] = "%s's Job Lv. up!";
static char sAreaEn08[]   = "Turn on the switch!";
static char sInputJp10[]  = "\xe6\x96\xb9\xe5\x90\x91\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr07[]  = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sFormatEn04[] = "%s's Abnormal Status.";
static char sAreaEn05[]   = "Defeat the boss monster!";
static char sFormatKr03[] = "";
static char sInputEn12[]  = "Charge/Select";
static char sInputEn11[]  = "Charge Area";
static char sInputEn19[]  = "Max Charge";
static char sInputEn04[]  = "Tap Area";
static char sInputEn03[]  = "Tap Target";
static char sInputEn05[]  = "Touch Ally";
static char sInputEn02[]  = "Slash Enemy";
static char sAreaKr04[]   = "%s\xe3\x82\x92\xe5\x80\x92\xe3\x81\x9b\xef\xbc\x81";
static char sInputEn09[]  = "Charge Location";
static char sFormatEn11[] = "%s was defeated!";
static char sInputEn13[]  = "Touch Enemy";
static char sInputEn01[]  = "Passive Skill";
static char sFormatEn06[] = "%s retired.";
static char sAreaEn01[]   = "Area Info.";
static char sInputEn16[]  = "Line on Ground";
static char sInputEn18[]  = "Touch Anywhere";
static char sInputJp14[]  = "\xe7\xbd\xa0\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sAreaJp04[]   = "%s\xe3\x82\x92\xe5\x80\x92\xe3\x81\x9b\xef\xbc\x81";
static char sAreaEn02[]   = "Warp Point";
static char sFormatJp05[] =
    "%s\xe3\x81\xae\xe3\x82\xb9\xe3\x83\x86\xe3\x83\xbc\xe3\x82\xbf\xe3\x82\xb9\xe5\xa4\x89\xe5\x8c\x96";
static char sInputJp01[]  = "\xe8\x87\xaa\xe5\x8b\x95\xe7\x99\xba\xe5\x8b\x95";
static char sFormatEn05[] = "%s's Status Change.";
static char sInputJp12[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe9\x81\xb8\xe3\x81\xb6 ";
static char sInputKr08[] = "\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8\xe3\x81\x97\xe3\x81\xa6\xe5\xbc\xbe\xe3\x81\x8f ";
static char sInputJp15[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr06[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr11[] = "\xe7\xaf\x84\xe5\x9b\xb2\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr03[] = "\xe9\x81\xb8\xe3\x82\x93\xe3\x81\xa7\xe9\x80\xa3\xe7\xb6\x9a\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputKr09[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputKr16[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr17[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe5\x86\x86\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputKr04[] = "\xe4\xbd\x8d\xe7\xbd\xae\xe3\x82\x92\xe8\xa4\x87\xe6\x95\xb0\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sInputEn10[] = "Charge Direction";
static char sInputEn17[] = "Circle on Ground";
static char sInputKr02[] = "\xe6\x95\xb5\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputJp11[] = "\xe7\xaf\x84\xe5\x9b\xb2\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sInputJp16[] = "\xe5\x9c\xb0\xe9\x9d\xa2\xe3\x81\xab\xe7\xb7\x9a\xe3\x82\x92\xe6\x8f\x8f\xe3\x81\x8f ";
static char sInputJp18[] = "\xe3\x81\xa9\xe3\x81\x93\xe3\x81\x8b\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81";
static char sFormatKr15[] = "\xe3\x82\xb9\xe3\x83\x86\xe3\x82\xa3\xe3\x83\xbc\xe3\x83\xab\xe5\xa4\xb1\xe6\x95\x97\xef\xbc\x81";
static char sAreaJp07[]   = "\xe3\x80\x8c\xe5\x85\x89\xe3\x82\x8b\xe7\x8e\x89\xe3\x80\x8d\xe3\x82\x92\xe7\xa0\xb4\xe5\xa3\x8a"
                            "\xe3\x81\x97\xe3\x82\x8d\xef\xbc\x81";
static char sAreaJp01[]   = "\xe3\x82\xa8\xe3\x83\xaa\xe3\x82\xa2\xe6\x83\x85\xe5\xa0\xb1";
static char sAreaJp02[]   = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe3\x81\xaf"
                            "\xe5\x87\xba\xe7\x8f\xbe\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x84\xe3\x82\x8b\xef\xbc\x81";
static char sAreaKr07[]   = "\xe3\x80\x8c\xe5\x85\x89\xe3\x82\x8b\xe7\x8e\x89\xe3\x80\x8d\xe3\x82\x92\xe7\xa0\xb4\xe5\xa3\x8a"
                            "\xe3\x81\x97\xe3\x82\x8d\xef\xbc\x81";
static char sInputEn15[]  = "Touch Location";
static char sAreaJp17[]   = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe3\x82\x92"
                            "\xe6\x8e\xa2\xe3\x81\x9b\xef\xbc\x81";
static char sAreaKr10[]   = "\xe3\x83\x9f\xe3\x83\x8b\xe3\x83\x9e\xe3\x83\x83\xe3\x83\x97\xe3\x81\xaf\xe8\xa1\xa8\xe7\xa4\xba"
                            "\xe3\x81\x95\xe3\x82\x8c\xe3\x81\xaa\xe3\x81\x84";
static char sAreaJp18[]   = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe3\x81\xb8"
                            "\xe6\x80\xa5\xe3\x81\x92\xef\xbc\x81";
static char sAreaJp08[] =
    "\xe3\x82\xb9\xe3\x82\xa4\xe3\x83\x83\xe3\x83\x81\xe3\x82\x92\xe5\x85\xa5\xe3\x82\x8c\xe3\x82\x8d\xef\xbc\x81";
static char sAreaJp09[] = "\xe3\x82\xb9\xe3\x82\xa4\xe3\x83\x83\xe3\x83\x81\xe3\x82\x92\xe7\x95\xaa\xe5\x8f\xb7\xe9\xa0\x86"
                          "\xe3\x81\xab\xe5\x85\xa5\xe3\x82\x8c\xe3\x82\x8d\xef\xbc\x81";
static char sAreaJp06[] = "\xe5\x85\xa8\xe5\x93\xa1\xe3\x81\xa7\xe3\x80\x8c\xe5\x85\x89\xe3\x82\x8b\xe7\x8e\x89\xe3\x80\x8d"
                          "\xe3\x82\x92\xe8\xaa\xbf\xe3\x81\xb9\xe3\x82\x8d";
static char sAreaJp11[] =
    "\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe3\x81\xaf\xe7\x84\xa1\xe6\x95\xb5\xe3\x81\xa7\xe5\x80\x92"
    "\xe3\x81\x99\xe3\x81\x93\xe3\x81\xa8\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xef\xbc\x81";
static char sAreaJp12[] = "\xe9\x80\x9a\xe5\xb8\xb8\xe6\x94\xbb\xe6\x92\x83\xe3\x82\x92\xe8\xa1\x8c\xe3\x81\x86\xe3\x81\x93"
                          "\xe3\x81\xa8\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9e\xef\xbc\x81";
static char sAreaJp13[] =
    "\xe3\x82\xb9\xe3\x82\xad\xe3\x83\xab\xe3\x82\x92\xe4\xbd\xbf\xe7\x94\xa8\xe3\x81\x99\xe3\x82\x8b\xe3\x81\x93\xe3\x81\xa8"
    "\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9e\xef\xbc\x81";
static char sAreaKr14[] =
    "\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe3\x82\x92\xe4\xbd\xbf\xe7\x94\xa8\xe3\x81\x99\xe3\x82\x8b\xe3\x81\x93"
    "\xe3\x81\xa8\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9e\xef\xbc\x81";
static char sFormatEn10[] = "PT gained %d Job exp. points!";
static char sAreaKr16[] = "\xe3\x82\xb9\xe3\x82\xa4\xe3\x83\x83\xe3\x83\x81\xe6\xae\x8b\xe6\x95\xb0\xef\xbc\x9a%d\xe5\x80\x8b";
static char sAreaEn06[] = "Check the Bright Sphere together.";
static char sAreaKr17[] = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe3\x82\x92"
                          "\xe6\x8e\xa2\xe3\x81\x9b\xef\xbc\x81";
static char sAreaKr19[] =
    "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe5\x87\xba\xe7\x8f\xbe\xef\xbc\x81";
static char sFormatJp12[] = "%s\xe3\x82\x92\xe5\x88\x88\xe3\x82\x8a\xe5\x8f\x96\xe3\x81\xa3\xe3\x81\x9f\xef\xbc\x81";
static char sFormatJp08[] = "%s\xe6\x89\x80\xe6\x8c\x81\xe6\x95\xb0\xe3\x81\x8c\xe9\x99\x90\xe7\x95\x8c";
static char sInputEn14[]  = "Touch Trap";
static char sInputEn06[]  = "Touch Self";
static char sAreaEn14[]   = "You can't use items!";
static char sAreaEn04[]   = "Defeat %s";
static char sFormatJp15[] = "\xe3\x82\xb9\xe3\x83\x86\xe3\x82\xa3\xe3\x83\xbc\xe3\x83\xab\xe5\xa4\xb1\xe6\x95\x97\xef\xbc\x81";
static char sAreaKr05[]   = "\xe3\x83\x9c\xe3\x82\xb9\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92"
                            "\xe5\x80\x92\xe3\x81\x9b\xef\xbc\x81";
static char sFormatKr05[] =
    "%s\xe3\x81\xae\xe3\x82\xb9\xe3\x83\x86\xe3\x83\xbc\xe3\x82\xbf\xe3\x82\xb9\xe5\xa4\x89\xe5\x8c\x96";
static char sInputJp06[] = "\xe8\x87\xaa\xe5\x88\x86\xe3\x82\x92\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81 ";
static char sAreaEn12[]  = "You can't use regular attacks!";
static char sAreaEn10[]  = "Mini-map will not be displayed.";
static char sInputKr00[] =
    "\xec\xa0\x81\xec\x97\x90\xea\xb2\x8c \xec\x84\xa0\xec\x9d\x84 \xea\xb7\xb8\xeb\xa6\xb0\xeb\x8b\xa4";
static char sAreaJp19[] =
    "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe5\x87\xba\xe7\x8f\xbe\xef\xbc\x81";
static char sAreaEn13[]   = "You can't use skills!";
static char sAreaEn03[]   = "Defeat all monsters!";
static char sFormatKr04[] = "%s\xe3\x81\xae\xe7\x8a\xb6\xe6\x85\x8b\xe5\xa4\x89\xe5\x8c\x96";
static char sFormatKr06[] = "%s\xe3\x81\x8c\xe3\x83\xaa\xe3\x82\xbf\xe3\x82\xa4\xe3\x82\xa2";
static char sAreaEn20[]   = "%s left the party.";
static char sInputKr19[]  = "\xe6\x9c\x80\xe5\xa4\xa7\xe3\x81\xbe\xe3\x81\xa7\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8";
static char sInputKr10[]  = "\xe6\x96\xb9\xe5\x90\x91\xe3\x82\x92\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xbc\xe3\x82\xb8 ";
static char sAreaEn17[]   = "Find a Warp Point!";
static char sAreaEn09[]   = "Turn on the switches in order!";
static char sFormatKr01[] = "(\xec\x9d\x84)\xeb\xa5\xbc \xec\x9e\x85\xec\x88\x98";
static char sAreaKr02[]   = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe3\x81\xaf"
                            "\xe5\x87\xba\xe7\x8f\xbe\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x84\xe3\x82\x8b\xef\xbc\x81";
static char sAreaKr18[]   = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe3\x81\xb8"
                            "\xe6\x80\xa5\xe3\x81\x92\xef\xbc\x81";
static char sInputEn08[]  = "Charge/Release";
static char sAreaJp00[]   = "\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97\xe3\x83\x9d\xe3\x82\xa4\xe3\x83\xb3\xe3\x83\x88\xe5\x87\xba"
                            "\xe7\x8f\xbe\xe6\x9d\xa1\xe4\xbb\xb6";
static char sAreaKr06[]   = "\xe5\x85\xa8\xe5\x93\xa1\xe3\x81\xa7\xe3\x80\x8c\xe5\x85\x89\xe3\x82\x8b\xe7\x8e\x89\xe3\x80\x8d"
                            "\xe3\x82\x92\xe8\xaa\xbf\xe3\x81\xb9\xe3\x82\x8d";
static char sAreaJp03[]   = "\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92\xe5\x85\xa8\xe3\x81\xa6"
                            "\xe5\x80\x92\xe3\x81\x9b\xef\xbc\x81";
static char sAreaKr08[] =
    "\xe3\x82\xb9\xe3\x82\xa4\xe3\x83\x83\xe3\x83\x81\xe3\x82\x92\xe5\x85\xa5\xe3\x82\x8c\xe3\x82\x8d\xef\xbc\x81";
static char sAreaKr09[] = "\xe3\x82\xb9\xe3\x82\xa4\xe3\x83\x83\xe3\x83\x81\xe3\x82\x92\xe7\x95\xaa\xe5\x8f\xb7\xe9\xa0\x86"
                          "\xe3\x81\xab\xe5\x85\xa5\xe3\x82\x8c\xe3\x82\x8d\xef\xbc\x81";
static char sAreaJp10[] = "\xe3\x83\x9f\xe3\x83\x8b\xe3\x83\x9e\xe3\x83\x83\xe3\x83\x97\xe3\x81\xaf\xe8\xa1\xa8\xe7\xa4\xba"
                          "\xe3\x81\x95\xe3\x82\x8c\xe3\x81\xaa\xe3\x81\x84";
static char sAreaKr11[] =
    "\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe3\x81\xaf\xe7\x84\xa1\xe6\x95\xb5\xe3\x81\xa7\xe5\x80\x92"
    "\xe3\x81\x99\xe3\x81\x93\xe3\x81\xa8\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xef\xbc\x81";
static char sAreaKr12[] = "\xe9\x80\x9a\xe5\xb8\xb8\xe6\x94\xbb\xe6\x92\x83\xe3\x82\x92\xe8\xa1\x8c\xe3\x81\x86\xe3\x81\x93"
                          "\xe3\x81\xa8\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9e\xef\xbc\x81";
static char sAreaKr13[] =
    "\xe3\x82\xb9\xe3\x82\xad\xe3\x83\xab\xe3\x82\x92\xe4\xbd\xbf\xe7\x94\xa8\xe3\x81\x99\xe3\x82\x8b\xe3\x81\x93\xe3\x81\xa8"
    "\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9e\xef\xbc\x81";
static char sAreaJp14[] =
    "\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe3\x82\x92\xe4\xbd\xbf\xe7\x94\xa8\xe3\x81\x99\xe3\x82\x8b\xe3\x81\x93"
    "\xe3\x81\xa8\xe3\x81\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9e\xef\xbc\x81";
static char sAreaJp15[] =
    "\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe6\xae\x8b\xe6\x95\xb0\xef\xbc\x9a%d\xe5\x8c\xb9";
static char sAreaEn07[]   = "Destroy the Bright Sphere!";
static char sAreaKr03[]   = "\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92\xe5\x85\xa8\xe3\x81\xa6"
                            "\xe5\x80\x92\xe3\x81\x9b\xef\xbc\x81";
static char sAreaJp05[]   = "\xe3\x83\x9c\xe3\x82\xb9\xe3\x83\xa2\xe3\x83\xb3\xe3\x82\xb9\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92"
                            "\xe5\x80\x92\xe3\x81\x9b\xef\xbc\x81";
static char sFormatEn09[] = "PT gained %d Base exp. points!";
static char sFormatEn15[] = "Steal was unsuccessful!";

static struct {
    /* 000 */ DungeonLabels mLanguages[3];
    /* 0FC */ const char *mEnd;
    /* 100 */
} sDungeonText                    = {{{sAreaJp00,
                                       sAreaJp01,
                                       {sAreaJp02, sAreaJp03, sAreaJp04, sAreaJp05, sAreaJp06, sAreaJp07, sAreaJp08, sAreaJp09, sAreaJp10,
                                        sAreaJp11, sAreaJp12, sAreaJp13, sAreaJp14},
                                       sAreaJp15,
                                       sAreaJp16,
                                       sAreaJp17,
                                       sAreaJp18,
                                       sAreaJp19,
                                       sAreaJp20},
                                      {sAreaEn00,
                                       sAreaEn01,
                                       {sAreaEn02, sAreaEn03, sAreaEn04, sAreaEn05, sAreaEn06, sAreaEn07, sAreaEn08, sAreaEn09, sAreaEn10,
                                        sAreaEn11, sAreaEn12, sAreaEn13, sAreaEn14},
                                       sAreaEn15,
                                       sAreaEn16,
                                       sAreaEn17,
                                       sAreaEn18,
                                       sAreaEn19,
                                       sAreaEn20},
                                      {sAreaKr00,
                                       sAreaKr01,
                                       {sAreaKr02, sAreaKr03, sAreaKr04, sAreaKr05, sAreaKr06, sAreaKr07, sAreaKr08, sAreaKr09, sAreaKr10,
                                        sAreaKr11, sAreaKr12, sAreaKr13, sAreaKr14},
                                       sAreaKr15,
                                       sAreaKr16,
                                       sAreaKr17,
                                       sAreaKr18,
                                       sAreaKr19,
                                       sAreaKr20}},
                                     NULL};
static const char *sSkillInputs[] = {
    sInputJp00, sInputJp01, sInputJp02, sInputJp03, sInputJp04, sInputJp05, sInputJp06, sInputJp07, sInputJp08,
    sInputJp09, sInputJp10, sInputJp11, sInputJp12, sInputJp13, sInputJp14, sInputJp15, sInputJp16, sInputJp17,
    sInputJp18, sInputJp19, sInputEn00, sInputEn01, sInputEn02, sInputEn03, sInputEn04, sInputEn05, sInputEn06,
    sInputEn07, sInputEn08, sInputEn09, sInputEn10, sInputEn11, sInputEn12, sInputEn13, sInputEn14, sInputEn15,
    sInputEn16, sInputEn17, sInputEn18, sInputEn19, sInputKr00, sInputKr01, sInputKr02, sInputKr03, sInputKr04,
    sInputKr05, sInputKr06, sInputKr07, sInputKr08, sInputKr09, sInputKr10, sInputKr11, sInputKr12, sInputKr13,
    sInputKr14, sInputKr15, sInputKr16, sInputKr17, sInputKr18, sInputKr19, NULL};
static FieldMessages sFieldMessages[] = {
    {{sFormatJp00, sFormatJp01, sFormatJp02, sFormatJp03, sFormatJp04, sFormatJp05, sFormatJp06, sFormatJp07, sFormatJp08,
      sFormatJp09, sFormatJp10, sFormatJp11, sFormatJp12, sFormatJp13, sFormatJp14, sFormatJp15},
     &sDungeonText.mLanguages[0]},
    {{sFormatEn00, sFormatEn01, sFormatEn02, sFormatEn03, sFormatEn04, sFormatEn05, sFormatEn06, sFormatEn07, sFormatEn08,
      sFormatEn09, sFormatEn10, sFormatEn11, sFormatEn12, sFormatEn13, sFormatEn14, sFormatEn15},
     &sDungeonText.mLanguages[1]},
    {{sFormatKr00, sFormatKr01, sFormatKr02, sFormatKr03, sFormatKr04, sFormatKr05, sFormatKr06, sFormatKr07, sFormatKr08,
      sFormatKr09, sFormatKr10, sFormatKr11, sFormatKr12, sFormatKr13, sFormatKr14, sFormatKr15},
     &sDungeonText.mLanguages[2]}};

cFieldMenuMap::cFieldMenuMap() :
    mFieldBuffer(0),
    mFieldScreen(NULL),
    mSkillBuffer(0),
    mSkillScreen(NULL),
    mTown(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mTownBuffer(0),
    mMap(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mMapBuffer(0) {
    mSelf       = this;
    mMenuId     = 0;
    mNextMenuId = 0;
    mState      = 0;
    for (s32 i = 0; i < 3; i++) {
        mParty[i].mHp       = 0;
        mParty[i].mSp       = 0;
        mParty[i].mHitTimer = 0;
        mParty[i].mUnk_03   = 1;
        mParty[i].mUnk_04   = 1;
        mStatusColors[i]    = NULL;
        mUnk_2400[i]        = 0;
    }
    mBackgroundReady = false;
    mHideMarkers     = false;
    mBlink           = false;
    mSkillDrawn      = false;
    mBlinkTimer      = 0;
    mSkillIcon       = 255;
    mSkillX          = 0;
    mMapType         = 0;
    mShowGoal        = false;
    mFloor           = 0;
    mUnk_4BFF        = false;
    memset(mMessages, 0, sizeof(mMessages));
    mFirstMessage = 0;
    mMessageCount = 0;
}

cFieldMenuMap::~cFieldMenuMap() {
    this->Release();
}

void cFieldMenuMap::InitGraphics() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(1);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x4000, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x4800, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Priority(0);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x5000, GX_BG_CHARBASE_0x04000);
    G2S_BlendNone();
}

void cFieldMenuMap::AllocateScreens() {
    mRedraw       = true;
    mShowMessages = true;
}

void cFieldMenuMap::LoadGraphics() {
    if (mFieldChars.IsAllocated()) {
        return;
    }
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mTextChars, 1, 32 * 6);
    MenuManager::GetInstance()->GetSubBgPalette()->AllocatePalettes(&mMapPalette, 8);
    MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mMapChars, 4, 256);
    MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mPartyChars, 8, 16 * 16);
    MenuManager::GetInstance()->GetSubObj()->AllocateCharBytes(&mNameChars, sizeof(mNameText), 0);
    MenuManager::GetInstance()->GetSubObj()->AllocateCharBytes(&mSkillChars, sizeof(mSkillText), 0);
    MenuManager::GetInstance()->GetSubObj()->AllocateCharBytes(&mWarningChars, sizeof(mWarnings), 0);
    this->LoadMap(data_020ddb30->mMapType, data_020ddb30->mMapNo, false);
    this->LoadFaces();
    this->LoadIcons();
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1502_fld_bg_ncl.bin"));
        cNcl palette(buffer.mData);
        palette.GetSize();
        MenuManager::GetInstance()->GetSubBgPalette()->AllocatePalettes(&mBgPalette, 5);
        MI_CpuCopyFast(palette.GetColors(), mBgPalette.GetAddress(), 5 * 32);
    }
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1502_fld_bg_ncg.bin"));
        cNcg chars(buffer.mData);
        u32 size = chars.GetSize();
        MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 2, size);
        MI_CpuCopyFast(chars.GetTiles(), mBgChars.GetAddress(), size);
    }
    mFieldBuffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1502_fld_bg2_nsc.bin"));
    mFieldScreen.SetData(mFieldBuffer.mData);
    CopyBgScreen(mFieldScreen, mBg1, mBgChars, mBgPalette, 1, false);
    mSkillBuffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1521_skli_bg2_nsc.bin"));
    mSkillScreen.SetData(mSkillBuffer.mData);
    mBackgroundReady = true;
    MenuPalette palette;
    palette.Load(data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFontPalette, &palette);
    if (!mMapBuffer.mData) {
        mMapBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_map.msg", 0));
        mMap.SetData(mMapBuffer.mData);
        mMap.SetMessage(0);
        mMap.mLineSpacing = 4;
    }
    if (!mTownBuffer.mData) {
        mTownBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_town_menu_sub.msg", 0));
        mTown.SetData(mTownBuffer.mData);
        mTown.SetMessage(0);
        mTown.mLineSpacing = 4;
    }
    this->ResetText();
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mBlankTile.IsAllocated()) {
        MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mBlankTile, 3, 1);
    }
    MI_CpuClearFast(mBlankTile.GetAddress(), mBlankTile.GetSize());
    MI_CpuFill16(mBg0.GetAddress(), mBlankTile.GetTileOffset(0), mBg0.GetSize());
    {
        u16 *map = (u16 *) mBg0.GetAddress();
        u16 tile = mTextChars.GetTileOffset(0) | (mTextPalette.mFirstPalette << 12);
        for (s32 i = 0; i < 32 * 6; i++) {
            map[18 * 32 + i] = tile + i;
        }
    }
    MI_CpuFill16(mBg3.GetAddress(), mBlankTile.GetTileOffset(3), mBg0.GetSize());
    {
        u16 *map = (u16 *) mBg3.GetAddress();
        u16 tile = mPartyChars.GetTileOffset(3) | (mTextPalette.mFirstPalette << 12);
        for (s32 i = 0; i < 16 * 16; i++) {
            map[2 * 32 + i % 16 + (i / 16) * 32] = tile + i;
        }
    }
}

void cFieldMenuMap::Init() {
    if (mState != 0) {
        return;
    }
    MenuManager::GetInstance()->GetSubBg()->Clear();
    this->ClearAllText();
    this->ClearText();
    this->ClearWarnings();
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 0, 7);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 8);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 9);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 1, 10);
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_NONE) {
        data_020ddbbc->mChoosingMessage = false;
    }
    mState = 6;
}

s32 cFieldMenuMap::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            mMarker.Tick(FX32_ONE);
            if (data_020ddb30->mLanguage == 1) {
                mLowHp.Tick(FX32_ONE);
                mDead.Tick(FX32_ONE);
            }
            for (s32 i = 0; i < 3; i++) {
                if (mParty[i].mHitTimer > 0) {
                    mParty[i].mHitTimer--;
                }
            }
            if (++mBlinkTimer == 20) {
                mBlink ^= 1;
                mBlinkTimer = 0;
                for (s32 i = 0; i < 3; i++) {
                    this->CycleAilment(i);
                }
            }
            break;
    }
    return 0;
}

s32 cFieldMenuMap::Draw() {
    switch (mState) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
            break;
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            if (mRedraw) {
                this->ClearText();
                this->ClearWarnings();
                this->DrawParty();
                this->DrawText();
                mRedraw = false;
            } else if (data_020ddbbc->mChoosingMessage) {
                MI_CpuClearFast(mText, sizeof(mText));
                this->DrawText();
            }
            if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
                this->UpdatePalettes();
            }
            this->func_ov054_0215c4ec();
            this->DrawSkill();
            this->DrawIcons();
            this->DrawWarnings();
            break;
    }
    return 0;
}

static inline bool UseDefaultMessages() {
    bool wifi = false;
    if (Multiplayer::GetInstance()) {
        wifi = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_WIFI;
    }
    bool useDefault = false;
    if (wifi && Multiplayer::GetInstance()->GetWifi()->mMatchMode == 0) {
        useDefault = true;
    }
    return useDefault;
}

void cFieldMenuMap::DrawText() {
    if (!MenuManager::GetInstance()->mTownIcons || data_020ddb30->mMapType == GameData::MAP_TOWER_LOBBY) {
        if (mShowMessages) {
            s32 count = mMessageCount;
            if (data_020ddbbc->mChoosingMessage && (u32) count >= 3) {
                count = 2;
            }
            for (s32 i = 0; i < count; i++) {
                s32 y;
                Message *message = &mMessages[(mFirstMessage + i) % 3];
                u16 x            = 10;
                y                = 4 + i * 14;
                for (s32 j = 0; j < 3; j++) {
                    if (!message->mText[j][0]) {
                        continue;
                    }
                    mMap.Format(message->mText[j]);
                    x = this->DrawMessage(mText, 32, message->mColors[j], &mMap, false, x, y, 0, 0);
                }
            }
            if (data_020ddbbc->mChoosingMessage) {
                if (cTaskManager::GetInstance()->mUpdateCount % 20 < 10) {
                    GameData *game = data_020ddb30;
                    s32 index      = data_020ddbbc->mMessageIndex;
                    const char *text;
                    if (UseDefaultMessages()) {
                        text = game->GetDefaultMessage(index);
                    } else {
                        text = game->mQuickMessages[index];
                    }
                    mMap.Format(text);
                    this->DrawMessage(mText, 32, 3, &mMap, false, 10, 32, 0, 0);
                }
                if (!mRedraw) {
                    return;
                }
            }
        } else {
            GameData *game         = data_020ddb30;
            FieldMessages *strings = &sFieldMessages[game->mLanguage];
            s32 gimmick            = game->mGimmick;
            if (gimmick == 0) {
                mMap.Format(strings->mDungeon->mAreaInfo);
                this->DrawMessage(mText, 32, 3, &mMap, false, 10, 4, 0, 0);
                mMap.Format(strings->mDungeon->mGimmicks[gimmick]);
                this->DrawMessage(mText, 32, 1, &mMap, false, 10, 18, 0, 0);
                mMap.Format(strings->mDungeon->mFindWarp);
                this->DrawMessage(mText, 32, 1, &mMap, false, 10, 32, 0, 0);
            } else if (gimmick < 8) {
                if (!game->IsGimmickCleared()) {
                    mMap.Format(strings->mDungeon->mWarpCondition);
                    this->DrawMessage(mText, 32, 3, &mMap, false, 10, 4, 0, 0);
                    if (gimmick == 2) {
                        s32 enemy = game->mGimmickData[0];
                        mMap.Format(strings->mDungeon->mGimmicks[gimmick], cEnemyData::GetInstance()->mEnemies[enemy].mName);
                    } else {
                        mMap.Format(strings->mDungeon->mGimmicks[gimmick]);
                    }
                    this->DrawMessage(mText, 32, 1, &mMap, false, 10, 18, 0, 0);
                    if (gimmick == 1 || gimmick == 2) {
                        mMap.Format(strings->mDungeon->mMonstersLeft, game->mGimmickRemaining);
                        this->DrawMessage(mText, 32, 1, &mMap, false, 10, 32, 0, 0);
                    } else if (gimmick == 1 || gimmick == 2) {
                        // The original checks the same range again for the switch count.
                        mMap.Format(strings->mDungeon->mSwitchesLeft, game->mGimmickRemaining);
                        this->DrawMessage(mText, 32, 1, &mMap, false, 10, 32, 0, 0);
                    }
                } else {
                    mMap.Format(strings->mDungeon->mWarpCondition);
                    this->DrawMessage(mText, 32, 3, &mMap, false, 10, 4, 0, 0);
                    mMap.Format(strings->mDungeon->mWarpOpened);
                    this->DrawMessage(mText, 32, 1, &mMap, false, 10, 18, 0, 0);
                    mMap.Format(strings->mDungeon->mFindWarp);
                    this->DrawMessage(mText, 32, 1, &mMap, false, 10, 32, 0, 0);
                }
            } else {
                mMap.Format(strings->mDungeon->mAreaInfo);
                this->DrawMessage(mText, 32, 3, &mMap, false, 10, 4, 0, 0);
                mMap.Format(strings->mDungeon->mGimmicks[gimmick]);
                this->DrawMessage(mText, 32, 1, &mMap, false, 10, 18, 0, 0);
                mMap.Format(strings->mDungeon->mHurry);
                this->DrawMessage(mText, 32, 1, &mMap, false, 10, 32, 0, 0);
            }
        }
    }
    CMapScript::MiniMap *map = CMapScript::GetInstance()->mMiniMap;
    u8 *nameText             = mNameText;
    if (gMapCategories[(u8) mMapType] == GameData::CATEGORY_GUILD) {
        mMap.Format(cGuildManager::GetInstance()->mName);
    } else {
        mMap.SetMessage(map->mMsgIndex);
    }
    s32 width = 12;
    if (data_020ddb30->mLanguage == 1) {
        width = 6;
    }
    this->DrawShortMessage(nameText, 4, 1, &mMap, 0, 0, 0, width);
    if (data_020ddb30->mMapType >= GameData::MAP_TOWER_LOW && data_020ddb30->mMapType <= GameData::MAP_TOWER_HIGH) {
        mMap.Format("%dF", data_020ddb30->mFloor);
        this->DrawShortMessage(nameText, 4, 1, &mMap, 200, 0, 0, width);
    }
    if (!MenuManager::GetInstance()->mTownIcons || data_020ddb30->mMapType == GameData::MAP_TOWER_LOBBY) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    s8 town           = menu->GetTownIndex(data_020ddb30->mMapType);
    mTown.SetMessage(data_020ddb30->GetShopGoodwill(town));
    this->DrawMessage(mText, 32, 1, &mTown, false, 10, 4, 0, 0);
    menu = MenuManager::GetInstance();
    town = menu->GetTownIndex(data_020ddb30->mMapType);
    mTown.SetMessage(4 + data_020ddb30->GetShopGoodwill2(town));
    this->DrawMessage(mText, 32, 1, &mTown, false, 10, 18, 0, 0);
    s32 id    = 9;
    menu      = MenuManager::GetInstance();
    town      = menu->GetTownIndex(data_020ddb30->mMapType);
    s8 status = cGuildManager::GetInstance()->mOrderAble[town];
    if (status == 1) {
        id = 8;
    } else if (status == 2) {
        id = 10;
    }
    mTown.SetMessage(id);
    this->DrawMessage(mText, 32, 1, &mTown, false, 10, 32, 0, 0);
}

void cFieldMenuMap::func_ov054_0215c4ec() {}

static inline void DrawSubAnimation(cG2DCellAnim *animation, s16 x, s16 y, const cNtrObjChrVrmBlk &chars,
                                    const cNtrPltRamBlk &colors) {
    u16 tile;
    u8 palette        = colors.mFirstPalette;
    tile              = chars.mTileOffset;
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetSubOam()->DrawAnimation(animation, x, y, tile, palette, 0);
}

static inline bool MultiplayerMode(s32 mode) {
    bool active = false;
    if (Multiplayer::GetInstance()) {
        active = Multiplayer::GetInstance()->mMode == mode;
    }
    return active;
}

static inline s32 LinkLevel() {
    s32 level = 0;
    if (Multiplayer::GetInstance()) {
        level = Multiplayer::GetInstance()->GetLinkLevel();
    }
    return level;
}

void cFieldMenuMap::DrawIcons() {
    MenuOam::Params params;
    if (MenuManager::GetInstance()->mTownIcons) {
        params.x           = 0;
        params.y           = 0;
        params.affineIndex = 0;
        params.flags       = 1;
        u8 selected        = 9;
        switch (gMapCategories[(u8) mMapType]) {
            case GameData::CATEGORY_HOTEL:
                selected = 2;
                break;
            case GameData::CATEGORY_ITEM_SHOP:
                selected = 1;
                break;
            case GameData::CATEGORY_WEAPON_SHOP:
                selected = 0;
                break;
            case GameData::CATEGORY_SMITHY:
                selected = 4;
                break;
            case GameData::CATEGORY_BAR:
                selected = 3;
                break;
            case 11:
                selected = 7;
                break;
            case GameData::CATEGORY_TOWN_MENU:
                selected = 5;
                break;
        }
        u8 count = CMapScript::GetInstance()->mIconCount;
        for (s32 i = 0; i < count; i++) {
            CMapScript::Icon *icon = &CMapScript::GetInstance()->mIcons[i];
            s32 sequence           = sMarkerSequences[icon->mType];
            s32 highlight          = icon->mType == selected ? 1 : 0;
            {
                u8 palette        = mFieldPalette.mFirstPalette;
                u16 tile          = mIconChars.mTileOffset;
                MenuManager *menu = MenuManager::GetInstance();
                menu->GetSubOam()->DrawCell(&mIconCells, &mIconAnimations, icon->mX, icon->mY, tile, palette, params.flags,
                                            sequence + highlight, 0);
            }
        }
    } else {
        params.flags = 1;
        if (data_020ddb30->mMapFlags->Test(mMapType) && !MenuManager::GetInstance()->mShowSkill) {
            s32 count = (u8) CMapScript::GetInstance()->mIconCount;
            for (s32 i = 0; i < count; i++) {
                CMapScript::Icon *icon = &CMapScript::GetInstance()->mIcons[i];
                {
                    u8 palette        = mFieldPalette.mFirstPalette;
                    u16 tile          = mFieldChars.mTileOffset;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->GetSubOam()->DrawCell(&mFieldCells, &mFieldAnimations, icon->mX, icon->mY, tile, palette,
                                                params.flags, 10, 0);
                }
            }
            if (mMapType >= GameData::MAP_TOWER_LOW && mMapType <= GameData::MAP_TOWER_HIGH &&
                !FadeManager::GetInstance()->mFading) {
                s32 gimmick = data_020ddb30->mGimmick;
                s32 goal    = data_020ddb30->mGoal;
                if (data_020ddb30->IsGimmickCleared() && gimmick != 3 && gimmick != 8 && mShowGoal) {
                    {
                        u8 palette        = mFieldPalette.mFirstPalette;
                        u16 tile          = mFieldChars.mTileOffset;
                        MenuManager *menu = MenuManager::GetInstance();
                        menu->GetSubOam()->DrawCell(&mFieldCells, &mFieldAnimations, 160 + (goal % 3) * 32,
                                                    48 + (goal / 3) * 32, tile, palette, params.flags, 10, 0);
                    }
                }
                DrawSubAnimation(&mMarker, 221, 136, mFieldChars, mFieldPalette);
            }
        }
        if ((mMapType >= GameData::MAP_TOWER_LOW && mMapType <= GameData::MAP_TOWER_HIGH) ||
            data_020ddb30->mMapType == GameData::MAP_TOWER_CHAT) {
            s32 sequence = -1;
            if (MultiplayerMode(1)) {
                sequence = 15;
                sequence += LinkLevel();
            } else if (MultiplayerMode(2)) {
                sequence = 19;
                sequence += LinkLevel();
            }
            if (sequence != -1) {
                DrawSubCell(&mFieldCells, &mFieldAnimations, 240, 0, mFieldChars, mFieldPalette, 0, sequence, 0);
            }
        }
    }
    DrawSubCell(&mFieldCells, &mFieldAnimations, 4, 20, mFieldChars, mFieldPalette, 3, mParty[0].mHp == 3 ? 1 : 0, 0);
    DrawSubCell(&mFieldCells, &mFieldAnimations, 4, 60, mFieldChars, mFieldPalette, 3, mParty[1].mHp == 3 ? 1 : 0, 0);
    DrawSubCell(&mFieldCells, &mFieldAnimations, 4, 100, mFieldChars, mFieldPalette, 3, mParty[2].mHp == 3 ? 1 : 0, 0);
    for (s32 i = 0; i < 3; i++) {
        if (!mFaces[i].mLoaded) {
            continue;
        }
        s32 shift = 0;
        if (mParty[i].mHitTimer > 0) {
            switch (mParty[i].mHitTimer % 5) {
                case 0:
                case 2:
                case 4:
                    shift = 0;
                    break;
                case 1:
                    shift = -1;
                    break;
                case 3:
                    shift = 1;
                    break;
            }
        }
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            continue;
        }
        s32 sequence      = character->mStats.mConditions.HasAilments() ? 11 + i : 2;
        u8 palette        = mFieldPalette.mFirstPalette;
        u16 tile          = mFieldChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        s32 x             = shift + 4;
        menu->GetSubOam()->DrawCell(&mFieldCells, &mFieldAnimations, x, 28 + i * 40, tile, palette, 2, sequence, 0);
        DrawSubCell(&mFaces[i].mCells, &mFaces[i].mAnimations, x, 28 + i * 40, mFaces[i].mChars, mFaces[i].mPalette, 1, 0, 0);
        if (data_020ddb30->mLanguage == 1) {
            if (mParty[i].mHp == 1 || mParty[i].mHp == 2) {
                DrawSubAnimation(&mLowHp, 8, 33 + i * 40, mFieldChars, mFieldPalette);
            } else if (mParty[i].mHp == 3) {
                DrawSubAnimation(&mDead, 8, 33 + i * 40, mFieldChars, mFieldPalette);
            }
        }
        if (mBlink) {
            if (character->mStats.mStatsRaised) {
                DrawSubCell(&mFieldCells, &mFieldAnimations, 108, 32 + i * 40, mFieldChars, mFieldPalette, 1, 3, 0);
            }
            if (character->mStats.mStatsLowered) {
                DrawSubCell(&mFieldCells, &mFieldAnimations, 108, 44 + i * 40, mFieldChars, mFieldPalette, 1, 4, 0);
            }
            if (i == Multiplayer::GetLocalPlayerId() && Inventory::GetInstance()->IsFull(1)) {
                DrawSubCell(&mFieldCells, &mFieldAnimations, 4, 28 + i * 40, mFieldChars, mFieldPalette, 0, 14, 0);
            }
        }
    }
    if (mShowMessages) {
        DrawSubCell(&mFieldCells, &mFieldAnimations, 0, 139, mFieldChars, mFieldPalette, 0, 27, 0);
    }
    params.x           = 0;
    params.y           = 0;
    params.affineIndex = 0;
    params.palette     = mFontPalette.mFirstPalette;
    params.tile        = mNameChars.mTileOffset;
    params.flags       = 0;
    MenuManager::GetInstance()->GetSubOam()->AddOam(&params, sNameObjects, 7);
    params.tile = mSkillChars.mTileOffset;
    params.x    = mSkillX;
    MenuManager::GetInstance()->GetSubOam()->AddOam(&params, sSkillObjects, 5);
    if (mHideMarkers) {
        return;
    }
    if (!MenuManager::GetInstance()->mTownIcons && MenuManager::GetInstance()->mShowSkill) {
        return;
    }
    if (MenuManager::GetInstance()->mHasEventPosition) {
        return;
    }
    if (data_020ddb30->mChangingTask == true && mMapType >= GameData::MAP_TOWER_LOW && mMapType <= GameData::MAP_TOWER_HIGH) {
        return;
    }
    this->DrawMarkers();
}

void cFieldMenuMap::DrawMarkers() {
    if (!data_020ddb30->mMapFlags->Test(mMapType)) {
        return;
    }
    if (data_020ddb30->mGimmick == 8) {
        return;
    }
    for (u32 i = 0; i < 3; i++) {
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            continue;
        }
        if (character->mBits.mHidden && !character->mStats.mConditions.IsActive(cCondition::STEALTH)) {
            continue;
        }
        if (i != Multiplayer::GetLocalPlayerId()) {
            if (FadeManager::GetInstance()->mFading) {
                continue;
            }
            if (MenuManager::GetInstance()->mTownIcons) {
                continue;
            }
        }
        cVecFx32 pos             = character->GetPosition();
        CMapScript::MiniMap *map = CMapScript::GetInstance()->mMiniMap;
        fx32 originX, originZ;
        switch (mMapType) {
            case GameData::MAP_JUNO:
                originX = -5 * FX32_ONE;
                originZ = FX32_ONE / 2;
                break;
            case GameData::MAP_LABORATORY_B1F:
                originX = FX32_CONST(2.5);
                originZ = -FX32_CONST(1.5);
                break;
            case GameData::MAP_LABORATORY_B2F:
                originX = 0;
                originZ = 2 * FX32_ONE;
                break;
            case GameData::MAP_LABORATORY_B3F:
                originX = 0;
                originZ = FX32_ONE;
                break;
            default:
                originX = 0;
                originZ = 0;
                break;
        }
        s32 x = (pos.x - originX) * 128 / map->mInterval;
        s32 y = (pos.z - originZ) * 128 / map->mInterval;
        if (mMapType >= GameData::MAP_TOWER_LOW && mMapType <= GameData::MAP_TOWER_HIGH) {
            s32 room = data_020ddb30->mDungeonNo;
            x += (room % 3) * 32 - 32;
            y += (room / 3) * 32 - 32;
        } else if (mMapType == GameData::MAP_TOWER_LOBBY) {
            y = (pos.z - originZ) * 128 / (map->mInterval - FX32_CONST(1.5)) + 24;
        }
        if (x >= -64 && x <= 64 && y >= -64 && y <= 64) {
            DrawSubCell(&mFieldCells, &mFieldAnimations, x + 192, y + 80, mFieldChars, mFieldPalette, 0, i + 7, 0);
        }
    }
}

static inline const char *SkillInput(s32 input) {
    return (sSkillInputs + input)[sSkillStride * data_020ddb30->mLanguage];
}

void cFieldMenuMap::DrawSkill() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mTownIcons || !menu->mShowSkill) {
        return;
    }
    s16 id   = menu->mSkillId;
    u8 icon  = mSkillIcon;
    s32 slot = 0;
    if (Multiplayer::GetInstance()) {
        slot = Multiplayer::GetInstance()->GetLocalId();
    }
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (id != 255) {
        if (id == 136) {
            icon = 10;
            mMap.Format(SkillInput(12));
        } else if (id == 93 && character->mBits.mHiding) {
            icon = 12;
            mMap.Format(SkillInput(18));
        } else {
            switch (cSkillDatabase::GetInstance()->GetSkill(id)->GetTargetType()) {
                case 0:
                    mMap.Format(SkillInput(1));
                    break;
                case 1:
                    icon = 0;
                    mMap.Format(SkillInput(2));
                    break;
                case 2:
                    icon = 8;
                    mMap.Format(SkillInput(3));
                    break;
                case 3:
                    icon = 9;
                    mMap.Format(SkillInput(4));
                    break;
                case 4:
                case 5:
                    icon = 1;
                    mMap.Format(SkillInput(5));
                    break;
                case 6:
                    icon = 11;
                    mMap.Format(SkillInput(13));
                    break;
                case 7:
                    icon = 2;
                    mMap.Format(SkillInput(6));
                    break;
                case 8:
                    icon = 3;
                    mMap.Format(SkillInput(7));
                    break;
                case 19:
                    icon = 3;
                    mMap.Format(SkillInput(19));
                    break;
                case 9:
                    icon = 4;
                    mMap.Format(SkillInput(8));
                    break;
                case 10:
                case 11:
                    icon = 5;
                    mMap.Format(SkillInput(9));
                    break;
                case 12:
                    icon = 5;
                    mMap.Format(SkillInput(10));
                    break;
                case 13:
                    icon = 5;
                    mMap.Format(SkillInput(11));
                    break;
                case 14:
                    icon = 6;
                    mMap.Format(SkillInput(16));
                    break;
                case 15:
                    icon = 7;
                    mMap.Format(SkillInput(17));
                    break;
                case 16:
                    icon = 12;
                    mMap.Format(SkillInput(15));
                    break;
                case 17:
                case 18:
                    icon = 12;
                    mMap.Format(SkillInput(14));
                    break;
            }
        }
        u8 *text = mSkillText;
        if (!mSkillDrawn) {
            mCharsShown = mMap.mLength;
            MI_CpuClearFast(text, sizeof(mSkillText));
            s32 width = 12;
            if (data_020ddb30->mLanguage == 1) {
                width = 6;
            }
            mSkillX = mMap.GetCenterOffset(width, 120);
            this->DrawShortMessage(text, 4, 1, &mMap, true, 0, 0, 0, width);
            mSkillDrawn = true;
        }
    }
    if (icon == 255) {
        return;
    }
    u8 palette   = mIconPalette.mFirstPalette;
    u16 tile     = mIconChars.mTileOffset;
    MenuOam *oam = MenuManager::GetInstance()->GetSubOam();
    oam->DrawCell(&mIconCells, &mIconAnimations, 192, 64, tile, palette, 1, icon, 0);
    mSkillIcon = icon;
}

void cFieldMenuMap::DrawParty() {
    char text[16];
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            continue;
        }
        this->SetHp(i, character->mStats.GetHpPercent());
        this->SetSp(i, character->mStats.GetSpPercent());
        if (data_020ddb30->mLanguage != 1) {
            u8 *warning = mWarnings[i];
            if (mParty[i].mHp == 1 || mParty[i].mHp == 2) {
                MenuManager::GetInstance()->SetMenuMessage(219);
                this->DrawMessage(warning, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 0, 0, 1, 8);
            } else if (mParty[i].mHp == 3) {
                MenuManager::GetInstance()->SetMenuMessage(218);
                this->DrawMessage(warning, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 0, 0, 1, 8);
            }
        }
        mMap.Format(character->mName);
        s32 font = 1;
        u16 y    = i * 40 + 7;
        if (data_020ddb30->mLanguage == 2) {
            font = 2;
            y -= 3;
        }
        this->DrawMessage(mPartyText, 16, 0, &mMap, false, 8, y, font, 0);
        u8 level = character->mStats.GetBaseLevel();
        sprintf(text, "Lv %2d/%2d", level, character->mStats.GetJobLevel());
        this->DrawString(mPartyText, 16, 0, text, 36, i * 40 + 16, 1, 8);
        this->DrawString(mPartyText, 16, 0, "HP ", 36, i * 40 + 25, 1, 8);
        s32 color = 0;
        if (mParty[i].mHp == 2 || mParty[i].mHp == 3) {
            color = 12;
        }
        sprintf(text, "%5d", character->mStats.GetHp());
        this->DrawString(mPartyText, 16, color, text, 60, i * 40 + 25, 1, 8);
        this->DrawString(mPartyText, 16, 0, "SP ", 36, i * 40 + 34, 1, 8);
        color = 0;
        if (mParty[i].mSp == 2 || mParty[i].mSp == 3) {
            color = 12;
        }
        sprintf(text, "%5d", character->mStats.mBase.mSp);
        this->DrawString(mPartyText, 16, color, text, 60, i * 40 + 34, 1, 8);
    }
}

void cFieldMenuMap::SetHp(u8 slot, u8 percent) {
    if (percent == 0) {
        mParty[slot].mHp = 3;
    } else if (percent > 0 && percent <= 30) {
        mParty[slot].mHp = 2;
    } else if (percent > 30 && percent <= 50) {
        mParty[slot].mHp = 1;
    } else {
        mParty[slot].mHp = 0;
    }
}

void cFieldMenuMap::SetSp(u8 slot, u8 percent) {
    if (percent == 0) {
        mParty[slot].mSp = 3;
    } else if (percent > 0 && percent <= 30) {
        mParty[slot].mSp = 2;
    } else if (percent > 30 && percent <= 50) {
        mParty[slot].mSp = 1;
    } else {
        mParty[slot].mSp = 0;
    }
}

void cFieldMenuMap::DrawWarnings() {
    for (s32 i = 0; i < 3; i++) {
        MenuOam::Params params;
        params.x           = 0;
        params.y           = i * 40;
        params.affineIndex = 0;
        params.palette     = mFontPalette.mFirstPalette;
        s32 offset         = i * 4;
        params.tile        = offset + mWarningChars.mTileOffset;
        params.flags       = 0;
        if (mBlink) {
            MenuManager::GetInstance()->GetSubOam()->AddOam(&params, sWarningObject, 1);
        }
    }
}

void cFieldMenuMap::ClearWarnings() {
    MI_CpuClearFast(mWarnings, sizeof(mWarnings));
}

void cFieldMenuMap::ClearText() {
    MI_CpuClearFast(mNameText, sizeof(mNameText));
    MI_CpuClearFast(mText, sizeof(mText));
    MI_CpuClearFast(mPartyText, sizeof(mPartyText));
}

void cFieldMenuMap::ClearAllText() {
    MI_CpuClearFast(mSkillText, sizeof(mSkillText));
}

void cFieldMenuMap::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MenuManager::GetInstance()->GetSubOam()->Clear();
        MI_CpuCopyFast(mWarnings, mWarningChars.GetAddress(), sizeof(mWarnings));
        MI_CpuCopyFast(mNameText, mNameChars.GetAddress(), sizeof(mNameText));
        MI_CpuCopyFast(mSkillText, mSkillChars.GetAddress(), sizeof(mSkillText));
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MI_CpuCopyFast(mPartyText, mPartyChars.GetAddress(), sizeof(mPartyText));
        if (!mBackgroundReady) {
            this->UpdateBackground();
            mBackgroundReady = true;
        }
    }
}

void cFieldMenuMap::FreeGraphics() {
    if (!mFieldChars.IsAllocated()) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClearFast(mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetSubOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    mTownBuffer.Free();
    mMapBuffer.Free();
    mFieldBuffer.Free();
    mSkillBuffer.Free();
    menu->GetSubObj()->FreeChars(&mWarningChars);
    menu->GetSubObj()->FreeChars(&mNameChars);
    menu->GetSubObj()->FreeChars(&mSkillChars);
    menu->GetSubObjPalette()->FreePalette(&mFontPalette);
    this->FreeIcons();
    this->FreeFaces();
    menu->GetSubBg()->FreeChars(&mBgChars);
    menu->GetSubBg()->FreeChars(&mMapChars);
    menu->GetSubBg()->FreeChars(&mPartyChars);
    menu->GetSubBg()->FreeChars(&mTextChars);
    menu->GetSubBg()->FreeChars(&mBlankTile);
    menu->GetSubBgPalette()->FreePalette(&mBgPalette);
    menu->GetSubBgPalette()->FreePalette(&mMapPalette);
    menu->GetSubBgPalette()->FreePalette(&mTextPalette);
    menu->GetSubBg()->FreeScreen(&mBg0);
    menu->GetSubBg()->FreeScreen(&mBg1);
    menu->GetSubBg()->FreeScreen(&mBg2);
    menu->GetSubBg()->FreeScreen(&mBg3);
    mAnimationPalette.Free();
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cFieldMenuMap::Release() {
    if (mSelf) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cFieldMenuMap::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldMenuMap::LoadMap(u8 type, u8 mapNo, bool force) {
    if (!mMapChars.IsAllocated()) {
        return;
    }
    char path[256];
    cBuffer buffer(0);
    CMapScript::MiniMap *map               = CMapScript::GetInstance()->mMiniMap;
    mHideMarkers                           = false;
    MenuManager::GetInstance()->mTownIcons = 0;
    switch (gMapCategories[type]) {
        case GameData::CATEGORY_JOB_GUILD:
        case 5:
        case GameData::CATEGORY_HOTEL:
        case GameData::CATEGORY_ITEM_SHOP:
        case GameData::CATEGORY_WEAPON_SHOP:
        case GameData::CATEGORY_SMITHY:
        case GameData::CATEGORY_BAR:
        case 11:
            mHideMarkers = true;
        // Fall through.
        case GameData::CATEGORY_TOWN:
        case GameData::CATEGORY_TOWN_MENU:
            MenuManager::GetInstance()->mTownIcons = 1;
            break;
        case GameData::CATEGORY_GUILD:
        case 12:
        case GameData::CATEGORY_WORLD:
            mHideMarkers = true;
            break;
    }
    if (!force) {
        if (type >= GameData::MAP_TOWER_LOW && type <= GameData::MAP_TOWER_HIGH) {
            if (mFloor == data_020ddb30->mFloor) {
                return;
            }
        } else if (mMapType == type) {
            return;
        }
    }
    mMapType = type;
    if (!map->mFileName[0]) {
        MI_CpuClearFast(mBg2.GetAddress(), 32 * 24 * 2);
        return;
    }
    {
        sprintf(path, data_020ddb30->Get2DPath("/up_menu/map/%s_ncl.bin"), map->mFileName);
        buffer.Load(path);
        cNcl palette(buffer.mData);
        s32 size = palette.GetSize();
        MI_CpuCopyFast(palette.GetColors(), mMapPalette.GetAddress(), size);
    }
    {
        sprintf(path, data_020ddb30->Get2DPath("/up_menu/map/%s_ncg.bin"), map->mFileName);
        buffer.Load(path);
        cNcg chars(buffer.mData);
        s32 size = chars.GetSize();
        MI_CpuCopyFast(chars.GetTiles(), mMapChars.GetAddress(), size);
    }
    if (type < GameData::MAP_TOWER_LOW || type > GameData::MAP_TOWER_HIGH) {
        if (data_020ddb30->mMapFlags->Test(type)) {
            sprintf(path, data_020ddb30->Get2DPath("/up_menu/map/%s_nsc.bin"), map->mFileName);
            buffer.Load(path);
            cNsc screen(buffer.mData);
            s32 tile = mMapChars.GetTileOffset(2);
            screen.CopyRect(mBg2.GetAddress(), 0, 0, mBg2.mWidth, 0, 0, screen.mData->mWidth, screen.mData->mHeight, tile,
                            mMapPalette.mFirstPalette);
        } else {
            MI_CpuClearFast(mBg2.GetAddress(), 32 * 24 * 2);
        }
    } else {
        if (data_020ddb30->mGimmick == 8) {
            MI_CpuClearFast(mBg2.GetAddress(), 32 * 24 * 2);
            return;
        }
        s32 dungeon = type - 67;
        cBuffer areas[9];
        for (s32 i = 0; i < 9; i++) {
            const char *format = data_020ddb30->Get2DPath("/up_menu/map/d07%02d%02d_minimap_nsc.bin");
            sprintf(path, format, dungeon, data_020ddb30->mAreas[i]);
            areas[i].Load(path);
        }
        MI_CpuClearFast(mBg2.GetAddress(), 32 * 24 * 2);
        s32 tile    = mMapChars.GetTileOffset(2);
        s32 palette = mMapPalette.mFirstPalette;
        if (data_020ddb30->mGimmick != 3) {
            for (s32 i = 0; i < 9; i++) {
                if (!data_020ddb30->mRoutes[i]) {
                    u16 *dst = (u16 *) mBg2.GetAddress();
                    s32 y    = i / 3;
                    y        = y * 4 + 4;
                    s32 x    = i % 3;
                    x        = x * 4 + 18;
                    for (s32 row = 0; row < 4; row++) {
                        MI_CpuClearFast(dst + (x + y * 32 + row * 32), 8);
                    }
                } else {
                    cNsc screen(areas[i].mData);
                    u16 stride    = mBg2.mWidth;
                    void *dst     = mBg2.GetAddress();
                    const u8 *src = screen.GetScreen();
                    s32 x         = (i % 3) * 4 + 18;
                    s32 y         = (i / 3) * 4 + 4;
                    cNsc::CopyScreen(dst, x, y, stride, src, 0, 0, screen.mData->mWidth, 0, 4, 4, tile, palette);
                }
            }
        } else {
            cNsc screen(areas[4].mData);
            MI_CpuClearFast(mBg2.GetAddress(), 32 * 24 * 2);
            u16 stride    = mBg2.mWidth;
            void *dst     = mBg2.GetAddress();
            const u8 *src = screen.GetScreen();
            cNsc::CopyScreen(dst, 22, 8, stride, src, 0, 0, screen.mData->mWidth, 0, 4, 4, tile, palette);
        }
        this->SetGoalVisible(true);
        if (!mUnk_4BFF) {
            mUnk_4BFF = true;
        } else {
            mFloor = data_020ddb30->mFloor;
        }
    }
}

void cFieldMenuMap::ReloadIcons() {
    this->FreeIcons();
    this->LoadFaces();
    this->LoadIcons();
    MenuManager::GetInstance()->ClearButtons();
}

void cFieldMenuMap::SetGoalVisible(bool value) {
    mShowGoal = value;
}

void cFieldMenuMap::SetHitTimer(u8 slot, s32 frames) {
    mParty[slot].mHitTimer = frames;
}

void cFieldMenuMap::UpdateStatusPalette(u8 slot, s32 condition) {
    if (!mStatusColors[slot]) {
        return;
    }
    s32 offset;
    switch (condition) {
        case cCondition::POISON:
            offset = 2;
            break;
        case cCondition::SILENCE:
            offset = 8;
            break;
        case cCondition::BLIND:
            offset = 14;
            break;
        case cCondition::CURSE:
            offset = 20;
            break;
        case cCondition::CONFUSION:
            offset = 26;
            break;
        case cCondition::UNDEAD:
            offset = 34;
            break;
        case cCondition::PETRIFY:
            offset = 40;
            break;
        case cCondition::FREEZE:
            offset = 46;
            break;
        case cCondition::STUN:
            offset = 52;
            break;
        case cCondition::SLEEP:
            offset = 58;
            break;
        default:
            offset = 2;
            break;
    }
    MI_CpuCopy8((u8 *) mAnimationPalette.mData->pRawData + offset, mStatusColors[slot], 6);
}

void cFieldMenuMap::UpdatePalettes() {
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (character) {
            this->UpdateStatusPalette(i, character->mStats.mConditions.mUnk_54);
        }
    }
}

void cFieldMenuMap::CycleAilment(u8 slot) {
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        return;
    }
    cCondition &conditions = character->mStats.mConditions;
    if (!conditions.HasAilments()) {
        return;
    }
    s32 current              = conditions.mUnk_54;
    cCondition::Entry *entry = conditions.mAilments;
    s32 next                 = entry->mId;
    for (;;) {
        if (entry->mId == current) {
            break;
        }
        entry = entry->mNext;
    }
    if (entry->mNext) {
        next = entry->mNext->mId;
    }
    conditions.mUnk_54 = next;
}

void cFieldMenuMap::UpdateBackground() {
    if (MenuManager::GetInstance()->mTownIcons) {
        return;
    }
    if (MenuManager::GetInstance()->mShowSkill) {
        CopyBgScreen(mSkillScreen, mBg1, mBgChars, mBgPalette, 1, false);
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    } else {
        CopyBgScreen(mFieldScreen, mBg1, mBgChars, mBgPalette, 1, false);
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    }
    if (data_020ddb30->mMapType >= GameData::MAP_TOWER_LOW && data_020ddb30->mMapType <= GameData::MAP_TOWER_HIGH) {
        this->SetMessageDisplay(mShowMessages);
    }
    mSkillDrawn = false;
}

void cFieldMenuMap::LoadFaces() {
    for (s32 i = 0; i < 3; i++) {
        char path[512]        = {};
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            mFaces[i].mLoaded = false;
            mStatusColors[i]  = NULL;
            continue;
        }
        CharacterAppearance appearance = character->mAppearance;
        u8 gender                      = appearance.mHead / 23;
        u8 color                       = appearance.mPalette % 8;
        u8 face                        = appearance.mHead % 23;
        u16 id                         = 0x1600 + gender * 0x80 + face;
        sprintf(path, data_020ddb30->Get2DPath("/up_menu/face/sis%4x_%d_%c.NCGR"), id, face + 1, gender == 0 ? 'm' : 'f');
        MenuCharacters chars;
        chars.Load(path);
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mFaces[i].mChars, &chars);
        sprintf(path, data_020ddb30->Get2DPath("/up_menu/face/%s"), data_020c4d54[color]);
        MenuPalette palette;
        palette.Load(path);
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFaces[i].mPalette, &palette);
        sprintf(path, data_020ddb30->Get2DPath("/up_menu/face/sis%4x_%d_%c.NCER"), id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mCells.Load(path);
        sprintf(path, data_020ddb30->Get2DPath("/up_menu/face/sis%4x_%d_%c.NANR"), id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mAnimations.Load(path);
        mFaces[i].mLoaded = true;
    }
}

void cFieldMenuMap::FreeFaces() {
    for (s32 i = 0; i < 3; i++) {
        if (mFaces[i].mLoaded) {
            MenuManager::GetInstance()->GetSubObj()->FreeChars(&mFaces[i].mChars);
            MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mFaces[i].mPalette);
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}

void cFieldMenuMap::Refresh() {
    this->FreeFaces();
    this->LoadFaces();
    this->InitStatusPalettes();
    mRedraw = true;
}

void cFieldMenuMap::InitStatusPalettes() {
    for (s32 i = 0; i < 3; i++) {
        if (mFaces[i].mLoaded) {
            mStatusColors[i] = (u8 *) mFieldPalette.GetAddress();
            mStatusColors[i] += 130 + i * 6;
        } else {
            mStatusColors[i] = NULL;
        }
    }
}

static inline void InitAnimations(cFieldMenuMap *menu) {
    menu->mMarker.Init(menu->mFieldCells.mData, menu->mFieldAnimations.mData, NULL);
    menu->mMarker.SetSequence(26, true);
    if (data_020ddb30->mLanguage == 1) {
        menu->mLowHp.Init(menu->mFieldCells.mData, menu->mFieldAnimations.mData, NULL);
        menu->mLowHp.SetSequence(28, true);
        menu->mDead.Init(menu->mFieldCells.mData, menu->mFieldAnimations.mData, NULL);
        menu->mDead.SetSequence(29, true);
    }
}

void cFieldMenuMap::LoadIcons() {

    if (mFieldChars.IsAllocated()) {
        return;
    }
    cFile::ChangeDir(data_020ddb30->Get2DPath("/up_menu/cell"));
    MenuCharacters chars;
    MenuPalette palette;
    u8 town = MenuManager::GetInstance()->mTownIcons;
    if (town) {
        s32 tiles = 145;
        if (data_020ddb30->mLanguage == 1) {
            tiles = 157;
        }
        chars.Load("sis152e_fld_obj.NCGR");
        MenuManager::GetInstance()->GetSubObj()->AllocateTiles(&mFieldChars, tiles, 0);
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mFieldChars, &chars);
        chars.Load("sis152f_town_obj.NCGR");
        MenuManager::GetInstance()->GetSubObj()->AllocateTiles(&mIconChars, 187, 0);
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mIconChars, &chars);
        palette.Load("sis152e_fld_obj.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFieldPalette, &palette);
        mFieldCells.Load("sis152e_fld_obj.NCER");
        mFieldAnimations.Load("sis152e_fld_obj.NANR");
        InitAnimations(this);
        mIconCells.Load("sis152f_town_obj.NCER");
        mIconAnimations.Load("sis152f_town_obj.NANR");
    } else {
        s32 tiles = 145;
        chars.Load("sis152e_fld_obj.NCGR");
        if (data_020ddb30->mLanguage == 1) {
            tiles = 157;
        }
        MenuManager::GetInstance()->GetSubObj()->AllocateTiles(&mFieldChars, tiles, 0);
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mFieldChars, &chars);
        chars.Load("sis1521_skli.NCGR");
        MenuManager::GetInstance()->GetSubObj()->AllocateTiles(&mIconChars, 187, 0);
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mIconChars, &chars);
        palette.Load("sis152e_fld_obj.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFieldPalette, &palette);
        palette.Load("sis1521_skli.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mIconPalette, &palette);
        mFieldCells.Load("sis152e_fld_obj.NCER");
        mFieldAnimations.Load("sis152e_fld_obj.NANR");
        mIconCells.Load("sis1521_skli.NCER");
        mIconAnimations.Load("sis1521_skli.NANR");
        InitAnimations(this);
    }
    mAnimationPalette.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis152e_anim.NCLR"));
    this->InitStatusPalettes();
}

void cFieldMenuMap::FreeIcons() {
    mFieldCells.Free();
    mFieldAnimations.Free();
    mIconCells.Free();
    mIconAnimations.Free();
    mMarker.Reset();
    if (data_020ddb30->mLanguage == 1) {
        mLowHp.Reset();
        mDead.Reset();
    }
    if (mFieldChars.IsAllocated()) {
        MenuManager::GetInstance()->GetSubObj()->FreeChars(&mFieldChars);
    }
    if (mIconChars.IsAllocated()) {
        MenuManager::GetInstance()->GetSubObj()->FreeChars(&mIconChars);
    }
    if (mFieldPalette.IsAllocated()) {
        MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mFieldPalette);
    }
    if (mIconPalette.IsAllocated()) {
        MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mIconPalette);
    }
}

void cFieldMenuMap::ShowMessage(s32 kind, const char *name, s32 arg) {
    if (mMessageCount < 3) {
        mMessageCount++;
    } else {
        mFirstMessage = (mFirstMessage + 1) % 3;
    }
    Message *message    = &mMessages[(mFirstMessage + mMessageCount - 1) % 3];
    message->mColors[0] = sMessageColors[kind];
    message->mColors[1] = sMessageColors[kind];
    message->mColors[2] = sMessageColors[kind];
    memset(message->mText, 0, sizeof(message->mText));
    FieldMessages *strings = &sFieldMessages[data_020ddb30->mLanguage];
    switch (kind) {
        case 1:
            strcpy(message->mText[0], name);
            break;
        case 2:
        case 3:
            sprintf(message->mText[0], strings->mFormats[0]);
            sprintf(message->mText[1], name);
            sprintf(message->mText[2], strings->mFormats[1]);
            message->mColors[1] = 6;
            break;
        case 4:
            sprintf(message->mText[0], strings->mFormats[2], name);
            sprintf(message->mText[1], (const char *) arg);
            sprintf(message->mText[2], strings->mFormats[3]);
            message->mColors[1] = 3;
            break;
        case 5:
            sprintf(message->mText[0], strings->mFormats[4], name);
            break;
        case 6:
        case 7:
            sprintf(message->mText[0], strings->mFormats[5], name);
            break;
        case 8:
            sprintf(message->mText[0], strings->mFormats[6], name);
            break;
        case 9:
            sprintf(message->mText[0], strings->mFormats[7]);
            break;
        case 10:
            sprintf(message->mText[0], strings->mFormats[8], name);
            break;
        case 11:
            sprintf(message->mText[0], strings->mFormats[9], name);
            break;
        case 12:
            sprintf(message->mText[0], strings->mFormats[10], name);
            break;
        case 13:
            sprintf(message->mText[0], strings->mFormats[11], name);
            break;
        case 14:
            sprintf(message->mText[0], strings->mFormats[12], name);
            break;
        case 15:
            sprintf(message->mText[0], strings->mFormats[13], name);
            break;
        case 16:
            sprintf(message->mText[0], strings->mFormats[14], name);
            break;
        case 17:
            sprintf(message->mText[0], strings->mFormats[15]);
            break;
        case 18:
            sprintf(message->mText[0], strings->mFormats[2], name);
            break;
        case 19:
            sprintf(message->mText[0], name);
            sprintf(message->mText[1], strings->mFormats[3]);
            message->mColors[0] = 3;
            break;
        case 20:
            if (data_020ddb30->mGimmick > 0 && data_020ddb30->mGimmick < 8) {
                sprintf(message->mText[0], strings->mDungeon->mWarpCondition);
            } else {
                sprintf(message->mText[0], strings->mDungeon->mAreaInfo);
            }
            break;
        case 21: {
            s32 gimmick = data_020ddb30->mGimmick;
            if (gimmick == 2) {
                s32 enemy = data_020ddb30->mGimmickData[0];
                sprintf(message->mText[0], strings->mDungeon->mGimmicks[gimmick],
                        cEnemyData::GetInstance()->mEnemies[enemy].mName);
            } else {
                sprintf(message->mText[0], strings->mDungeon->mGimmicks[gimmick]);
            }
            break;
        }
        case 22:
            sprintf(message->mText[0], strings->mDungeon->mWarpOpened);
            break;
        case 23:
            sprintf(message->mText[0], strings->mDungeon->mLeftParty, name);
            break;
    }
    mRedraw = true;
}

void cFieldMenuMap::ToggleMessages() {
    this->SetMessageDisplay(!mShowMessages);
}

void cFieldMenuMap::SetMessageDisplay(bool show) {
    u16 *map = (u16 *) mBg1.GetAddress();
    s32 palette;
    if (!show) {
        mShowMessages = false;
        palette       = 12 << 12;
    } else {
        mShowMessages = true;
        palette       = 10 << 12;
    }
    for (s32 y = 0; y < 6; y++) {
        s32 offset = (y + 18) * 32;
        for (s32 x = 0; x < 32; x++) {

            u16 tile        = map[offset + x] & 0xfff;
            map[offset + x] = palette | tile;
        }
    }
    mRedraw = true;
}
