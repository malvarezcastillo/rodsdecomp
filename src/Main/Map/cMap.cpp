#include "Map/cMap.hpp"
#include "Graphics/Renderer.hpp"
#include "Guild/cGuildManager.hpp"
#include "Map/CMapScript.hpp"
#include "Menu/MenuManager.hpp"
#include "Network/Network.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/CFlag.hpp"
#include "System/GameData.hpp"
#include "System/HeapManager.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

// The suffix is the five-floor group. The order preserves the layout of lists with the same size.
static u8 sEnemyCounts[]  = {9, 8, 7, 7, 5, 7, 8, 7, 9, 5};
static u8 sBosses[]       = {117, 118, 119, 120, 121, 122, 124, 125, 126, 127};
static u8 sEnemies0[]     = {26, 25, 29, 59, 10, 8, 23, 11, 33};
static u8 sEnemies1[]     = {18, 9, 36, 37, 61, 27, 28, 31};
static u8 sEnemies2[]     = {12, 13, 14, 34, 30, 60, 9};
static u8 sEnemies3[]     = {39, 41, 40, 63, 69, 56, 38};
static u8 sEnemies4[]     = {43, 51, 64, 44, 49};
static u8 sEnemies5[]     = {44, 49, 21, 24, 57, 45, 32};
static u8 sEnemies6[]     = {24, 57, 45, 32, 15, 20, 22, 47};
static u8 sEnemies7[]     = {15, 20, 22, 47, 66, 19, 53};
static u8 sEnemies8[]     = {53, 46, 52, 50, 74, 67, 16, 17, 65};
static u8 sEnemies9[]     = {65, 48, 58, 68, 54};
static u8 *sEnemyGroups[] = {sEnemies0, sEnemies1, sEnemies2, sEnemies3, sEnemies4,
                             sEnemies5, sEnemies6, sEnemies7, sEnemies8, sEnemies9};

static u8 sWeights0[]        = {50, 40, 20, 0, 20, 10, 15, 0, 0, 0, 0, 0, 0};
static u8 sWeights6[]        = {15, 20, 35, 0, 25, 0, 30, 35, 0, 20, 0, 0, 20};
static u8 sWeights1[]        = {30, 25, 25, 0, 30, 30, 10, 30, 0, 15, 0, 0, 5};
static u8 sWeights4[]        = {25, 35, 0, 0, 25, 15, 20, 25, 0, 0, 25, 15, 10};
static u8 sWeights3[]        = {20, 0, 20, 0, 40, 25, 20, 25, 0, 20, 5, 0, 10};
static u8 sWeights5[]        = {20, 40, 30, 0, 0, 25, 35, 15, 0, 0, 20, 20, 0};
static u8 sWeights7[]        = {20, 25, 30, 0, 10, 40, 0, 30, 0, 25, 25, 0, 0};
static u8 sWeights8[]        = {15, 25, 15, 0, 25, 20, 30, 0, 0, 0, 25, 25, 5};
static u8 sWeights9[]        = {0, 50, 30, 0, 5, 5, 10, 10, 0, 0, 0, 0, 0};
static u8 sWeights2[]        = {0, 35, 30, 0, 20, 35, 35, 30, 0, 15, 15, 10, 10};
static u8 *sGimmickWeights[] = {sWeights0, sWeights1, sWeights2, sWeights3, sWeights4,
                                sWeights5, sWeights6, sWeights7, sWeights8, sWeights9};

static s8 sAreaRoutes[][3] = {
    {6, 0, -1}, {14, 1, -1}, {12, 2, -1}, {7, 3, -1},  {15, 4, 20}, {13, 5, -1}, {3, 6, -1},  {11, 7, -1},
    {9, 8, -1}, {1, 9, 15},  {2, 10, 18}, {4, 11, 16}, {8, 12, 19}, {0, 13, -1}, {5, 14, -1}, {10, 17, -1},
};

