#include "053_FieldMenu/cFieldMenu.hpp"
#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/JobData.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cAction.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/EquipmentPreview.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Random.hpp"
#include "System/cFile.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {28, 24, 67, 43},     {68, 24, 107, 43},    {108, 24, 147, 43},  {148, 24, 187, 43},
    {44, 152, 107, 175},  {148, 152, 211, 175}, {18, 152, 81, 175},   {96, 152, 159, 175}, {176, 152, 239, 175},
    {96, 152, 159, 175},  {228, 24, 255, 40},   {0, 24, 27, 40},      {44, 166, 115, 189}, {148, 166, 219, 189},
    {224, 0, 255, 15},    {64, 144, 111, 167},  {144, 144, 191, 167}, {48, 144, 95, 167},  {104, 144, 151, 167},
    {160, 144, 207, 167}, {191, 72, 224, 86},   {191, 104, 224, 120}, {44, 152, 107, 175}, {148, 152, 211, 175},
    {8, 48, 247, 63},     {8, 64, 247, 79},     {8, 80, 247, 95},     {8, 96, 247, 111},   {8, 112, 247, 127},
    {8, 128, 247, 143},   {40, 80, 79, 159},    {108, 80, 147, 159},  {176, 80, 215, 159}};
struct JobOffsets {
    /* 00 */ s8 offsets[34][2];
    /* 44 */
};

static const JobOffsets sJobOffsets = {{
    {3, -1}, {3, -2}, {4, -1}, {4, -1}, {3, -1}, {3, -1}, {4, -1}, {2, -2}, {4, -1}, {2, -2}, {3, -1}, {1, -2},
    {1, -2}, {3, -2}, {2, -2}, {3, -2}, {1, -1}, {2, -1}, {3, -1}, {3, -1}, {3, -1}, {2, -1}, {3, -1}, {3, -1},
    {3, -1}, {3, -1}, {3, -1}, {3, -1}, {3, -1}, {3, -2}, {3, -1}, {3, -1}, {1, -1}, {3, -1},
}};

static const s32 sTabOrder[][4]           = {{0, 1, 2, 3}, {1, 0, 2, 3}, {2, 0, 1, 3}, {3, 0, 1, 2}};
static const PaletteTiming sTargetTiming  = {{11, 9, 9, 9, 35, 9, 9, 9}};
static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};
static s16 sMessageCount                  = 22;
// Each language has its own UTF-8 strings, even where the text is identical.
static char sTargetJa00[] = "\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe3\x82\x92\xe4\xbd\xbf\xe7\x94\xa8\xe3\x81\x99"
                            "\xe3\x82\x8b\xe3\x82\xad\xe3\x83\xa3\xe3\x83\xa9\xe3\x82\xaf\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92 "
                            "\n\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x8f\xe3\x81\xa0\xe3\x81"
                            "\x95\xe3\x81\x84\xe3\x80\x82 ";
static char sTargetJa15[] = "%s\xe3\x81\xae\n\xe6\x94\xbb\xe6\x92\x83\xe5\x8a\x9b\xe3\x81\x8c\xe4\xb8\x8a\xe6\x98\x87\xe3\x81"
                            "\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa02[] =
    "%s\xe3\x81\xae\n\xef\xbc\xb3\xef\xbc\xb0\xe3\x82\x92%d\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo18[] = "%s\xe3\x81\xae\n\xe8\xa3\x85\xe5\x82\x99\xe3\x82\x92\xe5\xa4\x89\xe6\x9b\xb4\xe3\x81\x97\xe3\x81"
                            "\xbe\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa18[] = "%s\xe3\x81\xae\n\xe8\xa3\x85\xe5\x82\x99\xe3\x82\x92\xe5\xa4\x89\xe6\x9b\xb4\xe3\x81\x97\xe3\x81"
                            "\xbe\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa09[] = "%s\xe3\x81\xae\n\xef\xbc\xa8\xef\xbc\xb0\xef\xbc\x8f\xef\xbc\xb3\xef\xbc\xb0\xe3\x81\x8c\xe5\xae"
                            "\x8c\xe5\x85\xa8\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa14[] = "%s\xe3\x81\xae\n\xe7\xa7\xbb\xe5\x8b\x95\xe3\x82\xb9\xe3\x83\x94\xe3\x83\xbc\xe3\x83\x89\xe3\x81"
                            "\x8c\xe4\xb8\x8a\xe6\x98\x87\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa07[] = "%s\xe3\x81\x8c\n\xe5\xbe\xa9\xe6\xb4\xbb\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo08[] = "%s\xe3\x81\xae\n\xef\xbc\xa8\xef\xbc\xb0\xef\xbc\x8f\xef\xbc\xb3\xef\xbc\xb0\xe3\x81\x8c\xe5\x8d"
                            "\x8a\xe5\x88\x86\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo09[] = "%s\xe3\x81\xae\n\xef\xbc\xa8\xef\xbc\xb0\xef\xbc\x8f\xef\xbc\xb3\xef\xbc\xb0\xe3\x81\x8c\xe5\xae"
                            "\x8c\xe5\x85\xa8\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo15[] = "%s\xe3\x81\xae\n\xe6\x94\xbb\xe6\x92\x83\xe5\x8a\x9b\xe3\x81\x8c\xe4\xb8\x8a\xe6\x98\x87\xe3\x81"
                            "\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa11[] = "%s\xe3\x81\xae\n\xe5\x91\xaa\xe3\x81\x84\xe7\x8a\xb6\xe6\x85\x8b\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe"
                            "\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa12[] =
    "%s\xe3\x81\xae\n\xe6\xaf\x92\xe3\x83\xbb\xe6\xb7\xb7\xe4\xb9\xb1\xe3\x83\xbb\xe6\xb2\x88\xe9\xbb\x99\xe3\x83\xbb\xe6\x9a"
    "\x97\xe9\x97\x87\xe7\x8a\xb6\xe6\x85\x8b\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa06[] = "%s\xe3\x81\xab\xe3\x81\xaf\n\xe4\xbd\xbf\xe3\x81\x86\xe3\x81\x93\xe3\x81\xa8\xe3\x81\x8c\xe3\x81"
                            "\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetKo06[] = "%s\xe3\x81\xab\xe3\x81\xaf\n\xe4\xbd\xbf\xe3\x81\x86\xe3\x81\x93\xe3\x81\xa8\xe3\x81\x8c\xe3\x81"
                            "\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetKo01[] =
    "%s\xe3\x81\xae \n\xef\xbc\xa8\xef\xbc\xb0\xe3\x82\x92%d\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa16[] = "%s\xe3\x81\xae\n\xe9\xad\x94\xe6\xb3\x95\xe6\x94\xbb\xe6\x92\x83\xe5\x8a\x9b\xe3\x81\x8c\xe4\xb8"
                            "\x8a\xe6\x98\x87\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa17[] = "\xe8\xa3\x85\xe5\x82\x99\xe3\x81\x99\xe3\x82\x8b\xe3\x82\xad\xe3\x83\xa3\xe3\x83\xa9\xe3\x82\xaf"
                            "\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92\n\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81\xe3\x81\x97\xe3\x81"
                            "\xa6\xe3\x81\x8f\xe3\x81\xa0\xe3\x81\x95\xe3\x81\x84\xe3\x80\x82";
static char sTargetJa03[] = "%s\xe3\x81\xae\n\xef\xbc\xa8\xef\xbc\xb0\xe3\x81\x8c\xe5\xae\x8c\xe5\x85\xa8\xe5\x9b\x9e\xe5\xbe"
                            "\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo19[] =
    "%s\xe3\x81\xaf\n\xe8\xa3\x85\xe5\x82\x99\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetKo20[] =
    "\xe6\x89\x80\xe6\x8c\x81\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe3\x81\xab\xe7\xa9\xba\xe3\x81\x8d\xe3\x81\x8c"
    "\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9f\xe3\x82\x81\n\xe8\xa3\x85\xe5\x82\x99\xe3\x81\xae\xe5\xa4\x89\xe6\x9b\xb4\xe3\x81"
    "\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetKo21[] = "\xe4\xb8\xa1\xe6\x89\x8b\xe7\x94\xa8\xe6\xad\xa6\xe5\x99\xa8\xe3\x82\x92\xe8\xa3\x85\xe5\x82\x99"
                            "\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x84\xe3\x82\x8b\xe3\x81\x9f\xe3\x82\x81\n\xe8\xa3\x85\xe5\x82"
                            "\x99\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetKo16[] = "%s\xe3\x81\xae\n\xe9\xad\x94\xe6\xb3\x95\xe6\x94\xbb\xe6\x92\x83\xe5\x8a\x9b\xe3\x81\x8c\xe4\xb8"
                            "\x8a\xe6\x98\x87\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetEn02[] = "%s recovered\n%d SP.";
static char sTargetEn01[] = "%s recovered\n%d HP.";
static char sTargetEn13[] = "%s's\nAttack Speed increased.";
static char sTargetEn15[] = "%s's\nAttack Power increased.";
static char sTargetEn05[] = "%s recovered\nfrom all abnormal status effects.";
static char sTargetEn06[] = "This cannot be used\non %s.";
static char sTargetEn07[] = "%s was revived.";
static char sTargetEn08[] = "Half of %s's\nHP and SP were recovered.";
static char sTargetEn09[] = "All of %s's\nHP and SP were recovered.";
static char sTargetKo05[] = "%s\xe3\x81\xae\n\xe5\x85\xa8\xe3\x81\xa6\xe3\x81\xae\xe7\x8a\xb6\xe6\x85\x8b\xe7\x95\xb0\xe5\xb8"
                            "\xb8\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetEn11[] = "%s recovered\nfrom the Curse status.";
static char sTargetEn12[] = "%s recovered from Poison,\nConfusion, Silence, and Darkness.";
static char sTargetEn04[] = "%s's SP\nwas fully recovered.";
static char sTargetJa19[] =
    "%s\xe3\x81\xaf\n\xe8\xa3\x85\xe5\x82\x99\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetEn03[] = "%s's HP\nwas fully recovered.";
static char sTargetEn16[] = "%s's\nMagic Attack Power increased.";
static char sTargetEn17[] = "Touch the character\nto equip this on.";
static char sTargetEn18[] = "%s's\nequipment was changed.";
static char sTargetEn14[] = "%s's\nMovement Speed increased.";
static char sTargetEn20[] = "There is no room in your\ninventory to change equipment.";
static char sTargetEn21[] = "This cannot be equipped with\nwith a 2-handed weapon.";
static char sTargetKo00[] =
    "\xec\x95\x84\xec\x9d\xb4\xed\x85\x9c\xec\x9d\x84 \xec\x82\xac\xec\x9a\xa9\xed\x95\x98\xeb\x8a\x94 "
    "\xec\xba\x90\xeb\xa6\xad\xed\x84\xb0\xeb\xa5\xbc\n\xed\x84\xb0\xec\xb9\x98\xed\x95\xb4 "
    "\xec\xa3\xbc\xec\x84\xb8\xec\x9a\x94\xe3\x80\x82 ";
static char sTargetJa01[] =
    "%s\xe3\x81\xae \n\xef\xbc\xa8\xef\xbc\xb0\xe3\x82\x92%d\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo02[] =
    "%s\xe3\x81\xae\n\xef\xbc\xb3\xef\xbc\xb0\xe3\x82\x92%d\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo03[] = "%s\xe3\x81\xae\n\xef\xbc\xa8\xef\xbc\xb0\xe3\x81\x8c\xe5\xae\x8c\xe5\x85\xa8\xe5\x9b\x9e\xe5\xbe"
                            "\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo04[] = "%s\xe3\x81\xae\n\xef\xbc\xb3\xef\xbc\xb0\xe3\x81\x8c\xe5\xae\x8c\xe5\x85\xa8\xe5\x9b\x9e\xe5\xbe"
                            "\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetEn10[] = "%s recovered\nfrom the abnormal status effect.";
static char sTargetJa13[] = "%s\xe3\x81\xae\n\xe6\x94\xbb\xe6\x92\x83\xe3\x82\xb9\xe3\x83\x94\xe3\x83\xbc\xe3\x83\x89\xe3\x81"
                            "\x8c\xe4\xb8\x8a\xe6\x98\x87\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo07[] = "%s\xe3\x81\x8c\n\xe5\xbe\xa9\xe6\xb4\xbb\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa05[] = "%s\xe3\x81\xae\n\xe5\x85\xa8\xe3\x81\xa6\xe3\x81\xae\xe7\x8a\xb6\xe6\x85\x8b\xe7\x95\xb0\xe5\xb8"
                            "\xb8\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa08[] = "%s\xe3\x81\xae\n\xef\xbc\xa8\xef\xbc\xb0\xef\xbc\x8f\xef\xbc\xb3\xef\xbc\xb0\xe3\x81\x8c\xe5\x8d"
                            "\x8a\xe5\x88\x86\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetJa10[] = "%s\xe3\x81\xae\n\xe6\xaf\x92\xe7\x8a\xb6\xe6\x85\x8b\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81"
                            "\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo11[] = "%s\xe3\x81\xae\n\xe5\x91\xaa\xe3\x81\x84\xe7\x8a\xb6\xe6\x85\x8b\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe"
                            "\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo12[] =
    "%s\xe3\x81\xae\n\xe6\xaf\x92\xe3\x83\xbb\xe6\xb7\xb7\xe4\xb9\xb1\xe3\x83\xbb\xe6\xb2\x88\xe9\xbb\x99\xe3\x83\xbb\xe6\x9a"
    "\x97\xe9\x97\x87\xe7\x8a\xb6\xe6\x85\x8b\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo13[] = "%s\xe3\x81\xae\n\xe6\x94\xbb\xe6\x92\x83\xe3\x82\xb9\xe3\x83\x94\xe3\x83\xbc\xe3\x83\x89\xe3\x81"
                            "\x8c\xe4\xb8\x8a\xe6\x98\x87\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo14[] = "%s\xe3\x81\xae\n\xe7\xa7\xbb\xe5\x8b\x95\xe3\x82\xb9\xe3\x83\x94\xe3\x83\xbc\xe3\x83\x89\xe3\x81"
                            "\x8c\xe4\xb8\x8a\xe6\x98\x87\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetKo10[] = "%s\xe3\x81\xae\n\xe6\xaf\x92\xe7\x8a\xb6\xe6\x85\x8b\xe3\x82\x92\xe5\x9b\x9e\xe5\xbe\xa9\xe3\x81"
                            "\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetEn00[] = "Touch the character to use\nthe item on.";
static char sTargetKo17[] = "\xe8\xa3\x85\xe5\x82\x99\xe3\x81\x99\xe3\x82\x8b\xe3\x82\xad\xe3\x83\xa3\xe3\x83\xa9\xe3\x82\xaf"
                            "\xe3\x82\xbf\xe3\x83\xbc\xe3\x82\x92\n\xe3\x82\xbf\xe3\x83\x83\xe3\x83\x81\xe3\x81\x97\xe3\x81"
                            "\xa6\xe3\x81\x8f\xe3\x81\xa0\xe3\x81\x95\xe3\x81\x84\xe3\x80\x82";
static char sTargetJa04[] = "%s\xe3\x81\xae\n\xef\xbc\xb3\xef\xbc\xb0\xe3\x81\x8c\xe5\xae\x8c\xe5\x85\xa8\xe5\x9b\x9e\xe5\xbe"
                            "\xa9\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
