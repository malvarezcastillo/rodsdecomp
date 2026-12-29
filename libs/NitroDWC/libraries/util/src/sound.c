#include <util_private.h>

#include <nnsys/snd.h>

typedef struct SoundWork {
    NNSSndArc archive;
    NNSSndHandle handle;
    void *file;
    UtilTask *task;
} SoundWork; // size: 0xa0

static SoundWork *sSound;

static void UtilSound_Update(UtilTask *task, void *arg);

void UtilSound_Init(void) {
    u32 size;
    int i;

    sSound = UtilHeap_AllocClear(sizeof(SoundWork), 4);
    sSound->file = UtilArchive_LoadFile("sound/sound_data.sdat.l", &size, 32);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(&sSound->archive, sSound->file);
    NNS_SndArcPlayerSetup(NULL);
    NNS_SndHandleInit(&sSound->handle);
    for (i = 0; i < NNS_SND_PLAYER_NUM; i++) {
        NNS_SndPlayerSetPlayerVolume(i, 127);
        NNS_SndPlayerSetPlayableSeqCount(i, 1);
        NNS_SndPlayerSetAllocatableChannel(i, 0);
    }
    sSound->task = UtilTask_Add(0, UtilSound_Update, NULL, 200);
}

void UtilSound_Destroy(void) {
    UtilTask_RemoveLater(0, sSound->task);
    UtilHeap_FreeAndClear(&sSound);
}

void UtilSound_Play(int seq) {
    NNS_SndArcPlayerStartSeqArc(&sSound->handle, 0, seq);
}

void UtilSound_SetVolume(int volume) {
    NNS_SndPlayerSetVolume(&sSound->handle, volume);
}

void UtilSound_SetTrackPitch(u16 tracks, int pitch) {
    NNS_SndPlayerSetTrackPitch(&sSound->handle, tracks, pitch);
}

void UtilSound_Stop(void) {
    NNS_SndPlayerStopSeq(&sSound->handle, 0);
}

static void UtilSound_Update(UtilTask *task, void *arg) {
    NNS_SndMain();
}
