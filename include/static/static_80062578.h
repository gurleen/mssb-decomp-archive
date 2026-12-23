#ifndef __STATIC_STATIC_80062578_H_
#define __STATIC_STATIC_80062578_H_

#include "mssbTypes.h"
#include "musyx/musyx.h"

struct SoundBankLoad;
struct SoundGroupData;

// Menu and lineup animations take locks while they consume pad input.
typedef struct PadLock {
    /* 0x00 */ u8 mode;
    /* 0x01 */ struct {
        u8 port[6];
    } rows[14];
    /* 0x55 */ u8 active[4];
    /* 0x59 */ u8 teamForPort[4];
    /* 0x5D */ u8 step[4];
    /* 0x61 */ u8 _61[3];
} PadLock; // size: 0x64

typedef struct LoopSounds {
    /* 0x00 */ SND_VOICEID voice;
    /* 0x04 */ u8 playing;
    /* 0x05 */ u8 stop;
    /* 0x06 */ u8 fadeLen;
    /* 0x07 */ u8 fadeCount;
    /* 0x08 */ SND_VOICEID voice2;
    /* 0x0C */ u8 playing2;
    /* 0x0D */ u8 stop2;
} LoopSounds; // size: 0x10

typedef struct PadLockCounts {
    s32 depth[4];
#ifdef __MWERKS__
    // MWLD reserves the size of the following common symbol here as well.
    // See docs/common_bss.md for the original layout.
    u8 reserved[sizeof(PadLock)];
#endif
} PadLockCounts;

extern PadLockCounts lbl_803C663C;
extern PadLock lbl_803C66B0;
extern LoopSounds lbl_803C6714;

BOOL NoMovieRequested(void);
void RequestMovie(s32 port, s32 step);
void PadUnlock(s32 port);
void fn_800626EC(s32 port);
void fn_80062744(void);
void LoadMenuSoundFile(void* arg);
u8 IsSoundEffectPlaying(SND_VOICEID voice);
BOOL CatalogPushSoundGroup(u8* arg);
BOOL ChallengeMapPushSoundGroup(u8* arg);
void fn_8006282C(struct SoundBankLoad* load, struct SoundGroupData* data);
BOOL fn_8006285C(u8* arg);
s32 StartSoundEffect(s32 id);
s32 PlayCharSelectVoice(s32 charID);
void LoopSound1Stop(void);
void LoopSound1Task(void);
void initializeUnknown(void);
void LoopSound0Stop(void);
void LoopSound0Task(void);

#endif // !__STATIC_STATIC_80062578_H_