static char sTargetEn19[] = "This cannot be equipped\nby %s.";
static char sTargetJa20[] =
    "\xe6\x89\x80\xe6\x8c\x81\xe3\x82\xa2\xe3\x82\xa4\xe3\x83\x86\xe3\x83\xa0\xe3\x81\xab\xe7\xa9\xba\xe3\x81\x8d\xe3\x81\x8c"
    "\xe3\x81\xaa\xe3\x81\x84\xe3\x81\x9f\xe3\x82\x81\n\xe8\xa3\x85\xe5\x82\x99\xe3\x81\xae\xe5\xa4\x89\xe6\x9b\xb4\xe3\x81"
    "\x8c\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static char sTargetJa21[] = "\xe4\xb8\xa1\xe6\x89\x8b\xe7\x94\xa8\xe6\xad\xa6\xe5\x99\xa8\xe3\x82\x92\xe8\xa3\x85\xe5\x82\x99"
                            "\xe3\x81\x97\xe3\x81\xa6\xe3\x81\x84\xe3\x82\x8b\xe3\x81\x9f\xe3\x82\x81\n\xe8\xa3\x85\xe5\x82"
                            "\x99\xe3\x81\xa7\xe3\x81\x8d\xe3\x81\xbe\xe3\x81\x9b\xe3\x82\x93\xe3\x80\x82";
static const char *sMessages[] = {
    sTargetJa00, sTargetJa01, sTargetJa02, sTargetJa03, sTargetJa04, sTargetJa05, sTargetJa06, sTargetJa07, sTargetJa08,
    sTargetJa09, sTargetJa10, sTargetJa11, sTargetJa12, sTargetJa13, sTargetJa14, sTargetJa15, sTargetJa16, sTargetJa17,
    sTargetJa18, sTargetJa19, sTargetJa20, sTargetJa21, sTargetEn00, sTargetEn01, sTargetEn02, sTargetEn03, sTargetEn04,
    sTargetEn05, sTargetEn06, sTargetEn07, sTargetEn08, sTargetEn09, sTargetEn10, sTargetEn11, sTargetEn12, sTargetEn13,
    sTargetEn14, sTargetEn15, sTargetEn16, sTargetEn17, sTargetEn18, sTargetEn19, sTargetEn20, sTargetEn21, sTargetKo00,
    sTargetKo01, sTargetKo02, sTargetKo03, sTargetKo04, sTargetKo05, sTargetKo06, sTargetKo07, sTargetKo08, sTargetKo09,
    sTargetKo10, sTargetKo11, sTargetKo12, sTargetKo13, sTargetKo14, sTargetKo15, sTargetKo16, sTargetKo17, sTargetKo18,
    sTargetKo19, sTargetKo20, sTargetKo21, NULL};

static s32 GetRefineColor(s32 level) {
    return level == 0 ? 0 : 5;
}

class cMainHave : public cFieldMenuMode {
    enum Job {
        DUAL_WIELD = 12
    };
    typedef EquipmentPreview<cMainHave> Preview;

public:
    /* 0020 */ cMainHave *mSelf;
    /* 0024 */ bool mMultiplayer;
    /* 0025 */ bool mBackgroundLoaded;
    /* 0026 */ bool mChoosingTarget;
    /* 0027 */ bool mUseHere;
    /* 0028 */ bool mDiscard;
    /* 0029 */ bool mSwitchDiscard;
    /* 002A */ bool mDiscardConfirmed;
    /* 002B */ bool mDiscardNotice;
    /* 002C */ bool mSwitchSubMenu;
    /* 002D */ bool mHasCard;
    /* 002E */ bool mCarried;
    /* 002F */ bool mStorage;
    /* 0030 */ bool mMove;
    /* 0031 */ bool mConfirmMove;
    /* 0032 */ bool mChooseQuantity;
    /* 0033 */ bool mStartMove;
    /* 0034 */ bool mEndMove;
    /* 0038 */ cBuffer mScreenBuffer;
    /* 0044 */ cNsc mScreen;
    /* 0050 */ u8 mTargetState[3];
    /* 0054 */ s32 mTimer;
    /* 0058 */ s32 mItemId;
    /* 005C */ s32 mItemCount;
    /* 0060 */ ItemType mType;
    /* 0064 */ u16 mListPage;
    /* 0066 */ u16 mPageCount;
    /* 0068 */ u16 mRow;
    /* 006A */ u16 mRows;
    /* 006C */ u16 mCount;
    /* 006E */ u8 mPaletteFrame;
    /* 0070 */ u16 mFrameTimer;
    /* 0072 */ u16 mPreviousMember;
    /* 0074 */ u16 mMember;
    /* 0078 */ cMessage mItemMessage;
    /* 00A0 */ cBuffer mItemBuffer;
    /* 00AC */ cMessage mQuestMessage;
    /* 00D4 */ cBuffer mQuestBuffer;
    /* 00E0 */ cNtrPltRamBlk mTextPalette;
    /* 0100 */ cNtrBgChrVrmBlk mTextChars;
    /* 0124 */ u8 mText[32 * 24 * 32];
    /* 6124 */ cNtrObjChrVrmBlk mObjChars;
    /* 6148 */ cNtrPltRamBlk mObjPalette;
    /* 6168 */ MenuCells mCells;
    /* 6180 */ MenuAnimations mAnimations;
    /* 6198 */ cG2DCellAnim mNext;
    /* 6204 */ cG2DCellAnim mPrevious;
    /* 6270 */ cG2DCellAnim mCursor;
    /* 62DC */ cG2DCellAnim mTargetCursor;
    /* 6348 */ cG2DCellAnim mUp;
    /* 63B4 */ cG2DCellAnim mDown;
    /* 6420 */ cG2DCellAnim mContinue;
    /* 648C */ cNtrBgScrVrmBlk mBg1;
    /* 64B8 */ cNtrBgScrVrmBlk mBg2;
    /* 64E4 */ cNtrBgScrVrmBlk mBg3;
    /* 6510 */ cNtrBgChrVrmBlk mBgChars;
    /* 6534 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6558 */ cNtrPltRamBlk mBgPalette;
    /* 6578 */ MenuPalette mPalette;
    /* 6590 */ u16 *mPaletteAddress;
    /* 6594 */ u8 mCurrentPalette;
    /* 6596 */ MenuMotion mMotion;
    /* 6816 */ MenuFade mFade;
    /* 6860 */ s32 mHpRecovered;
    /* 6864 */ s32 mSpRecovered;
    /* 6868 */ s32 mEventItems[75];
    /* 6994 */ s8 mQuantity;
    /* 6996 */ u16 mRepeatTimer;
    /* 6998 */ bool mRepeating;
    /* 699C */ const char *mMoveName;
    /* 69A0 */ ItemType mMoveType;
    /* 69A4 */ s32 mMoveId;
    /* 69A8 */ s32 mMoveSlots;
    /* 69AC */ s32 mMoveCards;
    /* 69B0 */ s32 mMoveLimit;
    /* 69B4 */ s32 mMoveCount;
    /* 69B8 */ u8 mRefine;
    /* 69B9 */ bool mEnabled[3];
    /* 69BC */

    cMainHave();
    virtual ~cMainHave();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();

    virtual void ResetButtons();
    virtual u8 HandleTouch(MenuTouch *touch, u8 result);
    virtual bool HitButton(MenuTouch *touch, u8 index);
    virtual bool CancelButton(MenuTouch *touch, u8 index);

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);

    void DrawMoveText();
    void DrawQuantityText();
    void DrawText();
    void DrawNotice();
    void DrawConsumables();
    void DrawEquipment();
    void DrawSundries();
    void DrawEventItems();
    void DrawButtons();
    void DrawTargetText();
    void DrawTargetButtons();
    void DrawDiscardText();
    void DrawDiscardButtons();
    void ClearText();
    void LoadScreen();
    u8 TouchTarget(MenuTouch *touch, u8 result);
    u8 TouchMove(MenuTouch *touch, u8 result);
    u8 TouchQuantity(MenuTouch *touch, u8 result);
    u8 TouchDiscard(MenuTouch *touch, u8 result);
    void SetPaletteFrame(u8 frame);
    void InitList(bool reset, bool moved);
    void InitConsumables(bool reset, bool moved);
    void InitEquipment(bool reset, bool moved);
    void InitSundries(bool reset, bool moved);
    void InitEventItems();
    void ResetPage(bool reset);
    void ResetStoragePage(bool reset);
    void UpdateSelection(bool selected, bool moved);
    bool ChooseItem(bool check);
    void UseItem();
    void CloseTarget();
    bool MoveItem(bool check);
    bool DiscardItem(bool check);
    void RemoveItem();
    void ToggleDiscard();
    void SelectCharacter(s32 member);
    void CheckCards();
    void Back();
    void BackToStorage();
    bool IsEffectActive();
    void CheckTargets(ItemType type, u32 id);
    void UpdateCharacters();
    void GetButton(u8 index, s32 *offset, u8 *sequence);
    bool TouchButton(u8 index, MenuTouch *touch, u8 *result);
    u8 ChangeQuantity(MenuTouch *touch, u8 result);
    void GetItem(u8 index, ItemType *type, s32 *id);
    void ChooseCharacter();
    void Equip();
    void CompareEquipment();
    void PreviewEquipment();
    void ChangeTab();
    void UpdateButtons();

    bool IsShowingDetails(MenuManager *menu) {
        return menu->GetButtonState(15) || mSwitchSubMenu || MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6;
    }

    void LoadSubMenu() {
        s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
        MenuManager *menu = MenuManager::GetInstance();
        menu->LoadMenu(true, next);
        MenuManager::GetInstance()->GetSubMenu()->mState = 0;
        MenuManager::GetInstance()->GetSubMenu()->Init();
        MenuManager::GetInstance()->GetSubMenu()->mState = 5;
    }

    const char *GetMessage(s32 index) {
        return (sMessages + index)[sMessageCount * gGameData->mLanguage];
    }

    void SetDetailItem(MenuManager *menu) {
        s32 id = 0xff;
        ItemType type;
        s32 refine = 0;
        s32 index  = menu->mItemId;
        if (index != 0xff) {
            switch (menu->mDetailCategory) {
                case 0:
                    type = ITEM_CONSUMPTION;
                    id   = Inventory::GetInstance()->GetItemId(type, index, mCarried);
                    break;
                case 1:
                default:
                    Inventory::GetInstance()->GetEquipment(mCarried, index, &type, &id);
                    refine = Inventory::GetInstance()->GetRefine(mCarried, index);
                    break;
                case 2:
                    type = ITEM_SUNDRIES;
                    id   = Inventory::GetInstance()->GetItemId(type, index, mCarried);
                    break;
            }
            menu->SetDetailItem(type, id, refine);
        } else {
            menu->SetDetailItem(ITEM_CONSUMPTION, 0xff, 0);
        }
    }

    cFieldDetails *GetDetails() {
        return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
    }

    s32 GetLocalId() {
        s32 local = 0;
        if (Multiplayer::GetInstance()) {
            local = Multiplayer::GetInstance()->GetLocalId();
        }
        return local;
    }

    BOOL IsDead(cCharacter *character) {
        return character->mStats.mSettings.mBits.mDead ? TRUE : FALSE;
    }
};
CHECK_MENU_SIZE(cMainHave);

cMainHave::cMainHave() :
    mScreenBuffer(0),
    mScreen(NULL),
    mItemMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mItemBuffer(0),
    mQuestMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mQuestBuffer(0),
    mFade(0, 1) {
    MenuManager *menu = MenuManager::GetInstance();
    mSelf             = this;
    mMultiplayer      = false;
    mMenuId           = 13;
    mNextMenuId       = 13;
    mState            = 0;
    menu->mNotice     = 0;
    mTimer            = 0;
    mFrameTimer       = 0;
    mItemId           = 0;
    mItemCount        = 0;
    mType             = ITEM_CONSUMPTION;
    mPaletteFrame     = 0;
    mListPage         = 0;
    mPageCount        = 5;
    mRow              = 0xff;
    mRows             = 0;
    mCount            = 0;
    mHpRecovered      = 0;
    mSpRecovered      = 0;
    mBackgroundLoaded = false;
    mChoosingTarget   = false;
    mUseHere          = false;
    mDiscard          = false;
    mSwitchDiscard    = false;
    mDiscardConfirmed = false;
    mDiscardNotice    = false;
    mSwitchSubMenu    = false;
    mHasCard          = false;
    mMove             = false;
    mConfirmMove      = false;
    mChooseQuantity   = false;
    mStartMove        = false;
    mEndMove          = false;
    for (s32 i = 0; i < 3; i++) {
        mEnabled[i] = true;
    }

    bool fromStorage = MenuManager::GetInstance()->mPreviousMainMenuId == 24;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 2:
            mStorage              = true;
            mCarried              = true;
            menu->mDetailCategory = fromStorage ? 0 : 1;
            break;
        case 4: {
            mStorage  = true;
            mCarried  = false;
            s32 group = 0;
            if (!fromStorage) {
                group = 1;
            }
            menu->mDetailCategory = group;
            break;
        }
        default:
            mStorage              = false;
            mCarried              = true;
            menu->mDetailCategory = 0;
            break;
    }
    mPreviousMember        = MenuManager::GetInstance()->GetCharacterSlot();
    mMember                = mPreviousMember;
    menu->mUnk_EBA         = false;
    menu->mShowCharacters  = false;
    menu->mNoticeTime      = 0;
    menu->mEquipSlot       = 8;
    menu->mEquipped        = false;
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
}

cMainHave::~cMainHave() {
    this->Release();
}

void cMainHave::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(0);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
}

