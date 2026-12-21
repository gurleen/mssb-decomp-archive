#ifndef __STATIC_PAUSE_MENU_H_
#define __STATIC_PAUSE_MENU_H_

#include "static/pad_buttons.h"

typedef struct PauseMenu {
    /* 0x00 */ u16 state;
    /* 0x02 */ s8 team;
    /* 0x03 */ u8 player;
    /* 0x04 */ u8 _04[2];
    /* 0x06 */ u8 _06[2];
    /* 0x08 */ u8 _08[2];
    /* 0x0A */ u8 _0A;
    /* 0x0B */ u8 _0B;
    /* 0x0C */ u8 _0C[2];
    /* 0x0E */ s8 slot[2];
    /* 0x10 */ s8 prevSlot[2];
    /* 0x12 */ u8 _12[2];
    /* 0x14 */ u8 _14[2];
    /* 0x16 */ u8 _16[2];
    /* 0x18 */ u8 _18[2];
    /* 0x1A */ u8 _1A[2];
    /* 0x1C */ u8 _1C[2];
    /* 0x1E */ u8 _1E[2];
    /* 0x20 */ u8 _20[2];
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23[2];
    /* 0x25 */ u8 _25[2];
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _28;
    /* 0x29 */ u8 _29[2];
    /* 0x2B */ u8 _2B[2];
    /* 0x2D */ u8 _2D[2];
    /* 0x2F */ u8 _2F[2];
    /* 0x31 */ u8 _31;
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 overlayTexts[4];
    /* 0x38 */ u8 _38;
    /* 0x39 */ u8 _39[2];
    /* 0x3B */ u8 _3B;
    /* 0x3C */ u8 _3C;
    /* 0x3D */ s8 starCursor;
    /* 0x3E */ s8 prevStarCursor;
    /* 0x3F */ u8 _3F;
    /* 0x40 */ s16 charId;
    /* 0x42 */ u8 texts[3];
    /* 0x45 */ u8 _45;
    /* 0x46 */ u8 _46;
    /* 0x47 */ u8 _47;
    /* 0x48 */ s8 scoutFlagsRequired[9];
    /* 0x51 */ s8 scoutFlagsAchieved[9];
    /* 0x5A */ u8 _5A;
    /* 0x5B */ u8 _5B;
    /* 0x5C */ u8 _5C;
    /* 0x5D */ s8 prevRow;
    /* 0x5E */ s8 row;
    /* 0x5F */ s8 prevStar;
    /* 0x60 */ s8 star;
    /* 0x61 */ u8 inStars;
    /* 0x62 */ u8 starCount;
    /* 0x63 */ u8 _63;
    /* 0x64 */ s16 baseCharId;
    /* 0x66 */ u8 _66[2];
    /* 0x68 */ u8 _68;
    /* 0x69 */ u8 _69;
    /* 0x6A */ u8 playerMode[4];
} PauseMenu; // size: 0x6E

// The end is inferred from the last four player modes and 8-byte alignment.
// Assigning the entire gap up to the stream table changes code generation.
typedef struct PauseState {
    /* 0x00000 */ PadButtons pads[4];
    /* 0x00018 */ u8 swap[2][2];
    /* 0x0001C */ u8 _001C[0xCF38 - 0x1C];
    /* 0x0CF38 */ PauseMenu pause;
    /* 0x0CFA6 */ u8 _CFA6[2];
} PauseState; // size: 0xCFA8

extern PauseState lbl_803297E0;

#endif // !__STATIC_PAUSE_MENU_H_
