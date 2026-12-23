#ifndef __STATIC_CHARACTER_H_
#define __STATIC_CHARACTER_H_

#include "mssbTypes.h"

struct ModelActor;

typedef struct CharacterEntry {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 baseId;
    /* 0x2 */ u8 set;
    /* 0x3 */ u8 isBase;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
} CharacterEntry; // size: 0x6

extern f32 charSizeMultipliers[54][2];
extern f32 lbl_800E84B0[13][3];
extern u8 lbl_800E854C[12];
extern CharacterEntry gCharInfoTable[54];
extern u8 lbl_800E869C[]; // 32 entries, see RecordDebugMenuTask
extern s8 lbl_800E86F0[12];
extern u8 lbl_803CB748[6];

BOOL IsCharacterUnlocked(s32 id);
s32 PickPoseAnimation(struct ModelActor* actor, s32 part);

#endif // !__STATIC_CHARACTER_H_