void cMainHave::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainHave::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8(G2_GetBG1CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG2CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG3CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG1ScrPtr(), 0x1800);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load(mStorage ? "sis1505_giic.NCLR" : "sis1505_icon.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(52, true);
    mTargetCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mTargetCursor.SetSequence(2, true);
    mUp.Init(mCells.mData, mAnimations.mData, NULL);
    mUp.SetSequence(95, true);
    mDown.Init(mCells.mData, mAnimations.mData, NULL);
    mDown.SetSequence(97, true);
    mContinue.Init(mCells.mData, mAnimations.mData, NULL);
    mContinue.SetSequence(52, true);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    char path[64];
    {
        buffer.Load(mStorage ? "sis1801_gime_bg_ncl.bin" : "sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1508_stat_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 8);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        switch (MenuManager::GetInstance()->GetMode()) {
            case 2:
            case 4:
                switch (MenuManager::GetInstance()->mDetailCategory) {
                    case 0:
                        strcpy(path, "sis1509_shit_bg1_nsc.bin");
                        break;
                    case 1:
                        strcpy(path, "sis1509_shso_bg1_nsc.bin");
                        break;
                    case 2:
                    default:
                        strcpy(path, "sis1509_shsy_bg1_nsc.bin");
                        break;
                }
                break;
            default:
                sprintf(path, "sis1509_shit_bg1_nsc.bin");
                break;
        }
        buffer.Load(path);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    mBackgroundLoaded = true;
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
    if (!mItemBuffer.mData) {
        mItemBuffer.LoadFile(gGameData->GetLocalizedPath("msg_consumption.msg", 0));
        mItemMessage.SetData(mItemBuffer.mData);
        mItemMessage.SetMessage(0);
        mItemMessage.mLineSpacing = 4;
    }
    if (!mQuestBuffer.mData) {
        mQuestBuffer.LoadFile(gGameData->GetLocalizedPath("msg_quest_name.msg", 0));
        mQuestMessage.SetData(mQuestBuffer.mData);
        mQuestMessage.SetMessage(0);
        mQuestMessage.mLineSpacing = 4;
    }
}

void cMainHave::Init() {
    JobOffsets offsets = sJobOffsets;
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    if (MenuManager::GetInstance()->mFromLobby) {
        mMultiplayer = true;
        MenuManager::GetInstance()->ResetTime();
    }
    for (s32 i = 0; i < 3; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            continue;
        }
        CharacterAppearance appearance = character->GetAppearance();
        cCharacter *preview            = gCharacterManager->CreateCharacter(i + 29, appearance, 0, true);
        if (preview) {
            cVecFx32 position;
            cVecFx32 offset;

            s32 x = i == 0 ? 0 : i == 1 ? 4 : 7;
            gFieldController->ScreenToWorld((u16) (66 + i * 62 + x), (u16) (150 - i), &position, 136);
            preview->SetPosition(position);
            s32 job = appearance.mJob;
            gFieldController->ScreenToWorld((u16) (66 + i * 62 - i * 2 + x + offsets.offsets[job][0]),
                                            (u16) (150 + offsets.offsets[job][1]), &offset, 136);
            offset.Subtract(position);
            if (i == 0) {
                offset.z += 86;
            } else if (i == 1) {
                offset.z += 45;
            }
            preview->mDrawOffset.x = offset.x;
            preview->mDrawOffset.y = offset.y;
            preview->mDrawOffset.z = offset.z;

            gCharacterManager->CopyConditions(i, i + 29);
            if (this->IsDead(character) == true) {
                if (EffectManager::GetInstance()->GetEffect(i + 61)) {
                    EffectManager::GetInstance()->RemoveEffect(i + 61);
                }
                EffectParams params;
                cVecFx32 pos(0, 0x30B, 0);
                params.Init();
                params.mId          = 256;
                params.mDepthOffset = 0x800;
                params.mFlags       = 0x1000;
                params.mScale       = 0x731;
                EffectManager::GetInstance()->AttachEffect(i + 61, &params, i + 29, pos, 0, 0, 0, 0);
            }
        }
    }
    mState                                    = 6;
    MenuManager::GetInstance()->mNewItem      = false;
    MenuManager::GetInstance()->mNewEquipment = false;
    this->CheckTargets(ITEM_TYPE_COUNT, 0xffff);
    if (mStorage) {
        if (MenuManager::GetInstance()->mPreviousMainMenuId == 24) {
            MenuManager::GetInstance()->mItemId = 0;
        }
        switch (MenuManager::GetInstance()->mDetailCategory) {
            case 0:
                this->InitConsumables(false, false);
                break;
            case 1:
                this->InitEquipment(false, false);
                break;
            case 2:
            default:
                this->InitSundries(false, false);
                break;
        }
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    } else {
        s32 previous = MenuManager::GetInstance()->mPreviousMainMenuId;
        if (previous != 21 && previous != 20) {
            MenuManager::GetInstance()->mItemId = 0;
            this->InitConsumables(true, false);
        } else {
            MenuManager::GetInstance()->mDetailCategory = 1;
            MenuManager::GetInstance()->mNoticeTime     = 1;
            u8 index                                    = MenuManager::GetInstance()->mItemId;
            this->InitEquipment(true, false);
            mListPage = index / 6;
            this->ResetPage(true);
            MenuManager::GetInstance()->mItemId = index;
            mRow                                = index % 6;
            this->CheckCards();
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            this->GetDetails()->Refresh();
            this->LoadScreen();
            mBackgroundLoaded = false;
        }
        this->CompareEquipment();
    }
    Inventory::GetInstance()->ListEventItems(mEventItems);
    EffectManager::GetInstance()->RemoveEffect(60);
    this->UpdateButtons();
}

s32 cMainHave::Update(fx32 step) {
    MenuManager *menu = MenuManager::GetInstance();
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 6:
            menu->SlideButtons(4);
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            menu->UpdateTime();
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            mCursor.Tick(FX32_ONE);
            mTargetCursor.Tick(FX32_ONE);
            mUp.Tick(FX32_ONE);
            mDown.Tick(FX32_ONE);
            mContinue.Tick(FX32_ONE);

            if (menu->HasMessage() && menu->TickMessage()) {
                menu->mNotice = 0;
            }
            if (mTimer > 0 && !this->IsEffectActive() && --mTimer <= 0) {
                this->CloseTarget();
            }
            mFade.Update();
            for (s32 i = 0; i < 3; i++) {
                cCharacter *character = gCharacterManager->GetCharacter(i + 29);
                if (character) {
                    u8 effectId = character->mEffectId;
                    if (effectId != 0xff) {
                        EffectManager::GetInstance()->GetEffect(effectId)->mAlpha = 31;
                    }
                    cEffect *effect = EffectManager::GetInstance()->GetEffect(i + 61);
                    if (effect) {
                        effect->mAlpha = 31;
                    }
                }
            }
            if (mRepeatTimer) {
                --mRepeatTimer;
            }
            menu->SlideButtons(4);
            break;
        case 10: {
            menu->ClearNotice();
            bool reload = false;
            if (mSwitchSubMenu) {
                this->LoadSubMenu();
                FadeManager::GetInstance()->FadeIn(false, true, 2);
                mSwitchSubMenu = false;
                this->CompareEquipment();
            } else if (mSwitchDiscard) {
                mDiscard ^= true;
                FadeManager::GetInstance()->FadeIn(true, mDiscardConfirmed, 2);
                mSwitchDiscard = false;
                if (mDiscardConfirmed) {
                    this->RemoveItem();
                    this->GetDetails()->Refresh();
                    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                    this->CompareEquipment();
                    this->UpdateButtons();
                }
                mDiscardConfirmed = false;
                mDiscardNotice    = false;
            } else if (mConfirmMove) {
                reload          = true;
                mConfirmMove    = false;
                mChooseQuantity = false;
                mMove           = true;
            } else if (mStartMove) {
                menu->SetDetailItem(mMoveType, mMoveId, mRefine);
                reload          = true;
                mStartMove      = false;
                mChooseQuantity = true;
            } else if (mEndMove) {
                if (mMove) {
                    s32 index      = menu->mItemId;
                    Inventory *bag = Inventory::GetInstance();
                    bag->MoveItem(mCarried, mMoveType, index, mQuantity);
                    switch (menu->mDetailCategory) {
                        case 0:
                            this->InitConsumables(false, false);
                            break;
                        case 1:
                            this->InitEquipment(false, false);
                            break;
                        case 2:
                        default:
                            this->InitSundries(false, false);
                            break;
                    }
                    this->UpdateButtons();
                    menu->SetDetailItem(mMoveType, mMoveId, mRefine);
                }
                reload          = true;
                mEndMove        = false;
                mChooseQuantity = false;
                mMove           = false;
                this->SetDetailItem(menu);
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                this->GetDetails()->Refresh();
            } else {
                mChoosingTarget ^= true;
                if (mChoosingTarget && !mUseHere) {
                    menu->mShowCharacters = true;
                    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                                       GX_PLANEMASK_OBJ);
                } else {
                    menu->mShowCharacters = false;
                    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
                    if (menu->mDetailCategory == 1) {
                        menu->mEquipped  = false;
                        menu->mEquipSlot = 8;
                        menu->CalculateStats(true);
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        this->InitEquipment(true, false);
                        this->CheckCards();
                        this->CompareEquipment();
                        this->UpdateButtons();
                    } else if (menu->mDetailCategory == 0 && !mUseHere) {
                        this->InitConsumables(true, false);
                    }
                }
                if (!mUseHere) {
                    this->LoadSubMenu();
                }
                FadeManager::GetInstance()->FadeIn(true, !mUseHere, 2);
                if (!mChoosingTarget) {
                    mUseHere = false;
                }
            }
            menu->mTransition = mState = reload ? 6 : 5;
            this->LoadScreen();
            break;
        }
    }
    return 13;
}

s32 cMainHave::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 10:
        case 6:
            this->ClearText();
            if (mChoosingTarget) {
                this->DrawTargetText();
                this->DrawTargetButtons();
            } else if (mDiscard) {
                this->DrawDiscardText();
                this->DrawDiscardButtons();
            } else if (mChooseQuantity) {
                this->DrawQuantityText();
            } else if (mMove) {
                this->DrawMoveText();
            } else {
                this->DrawText();
                this->DrawButtons();
            }
            break;
    }
    return 0;
}

void cMainHave::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainHave::DrawMoveText() {
    MenuManager *menu = MenuManager::GetInstance();
    char text[32];
    menu->SetMenuMessage(mCarried ? 412 : 413);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);
    menu->SetMenuMessage(mCarried ? 419 : 418);
    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 2, 0, 0);

    bool carried   = !mCarried;
    Inventory *bag = Inventory::GetInstance();
    s32 freeSlots  = carried ? 100 - bag->ItemCount() : 200 - bag->StorageCount();
    sprintf(text, "%3d", freeSlots);
    this->DrawString(mText, 32, freeSlots <= 0 ? 12 : 0, text, 210, 3, 0, 0);
    // Original bug: the bag only holds 100 items.
    sprintf(text, "/%3d", 200);
    this->DrawString(mText, 32, 0, text, 229, 3, 0, 0);

    mQuestMessage.Format(mMoveName);
    this->DrawMessage(mText, 32, 1, &mQuestMessage, false, 29, 42, 0, 0);

    s32 message = 459;
    switch (menu->mDetailCategory) {
        case 0:
            if (mCarried) {
                message += 2;
            } else {
                message += 3;
            }
            break;
        case 1:
            if (!mCarried) {
                message++;
            }
            break;
        case 2:
            if (mCarried) {
                message += 4;
            } else {
                message += 5;
            }
            break;
    }
    menu->SetMenuMessage(message);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 29, 80, 0, 0);

    if (mMoveSlots > 0) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 216, 40, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1,
                                     (*(gCardSlotSequences + mMoveSlots - 1))[mMoveCards], 0);
    }
    menu->GetMainOam()->DrawAnimation(&mContinue, 228, 160, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1);
}

void cMainHave::DrawQuantityText() {
    MenuManager *menu = MenuManager::GetInstance();
    char text[32];
    menu->SetMenuMessage(mCarried ? 412 : 413);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);
    menu->SetMenuMessage(mCarried ? 419 : 418);
    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 2, 0, 0);

    bool carried   = !mCarried;
    Inventory *bag = Inventory::GetInstance();
    s32 freeSlots  = carried ? 100 - bag->ItemCount() : 200 - bag->StorageCount();
    sprintf(text, "%3d", freeSlots);
    this->DrawString(mText, 32, freeSlots <= 0 ? 12 : 0, text, 210, 3, 0, 0);
    // Original bug: the bag only holds 100 items.
    sprintf(text, "/%3d", 200);
    this->DrawString(mText, 32, 0, text, 229, 3, 0, 0);

    mQuestMessage.Format(mMoveName);
    this->DrawMessage(mText, 32, 1, &mQuestMessage, false, 29, 42, 0, 0);

    s32 limit = Inventory::GetInstance()->GetMaxQuantity(mMoveType, mMoveId, mCarried);
    sprintf(text, "%2d", mMoveCount);
    s32 color = menu->GetQuantityColor(mMoveCount, limit);
    if (color == 0) {
        color = 1;
    }
    this->DrawString(mText, 32, color, text, 215, 43, 0, 0);
    s32 prompt = mCarried ? 467 : 468;
    MenuManager::GetInstance()->SetMenuMessage(prompt);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 75, 0, 0);

    sprintf(text, "%02d", mQuantity);
    this->DrawString(mText, 32, 0, text, 197, 91, 0, 16);
    s32 spacing = 24;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
    }

    s32 y;

    MenuManager::GetInstance()->SetMenuMessage(136);
    y = MenuManager::GetInstance()->GetButtonState(18) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 54, y, 0, spacing);

    MenuManager::GetInstance()->SetMenuMessage(137);
    y = MenuManager::GetInstance()->GetButtonState(19) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110, y, 0, 0);

    s32 offset = 0;
    if (gGameData->mLanguage == 1) {
        offset = 12;
    }

    MenuManager::GetInstance()->SetMenuMessage(138);
    y = MenuManager::GetInstance()->GetButtonState(20) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 166 + offset, y, 0, spacing);
    if (menu->GetButtonState(21)) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 191, 72, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2, 96,
                                     0);
    } else {
        menu->GetMainOam()->DrawAnimation(&mUp, 191, 72, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
    }
    if (menu->GetButtonState(22)) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 191, 104, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2, 98,
                                     0);
    } else {
        menu->GetMainOam()->DrawAnimation(&mDown, 191, 104, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
    }

    {
        u8 sequence = DIALOG_BUTTON;
        s32 offset  = 0;
        if (menu->GetButtonState(18)) {
            sequence = DIALOG_BUTTON_DOWN;
            offset   = 1;
        }
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 48, 144 + offset, mObjChars.mTileOffset, mObjPalette.mFirstPalette,
                                     2, sequence, 0);
    }

    {
        u8 sequence;
        s32 offset;
        if (menu->GetButtonState(19)) {
            sequence = DIALOG_BUTTON_DOWN;
            offset   = 1;
        } else {
            sequence = DIALOG_BUTTON;
            offset   = 0;
        }
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, 144 + offset, mObjChars.mTileOffset,
                                     mObjPalette.mFirstPalette, 2, sequence, 0);
    }

    {
        u8 sequence;
        s32 offset;
        if (menu->GetButtonState(20)) {
            sequence = DIALOG_BUTTON_DOWN;
            offset   = 1;
        } else {
            sequence = DIALOG_BUTTON;
            offset   = 0;
        }
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 160, 144 + offset, mObjChars.mTileOffset,
                                     mObjPalette.mFirstPalette, 2, sequence, 0);
    }
}

