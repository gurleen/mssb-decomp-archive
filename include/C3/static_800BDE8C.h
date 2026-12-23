#ifndef _C3_STATIC_800BDE8C_H_
#define _C3_STATIC_800BDE8C_H_

#include "C3/charPipeline.h"
#include "C3/shadow.h"
#include "C3/static_800BD478.h"

typedef struct ShadowEntry {
    /* 0x00 */ Vec eye;
    /* 0x0C */ Vec up;
    /* 0x18 */ Vec target;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 near;
    /* 0x30 */ f32 far;
    /* 0x34 */ Vec pos;
    /* 0x40 */ Mtx view;
    /* 0x70 */ Mtx44 proj;
    /* 0xB0 */ Mtx mtx;
} ShadowEntry; // size: 0xE0

typedef struct ShadowRange {
    /* 0x00 */ f32 min;
    /* 0x04 */ f32 max;
} ShadowRange;

typedef struct ShadowState {
    /* 0x00 */ u8 enabled;
    /* 0x01 */ u8 count;
    /* 0x02 */ u8 _02[0x4 - 0x2];
    /* 0x04 */ void** copyBuf;
    /* 0x08 */ GXTexObj* texObj;
    /* 0x0C */ GXTlutObj* tlut;
    /* 0x10 */ u16* tlutData;
    /* 0x14 */ ShadowEntry* entries;
    /* 0x18 */ ShadowSetupCallback setup;
    /* 0x1C */ ShadowCallback draw;
    /* 0x20 */ void (*_20)(MtxPtr view, s32 arg1);
    /* 0x24 */ u16 _24;
    /* 0x26 */ u8 _26[2];
    /* 0x28 */ ShadowRange range[3];
    /* 0x40 */ Vec center;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ s8 _4D;
} ShadowState; // size: 0x50

void ShadowSetMode(u32 arg0);
void ShadowSetupCamera(ShadowEntry* shadow, ShadowCamera* camera);
void ComputeViewGroundBounds(Mtx view, f32 width, f32 height, f32 nearZ, f32 farZ, f32 focal);
void ResetShadowBounds(void);
MtxPtr GetShadowLightMtx(u8 index);
u8 ShadowIsEnabled(void);
void ShadowInitBuffers(u8 count);
void LoadShadowTlut(void);
void ShadowSetMatrixCallback(void (*arg0)(MtxPtr view, s32 arg1));
ShadowState* GetShadowState(void);

#endif // _C3_STATIC_800BDE8C_H_
