#ifndef __STATIC_SELECTION_STATE_H_
#define __STATIC_SELECTION_STATE_H_

#include "mssbTypes.h"

typedef struct ModeCursors {
    /* 0x00 */ s16 cursor[4];
    /* 0x08 */ u8 _08[0x15 - 0x8];
    /* 0x15 */ u8 _15;
} ModeCursors; // size: 0x16

typedef struct ModeFlags {
    /* 0x00 */ u8 _00[4];
    /* 0x04 */ u8 _04[4];
    /* 0x08 */ u8 _08[4];
} ModeFlags; // size: 0xC

typedef struct ModeSelect {
    /* 0x00 */ u8 _00[0x2C];
    /* 0x2C */ u16 _2C;
    /* 0x2E */ u8 _2E;
    /* 0x2F */ u8 _2F;
    /* 0x30 */ u16 _30;
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 _34;
    /* 0x35 */ u8 _35;
    /* 0x36 */ u8 _36;
    /* 0x37 */ u8 dir[4];
    /* 0x3B */ s8 option[5];
    /* 0x40 */ s8 prevOption[5];
    /* 0x45 */ s8 toggle[4][4];
    /* 0x55 */ s8 prevToggle[4][4];
    /* 0x65 */ s8 cursor[4];
    /* 0x69 */ s8 prevCursor[4];
    /* 0x6D */ u8 _6D[3];
} ModeSelect; // size: 0x70

typedef struct TeamSelection {
    /* 0x00 */ u8 _00[2];
    /* 0x02 */ s8 character[2][9];
    /* 0x14 */ s8 position[2][9];
    /* 0x26 */ u8 chemistry[2][9];
    /* 0x38 */ s8 _38[2][9];
    /* 0x4A */ s8 _4A[2][9];
} TeamSelection; // size: 0x5C

extern ModeCursors lbl_803C5EE0;
extern ModeFlags lbl_803C5EF8;
extern ModeSelect lbl_803C5F04;
extern TeamSelection lbl_803C6724;

#endif // !__STATIC_SELECTION_STATE_H_
