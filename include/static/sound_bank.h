#ifndef __STATIC_SOUND_BANK_H_
#define __STATIC_SOUND_BANK_H_

#include "mssbTypes.h"
#include "musyx/musyx.h"

// A sound group file once loaded: offsets that FixupRelocHeader turns into pointers
typedef struct SoundGroupData {
    /* 0x00 */ void* proj;
    /* 0x04 */ u32 _04;
    /* 0x08 */ void* sdir;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ void* pool;
    /* 0x14 */ u32 _14;
    /* 0x18 */ void* samples;
} SoundGroupData;

typedef struct SoundTaskState {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 state;
    /* 0x12 */ u16 priority;
} SoundTaskState;

typedef struct SoundBankLoad {
    /* 0x00 */ s32 group;
    /* 0x04 */ void (*onLoad)(struct SoundBankLoad* task, SoundGroupData* data);
    /* 0x08 */ SoundTaskState* owner;
} SoundBankLoad;

typedef struct SoundBank {
    /* 0x000 */ s32 _000;
    union {
        struct {
            /* 0x004 */ SoundGroupData* groups[0x30];
            /* 0x0C4 */ SND_AUX_REVERBHI reverb;
        };
        // Challenge has 50 files. Its last two slots overlap the start of reverb.
        /* 0x004 */ SoundGroupData* challengeGroups[50];
    };
    /* 0x2A4 */ SND_AUX_CHORUS chorus;
    /* 0x340 */ u8 groupIds[0x50];
    /* 0x390 */ u8 groupCount;
    /* 0x391 */ u8 musicVolume;
    /* 0x392 */ u8 fxVolume;
    /* 0x393 */ u8 _393[0x396 - 0x393];
    /* 0x396 */ u8 outputMode;
    /* 0x397 */ u8 channelMode;
    /* 0x398 */ u8 _398;
    /* 0x399 */ u8 _399;
    /* 0x39A */ u8 _39A;
    /* 0x39B */ u8 _39B;
} SoundBank; // size: 0x39C

extern SoundBank gSoundSystem;

// Each frame the loader calls back with its state byte until the callback returns zero.
typedef BOOL (*SoundGroupCallback)(u8* arg);

BOOL PushSoundGroup(u16 group, SoundGroupData* data);
BOOL PushDefaultSoundGroup(u8* arg);
void QueueSoundFileLoad(u8 group, SoundGroupCallback callback);

#endif // !__STATIC_SOUND_BANK_H_
