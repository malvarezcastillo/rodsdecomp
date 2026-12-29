#include "Skill/AttackManager.hpp"
#include "System/Memory.hpp"

#pragma thumb on

static AttackManager *sInstance;

AttackManager::AttackManager() {
    for (s32 i = 0; i < 32; ++i) {
        mFreeIds[i] = i;
    }
    mFreeCount = 32;
    mReserved  = 0;
}

AttackManager *AttackManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) AttackManager;
    }
    return sInstance;
}

u8 AttackManager::AllocateId() {
    if (mFreeCount) {
        return mFreeIds[--mFreeCount];
    }
    return 255;
}

void AttackManager::ReleaseId(u8 id) {
    mFreeIds[mFreeCount++] = id;
}

cAttack *AttackManager::CreateAttack(const AttackData *data, const VecFx32 &position, u16 direction, bool mirror, s32 kind) {
    u8 id = this->AllocateId();
    if (id == 255) {
        return NULL;
    }
    mAttacks[id].Init(id, data, position, direction, mirror, kind);
    return &mAttacks[id];
}

void AttackManager::RemoveAttack(u8 id) {
    if (mAttacks[id].mId != 255) {
        mAttacks[id].Reset();
        if (!(mReserved & (1 << id))) {
            this->ReleaseId(id);
        }
    }
}

void AttackManager::Clear() {
    for (s32 i = 0; i < 32; ++i) {
        this->RemoveAttack(i);
    }
}

cAttack *AttackManager::GetAttack(u8 id) {
    if (id < 32 && mAttacks[id].IsActive()) {
        return &mAttacks[id];
    }
    return NULL;
}

void AttackManager::Update(fx32 elapsed) {
    for (s32 i = 0; i < 32; ++i) {
        cAttack *attack = &mAttacks[i];
        if (attack->IsActive() && !attack->mRemove) {
            attack->Update(elapsed);
        } else if (attack->mId != 255) {
            this->RemoveAttack(attack->mId);
        }
    }
}

void AttackManager::RemoveSkillAttacks(u8 slot, u16 skill) {
    for (s32 i = 0; i < 32; ++i) {
        cAttack *attack = &mAttacks[i];
        if (attack->IsActive() && !attack->mRemove && slot == attack->mSource && skill == (u16) attack->mSkillId) {
            this->RemoveAttack(attack->mId);
        }
    }
}
