#include "Character/JobData.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cCharacterManager.hpp"

#pragma thumb on

JobData gJobData;

// The order preserves the layout of equal-sized skill lists and palette names.
static u8 sNoviceSkills[] = {183, 182};

static char sMaleGrayPalette[] = "sis1708_gray_m.NCLR";

static char sFemaleYellowPalette[] = "sis1782_yellow_f.NCLR";

static char sFemaleOrangePalette[] = "sis1785_orange_f.NCLR";

static u8 sAcolyteSkills[] = {65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77,
                              78, 79, 80, 83, 82, 81, 84, 85, 86, 87, 88, 89};

static u8 sThiefSkills[] = {90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 107};

static u8 sMerchantSkills[] = {108, 109, 110, 111, 112, 113, 114, 115, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127};

static u8 sTaekwonSkills[] = {128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139,
                              140, 141, 142, 143, 144, 145, 146, 147, 148, 150, 151};

static u8 sDarkKnightSkills[] = {152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166};

static u8 sShamanSkills[] = {167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 177, 178, 179, 180, 181};

u16 gEquipmentIcons[] = {0x3000, 0x3001, 0x3002, 0x3004, 0x3005, 0x3006, 0x3007, 0x3009, 0x3008, 0x300a,
                         0x300b, 0x300c, 0x3003, 0x3010, 0x301a, 0x301b, 0x301c, 0x301d, 0x301e};

u16 data_020c4c98[] = {21, 20, 21, 21, 21, 33, 32, 31, 33, 33, 30, 29, 28, 27, 30, 26, 25, 24, 23, 22};

u16 gCardSlotSequences[4][5] = {
    {50, 49, 50, 50, 50},
    {90, 89, 88, 90, 90},
    {87, 86, 85, 84, 87},
    {83, 82, 81, 80, 79},
};

u16 gConsumptionIcons[] = {0x3040, 0x3041, 0x3042, 0x3043, 0x3044, 0x3045, 0x3046, 0x3047, 0x3048, 0x3049, 0x304a,
                           0x304b, 0x304c, 0x304d, 0x304e, 0x304f, 0x3050, 0x3051, 0x3052, 0x3053, 0x3054, 0x3057};

static u16 sHeadgear[] = {3,  24, 12, 25, 17, 1, 5,  11, 27, 13, 7,  28, 15, 22, 23, 8,
                          29, 20, 2,  18, 16, 6, 21, 0,  26, 14, 10, 19, 4,  9,  30};

u16 gSundriesIcons[] = {0x3083, 0x3084, 0x3085, 0x3086, 0x3087, 0x3088, 0x3089, 0x308a, 0x308b, 0x308d,
                        0x308e, 0x308f, 0x3090, 0x3091, 0x3092, 0x3093, 0x3094, 0x3095, 0x3096, 0x3097,
                        0x3098, 0x3099, 0x309a, 0x309b, 0x309c, 0x309d, 0x309e, 0x309f, 0x30a0, 0x30a1,
                        0x30a2, 0x30a3, 0x30a4, 0x30a5, 0x30a6, 0x30a7, 0x30a8, 0x30a9, 0x30c7};

u8 gMapCategories[] = {0, 0, 0, 0, 0,  1, 1, 1, 2, 2, 2,  2, 2,  2,  2,  2,  2,  2,  3,  3,  3,  3,  3, 3,
                       3, 3, 3, 3, 3,  3, 3, 3, 3, 3, 13, 3, 6,  7,  8,  6,  8,  9,  10, 6,  7,  8,  9, 10,
                       7, 8, 9, 6, 7,  8, 4, 4, 4, 4, 4,  4, 12, 12, 12, 12, 11, 12, 12, 3,  3,  3,  0, 7,
                       4, 3, 3, 3, 12, 3, 2, 2, 3, 3, 10, 7, 6,  10, 10, 2,  5,  5,  14, 14, 14, 14, 14};

