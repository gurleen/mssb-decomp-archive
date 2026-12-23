#ifndef __GAME_STADIUM_STATE_H_
#define __GAME_STADIUM_STATE_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct StadiumObject1D58;
struct StadiumSort1D58;
struct LITObj;

typedef struct {
    /* 0x00 */ struct StadiumObject1D58* _00;
    /* 0x04 */ struct StadiumObject1D58* _04;
    /* 0x08 */ void* _08;
    /* 0x0C */ void* _0C;
    /* 0x10 */ void* _10;
    /* 0x14 */ struct StadiumSort1D58* _14;
    /* 0x18 */ void (*_18)(void);
    /* 0x1C */ void (*_1C)(void);
    /* 0x20 */ union {
        struct LITObj* _20[4];
        s32 _20i[4]; // stage units store these as integers
    };
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32* _34;
    /* 0x38 */ void* _38;
    /* 0x3C */ u32* _3C;
    /* 0x40 */ u16* _40;
    /* 0x44 */ s32* _44;
    /* 0x48 */ Vec* _48;
    /* 0x4C */ Vec _4C;
    /* 0x58 */ Vec _58;
    /* 0x64 */ s16 numAreas;
    /* 0x66 */ s16 randomSeed;
    /* 0x68 */ s16 savedRandomSeed;
    /* 0x6A */ u8 _6A;
    /* 0x6B */ u8 _6B;
    /* 0x6C */ u8 _6C;
    /* 0x6D */ u8 _6D;
} StadiumState; // size: 0x70

extern StadiumState g_StadiumObjState;

#endif // !__GAME_STADIUM_STATE_H_
