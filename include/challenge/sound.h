#ifndef __CHALLENGE_SOUND_H_
#define __CHALLENGE_SOUND_H_

#include "mssbTypes.h"
#include "musyx/musyx.h"

typedef struct ChallengeSoundMenu {
    /* 0x00 */ s8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02[0xC - 0x2];
    /* 0x0C */ s32 _0C;
    /* 0x10 */ u8 _10[0x24 - 0x10];
    /* 0x24 */ s32 _24[11];
} ChallengeSoundMenu; // size: 0x50

extern ChallengeSoundMenu lbl_1_common_bss_49A78;

// A MusyX listener at 0x00 and emitter at 0x90, with the vectors passed for them
typedef struct ChallengeSoundState {
    /* 0x00 */ SND_LISTENER listener;
    /* 0x90 */ SND_EMITTER emitter;
    /* 0xE0 */ u8 active;
} ChallengeSoundState; // size: 0xE4

extern ChallengeSoundState lbl_1_common_bss_49994;

typedef struct ChallengeEmitterParams {
    /* 0x00 */ f32 maxDis;
    /* 0x04 */ f32 comp;
    /* 0x08 */ f32 maxVol;
    /* 0x0C */ f32 minVol;
    /* 0x10 */ u16 fxid;
} ChallengeEmitterParams; // size: 0x14

extern ChallengeEmitterParams lbl_1_common_bss_49980;

typedef struct ChallengeListenerParams {
    /* 0x00 */ f32 front;
    /* 0x04 */ f32 back;
    /* 0x08 */ f32 speed;
    /* 0x0C */ u8 vol;
} ChallengeListenerParams; // size: 0x10

extern ChallengeListenerParams lbl_1_common_bss_49970;

#endif // !__CHALLENGE_SOUND_H_
