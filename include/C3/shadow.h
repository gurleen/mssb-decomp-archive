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

void ShadowCopyTexture(void);
void ShadowDrawEntry(void* model);
void ShadowDrawCasters(void* models);
void ShadowBeginPass(struct ModelTable* table, ShadowCamera* camera);
void AddShadowBoundsPoint(Vec pos);
u8 GetDrawShadows(void);
void DrawShadows(u8 enable);
void ShadowSetLightDir(u8 index, const Vec* pos);
void ShadowSetUpVectorFlipped(s32 alt);
void ShadowSetSetupCallback(ShadowSetupCallback setup);
void ShadowSetDrawCallback(ShadowCallback draw);

#endif // _C3_SHADOW_H_