// An APF file with the four walls of a box and no floor. The game doesn't use it. It has the size of cMap::mUnk_BC, so it is
// probably the template for mBattleArea (guess).
struct BoxApf {
    /* 000 */ cApfBin::Header mHeader;
    /* 01C */ u8 mUnk_1C[0x28];
    /* 044 */ VecFx32 mVertices[8];
    /* 0A4 */ VecFx16 mNormals[4];
    /* 0BC */ cApfBin::Plane mPlanes[4];
    /* 0DC */ u32 mBlockOffsets[1];
    /* 0E0 */ cApfBin::Block mBlock;
    /* 100 */ cApfBin::Wall mWalls[8];
    /* 220 */
};
static const BoxApf data_020b4360 = {
    {'_FPA', 8, 4, 4, 1, 0x44, 0xA4, 0xBC, 0xDC},
    {0},
    {{0, 0, 0}},
    {{0, 0, -FX16_ONE}, {-FX16_ONE, 0, 0}, {0, 0, FX16_ONE}, {FX16_ONE, 0, 0}},
    {{0, 0}, {1, 0}, {2, 0}, {3, 0}},
    {0xE0},
    {{{0, 0, 0}, {0, 0, 0}}, 8, 0},
    {
        {{0, 2, 1}, 0, 0, 0, 0, {0, 0, 0}, {1, 2, 0}},
        {{0, 3, 2}, 0, 0, 0, 0, {0, 0, 0}, {2, 0, 1}},
        {{3, 6, 2}, 1, 0, 0, 0, {0, 0, 0}, {1, 2, 0}},
        {{3, 7, 6}, 1, 0, 0, 0, {0, 0, 0}, {2, 0, 1}},
        {{7, 5, 6}, 2, 0, 0, 0, {0, 0, 0}, {1, 2, 0}},
        {{7, 4, 5}, 2, 0, 0, 0, {0, 0, 0}, {2, 0, 1}},
        {{4, 1, 5}, 3, 0, 0, 0, {0, 0, 0}, {1, 2, 0}},
        {{4, 0, 1}, 3, 0, 0, 0, {0, 0, 0}, {2, 0, 1}},
    },
};

// The game doesn't use these strings.
static const char data_020b4300[] = "- ";
static const char data_020b4303[] = "| ";

// These settings are here because they follow the other constants of this file in the ROM. Nothing reads the first 14 numbers,
// which look like a camera: position, target, angles, view size, near and far plane, and scale (guess).
const Scene3DSettings gScene3DSettings[2] = {
    {
        {0xF000, 0xA000, 0xF000, 0, 0, 0, 0x15550000, 0x1555, 0x100000, 0xC0000, 0x19A, 0x800000, 0x1000, 0},
        {
            {{0, -FX16_ONE, -FX16_ONE}, GX_RGB(31, 31, 31)},
            {{0xFF8, -FX16_ONE, 0}, GX_RGB(31, 31, 31)},
            {{0, -FX16_ONE, 0xFF8}, GX_RGB(31, 31, 31)},
            {{-FX16_ONE, -FX16_ONE, 0}, GX_RGB(31, 31, 31)},
        },
        {0,   2,   4,   6,   8,   10,  12,  14,  16,  18,  20,  22,  24,  26,  28,  30,  32,  34,  36,  38,  40,  42,
         44,  46,  48,  50,  52,  54,  56,  58,  60,  62,  64,  66,  68,  70,  72,  74,  76,  78,  80,  82,  84,  86,
         88,  90,  92,  94,  96,  98,  100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 126, 129, 131,
         133, 135, 137, 139, 141, 143, 145, 147, 149, 151, 153, 155, 157, 159, 161, 163, 165, 167, 169, 171, 173, 175,
         177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 205, 207, 209, 211, 213, 215, 217, 219,
         221, 223, 225, 227, 229, 231, 233, 235, 237, 239, 241, 243, 245, 247, 249, 251, 253, 255},
        GX_SHADING_TOON,
        {0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
         0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
         0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF},
        {GX_RGB(31, 31, 31),
         31,
         0,
         GX_FOGSLOPE_0x0020,
         GX_FOGBLEND_ALPHA,
         {0x0C080400, 0x1D191410, 0x2D292521, 0x3D393531, 0x4E4A4642, 0x5E5A5652, 0x6F6B6662, 0x7F7B7773}},
        {FALSE, 0, TRUE, 1},
        FALSE,
        {0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF},
        FALSE,
        0,
        {GX_RGB(0, 0, 0), 31, 63, 0x7FFF, FALSE},
    },
    {
        {0, 0, 0x14000, 0, 0, 0, 0x15550000, 0x1555, 0x100000, 0xC0000, 0x19A, 0x800000, 0x1000, 1},
        {
            {{0, -FX16_ONE, -FX16_ONE}, GX_RGB(31, 31, 31)},
            {{0xFF8, -FX16_ONE, 0}, GX_RGB(31, 31, 31)},
            {{0, -FX16_ONE, 0xFF8}, GX_RGB(31, 31, 31)},
            {{-FX16_ONE, -FX16_ONE, 0}, GX_RGB(31, 31, 31)},
        },
        {0,   2,   4,   6,   8,   10,  12,  14,  16,  18,  20,  22,  24,  26,  28,  30,  32,  34,  36,  38,  40,  42,
         44,  46,  48,  50,  52,  54,  56,  58,  60,  62,  64,  66,  68,  70,  72,  74,  76,  78,  80,  82,  84,  86,
         88,  90,  92,  94,  96,  98,  100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 126, 129, 131,
         133, 135, 137, 139, 141, 143, 145, 147, 149, 151, 153, 155, 157, 159, 161, 163, 165, 167, 169, 171, 173, 175,
         177, 179, 181, 183, 185, 187, 189, 191, 193, 195, 197, 199, 201, 203, 205, 207, 209, 211, 213, 215, 217, 219,
         221, 223, 225, 227, 229, 231, 233, 235, 237, 239, 241, 243, 245, 247, 249, 251, 253, 255},
        GX_SHADING_TOON,
        {0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
         0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF,
         0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF},
        {GX_RGB(31, 31, 31),
         31,
         0,
         GX_FOGSLOPE_0x0020,
         GX_FOGBLEND_ALPHA,
         {0x0C080400, 0x1D191410, 0x2D292521, 0x3D393531, 0x4E4A4642, 0x5E5A5652, 0x6F6B6662, 0x7F7B7773}},
        {FALSE, 0, TRUE, 1},
        FALSE,
        {0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF, 0x7FFF},
        TRUE,
        0,
        {GX_RGB(0, 0, 0), 31, 63, 0x7FFF, FALSE},
    },
};

