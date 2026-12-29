#pragma once

#include "Graphics/cCellPack.hpp"
#include "Graphics/cDisplayCellAnim.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Text/cStrTbl.hpp"

#include <nnsys/gfd.h>

class cCell3D : public cDisplayCellAnimEx {
public:
    /* 080 */ u32 mKind;
    /* 084 */ u32 mId;
    /* 088 */ u32 mPart;
    /* 08C */ s32 mCells[2];
    /* 094 */ s32 mAnimations[2];
    /* 09C */ s32 mCharacters[2];
    /* 0A4 */ s32 mPack;
    /* 0A8 */ cBuffer mUnk_A8;
    /* 0B4 */ cBuffer mUnk_B4;
    /* 0C0 */ cStrTbl mNames;
    /* 0D0 */ s32 mPaletteFile;
    /* 0D4 */ NNSGfdPlttKey mPlttKey;
    /* 0D8 */ NNSG2dImagePaletteProxy mPaletteProxy;
    /* 0EC */ NNSGfdTexKey mTexKey;
    /* 0F0 */ NNSG2dImageProxy mImageProxy;
    /* 114 */ cG2DCellAnim::Transfer mTransfer;
    /* 130 */ cG2DCellAnim mCellAnim;
    /* 19C */ cCepkAnim mPackAnim;
    /* 20C */ bool mUsesPack;
    /* 20E */ u16 mSequence;
    /* 210 */ u16 mBank;
    /* 212 */ u8 mDirection;
    /* 213 */ union {
        /* 213 */ u8 mFlags;
        struct {
            /* 213 */ u8 mReady : 1;
            /* 213 */ u8 mPaused : 1;
        };
    };
    /* 214 */

    bool LoadTypeNames();
    bool HasTransfer(int bank) const;
    void LoadPalette(u32 kind, u32 id, u32 part, u32 head);
    u32 GetEnemyIndex(u32 id) const;
    u8 GetEnemyColor(u32 id) const;
    void FreePalette();
    cCell3D();
    virtual ~cCell3D();
    NNSG2dImageProxy *GetImage();
    NNSG2dImagePaletteProxy *GetPalette();
    void AllocateTexture(u32 kind, u32 id, u32 part, u8 slot);
    void LoadFiles(u32 kind, u32 id, u32 part, int bank, u32 variant, u32 slot);
    void LoadPack(u32 id, u32 part, u32 variant, u32 slot);
    void GetPath(char *path, u32 kind, u32 id, u32 part, int bank, u32 variant, u32 slot, const char *extension) const;
    void FreeFiles();
    void FreeTexture();
    void SetAnimation(u16 sequence, u8 direction, u16 bank);
    void SetDirection(u32 sequence, u8 direction);
    void ResetAnimation();
    fx32 GetElapsed();
    virtual bool IsVisible(DisplayList *manager);
    virtual void SetPolygonAttr(DisplayList *manager);
    virtual void DrawCell(DisplayList *manager);
    void UploadTexture();
    NNSG2dAnimController *GetController();
    const NNSG2dCellData *GetCell() const;
    const NNSG2dAnimSequence *GetSequence() const;
    void SetFrame(u16 frame);
    void SetSpeed(fx32 speed);
    void Tick(fx32 elapsed);
    void TickPack(fx32 elapsed);
    bool IsActive() const;
    void Restart();
    void func_02043148();
    NNSG2dCellDataBank *GetCellBank(int bank) const;
    NNSG2dAnimBankData *GetAnimBank(int bank) const;
    NNSG2dCharacterData *GetCharData(int bank) const;
    void InitPackEntry();
};