void cMainHave::DrawText() {
    char text[16];
    MenuManager *menu = MenuManager::GetInstance();
    switch (MenuManager::GetInstance()->GetMode()) {
        case 2:
            menu->SetMenuMessage(412);
            break;
        case 4:
            menu->SetMenuMessage(413);
            break;
        default:
            menu->SetMenuMessage(71);
            break;
    }
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);

    this->DrawNotice();
    switch (menu->mDetailCategory) {
        case 0:
            this->DrawConsumables();
            break;
        case 1:
            this->DrawEquipment();
            break;
        case 2:
            this->DrawSundries();
            break;
        case 3:
            this->DrawEventItems();
            break;
    }
    switch (MenuManager::GetInstance()->GetMode()) {
        case 2: {
            menu->SetMenuMessage(419);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 2, 0, 0);

            s32 freeSlots = 200 - Inventory::GetInstance()->StorageCount();
            sprintf(text, "%3d", freeSlots);
            this->DrawString(mText, 32, freeSlots == 0 ? 12 : 0, text, 210, 3, 0, 0);
            // Original bug: the bag only holds 100 items.
            sprintf(text, "/%3d", 200);
            this->DrawString(mText, 32, 0, text, 229, 3, 0, 0);
            menu->SetMenuMessage(127);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 34, 28, 0, 0);
            menu->SetMenuMessage(128);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 74, 28, 0, 0);
            menu->SetMenuMessage(129);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 114, 28, 0, 0);
            if (!menu->mButtons[23].mOffset) {
                menu->SetMenuMessage(421);
                s32 y      = mEnabled[0] ? menu->GetButtonState(23) : 0;
                s32 offset = 0;
                if (gGameData->mLanguage == 1) {
                    offset = 4;
                }
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 58 + offset, 156 + y, 0, 0);
            }
            if (mHasCard && !menu->mButtons[24].mOffset) {
                menu->SetMenuMessage(423);
                s32 y = mEnabled[1] ? menu->GetButtonState(24) : 0;
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 150, 156 + y, 0, 0);
            }
            break;
        }
        case 4: {
            menu->SetMenuMessage(418);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 2, 0, 0);

            s32 freeSlots = 100 - Inventory::GetInstance()->ItemCount();
            sprintf(text, "%3d", freeSlots);
            this->DrawString(mText, 32, freeSlots == 0 ? 12 : 0, text, 210, 3, 0, 0);
            sprintf(text, "/%3d", 100);
            this->DrawString(mText, 32, 0, text, 229, 3, 0, 0);
            menu->SetMenuMessage(127);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 34, 28, 0, 0);
            menu->SetMenuMessage(128);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 74, 28, 0, 0);
            menu->SetMenuMessage(129);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 114, 28, 0, 0);
            if (!menu->mButtons[23].mOffset) {
                menu->SetMenuMessage(422);
                s32 y      = mEnabled[0] ? menu->GetButtonState(23) : 0;
                s32 offset = 0;
                if (gGameData->mLanguage == 1) {
                    offset = 4;
                }
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 52 + offset, 156 + y, 0, 0);
            }
            if (mHasCard && !menu->mButtons[24].mOffset) {
                menu->SetMenuMessage(423);
                s32 y = mEnabled[1] ? menu->GetButtonState(24) : 0;
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 150, 156 + y, 0, 0);
            }
            break;
        }
        default:
            menu->SetMenuMessage(195);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 2, 0, 0);

            s32 freeSlots = 100 - Inventory::GetInstance()->ItemCount();
            sprintf(text, "%3d/100", freeSlots);
            this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
            menu->SetMenuMessage(127);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 34, 28, 0, 0);
            menu->SetMenuMessage(128);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 74, 28, 0, 0);
            menu->SetMenuMessage(129);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 114, 28, 0, 0);
            menu->SetMenuMessage(130);
            this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 154, 28, 0, 0);

            switch (menu->mDetailCategory) {
                case 0: {
                    menu->SetMenuMessage(140);
                    s32 y = mEnabled[0] ? menu->GetButtonState(5) : 0;
                    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 65, 156 + y, 0, 0);
                }
                    {
                        menu->SetMenuMessage(143);
                        s32 y = mEnabled[1] ? menu->GetButtonState(6) : 0;
                        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 156 + y, 0, 0);
                    }
                    break;
                case 1: {
                    menu->SetMenuMessage(119);
                    s32 y      = mEnabled[0] ? menu->GetButtonState(7) : 0;
                    s32 offset = 0;
                    if (gGameData->mLanguage == 1) {
                        offset = -3;
                    }
                    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 38 + offset, 156 + y, 0, 0);
                }
                    {
                        menu->SetMenuMessage(144);
                        s32 y      = mEnabled[1] ? menu->GetButtonState(8) : 0;
                        s32 offset = 0;
                        if (gGameData->mLanguage == 1) {
                            offset = 12;
                        }
                        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 98 + offset, 156 + y, 0, 0);
                    }
                    {
                        menu->SetMenuMessage(143);
                        s32 y = mEnabled[2] ? menu->GetButtonState(9) : 0;
                        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 190, 156 + y, 0, 0);
                    }
                    break;
                case 2: {
                    menu->SetMenuMessage(143);
                    s32 y = mEnabled[0] ? menu->GetButtonState(10) : 0;
                    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 110, 156 + y, 0, 0);
                } break;
                case 3:
                    break;
            }
            break;
    }
}

void cMainHave::DrawNotice() {
    s32 color   = 0;
    s32 message = 231;
    s32 group   = MenuManager::GetInstance()->mDetailCategory;
    switch (MenuManager::GetInstance()->mNotice) {
        case 58:
            color   = 12;
            message = 466;
            break;
        case 59:
            color   = 12;
            message = 465;
            break;
        case 57:
            color   = 12;
            message = 243;
            break;
        case 1:
            color   = 12;
            message = 238;
            break;
        case 2:
            color   = 12;
            message = 239;
            break;
        case 3:
            color   = 12;
            message = 240;
            break;
        case 4:
            color   = 12;
            message = 241;
            break;
        case 7:
            color   = 12;
            message = 244;
            break;
        case 8:
            color   = 12;
            message = 245;
            break;
        case 9:
            color   = 12;
            message = 246;
            break;
        case 10:
            color   = 12;
            message = 236;
            break;
        case 11:
            color   = 12;
            message = 237;
            break;

        default:
            switch (MenuManager::GetInstance()->GetMode()) {
                case 2:
                    switch (group) {
                        case 0:
                            message = 444;
                            break;
                        case 1:
                        default:
                            message = 442;
                            break;
                        case 2:
                            message = 446;
                            break;
                    }
                    break;
                case 4:
                    switch (group) {
                        case 0:
                            message = 445;
                            break;
                        case 1:
                        default:
                            message = 443;
                            break;
                        case 2:
                            message = 447;
                            break;
                    }
                    break;
                default:
                    if (group == 1) {
                        message = 232;
                    } else if (group == 2) {
                        message = 233;
                    } else if (group == 3) {
                        message = 234;
                    }
                    break;
            }
            break;
    }
    MenuManager::GetInstance()->SetMenuMessage(message);
    this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainHave::DrawConsumables() {
    char text[64];
    sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);
    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; i++) {
        if (i >= mCount) {
            break;
        }

        s32 id = Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, i, mCarried);
        mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_CONSUMPTION, id)->GetName());
        this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
        s32 count = Inventory::GetInstance()->GetItemCount(ITEM_CONSUMPTION, i, mCarried);
        id        = Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, i, mCarried);
        s32 limit = Inventory::GetInstance()->GetMaxQuantity(ITEM_CONSUMPTION, id, mCarried);
        sprintf(text, "%2d", count);
        this->DrawString(mText, 32, MenuManager::GetInstance()->GetQuantityColor(count, limit), text, 215, 51 + i % 6 * 16, 0,
                         0);
    }
}

void cMainHave::DrawEquipment() {
    char text[64];
    sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);
    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; i++) {
        if (i >= mCount) {
            break;
        }

        ItemType type        = ITEM_CONSUMPTION;
        s32 id               = 0;
        Inventory *inventory = Inventory::GetInstance();
        inventory->GetEquipment(mCarried, i, &type, &id);
        inventory         = Inventory::GetInstance();
        MenuManager *menu = MenuManager::GetInstance();
        menu->mMenuMessage.Format(inventory->GetItemName(type, id));
        inventory  = Inventory::GetInstance();
        s32 refine = inventory->GetRefine(mCarried, i);
        s32 color  = GetRefineColor(refine);
        menu       = MenuManager::GetInstance();
        this->DrawMessage(mText, 32, color, &menu->mMenuMessage, false, 29, 51 + i % 6 * 16, 0, 0);
        inventory = Inventory::GetInstance();
        u32 slots = inventory->GetCardSlotCount(type, id);
        if (slots) {
            s32 count    = Inventory::GetInstance()->CountEquipmentCards(mCarried, i);
            u16 sequence = gCardSlotSequences[slots - 1][count];
            DrawMainCell(&mCells, &mAnimations, 216, 48 + i % 6 * 16, mObjChars, mObjPalette, 1, sequence, 0);
        }
    }
}

void cMainHave::DrawSundries() {
    char text[64];
    sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);
    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; i++) {
        if (i >= mCount) {
            break;
        }

        s32 id = Inventory::GetInstance()->GetItemId(ITEM_SUNDRIES, i, mCarried);
        mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_SUNDRIES, id)->GetName());
        this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
        s32 count = Inventory::GetInstance()->GetItemCount(ITEM_SUNDRIES, i, mCarried);
        id        = Inventory::GetInstance()->GetItemId(ITEM_SUNDRIES, i, mCarried);
        s32 limit = Inventory::GetInstance()->GetMaxQuantity(ITEM_SUNDRIES, id, mCarried);
        sprintf(text, "%2d", count);
        this->DrawString(mText, 32, MenuManager::GetInstance()->GetQuantityColor(count, limit), text, 215, 51 + i % 6 * 16, 0,
                         0);
    }
}

void cMainHave::DrawEventItems() {
    char text[64];
    sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);
    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; i++) {
        if (i >= mCount) {
            break;
        }

        s32 id = mEventItems[i];
        mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_EVENT, id)->GetName());
        this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
    }
}

void cMainHave::DrawButtons() {
    u8 sequence;
    s32 offset;
    if (mStorage) {
        s32 group = MenuManager::GetInstance()->mDetailCategory;
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][0] * 40, 24, mObjChars, mObjPalette, 2, 74, 0);
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][1] * 40, 24, mObjChars, mObjPalette, 2, 73, 0);
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][2] * 40, 24, mObjChars, mObjPalette, 2, 73, 0);
        {
            if (mEnabled[0]) {
                this->GetButton(23, &offset, &sequence);
            } else {
                sequence = 145;
                offset   = 0;
            }
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s32 slide  = MenuManager::GetInstance()->mButtons[23].mOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 44, 152 + offset + slide, tile, palette,
                                                               3, sequence, 0);
        }

        if (mHasCard || !MenuManager::GetInstance()->IsButtonReady(24)) {
            {
                if (mEnabled[1]) {
                    this->GetButton(24, &offset, &sequence);
                } else {
                    sequence = 145;
                    offset   = 0;
                }
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                s32 slide  = MenuManager::GetInstance()->mButtons[24].mOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 148, 152 + offset + slide, tile,
                                                                   palette, 3, sequence, 0);
            }
        }
    } else {
        s32 group = MenuManager::GetInstance()->mDetailCategory;
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][0] * 40, 24, mObjChars, mObjPalette, 2, 74, 0);
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][1] * 40, 24, mObjChars, mObjPalette, 2, 73, 0);
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][2] * 40, 24, mObjChars, mObjPalette, 2, 73, 0);
        DrawMainCell(&mCells, &mAnimations, 28 + sTabOrder[group][3] * 40, 24, mObjChars, mObjPalette, 2, 73, 0);

        switch (MenuManager::GetInstance()->mDetailCategory) {
            case 0: {
                {
                    if (mEnabled[0]) {
                        this->GetButton(5, &offset, &sequence);
                    } else {
                        sequence = 145;
                        offset   = 0;
                    }
                    u8 palette = mObjPalette.mFirstPalette;
                    u16 tile   = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 44, 152 + offset, tile, palette,
                                                                       3, sequence, 0);
                }
                {
                    if (mEnabled[1]) {
                        this->GetButton(6, &offset, &sequence);
                    } else {
                        sequence = 145;
                        offset   = 0;
                    }
                    u8 palette = mObjPalette.mFirstPalette;
                    u16 tile   = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 148, 152 + offset, tile, palette,
                                                                       3, sequence, 0);
                }
            } break;
            case 1: {
                {
                    if (mEnabled[0]) {
                        this->GetButton(7, &offset, &sequence);
                    } else {
                        sequence = 145;
                        offset   = 0;
                    }
                    u8 palette = mObjPalette.mFirstPalette;
                    u16 tile   = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 18, 152 + offset, tile, palette,
                                                                       3, sequence, 0);
                }
                {
                    if (mEnabled[1]) {
                        this->GetButton(8, &offset, &sequence);
                    } else {
                        sequence = 145;
                        offset   = 0;
                    }
                    u8 palette = mObjPalette.mFirstPalette;
                    u16 tile   = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, 152 + offset, tile, palette,
                                                                       3, sequence, 0);
                }
                {
                    if (mEnabled[2]) {
                        this->GetButton(9, &offset, &sequence);
                    } else {
                        sequence = 145;
                        offset   = 0;
                    }
                    u8 palette = mObjPalette.mFirstPalette;
                    u16 tile   = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 176, 152 + offset, tile, palette,
                                                                       3, sequence, 0);
                }
            } break;
            case 2: {
                {
                    if (mEnabled[0]) {
                        this->GetButton(10, &offset, &sequence);
                    } else {
                        sequence = 145;
                        offset   = 0;
                    }
                    u8 palette = mObjPalette.mFirstPalette;
                    u16 tile   = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, 152 + offset, tile, palette,
                                                                       3, sequence, 0);
                }
            } break;
            case 3:
                break;
        }
    }
    if (mPageCount > 1) {
        if (MenuManager::GetInstance()->GetButtonState(11)) {
            DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
        } else {
            DrawMainAnimation(mNext, 228, 24, mObjChars, mObjPalette, 2);
        }

        if (MenuManager::GetInstance()->GetButtonState(12)) {
            DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
        } else {
            DrawMainAnimation(mPrevious, 4, 24, mObjChars, mObjPalette, 2);
        }
    }
    DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);

    sequence   = MenuManager::GetInstance()->GetButtonState(0);
    u8 palette = mObjPalette.mFirstPalette;
    u16 tile   = mObjChars.mTileOffset;
    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 176, tile, palette, 2, sequence, 0);
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }

    this->SetPaletteFrame(mPaletteFrame);
    u8 y = 48 + mRow * 16;
    DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 4, 0);
}

void cMainHave::DrawTargetText() {
    char text[64];
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetMenuMessage(71);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 10, 2, 0, 0);

    s32 group = menu->mDetailCategory;
    if (group == 0) {
        if (mUseHere) {
            s32 limit = Inventory::GetInstance()->GetMaxQuantity(ITEM_CONSUMPTION, mItemId, mCarried);
            sprintf(text, "%2d", mItemCount);
            s32 color = menu->GetQuantityColor(mItemCount, limit);
            if (!color) {
                color = 1;
            }

            this->DrawString(mText, 32, color, text, 215, 43, 0, 0);

            mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(mType, mItemId)->GetName());
            this->DrawMessage(mText, 32, 1, &mItemMessage, false, 29, 42, 0, 0);

            if (mItemId == 16 && !gGameData->CanUseButterfly()) {
                menu->SetMenuMessage(28);
                color = 12;
            } else if (mItemId == 21 && !gGameData->CanUseFly()) {
                menu->SetMenuMessage(30);
                color = 12;
            } else {
                s32 spacing = 24;
                s32 offset  = 0;
                if (gGameData->mLanguage == 1) {
                    spacing = 0;
                    offset  = 8;
                }
                s32 y;

                menu->SetMenuMessage(134);
                y = menu->GetButtonState(16) ? 151 : 150;
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 70 + offset, y, 0, spacing);

                offset = 0;
                if (gGameData->mLanguage == 1) {
                    offset = 12;
                }

                menu->SetMenuMessage(135);
                y = menu->GetButtonState(17) ? 151 : 150;
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 150 + offset, y, 0, 0);

                if (mItemId == 21) {
                    menu->SetMenuMessage(29);
                    color = 1;
                } else {
                    menu->SetMenuMessage(27);
                    color = 1;
                }
            }
            this->DrawMessage(mText, 32, color, &menu->mMenuMessage, false, 26, 66, 0, 0);

            return;
        }

        s32 limit = Inventory::GetInstance()->GetMaxQuantity(ITEM_CONSUMPTION, mItemId, mCarried);
        sprintf(text, "%2d", mItemCount);
        s32 color = menu->GetQuantityColor(mItemCount, limit);

        this->DrawString(mText, 32, color, text, 215, 28, 0, 0);
    }

    mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(mType, mItemId)->GetName());
    this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 27, 0, 0);

    cCharacter *character = gCharacterManager->GetCharacter(mMember);
    s32 color             = 1;
    switch (menu->mNotice) {
        case 0:
            if (group == 0) {
                mItemMessage.Format(this->GetMessage(0));
            } else {
                mItemMessage.Format(this->GetMessage(17));
            }
            break;
        case 25:
            mItemMessage.Format(this->GetMessage(1), character->mName, mHpRecovered);
            break;
        case 26:
            mItemMessage.Format(this->GetMessage(2), character->mName, mSpRecovered);
            break;
        case 27:
            mItemMessage.Format(this->GetMessage(3), character->mName);
            break;
        case 28:
            mItemMessage.Format(this->GetMessage(4), character->mName);
            break;
        case 12:
            mItemMessage.Format(this->GetMessage(6), character->mName);
            color = 12;
            break;
        case 29:
            mItemMessage.Format(this->GetMessage(7), character->mName);
            break;
        case 30:
            mItemMessage.Format(this->GetMessage(8), character->mName);
            break;
        case 31:
            mItemMessage.Format(this->GetMessage(9), character->mName);
            break;
        case 32:
            mItemMessage.Format(this->GetMessage(10), character->mName);
            break;
        case 33:
            mItemMessage.Format(this->GetMessage(11), character->mName);
            break;
        case 34:
            mItemMessage.Format(this->GetMessage(12), character->mName);
            break;
        case 35:
            mItemMessage.Format(this->GetMessage(5), character->mName);
            break;
        case 36:
            mItemMessage.Format(this->GetMessage(13), character->mName);
            break;
        case 37:
            mItemMessage.Format(this->GetMessage(14), character->mName);
            break;
        case 38:
            mItemMessage.Format(this->GetMessage(15), character->mName);
            break;
        case 39:
            mItemMessage.Format(this->GetMessage(16), character->mName);
            break;
        case 40:
            mItemMessage.Format(this->GetMessage(18), character->mName);
            break;
        case 14:
            mItemMessage.Format(this->GetMessage(19), character->mName);
            color = 12;
            break;
        case 15:
            mItemMessage.Format(this->GetMessage(20));
            color = 12;
            break;
        case 16:
            mItemMessage.Format(this->GetMessage(21));
            color = 12;
            break;
    }
    this->DrawMessage(mText, 32, color, &mItemMessage, false, 26, 43, 0, 0);
    if (group == 0) {
        menu->SetMenuMessage(136);
    } else {
        menu->SetMenuMessage(119);
    }

    s32 spacing = 24;
    s32 offset  = 0;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
        if (group != 0) {
            offset = 3;
        }
    }

    s32 y = menu->GetButtonState(13) ? 171 : 170;
    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 58 + offset, y, 0, spacing);

    menu->SetMenuMessage(137);
    y = menu->GetButtonState(14) ? 171 : 170;
    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, y, 0, 0);

    // The label stays in place even when the details button is down.
    this->IsShowingDetails(menu);
    menu->SetMenuMessage(156);
    this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 231, 2, 0, 0);
}