static const u8 sMapModelTypes[90] = {
    44, 48, 53, 59, 63, 67, 68, 69, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11,
    12, 13, 14, 16, 77, 17, 45, 46, 47, 49, 50, 51, 52, 54, 55, 56, 57, 58, 60, 61, 62, 64, 65, 66, 70, 71, 72, 73, 74, 75,
    23, 24, 25, 26, 27, 28, 29, 18, 19, 20, 21, 30, 76, 31, 22, 15, 32, 78, 79, 81, 80, 82, 83, 84, 85, 86, 87, 88, 89, 90};

// Fake match: a constant that no code uses gets its own section, and the linker drops it. The original file must have had code
// that used the constants above and that the linker dropped. This array replaces that code, and the linker drops it too.
extern const void *const gMapConstants[] = {&data_020b4360, data_020b4300, data_020b4303, gScene3DSettings, sMapModelTypes};

static cMap *sInstance;

static void DrawApf(DisplayList *manager, const cApfBin *apf, const VecFx32 &position, u16 angle) {
    if (!apf->IsLoaded()) {
        return;
    }
    const cApfBin::Header *header = apf->GetHeader();
    G3_PushMtx();
    G3_LoadMtx43(NNS_G3dGlbGetCameraMtx());
    G3_Translate(position.x, position.y, position.z);
    if (angle) {
        MtxFx33 rotation;
        MTX_RotY33(&rotation, FX_SinIdx(angle), FX_CosIdx(angle));
        G3_MultMtx33(&rotation);
    }
    cApfBin::BlockData data;
    s32 level;
    while (G3X_GetMtxStackLevelPV(&level)) {
    }
    G3_PushMtx();
    G3_TexImageParam(GX_TEXFMT_NONE, GX_TEXGEN_NONE, GX_TEXSIZE_S8, GX_TEXSIZE_T8, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE,
                     GX_TEXPLTTCOLOR0_TRNS, 0);
    for (int pass = 0; pass < 2; ++pass) {
        for (int i = 0; i < header->mBlockCount; ++i) {
            u16 triangle;
            const cApfBin::Block *block = apf->GetBlock(i);
            apf->GetBlockData(&data, i);
            if (pass) {
                G3_PolygonAttr(0, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, 0, 0, GX_POLYGON_ATTR_MISC_NONE);
            } else {
                G3_PolygonAttr(0, GX_POLYGONMODE_MODULATE, GX_CULL_BACK, manager->NextPolygon(), 19,
                               GX_POLYGON_ATTR_MISC_XLU_DEPTH_UPDATE);
            }
            const cApfBin::Floor *floor = data.mFloors;
            for (triangle = 0; triangle < block->mFloorCount; ++triangle, ++floor) {
                G3_Begin(GX_BEGIN_TRIANGLES);
                for (u16 k = 0; k < 3; ++k) {
                    G3_Color(floor->mSurface ? GX_RGB(0, 0, 31) : GX_RGB(31, 0, 0));
                    const VecFx32 *v = apf->GetVertex(floor->mVertices[k]);
                    G3_RestoreMtx(level);
                    G3_Translate(v->x, v->y, v->z);
                    G3_Vtx10(0, 0, 0);
                }
                G3_End();
            }
            const cApfBin::Wall *wall = data.mWalls;
            for (triangle = 0; triangle < block->mWallCount; ++triangle, ++wall) {
                cApfBin::PlaneData plane;
                apf->GetPlane(&plane, wall->mPlane);
                G3_Color(GX_RGB((FX_MulInline(plane.mNormal->x, 31) + 31) >> 1, 31,
                                (FX_MulInline(plane.mNormal->z, 31) + 31) >> 1));
                G3_Begin(GX_BEGIN_TRIANGLES);
                for (u16 k = 0; k < 3; ++k) {
                    const VecFx32 *v = apf->GetVertex(wall->mVertices[k]);
                    G3_RestoreMtx(level);
                    G3_Translate(v->x, v->y, v->z);
                    G3_Vtx10(0, 0, 0);
                }
                G3_End();
            }
        }
    }
    G3_PopMtx(2);
}

