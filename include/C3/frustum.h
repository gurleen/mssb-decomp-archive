#ifndef _DOLPHIN_CP_FRUSTUM_H_
#define _DOLPHIN_CP_FRUSTUM_H_

#include "Dolphin/mtx.h"

s32 fn_800B81C0(Vec* face, Vec* box);
void fn_800B806C(s32 index, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ, f32 focal);
s32 fn_800B7D3C(s32 index, Vec* corners, Mtx mtx);

#endif
