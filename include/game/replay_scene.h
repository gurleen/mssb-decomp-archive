#ifndef __GAME_REPLAY_SCENE_H_
#define __GAME_REPLAY_SCENE_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

// Scripted camera cues can move any of the nine fielders or four runners.
// The scene is separate from the snapshot restored by rep_1330.
typedef struct {
    /* 0x00 */ Vec _00;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
    /* 0x24 */ u8 _24[0x28 - 0x24];
    /* 0x28 */ u8 _28;
    /* 0x29 */ u8 _29;
    /* 0x2A */ u8 _2A[0x2C - 0x2A];
} ReplayActor; // size: 0x2C

typedef struct {
    /* 0x000 */ ReplayActor actors[13];
    /* 0x23C */ s16 _23C;
    /* 0x23E */ s16 _23E;
    /* 0x240 */ s16 cues[13];
    /* 0x25A */ s16 _25A;
    /* 0x25C */ u8 active;
    /* 0x25D */ u8 _25D;
    /* 0x25E */ u8 _25E;
    /* 0x25F */ u8 _25F;
    /* 0x260 */ s8 _260;
    /* 0x261 */ u8 _261[13];
    /* 0x26E */ u8 _26E[13];
    /* 0x27B */ s8 _27B;
    /* 0x27C */ s8 _27C;
    /* 0x27D */ u8 _27D;
    /* 0x27E */ s8 _27E;
    /* 0x27F */ s8 _27F;
    /* 0x280 */ s8 _280;
    /* 0x281 */ u8 _281[3];
} ReplayScene; // size: 0x284

extern ReplayScene* lbl_3_common_bss_1323C;
extern ReplayScene lbl_3_common_bss_134C4;

#endif // !__GAME_REPLAY_SCENE_H_
