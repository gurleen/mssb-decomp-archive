#ifndef __CHALLENGE_WORK_H_
#define __CHALLENGE_WORK_H_

#include "static/anim_state.h"

typedef struct ChallengeSelection {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ u8 _10;
} ChallengeSelection; // size: 0x14

extern ChallengeSelection lbl_1_common_bss_47674;

typedef struct ChallengeFlags {
    /* 0x00 */ s16 _00;
    /* 0x02 */ u8 _02[10];
    /* 0x0C */ u8 _0C;
    /* 0x0D */ u8 _0D[0x10 - 0xD];
} ChallengeFlags; // size: 0x10

extern ChallengeFlags lbl_1_common_bss_47698;

// Capacity up to the next known symbol. The two arrays have different strides.
extern AnimSub lbl_1_common_bss_4BC30[0xAC8 / sizeof(AnimSub)];
extern AnimClip lbl_1_common_bss_4C6F8[5];

#endif // !__CHALLENGE_WORK_H_
