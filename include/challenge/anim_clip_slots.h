#ifndef __CHALLENGE_ANIM_CLIP_SLOTS_H_
#define __CHALLENGE_ANIM_CLIP_SLOTS_H_

#include "static/anim_state.h"

void AnimSubReset(AnimSub* p);
AnimClip* AnimClipSlotLoad(AnimClipSrc* header, s32 index);
AnimSub* AnimSubSlotSetClip(AnimClip* clip, s32 index);

#endif // !__CHALLENGE_ANIM_CLIP_SLOTS_H_