cMap::Matrix::Matrix() {
    this->Identity();
}

void cMap::Matrix::Identity() {
    mValues[0][0] = mValues[1][1] = mValues[2][2] = 1;
    mValues[0][1] = mValues[0][2] = mValues[1][0] = mValues[1][2] = mValues[2][0] = mValues[2][1] = 0;
}

cMap::Model::Model() {
    mDistanceOffset = 0;
    mDrawFirst      = true;
}

void cMap::Model::UpdateDistance() {
    cModel::UpdateDistance();
    s64 offset = (s64) mDistanceOffset * mDistanceOffset;
    if (mDistanceOffset > 0) {
        if (offset < mDistanceSquared) {
            mDistanceSquared -= offset;
        } else {
            mDistanceSquared = 0;
        }
    } else {
        mDistanceSquared += offset;
    }
    if (mDrawFirst) {
        mDistanceSquared = 0x7FFFFFFFFFFFFFFFLL;
    } else {
        mDistanceSquared = 0;
    }
}

void cMap::Apf::Draw(DisplayList *manager) {
    DrawApf(manager, this, static_cast<const Apf *>(this)->GetPosition(), 0);
}

void cMap::BattleAreaApf::Draw(DisplayList *manager) {
    DrawApf(manager, this, static_cast<const BattleAreaApf *>(this)->GetPosition(), 0);
}

cMap::ObjectApf::ObjectApf() {
    mRotation = 0;
}

bool cMap::ObjectApf::GetGround(Ground *out, const VecFx32 &position) const {
    VecFx32 local;
    VEC_Subtract(&position, &this->GetPosition(), &local);
    u16 angle = mRotation;
    if (angle) {
        RotateY(local, local.x, local.y, local.z, -angle);
    }
    if (cApf::GetGround(out, local)) {
        out->mHeight += this->GetPosition().y;
        if (angle) {
            RotateY(out->mNormal, out->mNormal.x, out->mNormal.y, out->mNormal.z, angle);
        }
        return true;
    }
    return false;
}

bool cMap::ObjectApf::GetGround(Ground *out, const Cylinder &area) const {
    Cylinder local = area;
    VEC_Subtract(&local.mPosition, &this->GetPosition(), &local.mPosition);
    u16 angle = mRotation;
    if (angle) {
        RotateY(local.mPosition, local.mPosition.x, local.mPosition.y, local.mPosition.z, -angle);
    }
    if (cApf::GetGround(out, local)) {
        out->mHeight += this->GetPosition().y;
        if (angle) {
            RotateY(out->mNormal, out->mNormal.x, out->mNormal.y, out->mNormal.z, angle);
        }
        return true;
    }
    return false;
}

bool cMap::ObjectApf::ResolveMovement(VecFx32 *out, const Cylinder &area, const VecFx32 &delta) const {
    Cylinder local = area;
    VEC_Subtract(&local.mPosition, &this->GetPosition(), &local.mPosition);
    u16 angle = mRotation;
    if (!angle) {
        return cApf::ResolveMovement(out, local, delta);
    }
    cVecFx32 movement(delta);
    u16 inverse = -angle;
    RotateY(local.mPosition, local.mPosition.x, local.mPosition.y, local.mPosition.z, inverse);
    movement.RotateY(inverse);
    bool hit = cApf::ResolveMovement(&movement, local, movement);
    if (hit) {
        RotateY(*out, movement.x, movement.y, movement.z, angle);
    }
    return hit;
}