void cMainHave::DrawTargetButtons() {
    MenuManager *menu = MenuManager::GetInstance();
    if (mUseHere) {
        bool enabled = true;
        s32 index    = MenuManager::GetInstance()->mItemId;
        if (Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, index, mCarried) == 16) {
            if (!gGameData->CanUseButterfly()) {
                enabled = false;
            }
        } else if (!gGameData->CanUseFly()) {
            enabled = false;
        }
        if (!enabled) {
            menu->GetMainOam()->DrawAnimation(&mCursor, 228, 160, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);

            return;
        }
        {
            u8 sequence = menu->GetButtonState(16) ? 18 : 17;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = menu->GetButtonState(16) ? 145 : 144;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u16 tile;
            u8 sequence = menu->GetButtonState(17) ? 18 : 17;
            palette     = mObjPalette.mFirstPalette;
            tile        = mObjChars.mTileOffset;
            s32 y       = menu->GetButtonState(17) ? 145 : 144;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
        }

        return;
    }

    s32 offset;
    u8 sequence;

    if (this->IsEffectActive()) {
        sequence = 145;
        offset   = 0;
    } else if (menu->GetButtonState(13)) {
        sequence = 92;
        offset   = 1;
    } else {
        sequence = 91;
        offset   = 0;
    }
    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 44, 166 + offset, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                 sequence, 0);

    if (this->IsEffectActive()) {
        sequence = 145;
        offset   = 0;
    } else if (menu->GetButtonState(14)) {
        sequence = 92;
        offset   = 1;
    } else {
        sequence = 91;
        offset   = 0;
    }
    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 148, 166 + offset, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                 sequence, 0);

    bool details = false;
    if (menu->GetButtonState(15) || mSwitchSubMenu || MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        details = true;
    }
    sequence = details ? DETAILS_BUTTON_DOWN : DETAILS_BUTTON;
    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 0, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2, sequence,
                                 0);

    s16 x;
    switch (menu->GetCharacterSlot()) {
        case 0:
            x = 40;
            break;
        case 1:
            x = 108;
            break;
        case 2:
            x = 176;
            break;
    }
    PaletteTiming timing = sTargetTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }

    this->SetPaletteFrame(mPaletteFrame);
    menu->GetMainOam()->DrawAnimation(&mTargetCursor, x, 79, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1);
}

void cMainHave::DrawDiscardText() {
    char text[64];
    MenuManager::GetInstance()->SetMenuMessage(71);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);

    if (MenuManager::GetInstance()->mDetailCategory == 1) {
        Inventory *bag = Inventory::GetInstance();
        MenuManager::GetInstance()->mMenuMessage.Format(bag->GetItemName(mType, mItemId));
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 29, 42, 0, 0);

        if (mDiscardNotice) {
            MenuManager::GetInstance()->SetMenuMessage(24);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 75, 0, 0);

            return;
        }
        MenuManager::GetInstance()->SetMenuMessage(22);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 75, 0, 0);

        if (mHasCard) {
            MenuManager::GetInstance()->SetMenuMessage(23);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 26, 91, 0, 0);
        }

        s32 spacing = 24;
        s32 offset  = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            offset  = 8;
        }
        s32 y;

        MenuManager::GetInstance()->SetMenuMessage(134);
        y = MenuManager::GetInstance()->GetButtonState(16) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + offset, y, 0, spacing);

        offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 12;
        }

        MenuManager::GetInstance()->SetMenuMessage(135);
        y = MenuManager::GetInstance()->GetButtonState(17) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + offset, y, 0, 0);
    } else {
        mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(mType, mItemId)->GetName());
        this->DrawMessage(mText, 32, 1, &mItemMessage, false, 29, 42, 0, 0);

        if (mDiscardNotice) {
            s32 limit = Inventory::GetInstance()->GetMaxQuantity(mType, mItemId, mCarried);
            sprintf(text, "%2d", mQuantity);
            s32 color = MenuManager::GetInstance()->GetQuantityColor(mQuantity, limit);

            if (color == 0) {
                color = 1;
            }
            this->DrawString(mText, 32, color, text, 215, 43, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(25);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 75, 0, 0);

            return;
        }

        s32 limit = Inventory::GetInstance()->GetMaxQuantity(mType, mItemId, mCarried);
        sprintf(text, "%2d", mItemCount);
        s32 color = MenuManager::GetInstance()->GetQuantityColor(mItemCount, limit);

        if (color == 0) {
            color = 1;
        }
        this->DrawString(mText, 32, color, text, 215, 43, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(21);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 75, 0, 0);
        sprintf(text, "%02d", mQuantity);
        this->DrawString(mText, 32, 0, text, 197, 91, 0, 16);
        s32 spacing = 24;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
        }
        s32 y;

        MenuManager::GetInstance()->SetMenuMessage(136);
        y = MenuManager::GetInstance()->GetButtonState(18) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 54, y, 0, spacing);

        MenuManager::GetInstance()->SetMenuMessage(137);
        y = MenuManager::GetInstance()->GetButtonState(19) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110, y, 0, 0);

        s32 offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 12;
        }

        MenuManager::GetInstance()->SetMenuMessage(138);
        y = MenuManager::GetInstance()->GetButtonState(20) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 166 + offset, y, 0, spacing);
    }
}

void cMainHave::DrawDiscardButtons() {
    MenuManager *menu = MenuManager::GetInstance();
    if (mDiscardNotice) {
        menu->GetMainOam()->DrawAnimation(&mCursor, 228, 160, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
    }

    if (menu->mDetailCategory == 1) {
        s32 slots = Inventory::GetInstance()->GetCardSlotCount(mType, mItemId);
        if (slots) {
            s32 index            = menu->mItemId;
            Inventory *inventory = Inventory::GetInstance();
            s32 count            = inventory->CountEquipmentCards(mCarried, index);
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 216, 40, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1,
                                         (*(gCardSlotSequences + slots - 1))[count], 0);
        }
        if (!mDiscardNotice) {
            {
                u8 sequence;
                s32 offset;
                if (menu->GetButtonState(16)) {
                    sequence = DIALOG_BUTTON_DOWN;
                    offset   = 1;
                } else {
                    sequence = DIALOG_BUTTON;
                    offset   = 0;
                }
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, 144 + offset, mObjChars.mTileOffset,
                                             mObjPalette.mFirstPalette, 2, sequence, 0);
            }

            {
                u8 sequence;
                s32 offset;
                if (menu->GetButtonState(17)) {
                    sequence = DIALOG_BUTTON_DOWN;
                    offset   = 1;
                } else {
                    sequence = DIALOG_BUTTON;
                    offset   = 0;
                }
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, 144 + offset, mObjChars.mTileOffset,
                                             mObjPalette.mFirstPalette, 2, sequence, 0);
            }
        }
    } else if (!mDiscardNotice) {
        if (menu->GetButtonState(21)) {
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 191, 72, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                         96, 0);
        } else {
            menu->GetMainOam()->DrawAnimation(&mUp, 191, 72, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
        }
        if (menu->GetButtonState(22)) {
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 191, 104, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                         98, 0);
        } else {
            menu->GetMainOam()->DrawAnimation(&mDown, 191, 104, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
        }

        {
            u8 sequence;
            s32 offset;
            if (menu->GetButtonState(18)) {
                sequence = DIALOG_BUTTON_DOWN;
                offset   = 1;
            } else {
                sequence = DIALOG_BUTTON;
                offset   = 0;
            }
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 48, 144 + offset, mObjChars.mTileOffset,
                                         mObjPalette.mFirstPalette, 2, sequence, 0);
        }

        {
            u8 sequence;
            s32 offset;
            if (menu->GetButtonState(19)) {
                sequence = DIALOG_BUTTON_DOWN;
                offset   = 1;
            } else {
                sequence = DIALOG_BUTTON;
                offset   = 0;
            }
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, 144 + offset, mObjChars.mTileOffset,
                                         mObjPalette.mFirstPalette, 2, sequence, 0);
        }

        {
            u8 sequence;
            s32 offset;
            if (menu->GetButtonState(20)) {
                sequence = DIALOG_BUTTON_DOWN;
                offset   = 1;
            } else {
                sequence = DIALOG_BUTTON;
                offset   = 0;
            }
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 160, 144 + offset, mObjChars.mTileOffset,
                                         mObjPalette.mFirstPalette, 2, sequence, 0);
        }
    }
}

void cMainHave::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainHave::LoadScreen() {
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    s32 group = MenuManager::GetInstance()->mDetailCategory;
    const char *path;
    if (mUseHere || mDiscardNotice) {
        path = "sis150b_shih_bg1_nsc.bin";
    } else if (mChoosingTarget) {
        path = "sis1530_itsi_bg1_nsc.bin";
    } else if (mDiscard) {
        path = group == 1 ? "sis150b_shih_bg1_nsc.bin" : "sis150a_itha_bg1_nsc.bin";
    } else if (mMove) {
        path = "sis150b_shih_bg1_nsc.bin";
    } else if (mChooseQuantity) {
        path = "sis150a_itha_bg1_nsc.bin";
    } else {
        switch (MenuManager::GetInstance()->mDetailCategory) {
            case 0:
                path = "sis1509_shit_bg1_nsc.bin";
                break;
            case 1:
                path = "sis1509_shso_bg1_nsc.bin";
                break;
            case 2:
                path = "sis1509_shsy_bg1_nsc.bin";
                break;
            default:
                path = "sis1509_shki_bg1_nsc.bin";
                break;
        }
    }
    mScreenBuffer.Free();
    mScreenBuffer.Load(path);
    mScreen.SetData(mScreenBuffer.mData);
    mBackgroundLoaded = false;
}

void cMainHave::VBlank(s32 arg) {
    if (mState != 5 && mState != 6 && mState != 10) {
        return;
    }
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    if (!mBackgroundLoaded) {
        CopyBgScreen(mScreen, mBg3, mBgChars, mBgPalette, 3, false);
        mScreenBuffer.Free();
        mBackgroundLoaded = true;
    }
}

void cMainHave::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mItemBuffer.Free();
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainHave::Release() {
    if (mSelf) {
        this->FreeGraphics();
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = gCharacterManager->GetCharacter(i + 29);
            if (character) {
                gCharacterManager->DeleteCharacter(i + 29);
            }
            if (EffectManager::GetInstance()->GetEffect(i + 61)) {
                EffectManager::GetInstance()->RemoveEffect(i + 61);
            }
        }
        mSelf = NULL;
    }
}

void cMainHave::ResetButtons() {
    MenuManager *menu = MenuManager::GetInstance();
    if (!menu->mButtonsEnabled) {
        return;
    }
    menu->mPressedButton = 0xff;
    menu->SetButtonState(1, 1, 0);
    menu->SetButtonState(2, 1, 0);
    menu->SetButtonState(3, 1, 0);
    menu->SetButtonState(5, 1, 0);
    menu->SetButtonState(6, 1, 0);
    menu->SetButtonState(7, 0, 0);
    menu->SetButtonState(8, 0, 0);
    menu->SetButtonState(9, 0, 0);
    menu->SetButtonState(10, 0, 0);
    menu->SetButtonState(11, 1, 0);
    menu->SetButtonState(12, 1, 0);
    menu->SetButtonState(13, 1, 0);
    menu->SetButtonState(14, 1, 0);
    menu->SetButtonState(16, 1, 0);
    menu->SetButtonState(17, 1, 0);
    menu->SetButtonState(18, 1, 0);
    menu->SetButtonState(20, 1, 0);
    menu->SetButtonState(19, 1, 0);
    menu->SetButtonState(21, 1, 0);
    menu->SetButtonState(22, 1, 0);
    menu->SetButtonState(0, 1, 0);
    menu->SetButtonState(34, 1, 0);
    menu->SetButtonState(23, 1, 0);
    menu->SetButtonState(24, 1, 0);
}

