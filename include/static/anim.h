#ifndef __STATIC_ANIM_H_
#define __STATIC_ANIM_H_

#include "mssbTypes.h"

struct AnimFile;
struct AnimSub;
struct AnimState;
struct Model;

u32 AnimCursor_KeyFlags(struct AnimSub* anim);
void AnimApplyKeys(struct Model* model, struct AnimFile* file, struct AnimSub* anim, int clipOverride);
void AnimHdr_Bind(struct AnimFile* file, struct Model* model);
int AnimCursor_Advance(struct AnimSub* anim);
void AnimHdr_Relocate(struct AnimFile* file);
void AnimInst_SetClip(struct AnimState* state, int set, int index);
void AnimInst_Init(void* file, struct AnimState* state);

#endif // !__STATIC_ANIM_H_
