#ifndef __STATIC_CHARACTER_H_
#define __STATIC_CHARACTER_H_

#include "mssbTypes.h"

struct ModelActor;

typedef struct CharacterEntry {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ u8 set;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
} CharacterEntry; // size: 0x6

extern CharacterEntry lbl_800E8558[54];
extern u8 lbl_803CB748[6];

BOOL fn_80024C04(s32 id);
s32 fn_80024C6C(struct ModelActor* actor, s32 part);

#endif // !__STATIC_CHARACTER_H_
