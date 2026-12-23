#include "static/static_80062578.h"
#include "static/team_setup.h"
#include "static/sound_bank.h"
#include "static/UnknownHomes_Static.h"
#include "static/mb_subfunc.h"
#include "static/sound_system.h"
#include "musyx/musyx.h"
#include "Dolphin/os.h"

extern u16 lbl_80108DF4[];
extern u16 gSoundEffectIds[];
u8 lbl_80108B18[0x24] = {
    0x6E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x00, 0x00,
};
u8 gSoundEffectVolumes[0x48] = {
    0x4B, 0x7F, 0x46, 0x7F, 0x6B, 0x7F, 0x64, 0x6B, 0x75, 0x75, 0x7F, 0x5C,
    0x7F, 0x7F, 0x7F, 0x6B, 0x7F, 0x64, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x73, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x6B, 0x69, 0x75, 0x7F, 0x7F, 0x7F,
    0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x00, 0x00, 0x00,
};

SoundBankLoad lbl_80108B84 = { 0x25, OnMenuSoundFileLoaded, NULL };

u8 gLoopSound0Volume = 0x69;
u8 gLoopSound1Volume = 0x7D;

// .text:0x80062A94 size:0x150
void LoopSound0Task(void) {
    if (gSoundSystem._398 != 0) {
        if (gLoopSounds.playing == 0) {
            gLoopSounds.voice = sndFXStartEx(0x1E4, gLoopSound0Volume, 0x3F, 0);
            gLoopSounds.playing = 1;
            gLoopSounds.stop = 0;
            gLoopSounds.fadeLen = 0;
            gLoopSounds.fadeCount = 0;
        }
        if (gLoopSounds.fadeLen != 0) {
            gLoopSounds.fadeCount++;
            if (gLoopSounds.fadeCount >= gLoopSounds.fadeLen) {
                gLoopSounds.stop = 1;
            } else {
                sndFXCtrl(gLoopSounds.voice, SND_MIDICTRL_VOLUME, gLoopSound0Volume - gLoopSound0Volume * gLoopSounds.fadeCount / gLoopSounds.fadeLen);
            }
        }
        if (gLoopSounds.stop != 0) {
            sndFXKeyOff(gLoopSounds.voice);
            gLoopSounds.stop = 0;
            gLoopSounds.voice = 0;
            gLoopSounds.playing = 0;
            RemoveQueue();
        }
    } else {
        sndFXKeyOff(gLoopSounds.voice);
        gLoopSounds.voice = 0;
        gLoopSounds.stop = 0;
        gLoopSounds.playing = 0;
        OSReport("sound end \n");
        RemoveQueue();
    }
}

// .text:0x80062A74 size:0x20
void LoopSound0Stop(void) {
    gLoopSounds.stop = 1;
    gGameSetup._48B3 = 1;
}

// .text:0x80062A50 size:0x24
void LoopSound0Reset(void) {
    gGameSetup._48B3 = 0;
    gLoopSounds.voice = 0;
    gLoopSounds.stop = 0;
    gLoopSounds.playing = 0;
}

// .text:0x8006295C size:0xF4
void LoopSound1Task(void) {
    if (gSoundSystem._398 != 0) {
        if (gLoopSounds.playing2 == 0) {
            gLoopSounds.voice2 = sndFXStartEx(0, gLoopSound1Volume, 0x3F, 0);
            gLoopSounds.playing2 = 1;
            gLoopSounds.stop2 = 0;
        }
        if (gLoopSounds.stop2 != 0) {
            sndFXKeyOff(gLoopSounds.voice2);
            gLoopSounds.voice2 = 0;
            gLoopSounds.stop2 = 0;
            gLoopSounds.playing2 = 0;
            RemoveQueue();
        }
    } else {
        sndFXKeyOff(gLoopSounds.voice2);
        gLoopSounds.voice2 = 0;
        gLoopSounds.stop2 = 0;
        gLoopSounds.playing2 = 0;
        OSReport("sound end \n");
        RemoveQueue();
    }
}