bool cMap::ObjectApf::IntersectWalls(WallHit *hit, const VecFx32 &start, const VecFx32 &end) const {
    cVecFx32 localStart(start - this->GetPosition());
    cVecFx32 localEnd(end - this->GetPosition());
    u16 angle = mRotation;
    if (!angle) {
        return cApf::IntersectWalls(hit, localStart, localEnd);
    }
    u16 inverse = -angle;
    localStart.RotateY(inverse);
    localEnd.RotateY(inverse);
    bool found = cApf::IntersectWalls(hit, localStart, localEnd);
    if (found && hit) {
        fx32 s         = FX_SinIdx(angle);
        fx32 c         = FX_CosIdx(angle);
        fx32 x         = hit->mX;
        fx32 z         = hit->mZ;
        hit->mX        = FX_MUL(z, s) + FX_MUL(x, c);
        hit->mZ        = FX_MUL(z, c) - FX_MUL(x, s);
        fx32 nx        = hit->mNormal.x;
        fx32 nz        = hit->mNormal.z;
        hit->mNormal.x = FX_MUL(nz, s) + FX_MUL(nx, c);
        hit->mNormal.z = FX_MUL(nz, c) - FX_MUL(nx, s);
    }
    return found;
}

void cMap::ObjectApf::Draw(DisplayList *manager) {
    DrawApf(manager, this, static_cast<const ObjectApf *>(this)->GetPosition(), mRotation);
}

cMap::cMap() {
    mModels     = NULL;
    mMapType    = 0xFF;
    mMapNo      = 0xFF;
    mModelCount = 0;
    mVramSize   = 0;
}

cMap::~cMap() {
    mUnk_28 = 0;
    mUnk_2C = 0;
    if (mModels) {
        delete[] mModels;
    }
    CMapScript::GetInstance()->DestroyInstance();
}

cMap *cMap::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cMap();
    }
    return sInstance;
}

void cMap::Load(s32 type, u8 number, bool loadScript) {
    char path[128];
    char typePath[64];
    if (mMapType == type && mMapNo == number) {
        return;
    }
    if (!GetGameData()->mFlags->Test(GameData::FLAG_FIXED_GUILD_MAP) && type == GameData::MAP_GUILD_1) {
        s8 tier = 0;
        cGuildManager::GetInstance()->GetMemberLimit((u8 *) &tier);
        if (tier == 2) {
            type = 6;
        } else if (tier == 3) {
            type = 7;
        }
    }
    if (loadScript) {
        sprintf(typePath, "/script/dat/maptype%02d.lbn", type);
        if (type >= GameData::MAP_TOWER_LOW && type <= GameData::MAP_TOWER_HIGH) {
            sprintf(path, "/script/map/map%02d00.lbn", type);
        } else {
            sprintf(path, "/script/map/map%02d%02d.lbn", type, number);
        }
        CMapScript::GetInstance()->Load(typePath, path);
    }
    if (mMapType != type) {
        MenuManager::GetInstance()->UpdateFieldMenu();
    }
    gHeapManager.mDefaultHeap      = gHeapManager.mHeaps[3].mSpace ? 3 : 0;
    u32 modelType                  = sMapModelTypes[type];
    cModelResourceManager *manager = cModelResourceManager::Create(modelType);
    const cModelResource *resource = dynamic_cast<const cModelResource *>(manager->Acquire(number));
    mVramSize += resource->mVramSize;
    manager->UploadTextures(true);
    manager->ClearPending(true);
    mModelCount = resource->mModel.GetModelSet()->dict.numEntry;
    int count   = mModelCount;
    u16 i;
    Model *model = mModels = new(gHeapManager.mDefaultHeap, NULL, 0) Model[count];
    for (i = 0; i < count; ++model, ++i) {
        model->Init(modelType, number, i);
        model->SetMotion(0);
        if (CMapScript::GetInstance()->mStopMotions) {
            model->mLoop = false;
            model->Stop();
        } else {
            model->mLoop = true;
            model->Play();
        }
        if (type == GameData::MAP_GEFFEN_BRIDGE && number == 3 && i == 1) {
            model->mDrawFirst = false;
        }
        if (this->IsModelHidden(type, number, i)) {
            model->mVisible = false;
        }
    }
    const char *name = cModelResourceManager::GetTypeNames()->GetString(modelType);
    sprintf(path, "/mapmodel/%s/%s.apf", name, mModels->GetName());
    mApf.Load(path);
    gHeapManager.mDefaultHeap = 0;
    mMapType                  = type;
    mMapNo                    = number;
    GetGameData()->mMapType   = mMapType;
    GetGameData()->mMapNo     = mMapNo;
    s32 value                 = CMapScript::GetInstance()->mMapPoint;
    GetGameData()->mMapPoint  = value;
}

