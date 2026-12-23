#ifndef _DOLPHIN_CP_FRUSTUM_H_
#define _DOLPHIN_CP_FRUSTUM_H_

#include "Dolphin/mtx.h"

typedef struct Frustum {
    /* 0x00 */ Vec corners[8];
    /* 0x60 */ Mtx44 projection;
    /* 0xA0 */ f32 nearZ;
    /* 0xA4 */ f32 farZ;
} Frustum; // size: 0xA8

extern Frustum lbl_803CB1FC[4];

s32 QuadIntersectsBox(Vec* face, Vec* box);
void CullViewSetFrustum(s32 index, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ, f32 focal);
s32 CullViewTestBox(s32 index, Vec* corners, Mtx mtx);

#endif
