#include "Graphics/cModel.hpp"
#include "System/Memory.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

struct MotionInfo {
    /* 00 */ u8 mModelIndex;
    /* 01 */ u8 mMask;
    /* 02 */
};

struct MotionList {
    /* 00 */ u8 mStart;
    /* 01 */ u8 mCount;
    /* 02 */
};

struct ModelType {
    /* 00 */ const MotionList *mLists;
    /* 04 */ const u8 *mIndices;
    /* 08 */ const MotionInfo *mMotions;
    /* 0C */
};

static char sJointPath[]                = "%s.nsbca";
static char sVisibilityPath[]           = "%s.nsbva";
static char sTexSrtPath[]               = "%s.nsbta";
static char sTexPatternPath[]           = "%s.nsbtp";
static char sMaterialPath[]             = "%s.nsbma";
static const char *const sMotionPaths[] = {sJointPath, sMaterialPath, sTexSrtPath, sTexPatternPath, sVisibilityPath};

// Suffixes are model type IDs. Every model has a list, even when it has no motions (start 0xff).
// Keep equal-sized arrays in declaration order for the linker.
static const MotionList sLists79[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists02[]   = {{0xff, 0}, {0xff, 0}, {0, 1}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists00[]   = {{0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {7, 1}, {8, 1}, {9, 1}};
static const MotionList sLists01[]   = {{0, 1}, {1, 1}, {2, 1}, {3, 1}, {0xff, 0}};
static const MotionList sLists85[]   = {{0xff, 0}, {0xff, 0}};
static const MotionInfo sMotions01[] = {{0, 8}, {1, 8}, {2, 8}, {3, 8}};
static const u8 sIndices00[]         = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
static const u8 sIndices63[]         = {0};
static const MotionInfo sMotions63[] = {{1, 9}};
static const MotionInfo sMotions03[] = {{0, 8}, {1, 8}, {2, 8}, {3, 8}, {4, 8}, {5, 8}, {6, 8}, {7, 8}, {8, 8}};
static const u8 sIndices03[]         = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const MotionList sLists03[]   = {{0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1}, {7, 1}, {8, 1}};
static const MotionList sLists53[]   = {{0xff, 0}, {0, 1},    {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists05[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists06[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0, 1},    {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {1, 1},    {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionInfo sMotions57[] = {{0, 8}};
static const MotionInfo sMotions06[] = {{3, 8}, {8, 8}};
static const MotionList sLists07[]   = {{0, 1},    {1, 1},    {2, 1},    {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices10[]         = {0, 1, 2};
static const MotionInfo sMotions11[] = {{2, 1}, {3, 1}, {10, 1}};
static const MotionList sLists08[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists09[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists10[]   = {{0xff, 0}, {0xff, 0}, {0, 1},    {0xff, 0}, {1, 1},   {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {2, 1},    {0xff, 0}};
static const u8 sIndices07[]         = {0, 1, 2};
static const MotionInfo sMotions07[] = {{0, 8}, {1, 8}, {2, 8}};
static const MotionList sLists11[]   = {{0xff, 0}, {0xff, 0}, {0, 1},    {1, 1},    {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {2, 1}};
static const u8 sIndices11[]         = {0, 1, 2};
static const MotionInfo sMotions10[] = {{2, 1}, {4, 1}, {9, 1}};
static const MotionList sLists12[]   = {{0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices12[]         = {0, 1, 2, 3, 4, 5};
static const MotionList sLists63[]   = {{0xff, 0}, {0, 1}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists13[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists14[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists15[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionInfo sMotions81[] = {{16, 8}};
static const MotionList sLists17[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists18[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists19[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists20[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionInfo sMotions38[] = {{0, 8}};
static const MotionList sLists86[]   = {{0xff, 0}};
static const MotionList sLists90[]   = {{0xff, 0}};
static const MotionList sLists51[]   = {{0, 1}};
static const u8 sIndices81[]         = {0};
static const MotionInfo sMotions24[] = {{0, 1}};
static const MotionList sLists67[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists23[]   = {{0xff, 0}};
static const MotionList sLists68[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists87[]   = {{0xff, 0}};
static const u8 sIndices25[]         = {0, 1};
static const MotionList sLists29[]   = {{0xff, 0}};
static const MotionList sLists88[]   = {{0xff, 0}};
static const MotionList sLists74[]   = {{0xff, 0}};
static const u8 sIndices37[]         = {0, 1, 2, 3};
static const u8 sIndices31[]         = {0, 1};
static const MotionList sLists54[]   = {{0xff, 0}, {0xff, 0}};
static const u8 sIndices06[]         = {0, 1};
static const MotionList sLists33[]   = {{0xff, 0}, {0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1}};
static const u8 sIndices33[]         = {0, 1, 2, 3, 4, 5, 6};
static const MotionInfo sMotions33[] = {{1, 8}, {2, 8}, {3, 8}, {4, 8}, {5, 8}, {6, 8}, {7, 8}};
static const MotionList sLists34[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists35[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists36[]   = {{0, 1},    {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices51[]         = {0};
static const MotionList sLists75[]   = {{0xff, 0}};
static const MotionInfo sMotions37[] = {{0, 8}, {1, 8}, {2, 8}, {3, 8}};
static const u8 sIndices01[]         = {0, 1, 2, 3};
static const MotionList sLists37[]   = {{0, 1}, {1, 1}, {2, 1}, {3, 1}};
static const MotionList sLists38[]   = {{0, 1},    {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices02[]         = {0};
static const MotionList sLists22[]   = {{0xff, 0}};
static const MotionList sLists39[]   = {{0xff, 0}, {0xff, 0}, {0, 1},    {0xff, 0}, {0xff, 0},
                                        {1, 1},    {0xff, 0}, {0xff, 0}, {2, 1}};
static const u8 sIndices39[]         = {0, 1, 2};
static const MotionInfo sMotions39[] = {{2, 8}, {5, 8}, {8, 8}};
static const MotionList sLists40[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists41[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists42[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists76[]   = {{0xff, 0}};
static const MotionList sLists44[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists61[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists30[]   = {{0xff, 0}};
static const MotionList sLists50[]   = {{0xff, 0}};
static const MotionList sLists80[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices69[]         = {0};
static const MotionList sLists62[]   = {{0, 1}};
static const MotionInfo sMotions31[] = {{0, 4}, {1, 4}};
static const MotionInfo sMotions51[] = {{0, 8}};
static const MotionList sLists89[]   = {{0xff, 0}};
static const u8 sIndices62[]         = {0};
static const MotionList sLists43[]   = {{0xff, 0}};
static const MotionList sLists24[]   = {{0, 1}};
static const MotionList sLists04[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices36[]         = {0};
static const MotionList sLists57[]   = {{0, 1}};
static const MotionList sLists84[]   = {{0xff, 0}, {0xff, 0}};
static const MotionInfo sMotions82[] = {{0, 4}};
static const MotionList sLists64[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists71[]   = {{0xff, 0}};
static const u8 sIndices48[]         = {0};
static const MotionList sLists28[]   = {{0xff, 0}};
static const MotionInfo sMotions62[] = {{0, 8}};
static const MotionList sLists59[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists21[]   = {{0xff, 0}};
static const MotionList sLists49[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists60[]   = {{0xff, 0}};
static const u8 sIndices24[]         = {0};
static const MotionList sLists66[]   = {{0xff, 0}};
static const MotionInfo sMotions12[] = {{0, 8}, {1, 8}, {2, 8}, {3, 8}, {4, 8}, {5, 8}};
static const u8 sIndices82[]         = {0};
static const MotionList sLists65[]   = {{0xff, 0}};
static const MotionList sLists31[]   = {{0, 1}, {1, 1}};
static const MotionList sLists83[]   = {{0xff, 0}};
static const MotionInfo sMotions69[] = {{0, 8}};
static const MotionList sLists45[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists56[]   = {{0xff, 0}, {0xff, 0}};
static const MotionList sLists69[]   = {{0, 1}, {0xff, 0}, {0xff, 0}};
static const u8 sIndices38[]         = {0};
static const MotionList sLists16[]   = {{0xff, 0}};
static const MotionInfo sMotions36[] = {{0, 8}};
static const MotionList sLists72[]   = {{0xff, 0}};
static const MotionList sLists73[]   = {{0xff, 0}};
static const MotionList sLists32[]   = {{0xff, 0}};
static const MotionList sLists47[]   = {{0xff, 0}};
static const MotionList sLists55[]   = {{0xff, 0}};
static const MotionList sLists70[]   = {{0xff, 0}};
static const MotionList sLists52[]   = {{0xff, 0}};
static const MotionList sLists78[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionInfo sMotions00[] = {{0, 8}, {1, 8}, {2, 8}, {3, 8}, {4, 8}, {5, 8}, {6, 8}, {7, 8}, {8, 8}, {9, 8}};
static const MotionList sLists48[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0, 1},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}};
static const MotionList sLists81[]   = {{0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0},
                                        {0xff, 0}, {0xff, 0}, {0xff, 0}, {0xff, 0}, {0, 1}};
static const u8 sIndices57[]         = {0};
static const MotionList sLists26[]   = {{0xff, 0}};
static const MotionList sLists82[]   = {{0, 1}};
static const u8 sIndices53[]         = {0};
static const MotionInfo sMotions53[] = {{1, 8}};
static const MotionInfo sMotions48[] = {{4, 8}};
static const MotionInfo sMotions25[] = {{0, 8}, {1, 8}};
static const MotionList sLists25[]   = {{0, 1}, {1, 1}};
static const MotionList sLists27[]   = {{0xff, 0}};
static const MotionList sLists46[]   = {{0xff, 0}};
static const MotionList sLists77[]   = {{0xff, 0}};
static const MotionList sLists58[]   = {{0xff, 0}};
static const MotionInfo sMotions02[] = {{2, 8}};

static const ModelType sModelTypes[] = {{sLists00, sIndices00, sMotions00},
                                        {sLists01, sIndices01, sMotions01},
                                        {sLists02, sIndices02, sMotions02},
                                        {sLists03, sIndices03, sMotions03},
                                        {sLists04, NULL, NULL},
                                        {sLists05, NULL, NULL},
                                        {sLists06, sIndices06, sMotions06},
                                        {sLists07, sIndices07, sMotions07},
                                        {sLists08, NULL, NULL},
                                        {sLists09, NULL, NULL},
                                        {sLists10, sIndices10, sMotions10},
                                        {sLists11, sIndices11, sMotions11},
                                        {sLists12, sIndices12, sMotions12},
                                        {sLists13, NULL, NULL},
                                        {sLists14, NULL, NULL},
                                        {sLists15, NULL, NULL},
                                        {sLists16, NULL, NULL},
                                        {sLists17, NULL, NULL},
                                        {sLists18, NULL, NULL},
                                        {sLists19, NULL, NULL},
                                        {sLists20, NULL, NULL},
                                        {sLists21, NULL, NULL},
                                        {sLists22, NULL, NULL},
                                        {sLists23, NULL, NULL},
                                        {sLists24, sIndices24, sMotions24},
                                        {sLists25, sIndices25, sMotions25},
                                        {sLists26, NULL, NULL},
                                        {sLists27, NULL, NULL},
                                        {sLists28, NULL, NULL},
                                        {sLists29, NULL, NULL},
                                        {sLists30, NULL, NULL},
                                        {sLists31, sIndices31, sMotions31},
                                        {sLists32, NULL, NULL},
                                        {sLists33, sIndices33, sMotions33},
                                        {sLists34, NULL, NULL},
                                        {sLists35, NULL, NULL},
                                        {sLists36, sIndices36, sMotions36},
                                        {sLists37, sIndices37, sMotions37},
                                        {sLists38, sIndices38, sMotions38},
                                        {sLists39, sIndices39, sMotions39},
                                        {sLists40, NULL, NULL},
                                        {sLists41, NULL, NULL},
                                        {sLists42, NULL, NULL},
                                        {sLists43, NULL, NULL},
                                        {sLists44, NULL, NULL},
                                        {sLists45, NULL, NULL},
                                        {sLists46, NULL, NULL},
                                        {sLists47, NULL, NULL},
                                        {sLists48, sIndices48, sMotions48},
                                        {sLists49, NULL, NULL},
                                        {sLists50, NULL, NULL},
                                        {sLists51, sIndices51, sMotions51},
                                        {sLists52, NULL, NULL},
                                        {sLists53, sIndices53, sMotions53},
                                        {sLists54, NULL, NULL},
                                        {sLists55, NULL, NULL},
                                        {sLists56, NULL, NULL},
                                        {sLists57, sIndices57, sMotions57},
                                        {sLists58, NULL, NULL},
                                        {sLists59, NULL, NULL},
                                        {sLists60, NULL, NULL},
                                        {sLists61, NULL, NULL},
                                        {sLists62, sIndices62, sMotions62},
                                        {sLists63, sIndices63, sMotions63},
                                        {sLists64, NULL, NULL},
                                        {sLists65, NULL, NULL},
                                        {sLists66, NULL, NULL},
                                        {sLists67, NULL, NULL},
                                        {sLists68, NULL, NULL},
                                        {sLists69, sIndices69, sMotions69},
                                        {sLists70, NULL, NULL},
                                        {sLists71, NULL, NULL},
                                        {sLists72, NULL, NULL},
                                        {sLists73, NULL, NULL},
                                        {sLists74, NULL, NULL},
                                        {sLists75, NULL, NULL},
                                        {sLists76, NULL, NULL},
                                        {sLists77, NULL, NULL},
                                        {sLists78, NULL, NULL},
                                        {sLists79, NULL, NULL},
                                        {sLists80, NULL, NULL},
                                        {sLists81, sIndices81, sMotions81},
                                        {sLists82, sIndices82, sMotions82},
                                        {sLists83, NULL, NULL},
                                        {sLists84, NULL, NULL},
                                        {sLists85, NULL, NULL},
                                        {sLists86, NULL, NULL},
                                        {sLists87, NULL, NULL},
                                        {sLists88, NULL, NULL},
                                        {sLists89, NULL, NULL},
                                        {sLists90, NULL, NULL}};

static cStrTbl *sTypeNames;
static cModelResourceManager *sManagers[91];

static cStrTbl *LoadTypeNames() {
    if (!sTypeNames) {
        sTypeNames = new(0, NULL, 0) cStrTbl();
        sTypeNames->Load("/mapmodel/model_type_name.bin");
    }
    return sTypeNames;
}

static void FreeTypeNames() {
    if (sTypeNames) {
        delete sTypeNames;
        sTypeNames = NULL;
    }
}

cMotionResource::cMotionResource() {}

cMotionResource::~cMotionResource() {}

bool cMotionResource::Load(const char *name, const void *params) {
    char path[128];
    u8 mask = static_cast<const MotionInfo *>(params)->mMask;
    for (int i = 0; i < 5; i++) {
        if ((mask >> i) & 1) {
            sprintf(path, sMotionPaths[i], name);
            mAnimations[i].Load(path);
        }
    }
    return true;
}

void cMotionResource::Unload() {
    for (int i = 0; i < 5; i++) {
        mAnimations[i].Free();
    }
}

void *cMotionResource::GetAnimation(int type, u32 index) const {
    void *data = mAnimations[type].mData;
    if (!data) {
        return NULL;
    }
    return NNS_G3dGetAnmByIdx(data, index);
}

cMotionResourceManager::cMotionResourceManager(u32 index) :
    mIndex(index),
    mResources(NULL) {}
cMotionResourceManager::~cMotionResourceManager() {
    this->Destroy();
}

void cMotionResourceManager::Init() {
    char path[128];
    const char *name = cModelResourceManager::GetTypeNames()->GetString(mIndex);
    sprintf(path, "/mapmodel/%s/%s_motion_name.bin", name, name);
    mNames.Load(path);
    u32 count  = mNames.GetCount();
    mResources = new(0, NULL, 0) cMotionResource[count];
}

void cMotionResourceManager::Destroy() {
    mNames.Free();
    if (mResources) {
        delete[] mResources;
        mResources = NULL;
    }
}

cResource *cMotionResourceManager::GetResource(u32 index) {
    return &mResources[index];
}
const cResource *cMotionResourceManager::GetResource(u32 index) const {
    return &mResources[index];
}
u32 cMotionResourceManager::GetCount() const {
    return mNames.GetCount();
}

bool cMotionResourceManager::Load(cResource *resource, u32 index) {
    cMotionResource *motion = dynamic_cast<cMotionResource *>(resource);
    char path[128];
    sprintf(path, "/mapmodel/%s", cModelResourceManager::GetTypeNames()->GetString(mIndex));
    cFile::ChangeDir(path);
    const char *name      = mNames.GetString(index);
    const ModelType &type = sModelTypes[mIndex];
    return motion->Load(name, &type.mMotions[index]);
}

cModelResource::cModelResource() {
    mNext          = NULL;
    mTextureAlpha  = false;
    mMaterialAlpha = false;
}
cModelResource::~cModelResource() {}

bool cModelResource::Load(const char *name, const void *params) {
    char path[128];
    bool textureAlpha  = false;
    bool materialAlpha = false;
    sprintf(path, "%s.nsbmd", name);
    mModel.Load(path);
    NNSG3dResMdlSet *models = mModel.GetModelSet();
    sprintf(path, "%s.nsbtx", name);
    mTexture.Load(path);
    mTexture.AllocateVram();
    NNSG3dResMdlSet *modelSet = mModel.GetModelSet();
    NNS_G3dBindMdlSet(modelSet, mTexture.GetTexture());
    const NNSG3dResTex *texture = mTexture.GetTexture();
    u32 i;
    if (texture) {
        i = 0;
        for (; i < texture->dict.numEntry; ++i) {
            NNSG3dResDictTexData *data = NNS_G3dGetTexDataByIdx(texture, i);
            GXTexFmt format            = (GXTexFmt) ((data->texImageParam >> REG_G3_TEXIMAGE_PARAM_TEXFMT_SHIFT) & 7);
            textureAlpha               = textureAlpha || format == GX_TEXFMT_A3I5 || format == GX_TEXFMT_A5I3;
        }
    }
    mTextureAlpha = textureAlpha;
    for (i = 0; i < models->dict.numEntry; i++) {
        NNSG3dResMat *materials = mModel.GetMaterials(i);
        if (materials) {
            u32 j;
            u32 count = materials->dict.numEntry;
            for (j = 0; j < count; j++) {
                NNSG3dResMatData *data = NNS_G3dGetMatDataByIdx(materials, j);
                if (data->polyAttrMask & REG_G3_POLYGON_ATTR_ALPHA_MASK) {
                    u8 alpha = (data->polyAttr & REG_G3_POLYGON_ATTR_ALPHA_MASK) >> REG_G3_POLYGON_ATTR_ALPHA_SHIFT;
                    if (alpha < 31) {
                        materialAlpha = true;
                    }
                }
            }
        }
    }
    mMaterialAlpha = materialAlpha;
    this->UpdateVramSize();
    return true;
}

void cModelResource::Unload() {
    mTextureAlpha           = false;
    NNSG3dResMdlSet *models = mModel.GetModelSet();
    if (models) {
        NNS_G3dReleaseMdlSet(models);
    }
    mTexture.Free();
    mModel.Free();
}

void cModelResource::UpdateVramSize() {
    mVramSize = mTexture.mTexSize + mTexture.mTex4x4Size + mTexture.mPlttSize;
}

cStrTbl *cModelResourceManager::GetTypeNames() {
    return LoadTypeNames();
}

cModelResourceManager *cModelResourceManager::Create(u32 index) {
    cModelResourceManager *manager = sManagers[index];
    if (!manager) {
        manager = new(0, NULL, 0) cModelResourceManager(index);
        manager->Init();
        sManagers[index] = manager;
    }
    return manager;
}

void cModelResourceManager::Delete(u32 index) {
    cModelResourceManager *manager = sManagers[index];
    if (!manager) {
        return;
    }
    sManagers[index] = NULL;
    delete manager;
    for (int i = 0; i < 91; i++) {
        if (sManagers[i]) {
            return;
        }
    }
    FreeTypeNames();
}

cModelResourceManager *cModelResourceManager::Get(u32 index) {
    return sManagers[index];
}

cModelResourceManager::cModelResourceManager(u32 index) :
    mIndex(index),
    mMotionManager(NULL),
    mResources(NULL),
    mPending(NULL) {}
cModelResourceManager::~cModelResourceManager() {
    this->Destroy();
}

void cModelResourceManager::QueueUpload(cModelResource *resource) {
    resource->mNext = mPending;
    mPending        = resource;
}

void cModelResourceManager::Init() {
    char path[128];
    const char *name = GetTypeNames()->GetString(mIndex);
    sprintf(path, "/mapmodel/%s", name);
    cFile::ChangeDir(path);
    sprintf(path, "%s_model_name.bin", name);
    mNames.Load(path);
    const ModelType &type = sModelTypes[mIndex];
    if (type.mMotions) {
        mMotionManager = new(0, NULL, 0) cMotionResourceManager(mIndex);
        mMotionManager->Init();
    }
    u32 count  = mNames.GetCount();
    mResources = new(0, NULL, 0) cModelResource[count];
}

void cModelResourceManager::Destroy() {
    mNames.Free();
    if (mMotionManager) {
        delete mMotionManager;
        mMotionManager = NULL;
    }
    if (mResources) {
        delete[] mResources;
        mResources = NULL;
    }
}

cResource *cModelResourceManager::GetResource(u32 index) {
    return &mResources[index];
}
const cResource *cModelResourceManager::GetResource(u32 index) const {
    return &mResources[index];
}
u32 cModelResourceManager::GetCount() const {
    return mNames.GetCount();
}

bool cModelResourceManager::Load(cResource *resource, u32 index) {
    cModelResource *model = dynamic_cast<cModelResource *>(resource);
    char path[128];
    sprintf(path, "/mapmodel/%s", GetTypeNames()->GetString(mIndex));
    cFile::ChangeDir(path);
    if (model->Load(mNames.GetString(index), NULL)) {
        if (!model->GetRefCount()) {
            this->QueueUpload(model);
        }
        if (mMotionManager) {
            const ModelType &type  = sModelTypes[mIndex];
            const MotionList &list = type.mLists[index];
            for (int i = 0; i < list.mCount; i++) {
                mMotionManager->Acquire(type.mIndices[list.mStart + i]);
            }
        }
        return true;
    }
    return false;
}

void cModelResourceManager::Unload(cResource *resource, u32 index) {
    cModelResource *model = dynamic_cast<cModelResource *>(resource);
    if (mMotionManager) {
        const ModelType &type  = sModelTypes[mIndex];
        const MotionList &list = type.mLists[index];
        for (int i = 0; i < list.mCount; i++) {
            mMotionManager->Release(type.mIndices[list.mStart + i]);
        }
    }
    cModelResource **link = &mPending;
    while (*link) {
        if (model == *link) {
            *link        = model->mNext;
            model->mNext = NULL;
            break;
        }
        link = &(*link)->mNext;
    }
    model->Unload();
}

const cModelResource *cModelResourceManager::GetModel(u32 index) const {
    return dynamic_cast<const cModelResource *>(this->GetLoaded(index));
}

const cMotionResource *cModelResourceManager::GetMotion(u32 index) const {
    if (mMotionManager) {
        return dynamic_cast<const cMotionResource *>(mMotionManager->GetLoaded(index));
    }
    return NULL;
}

const cMotionResource *cModelResourceManager::GetMotion(u32 model, u8 motion) const {
    if (mMotionManager) {
        const ModelType &type = sModelTypes[mIndex];
        if (type.mLists[model].mCount) {
            u8 index = type.mLists[model].mStart + motion;
            return dynamic_cast<const cMotionResource *>(mMotionManager->GetLoaded(type.mIndices[index]));
        }
    }
    return NULL;
}

void cModelResourceManager::UploadTextures(bool beginEnd) {
    cModelResource *model = mPending;
    if (!model) {
        return;
    }
    if (beginEnd) {
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
    }
    do {
        model->mTexture.Upload(false);
        model = model->mNext;
    } while (model);
    if (beginEnd) {
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
    }
}

void cModelResourceManager::UploadAllTextures(bool beginEnd) {
    if (beginEnd) {
        GX_BeginLoadTex();
        GX_BeginLoadTexPltt();
    }
    for (int i = 0; i < 91; i++) {
        if (sManagers[i]) {
            sManagers[i]->UploadTextures(false);
        }
    }
    if (beginEnd) {
        GX_EndLoadTex();
        GX_EndLoadTexPltt();
    }
}

void cModelResourceManager::ClearPending(bool freeTextures) {
    cModelResource **link = &mPending;
    for (;;) {
        cModelResource *model = *link;
        if (!model) {
            return;
        }
        if (freeTextures) {
            model->mTexture.Free();
        }
        *link = NULL;
        link  = &model->mNext;
    }
}

void cModelResourceManager::ClearAllPending(bool freeTextures) {
    for (int i = 0; i < 91; i++) {
        if (sManagers[i]) {
            sManagers[i]->ClearPending(freeTextures);
        }
    }
}

u32 cModelResourceManager::CountLoaded() const {
    u32 total = 0;
    u32 count = this->GetCount();
    for (u32 i = 0; i < count; i++) {
        if (mResources[i].GetRefCount()) {
            total++;
        }
    }
    return total;
}

cModel::cModel() {
    mRenderObj     = &mModel;
    mTypeIndex     = 0xff;
    mResourceIndex = 0xff;
    mModelIndex    = 0;
    mMotionId      = 0xff;
    mMotionMask    = 0;
    mFrame         = 0;
    mDuration      = 0;
    mPlaying       = 0;
    mLoop          = 0;
    mPaused        = 0;
    mVisible       = true;
}

cModel::~cModel() {}

const char *cModel::GetName() const {
    if (mTypeIndex == 0xff) {
        return "";
    }
    return this->GetManager()->mNames.GetString(mResourceIndex);
}

cModelResourceManager *cModel::GetManager() const {
    return cModelResourceManager::Get(mTypeIndex);
}

void cModel::Init(u32 type, u8 resource, u8 index) {
    cModelResourceManager *manager = cModelResourceManager::Get(type);
    const cModelResource *model    = manager->GetModel(resource);
    NNSG3dResMdl *mdl              = const_cast<NNSG3dResMdl *>(model->mModel.GetModel(index));
    NNS_G3dRenderObjInit(&mModel, mdl);
    const ModelType &info = sModelTypes[type];
    if (info.mMotions) {
        u32 sizes[5];
        u8 i;
        for (i = 0; i < 5; i++) {
            sizes[i] = 0;
        }
        const MotionList &list = info.mLists[resource];
        for (i = 0; i < list.mCount; i++) {
            const cMotionResource *motion = manager->GetMotion(resource, i);
            u8 mask                       = info.mMotions[info.mIndices[list.mStart + i]].mMask;
            for (int j = 0; j < 5; j++) {
                if ((mask >> j) & 1) {
                    void *anim = motion->GetAnimation(j, index);
                    if (anim) {
                        u32 size = NNS_G3dAnmObjCalcSizeRequired(anim, mdl);
                        if (sizes[j] < size) {
                            sizes[j] = size;
                        }
                    }
                }
            }
        }
        for (i = 0; i < 5; i++) {
            if (sizes[i]) {
                mAnimations[i].Allocate(sizes[i], 4);
            }
        }
    }
    mTypeIndex     = type;
    mResourceIndex = resource;
    mModelIndex    = index;
    mTranslucent   = model->mTextureAlpha || model->mMaterialAlpha;
}

void cModel::Reset() {
    for (int i = 0; i < 5; i++) {
        mAnimations[i].Free();
    }
    mTypeIndex     = 0xff;
    mResourceIndex = 0xff;
    mModelIndex    = 0;
    mMotionId      = 0xff;
    mMotionMask    = 0;
    mFrame         = 0;
    mDuration      = 0;
    mPlaying       = 0;
    mLoop          = 0;
    mPaused        = 0;
    mVisible       = true;
}

void cModel::SetMotion(u32 index) {
    const ModelType &type  = sModelTypes[mTypeIndex];
    const MotionList &list = type.mLists[mResourceIndex];
    if (index < list.mCount) {
        this->SetMotionId(type.mIndices[list.mStart + index]);
    } else {
        this->SetMotionId(0xff);
    }
}

void cModel::SetMotionId(u8 id) {
    if (mMotionId != id) {
        const ModelType &type = sModelTypes[mTypeIndex];
        int mask;
        if (id != 0xff) {
            mask = type.mMotions[id].mMask;
        } else {
            mask = 0;
        }
        u8 i;
        u8 remove = mMotionMask & ~mask;
        if (remove) {
            for (i = 0; i < 5; i++) {
                if ((remove >> i) & 1) {
                    NNS_G3dRenderObjRemoveAnmObj(&mModel, (NNSG3dAnmObj *) mAnimations[i].mData);
                }
            }
        }
        if (mask) {
            const cModelResource *model;
            cModelResourceManager *manager;
            NNSG3dAnmObj *object;
            const NNSG3dResMdl *mdl;
            const NNSG3dResTex *texture;
            const cMotionResource *motion;
            manager   = this->GetManager();
            model     = manager->GetModel(mResourceIndex);
            mdl       = model->mModel.GetModel(mModelIndex);
            texture   = model->mTexture.GetTexture();
            motion    = manager->GetMotion(id);
            mDuration = 0;
            for (i = 0; i < 5; i++) {
                if ((mask >> i) & 1) {
                    void *anim = motion->GetAnimation(i, mModelIndex);
                    object     = (NNSG3dAnmObj *) mAnimations[i].mData;
                    NNS_G3dAnmObjInit(object, anim, mdl, texture);
                    fx32 duration = NNS_G3dAnmObjGetNumFrame(object);
                    if (mDuration < duration) {
                        mDuration = duration;
                    }
                }
            }
            u8 add = ~mMotionMask & mask;
            if (add) {
                for (i = 0; i < 5; i++) {
                    if ((add >> i) & 1) {
                        NNS_G3dRenderObjAddAnmObj(&mModel, (NNSG3dAnmObj *) mAnimations[i].mData);
                    }
                }
            }
        }
        mMotionId   = id;
        mMotionMask = mask;
        mFrame      = 0;
    } else {
        this->SetFrame(0);
    }
    mPlaying = false;
    mLoop    = false;
    mPaused  = false;
}

void cModel::Play() {
    if (!mPlaying && mMotionId != 0xff) {
        mPlaying = true;
        this->SetFrame(0);
    }
}

void cModel::Stop() {
    mPaused  = false;
    mPlaying = mPaused;
}

void cModel::TogglePause() {
    if (mPlaying) {
        mPaused = ~mPaused;
    }
}

void cModel::SetFrame(fx32 frame) {
    if (mMotionId == 0xff) {
        return;
    }
    if (frame < 0) {
        if (mLoop) {
            frame = mDuration + FX_ModS32(frame, mDuration);
        } else {
            frame = 0;
            this->Stop();
        }
    } else if (frame >= mDuration) {
        if (mLoop) {
            frame = FX_ModS32(frame, mDuration);
        } else {
            frame = mDuration - 1;
            this->Stop();
        }
    }
    mFrame = frame;
    for (int i = 0; i < 5; i++) {
        if ((mMotionMask >> i) & 1) {
            NNS_G3dAnmObjSetFrame((NNSG3dAnmObj *) mAnimations[i].mData, frame);
        }
    }
}

void cModel::Advance(fx32 elapsed) {
    if (elapsed && mPlaying && !mPaused && mMotionId != 0xff) {
        this->SetFrame(mFrame + elapsed);
    }
}

bool cModelResource::Load(const FSFileID *id, const void *params) {
    return false;
}

bool cMotionResource::Load(const FSFileID *id, const void *params) {
    return false;
}