bool cMap::IsModelHidden(s32 type, u8 number, u16 index) const {
    if (type == GameData::MAP_GEFFEN_BRIDGE && number == 0 && GetGameData()->mFlags->Test(0x77A) && index == 1) {
        return true;
    }
    if (type == GameData::MAP_WEST_PRONTERA_WOODS && number == 2 && GetGameData()->mFlags->Test(0x76F) && index == 1) {
        return true;
    }
    if (type == GameData::MAP_GLAST_HEIM_ROOM_1) {
        if (number == 3 && GetGameData()->mFlags->Test(0x13F) && index == 0) {
            return true;
        }
        if (number == 5 && GetGameData()->mFlags->Test(0x140) && index == 0) {
            return true;
        }
        if (number == 6 && GetGameData()->mFlags->Test(0x13E) && index == 0) {
            return true;
        }
    }
    if (type == GameData::MAP_GLAST_HEIM_ROOM_2 && number == 3 && GetGameData()->mProgress > 1000 && index == 1) {
        return true;
    }
    if (type == GameData::MAP_DEAD_PIT_B4F && number == 0 && GetGameData()->mFlags->Test(0x63F) == true &&
        GetGameData()->mFlags->Test(0x644) == false && index == 1) {
        return true;
    }
    if (type == 11 && number == 0 && GetGameData()->mFlags->Test(0x44D) == true &&
        GetGameData()->mFlags->Test(0x450) == false && index == 1) {
        return true;
    }
    return false;
}

void cMap::Unload(bool freeScript) {
    mMapType  = 0xFF;
    mMapNo    = 0xFF;
    mVramSize = 0;
    for (u8 i = 0; i < 32; ++i) {
        ObjectApf *object = &mObjects[i];
        if (object->IsLoaded()) {
            object->Free();
        }
    }
    if (mBattleArea.IsLoaded()) {
        mBattleArea.SetData(NULL);
    }
    if (mApf.IsLoaded()) {
        mApf.Free();
    }
    if (freeScript) {
        CMapScript::GetInstance()->RemoveEffects();
        CMapScript::GetInstance()->Free();
    }
    Model *model = mModels;
    if (model) {
        u32 type    = model->mTypeIndex;
        u8 resource = model->mResourceIndex;
        for (u8 i = 0; i < mModelCount; ++model, ++i) {
            model->Reset();
        }
        delete[] mModels;
        mModels                        = NULL;
        mModelCount                    = 0;
        cModelResourceManager *manager = cModelResourceManager::Get(type);
        if (manager) {
            manager->Release(resource);
            if (!manager->CountLoaded()) {
                cModelResourceManager::Delete(type);
            }
        }
    }
}

cMap::Model *cMap::GetModel(u8 index) {
    return &mModels[index];
}

bool cMap::GetGround(cApfBin::Ground *out, const VecFx32 &position) const {
    cApfBin::Ground ground, candidate;
    bool found = mApf.GetGround(&ground, position);
    for (int i = 0; i < 32; ++i) {
        if (mObjects[i].IsLoaded() && mObjects[i].GetGround(&candidate, position)) {
            if (found) {
                if (ground.mHeight < candidate.mHeight) {
                    ground = candidate;
                }
            } else {
                found  = true;
                ground = candidate;
            }
        }
    }
    if (found) {
        *out = ground;
    }
    return found;
}

bool cMap::GetGround(cApfBin::Ground *out, const Cylinder &area) const {
    cApfBin::Ground ground, candidate;
    bool found = mApf.GetGround(&ground, area);
    for (int i = 0; i < 32; ++i) {
        if (mObjects[i].IsLoaded() && mObjects[i].GetGround(&candidate, area)) {
            if (found) {
                if (ground.mHeight < candidate.mHeight) {
                    ground = candidate;
                }
            } else {
                found  = true;
                ground = candidate;
            }
        }
    }
    if (found) {
        *out = ground;
    }
    return found;
}

bool cMap::ResolveMovement(VecFx32 *out, const Cylinder &area, const VecFx32 &delta) const {
    VecFx32 movement = delta;
    bool hit         = false;
    for (int i = 0; i < 32; ++i) {
        if (mObjects[i].IsLoaded()) {
            hit |= mObjects[i].ResolveMovement(&movement, area, movement);
        }
    }
    hit |= mApf.ResolveMovement(&movement, area, movement);
    hit |= mBattleArea.ResolveMovement(&movement, area, movement);
    if (hit) {
        *out = movement;
    }
    return hit;
}

bool cMap::IntersectWalls(cApfBin::WallHit *hit, const VecFx32 &start, const VecFx32 &end) const {
    cApfBin::WallHit closest, candidate;
    bool found = mApf.IntersectWalls(&closest, start, end);
    if (mBattleArea.IntersectWalls(&candidate, start, end)) {
        if (found) {
            if (closest.mDistance > candidate.mDistance) {
                closest = candidate;
            }
        } else {
            found   = true;
            closest = candidate;
        }
    }
    for (int i = 0; i < 32; ++i) {
        if (mObjects[i].IsLoaded() && mObjects[i].IntersectWalls(&candidate, start, end)) {
            if (found) {
                if (closest.mDistance > candidate.mDistance) {
                    closest = candidate;
                }
            } else {
                found   = true;
                closest = candidate;
            }
        }
    }
    if (found && hit) {
        *hit = closest;
    }
    return found;
}