u8 cMainHave::HandleTouch(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (Multiplayer::IsActive() && menu->mTimeLeft == 0) {
        menu->ReturnToLobby();
        return result;
    }
    if (mState != 5 || this->IsEffectActive()) {
        return result;
    }
    if (mUseHere) {
        return this->TouchDiscard(touch, result);
    }
    if (mChoosingTarget) {
        return this->TouchTarget(touch, result);
    }
    if (mDiscard) {
        return this->TouchDiscard(touch, result);
    }
    if (mChooseQuantity) {
        return this->TouchQuantity(touch, result);
    }
    if (mMove) {
        return this->TouchMove(touch, result);
    }
    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            menu->SetButtonState(0, 1, 1);
            menu->mPressedButton = 0;
            result               = 1;
        }
        if ((touch->flags & 4) && menu->mPressedButton == 0) {
            switch (MenuManager::GetInstance()->GetMode()) {
                case 2:
                case 4:
                    this->BackToStorage();
                    break;
                default:
                    this->Back();
                    break;
            }
            gSoundManager->PlaySound(1);
            return result;
        }
    }
    if (mStorage) {
        if (this->TouchButton(1, touch, &result)) {
            this->InitConsumables(true, false);
            mHasCard = false;
            this->ChangeTab();
            return result;
        }
        if (this->TouchButton(2, touch, &result)) {
            this->InitEquipment(true, false);
            this->CheckCards();
            this->ChangeTab();
            return result;
        }
        if (this->TouchButton(3, touch, &result)) {
            this->InitSundries(true, false);
            mHasCard = false;
            this->ChangeTab();
            return result;
        }

        if (menu->IsButtonReady(23) && this->TouchButton(23, touch, &result)) {
            this->MoveItem(false);
            return result;
        }
        if (mHasCard && menu->IsButtonReady(24) && this->TouchButton(24, touch, &result)) {
            menu->mCardMode                                       = 3;
            menu->mTransition                                     = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
            MenuManager::GetInstance()->GetSubMenu()->Close();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
            MenuManager::GetInstance()->GetMainMenu()->Close();
            gSoundManager->PlaySound(0);

            return result;
        }
    } else {
        if (this->TouchButton(1, touch, &result)) {
            menu->mNoticeTime = 1;
            this->InitConsumables(true, false);
            mHasCard = false;
            this->ChangeTab();
            return result;
        }
        if (this->TouchButton(2, touch, &result)) {
            menu->mNoticeTime = 1;
            this->InitEquipment(true, false);
            this->CheckCards();
            this->ChangeTab();
            return result;
        }
        if (this->TouchButton(3, touch, &result)) {
            menu->mNoticeTime = 1;
            this->InitSundries(true, false);
            mHasCard = false;
            this->ChangeTab();
            return result;
        }
        if (this->TouchButton(4, touch, &result)) {
            menu->mNoticeTime = 1;
            this->InitEventItems();
            mHasCard = false;
            this->ChangeTab();
            return result;
        }

        switch (menu->mDetailCategory) {
            case 0:
                if (this->HitButton(touch, 5)) {
                    if (!mEnabled[0]) {
                        if (touch->flags & 4) {
                            gSoundManager->PlaySound(2);
                        }
                    } else {
                        if ((touch->flags & 1) && !(touch->flags & 2)) {
                            menu->SetButtonState(5, 1, 1);
                            menu->mPressedButton = 5;
                            result               = 1;
                        }
                        if ((touch->flags & 4) && menu->mPressedButton == 5) {
                            this->ResetButtons();
                            menu->SetButtonState(5, 1, 0);
                            this->ChooseItem(false);
                        }
                    }
                }
                if (this->TouchButton(6, touch, &result)) {
                    this->DiscardItem(false);
                    this->LoadScreen();
                }
                break;
            case 1:
                if (this->TouchButton(7, touch, &result)) {
                    this->ChooseItem(false);
                }
                if (this->TouchButton(8, touch, &result)) {
                    if (mEnabled[1]) {
                        menu->mCardMode                                       = 2;
                        menu->mTransition                                     = 8;
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                        MenuManager::GetInstance()->GetSubMenu()->Close();
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                        MenuManager::GetInstance()->GetMainMenu()->Close();
                        gSoundManager->PlaySound(0);

                        MenuManager::GetInstance()->mCardMode = 2;
                    } else {
                        gSoundManager->PlaySound(2);
                    }
                }
                if (this->TouchButton(9, touch, &result)) {
                    this->DiscardItem(false);
                }
                break;
            case 2:
                if (this->TouchButton(10, touch, &result)) {
                    this->DiscardItem(false);
                }
                break;
            case 3:
                break;
        }
    }
    if (mPageCount > 1) {
        if (this->TouchButton(11, touch, &result)) {
            mListPage = (mListPage + 1) % mPageCount;
            this->ResetPage(true);
            this->UpdateSelection(false, false);
            this->UpdateButtons();
            gSoundManager->PlaySound(0);
        }

        if (this->TouchButton(12, touch, &result)) {
            mListPage = (mListPage + mPageCount - 1) % mPageCount;
            this->ResetPage(true);
            this->UpdateSelection(false, false);
            this->UpdateButtons();
            gSoundManager->PlaySound(0);
        }
    }

    for (s32 i = 0; i < 6; i++) {
        if (this->HitButton(touch, i + 25)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->mPressedButton = i + 25;
                result               = 1;
            }
            if ((touch->flags & 4) && i + 25 == menu->mPressedButton) {
                this->ResetButtons();
                if (mRow == i) {
                    switch (MenuManager::GetInstance()->GetMode()) {
                        case 2:
                        case 4:
                            this->MoveItem(false);
                            break;
                        default:
                            if ((menu->mDetailCategory == 0 && mEnabled[0]) || menu->mDetailCategory == 1) {
                                this->ChooseItem(false);
                            } else {
                                gSoundManager->PlaySound(2);
                            }
                            break;
                    }
                } else {
                    mRow = i;
                    this->UpdateSelection(true, false);
                    this->UpdateButtons();
                    gSoundManager->PlaySound(3);
                }
            }
        }
    }
    return result;
}

u8 cMainHave::TouchTarget(MenuTouch *touch, u8 result) {
    if (mTimer > 0) {
        return 0;
    }
    MenuManager *menu = MenuManager::GetInstance();
    if (this->TouchButton(13, touch, &result)) {
        menu->mNoticeTime = 1;
        if (menu->mDetailCategory == 0) {
            this->UseItem();
        } else {
            this->ChooseCharacter();
        }
    }
    if (this->TouchButton(14, touch, &result)) {
        menu->mNoticeTime = 1;
        this->CloseTarget();
        gSoundManager->PlaySound(1);
    }
    if (this->TouchButton(15, touch, &result)) {
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        } else {
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
            if (menu->mDetailCategory == 1) {
                this->PreviewEquipment();
            }
        }
        MenuManager::GetInstance()->GetSubMenu()->mState = 8;
        menu->mTransition                                = 10;
        FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
        mSwitchSubMenu = true;
        gSoundManager->PlaySound(0);
    }

    for (s32 i = 0; i < 3; i++) {
        if (this->HitButton(touch, i + 31)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->mPressedButton = i + 31;
                result               = 1;
            }
            if ((touch->flags & 4) && i + 31 == menu->mPressedButton) {
                if (gCharacterManager->GetCharacter(i)) {
                    if (i == menu->GetCharacterSlot()) {
                        this->ResetButtons();
                        if (menu->mDetailCategory == 0) {
                            this->UseItem();
                        } else {
                            this->ChooseCharacter();
                        }
                    } else {
                        bool multi = Multiplayer::IsActive();
                        if (multi) {
                            s32 local = 0;
                            if (Multiplayer::GetInstance()) {
                                local = Multiplayer::GetInstance()->GetLocalId();
                            }
                            if (i != local) {
                                gSoundManager->PlaySound(2);
                                continue;
                            }
                        }
                        this->SelectCharacter(i);
                        if (menu->mDetailCategory == 1) {
                            this->PreviewEquipment();
                        }
                        gSoundManager->PlaySound(0);
                    }
                }
            }
        }
    }
    return result;
}

u8 cMainHave::TouchMove(MenuTouch *touch, u8 result) {
    if (touch->flags & 4) {
        gSoundManager->PlaySound(0);
        mEndMove                                = true;
        mState                                  = 10;
        MenuManager::GetInstance()->mTransition = 10;
        FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
        this->ResetButtons();
    }
    return result;
}

u8 cMainHave::TouchQuantity(MenuTouch *touch, u8 result) {
    if (this->TouchButton(18, touch, &result)) {
        gSoundManager->PlaySound(0);
        mConfirmMove                            = true;
        mState                                  = 10;
        MenuManager::GetInstance()->mTransition = 10;
        FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
        this->ResetButtons();
        return result;
    }
    if (this->TouchButton(19, touch, &result)) {
        gSoundManager->PlaySound(0);
        mEndMove                                = true;
        mState                                  = 10;
        MenuManager::GetInstance()->mTransition = 10;
        FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
        this->ResetButtons();
        return result;
    }
    if (this->TouchButton(20, touch, &result)) {
        mQuantity = mMoveLimit;

        gSoundManager->PlaySound(0);
        mConfirmMove                            = true;
        mState                                  = 10;
        MenuManager::GetInstance()->mTransition = 10;
        FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
        this->ResetButtons();
        return result;
    }

    return this->ChangeQuantity(touch, result);
}

u8 cMainHave::TouchDiscard(MenuTouch *touch, u8 result) {
    if (mUseHere) {
        s32 index = MenuManager::GetInstance()->mItemId;
        if (Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, index, mCarried) == 16) {
            if (!gGameData->CanUseButterfly()) {
                if (touch->flags & 4) {
                    MenuManager::GetInstance()->mNoticeTime = 1;
                    this->CloseTarget();
                    gSoundManager->PlaySound(0);
                }
                return result;
            }
        } else if (!gGameData->CanUseFly()) {
            if (touch->flags & 4) {
                MenuManager::GetInstance()->mNoticeTime = 1;
                this->CloseTarget();
                gSoundManager->PlaySound(0);
            }
            return result;
        }

        if (this->TouchButton(16, touch, &result)) {
            MenuManager::GetInstance()->mNoticeTime = 1;
            this->UseItem();
            gSoundManager->PlaySound(0);
        }
        if (this->TouchButton(17, touch, &result)) {
            MenuManager::GetInstance()->mNoticeTime = 1;
            this->CloseTarget();
            gSoundManager->PlaySound(1);
        }
        return result;
    }
    if (mDiscardNotice && (touch->flags & 4)) {
        mDiscardConfirmed = true;
        this->ToggleDiscard();
        gSoundManager->PlaySound(0);
    }
    if (MenuManager::GetInstance()->mDetailCategory == 1) {
        if (this->TouchButton(16, touch, &result)) {
            mDiscardNotice = true;
            this->LoadScreen();
            gSoundManager->PlaySound(0);
        }
        if (this->TouchButton(17, touch, &result)) {
            mDiscardConfirmed = false;
            this->ToggleDiscard();
            gSoundManager->PlaySound(0);
        }
    } else {
        result = this->ChangeQuantity(touch, result);
        if (this->TouchButton(18, touch, &result)) {
            mDiscardNotice = true;
            this->LoadScreen();
            gSoundManager->PlaySound(0);
        }
        if (this->TouchButton(19, touch, &result)) {
            mDiscardConfirmed = false;
            this->ToggleDiscard();
            gSoundManager->PlaySound(0);
        }

        if (this->TouchButton(20, touch, &result)) {
            ItemType type;
            s32 id;
            this->GetItem(MenuManager::GetInstance()->mItemId, &type, &id);
            s32 index      = MenuManager::GetInstance()->mItemId;
            mQuantity      = Inventory::GetInstance()->GetItemCount(type, index, mCarried);
            mDiscardNotice = true;
            this->LoadScreen();
            gSoundManager->PlaySound(0);
        }
    }
    return result;
}

bool cMainHave::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainHave::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainHave::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainHave::InitList(bool reset, bool moved) {
    MenuManager *menu = MenuManager::GetInstance();
    if (mStorage && reset) {
        menu->mItemId = 0;
    }
    ItemType type;
    s32 notice;
    switch (menu->mDetailCategory) {
        case 0:
            type   = ITEM_CONSUMPTION;
            notice = 1;
            break;
        case 1:
        default:
            type   = ITEM_KNIFE;
            notice = 2;
            break;
        case 2:
            type   = ITEM_SUNDRIES;
            notice = 3;
            break;
        case 3:
            type   = ITEM_EVENT;
            notice = 4;
            break;
    }
    mCount     = Inventory::GetInstance()->GetCount(type, mCarried);
    mPageCount = (mCount + 5) / 6;
    if (mPageCount == 0) {
        mPageCount = 1;
    }
    if (mStorage) {
        s32 index = menu->mItemId;
        if (index >= mCount) {
            index = mCount - 1;
            if (index < 0) {
                index = 0xff;
            }
            menu->mItemId = index;
        }
        if (index == 0xff) {
            mListPage = 0;
            mRow      = 0;
        } else {
            mListPage = index / 6;
            mRow      = index % 6;
        }
    } else {
        mListPage = 0;
    }
    this->ResetPage(reset);
    if (mStorage) {
        this->UpdateSelection(false, moved);
    } else if (!mCount) {
        menu->mNotice     = notice;
        menu->mNoticeTime = 0;
    }
}

void cMainHave::InitConsumables(bool reset, bool moved) {
    MenuManager *menu      = MenuManager::GetInstance();
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
    menu->mDetailCategory  = 0;
    menu->SetButtonOffset(23, -32, 0);
    this->InitList(reset, moved);
}

void cMainHave::InitEquipment(bool reset, bool moved) {
    MenuManager *menu     = MenuManager::GetInstance();
    menu->mDetailCategory = 1;
    menu->SetButtonOffset(23, -32, 0);
    menu->mButtons[24].mOffset = -32;
    this->InitList(reset, moved);
}

void cMainHave::InitSundries(bool reset, bool moved) {
    MenuManager *menu      = MenuManager::GetInstance();
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
    menu->mDetailCategory  = 2;
    menu->SetButtonOffset(23, -32, 0);
    this->InitList(reset, moved);
}

void cMainHave::InitEventItems() {
    MenuManager *menu      = MenuManager::GetInstance();
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
    menu->mDetailCategory  = 3;
    this->InitList(true, false);
}

void cMainHave::ResetPage(bool reset) {
    if (mStorage) {
        this->ResetStoragePage(reset);
        return;
    }
    mRow                                = 0;
    MenuManager::GetInstance()->mItemId = 0;
    mRows                               = 0;
    for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; i++) {
        if (mRows >= mCount || i >= mCount) {
            break;
        }
        mRows++;
    }
    if (!mRows) {
        MenuManager::GetInstance()->mItemId = 0xff;
    }
}

void cMainHave::ResetStoragePage(bool reset) {
    if (reset) {
        mRow = 0;
    }
    if (!mCount) {
        mListPage = 0;
        mRows     = 0;
        mRow      = 0;
    } else if (mListPage >= mPageCount - 1) {
        mRows = (mCount - 1) % 6 + 1;
    } else {
        mRows = 6;
    }
}

void cMainHave::UpdateSelection(bool selected, bool moved) {
    Inventory *bag    = Inventory::GetInstance();
    MenuManager *menu = MenuManager::GetInstance();
    s32 index         = mRow + mListPage * 6;
    if (mStorage) {
        if (!selected && index >= mCount) {
            index = mCount - 1;
            if (index < 0) {
                mListPage = 0;
                index     = 0xff;
                mRow      = 0;
            } else {
                mListPage = index / 6;
                mRow      = index % 6;
            }
        }
        s32 notice = 0;
        if (!mCount) {
            if (mCarried) {
                switch (menu->mDetailCategory) {
                    case 0:
                        notice = 1;
                        break;
                    case 1:
                    default:
                        notice = 2;
                        break;
                    case 2:
                        notice = 3;
                        break;
                }
            } else {
                notice = 57;
            }
        }
        switch (menu->mDetailCategory) {
            case 0:
            case 2:
            default:
                if (index < mCount) {
                    ItemType type = menu->mDetailCategory == 0 ? ITEM_CONSUMPTION : ITEM_SUNDRIES;
                    if (bag->MovableQuantity(mCarried, type, index, NULL, NULL) <= 0) {
                        notice = mCarried ? 58 : 59;
                    }
                }
                break;
            case 1:
                if (!mCarried ? bag->ItemCount() >= 100 : bag->StorageCount() >= 200) {
                    notice = mCarried ? 58 : 59;
                }
                break;
        }
        menu->mItemId     = index < mCount ? (u16) index : 0xff;
        menu->mNotice     = notice;
        menu->mNoticeTime = 0;
        if (!moved) {
            this->SetDetailItem(menu);
        }
    } else if (index < mCount) {
        menu->mItemId     = index;
        menu->mNoticeTime = 1;
    } else {
        menu->mItemId     = 0xff;
        menu->mNoticeTime = mCount ? 1 : 0;
    }
    this->CheckCards();
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    this->GetDetails()->Refresh();
    if (!moved) {
        this->CompareEquipment();
    }
}

