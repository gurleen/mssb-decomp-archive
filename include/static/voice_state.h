#ifndef __STATIC_VOICE_STATE_H_
#define __STATIC_VOICE_STATE_H_

#include "mssbTypes.h"

typedef struct CharSelectState {
    /* 0x00 */ u8 _00[0x18];
    /* 0x18 */ s16 _18[4];
    /* 0x20 */ s16 _20[4];
    /* 0x28 */ s8 _28[36];
    /* 0x4C */ s8 _4C[36];
    /* 0x70 */ u8 _70[0x74 - 0x70];
    /* 0x74 */ u8 _74[4];
    /* 0x78 */ u8 _78[4];
    /* 0x7C */ u8 _7C;
    /* 0x7D */ u8 _7D;
    /* 0x7E */ u8 _7E;
    /* 0x7F */ s8 _7F[4];
    /* 0x83 */ u8 _83[9];
    /* 0x8C */ u8 _8C;
    /* 0x8D */ u8 _8D;
    /* 0x8E */ u8 _8E;
    /* 0x8F */ u8 _8F;
    /* 0x90 */ u8 _90;
    /* 0x91 */ s8 _91;
    /* 0x92 */ u8 _92;
    /* 0x93 */ u8 _93;
} CharSelectState; // size: 0x94

typedef struct VoiceState {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02;
    /* 0x03 */ u8 _03;
    /* 0x04 */ u8 _04;
    /* 0x05 */ u8 _05;
    /* 0x06 */ s16 _06;
    /* 0x08 */ s16 _08;
    /* 0x0A */ s16 _0A;
    /* 0x0C */ s16 _0C;
    /* 0x0E */ s16 _0E;
    /* 0x10 */ s16 _10;
    /* 0x12 */ s16 _12;
    /* 0x14 */ s16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ u16 _18;
    /* 0x1A */ s8 _1A;
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
    /* 0x1E */ u8 _1E;
    /* 0x1F */ u8 _1F;
#ifdef __MWERKS__
    // MWLD includes the following CharSelectState in the first common allocation.
    /* 0x20 */ u8 reserved[sizeof(CharSelectState)];
#endif
} VoiceState;

extern VoiceState gMessageWindow;
extern CharSelectState gCharSelectGrid;

#endif // !__STATIC_VOICE_STATE_H_
