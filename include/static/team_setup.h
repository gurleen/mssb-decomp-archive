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
    /* 0x4380 */ u8 _4380[12][0x48];
    /* 0x46E0 */ s32 captains[2];
    /* 0x46E8 */ u8 _46E8[0x46F8 - 0x46E8];
    /* 0x46F8 */ s8 ports[4];
    /* 0x46FC */ u8 _46FC[0x4704 - 0x46FC];
    /* 0x4704 */ u8 _4704;
    /* 0x4705 */ u8 _4705[0x4709 - 0x4705];
    /* 0x4709 */ u8 captainSlots[2];
    /* 0x470B */ u8 _470B[2];
    /* 0x470D */ s8 logos[2];
    /* 0x470F */ u8 stars[2];
    /* 0x4711 */ u8 _4711;
    /* 0x4712 */ u8 _4712[0x472C - 0x4712];
    /* 0x472C */ PadButtons pads[4];
    /* 0x4744 */ u8 _4744[0x4756 - 0x4744];
    /* 0x4756 */ u8 _4756;
    /* 0x4757 */ u8 _4757[54];
    /* 0x478D */ u8 _478D[2][54];
    /* 0x47F9 */ s8 _47F9[2][9][9];
    /* 0x489B */ u8 _489B[2][9];
    /* 0x48AD */ u8 _48AD;
    /* 0x48AE */ u8 _48AE;
    /* 0x48AF */ u8 _48AF;
    /* 0x48B0 */ u8 _48B0;
    /* 0x48B1 */ u8 _48B1[2];
    /* 0x48B3 */ u8 _48B3;
    /* 0x48B4 */ u8 _48B4[0x48C0 - 0x48B4];
} TeamSetup; // size: 0x48C0

extern TeamSetup lbl_8034E9A0;

#endif // !__STATIC_TEAM_SETUP_H_