bool cMainHave::ChooseItem(bool check) {
    MenuManager *menu = MenuManager::GetInstance();
    ItemType type     = ITEM_CONSUMPTION;
    s32 id            = 0;
    switch (menu->mDetailCategory) {
        case 0: {
            if (menu->mItemId == 0xff) {
                if (!check) {
                    menu->mNoticeTime = mCount ? 1 : 0;
                    gSoundManager->PlaySound(2);
                }
                return false;
            }

            if (check) {
                return true;
            }
            menu->mNoticeTime = 1;

            u16 index      = menu->mItemId;
            Inventory *inv = Inventory::GetInstance();
            mItemCount     = inv->GetItemCount(ITEM_CONSUMPTION, index, mCarried);
            type           = ITEM_CONSUMPTION;
            index          = menu->mItemId;
            inv            = Inventory::GetInstance();
            id             = inv->GetItemId(ITEM_CONSUMPTION, index, mCarried);
            mUseHere       = false;
            if (id == 16 || id == 21) {
                mUseHere = true;
            }
            if (!mUseHere) {
                MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                this->CheckTargets(type, id);
                this->UpdateCharacters();
            }

            MenuManager::GetInstance()->GetMainMenu()->mState = 10;
            menu->mTransition                                 = 10;
            menu->mUnk_EBA                                    = true;
            FadeManager::GetInstance()->FadeOut(true, !mUseHere, 0, 2);
            gSoundManager->PlaySound(0);

            break;
        }
        case 1: {
            if (menu->mItemId == 0xff) {
                if (!check) {
                    menu->mNoticeTime = mCount ? 1 : 0;
                    gSoundManager->PlaySound(2);
                }
                return false;
            }

            if (check) {
                return true;
            }
            menu->mNoticeTime = 1;

            u16 index      = menu->mItemId;
            Inventory *inv = Inventory::GetInstance();
            inv->GetEquipment(mCarried, index, &type, &id);

            MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
            this->CheckTargets(type, id);
            this->UpdateCharacters();

            MenuManager::GetInstance()->GetMainMenu()->mState = 10;
            menu->mTransition                                 = 10;
            menu->mUnk_EBA                                    = true;
            FadeManager::GetInstance()->FadeOut(true, !mUseHere, 0, 2);
            gSoundManager->PlaySound(0);

            if (Multiplayer::IsActive()) {
                s32 slot = this->GetLocalId();
                MenuManager::GetInstance()->SetCharacterSlot(slot);
            }
            this->PreviewEquipment();
            break;
        }
        case 2:
            if (menu->mItemId == 0xff) {
                if (!check) {
                    menu->mNoticeTime = mCount ? 1 : 0;
                    gSoundManager->PlaySound(2);
                }
                return false;
            }

            if (!check) {
                menu->mNotice     = 11;
                menu->mNoticeTime = 120;
            }
            return false;
    }
    if (check) {
        return true;
    }
    mType   = type;
    mItemId = id;
    return true;
}

void cMainHave::UseItem() {
    Inventory *bag    = Inventory::GetInstance();
    MenuManager *menu = MenuManager::GetInstance();
    if (this->IsEffectActive()) {
        return;
    }
    cCharacter *character = gCharacterManager->GetCharacter(menu->GetCharacterSlot());
    u8 slot               = character->GetId();
    s32 id                = bag->GetItemId(ITEM_CONSUMPTION, menu->mItemId, mCarried);
    u16 roll              = RandomRangeInclusive(0, 100);
    bool used             = bag->UseItem(slot, roll, id, false, &mHpRecovered, &mSpRecovered);
    mMember               = menu->GetCharacterSlot();
    if (!used) {
        menu->mNotice     = 12;
        menu->mNoticeTime = 0;
        gSoundManager->PlaySound(2);
        return;
    }
    switch (bag->GetConsumptionType(id)) {
        case 0:
            if (character->mStats.GetHp() >= character->mStats.GetMaxHp()) {
                menu->mNotice = 27;
            } else {
                menu->mNotice = 25;
            }
            break;
        case 1:
            if (character->mStats.mBase.mSp >= character->mStats.mBase.mMaxSp) {
                menu->mNotice = 28;
            } else {
                menu->mNotice = 26;
            }
            break;
        case 2:
            menu->mNotice = 32;
            break;
        case 3:
            menu->mNotice = 34;
            break;
        case 7:
            menu->mNotice = 33;
            break;
        case 8:
            menu->mNotice = 35;
            break;
        case 6:
            menu->mNotice = 29;
            if (EffectManager::GetInstance()->GetEffect(menu->GetCharacterSlot() + 61)) {
                EffectManager::GetInstance()->RemoveEffect(menu->GetCharacterSlot() + 61);
            }
            break;
        case 4:
            menu->mNotice = 30;
            break;
        case 5:
            menu->mNotice = 31;
            break;
        case 10:
            menu->mNotice = 36;
            break;
        case 11:
            menu->mNotice = 37;
            break;
        case 12:
            menu->mNotice = 38;
            break;
        case 13:
            menu->mNotice = 39;
            break;
    }
    menu->mNoticeTime = 0;
    if (id != 16 && id != 21) {
        EffectParams params;
        cVecFx32 offset(0, 0, 0);
        params.Init();
        params.mId          = bag->GetConsumptionEffect(id);
        params.mDepthOffset = FX32_ONE / 2;
        params.mFlags       = 0x1000;
        EffectManager::GetInstance()->AttachEffect(60, &params, menu->GetCharacterSlot() + 29, offset, 0, 0, false, false);
        this->SelectCharacter(menu->GetCharacterSlot());
    }
    if (id != 16) {
        bag->RemoveAt(ITEM_CONSUMPTION, menu->mItemId, 1, mCarried);
        --mItemCount;
    }
    if (!mItemCount) {
        u8 page, slot;
        if (ShortcutManager::GetInstance()->Find(&page, &slot, 1, id)) {
            ShortcutManager::GetInstance()->Clear(page, slot);
        }
        mTimer = 30;
    }
    if (id == 16) {
        menu->mTransition                                     = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 9;
        MenuManager::GetInstance()->GetSubMenu()->Close();
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 37;
        MenuManager::GetInstance()->GetMainMenu()->Close();
        menu->ClearNotice();
    } else if (id == 21) {
        menu->mTransition                                      = 7;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        gFieldController->SetMode(FieldController::MODE_FIELD);
        gGameData->mMode = 7;
        gCharacterManager->SetHidden(true);
    }
    this->CheckTargets(ITEM_CONSUMPTION, id);
    this->UpdateCharacters();
    if (id != 16 && id != 21) {
        gSoundManager->PlaySound(5);
    }
}

void cMainHave::CloseTarget() {
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 6) {
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        MenuManager::GetInstance()->GetSubMenu()->Close();
    }
    MenuManager::GetInstance()->GetMainMenu()->mState = 10;
    MenuManager::GetInstance()->mTransition           = 10;
    MenuManager::GetInstance()->mUnk_EBA              = false;
    FadeManager::GetInstance()->FadeOut(true, !mUseHere, 0, 2);
}

bool cMainHave::MoveItem(bool check) {
    Inventory *bag    = Inventory::GetInstance();
    MenuManager *menu = MenuManager::GetInstance();
    s32 index         = menu->mItemId;
    if (index >= mCount) {
        if (!check) {
            gSoundManager->PlaySound(2);
        }
        return false;
    }

    switch (menu->mDetailCategory) {
        case 0:
        case 2:
        default:
            mMoveType  = menu->mDetailCategory == 0 ? ITEM_CONSUMPTION : ITEM_SUNDRIES;
            mQuantity  = bag->MovableQuantity(mCarried, mMoveType, index, NULL, &mMoveCount);
            mMoveLimit = mQuantity;
            if (mMoveLimit <= 0) {
                if (!check) {
                    gSoundManager->PlaySound(2);
                }
                return false;
            }

            if (check) {
                return true;
            }
            mMoveId      = bag->GetItemId(mMoveType, index, mCarried);
            mMoveName    = cItemDatabase::GetInstance()->GetItem(mMoveType, mMoveId)->GetName();
            mMoveCards   = 0;
            mMoveSlots   = mMoveCards;
            mRefine      = 0;
            mRepeatTimer = 0;
            mRepeating   = false;
            mStartMove   = true;

            mState            = 10;
            menu->mTransition = 10;
            FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
            this->ResetButtons();
            gSoundManager->PlaySound(0);

            break;
        case 1:
            if (!mCarried ? bag->ItemCount() >= 100 : bag->StorageCount() >= 200) {
                if (!check) {
                    gSoundManager->PlaySound(2);
                }
                return false;
            }

            if (check) {
                return true;
            }
            bag->GetEquipment(mCarried, index, &mMoveType, &mMoveId);
            mMoveName  = cItemDatabase::GetInstance()->GetItem(mMoveType, mMoveId)->GetName();
            mMoveSlots = bag->GetCardSlotCount(mMoveType, mMoveId);
            if (mMoveSlots > 0) {
                mMoveCards = bag->CountEquipmentCards(mCarried, index);
            }
            mRefine      = bag->GetRefine(mCarried, index);
            mConfirmMove = true;
            mMoveCount   = 1;
            mQuantity    = mMoveCount;
            mMoveLimit   = mQuantity;

            mState            = 10;
            menu->mTransition = 10;
            FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
            this->ResetButtons();
            gSoundManager->PlaySound(0);

            break;
    }
    return true;
}

bool cMainHave::DiscardItem(bool check) {
    MenuManager *menu = MenuManager::GetInstance();
    ItemType type     = ITEM_CONSUMPTION;
    s32 id            = 0;
    switch (menu->mDetailCategory) {
        case 0:
            if (menu->mItemId != 0xff) {
                if (!check) {
                    menu->mNoticeTime = 1;
                    u16 index         = menu->mItemId;
                    Inventory *inv    = Inventory::GetInstance();
                    mItemCount        = inv->GetItemCount(ITEM_CONSUMPTION, index, mCarried);
                }
                u16 index      = menu->mItemId;
                Inventory *inv = Inventory::GetInstance();
                id             = inv->GetItemId(ITEM_CONSUMPTION, index, mCarried);
                type           = ITEM_CONSUMPTION;

                Inventory *pricing = Inventory::GetInstance();
                if (pricing->GetSellPrice(type, id) == 0) {
                    if (!check) {
                        menu->mNotice     = 7;
                        menu->mNoticeTime = 120;
                        gSoundManager->PlaySound(2);
                    }
                    return false;
                }
            } else {
                if (!check) {
                    gSoundManager->PlaySound(2);
                }
                return false;
            }
            break;
        case 1:
            if (menu->mItemId != 0xff) {
                if (!check) {
                    menu->mNoticeTime = 1;
                }
                u16 index      = menu->mItemId;
                Inventory *inv = Inventory::GetInstance();
                inv->GetEquipment(mCarried, index, &type, &id);
                ItemType equipmentType = type;
                s32 equipmentId        = id;
                Inventory *pricing     = Inventory::GetInstance();
                if (pricing->GetSellPrice(equipmentType, equipmentId) == 0) {
                    if (!check) {
                        menu->mNotice     = 8;
                        menu->mNoticeTime = 120;
                        gSoundManager->PlaySound(2);
                    }
                    return false;
                }
            } else {
                if (!check) {
                    gSoundManager->PlaySound(2);
                }
                return false;
            }
            break;
        case 2:
            if (menu->mItemId != 0xff) {
                if (!check) {
                    menu->mNoticeTime = 1;
                    u16 index         = menu->mItemId;
                    Inventory *inv    = Inventory::GetInstance();
                    mItemCount        = inv->GetItemCount(ITEM_SUNDRIES, index, mCarried);
                }
                u16 index      = menu->mItemId;
                Inventory *inv = Inventory::GetInstance();
                id             = inv->GetItemId(ITEM_SUNDRIES, index, mCarried);
                type           = ITEM_SUNDRIES;

                Inventory *pricing = Inventory::GetInstance();
                if (pricing->GetSellPrice(type, id) == 0) {
                    if (!check) {
                        menu->mNotice     = 9;
                        menu->mNoticeTime = 120;
                        gSoundManager->PlaySound(2);
                    }
                    return false;
                }
            } else {
                if (!check) {
                    gSoundManager->PlaySound(2);
                }
                return false;
            }
            break;
    }
    if (check) {
        return true;
    }
    mType          = type;
    mItemId        = id;
    mQuantity      = 1;
    mRepeatTimer   = 0;
    mRepeating     = false;
    mSwitchDiscard = true;

    mState            = 10;
    menu->mTransition = 10;
    FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
    this->ResetButtons();
    gSoundManager->PlaySound(0);

    return true;
}

void cMainHave::RemoveItem() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mDetailCategory == 1) {
        u16 index      = menu->mItemId;
        Inventory *inv = Inventory::GetInstance();
        inv->RemoveEquipment(mCarried, index);
        this->InitEquipment(true, false);
        this->CheckCards();
    } else {
        u16 index = menu->mItemId;
        s32 id;
        Inventory *inv = Inventory::GetInstance();
        id             = inv->GetItemId(mType, index, mCarried);
        index          = menu->mItemId;
        s16 count;
        inv       = Inventory::GetInstance();
        count     = inv->GetItemCount(mType, index, mCarried);
        bool last = false;
        if (count == mQuantity) {
            last = true;
        }
        index = menu->mItemId;
        inv   = Inventory::GetInstance();
        inv->RemoveAt(mType, index, mQuantity, mCarried);
        if (last) {
            if (menu->mDetailCategory == 0) {
                this->InitConsumables(true, false);
                u8 page, slot;
                if (ShortcutManager::GetInstance()->Find(&page, &slot, 1, id)) {
                    ShortcutManager::GetInstance()->Clear(page, slot);
                }
            } else {
                this->InitSundries(true, false);
            }
        }
    }
}

void cMainHave::ToggleDiscard() {
    mSwitchDiscard                          = true;
    mState                                  = 10;
    MenuManager::GetInstance()->mTransition = 10;
    FadeManager::GetInstance()->FadeOut(true, mDiscardConfirmed, 0, 2);
    this->ResetButtons();
}

void cMainHave::SelectCharacter(s32 member) {
    MenuManager::GetInstance()->SetCharacterSlot(member);
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    MenuManager::GetInstance()->CalculateStats(true);
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
        cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
        if (field) {
            field->UploadFace();
        }
    }
}

void cMainHave::CheckCards() {
    MenuManager *menu      = MenuManager::GetInstance();
    Inventory *bag         = Inventory::GetInstance();
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
    if (menu->mDetailCategory == 1) {
        mHasCard                   = false;
        menu->mButtons[24].mTarget = -32;
        if (menu->mItemId != 0xff && menu->mItemId < mCount) {
            ItemType type = ITEM_CONSUMPTION;
            s32 id        = 0;
            bag->GetEquipment(mCarried, menu->mItemId, &type, &id);
            menu->UpdateEquipEligibility((u8) type, (u8) id);
            if (mPageCount && bag->GetEquipmentCard(mCarried, menu->mItemId, 0) != 66) {
                mHasCard                   = true;
                menu->mButtons[24].mTarget = 0;
            }
        }
    }
}

void cMainHave::Back() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetButtonState(0, 1, 0);
    menu->mTransition = 8;
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
        MenuManager::GetInstance()->GetSubMenu()->Close();
    }
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
    MenuManager::GetInstance()->GetMainMenu()->Close();
    menu->ClearNotice();
    menu->SetCharacterSlot(mPreviousMember);
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
}

void cMainHave::BackToStorage() {
    MenuManager *menu                                     = MenuManager::GetInstance();
    menu->mTransition                                     = 8;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 5;
    MenuManager::GetInstance()->GetSubMenu()->Close();
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 24;
    MenuManager::GetInstance()->GetMainMenu()->Close();
    menu->ClearNotice();
    menu->SetCharacterSlot(this->GetLocalId());
    MenuManager::GetInstance()->SetMode(1);
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
}

bool cMainHave::IsEffectActive() {
    if (EffectManager::GetInstance()->GetEffect(60)) {
        return true;
    }
    return false;
}