u16 gCardArtIds[] = {0x422c, 0x4226, 0x4204, 0x4232, 0x420d, 0x4215, 0x421d, 0x4216, 0x423f, 0x423c, 0x4221,
                     0x4242, 0x4218, 0x420b, 0x4239, 0x423d, 0x423b, 0x4220, 0x4225, 0x422e, 0x4238, 0x421f,
                     0x4228, 0x4231, 0x422f, 0x422a, 0x422b, 0x4219, 0x4229, 0x4217, 0x4243, 0x4234, 0x420a,
                     0x422d, 0x4208, 0x4240, 0x421e, 0x4207, 0x4202, 0x4236, 0x4201, 0x4212, 0x4222, 0x4241,
                     0x420c, 0x4210, 0x4237, 0x4200, 0x423e, 0x4235, 0x421a, 0x420f, 0x4213, 0x4211, 0x4224,
                     0x4214, 0x421c, 0x4209, 0x423a, 0x420e, 0x4223, 0x421b, 0x4227, 0x4233, 0x4203, 0x4230};

static u16 sDualWield[][12] = {
    {41, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 44, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 46, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {42, 42, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {43, 0xffff, 0xffff, 0xffff, 0xffff, 43, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 45, 0xffff, 0xffff, 0xffff, 45, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
};

u16 gEventItemIcons[] = {
    0x3082, 0x3081, 0x30cf, 0x3080, 0x30d0, 0x30b3, 0x30d1, 0x308c, 0x30aa, 0x30ab, 0x30b1, 0x30b0, 0x30c0, 0x30ac, 0x30ad,
    0x30ae, 0x30af, 0x30c6, 0x30bf, 0x30c1, 0x30c2, 0x30c5, 0x30c4, 0x30b2, 0x30c3, 0x30be, 0x30bd, 0x30b4, 0x30b5, 0x30b8,
    0x30b7, 0x30b6, 0x30b9, 0x30ba, 0x30bc, 0x30bb, 0x30d3, 0x30d2, 0x30d4, 0x30c9, 0x30ca, 0x30ca, 0x30ca, 0x30ca, 0x30ca,
    0x30ca, 0x30ca, 0x30ca, 0x30ca, 0x30ca, 0x30ca, 0x30cb, 0x30cc, 0x30cd, 0x30ce, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8,
    0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8, 0x30c8};

static u16 sShields[][5] = {
    {0, 0xffff, 0xffff, 0xffff, 0xffff},
    {1, 2, 3, 4, 0xffff},
    {5, 0xffff, 0xffff, 0xffff, 5},
    {6, 0xffff, 0xffff, 0xffff, 0xffff},
    {7, 0xffff, 8, 0xffff, 0xffff},
    {9, 0xffff, 10, 0xffff, 0xffff},
    {11, 0xffff, 12, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {13, 14, 15, 16, 0xffff},
    {17, 0xffff, 0xffff, 0xffff, 17},
    {18, 0xffff, 0xffff, 0xffff, 0xffff},
    {19, 0xffff, 20, 0xffff, 0xffff},
    {21, 0xffff, 22, 0xffff, 0xffff},
    {23, 0xffff, 24, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {25, 0xffff, 26, 0xffff, 25},
    {27, 28, 29, 30, 0xffff},
};

u16 gMapNameMessages[] = {475,    476,    474,    477,    478,    0xffff, 0xffff, 0xffff, 488,    493,    483,    498,
                          481,    494,    489,    495,    485,    496,    480,    480,    480,    480,    486,    486,
                          486,    482,    482,    482,    484,    484,    487,    487,    487,    487,    0xffff, 479,
                          0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
                          0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
                          0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 490,    490,    490,    490,    0xffff,
                          0xffff, 487,    490,    492,    0xffff, 482,    497,    491,    479,    0xffff, 0xffff, 0xffff,
                          0xffff, 0xffff, 0xffff, 483,    475,    478,    475,    476,    474,    477,    478};

u16 gSkillIcons[] = {
    0x310d, 0x310e, 0x310f, 0x3100, 0x3101, 0x3102, 0x3110, 0x3111, 0x3112, 0x3103, 0x3104, 0x3105, 0x3106, 0x3107,
    0x3113, 0x3108, 0x3109, 0x310a, 0x310b, 0x310c, 0x3215, 0x3200, 0x3201, 0x3202, 0x3203, 0x3204, 0x3205, 0x3206,
    0x3207, 0x3208, 0x3209, 0x320a, 0x320b, 0x320c, 0x320d, 0x320e, 0x320f, 0x3210, 0x3211, 0x3212, 0x3213, 0x3214,
    0x3314, 0x3315, 0x3300, 0x3301, 0x3302, 0x3303, 0x3304, 0x3316, 0x3305, 0x3306, 0x3307, 0x3308, 0x3309, 0x330a,
    0x330b, 0x330c, 0x330d, 0x330e, 0x330f, 0x3310, 0x3311, 0x3100, 0x3313, 0x3415, 0x3416, 0x3400, 0x3401, 0x3402,
    0x3403, 0x3404, 0x3405, 0x3406, 0x3407, 0x3408, 0x3417, 0x3418, 0x3409, 0x340a, 0x340b, 0x340c, 0x340d, 0x340e,
    0x340f, 0x3410, 0x3411, 0x3412, 0x3413, 0x3414, 0x350d, 0x350e, 0x3501, 0x3502, 0x3503, 0x3504, 0x3505, 0x350f,
    0x3510, 0x3511, 0x3506, 0x3507, 0x3508, 0x3509, 0x3512, 0x350a, 0x3100, 0x350c, 0x360c, 0x360d, 0x360e, 0x3600,
    0x3601, 0x3602, 0x3603, 0x360f, 0x3610, 0x3604, 0x3611, 0x3612, 0x3605, 0x3606, 0x3607, 0x3608, 0x3613, 0x3609,
    0x360a, 0x360b, 0x3700, 0x3701, 0x3702, 0x3703, 0x3704, 0x3705, 0x3706, 0x3707, 0x3709, 0x370a, 0x370b, 0x370c,
    0x370d, 0x370e, 0x370f, 0x3710, 0x3711, 0x3712, 0x3715, 0x3716, 0x3717, 0x3100, 0x3713, 0x3714, 0x310d, 0x310e,
    0x390d, 0x390e, 0x3113, 0x3901, 0x3902, 0x3903, 0x3904, 0x3905, 0x3906, 0x3907, 0x3908, 0x3909, 0x390a, 0x380e,
    0x3800, 0x3801, 0x3802, 0x3805, 0x3806, 0x3807, 0x3803, 0x3804, 0x3808, 0x3809, 0x380a, 0x380b, 0x380c, 0x380d,
    0x3180, 0x3181, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100, 0x3100};

static u16 sWeapons[][12] = {
    {1, 0, 0xffff, 0xffff, 0xffff, 2, 2, 3, 4, 0xffff, 0xffff, 0xffff},
    {6, 5, 7, 8, 8, 9, 9, 10, 0xffff, 0xffff, 0xffff, 0xffff},
    {12, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 11, 0xffff, 0xffff, 0xffff},
    {13, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 14, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 15, 16, 0xffff, 0xffff, 0xffff},
    {18, 17, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 19, 0xffff, 0xffff},
    {21, 20, 0xffff, 0xffff, 0xffff, 22, 22, 23, 0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {25, 24, 26, 27, 27, 28, 28, 29, 0xffff, 0xffff, 0xffff, 0xffff},
    {31, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 30, 0xffff, 0xffff, 0xffff},
    {32, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 33, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 34, 35, 0xffff, 0xffff, 36},
    {37, 38, 0xffff, 0xffff, 0xffff, 39, 39, 0xffff, 0xffff, 0xffff, 40, 0xffff},
    {48, 47, 0xffff, 0xffff, 0xffff, 49, 49, 50, 0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
    {0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 51, 52, 0xffff, 0xffff, 53},
    {0xffff, 54, 54, 0xffff, 0xffff, 55, 55, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff},
};

static char sFemaleBrownPalette[] = "sis1786_brown_f.NCLR";

static u8 sSwordsmanSkills[] = {0, 1, 3, 4, 6, 2, 7, 5, 8, 9, 16, 12, 10, 11, 13, 17, 14, 15, 18, 19};

static u8 sArcherSkills[] = {42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 54, 53, 55, 56, 57, 58, 59, 60, 61, 62, 64};

static char sFemalePinkPalette[] = "sis1781_pink_f.NCLR";

static char sMaleYellowPalette[] = "sis1702_yellow_m.NCLR";

static char sFemalePurplePalette[] = "sis1784_purple_f.NCLR";

static char sMaleBrownPalette[] = "sis1706_brown_m.NCLR";

static char sMaleWhitePalette[] = "sis1700_white_m.NCLR";

static char sFemaleGreenPalette[] = "sis1787_green_f.NCLR";

static char sFemaleBluePalette[] = "sis1783_blue_f.NCLR";

static u8 sMageSkills[] = {20, 21, 22, 24, 26, 23, 25, 27, 28, 29, 30, 39, 31, 36, 35, 37, 33, 38, 32, 34, 40, 41};

static char sMalePinkPalette[] = "sis1701_pink_m.NCLR";

static char sMalePurplePalette[] = "sis1704_purple_m.NCLR";

static char sMaleOrangePalette[] = "sis1705_orange_m.NCLR";

static char sFemaleWhitePalette[] = "sis1780_white_f.NCLR";

static char sMaleGreenPalette[] = "sis1707_green_m.NCLR";

static char sMaleBluePalette[] = "sis1703_blue_m.NCLR";

static char sFemaleGrayPalette[] = "sis1788_gray_f.NCLR";

const char *gFacePalettes[] = {sMaleWhitePalette,    sMalePinkPalette,     sMaleYellowPalette,   sMaleBluePalette,
                               sMalePurplePalette,   sMaleOrangePalette,   sMaleBrownPalette,    sMaleGreenPalette,
                               sFemaleWhitePalette,  sFemalePinkPalette,   sFemaleYellowPalette, sFemaleBluePalette,
                               sFemalePurplePalette, sFemaleOrangePalette, sFemaleBrownPalette,  sFemaleGreenPalette,
                               sMaleGrayPalette,     sFemaleGrayPalette};

// Fake match: without this array the shared tables are not in a group with the local ones. The linker drops it.
extern const void *const gJobDataTables[] = {
    gEquipmentIcons, data_020c4c98, gCardSlotSequences, gConsumptionIcons, gFacePalettes, gSundriesIcons,
    gMapCategories,  gCardArtIds,   gEventItemIcons,    gMapNameMessages,  gSkillIcons,
};

// Fake match: the dual-wield loop advances by one row and keeps the two column offsets in registers.
#pragma push
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
bool JobData::SetWeaponAppearance(s32 job, ItemType left, s32 id, ItemType right, CharacterAppearance *appearance) {
    s32 leftValue;
    s32 rightValue;
    u32 i;
    bool changed   = false;
    bool alternate = (u32) job / 17 != 0;
    if (!appearance) {
        return false;
    }
    appearance->mWeapon = appearance->mShield = 0xffff;

    s32 baseJob = job % 17;
    if (left != ITEM_SHIELD && baseJob == 12) {
        if (left >= ITEM_KNIFE && left <= ITEM_BOOK && right >= ITEM_KNIFE && right <= ITEM_BOOK) {
            s32 leftIndex       = left - ITEM_KNIFE;
            s32 rightIndex      = right - ITEM_KNIFE;
            const u16(*row)[12] = sDualWield;
            for (i = 0; i < 6; ++i, ++row) {
                leftValue  = (*row)[leftIndex];
                rightValue = (*row)[rightIndex];
                if (leftValue != 0xffff && leftValue == rightValue) {
                    if (alternate) {
                        leftValue += 56;
                    }
                    appearance->mShield = 0xffff;
                    appearance->mWeapon = leftValue;
                    changed             = true;
                    break;
                }
            }
        } else if (left >= ITEM_KNIFE && left <= ITEM_BOOK) {
            s32 weapon          = left - ITEM_KNIFE;
            appearance->mWeapon = alternate ? sWeapons[baseJob][weapon] + 56 : sWeapons[baseJob][weapon];
            changed             = true;
        } else if (right >= ITEM_KNIFE && right <= ITEM_BOOK) {
            s32 weapon          = right - ITEM_KNIFE;
            appearance->mWeapon = alternate ? sWeapons[baseJob][weapon] + 56 : sWeapons[baseJob][weapon];
            changed             = true;
        }
    } else {
        if (left == ITEM_SHIELD) {
            s32 shield = (u32) id / 2;
            if (baseJob != 7 && baseJob != 14) {
                if (alternate) {
                    appearance->mShield = sShields[baseJob][shield] + 31;
                } else {
                    appearance->mShield = sShields[baseJob][shield];
                }
            }
            changed = true;
        }
        if (right >= ITEM_KNIFE && right <= ITEM_BOOK) {
            s32 weapon = right - ITEM_KNIFE;
            if (baseJob != 14) {
                if (alternate) {
                    appearance->mWeapon = sWeapons[baseJob][weapon] + 56;
                } else {
                    appearance->mWeapon = sWeapons[baseJob][weapon];
                }
            }
            changed = true;
        }
    }
    if (baseJob == 12 && right == ITEM_TYPE_COUNT) {
        right = left;
    }
    switch (right) {
        case ITEM_KNIFE:
        case ITEM_1H_SWORD:
        case ITEM_2H_SWORD:
        case ITEM_1H_AX:
        case ITEM_2H_AX:
        case ITEM_KATAR:
            appearance->mWeaponType = 1;
            break;
        case ITEM_1H_SPEAR:
        case ITEM_2H_SPEAR:
            appearance->mWeaponType = 3;
            break;
        case ITEM_CLUB:
        case ITEM_ROD:
        case ITEM_BOOK:
            appearance->mWeaponType = 2;
            break;
        case ITEM_BOW:
            appearance->mWeaponType = 4;
            break;
        default:
            appearance->mWeaponType = 0;
            break;
    }
    return changed;
}
#pragma pop

s32 JobData::GetHeadgear(s32 itemId) {
    return sHeadgear[(u32) itemId / 2];
}

s32 JobData::GetSkillId(s32 job, s32 index) {
    switch (job) {
        case 0:
            return sNoviceSkills[index];
        case 1:
        case 8:
            return sSwordsmanSkills[index];
        case 2:
        case 9:
            return sMageSkills[index];
        case 3:
        case 10:
            return sArcherSkills[index];
        case 4:
        case 11:
            return sAcolyteSkills[index];
        case 5:
        case 12:
            return sThiefSkills[index];
        case 6:
        case 13:
            return sMerchantSkills[index];
        case 7:
        case 14:
            return sTaekwonSkills[index];
        case 15:
            return sShamanSkills[index];
        case 16:
            return sDarkKnightSkills[index];
        default:
            return 255;
    }
}

s32 JobData::GetSkillCount(s32 job) {
    switch (job) {
        case 0:
            return 2;
        case 1:
            return 8;
        case 8:
            return 20;
        case 2:
            return 11;
        case 9:
            return 22;
        case 3:
            return 7;
        case 10:
            return 22;
        case 4:
            return 11;
        case 11:
            return 25;
        case 5:
            return 7;
        case 12:
            return 17;
        case 6:
            return 6;
        case 13:
            return 18;
        case 7:
            return 9;
        case 14:
            return 23;
        case 15:
            return 15;
        case 16:
            return 15;
        default:
            return 0;
    }
}

s32 JobData::GetSkillIndex(s32 job, s32 skillId) {
    s32 i;
    switch (job) {
        case 0: {
            s32 count = 2;
            for (i = 0; i < count; ++i) {
                if (sNoviceSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 1:
        case 8: {
            s32 count = job == 1 ? 8 : 20;
            for (i = 0; i < count; ++i) {
                if (sSwordsmanSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 2:
        case 9: {
            s32 count = job == 2 ? 11 : 22;
            for (i = 0; i < count; ++i) {
                if (sMageSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 3:
        case 10: {
            s32 count = job == 3 ? 7 : 22;
            for (i = 0; i < count; ++i) {
                if (sArcherSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 4:
        case 11: {
            s32 count = job == 4 ? 11 : 25;
            for (i = 0; i < count; ++i) {
                if (sAcolyteSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 5:
        case 12: {
            s32 count = job == 5 ? 7 : 17;
            for (i = 0; i < count; ++i) {
                if (sThiefSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 6:
        case 13: {
            s32 count = job == 6 ? 6 : 18;
            for (i = 0; i < count; ++i) {
                if (sMerchantSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 7:
        case 14: {
            s32 count = job == 7 ? 9 : 23;
            for (i = 0; i < count; ++i) {
                if (sTaekwonSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 15: {
            s32 count = 15;
            for (i = 0; i < count; ++i) {
                if (sShamanSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        case 16: {
            s32 count = 15;
            for (i = 0; i < count; ++i) {
                if (sDarkKnightSkills[i] == skillId) {
                    return i;
                }
            }
            break;
        }
        default:
            return 255;
    }
    return 255;
}
s32 JobData::GetSkillMessage(s32 skillId) {
    return skillId + 8;
}
s32 JobData::GetSkillDetailMessage(s32 skillId) {
    return skillId + 192;
}
