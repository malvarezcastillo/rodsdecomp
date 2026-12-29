#include <util_private.h>

#include <nnsys/snd.h>

typedef struct SoundWork {
    NNSSndArc archive;
    NNSSndHandle handle;
    void *file;
    UtilTask *task;
} SoundWork; // size: 0xa0

static SoundWork *sSound;

static void func_ov062_021932c8(UtilTask *task, void *arg);

void func_ov062_02193144(void) {
    u32 size;
    int i;

    sSound = func_ov062_02199914(sizeof(SoundWork), 4);
    sSound->file = func_ov062_02197fe4("sound/sound_data.sdat.l", &size, 32);
    NNS_SndInit();
    NNS_SndArcInitOnMemory(&sSound->archive, sSound->file);
    NNS_SndArcPlayerSetup(NULL);
    NNS_SndHandleInit(&sSound->handle);
    for (i = 0; i < NNS_SND_PLAYER_NUM; i++) {
        NNS_SndPlayerSetPlayerVolume(i, 127);
        NNS_SndPlayerSetPlayableSeqCount(i, 1);
        NNS_SndPlayerSetAllocatableChannel(i, 0);
    }
    sSound->task = func_ov062_0219abe0(0, func_ov062_021932c8, NULL, 200);
}

void func_ov062_02193214(void) {
    func_ov062_0219ac88(0, sSound->task);
    func_ov062_02199938(&sSound);
}

void func_ov062_02193240(int seq) {
    NNS_SndArcPlayerStartSeqArc(&sSound->handle, 0, seq);
}

void func_ov062_02193264(int volume) {
    NNS_SndPlayerSetVolume(&sSound->handle, volume);
}

void func_ov062_02193284(u16 tracks, int pitch) {
    NNS_SndPlayerSetTrackPitch(&sSound->handle, tracks, pitch);
}

void func_ov062_021932a8(void) {
    NNS_SndPlayerStopSeq(&sSound->handle, 0);
}

static void func_ov062_021932c8(UtilTask *task, void *arg) {
    NNS_SndMain();
}