void cMainHave::CheckTargets(ItemType type, u32 id) {
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            mTargetState[i] = 2;
            if (character->mStats.GetHp() <= 0) {
                mTargetState[i] = 4;
            }
            if (id >= 0xffff) {
                MenuManager::GetInstance()->mPartyEnabled[(u8) i] = 0;
                continue;
            }
            bool enabled;
            if (type == ITEM_CONSUMPTION) {
                enabled = Inventory::GetInstance()->UseItem(i, 10000, id, false, NULL, NULL);
                MenuManager::GetInstance()->mPartyEnabled[(u8) i] = enabled;
            } else if ((u32) type >= ITEM_KNIFE && (u32) type <= ITEM_ACCESSORY) {
                enabled = Preview::CanEquip(i, type, id);
                if (enabled && Preview::ChooseSlot(i, type) == SLOT_LEFT_HAND) {
                    Equipment item = *Inventory::GetInstance()->GetEquippedData(character->GetAppearance().mUnitId, 0);
                    if (item.mType == ITEM_2H_SWORD || item.mType == ITEM_2H_SPEAR || item.mType == ITEM_2H_AX ||
                        item.mType == ITEM_KATAR || (item.mType == ITEM_BOW && type != ITEM_ARROW)) {
                        mTargetState[i]                                   = 3;
                        MenuManager::GetInstance()->mPartyEnabled[(u8) i] = 0;
                        continue;
                    }
                }
            } else {
                mTargetState[i]                                   = 2;
                MenuManager::GetInstance()->mPartyEnabled[(u8) i] = 0;
                continue;
            }
            if (enabled) {
                if (mTargetState[i] == 4) {
                    mTargetState[i] = 5;
                } else {
                    mTargetState[i] = 1;
                }
            } else {
                mTargetState[i] = 2;
            }
        } else {
            mTargetState[i] = 0;
        }
    }
}

void cMainHave::UpdateCharacters() {
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i + 29);
        if (character) {
            character->SetAlpha(31);
            character->Restart();
            if (mTargetState[i] == 1) {
                character->PlayMotion(cCharacter::MOTION_WALK, FX32_ONE);
            } else if (mTargetState[i] == 2 || mTargetState[i] == 3) {
                character->PlayMotion(cCharacter::MOTION_STAND, FX32_ONE);
            }
        }
    }
}

void cMainHave::GetButton(u8 index, s32 *offset, u8 *sequence) {
    if (MenuManager::GetInstance()->GetButtonState(index)) {
        *offset   = 1;
        *sequence = 92;
    } else {
        *offset   = 0;
        *sequence = 91;
    }
}

bool cMainHave::TouchButton(u8 index, MenuTouch *touch, u8 *result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (this->HitButton(touch, index)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            menu->SetButtonState(index, 1, 1);
            menu->mPressedButton = index;
            *result              = 1;
            return false;
        }
        if ((touch->flags & 4) && index == menu->mPressedButton) {
            this->ResetButtons();
            menu->SetButtonState(index, 1, 0);
            return true;
        }
    }
    return false;
}

u8 cMainHave::ChangeQuantity(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mItemId == 0xff) {
        return result;
    }
    ItemType type;
    s32 id;
    this->GetItem(menu->mItemId, &type, &id);
    s16 limit;
    if (mStorage) {
        limit = mMoveLimit;
    } else {
        u16 index      = menu->mItemId;
        Inventory *inv = Inventory::GetInstance();
        limit          = inv->GetItemCount(type, index, mCarried);
    }

    if (this->HitButton(touch, 21)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(21, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 21;
            mRepeatTimer                               = 30;
            result                                     = 1;
            mRepeating                                 = false;
        }
        if (MenuManager::GetInstance()->mPressedButton == 21) {
            if ((touch->flags & 1) && !mRepeatTimer && limit > 1) {
                mRepeatTimer = 6;
                mRepeating   = true;
                mQuantity    = mQuantity < limit ? mQuantity + 1 : 1;
                gSoundManager->PlaySound(0);
            } else if (touch->flags & 4) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(21, 1, 0);
                if (!mRepeating) {
                    mQuantity = mQuantity < limit ? mQuantity + 1 : 1;
                    gSoundManager->PlaySound(0);
                }
            }
        }
    }

    if (this->HitButton(touch, 22)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(22, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 22;
            mRepeatTimer                               = 30;
            result                                     = 1;
            mRepeating                                 = false;
        }
        if (MenuManager::GetInstance()->mPressedButton == 22) {
            if ((touch->flags & 1) && !mRepeatTimer && limit > 1) {
                mRepeatTimer = 6;
                mRepeating   = true;
                s32 next     = mQuantity > 1 ? mQuantity - 1 : limit;
                mQuantity    = next;
                gSoundManager->PlaySound(0);
            }
            if (touch->flags & 4) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(22, 1, 0);
                if (!mRepeating) {
                    mQuantity = mQuantity > 1 ? mQuantity - 1 : limit;
                    gSoundManager->PlaySound(0);
                }
            }
        }
    }

    return result;
}

void cMainHave::GetItem(u8 index, ItemType *outType, s32 *outId) {
    ItemType type;
    s32 id;
    switch (MenuManager::GetInstance()->mDetailCategory) {
        case 0:
            type = ITEM_CONSUMPTION;
            {
                Inventory *bag = Inventory::GetInstance();
                id             = bag->GetItemId(type, index, mCarried);
            }
            break;
        case 1:
            Inventory::GetInstance()->GetEquipment(mCarried, index, &type, &id);
            break;
        case 2:
            type = ITEM_SUNDRIES;
            {
                Inventory *bag = Inventory::GetInstance();
                id             = bag->GetItemId(type, index, mCarried);
            }
            break;
    }
    *outType = type;
    *outId   = id;
}

void cMainHave::ChooseCharacter() {
    s32 count;
    MenuManager *menu = MenuManager::GetInstance();
    mMember           = menu->GetCharacterSlot();
    if (mTargetState[mMember] == 1 || mTargetState[mMember] == 5) {
        CharacterAppearance::UnitId unit = gCharacterManager->GetCharacter(mMember)->GetAppearance().mUnitId;
        if (mType == ITEM_2H_SWORD || mType == ITEM_2H_SPEAR || mType == ITEM_2H_AX || mType == ITEM_BOW ||
            mType == ITEM_KATAR) {
            ItemType right = ITEM_CONSUMPTION, left = ITEM_CONSUMPTION;
            s32 space = 100 - Inventory::GetInstance()->ItemCount();
            count     = 0;
            if (Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, NULL)) {
                ++count;
            }
            if (Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, NULL) &&
                !(right == ITEM_BOW && left == ITEM_ARROW)) {
                ++count;
            }
            if (count > space + 1) {
                menu->mNotice     = 15;
                menu->mNoticeTime = 0;
                gSoundManager->PlaySound(2);
                return;
            }
        }
        menu->mNotice     = 40;
        menu->mNoticeTime = 0;
        gSoundManager->PlaySound(6);
        this->Equip();
    } else if (menu->mItemId != 0xff) {
        if (mTargetState[mMember] == 3) {
            menu->mNotice     = 16;
            menu->mNoticeTime = 0;
            gSoundManager->PlaySound(2);
        } else {
            menu->mNotice     = 14;
            menu->mNoticeTime = 0;
            gSoundManager->PlaySound(2);
        }
    }
}

void cMainHave::Equip() {
    bool clearLeft;
    MenuManager *menu                = MenuManager::GetInstance();
    clearLeft                        = false;
    cCharacter *character            = gCharacterManager->GetCharacter(mMember);
    cCharacter *preview              = gCharacterManager->GetCharacter(mMember + 29);
    CharacterAppearance::UnitId unit = character->GetAppearance().mUnitId;
    EquipSlot slot                   = Preview::ChooseSlot(mMember, mType);
    Equipment old                    = *Inventory::GetInstance()->GetEquippedData(unit, 0);
    {
        bool arrow;
        if (character->UsesBow()) {
            arrow = true;
        } else {
            arrow = false;
        }
        Job job              = (Job) character->mJob;
        u16 selection        = menu->mItemId;
        Inventory *inventory = Inventory::GetInstance();
        s32 index            = inventory->FindEquipment(1, 8, selection, job == DUAL_WIELD, arrow);

        job            = (Job) character->mJob;
        Inventory *inv = Inventory::GetInstance();
        inv->Equip(unit, slot, job, index);
        if (slot == 0) {
            Equipment current = *Inventory::GetInstance()->GetEquippedData(unit, 0);
            if (old.mType == ITEM_BOW) {
                if (current.mType != ITEM_BOW) {
                    clearLeft = true;
                }
            } else if (current.mType == ITEM_2H_SWORD || current.mType == ITEM_2H_SPEAR || current.mType == ITEM_2H_AX ||
                       current.mType == ITEM_BOW || current.mType == ITEM_KATAR) {
                clearLeft = true;
            }
        }
    }
    if (clearLeft) {
        Inventory::GetInstance()->Unequip(unit, 1);
    }
    switch (slot) {
        case SLOT_RIGHT_HAND:
        case SLOT_LEFT_HAND: {
            CharacterAppearance appearance = character->GetAppearance();
            ItemType right;
            s32 rightId;
            ItemType left;
            s32 leftId;
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, &rightId);
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, &leftId);
            gJobData.SetWeaponAppearance(appearance.mJob, left, leftId, right, &appearance);
            character->SetAppearance(appearance);
            character->LoadParts(appearance.mWeapon, 4);
            character->LoadParts(appearance.mShield, 3);
            break;
        }
        case SLOT_HELMET: {
            CharacterAppearance appearance = character->GetAppearance();
            appearance.mHeadgear           = 65535;
            ItemType type;
            s32 id;
            if (Inventory::GetInstance()->GetEquippedItem(unit, SLOT_HELMET, &type, &id)) {
                appearance.mHeadgear = gJobData.GetHeadgear(id);
            }
            character->LoadParts(appearance.mHeadgear, 2);
            character->Restart();
            preview->LoadParts(appearance.mHeadgear, 2);
            preview->Restart();
            break;
        }
    }
    Inventory::GetInstance()->UpdateBonuses(unit, NULL);
    menu->RecalculateStats(true);
    character->mStats.mConditions.RefreshStats();
    menu->CalculateStats(true);
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    gCharacterManager->SaveUnit(mMember);
    menu->mEquipped  = true;
    menu->mEquipSlot = slot;
    EquipmentSet current;
    for (s32 i = 0; i < 8; i++) {
        current.mItems[i] = *Inventory::GetInstance()->GetEquippedData(unit, i);
    }
    Equipment item;
    item = current.mItems[0];
    Preview::Preview(mMember, SLOT_RIGHT_HAND, item, &current);
    mTimer = 30;
}

void cMainHave::CompareEquipment() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mDetailCategory != 1 || menu->mItemId == 0xff) {
        for (u8 i = 0; i < 3; i++) {
            menu->mPartyStatsUp[i]   = 0;
            menu->mPartyStatsDown[i] = 0;
            menu->mPartyEquipped[i]  = 0;
        }
        if (menu->mDetailCategory == 0 && menu->mItemId != 0xff) {
            s32 index = menu->mItemId;
            s32 id    = Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, index, mCarried);
            this->CheckTargets(ITEM_CONSUMPTION, id);
        } else {
            menu->mPartyEnabled[0] = 0;
            menu->mPartyEnabled[1] = 0;
            menu->mPartyEnabled[2] = 0;
        }
        if (mStorage) {
            menu->mPartyEnabled[0] = 1;
            menu->mPartyEnabled[1] = 1;
            menu->mPartyEnabled[2] = 1;
        }
        return;
    }

    s32 index = menu->mItemId;
    u8 i;
    Inventory *inventory = Inventory::GetInstance();
    Equipment item       = *inventory->GetEquipmentData(mCarried, index);
    u32 type             = item.mType;
    for (i = 0; i < 3; ++i) {
        bool up = false, down = false;
        EquipSlot equip = Preview::ChooseSlot(i, (ItemType) type);
        if (menu->mItemId != 0xff && Preview::CanEquip(i, (ItemType) type, item.mId)) {
            Preview::Compare(i, equip, item, &up, &down);
        }
        bool equipped            = Preview::IsEquipped(i, (ItemType) type, item.mId);
        menu->mPartyStatsUp[i]   = up;
        menu->mPartyStatsDown[i] = down;
        menu->mPartyEquipped[i]  = equipped;
    }
    menu->UpdateEquipEligibility(item.mType, item.mId);
}

void cMainHave::PreviewEquipment() {
    u8 member;
    EquipSlot slot;
    MenuManager *menu = MenuManager::GetInstance();
    member            = menu->GetCharacterSlot();
    Equipment item;
    ItemType type;
    s32 index      = menu->mItemId;
    Inventory *inv = Inventory::GetInstance();
    inv->GetEquipment(mCarried, index, &type, NULL);
    slot                             = Preview::ChooseSlot(member, type);
    cCharacter *character            = gCharacterManager->GetCharacter(member);
    CharacterAppearance::UnitId unit = character->GetAppearance().mUnitId;
    EquipmentSet current;
    for (s32 i = 0; i < 8; i++) {
        current.mItems[i] = *Inventory::GetInstance()->GetEquippedData(unit, i);
    }

    bool arrow;
    if (character->UsesBow()) {
        arrow = true;
    } else {
        arrow = false;
    }
    Job job              = (Job) character->mJob;
    s32 selection        = menu->mItemId;
    Inventory *inventory = Inventory::GetInstance();
    index                = inventory->FindEquipment(1, 8, selection, job == DUAL_WIELD, arrow);
    item                 = *Inventory::GetInstance()->GetEquipmentData(mCarried, index);
    if (mTargetState[member] != 1 && mTargetState[member] != 5) {
        slot = SLOT_RIGHT_HAND;
        item = current.mItems[0];
    }
    Preview::Preview(member, slot, item, &current);
}

void cMainHave::ChangeTab() {
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    this->GetDetails()->Refresh();
    this->CompareEquipment();
    gSoundManager->PlaySound(0);
    this->LoadScreen();
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        s32 group = MenuManager::GetInstance()->mDetailCategory;
        this->GetDetails()->LoadCategory(group);
    }
    this->UpdateButtons();
}

void cMainHave::UpdateButtons() {
    for (s32 i = 0; i < 3; i++) {
        mEnabled[i] = true;
    }
    if (mStorage) {
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        mEnabled[0]   = this->MoveItem(true);
        s32 index     = MenuManager::GetInstance()->mItemId;
        mEnabled[1]   = false;
        mEnabled[2]   = false;
        if (index != 0xff && MenuManager::GetInstance()->mDetailCategory == 1) {
            Inventory::GetInstance()->GetEquipment(mCarried, index, &type, &id);
            if ((s32) Inventory::GetInstance()->GetCardSlotCount(type, id) > 0) {
                mEnabled[1] = true;
            }
        }
    } else {
        switch (MenuManager::GetInstance()->mDetailCategory) {
            case 0:
                mEnabled[0] = mMultiplayer ? false : (MenuManager::GetInstance()->mItemId != 0xff ? true : false);
                mEnabled[1] = this->DiscardItem(true);
                break;
            case 1: {
                ItemType type = ITEM_CONSUMPTION;
                s32 id        = 0;
                mEnabled[0]   = this->ChooseItem(true);
                s32 index     = MenuManager::GetInstance()->mItemId;
                if (index == 0xff) {
                    mEnabled[1] = false;
                } else {
                    Inventory::GetInstance()->GetEquipment(mCarried, index, &type, &id);
                    if ((s32) Inventory::GetInstance()->GetCardSlotCount(type, id) < 1) {
                        mEnabled[1] = false;
                    }
                }
                mEnabled[2] = this->DiscardItem(true);
                break;
            }
            case 2:
                mEnabled[0] = this->DiscardItem(true);
                break;
        }
    }
}
