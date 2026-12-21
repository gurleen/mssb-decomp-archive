#ifndef __STATIC_PARTICLE_TABLES_H_
#define __STATIC_PARTICLE_TABLES_H_

#include "types.h"

typedef struct FlareParams {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ s32 _18[8];
    /* 0x38 */ s32 r;
    /* 0x3C */ s32 g;
    /* 0x40 */ s32 b;
} FlareParams; // size: 0x44

extern u16 lbl_800F7860[7][2];
extern FlareParams lbl_800F787C;

#endif
