#ifndef __STATIC_LOOKAT_H_
#define __STATIC_LOOKAT_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void TurnBoneToPointPostStub(s32 index, void* data, f32 arg2);
void TurnBoneToPoint(s32 index, Vec* target);

#endif // !__STATIC_LOOKAT_H_