cVecFx32 &cMap::GetPosition() {
    return mPosition;
}

const cVecFx32 &cMap::GetPosition() const {
    return mPosition;
}

cVecFx32 &cMap::GetScale() {
    return mPosition;
}

cVecFx32 &cMap::GetMovementScale() {
    return mPosition;
}

bool cMap::Update(fx32 elapsed) {
    Model *model = mModels;
    if (model) {
        for (int i = 0; i < mModelCount; ++model, ++i) {
            model->Advance(elapsed);
        }
        mUnk_28 = 0;
        mUnk_2C = 0;
    }
    return true;
}

void cMap::Draw() {
    Model *model = mModels;
    if (model) {
        cBase3DScene::GetCurrent();
        for (int i = 0; i < mModelCount; ++model, ++i) {
            model->GetPosition() = mPosition;
            if (model->mVisible) {
                Renderer::GetInstance()->Add(model);
            }
        }
    }
}

void cMap::DrawCollision() {
    cBase3DScene::GetCurrent();
    if (mApf.IsLoaded()) {
        Renderer::GetInstance()->Add(&mApf);
    }
    if (mBattleArea.IsLoaded()) {
        Renderer::GetInstance()->Add(&mBattleArea);
    }
    for (int i = 0; i < 32; ++i) {
        if (mObjects[i].IsLoaded()) {
            Renderer::GetInstance()->Add(&mObjects[i]);
        }
    }
}

void cMap::StartMotion(u16 index) {
    this->GetModel(index)->Play();
}

void cMap::StopMotion(u16 index) {
    this->GetModel(index)->Stop();
}

void cMap::ShowModel(u16 index, bool visible) {
    this->GetModel(index)->mVisible = visible;
}

static inline bool IsLocalMultiplayer() {
    bool local = false;
    if (Multiplayer::GetInstance()) {
        local = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_LOCAL;
    }
    return local;
}