// .text:0x80062948 size:0x14
void LoopSound1Stop(void) {
    gLoopSounds.stop2 = 1;
}

// .text:0x800628D4 size:0x74
s32 PlayCharSelectVoice(s32 charID) {
    SND_VOICEID voice;
    SND_FXID fid;

    gGameSetup._48AE = 1;
    fid = lbl_80108DF4[CharSoundGroupIndex(charID)];
    voice = sndFXStartEx(fid, lbl_80108B18[0], 0x3F, 0);
    sndFXCtrl(voice, SND_MIDICTRL_REVERB, 0);
    return voice;
}

// .text:0x80062890 size:0x44
s32 StartSoundEffect(s32 id) {
    return sndFXStartEx(gSoundEffectIds[id], gSoundEffectVolumes[id], 0x3F, 0);
}

// .text:0x8006285C size:0x34
BOOL PushMenuSoundGroup(u8* arg) {
    PushSoundGroup(0x20, gSoundSystem.groups[0x25]);
    return 0;
}

// .text:0x8006282C size:0x30
void OnMenuSoundFileLoaded(SoundBankLoad* load, SoundGroupData* data) {
    PushSoundGroup(0x20, gSoundSystem.groups[0x25]);
}

// .text:0x800627F8 size:0x34
BOOL ChallengeMapPushSoundGroup(u8* arg) {
    PushSoundGroup(0x31, gSoundSystem.groups[0x26]);
    return 0;
}

// .text:0x800627C4 size:0x34
BOOL CatalogPushSoundGroup(u8* arg) {
    PushSoundGroup(0, gSoundSystem.groups[4]);
    return 0;
}

// .text:0x80062794 size:0x30
u8 IsSoundEffectPlaying(SND_VOICEID voice) {
    return sndFXCheck(voice) != -1;
}

// .text:0x80062764 size:0x30
void LoadMenuSoundFile(void* arg) {
    lbl_80108B84.owner = arg;
    LoadSoundFile(&lbl_80108B84);
}

// .text:0x80062744 size:0x20
void ResetPadLockCounts(void) {
    lbl_803C663C.depth[3] = 0;
    lbl_803C663C.depth[2] = 0;
    lbl_803C663C.depth[1] = 0;
    lbl_803C663C.depth[0] = 0;
}

// .text:0x800626EC size:0x58
void PadAddLock(s32 port) {
    if (g_d_GameSettings._10 == 0) {
        gPadStep.active[0] = 1;
    } else {
        gPadStep.active[port] = 1;
    }
    lbl_803C663C.depth[port]++;
}

// .text:0x80062674 size:0x78
void PadUnlock(s32 port) {
    lbl_803C663C.depth[port]--;
    if (lbl_803C663C.depth[port] == 0) {
        if (g_d_GameSettings._10 == 0) {
            gPadStep.active[0] = 0;
        } else {
            gPadStep.active[port] = 0;
        }
        gPadStep.step[port] = 0;
    }
}

// .text:0x800625A4 size:0xD0
void RequestMovie(s32 port, s32 step) {
    s32 i;
    s32 state;
    s32 idx = g_d_GameSettings._10 == 0 ? 0 : port;

    if (gPadStep.active[idx]) {
        OSReport("パッド処理拒否中にムービー再生要求あり(%d) Step No %d \n", idx, gPadStep.step[idx]);
    }
    gPadStep.step[port] = step;
    for (state = i = 0; i < 14; i++) {
        gPadStep.rows[i].port[port] = state;
    }
}

// .text:0x80062578 size:0x2C
BOOL NoMovieRequested(void) {
    BOOL ret = FALSE;

    if (gPadStep.step[0] == 0 && gPadStep.step[1] == 0) {
        ret = TRUE;
    }
    return ret;
}
