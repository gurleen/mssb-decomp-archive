#ifndef __STATIC_TEAM_SETUP_H_
#define __STATIC_TEAM_SETUP_H_

#include "mssbTypes.h"

typedef struct MbRosterEntry {
    /* 0x00 */ u8 _00[0x1E];
    /* 0x1E */ u8 _1E[2];
    /* 0x20 */ s32 _20;
    /* 0x24 */ s16 charId;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _28[2];
    /* 0x2A */ u8 _2A[2];
    /* 0x2C */ u8 _2C;
    /* 0x2D */ u8 _2D;
    /* 0x2E */ u8 _2E;
    /* 0x2F */ u8 _2F;
    /* 0x30 */ u8 _30;
    /* 0x31 */ u8 attribute;
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 _34;
    /* 0x35 */ u8 _35[2];
    /* 0x37 */ u8 _37[4];
    /* 0x3B */ u8 chemistry[0x36];
    /* 0x71 */ u8 _71;
    /* 0x72 */ u8 _72[2];
    /* 0x74 */ u16 _74[21];
    /* 0x9E */ u8 _9E[2];
} MbRosterEntry; // size: 0xA0

typedef struct PadButtons {
    /* 0x0 */ u16 held;
    /* 0x2 */ u16 pressed;
    /* 0x4 */ u16 repeat;
} PadButtons; // size: 0x6

typedef struct TeamSetup {
    /* 0x0000 */ MbRosterEntry chars[12][9];
    /* 0x4380 */ u8 lineups[12][4][18];
    /* 0x46E0 */ s32 captains[2];
    /* 0x46E8 */ void* _46E8;
    /* 0x46EC */ void* _46EC;
    /* 0x46F0 */ void* _46F0;
    /* 0x46F4 */ void* _46F4;
    /* 0x46F8 */ s8 ports[4];
    /* 0x46FC */ s8 _46FC[4];
    /* 0x4700 */ u8 setupFlags[8];
    /* 0x4708 */ u8 _4708;
    /* 0x4709 */ u8 captainSlots[2];
    /* 0x470B */ u8 _470B[2];
    /* 0x470D */ s8 logos[2];
    /* 0x470F */ u8 stars[2];
    /* 0x4711 */ u8 _4711;
    /* 0x4712 */ u8 _4712[2];
    /* 0x4714 */ u8 _4714[0x4728 - 0x4714];
    /* 0x4728 */ u8 _4728;
    /* 0x4729 */ u8 _4729;
    /* 0x472A */ u8 _472A;
    /* 0x472B */ u8 _472B;
    /* 0x472C */ PadButtons pads[4];
    /* 0x4744 */ u8 _4744[0x4754 - 0x4744];
    /* 0x4754 */ u8 _4754;
    /* 0x4755 */ u8 _4755;
    /* 0x4756 */ u8 _4756;
    /* 0x4757 */ u8 _4757[54];
    /* 0x478D */ u8 _478D[2][54];
    /* 0x47F9 */ s8 _47F9[2][9][9];
    /* 0x489B */ u8 _489B[2][9];
    /* 0x48AD */ u8 _48AD;
    /* 0x48AE */ u8 _48AE;
    /* 0x48AF */ u8 _48AF;
    /* 0x48B0 */ u8 _48B0;
    /* 0x48B1 */ u8 _48B1;
    /* 0x48B2 */ u8 _48B2;
    /* 0x48B3 */ u8 _48B3;
    /* 0x48B4 */ u8 _48B4;
    /* 0x48B5 */ u8 _48B5[0x48C0 - 0x48B5];
} TeamSetup; // size: 0x48C0

extern TeamSetup lbl_8034E9A0;

#endif // !__STATIC_TEAM_SETUP_H_