void cMap::CreateMultiDungeon() {
    GameData *game = GetGameData();
    game->mFlags->SetRange(GameData::FLAG_SWITCHES, 3, false);
    int floor = game->mFloor + 1;
    if (floor < 1) {
        floor = 1;
    }
    if (floor > 99) {
        floor = 99;
    }
    int type  = floor <= 15 ? GameData::MAP_TOWER_LOW : (floor <= 45 ? GameData::MAP_TOWER_MIDDLE : GameData::MAP_TOWER_HIGH);
    int group = (floor - 1) / 5;
    if (group > 9) {
        group = 9;
    }
    if (floor % 5 == 0) {
        game->mGimmick     = 3;
        game->mFloor       = floor;
        game->mDungeonType = type;
        game->mStart       = 4;
        game->mGoal        = 4;
        int i, j;
        u8 boss = sBosses[group];
        for (i = 0; i < 9; ++i) {
            game->mAreas[i]  = 13;
            game->mRoutes[i] = 0;
            for (j = 0; j < 5; ++j) {
                game->mEnemies[i][j] = i == 4 && j == 0 ? boss : -1;
            }
        }
        for (int i = 0; i < 4; ++i) {
            game->mGimmickData[i] = 0;
        }
        return;
    }

    int start = RandomInclusive(8);
    int x     = start % 3;
    int y     = start / 3;
    int goal;
    do {
        goal   = RandomInclusive(8);
        int gx = goal % 3;
        int gy = goal / 3;
        int dx = gx < x ? x - gx : gx - x;
        int dy = gy < y ? y - gy : gy - y;
        if (dx + dy >= 2) {
            break;
        }
    } while (true);

    s16 enemies[9][5];
    int routes[9] = {};
    u8 reached    = 0;
    int areas[9];
    u32 params[4];
    int current = start;
    int visited = 1;
    int minimum;
    if (floor <= 20) {
        minimum = 4;
    } else if (floor <= 30) {
        minimum = 5;
    } else if (floor <= 40) {
        minimum = 6;
    } else {
        minimum = 7;
    }

    // Walk the grid until the route includes the goal and enough distinct rooms.
    do {
        switch (RandomInclusive(3)) {
            case 0:
                if (current >= 3) {
                    routes[current] |= 1;
                    current -= 3;
                    if (!routes[current]) {
                        ++visited;
                    }
                    routes[current] |= 4;
                }
                break;
            case 1:
                if (current % 3 < 2) {
                    routes[current] |= 2;
                    ++current;
                    if (!routes[current]) {
                        ++visited;
                    }
                    routes[current] |= 8;
                }
                break;
            case 2:
                if (current <= 5) {
                    routes[current] |= 4;
                    current += 3;
                    if (!routes[current]) {
                        ++visited;
                    }
                    routes[current] |= 1;
                }
                break;
            case 3:
                if (current % 3 > 0) {
                    routes[current] |= 8;
                    --current;
                    if (!routes[current]) {
                        ++visited;
                    }
                    routes[current] |= 2;
                }
                break;
        }
        if (current == goal) {
            reached = true;
        }
    } while (reached != 1 || visited < minimum);

    memset(areas, -1, sizeof(areas));
    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 16; ++j) {
            if (sAreaRoutes[j][0] == routes[i]) {
                int variant = RandomRangeInclusive(1, 2);
                if (sAreaRoutes[j][variant] == -1) {
                    variant = 1;
                }
                areas[i] = sAreaRoutes[j][variant];
                break;
            }
        }
    }

    memset(enemies, -1, sizeof(enemies));
    u8 *pool = sEnemyGroups[group];
    int last = sEnemyCounts[group] - 1;
    for (int i = 0; i < 9; ++i) {
        if (routes[i]) {
            s16 choices[2];
            choices[0] = pool[RandomInclusive(last)];
            choices[1] = pool[RandomInclusive(last)];
            for (int j = 0; j < 5; ++j) {
                if (j > 0 && j < 4) {
                    enemies[i][j] = choices[RandomInclusive(1)];
                } else {
                    enemies[i][j] = -1;
                }
            }
        }
    }

    memset(params, 0, sizeof(params));
    int gimmick;
    int retry;
    do {
        retry   = 0;
        gimmick = -1;
        do {
            int sum = 0;
            for (int i = 0; i < 13; ++i) {
                sum += sGimmickWeights[group][i];
            }
            // Original bug: the roll can be 0, which selects the first gimmick even if its weight is 0.
            int roll = RandomInclusive(sum);
            sum      = 0;
            for (int i = 0; i < 13; ++i) {
                sum += sGimmickWeights[group][i];
                if (roll <= sum) {
                    gimmick = i;
                    break;
                }
            }
        } while (gimmick == -1);
        switch (gimmick) {
            case 0:
            case 1:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                break;
            case 3:
                retry = 1;
                break;
            case 2:
                do {
                    int area  = RandomInclusive(8);
                    int slot  = RandomInclusive(4);
                    params[0] = enemies[area][slot];
                } while (params[0] == -1);
                break;
            case 4: {
                bool local = IsLocalMultiplayer();
                if (local) {
                    params[0] = 1;
                    for (int i = 0; i < params[0]; ++i) {
                        int area;
                        do {
                            area = RandomInclusive(8);
                        } while (!routes[area] || area == goal || enemies[area][0] == 326);
                        enemies[area][0] = 326;
                    }
                } else {
                    retry = 1;
                }
                break;
            }
            case 5:
                params[0] = 1;
                for (int i = 0; i < params[0]; ++i) {
                    int area;
                    do {
                        area = RandomInclusive(8);
                    } while (!routes[area] || area == goal || enemies[area][0] == 83);
                    enemies[area][0] = 83;
                }
                break;
            case 6:
                params[0] = RandomRangeInclusive(1, 3);
                for (int i = 0; i < params[0]; ++i) {
                    int area;
                    do {
                        area = RandomInclusive(8);
                    } while (!routes[area] || area == goal || enemies[area][0] == 327);
                    enemies[area][0] = 327;
                    params[i + 1]    = area;
                }
                break;
            case 7:
                params[0] = RandomRangeInclusive(2, 3);
                for (int i = 0; i < params[0]; ++i) {
                    int area;
                    do {
                        area = RandomInclusive(8);
                    } while (!routes[area] || area == goal || (enemies[area][0] >= 328 && enemies[area][0] <= 330));
                    enemies[area][0] = (i + 72) | 0x100;
                }
                break;
        }
    } while (retry);

    game->mGimmick     = gimmick;
    game->mFloor       = floor;
    game->mDungeonType = type;
    game->mStart       = start;
    game->mGoal        = goal;
    for (int i = 0; i < 9; ++i) {
        game->mAreas[i]  = areas[i];
        game->mRoutes[i] = routes[i];
        for (int j = 0; j < 5; ++j) {
            game->mEnemies[i][j] = enemies[i][j];
        }
    }
    for (int i = 0; i < 4; ++i) {
        game->mGimmickData[i] = params[i];
    }
}
