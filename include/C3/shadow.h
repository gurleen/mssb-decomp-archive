#ifndef _C3_SHADOW_H_
#define _C3_SHADOW_H_

#include "Dolphin/mtx.h"

struct ModelTable;
struct ShadowState;

typedef struct ShadowCamera {
    /* 0x00 */ Vec eye;
    /* 0x0C */ Vec up;
    /* 0x18 */ Vec target;
    /* 0x24 */ f32 _24[7];
    /* 0x40 */ Mtx view;
    /* 0x70 */ u8 _70[0xE4 - 0x70];
} ShadowCamera; // size: 0xE4

// The draw callback accepts both character slots and stadium models.
typedef void (*ShadowCallback)(void* model, MtxPtr view);
typedef void (*ShadowSetupCallback)(struct ModelTable** table, struct ShadowState* state);

void fn_800BDEA0(void);
void fn_800BDF70(void* model);
void fn_800BDFE0(void* models);
void fn_800BE09C(struct ModelTable* table, ShadowCamera* camera);
void fn_800BEA04(Vec pos);
u8 GetDrawShadows(void);
void DrawShadows(u8 enable);
void fn_800BEBCC(u8 index, const Vec* pos);
void fn_800BEC00(s32 alt);
void fn_800BF048(ShadowSetupCallback setup);
void fn_800BF058(ShadowCallback draw);

#endif // _C3_SHADOW_H_
