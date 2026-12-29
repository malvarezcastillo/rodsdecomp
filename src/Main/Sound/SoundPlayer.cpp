#include "Sound/SoundPlayer.hpp"

#pragma thumb on

namespace SoundPlayer {

    static u32 sStreamMask;
    static NNSSndHeapHandle sHeap;
    static NNSSndStrmHandle sStreams[16];
    static int sStreamOffset[16];
    static int sStreamId[16];
    static NNSSndHandle sHandles[16];
    static NNSSndArc sArchive;
    static u8 sHeapBuffer[0x6b800];
    static int sInitialState = -1;
    static int sReadyState   = -1;

    NNSSndHeapHandle GetHeap() {
        return sHeap;
    }

    static BOOL IsStream(int channel) {
        BOOL stream = TRUE;
        if (!(sStreamMask & (1 << channel))) {
            stream = FALSE;
        }
        return stream;
    }

    static NNSSndHandle *GetHandle(int channel) {
        return &sHandles[channel];
    }

    static NNSSndStrmHandle *GetStream(int channel) {
        return &sStreams[channel];
    }

    BOOL Init() {
        int i;
        if (!sHeap) {
            NNS_SndInit();
            sHeap         = NNS_SndHeapCreate(sHeapBuffer, sizeof(sHeapBuffer));
            sInitialState = NNS_SndHeapSaveState(sHeap);
            NNS_SndArcInit(&sArchive, "/sound/sound_data.sdat", sHeap, FALSE);
            NNS_SndArcSetCurrent(&sArchive);
            NNS_SndArcPlayerSetup(sHeap);
            NNS_SndArcStrmInit(10, sHeap);
            sReadyState = NNS_SndHeapSaveState(sHeap);
            for (i = 0; i < 16; ++i) {
                NNS_SndHandleInit(&sHandles[i]);
            }
            for (i = 0; i < 16; ++i) {
                NNS_SndStrmHandleInit(&sStreams[i]);
            }
            return TRUE;
        }
        NNS_SndHeapLoadState(sHeap, sReadyState);
        return FALSE;
    }

    void Shutdown() {
        int i;
        if (sHeap) {
            NNS_SndStopSoundAll();
            for (i = 0; i < 16; i++) {
                NNS_SndStrmHandleRelease(&sStreams[i]);
            }
            for (i = 0; i < 16; i++) {
                NNS_SndHandleReleaseSeq(&sHandles[i]);
            }
            NNS_SndHeapDestroy(sHeap);
            sHeap         = NULL;
            sInitialState = -1;
            sReadyState   = -1;
        }
    }

    void Update() {
        if (sHeap) {
            NNS_SndMain();
        }
    }

    BOOL LoadGroup(int group) {
        if (NNS_SndArcLoadGroup(group, sHeap)) {
            return TRUE;
        }
        return FALSE;
    }

    enum {
        NoSound  = -1,
        Sequence = -2,
        Stream   = -3
    };

    static int GetSequenceArchive(int id) {
        return Sequence;
    }

    static BOOL Play(int id, int channel) {
        BOOL started = FALSE;
        int archive  = GetSequenceArchive(id);
        switch (archive) {
            case Sequence:
                if (NNS_SndArcPlayerStartSeq(GetHandle(channel), id)) {
                    started = TRUE;
                }
                if (started) {
                    sStreamMask &= ~(1 << channel);
                }
                break;
            case Stream:
                if (NNS_SndArcStrmStart(GetStream(channel), id, 0)) {
                    started = TRUE;
                }
                if (started) {
                    sStreamMask |= 1 << channel;
                    sStreamId[channel]     = id;
                    sStreamOffset[channel] = 0;
                }
                break;
            case NoSound:
                break;
            default:
                if (NNS_SndArcPlayerStartSeqArc(GetHandle(channel), archive, id)) {
                    started = TRUE;
                }
                if (started) {
                    sStreamMask &= ~(1 << channel);
                }
                break;
        }
        return started;
    }

    BOOL PlayBgm(int id, int channel) {
        return Play(id, channel);
    }

    BOOL PlayEffect(int id, int channel) {
        return Play(id, channel + 2);
    }

    static void Stop(int fade, int channel) {
        if (IsStream(channel)) {
            NNS_SndArcStrmStop(GetStream(channel), fade);
        } else if (NNS_SndHandleIsValid(GetHandle(channel))) {
            NNS_SndPlayerStopSeq(GetHandle(channel), fade);
        }
    }

    void StopBgm(int fade, int channel) {
        Stop(fade, channel);
    }

    void StopEffect(int fade, int channel) {
        Stop(fade, channel + 2);
    }

    static void SetVolume(int volume, int channel, int frames) {
        if (!frames) {
            if (!IsStream(channel)) {
                NNSSndHandle *handle = GetHandle(channel);
                if (NNS_SndHandleIsValid(handle)) {
                    NNS_SndPlayerSetVolume(handle, volume);
                }
            }
        } else {
            if (!IsStream(channel)) {
                NNSSndHandle *handle = GetHandle(channel);
                if (NNS_SndHandleIsValid(handle)) {
                    NNS_SndPlayerMoveVolume(handle, volume, frames);
                }
            }
        }
    }

    void SetBgmVolume(int volume, int channel, int frames) {
        SetVolume(volume, channel, frames);
    }

    void SetEffectVolume(int volume, int channel, int frames) {
        SetVolume(volume, channel + 2, frames);
    }

    static int GetVolume(int channel) {
        NNSSndHandle *handle = GetHandle(channel);
        if (!IsStream(channel)) {
            handle = GetHandle(channel);
            if (NNS_SndHandleIsValid(handle)) {
                return handle->player->extVolume;
            }
        }
        return 0;
    }

    int GetBgmVolume(int channel) {
        return GetVolume(channel);
    }

    BOOL IsPlaying(int channel) {
        if (!IsStream(channel)) {
            BOOL playing = NNS_SndHandleIsValid(GetHandle(channel));
            if (playing) {
                return playing;
            }
        }
        return FALSE;
    }

    BOOL IsBgmPlaying(int channel) {
        return IsPlaying(channel);
    }

    u32 GetTick(int channel) {
        if (channel == -1) {
            return 0;
        }
        return NNS_SndPlayerGetTick(GetHandle(channel));
    }
} // namespace SoundPlayer
