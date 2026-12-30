#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cAction.hpp"
#include "Character/cChrParam.hpp"
#include "Character/cEnemyData.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Item/Inventory.hpp"
#include "Map/FieldController.hpp"
#include "Map/FieldCursor.hpp"
#include "Menu/MenuManager.hpp"
#include "Network/Network.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillData.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include <string.h>

#pragma thumb on

struct MotionEffects {
    /* 00 */ const cCharacter::MotionEffect *common;
    /* 04 */ const cCharacter::MotionEffect *first;
    /* 08 */ const cCharacter::MotionEffect *second;
    /* 0C */ u8 commonCount;
    /* 0D */ u8 firstCount;
    /* 0E */ u8 secondCount;
    /* 10 */
};

struct MotionSet {
    /* 00 */ const cCharacter::MotionCommand *commands[19];
    /* 4C */ u8 counts[19];
    /* 60 */
};

// The two suffixes select directions 0 and 1, or 2 and 3.
struct MotionSequences {
    /* 00 */ u16 values[19];
    /* 26 */
};

static const cCharacter::ShadowSize sShadowSize = {0xD80, 0xB40};

static const u8 sAttackCounts[12] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

// Each list is indexed by the motion set and the motion within that set.
static const cCharacter::MotionCommand sCommands0_4[]  = {{4, 14}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands11_3[] = {{4, 14}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands5_3[]  = {{5}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands3_3[]  = {{4, 22}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands9_3[]  = {{4, 32}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands1_3[]  = {{4, 20}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands6_3[]  = {{4, 32}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands7_3[]  = {{4, 6}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands1_4[]  = {{4, 20}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands3_4[]  = {{4, 22}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands8_3[]  = {{4, 32}, {8}, {35, 0, {0x200}}, {0}};
static const cCharacter::MotionCommand sCommands2_3[]  = {{4, 20}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands0_3[]  = {{4, 14}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands2_4[]  = {{4, 20}, {8}, {9}, {0}};
static const cCharacter::MotionCommand sCommands10_3[] = {{4, 32}, {12}, {4, 52}, {8}, {0}};
static const cCharacter::MotionCommand sCommands4_5[]  = {{6, 1},  {8, 1},        {12, 1}, {13, 1, {0x101}},
                                                          {15, 1}, {9, 1, {0x1}}, {0}};
static const cCharacter::MotionCommand sCommands4_4[]  = {{6, 1}, {8}, {12}, {13, 0, {0x100}}, {15}, {9, 0, {0x1}}, {0}};

static const AttackData sAttack4 = {0, 0,  448, -89478485, 89478485, 256, {0, 384, 0}, {0, 0, 320}, 384, 0,
                                    0, 20, 0,   0,         20,       0,   0x6,         0,           32,  -64};
static const AttackData sAttack5 = {
    0, 0, 1120, -14913082, 14913081, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x41, 0, 0, 0};
static const AttackData sAttack6 = {
    0, 0, 1600, -29826163, 29826162, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x41, 0, 0, 0};
static const AttackData sAttack7 = {
    0, 0, 960, -14913082, 14913081, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x41, 0, 0, 0};
static const AttackData sAttack8  = {0, 1920, 2080, -22369623, 22369621, 960, {0, 384, -1920}, {0, 0, 80}, 0, 67108864,
                                     0, 0,    0,    0,         30,       0,   0x20041,         0,          0, 16};
static const AttackData sAttack9  = {0, 0, 2400, -67108865, 67108864, 448, {0, 192, 128}, {0, 0, 0}, 0, 89478485,
                                     0, 0, 0,    0,         10,       0,   0x41,          0,         0, 0};
static const AttackData sAttack10 = {0, 0, 1280, -133472074, 133472074, 960, {0, 0, 3200}, {0, 0, 0}, 0, 266944148,
                                     0, 0, 0,    0,          30,        0,   0x41,         0,         0, 0};
static const AttackData sAttack0  = {
    0, 0, 1120, -14913081, 14913081, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x42, 0, 0, 0};
static const AttackData sAttack11 = {
    0, 0, 1920, -59652324, 59652324, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x41, 0, 0, 0};
static const AttackData sAttack1 = {
    0, 0, 1280, -14913081, 14913081, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x42, 0, 0, 0};
static const AttackData sAttack2 = {
    0, 0, 1280, -14913081, 14913081, 448, {-128, 192, 128}, {0, 0, 0}, 0, 89478485, 0, 0, 0, 0, 10, 0, 0x42, 0, 0, 0};
static const AttackData sAttack3 = {0, 0,  448, -89478485, 89478485, 256, {0, 384, 0}, {0, 0, 320}, 384, 0,
                                    0, 40, 0,   0,         10,       0,   0x2,         0,           32,  -64};

static const cCharacter::MotionEffect sMotionEffects4[] = {
    {{EffectParams::Particle, 0, 34, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 8}, {0, 640, 256}},
    {{EffectParams::Particle, 0, 5, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
};
static const cCharacter::MotionEffect sMotionEffects3[] = {
    {{EffectParams::Particle, 0, 5, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 640, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
};
static const cCharacter::MotionEffect sMotionEffects5[] = {
    {{EffectParams::Particle, 0, 6, GX_RGB(31, 31, 31), 0xf555, 0xeaaa, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 0}, {128, -128, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
};
static const cCharacter::MotionEffect sMotionEffects6[] = {
    {{EffectParams::Cell3D, 62, 0, GX_RGB(31, 31, 31), 0xf555, 0xeaaa, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 0}, {128, -128, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
};
static const cCharacter::MotionEffect sMotionEffects7[] = {
    {{EffectParams::Particle, 0, 6, GX_RGB(31, 31, 31), 0xf555, 0xeaaa, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 0}, {128, -128, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
};
static const cCharacter::MotionEffect sMotionEffects9[] = {
    {{EffectParams::Particle, 0, 21, GX_RGB(31, 31, 31), 0, 0, 0, FX32_CONST(1.5), 0, FX32_ONE, 31, 0, 64}, {128, -128, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
};
static const cCharacter::MotionEffect sMotionEffects10[] = {
    {{EffectParams::Particle, 0, 22, GX_RGB(31, 31, 31), 0, 0, 0, FX32_CONST(1.7), 0, FX32_ONE, 31, 0, 64}, {0, 0, 3200}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 480, 0}},
};
static const cCharacter::MotionEffect sMotionEffects0[] = {
    {{EffectParams::Particle, 0, 6, GX_RGB(31, 31, 31), 0xf555, 0xeaaa, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 0}, {128, -128, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 640, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
};
static const cCharacter::MotionEffect sMotionEffects11[] = {
    {{EffectParams::Particle, 0, 6, GX_RGB(31, 31, 31), 0xf555, 0xeaaa, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 0}, {128, -128, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 640, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
};
static const cCharacter::MotionEffect sMotionEffects1[] = {
    {{EffectParams::Particle, 0, 4, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 640, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
};
static const cCharacter::MotionEffect sMotionEffects2[] = {
    {{EffectParams::Particle, 0, 6, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, -1600}},
    {{EffectParams::Particle, 0, 8, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 640, 0}},
    {{EffectParams::Particle, 0, 7, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 640, FX32_ONE, 31, 0, 0}, {0, 0, 0}},
};
static const cCharacter::MotionEffect sMotionEffects8[] = {
    {{EffectParams::Particle, 0, 20, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 64}, {0, 0, 0}},
    {{EffectParams::Particle, 0, 20, GX_RGB(31, 31, 31), 0, 0x8000, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 64}, {0, 0, 0}},
    {{EffectParams::Particle, 0, 19, GX_RGB(31, 31, 31), 0, 0, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 64}, {0, 0, 0}},
    {{EffectParams::Particle, 0, 19, GX_RGB(31, 31, 31), 0, 0x8000, 0, FX32_ONE, 0, FX32_ONE, 31, 0, 64}, {0, 0, 0}},
};

static const cCharacter::Size sCharacterSizes[6] = {{448, 1472}, {384, 1472}, {448, 1472},
                                                    {576, 1472}, {768, 1472}, {400, 1472}};
static const AttackData *const sAttacks[12]      = {&sAttack0, &sAttack1, &sAttack2, &sAttack3, &sAttack4,  &sAttack5,
                                                    &sAttack6, &sAttack7, &sAttack8, &sAttack9, &sAttack10, &sAttack11};

static const MotionEffects sEffects[12] = {
    {sMotionEffects0, NULL, NULL, 3, 0, 0}, {sMotionEffects1, NULL, NULL, 3, 0, 0},  {sMotionEffects2, NULL, NULL, 3, 0, 0},
    {sMotionEffects3, NULL, NULL, 3, 0, 0}, {sMotionEffects4, NULL, NULL, 2, 0, 0},  {sMotionEffects5, NULL, NULL, 3, 0, 0},
    {sMotionEffects6, NULL, NULL, 3, 0, 0}, {sMotionEffects7, NULL, NULL, 3, 0, 0},  {sMotionEffects8, NULL, NULL, 4, 0, 0},
    {sMotionEffects9, NULL, NULL, 3, 0, 0}, {sMotionEffects10, NULL, NULL, 3, 0, 0}, {sMotionEffects11, NULL, NULL, 3, 0, 0},
};

static const MotionSet sMotionSets[12] = {
    {{NULL, NULL, NULL, sCommands0_3, sCommands0_4}, {0, 0, 0, 4, 4}},
    {{NULL, NULL, NULL, sCommands1_3, sCommands1_4}, {0, 0, 0, 4, 4}},
    {{NULL, NULL, NULL, sCommands2_3, sCommands2_4}, {0, 0, 0, 4, 4}},
    {{NULL, NULL, NULL, sCommands3_3, sCommands3_4}, {0, 0, 0, 4, 4}},
    {{NULL, NULL, NULL, NULL, sCommands4_4, sCommands4_5}, {0, 0, 0, 0, 7, 7}},
    {{NULL, NULL, NULL, sCommands5_3}, {0, 0, 0, 4}},
    {{NULL, NULL, NULL, sCommands6_3}, {0, 0, 0, 4}},
    {{NULL, NULL, NULL, sCommands7_3}, {0, 0, 0, 4}},
    {{NULL, NULL, NULL, sCommands8_3}, {0, 0, 0, 4}},
    {{NULL, NULL, NULL, sCommands9_3}, {0, 0, 0, 4}},
    {{NULL, NULL, NULL, sCommands10_3}, {0, 0, 0, 5}},
    {{NULL, NULL, NULL, sCommands11_3}, {0, 0, 0, 4}},
};

static const MotionSequences sEnemy83Seq23 = {{0xFFFF, 1, 3, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 5, 7, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sPlayerSeq01  = {
    {1, 0, 0, 1, 2, 0xFFFF, 3, 4, 5, 2, 12, 13, 14, 15, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemySeq01  = {{2, 0xFFFF, 0, 4, 0xFFFF, 0xFFFF, 0xFFFF, 6, 8, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
                                              0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sPlayerSeq23 = {
    {4, 3, 6, 7, 8, 0xFFFF, 9, 10, 5, 5, 16, 17, 18, 19, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy36Seq23 = {{0xFFFF, 0xFFFF, 1, 3, 0xFFFF, 0xFFFF, 0xFFFF, 5, 7, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sNpc6Seq01    = {
    {1, 0, 0xFFFF, 10, 11, 0xFFFF, 8, 0xFFFF, 6, 2, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 12, 13, 14, 15, 16}};
static const MotionSequences sEnemy81Seq23 = {
    {13, 12, 5, 6, 0xFFFF, 0xFFFF, 7, 8, 9, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy79Seq01 = {
    {1, 0, 2, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 3, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 5, 6, 7, 0xFFFF, 0xFFFF}};
static const MotionSequences sNpc6Seq23    = {{4, 3, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 9, 0xFFFF, 7, 5, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy80Seq23 = {
    {10, 0xFFFF, 9, 11, 12, 0xFFFF, 13, 14, 15, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 16, 17, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy84Seq01 = {{4, 0xFFFF, 0, 1, 2, 0xFFFF, 3, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sPackSeq01    = {
    {0xFFFF, 0xFFFF, 12, 13, 14, 0xFFFF, 15, 16, 17, 2, 24, 25, 26, 27, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy84Seq23 = {{9, 0xFFFF, 5, 6, 7, 0xFFFF, 8, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy80Seq01 = {
    {1, 0xFFFF, 0, 2, 3, 0xFFFF, 4, 5, 6, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 7, 8, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy83Seq01 = {{0xFFFF, 0, 2, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 4, 6, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy36Seq01 = {{0xFFFF, 0xFFFF, 0, 2, 0xFFFF, 0xFFFF, 0xFFFF, 4, 6, 0xFFFF, 0xFFFF, 0xFFFF,
                                               0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy81Seq01 = {
    {11, 10, 0, 1, 0xFFFF, 0xFFFF, 2, 3, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemySeq23 = {{3, 0xFFFF, 1, 5, 0xFFFF, 0xFFFF, 0xFFFF, 7, 9, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
                                             0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sPackSeq23  = {
    {0xFFFF, 0xFFFF, 18, 19, 20, 0xFFFF, 21, 22, 17, 5, 28, 29, 30, 31, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF}};
static const MotionSequences sEnemy79Seq23 = {
    {9, 8, 10, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 11, 12, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 5, 13, 14, 0xFFFF, 0xFFFF}};

const cCharacter::Size *cCharacter::GetSize(CharacterAppearance appearance) {
    return &sCharacterSizes[appearance.mSize];
}

const cCharacter::Size *cCharacter::GetSize() {
    return GetSize(mAppearance);
}

s32 cCharacter::vfunc_38() {
    return GetSize()->mRadius;
}

s32 cCharacter::vfunc_34() {
    if (mBits.mKnockedBack && mAppearance.mSize != 3 && mAppearance.mSize != 4) {
        return 0x240;
    }
    return GetSize()->mRadius;
}

s32 cCharacter::vfunc_3C() {
    return GetSize()->mHeight;
}

s32 cCharacter::vfunc_40() {
    return GetSize()->mHeight;
}

Cylinder cCharacter::GetCylinder() {
    fx32 offset = mFloatHeight;
    fx32 height = vfunc_40();
    height += offset;
    Cylinder cylinder = {GetPosition(), vfunc_34(), height};
    return cylinder;
}

cCharacter::cCharacter(u8 slot, CharacterAppearance appearance) :
    mAppearance(appearance),
    mId(slot) {
    mMotionFlags    = 0;
    mDirection      = 0;
    mGroundHeight   = 0;
    mMotionSet      = 5;
    mActive         = 0;
    mMotion         = MOTION_NONE;
    mManual         = 0;
    mTactics        = 6;
    mEventMoveState = 0;
    mUnk_3AC        = 0;
    mFlags          = 0;
    mUnk_41C        = 0;
    mUnk_418        = mUnk_41C;
    mCommands       = NULL;
    mCommandIndex   = 0;
    mCommandTime    = 0;
    mCommandFlags   = 0;
    mDeathDelay     = 0;
    mJob            = 0;
    mPerson         = 0;
    mTarget         = NULL;
    mSkillId        = 0xff;
    for (int i = 0; i < 6; i++) {
        mLoadedMotions[i] = 0;
    }
    mUnk_3D8.Set(0);
    mNpcMotionTime = 0;
    for (int i = 0; i < 10; ++i) {
        mDamageNumbers[i].mActive = false;
        mDamageNumbers[i].mType   = 0;
        mDamageNumbers[i].mStart.Set(0, 0, 0);
        mDamageNumbers[i].mPosition.Set(0, 0, 0);
        mDamageNumbers[i].mAmount   = 0;
        mDamageNumbers[i].mTime     = 0;
        mDamageNumbers[i].mEffectId = 0xff;
    }
    for (int i = 0; i < 4; ++i) {
        mAttacks[i].mId = 0xff;
    }
    for (int i = 0; i < 4; ++i) {
        mEffects[i].mId = 0xff;
    }
    mHitCooldown        = 0;
    mAttackDelay        = 0;
    mAttackTimer        = 0;
    mComboTime          = 0;
    mComboCount         = 0;
    mSpRegenTime        = 0;
    mHpRegenTime        = 0;
    mRegenMoving        = 0;
    mShadowSize.x       = 0xD80;
    mShadowSize.z       = 0xB40;
    mSkipFlags          = 0;
    mScriptFile[0]      = '\0';
    mSpeed              = FX32_ONE;
    mMoveSpeed          = FX32_ONE;
    mEventMoveSpeedRate = FX32_ONE;
    mMotionSpeed        = FX32_ONE;
    mEffectId           = 0xff;
    mEffectTimed        = 0;
    mEffectTime         = 0;
    mEffect2D           = 0;
    mFloatHeight        = 0;
    mScale.Set(FX32_ONE);
    mTargetAlpha              = 31;
    mStartAlpha               = 31;
    mAlphaDuration            = 0;
    mAlphaTime                = 0;
    mOverlapping              = 0;
    mStats.mConditions.mOwner = slot;
    memset(mName, 0, sizeof(mName));
    mEventSource  = 0;
    mEventAmount  = 0;
    mEventValue   = 0;
    mEventDelay   = 0;
    mEventPending = false;
    mAttackTiming = 0;
    mOffset.Set(0, 0, 0);
    mDrawOffset.Set(0, 0, 0);
}

cCharacter::~cCharacter() {
    if (mEffectId != 0xff) {
        ClearEffect();
    }
}

void cCharacter::vfunc_44(s32 arg) {
    cModelResourceManager::Create(43)->Acquire(0);
    mShadow.Init(43, 0, 0);
}

void cCharacter::vfunc_48() {
    u8 index = mShadow.mResourceIndex;
    if (index != 0xff) {
        s32 type = mShadow.mTypeIndex;
        mShadow.Reset();
        cModelResourceManager *manager = cModelResourceManager::Get(type);
        if (manager) {
            manager->Release(index);
        }
        if (manager && manager->CountLoaded() == 0) {
            cModelResourceManager::Delete(type);
        }
        mMotion = MOTION_NONE;
    }
}

void cCharacter::LoadParts(u16 id, s32 arg) {}
void cCharacter::UnloadParts(s32 arg) {}
void cCharacter::UploadTextures(s32 beginLoad) {}

void cCharacter::vfunc_58(s32 value) {
    mActive = value;
}

bool cCharacter::PlayMotion(s32 motion, fx32 rate) {
    if (mBits.mFixMotion) {
        return false;
    }
    cCondition *conditions = &mStats.mConditions;
    if (conditions->HasExclusive()) {
        BOOL dead = mStats.mSettings.mBits.mDead ? TRUE : FALSE;
        if (!dead) {
            return false;
        }
    }
    if (vfunc_5C(motion)) {
        vfunc_60(motion);
        bool changed = false;
        if (mMotion != motion) {
            mMotion = motion;
            mSkipFlags |= 2;
            changed = true;
            mSkipFlags |= 4;
        }
        vfunc_64();
        if (changed) {
            SetSpeed(rate);
        }
        return true;
    }
    return false;
}

bool cCharacter::vfunc_5C(s32 motion) {
    return true;
}

bool cCharacter::IsMotionLoaded(s32 motion, s32 part) {
    if (!cCharacter::vfunc_5C(motion)) {
        return false;
    }
    if (motion != mMotion && !(mLoadedMotions[part] & (1 << motion))) {
        return false;
    }
    return true;
}

void cCharacter::vfunc_60(s32 motion) {
    vfunc_AC(motion);
    for (u8 i = 0; i < 4; i++) {
        AttackSlot &slot = mAttacks[i];
        u8 id            = slot.mId;
        if (id != 0xff && (slot.mFlags & 1)) {
            AttackManager::GetInstance()->RemoveAttack(id);
        }
    }
    u8 id;
    for (u8 i = 0; i < 4; i++) {
        EffectSlot &slot = mEffects[i];
        id               = slot.mId;
        if (id != 0xff && (slot.mFlags & 1)) {
            EffectManager::GetInstance()->RemoveEffect(id);
        }
    }
}

void cCharacter::vfunc_64() {
    cVecFx32 &offset = mKnockback;
    cVecFx32 &other  = mMovement;
    switch (mMotion) {
        case MOTION_WALK:
            if (GetAppearance().mKind == CharacterAppearance::KIND_NPC) {
                ClearFlag(FLAG_NO_GRAVITY);
            }
            offset.z = 0x4D;
            break;
        case MOTION_HIT:
            offset.y = 0;
            if (!mBits.mKnockedBack) {
                offset.x = 0;
                offset.y = 0;
                offset.z = 0;
                other.x  = 0;
                other.y  = 0;
                other.z  = 0;
            }
            break;
        default:
            if (GetAppearance().mKind == CharacterAppearance::KIND_NPC) {
                SetFlag(FLAG_NO_GRAVITY);
            }
            offset.x = 0;
            offset.y = 0;
            offset.z = 0;
            other.x  = 0;
            other.y  = 0;
            other.z  = 0;
            break;
    }
}

u8 cCharacter::GetStandMotion() {
    return MOTION_NONE;
}
u8 cCharacter::GetWalkMotion() {
    return MOTION_NONE;
}
u8 cCharacter::vfunc_70() {
    return MOTION_NONE;
}

bool cCharacter::IsStanding() {
    bool result = true;
    if (mMotion != MOTION_BATTLE_STAND && mMotion != MOTION_STAND) {
        result = false;
    }
    return result;
}

bool cCharacter::IsWalking() {
    return mMotion == GetWalkMotion();
}
bool cCharacter::func_0204c074() {
    return mMotion == vfunc_70();
}

bool cCharacter::Stand() {
    u8 motion = GetStandMotion();
    if (motion != MOTION_NONE) {
        return PlayMotion(motion, FX32_ONE);
    }
    return false;
}

bool cCharacter::Walk() {
    u8 motion = GetWalkMotion();
    if (motion != MOTION_NONE) {
        PlayMotion(motion, FX32_ONE);
        return mSpeed != 0;
    }
    return false;
}

bool cCharacter::vfunc_7C(s32 motion) {
    if (motion != MOTION_NONE) {
        return PlayMotion(motion, mMotionSpeed);
    }
    return false;
}

bool cCharacter::HasMotionFlag(s32 index) {
    u8 flags = mMotionFlags;
    return (flags & (1 << index)) != 0;
}

void cCharacter::SetMotionFlag(s32 index, bool value) {
    u8 mask = 1 << index;
    if (value) {
        mMotionFlags |= mask;
    } else {
        mMotionFlags &= ~mask;
    }
}

bool cCharacter::HasNoGravity() {
    return mBits.mNoGravity ? true : false;
}
bool cCharacter::IsImmovable() {
    return mBits.mImmovable ? true : false;
}

void cCharacter::SetOverlapping(s32 index, bool value) {
    if (value) {
        mOverlapping |= 1 << index;
    } else {
        mOverlapping &= ~(1 << index);
    }
}

void cCharacter::SetDirection(u16 angle) {
    mDirection = angle;
}

const cCharacter::ShadowSize *cCharacter::vfunc_84() {
    return &sShadowSize;
}

void cCharacter::DrawShadow() {
    if (mBits.mShadowHidden) {
        return;
    }
    if (mShadow.mTypeIndex != 0xff) {
        cVecFx32 &position     = GetPosition();
        const ShadowSize *size = mBits.mCustomShadow ? &mShadowSize : vfunc_84();
        fx32 factor            = ((position.y - mGroundHeight) << 8) / 128 + FX32_ONE;
        fx32 x                 = factor > FX32_ONE ? FX_Div(size->x, factor) : size->x;
        fx32 z                 = factor > FX32_ONE ? FX_Div(size->z, factor) : size->z;
        if (x > 0 && z > 0) {
            cVecFx32 point;
            point.Set(position.x, mGroundHeight, position.z);
            MTX_MultVec43(&point, NNS_G3dGlbGetCameraMtx(), &point);
            point.y += 80;
            MTX_MultVec43(&point, NNS_G3dGlbGetInvV(), &point);
            mShadow.GetPosition() = point;
            MtxFx33 rotation;
            MTX_RotY33(&rotation, FX_SinIdx(mDirection), FX_CosIdx(mDirection));
            mShadow.mRotation = rotation;
            cVecFx32 &scale   = mShadow.mScale;
            scale.x           = x;
            scale.z           = z;
            mShadow.mAlpha    = GetAlpha();
            Renderer::GetInstance()->Add(&mShadow);
        }
    }
}

bool cCharacter::vfunc_88(fx32 elapsed) {
    return false;
}
void cCharacter::UpdateThink(fx32 elapsed) {}
u8 cCharacter::vfunc_90() {
    return 0;
}
bool cCharacter::vfunc_94() {
    return false;
}
bool cCharacter::vfunc_98() {
    return false;
}
void cCharacter::Tick(fx32 elapsed) {}
void cCharacter::TickPack(fx32 elapsed) {}
void cCharacter::Restart() {}
bool cCharacter::vfunc_A8(fx32 elapsed) {
    return false;
}
void cCharacter::SetSpeed(fx32 speed) {}

void cCharacter::vfunc_AC(s32 motion) {
    mCommands = NULL;
    if (!mBits.mNoCommands && mSkillId == 0xff) {
        if (motion == MOTION_ATTACK_2 && (mAppearance.mJob == 20 || mAppearance.mJob == 3)) {
            if (HasMotionFlag(0)) {
                mCommands = GetCommands(5);
            } else {
                mCommands = GetCommands(motion);
            }
        } else {
            mCommands = GetCommands(motion);
        }
    }
    mCommandIndex = 0;
    mCommandTime  = 0;
}

void cCharacter::vfunc_B0(fx32 elapsed) {
    if (mCommands && !mBits.mCommandsPaused) {
        if (mMotion == MOTION_ATTACK_1 || (u32) mMotion == MOTION_ATTACK_2) {
            mCommandTime += FX_MulInline(elapsed, mMotionSpeed);
        } else {
            mCommandTime += elapsed;
        }
        for (;;) {
            if (!RunMotionCommand(&mCommands[mCommandIndex])) {
                break;
            }
            ++mCommandIndex;
            mWaited = false;
        }
    }
}

static inline void SetEffectSlot(cCharacter::EffectSlot *effects, const cCharacter::MotionCommand *command, u8 id) {
    if (command->mArg1 != 0xff) {
        cCharacter::EffectSlot &slot = effects[command->mArg1];
        slot.mId                     = id;
        slot.mIndex                  = command->mArg2;
        slot.mAttack                 = 0xff;
        slot.mFlags                  = 0;
    }
}

bool cCharacter::RunMotionCommand(const MotionCommand *command) {
    bool advance = true;
    const AttackData *primary;
    const AttackData *secondary;
    switch (command->mCommand) {
        case 0:
            mCommands = NULL;
            return false;
        case 1:
            mRepeatCount = command->mArg1;
            mRepeatStart = mCommandIndex;
            break;
        case 2:
            if (--mRepeatCount) {
                mCommandIndex = mRepeatStart;
            }
            break;
        case 3:
            mCommandTime = 0;
            break;
        case 4: {
            fx32 duration = ((command->mArg2 << 8) + command->mArg1) << FX32_SHIFT;
            if (mCommandTime < duration) {
                return false;
            }
            if (command->mArg3) {
                mCommandTime -= duration;
            }
            break;
        }
        case 5: {
            fx32 duration = mAttackTiming;
            if (mCommandTime < duration) {
                return false;
            }
            if (command->mArg1) {
                mCommandTime -= duration;
            }
            break;
        }
        case 6:
            advance = !vfunc_98();
            if (command->mArg1 && !mWaited) {
                mWaited = true;
                return false;
            }
            return advance;
        case 7:
            Restart();
            break;
        case 8: {
            primary          = GetAttackData(command->mArg2);
            cVecFx32 &offset = static_cast<cCell3DCharacter *>(this)->GetCellOffset(0);
            cVecFx32 position(offset + GetPosition());
            position.y             = GetPosition().y;
            u16 angle              = mDirection;
            AttackManager *factory = AttackManager::GetInstance();
            cAttack *attack        = factory->CreateAttack(primary, position, angle, vfunc_94(), 1);
            if (attack) {
                attack->mSource = mId;
                attack->mMotion = mMotion;
                if (GetAppearance().mWeaponType == 4) {
                    u32 level = mAbilities.GetSkillLevel(43);
                    if (level != 0xff) {
                        --level;
                        attack->mExtraLifetime =
                            FX32_CONST(cSkillDatabase::GetInstance()->GetSkill(43)->GetLevel(level)->mValue2 * 5);
                    }
                }
                if (command->mArg1 < 4) {
                    AttackSlot &slot = mAttacks[command->mArg1];
                    slot.mId         = attack->mId;
                    slot.mIndex      = command->mArg2;
                    slot.mFlags      = 0;
                }
            }
            break;
        }
        case 12:
        case 16: {
            const MotionEffect *data = GetMotionEffect(command->mArg2);
            cVecFx32 offset(data->mOffset);
            if (vfunc_94()) {
                offset.x = -offset.x;
            }
            RotateY(offset, offset.x, offset.y, offset.z, mDirection);
            EffectParams params    = data->mParams;
            u16 angle              = mDirection;
            EffectManager *factory = EffectManager::GetInstance();
            u8 id                  = factory->CreateEffect(&params, GetPosition() + offset, 0, angle, vfunc_94(), false);
            SetEffectSlot(mEffects, command, id);
            break;
        }
        case 13: {
            EffectSlot &slot = mEffects[command->mArg1];
            slot.mAttack     = command->mArg2;
            if (command->mArg3) {
                slot.mFlags |= 2;
            }
            break;
        }
        case 9: {
            cAttack *attack = AttackManager::GetInstance()->GetAttack(mAttacks[command->mArg1].mId);
            if (attack) {
                attack->mHitEffect = &GetMotionEffect(command->mArg2)->mParams;
            }
            break;
        }
        case 10: {
            AttackSlot &slot = mAttacks[command->mArg1];
            slot.mFlags |= 1;
        } break;
        case 14: {
            EffectSlot &slot = mEffects[command->mArg1];
            slot.mFlags |= 1;
        } break;
        case 15: {
            EffectSlot &slot = mEffects[command->mArg1];
            slot.mFlags |= 4;
        } break;
        case 17: {
            EffectSlot &slot = mEffects[command->mArg1];
            if (slot.mId != 0xff) {
                EffectManager *manager = EffectManager::GetInstance();
                cEffect *effect        = manager->GetEffect(slot.mId);
                if (effect && effect->IsActive() && !effect->mRemove) {
                    return false;
                }
            }
            break;
        }
        case 11: {
            AttackSlot &slot = mAttacks[command->mArg1];
            if (slot.mId != 0xff) {
                AttackManager *manager = AttackManager::GetInstance();
                cAttack *attack        = manager->GetAttack(slot.mId);
                if (attack && attack->IsActive() && !attack->mRemove) {
                    return false;
                }
            }
            break;
        }
        case 18:
        case 19: {
            EffectSlot &slot       = mEffects[command->mArg3];
            EffectManager *manager = EffectManager::GetInstance();
            cEffect *effect        = manager->GetEffect(slot.mId);
            EffectParams params    = GetMotionEffect(command->mArg2)->mParams;
            bool mirror            = effect->mMirror;
            u16 y                  = effect->mRotationY;
            u16 x                  = effect->mRotationX;
            EffectManager *factory = EffectManager::GetInstance();
            u8 id                  = factory->CreateEffect(&params, effect->GetPosition(), x, y, mirror, false);
            SetEffectSlot(mEffects, command, id);
            break;
        }
        case 20:
            if (command->mArg1) {
                mKnockback.x = 0;
            }
            if (command->mArg2) {
                mKnockback.y = 0;
            }
            if (command->mArg3) {
                mKnockback.z = 0;
            }
            break;
        case 21: {
            EffectSlot &slot = mEffects[command->mArg1];
            slot.mFlags |= 8;
        } break;
        case 22: {
            const MotionEffect *data = GetMotionEffect(command->mArg2);
            cVecFx32 offset(data->mOffset);
            if (vfunc_94()) {
                offset.x = -offset.x;
            }
            RotateY(offset, offset.x, offset.y, offset.z, mDirection);
            AttackSlot &slot       = mAttacks[command->mArg3];
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *attack        = manager->GetAttack(slot.mId);
            EffectParams params    = data->mParams;
            bool mirror            = attack->mMirror ? true : false;
            u16 angle              = attack->mDirection;
            EffectManager *factory = EffectManager::GetInstance();
            u8 id                  = factory->CreateEffect(&params, attack->mOrigin + offset, 0, angle, mirror, false);
            SetEffectSlot(mEffects, command, id);
            break;
        }
        case 23: {
            AttackSlot &source     = mAttacks[command->mArg3];
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *first         = manager->GetAttack(source.mId);
            secondary              = GetAttackData(command->mArg2);
            u8 kind                = first->mKind;
            bool mirror            = first->mMirror ? true : false;
            u16 angle              = first->mDirection;
            AttackManager *factory = AttackManager::GetInstance();
            cAttack *attack        = factory->CreateAttack(secondary, first->GetPosition(), angle, mirror, kind);
            if (attack) {
                attack->mSource = mId;
                attack->mMotion = mMotion;
                if (command->mArg1 != 0xff) {
                    AttackSlot &slot = mAttacks[command->mArg1];
                    slot.mId         = attack->mId;
                    slot.mIndex      = command->mArg2;
                    slot.mFlags      = 0;
                }
            }
            break;
        }
        case 35: {
            u8 direction             = vfunc_90();
            const MotionEffect *data = GetMotionEffect(command->mArg2 + direction);
            cVecFx32 offset(data->mOffset);
            if (vfunc_94()) {
                offset.x = -offset.x;
            }
            RotateY(offset, offset.x, offset.y, offset.z, mDirection);
            bool mirror;
            switch (command->mArg3) {
                case 0:
                    mirror = false;
                    break;
                case 1:
                    mirror = vfunc_94();
                    break;
                case 2:
                    mirror = direction == 3 || direction == 1;
                    break;
                default:
                    mirror = vfunc_94();
                    break;
            }
            EffectParams params    = data->mParams;
            u16 angle              = mDirection;
            EffectManager *factory = EffectManager::GetInstance();
            u8 id                  = factory->CreateEffect(&params, GetPosition() + offset, 0, angle, mirror, false);
            SetEffectSlot(mEffects, command, id);
            break;
        }
        case 24:
            RemoveAttack(command->mArg1);
            break;
        case 26: {
            EffectSlot &slot = mEffects[command->mArg1];
            if (slot.mId != 0xff) {
                EffectManager *manager = EffectManager::GetInstance();
                manager->GetEffect(slot.mId)->SetLifetime(command->mArg2 << FX32_SHIFT);
                slot.mAttack = 0xff;
                slot.mFlags &= ~6;
            }
            break;
        }
        case 27: {
            AttackSlot &slot       = mAttacks[command->mArg1];
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *attack        = manager->GetAttack(slot.mId);
            if (attack) {
                attack->mHitAttack = GetAttackData(command->mArg2);
            }
            break;
        }
        case 28: {
            AttackSlot &slot       = mAttacks[command->mArg1];
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *attack        = manager->GetAttack(slot.mId);
            if (attack) {
                attack->mUnk_5C = command->mValue;
            }
            break;
        }
        case 32: {
            AttackSlot &slot       = mAttacks[command->mArg1];
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *attack        = manager->GetAttack(slot.mId);
            if (attack) {
                attack->mUnk_58 = command->mValue;
            }
            break;
        }
        case 33:
            SetSpeed(FX32_CONST(command->mArg1));
            break;
    }
    return true;
}

const AttackData *cCharacter::GetAttackData(u32 index) {
    if (index < sAttackCounts[mAppearance.mWeaponType]) {
        return &sAttacks[mAppearance.mWeaponType][index];
    }
    return NULL;
}

void cCharacter::RemoveAttack(u32 slot) {
    if (slot < 4) {
        u8 id = mAttacks[slot].mId;
        if (id < 32) {
            AttackManager::GetInstance()->RemoveAttack(id);
            mAttacks[slot].mId = 0xff;
        }
    }
}

void cCharacter::SetColor(GXRgb color) {}
GXRgb cCharacter::GetColor() {
    return GX_RGB(31, 31, 31);
}
void cCharacter::SetAlpha(u8 alpha) {}
u8 cCharacter::GetAlpha() {
    return 31;
}
void cCharacter::SetScale(const cVecFx32 &scale) {}

bool cCharacter::Revive(s32 hp, bool stand) {
    CharacterStats *stats = &mStats;
    if (!stats->mSettings.mBits.mDead) {
        return false;
    }
    stats->SetDead(false);
    stats->SetHp(hp);
    if (stand == true) {
        ClearFlag(FLAG_FIX_MOTION);
        Stand();
    }
    int category = gMapCategories[(u8) GetGameData()->mMapType];
    if (category == GameData::CATEGORY_FIELD || (u32) category == GameData::CATEGORY_DUNGEON) {
        ClearFlag(FLAG_HIDDEN);
        ClearFlag(FLAG_NO_CHARACTER_COLLISION);
        if (!(mStats.mSettings.mEnemyFlags & 0x20)) {
            ClearFlag(FLAG_SHADOW_HIDDEN);
        }
    }
    mEventMoveState = 0;
    if (mManual == 1) {
        cAction *action      = static_cast<cAction *>(this);
        action->mActionState = 4;
        action->SetManualAction(0);
        action->mCurrentAction = 0;
        action->mActionTimer   = FX32_CONST(30);
    }
    return true;
}

void cCharacter::QueueEvent(u8 source, s16 amount, s32 value, fx32 delay) {
    mEventSource  = source;
    mEventAmount  = amount;
    mEventValue   = value;
    mEventDelay   = delay;
    mEventPending = true;
}

void cCharacter::UpdateEvent(fx32 elapsed) {
    if (mEventPending) {
        if (mEventDelay <= 0) {
            if (mEventAmount < 0) {
                gCharacterManager->HitCharacter(mId, mEventSource, 0xff, 0, 1);
            } else {
                u8 sequence = 0;
                if (Multiplayer::IsActive()) {
                    Multiplayer *multi = Multiplayer::GetInstance();
                    sequence           = multi->GetEventSequence();
                    multi->AddEvent(mEventSource, mId, mEventValue, 0, mEventAmount, 0, 0, 0, 0, 0, 0);
                }
                u8 target        = mId;
                Network *network = Network::GetInstance();
                network->SendEvent(sequence, mEventSource, target, mEventValue, 0, mEventAmount, 0, 0, 0, 0, 0, 0);
            }
            mEventPending = false;
        }
        mEventDelay -= elapsed;
    }
}

bool cCharacter::Update(fx32 elapsed) {
    cCondition *conditions = &mStats.mConditions;
    CheckAttacks();
    UpdateEffects();
    vfunc_B0(elapsed);
    fx32 time = elapsed;
    if (mSkipAction) {
        mSkipFlags &= ~1;
        time -= FX32_ONE;
    }
    if (time > 0) {
        vfunc_88(time);
    }
    time = elapsed;
    if (mSkipMotion) {
        mSkipFlags &= ~2;
        time -= FX32_ONE;
    }
    if (time > 0) {
        vfunc_A8(time);
    }
    time = elapsed;
    if (mSkipTick) {
        mSkipFlags &= ~4;
        time -= FX32_ONE;
    }
    if (time > 0 && !conditions->HasExclusive()) {
        Tick(time);
    }
    TickPack(time);
    UpdateConditions(elapsed);
    UpdateEffect(elapsed);
    fx32 speed = mMoveSpeed;
    if (CAdvManager::GetInstance()->mScript->IsRunning() &&
        (GetGameData()->mMapType < GameData::MAP_TOWER_LOW || GetGameData()->mMapType > GameData::MAP_TOWER_LOBBY)) {
        u8 alpha;
        if (mAlphaDuration == 0) {
            alpha = mTargetAlpha;
        } else {
            fx32 step = FX_Div(FX32_CONST(mStartAlpha - mTargetAlpha), mAlphaDuration);
            alpha     = mStartAlpha - (u8) (FX_MulInline(step, mAlphaTime) >> FX32_SHIFT);
        }
        SetAlpha(alpha);
        if (mAlphaDuration <= mAlphaTime) {
            mAlphaTime = mAlphaDuration;
        } else {
            mAlphaTime += elapsed;
        }
        speed = FX_MulInline(speed, mEventMoveSpeedRate);
    } else {
        if (conditions->IsActive(cCondition::INCREASE_AGILITY)) {
            speed += FX_MulInline(speed, (conditions->GetValue2(cCondition::INCREASE_AGILITY) << FX32_SHIFT) / 100);
        }
        if (conditions->IsActive(cCondition::SPEED_UP)) {
            speed += FX_MulInline(speed, FX32_ONE / 10);
        }
        if (GetAppearance().mKind != CharacterAppearance::KIND_HUMAN_NPC && mAppearance.mUnitId >= 0 &&
            mAppearance.mUnitId <= 18) {
            Inventory *inventory = Inventory::GetInstance();
            int bonus            = inventory->GetEquipmentBonus(mAppearance.mUnitId, 94, false);
            if (bonus) {
                speed += (bonus << FX32_SHIFT) / 100;
            }
        }
        if (conditions->IsActive(cCondition::QUAGMIRE)) {
            speed = FX_MulInline(speed, ((100 - conditions->GetValue2(cCondition::QUAGMIRE)) << FX32_SHIFT) / 100);
        }
        if (conditions->IsActive(cCondition::GRIMTOOTH)) {
            speed = FX_Div(speed, FX32_CONST(2));
        }
        if (conditions->IsActive(cCondition::CURSE)) {
            speed = FX_Div(FX32_CONST(cChrParam::GetInstance()->mCurseSpeedRate), FX32_CONST(100));
        }
        if (mJob == 12) {
            u32 level = mAbilities.GetSkillLevel(91);
            if (level != 0xff) {
                --level;
                speed += FX32_CONST(cSkillDatabase::GetInstance()->GetSkill(91)->GetLevel(level)->mPower) / 100;
            }
        }
        if (conditions->IsActive(cCondition::ANKLE_SNARE)) {
            speed = 0;
        }
        if (conditions->IsActive(cCondition::NOVICE_ATTACK) && conditions->GetValue(cCondition::NOVICE_ATTACK)) {
            speed = 0;
        }
        if (conditions->IsActive(cCondition::STEALTH) && !conditions->GetValue(cCondition::STEALTH)) {
            speed = 0;
        }
    }
    if (mBits.mKnockedBack) {
        if (speed && mMotion == MOTION_HIT) {
            speed = FX32_ONE;
        } else {
            ClearFlag(FLAG_KNOCKED_BACK);
        }
    }
    mSpeed = speed;
    if (mHitCooldown > 0) {
        mHitCooldown -= elapsed;
    }
    if (!mStats.mSettings.mBits.mDead && mMotion != MOTION_ATTACK_1 && mMotion != MOTION_ATTACK_2) {
        fx32 step = elapsed;
        if (mAttackDelay >= mAttackTimer) {
            mAttackTimer += step;
        }
        mComboTime -= elapsed;
        if (mComboTime <= 0) {
            mComboCount = 0;
        }
    }
    return true;
}

void cCharacter::func_0204d338(u32 kind, s32 mask) {}

cCell3DCharacter::cCell3DCharacter(u8 slot, CharacterAppearance appearance) :
    cCharacter(slot, appearance) {
    mMotionLoop      = 0xff;
    mMotionLoopCount = 0;
    mUnk_1348        = 0xffff;
    for (int i = 0; i < 6; ++i) {
        mPartLoaded[i] = 0;
    }
}

cCell3DCharacter::~cCell3DCharacter() {}

u16 cCell3DCharacter::GetSequence(u32 kind, u32 id, u32 part, s32 dir, bool pack) {
    u16 result;
    u32 direction;
    u32 invalid = 0xffff;
    if (kind == invalid) {
        return invalid;
    }
    u32 mask   = mLoadedMotions[part];
    u32 motion = mMotion;
    if (!(mask & (1u << motion))) {
        return invalid;
    }
    direction = static_cast<u32>(dir);
    result    = 0;
    if (pack) {
        if (motion == MOTION_STAND) {
            if (direction <= 1) {
                result = 0;
            } else if (direction == 2 || direction == 3) {
                result = 3;
            } else if (direction == 4) {
                result = 10;
            } else if (direction == 5) {
                result = 6;
            } else {
                result = 8;
            }
        } else if (motion == MOTION_WALK) {
            if (direction <= 1) {
                result = 1;
            } else if (direction == 2 || direction == 3) {
                result = 4;
            } else if (direction == 4) {
                result = 11;
            } else if (direction == 5) {
                result = 7;
            } else {
                result = 9;
            }
        } else {
            if (direction <= 1) {
                MotionSequences sequences = sPackSeq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sPackSeq23;
                result                    = sequences.values[motion];
            }
        }
        return result;
    }
    if (GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ||
        GetAppearance().mKind == CharacterAppearance::KIND_HUMAN_NPC) {
        if (part <= 2) {
            if (direction <= 1) {
                MotionSequences sequences = sPlayerSeq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sPlayerSeq23;
                result                    = sequences.values[motion];
            }
        } else if (part == 3) {
            result = 0xffff;
            if (motion == MOTION_BATTLE_STAND) {
                if (mCells[0].mDirection <= 1) {
                    result = 0;
                } else {
                    result = 1;
                }
            }
        } else if (part == 4) {
            result = 0xffff;
            if (motion == MOTION_ATTACK_1 || motion == MOTION_ATTACK_2) {
                if (direction <= 1) {
                    result = 1;
                } else {
                    result = 3;
                }
            } else if (motion == MOTION_BATTLE_STAND) {
                if (direction <= 1) {
                    result = 0;
                } else {
                    result = 2;
                }
            }
        } else if (part == 5) {
            result = 0xffff;
            if (motion == MOTION_SKILL) {
                if (direction <= 1) {
                    result = 0;
                } else {
                    result = 1;
                }
            }
        }
    } else if (GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
        if (kind <= 5 || (kind >= 6 && kind <= 7)) {
            if (motion == MOTION_STAND) {
                result = 0;
            } else if (motion == MOTION_DEAD) {
                result = 1;
            }
        } else if (kind == 36) {
            if (direction <= 1) {
                MotionSequences sequences = sEnemy36Seq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemy36Seq23;
                result                    = sequences.values[motion];
            }
        } else if (kind == 81) {
            if (direction <= 1) {
                MotionSequences sequences = sEnemy81Seq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemy81Seq23;
                result                    = sequences.values[motion];
            }
        } else if (kind == 79) {
            if (direction <= 1) {
                MotionSequences sequences = sEnemy79Seq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemy79Seq23;
                result                    = sequences.values[motion];
            }
        } else if (kind == 80 || (kind == 60 && id == 5)) {
            if (direction <= 1) {
                MotionSequences sequences = sEnemy80Seq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemy80Seq23;
                result                    = sequences.values[motion];
            }
        } else if (kind == 84 || kind == 85) {
            if (direction <= 1) {
                MotionSequences sequences = sEnemy84Seq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemy84Seq23;
                result                    = sequences.values[motion];
            }
        } else if (kind == 83) {
            if (direction <= 1) {
                MotionSequences sequences = sEnemy83Seq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemy83Seq23;
                result                    = sequences.values[motion];
            }
        } else {
            if (direction <= 1) {
                MotionSequences sequences = sEnemySeq01;
                result                    = sequences.values[motion];
            } else if (direction == 2 || direction == 3) {
                MotionSequences sequences = sEnemySeq23;
                result                    = sequences.values[motion];
            }
        }
    } else if (GetAppearance().mKind == CharacterAppearance::KIND_NPC) {
        switch (id) {
            case 0: {
                if (direction <= 1) {
                    result = 0;
                } else {
                    result = 1;
                }
            } break;
            case 1:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 2;
                    }
                } else if (motion == 14) {
                    if (direction <= 1) {
                        result = 1;
                    } else {
                        result = 3;
                    }
                }
                break;
            case 2:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 1;
                    }
                } else if (motion == 14) {
                    if (direction <= 1) {
                        result = 2;
                    } else {
                        result = 3;
                    }
                } else if (motion == 15) {
                    if (direction <= 1) {
                        result = 4;
                    } else {
                        result = 5;
                    }
                }
                break;
            case 3:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 1;
                    }
                } else if (motion == MOTION_WALK) {
                    if (direction <= 1) {
                        result = 2;
                    } else {
                        result = 3;
                    }
                } else if (motion == MOTION_ATTACK_1) {
                    if (direction <= 1) {
                        result = 4;
                    } else {
                        result = 5;
                    }
                } else if (motion == MOTION_HIT) {
                    if (direction <= 1) {
                        result = 6;
                    } else {
                        result = 7;
                    }
                }
                break;
            case 4:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 2;
                    }
                } else if (motion == MOTION_WALK) {
                    if (direction <= 1) {
                        result = 1;
                    } else {
                        result = 3;
                    }
                }
                break;
            case 5:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 1;
                    }
                } else if (motion == MOTION_DEAD) {
                    if (direction <= 1) {
                        result = 2;
                    } else {
                        result = 3;
                    }
                }
                break;
            case 6:
                if (direction <= 1) {
                    MotionSequences sequences = sNpc6Seq01;
                    result                    = sequences.values[motion];
                } else if (direction == 2 || direction == 3) {
                    MotionSequences sequences = sNpc6Seq23;
                    result                    = sequences.values[motion];
                }
                break;
            case 7:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 2;
                    }
                } else if (motion == MOTION_WALK) {
                    if (direction <= 1) {
                        result = 1;
                    } else {
                        result = 3;
                    }
                } else if (motion == MOTION_SKILL) {
                    if (direction <= 1) {
                        result = 4;
                    } else {
                        result = 5;
                    }
                }
                break;
            case 8:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 2;
                    }
                } else if (motion == MOTION_WALK) {
                    if (direction <= 1) {
                        result = 1;
                    } else {
                        result = 3;
                    }
                } else if (motion == MOTION_BATTLE_STAND) {
                    if (direction <= 1) {
                        result = 4;
                    } else {
                        result = 5;
                    }
                }
                break;
            case 9:
                if (motion == MOTION_STAND) {
                    if (direction <= 1) {
                        result = 0;
                    } else {
                        result = 4;
                    }
                } else if (motion == MOTION_WALK) {
                    if (direction <= 1) {
                        result = 1;
                    } else {
                        result = 5;
                    }
                } else if (motion == MOTION_ATTACK_1) {
                    if (direction <= 1) {
                        result = 3;
                    } else {
                        result = 7;
                    }
                } else if (motion == MOTION_BATTLE_STAND) {
                    if (direction <= 1) {
                        result = 2;
                    } else {
                        result = 6;
                    }
                }
                break;
        }
    }
    return result;
}

s32 cCell3DCharacter::GetBank(u32 kind, bool pack) {
    if (kind == 0xffff) {
        return -1;
    }
    u16 bank = 0;
    if (pack) {
        return bank;
    }
    if ((GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ||
         GetAppearance().mKind == CharacterAppearance::KIND_HUMAN_NPC) &&
        mMotion != MOTION_STAND && mMotion != 9 && mMotion != MOTION_WALK) {
        bank = 1;
    }
    return bank;
}

void cCell3DCharacter::vfunc_44(s32 arg) {
    u32 mode = arg;
    u32 masks[6];
    switch (mode) {
        case 0:
            for (int i = 0; i < 6; i++) {
                masks[i] = GetMotionMask0();
            }
            break;
        case 1:
            for (int i = 0; i < 6; i++) {
                masks[i] = GetMotionMask1();
            }
            break;
        case 2:
            for (int i = 0; i < 6; i++) {
                masks[i] = GetMotionMask2();
            }
            break;
        case 3:
            for (int i = 0; i < 6; i++) {
                masks[i] = GetMotionMask3();
            }
            break;
        default:
            for (int i = 0; i < 6; i++) {
                masks[i] = 0;
            }
            break;
    }
    const CharacterAppearance &appearance = GetAppearance();
    u32 parts[6];
    if (appearance.mKind == CharacterAppearance::KIND_PLAYER || appearance.mKind == CharacterAppearance::KIND_HUMAN_NPC) {
        parts[0] = appearance.mJob;
        parts[1] = appearance.mHead;
        parts[2] = appearance.mHeadgear;
        parts[3] = appearance.mShield;
        parts[4] = appearance.mWeapon;
        if (appearance.mJob == 13) {
            parts[5] = 112;
        } else if (appearance.mJob == 30) {
            parts[5] = 113;
        } else {
            parts[5] = 0xffff;
        }
        mJob = appearance.mJob % 17;
    } else if (appearance.mKind == CharacterAppearance::KIND_ENEMY) {
        parts[0] = appearance.mJob;
        parts[1] = 0xffff;
        parts[2] = 0xffff;
        parts[3] = 0xffff;
        parts[4] = 0xffff;
        parts[5] = 0xffff;
        if (parts[0] == 80) {
            parts[5] = 60;
        }
    } else if (appearance.mKind == CharacterAppearance::KIND_NPC) {
        parts[0] = appearance.mJob;
        parts[1] = 0xffff;
        parts[2] = 0xffff;
        parts[3] = 0xffff;
        parts[4] = 0xffff;
        parts[5] = 0xffff;
    }
    if (mMotionSet == 5) {
        cCharacter::vfunc_44(arg);
        for (int i = 0; i < 6; ++i) {
            if (parts[i] != 0xffff) {
                mCells[i].LoadPalette(GetAppearance().mKind, parts[i], i, appearance.mPalette);
            }
        }
    } else {
        for (int i = 0; i < 6; ++i) {
            if (parts[i] != 0xffff) {
                mCells[i].FreeFiles();
                mCells[i].FreeTexture();
            }
        }
    }
    for (int i = 0; i < 6; ++i) {
        if (parts[i] != 0xffff) {
            u32 requested = ~mLoadedMotions[i] & masks[i];
            u32 texture   = 0;
            if (requested) {
                requested = MotionMask(GetAppearance().mKind, parts[i], mJob, i, arg, requested, &texture);
            }
            masks[i]    = requested | (mLoadedMotions[i] & masks[i]);
            u32 variant = 0;
            if (appearance.mJob >= 17) {
                variant = 1;
            }
            bool pack = false;
            u16 localId;
            if (GetGameData()->mLoadUnitExtra && CAdvManager::GetInstance()->mScript->IsRunning()) {
                pack = true;
            }
            localId = 0;
            if (Multiplayer::GetInstance()) {
                localId = Multiplayer::GetInstance()->GetLocalId();
            }
            if (mId == localId && GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
                pack = true;
            }
            if (pack && (u32) i <= 2) {
                mCells[i].LoadPack(parts[i], i, mJob, variant);
            } else if ((u32) (i - 1) <= 1) {
                if (mode <= 2) {
                    mCells[i].LoadFiles(GetAppearance().mKind, parts[i], i, 0, mJob, variant);
                }
                if ((u32) (arg - 1) <= 1) {
                    mCells[i].LoadFiles(GetAppearance().mKind, parts[i], i, 1, mJob, variant);
                }
            } else {
                mCells[i].LoadFiles(GetAppearance().mKind, parts[i], i, 0, 0, 0);
                if (appearance.mKind != CharacterAppearance::KIND_ENEMY && ((u32) (arg - 1) <= 1)) {
                    mCells[i].LoadFiles(GetAppearance().mKind, parts[i], i, 1, 0, 0);
                }
            }
            if (mode == 3) {
                mCells[i].AllocateTexture(parts[i], texture, appearance.mJob, appearance.mPalette);
            } else {
                mCells[i].AllocateTexture(parts[i], i, appearance.mJob, appearance.mPalette);
            }
            mPartLoaded[i]    = 1;
            mLoadedMotions[i] = masks[i];
        } else {
            mPartLoaded[i] = 0;
        }
    }
    mMotionSet = mode;
}

u32 cCell3DCharacter::MotionMask(u32 kind, u32 id, u32 job, u32 part, s32 mode, u32 requested, u32 *texture) {
    u32 result = 0;
    u32 mask   = 0;
    *texture   = part;
    switch (kind) {
        case 0:
        case 3:
            if (part <= 2) {
                mask = job == 7 || job == 14 ? 0x3fdf : 0x3df;
            } else if (part == 3) {
                mask = 4;
            } else if (part == 5) {
                mask = 0x40;
            } else if (part == 4) {
                bool alternate = false;
                switch (id) {
                    case 1:
                    case 8:
                    case 12:
                    case 14:
                    case 15:
                    case 19:
                    case 20:
                    case 22:
                    case 23:
                    case 27:
                    case 30:
                    case 33:
                    case 36:
                    case 40:
                    case 41:
                    case 42:
                    case 43:
                    case 44:
                    case 45:
                    case 46:
                    case 47:
                    case 49:
                    case 50:
                    case 57:
                    case 64:
                    case 67:
                    case 70:
                    case 71:
                    case 75:
                    case 76:
                    case 78:
                    case 79:
                    case 83:
                    case 86:
                    case 89:
                    case 92:
                    case 96:
                    case 97:
                    case 98:
                    case 99:
                    case 100:
                    case 101:
                    case 102:
                    case 103:
                    case 105:
                    case 106:
                        alternate = true;
                        break;
                }
                if (!alternate) {
                    mask = 0xc;
                } else {
                    mask = 0x14;
                }
            }
            break;
        case 1:
            if (id <= 5 || (id >= 6 && id <= 7)) {
                mask = 0x104;
            } else if (id == 36) {
                mask = 0x18c;
            } else if (id == 81) {
                mask = 0x1cf;
            } else if (id == 79) {
                mask = 0x1c187;
            } else if (id == 80 || (id == 60 && part == 5)) {
                mask = 0xc1dd;
            } else if (id == 84 || id == 85) {
                mask = 0x5d;
            } else if (id == 83) {
                mask = 0x186;
            } else {
                mask = 0x18d;
            }
            break;
        case 2:
            switch (id) {
                case 18:
                case 19:
                case 20:
                case 21:
                case 22:
                case 29:
                case 31:
                case 39:
                case 45:
                case 58:
                case 69:
                case 70:
                case 80:
                    mask     = 0x4002;
                    *texture = 1;
                    break;
                case 71:
                case 72:
                case 73:
                case 74:
                    mask     = 0xc002;
                    *texture = 2;
                    break;
                case 36:
                    mask     = 0x8b;
                    *texture = 3;
                    break;
                case 41:
                case 46:
                case 47:
                case 48:
                case 50:
                case 53:
                case 54:
                case 55:
                case 56:
                case 57:
                case 61:
                case 62:
                    mask     = 0x3;
                    *texture = 4;
                    break;
                case 51:
                case 68:
                    mask     = 0x102;
                    *texture = 5;
                    break;
                case 66:
                    mask     = 0x7c35b;
                    *texture = 6;
                    break;
                case 67:
                    mask     = 0x43;
                    *texture = 7;
                    break;
                case 59:
                case 60:
                    mask     = 0x7;
                    *texture = 8;
                    break;
                case 76:
                    mask     = 0xf;
                    *texture = 9;
                    break;
                default:
                    mask     = 2;
                    *texture = 0;
                    break;
            }
            break;
    }
    for (int i = 0; i < 19; i++) {
        u32 bit = 1 << i;
        if ((requested & bit) && (mask & bit)) {
            result |= bit;
        }
    }
    return result;
}

void cCell3DCharacter::vfunc_48() {
    if (mMotionSet != 5) {
        mMotionSet = 5;
        for (int i = 0; i < 6; ++i) {
            u32 kind = mCells[i].mKind;
            mCells[i].FreeTexture();
            if (kind != 0xffff) {
                mCells[i].FreeFiles();
                mLoadedMotions[i] = 0;
            }
        }
        cCharacter::vfunc_48();
    }
}

void cCell3DCharacter::UploadTextures(s32 beginLoad) {
    if (beginLoad) {
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
    }
    for (int i = 0; i < 6; ++i) {
        if (mCells[i].mKind != 0xffff) {
            mCells[i].UploadTexture();
        }
    }
    if (beginLoad) {
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
    }
}

void cCell3DCharacter::SetDirection(u16 angle) {
    cCharacter::SetDirection(angle);
    int i;
    u8 dir8;
    u8 dir4 = Direction4(angle);
    dir8    = Direction8(angle);
    for (i = 0; i < 6; i++) {
        bool pack  = mCells[i].mUsesPack;
        bool eight = UsesEightDirections();
        u8 dir;
        if (pack && eight) {
            dir = dir8;
        } else {
            dir = dir4;
        }
        if (dir != mCells[i].mDirection) {
            u16 sequence = GetSequence(mCells[i].mKind, mCells[i].mId, i, dir, pack);
            mCells[i].SetDirection(sequence, dir);
        }
    }
}

bool cCell3DCharacter::UsesEightDirections() {
    bool result = false;
    if (mMotion == MOTION_STAND || (u32) mMotion == MOTION_WALK) {
        result = true;
    }
    return result;
}

bool cCell3DCharacter::vfunc_5C(s32 motion) {
    if (!cCharacter::vfunc_5C(motion)) {
        return false;
    }
    if (motion != mMotion && !(mLoadedMotions[0] & (1 << motion))) {
        return false;
    }
    return true;
}

void cCell3DCharacter::vfunc_60(s32 motion) {
    cCharacter::vfunc_60(motion);
    mMotionLoop      = 0;
    mMotionLoopCount = 1;
    mUnk_1348        = 0xffff;
}

void cCell3DCharacter::vfunc_64() {
    cCharacter::vfunc_64();
    int i;
    u32 kind;
    bool pack;
    u8 dir8;
    u8 dir4 = Direction4(mDirection);
    dir8    = Direction8(mDirection);
    for (i = 0; i < 6; i++) {
        kind         = mCells[i].mKind;
        u32 id       = mCells[i].mId;
        pack         = mCells[i].mUsesPack;
        bool eight   = UsesEightDirections();
        u8 dir       = pack && eight ? dir8 : dir4;
        u16 sequence = GetSequence(kind, id, i, dir, pack);
        s32 bank     = GetBank(kind, pack);
        if (sequence != 0xffff) {
            if (sequence != mCells[i].mSequence || bank != mCells[i].mBank) {
                mCells[i].SetAnimation(sequence, dir, bank);
            } else {
                mCells[i].SetDirection(sequence, dir);
            }
        } else {
            mCells[i].ResetAnimation();
        }
    }
}

bool cCell3DCharacter::vfunc_A8(fx32 elapsed) {
    if (mMotion == MOTION_DEAD) {
        CharacterStats *stats = &mStats;
        if (mUnk_1348 == 0xffff && !stats->mSettings.mBits.mDead) {
            fx32 time = mDeathDelay - elapsed;
            if (time <= 0) {
                time = 0;
                if (mStats.GetHp() <= 0) {
                    mStats.SetDead(true);
                }
            }
            mDeathDelay = time;
        }
    } else if (!IsStanding()) {
        bool active = mCells[0].IsActive();
        if (!active) {
            if (++mMotionLoop == mMotionLoopCount) {
                Stand();
                cAction *action = static_cast<cAction *>(this);
                s16 count       = action->mMotionCount - 1;
                if (count >= 0) {
                    action->mMotionCount = count;
                }
            } else {
                vfunc_64();
            }
        }
        return !active;
    }
    return false;
}

void cCell3DCharacter::Tick(fx32 elapsed) {
    for (int i = 0; i < 6; i++) {
        mCells[i].Tick(elapsed);
    }
}

void cCell3DCharacter::TickPack(fx32 elapsed) {
    for (int i = 0; i < 6; i++) {
        if (mCells[i].mKind != 0xffff) {
            mCells[i].TickPack(elapsed);
        }
    }
}

void cCell3DCharacter::Restart() {
    for (int i = 0; i < 6; i++) {
        mCells[i].Restart();
    }
}

void cCell3DCharacter::SetSpeed(fx32 speed) {
    for (int i = 0; i < 6; i++) {
        mCells[i].SetSpeed(speed);
    }
}

u8 cCell3DCharacter::vfunc_90() {
    return mCells[0].mDirection;
}

bool cCell3DCharacter::vfunc_94() {
    u8 direction = mCells[0].mDirection;
    if (direction == 2 || direction == 3) {
        return true;
    }
    return false;
}

bool cCell3DCharacter::vfunc_98() {
    return mCells[0].IsActive();
}
const cCharacter::ShadowSize *cCell3DCharacter::vfunc_84() {
    return cCharacter::vfunc_84();
}

void cCell3DCharacter::SetColor(GXRgb color) {
    for (int i = 0; i < 6; i++) {
        if (mPartLoaded[i]) {
            mCells[i].mColor = color;
        }
    }
}

GXRgb cCell3DCharacter::GetColor() {
    return mCells[0].mColor;
}

void cCell3DCharacter::SetAlpha(u8 alpha) {
    for (int i = 0; i < 6; i++) {
        if (mPartLoaded[i]) {
            mCells[i].mAlpha = alpha;
        }
    }
}

u8 cCell3DCharacter::GetAlpha() {
    return mCells[0].mAlpha;
}
cVecFx32 &cCell3DCharacter::GetPosition() {
    return mCells[0].GetPosition();
}
const cVecFx32 &cCell3DCharacter::GetPosition() const {
    return mCells[0].GetPosition();
}

void cCell3DCharacter::Translate(const cVecFx32 &delta) {
    for (int i = 0; i < 6; i++) {
        mCells[i].GetPosition().Add(delta);
    }
}

void cCell3DCharacter::SetPosition(const cVecFx32 &position) {
    for (int i = 0; i < 6; i++) {
        mCells[i].GetPosition() = position;
    }
}

void cCell3DCharacter::SetCellOffset(const cVecFx32 &offset) {
    for (int i = 0; i < 6; i++) {
        mCells[i].GetOffset() = offset;
    }
}

cVecFx32 &cCell3DCharacter::GetCellOffset(s32 index) {
    return mCells[index].GetOffset();
}
cVecFx32 &cCell3DCharacter::GetScale() {
    return mCells[0].GetScale();
}

void cCell3DCharacter::SetScale(const cVecFx32 &scale) {
    for (int i = 0; i < 6; i++) {
        mCells[i].GetScale() = scale;
    }
}

cVecFx32 &cCell3DCharacter::GetMovementScale() {
    return mCells[0].GetMovementScale();
}

void cCell3DCharacter::SetMovementScale(const cVecFx32 &value) {
    for (int i = 0; i < 6; i++) {
        mCells[i].GetMovementScale() = value;
    }
}

void cCell3DCharacter::func_0204e874(const cVecFx32 &value) {
    mUnk_3D8 = value;
}

void cCell3DCharacter::Draw() {
    if (mBits.mHidden) {
        return;
    }
    if (mMotion != MOTION_NONE) {
        cBase3DScene *scene = cBase3DScene::GetCurrent();
        if (!mBits.mOwnColor) {
            GXRgb light = scene->GetLightColor(0);
            u8 red      = (light & 31) + 15;
            if (red > 31) {
                red = 31;
            }
            u8 green = ((light & 0x3e0) >> 5) + 15;
            if (green > 31) {
                green = 31;
            }
            u8 blue = ((light & 0x7c00) >> 10) + 15;
            if (blue > 31) {
                blue = 31;
            }
            SetColor(GX_RGB(red, green, blue));
        }
        cVecFx32 &body  = mCells[0].mOffset;
        cVecFx32 &head  = mCells[1].mOffset;
        cVecFx32 &hat   = mCells[2].mOffset;
        cVecFx32 &extra = mCells[5].mOffset;
        if (GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ||
            GetAppearance().mKind == CharacterAppearance::KIND_HUMAN_NPC) {
            UpdateCellOffsets();
            body.Set(mDrawOffset.x, mFloatHeight + mDrawOffset.z, body.z);
            head.Set(mDrawOffset.x, mFloatHeight + mDrawOffset.z, head.z);
            hat.Set(mDrawOffset.x, mFloatHeight + mDrawOffset.z, hat.z);
        } else if (GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
            if (GetAppearance().mJob == 80) {
                extra.z = -FX32_CONST(0.1);
                body.z  = FX32_CONST(0.06);
            }
            body.y = mFloatHeight;
        } else {
            body.Set(0, mFloatHeight, 0);
            head.Set(0, mFloatHeight, 0);
            hat.Set(0, mFloatHeight, 0);
        }
        SetScale(mScale);
        for (int i = 0; i < 6; i++) {
            cVecFx32 &delta = mCells[i].GetOffset();
            delta.x += mOffset.x;
            delta.y += mOffset.y;
            delta.z += mOffset.z;
            if (GetSequence(mCells[i].mKind, mCells[i].mId, i, mCells[i].mDirection, mCells[i].mUsesPack) != 0xffff) {
                Renderer::GetInstance()->Add(&mCells[i]);
            }
        }
    }
}

void cCell3DCharacter::UpdateCellOffsets() {
    int order;
    bool mirror;
    cVecFx32 &body   = mCells[0].mOffset;
    cVecFx32 &head   = mCells[1].mOffset;
    cVecFx32 &hat    = mCells[2].mOffset;
    cVecFx32 &shield = mCells[3].mOffset;
    cVecFx32 &weapon = mCells[4].mOffset;
    cVecFx32 &extra  = mCells[5].mOffset;
    struct LayerOrder {
        s32 job;
        s32 motion;
        bool mirror;
        s32 order;
        fx32 start, end;
    };
    LayerOrder orders[] = {
        {11, 7, true, 0, FX32_CONST(0), FX32_CONST(100)},  {13, 4, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {13, 6, true, 0, FX32_CONST(0), FX32_CONST(100)},  {10, 7, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {17, 3, true, 0, FX32_CONST(0), FX32_CONST(10)},   {21, 3, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {21, 4, true, 0, FX32_CONST(0), FX32_CONST(100)},  {2, 2, false, 1, FX32_CONST(0), FX32_CONST(100)},
        {4, 2, false, 1, FX32_CONST(0), FX32_CONST(100)},  {1, 7, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {0, 3, true, 0, FX32_CONST(0), FX32_CONST(100)},   {6, 3, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {9, 3, true, 2, FX32_CONST(0), FX32_CONST(100)},   {9, 2, true, 2, FX32_CONST(0), FX32_CONST(100)},
        {22, 4, true, 2, FX32_CONST(0), FX32_CONST(100)},  {30, 4, true, 0, FX32_CONST(10), FX32_CONST(14)},
        {18, 3, true, 2, FX32_CONST(18), FX32_CONST(100)}, {21, 3, false, 0, FX32_CONST(0), FX32_CONST(18)},
        {21, 4, false, 0, FX32_CONST(0), FX32_CONST(18)},  {10, 4, true, 3, FX32_CONST(0), FX32_CONST(10)},
        {9, 3, false, 3, FX32_CONST(0), FX32_CONST(100)},  {9, 4, false, 2, FX32_CONST(0), FX32_CONST(16)},
        {2, 2, true, 2, FX32_CONST(0), FX32_CONST(100)},   {2, 3, true, 3, FX32_CONST(0), FX32_CONST(100)},
        {2, 3, false, 3, FX32_CONST(0), FX32_CONST(100)},  {15, 19, true, 4, FX32_CONST(0), FX32_CONST(100)},
        {8, 3, false, 3, FX32_CONST(0), FX32_CONST(100)},  {8, 3, true, 3, FX32_CONST(0), FX32_CONST(100)},
        {9, 4, true, 3, FX32_CONST(0), FX32_CONST(100)},   {19, 4, true, 3, FX32_CONST(0), FX32_CONST(100)},
        {19, 2, true, 1, FX32_CONST(0), FX32_CONST(100)},  {20, 2, true, 3, FX32_CONST(0), FX32_CONST(100)},
        {30, 6, false, 3, FX32_CONST(20), FX32_CONST(30)}, {30, 6, true, 3, FX32_CONST(30), FX32_CONST(100)},
        {30, 6, true, 0, FX32_CONST(20), FX32_CONST(30)},  {1, 3, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {25, 4, true, 3, FX32_CONST(0), FX32_CONST(100)},  {12, 7, true, 0, FX32_CONST(0), FX32_CONST(100)},
        {12, 2, false, 1, FX32_CONST(0), FX32_CONST(100)}};
    order        = 5;
    u8 direction = mCells[0].mDirection;
    fx32 frame   = mCells[0].GetElapsed();
    mirror       = false;
    if (direction == 2 || direction == 3) {
        mirror = true;
    }
    for (u32 i = 0; i < sizeof(orders) / sizeof(orders[0]); ++i) {
        if (orders[i].job != GetAppearance().mJob) {
            continue;
        }
        int motion = orders[i].motion;
        if ((motion == mMotion || motion == 19) && mirror == orders[i].mirror &&
            ((orders[i].start <= frame && frame <= orders[i].end) ||
             (orders[i].start <= frame && orders[i].end == FX32_CONST(100)))) {
            order = orders[i].order;
            break;
        }
    }
    fx32 depth = FX32_CONST(0);
    // Motion 8 sets the same depth. The original still compares the motion.
    if (mMotion == MOTION_DEAD) {
        depth = FX32_CONST(0);
    }
    switch (order) {
        case 0:
            head.z = depth - FX32_CONST(0.16);
            hat.z  = depth - FX32_CONST(0.08);
            Direction4(mDirection);
            if (mirror == true) {
                shield.z = depth - FX32_CONST(0.22);
                weapon.z = depth + FX32_CONST(0.12);
                extra.z  = depth + FX32_CONST(0.06);
            } else {
                shield.z = depth + FX32_CONST(0.06);
                weapon.z = depth + FX32_CONST(0.12);
                extra.z  = depth + FX32_CONST(0.18);
            }
            body.z = depth;
            break;
        case 1:
            head.z = depth + FX32_CONST(0.06);
            hat.z  = depth + FX32_CONST(0.14);
            Direction4(mDirection);
            if (mirror == true) {
                shield.z = depth - FX32_CONST(0.12);
                weapon.z = depth - FX32_CONST(0.18);
            } else {
                shield.z = depth + FX32_CONST(0.20);
                weapon.z = depth + FX32_CONST(0.15);
            }
            extra.z = depth + FX32_CONST(0.12);
            body.z  = depth;
            break;
        case 2:
            head.z = depth + FX32_CONST(0.06);
            hat.z  = depth + FX32_CONST(0.14);
            Direction4(mDirection);
            if (mirror == true) {
                shield.z = depth - FX32_CONST(0.18);
                weapon.z = depth - FX32_CONST(0.12);
            } else {
                shield.z = depth + FX32_CONST(0.18);
                weapon.z = depth - FX32_CONST(0.12);
            }
            extra.z = depth + FX32_CONST(0.18);
            body.z  = depth;
            break;
        case 3:
            head.z = depth + FX32_CONST(0.13);
            hat.z  = depth + FX32_CONST(0.21);
            Direction4(mDirection);
            if (mirror == true) {
                shield.z = depth - FX32_CONST(0.12);
                weapon.z = depth + FX32_CONST(0.12);
                extra.z  = depth + FX32_CONST(0.12);
            } else {
                shield.z = depth + FX32_CONST(0.12);
                weapon.z = depth + FX32_CONST(0.06);
                extra.z  = depth + FX32_CONST(0.06);
            }
            body.z = depth;
            break;
        case 4:
            head.z = depth + FX32_CONST(0.06);
            hat.z  = depth + FX32_CONST(0.14);
            Direction4(mDirection);
            if (mirror == true) {
                shield.z = depth + FX32_CONST(0.24);
                weapon.z = depth - FX32_CONST(0.12);
            } else {
                shield.z = depth + FX32_CONST(0.18);
                weapon.z = depth - FX32_CONST(0.12);
            }
            extra.z = depth + FX32_CONST(0.18);
            body.z  = depth;
            break;
        default:
            head.z = depth + FX32_CONST(0.06);
            hat.z  = depth + FX32_CONST(0.14);
            Direction4(mDirection);
            if (mirror == true) {
                shield.z = depth - FX32_CONST(0.12);
                weapon.z = depth + FX32_CONST(0.20);
            } else {
                shield.z = depth + FX32_CONST(0.15);
                weapon.z = depth + FX32_CONST(0.20);
            }
            extra.z = depth + FX32_CONST(0.13);
            body.z  = depth;
            break;
    }
}

const cCharacter::MotionCommand *cCharacter::GetCommands(s32 motion) {
    return sMotionSets[mAppearance.mWeaponType].commands[motion];
}

void cCharacter::CheckAttacks() {
    for (int i = 0; i < 4; i++) {
        AttackSlot &slot = mAttacks[i];
        if (slot.mId != 0xff) {
            AttackManager *attacks = AttackManager::GetInstance();
            if (!attacks->GetAttack(slot.mId)) {
                slot.mId = 0xff;
            }
        }
    }
}

static inline void SetEffectPosition(cEffect *effect, const VecFx32 &target) {
    effect->GetPosition().Set(target);
}

void cCharacter::UpdateEffects() {
    for (int i = 0; i < 4; ++i) {
        EffectSlot &slot = mEffects[i];
        if (slot.mId == 0xff) {
            continue;
        }
        EffectManager *effects = EffectManager::GetInstance();
        cEffect *effect        = effects->GetEffect(slot.mId);
        if (!effect) {
            slot.mId = 0xff;
            continue;
        }
        const MotionEffect *data = GetMotionEffect(slot.mIndex);
        if (slot.mAttack != 0xff) {
            AttackSlot &source = mAttacks[slot.mAttack];
            if (source.mId != 0xff) {
                AttackManager *attacks   = AttackManager::GetInstance();
                cAttack *attack          = attacks->GetAttack(source.mId);
                const AttackData *params = attack->mData;
                if (slot.mFlags & 2) {
                    cVecFx32 offset(data->mOffset - params->mOffset);
                    if (effect->mMirror) {
                        offset.x = -offset.x;
                    }
                    if (effect->mRotationY) {
                        RotateY(offset, offset.x, offset.y, offset.z, effect->mRotationY);
                    }
                    SetEffectPosition(effect, attack->GetPosition() + offset);
                }
                if ((slot.mFlags & 4) && params->mLifetime && !effect->mFading) {
                    fx32 remaining = (params->mLifetime << FX32_SHIFT) - attack->mAge;
                    if (remaining < FX32_CONST(8)) {
                        effect->SetLifetime(remaining);
                    }
                }
            } else {
                effect->mFlags |= 2;
                slot.mId = 0xff;
            }
        } else if (slot.mFlags & 8) {
            cVecFx32 offset(data->mOffset);
            if (effect->mMirror) {
                offset.x = -offset.x;
            }
            if (effect->mRotationY) {
                RotateY(offset, offset.x, offset.y, offset.z, effect->mRotationY);
            }
            SetEffectPosition(effect, GetPosition() + offset);
        }
    }
}

const cCharacter::MotionEffect *cCharacter::GetMotionEffect(u8 index) {
    const MotionEffects &data = sEffects[mAppearance.mWeaponType];
    if (index < data.commonCount) {
        return &data.common[index];
    }
    index -= data.commonCount;
    switch (mMotionSet) {
        case 0:
        case 3:
            if (index < data.firstCount) {
                return &data.first[index];
            }
            break;
        case 1:
            if (index < data.secondCount) {
                return &data.second[index];
            }
            break;
    }
    return NULL;
}

void cCharacter::AddDamageNumber(s32 amount, s32 type, s32 delay) {
    for (int i = 0; i < 10; i++) {
        if (!mDamageNumbers[i].mActive) {
            mDamageNumbers[i].mActive = true;
            mDamageNumbers[i].mType   = type;
            mDamageNumbers[i].mStart.Set(GetPosition());
            mDamageNumbers[i].mPosition.Set(GetPosition());
            mDamageNumbers[i].mPosition.y += 600;
            mDamageNumbers[i].mAmount = amount;
            mDamageNumbers[i].mTime   = -delay;
            break;
        }
    }
}

u32 cCell3DCharacter::GetMotionMask0() {
    return 3;
}
u32 cCell3DCharacter::GetMotionMask1() {
    return 0x7fddf;
}
u32 cCell3DCharacter::GetMotionMask2() {
    return 0x7ffdf;
}
u32 cCell3DCharacter::GetMotionMask3() {
    return 0x7c3df;
}

u8 cCharacter::Direction4(u16 direction) {
    int angle = direction;
    if (angle == 0) {
        return 0;
    }
    if (angle > 0 && angle <= 0x4000) {
        return 1;
    }
    if (angle < 0x8000) {
        return 2;
    }
    if (angle < 0xc000) {
        return 3;
    }
    return 0;
}

u8 cCharacter::Direction8(u16 direction) {
    int angle = direction;
    if (angle == 0) {
        return 5;
    }
    if (angle > 0 && angle <= 0x1000) {
        return 5;
    }
    if (angle < 0x3000) {
        return 1;
    }
    if (angle < 0x5000) {
        return 6;
    }
    if (angle < 0x7000) {
        return 2;
    }
    if (angle < 0x9000) {
        return 4;
    }
    if (angle < 0xb000) {
        return 3;
    }
    if (angle < 0xd000) {
        return 7;
    }
    if (angle < 0xf000) {
        return 0;
    }
    return 5;
}

static inline bool UsesSecondJobSet(const CharacterAppearance &appearance) {
    return appearance.mJob >= 17;
}

void cCell3DCharacter::LoadParts(u16 id, s32 part) {
    if (mPartLoaded[part] == 1) {
        UnloadParts(part);
    }
    u32 mask;
    switch (mMotionSet) {
        case 0:
            mask = GetMotionMask0();
            break;
        case 1:
            mask = GetMotionMask1();
            break;
        case 2:
            mask = GetMotionMask2();
            break;
        case 3:
            mask = GetMotionMask3();
            break;
        default:
            mask = 0;
            break;
    }
    CharacterAppearance appearance = GetAppearance();

    u32 file;
    if (appearance.mKind == CharacterAppearance::KIND_PLAYER || appearance.mKind == CharacterAppearance::KIND_HUMAN_NPC) {
        switch (part) {
            case 0:
                file = appearance.mJob = id;
                break;
            case 1:
                file = appearance.mHead = id;
                break;
            case 2:
                file = appearance.mHeadgear = id;
                break;
            case 3:
                file = appearance.mShield = id;
                break;
            case 4:
                file = appearance.mWeapon = id;
                break;
        }
    }
    SetAppearance(appearance);
    if (file != 0xffff) {
        u32 variant;
        u16 localId;
        u32 palette;
        const CharacterAppearance &parts = GetAppearance();
        palette                          = appearance.mPalette;
        mCells[part].LoadPalette(parts.mKind, file, part, palette);
        u32 requested = ~mLoadedMotions[part] & mask;
        u32 texture   = 0;
        if (requested) {
            requested = MotionMask(GetAppearance().mKind, file, mJob, part, mMotionSet, requested, &texture);
        }
        u32 newMask = (mLoadedMotions[part] & mask) | requested;
        variant     = 0;
        if (UsesSecondJobSet(appearance)) {
            variant = 1;
        }
        localId = 0;
        if (Multiplayer::GetInstance()) {
            localId = Multiplayer::GetInstance()->GetLocalId();
        }
        if (mId == localId && (u32) part <= 2) {
            mCells[part].LoadPack(file, part, mJob, variant);
        } else if (part == 1 || part == 2) {
            if ((u32) mMotionSet <= 2) {
                mCells[part].LoadFiles(GetAppearance().mKind, file, part, 0, mJob, variant);
            }
            if ((u32) (mMotionSet - 1) <= 1) {
                mCells[part].LoadFiles(GetAppearance().mKind, file, part, 1, mJob, variant);
            }
        } else {
            if ((u32) mMotionSet <= 3) {
                mCells[part].LoadFiles(GetAppearance().mKind, file, part, 0, 0, 0);
            }
            if ((u32) (mMotionSet - 1) <= 1) {
                mCells[part].LoadFiles(GetAppearance().mKind, file, part, 1, 0, 0);
            }
        }
        if (mMotionSet == 3) {
            mCells[part].AllocateTexture(file, texture, appearance.mJob, palette);
        } else {
            mCells[part].AllocateTexture(file, part, appearance.mJob, palette);
        }
        mPartLoaded[part]    = 1;
        mLoadedMotions[part] = newMask;
    } else {
        mPartLoaded[part] = 0;
    }
    vfunc_64();
}

void cCell3DCharacter::UnloadParts(s32 part) {
    if (mMotionSet != 5) {
        u32 kind = mCells[part].mKind;
        mCells[part].FreeTexture();
        if (kind != 0xffff) {
            func_0204d338(kind, mLoadedMotions[part]);
            mLoadedMotions[part] = 0;
            mCells[part].FreeFiles();
        }
    }
}

void cCharacter::Die(const fx32 &delay, const s32 &motion) {
    BOOL dead = mStats.mSettings.mBits.mDead ? TRUE : FALSE;
    if (dead) {
        return;
    }
    mEventMoveState = 4;
    PlayMotion(motion, FX32_ONE);
    mDeathDelay = delay;
    mStats.SetDead(true);
    if (GetAppearance().mUnitId == 0) {
        gFieldController->mMenuEnabled = false;
    }
    if (GetAppearance().mKind != CharacterAppearance::KIND_PLAYER) {
        if (GetAppearance().mJob >= 0 && GetAppearance().mJob <= 7) {
            static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(14, mName, 0);
        } else {
            static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(13, mName, 0);
        }
        if (mScriptFile[0]) {
            gFieldController->mMenuEnabled = false;
        } else if (GetGameData()->mEnemyAnnihilationScript[0]) {
            bool allDead = true;
            for (int i = 3; i < 13; i++) {
                cCharacter *enemy = gCharacterManager->GetCharacter(i);
                if (enemy) {
                    BOOL defeated = enemy->mStats.mSettings.mBits.mDead ? TRUE : FALSE;
                    if (!defeated) {
                        allDead = false;
                        break;
                    }
                }
            }
            if (allDead) {
                gFieldController->mMenuEnabled = false;
                strcpy(mScriptFile, GetGameData()->mEnemyAnnihilationScript);
                memset(GetGameData()->mEnemyAnnihilationScript, 0, sizeof(GetGameData()->mEnemyAnnihilationScript));
                cAction *player = static_cast<cAction *>(gCharacterManager->GetCharacter(Multiplayer::GetLocalPlayerId()));
                if (player) {
                    player->ClearFlag(FLAG_BATTLE_STANCE);
                    player->mActionState = 0;
                    FieldCursor::GetInstance()->ClearTouch();
                    gFieldController->mIgnoreMoves = true;
                }
                SkillManager::GetInstance()->StopAll();
                EffectManager::GetInstance()->RemoveSkillEffects();
                AttackManager::GetInstance()->Clear();
            }
        }
        if (GetGameData()->mMapType < GameData::MAP_TOWER_LOW || GetGameData()->mMapType > GameData::MAP_TOWER_HIGH) {
            gCharacterManager->GiveExp(&mStats);
            int bonus = 0;
            for (int i = 0; i < 3; i++) {
                cCharacter *character = gCharacterManager->GetCharacter(i);
                if (character) {
                    u32 id = character->GetAppearance().mUnitId;
                    if ((s32) id >= 0 && (s32) id <= 18) {
                        bonus += Inventory::GetInstance()->GetEquipmentBonus(id, 102, false);
                    }
                    if (i != 0) {
                        CharacterStats *stats = &character->mStats;
                        stats->UpdateTrust(stats->mSettings.mTrust + cChrParam::GetInstance()->mTrustChanges[0]);
                    }
                }
            }
            u8 slot             = GetId();
            int job             = GetAppearance().mJob;
            cEnemyData *enemies = cEnemyData::GetInstance();
            enemies->DropItem((u8) job, (s8) bonus, slot);
        } else {
            int area     = GetGameData()->mDungeonNo;
            int job      = GetAppearance().mJob;
            bool cleared = GetGameData()->IsGimmickCleared();
            for (int i = 0; i < 5; ++i) {
                if (job == GetGameData()->mEnemies[area][i]) {
                    GameData &game         = *GetGameData();
                    game.mEnemies[area][i] = -1;
                    break;
                }
            }
            if (!cleared && GetGameData()->IsGimmickCleared()) {
                static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(22, NULL, 0);
            }
        }
    } else {
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(8, mName, 0);
        mStats.mConditions.RefreshStats();
    }
    SetFlag(FLAG_NO_CHARACTER_COLLISION);
    mKnockback.x = 0;
    mKnockback.y = 0;
    mKnockback.z = 0;
}

u8 cCell3DCharacter::StartEmotion(s32 id, s32 duration, s32 y, s32 x, u8 sound, u8 menu) {
    if (mEffectId == 0xff) {
        u8 effect;
        if (menu) {
            mEffect2D = 1;
            if (!y) {
                const Size *size = GetSize();
                y += mDrawOffset.y + (size->mHeight + mOffset.y);
            }
            mEffectOffsetX = x;
            mEffectOffsetY = y;
            u8 slot        = mId;
            effect         = static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->LoadEmotion(id, slot);
        } else {
            mEffect2D = 0;
            EffectParams params;
            params.mType        = EffectParams::Cell3D;
            params.mModelType   = id;
            params.mId          = id;
            params.mAlpha       = 31;
            params.mColor       = GX_RGB(31, 31, 31);
            params.mRotationX   = Renderer::GetInstance()->mPitch;
            params.mRotationY   = 0;
            params.mRotationZ   = 0;
            params.mScale       = FX32_ONE;
            params.mDepthOffset = FX32_CONST(0.6);
            params.mSpeed       = FX32_ONE;
            params.mStartFrame  = 0;
            params.mFlags       = 0x1042;
            bool particle       = false;
            int resource;
            switch (id) {
                case 0:
                    resource = 259;
                    particle = true;
                    break;
                case 1:
                    resource = 258;
                    particle = true;
                    break;
                case 10:
                    resource = 257;
                    particle = true;
                    break;
            }
            cVecFx32 offset(0, 0, 0);
            if (!y) {
                y += GetSize()->mHeight;
            }
            offset.y = y;
            offset.x = x;
            if (particle) {
                params.mType           = EffectParams::Particle;
                params.mModelType      = 0;
                params.mId             = 0;
                u8 slot                = mId;
                EffectManager *manager = EffectManager::GetInstance();
                effect                 = manager->AttachEffect(&params, slot, offset, true, EffectParams::Particle, resource);
            } else {
                u8 slot                = mId;
                EffectManager *manager = EffectManager::GetInstance();
                effect                 = manager->AttachEffect(&params, slot, offset, true, EffectParams::Cell3D, id);
            }
            cVecFx32 scale;
            scale.Set(FX32_ONE, 0, FX32_ONE);
            EffectManager::GetInstance()->GetEffect(effect)->SetScale(scale);
            EffectManager::GetInstance()->GetEffect(effect)->mFlags |= 8;
        }
        mEffectScale = 0;
        if (duration) {
            mEffectTime  = duration;
            mEffectTimed = 1;
        } else {
            mEffectTimed = 0;
        }
        if (sound) {
            gSoundManager->PlaySound(41, -1);
        }
        mEffectId    = effect;
        mEffectState = 0;
    }
    return mEffectId;
}

void cCell3DCharacter::EndEmotion() {
    if (mEffectId != 0xff) {
        mEffectState = 2;
        if (mEffect2D) {
            mCellAnim.SetSequence(2, true);
        }
    }
}

void cCharacter::UpdateEffect(const fx32 &elapsed) {
    if (mEffectId != 0xff) {
        switch (mEffectState) {
            case 0:
                if (mEffectScale >= FX32_ONE) {
                    mEffectScale = FX32_ONE;
                    mEffectState = 1;
                    if (mEffect2D) {
                        mCellAnim.SetSequence(1, true);
                    }
                } else if (mEffect2D) {
                    mEffectScale += FX32_CONST(0.25);
                } else {
                    mEffectScale += FX32_CONST(0.1);
                }
                if (!mEffect2D) {
                    cVecFx32 scale;
                    scale.Set(FX32_ONE, mEffectScale, FX32_ONE);
                    EffectManager::GetInstance()->GetEffect(mEffectId)->SetScale(scale);
                }
                break;
            case 1:
                if (mEffectTime <= 0 && mEffectTimed) {
                    mEffectState = 2;
                    if (mEffect2D) {
                        mCellAnim.SetSequence(2, true);
                    }
                }
                mEffectTime -= elapsed;
                if (mEffectTime < 0) {
                    mEffectTime = 0;
                }
                break;
            case 2:
                if (mEffectScale <= 0) {
                    mEffectScale = 0;
                    ClearEffect();
                    return;
                }
                if (mEffect2D) {
                    mEffectScale -= FX32_CONST(0.25);
                } else {
                    mEffectScale -= FX32_CONST(0.1);
                }
                if (!mEffect2D) {
                    cVecFx32 scale;
                    scale.Set(FX32_ONE, mEffectScale, FX32_ONE);
                    if (EffectManager::GetInstance()->GetEffect(mEffectId)) {
                        EffectManager::GetInstance()->GetEffect(mEffectId)->SetScale(scale);
                    } else {
                        mEffectId = 0xff;
                    }
                }
                break;
        }
    }
}

void cCharacter::ClearEffect() {
    if (mEffectId != 0xff) {
        if (mEffect2D) {
            static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->ReleaseEmotion(mEffectId);
            mCellAnim.Reset();
            mEffect2D = 0;
        } else {
            EffectManager *manager = EffectManager::GetInstance();
            manager->RemoveEffect(mEffectId);
        }
        mEffectId = 0xff;
    }
}

void cCell3DCharacter::ClearDamageNumbers() {
    for (int i = 0; i < 10; i++) {
        mDamageNumbers[i].mActive = false;
        mDamageNumbers[i].mType   = 0;
        mDamageNumbers[i].mStart.Set(0, 0, 0);
        mDamageNumbers[i].mPosition.Set(0, 0, 0);
        mDamageNumbers[i].mAmount   = 0;
        mDamageNumbers[i].mTime     = 0;
        mDamageNumbers[i].mEffectId = 0xff;
    }
}
