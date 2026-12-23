#include "challenge/anim_clip_slots.h"
#include "challenge/work.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"

u8 lbl_1_data_108E0[8] = { 1, 1 };
u16 lbl_1_bss_47052;
u16 lbl_1_bss_47050;

static inline void AnimSubSetFlag1(AnimSub* p, u8 v) {
    if (p != NULL) {
        p->_11_1 = v;
    }
}

static inline void AnimSubSetFlag3(AnimSub* p, u8 v) {
    if (p != NULL) {
        p->_11_3 = v;
    }
}

// .text:0xB0 size:0xFC
AnimSub* AnimSubSlotSetClip(AnimClip* clip, s32 index) {
    AnimSub* p;

    if (clip == NULL) {
        return NULL;
    }
    if (lbl_1_data_108E0[0] != 0) {
        lbl_1_data_108E0[0] = 0;
    }
    AnimSubReset(&lbl_1_common_bss_4BC30[index]);
    p = &lbl_1_common_bss_4BC30[index];
    lbl_1_common_bss_4BC30[index].clips[0].length = clip->length;
    lbl_1_common_bss_4BC30[index].clips[0].keyCount = clip->keyCount;
    lbl_1_common_bss_4BC30[index].clips[0].keys = clip->keys;
    lbl_1_bss_47052 = clip->length;
    lbl_1_bss_47050 = clip->keyCount;
    return p;
}

// .text:0x80 size:0x30
AnimClip* AnimClipSlotLoad(AnimClipSrc* header, s32 index) {
    AnimClip* ref = &lbl_1_common_bss_4C6F8[index];

    ref->length = header->length;
    ref->keyCount = header->keyCount;
    ref->keys = (AnimKey*)(header + 1);
    return ref;
}

// .text:0x0 size:0x80
void AnimSubReset(AnimSub* p) {
    p->frame = 0.0f;
    p->speed = 1.0f;
    p->_08 = 1;
    p->clipIndex = 0;
    p->key = 0;
    p->loops = -1;
    p->_10 = 1;
    p->_14 = 0;
    p->active = 1;
    AnimSubSetFlag1(p, 3);
    AnimSubSetFlag3(p, 3);
}
