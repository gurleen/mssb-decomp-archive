#include "challenge/rep_7920.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"

extern AnimSub lbl_1_common_bss_4BC30[];
extern AnimClip lbl_1_common_bss_4C6F8[];

u8 lbl_1_data_108E0[8] = { 1, 1 };
u16 lbl_1_bss_47052;
u16 lbl_1_bss_47050;

static inline void fn_1_26B7C_inline1(AnimSub* p, u8 v) {
    if (p != NULL) {
        p->_11_1 = v;
    }
}

static inline void fn_1_26B7C_inline2(AnimSub* p, u8 v) {
    if (p != NULL) {
        p->_11_3 = v;
    }
}

// .text:0xB0 size:0xFC
AnimSub* fn_1_26C2C(AnimClip* clip, s32 index) {
    AnimSub* p;

    if (clip == NULL) {
        return NULL;
    }
    if (lbl_1_data_108E0[0] != 0) {
        lbl_1_data_108E0[0] = 0;
    }
    fn_1_26B7C(&lbl_1_common_bss_4BC30[index]);
    p = &lbl_1_common_bss_4BC30[index];
    lbl_1_common_bss_4BC30[index].clips[0].length = clip->length;
    lbl_1_common_bss_4BC30[index].clips[0].keyCount = clip->keyCount;
    lbl_1_common_bss_4BC30[index].clips[0].keys = clip->keys;
    lbl_1_bss_47052 = clip->length;
    lbl_1_bss_47050 = clip->keyCount;
    return p;
}

// .text:0x80 size:0x30
AnimClip* fn_1_26BFC(AnimClipSrc* header, s32 index) {
    AnimClip* ref = &lbl_1_common_bss_4C6F8[index];

    ref->length = header->length;
    ref->keyCount = header->keyCount;
    ref->keys = (AnimKey*)(header + 1);
    return ref;
}

// .text:0x0 size:0x80
void fn_1_26B7C(AnimSub* p) {
    p->frame = 0.0f;
    p->speed = 1.0f;
    p->_08 = 1;
    p->clipIndex = 0;
    p->key = 0;
    p->loops = -1;
    p->_10 = 1;
    p->_14 = 0;
    p->active = 1;
    fn_1_26B7C_inline1(p, 3);
    fn_1_26B7C_inline2(p, 3);
}
