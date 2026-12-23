#ifndef __GAME_kinoko_H_
#define __GAME_kinoko_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"

// Named after the panic message in KinokoRibbonEffectPos
typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec _0C;
    /* 0x18 */ Vec _18;
    /* 0x24 */ u8 color[4];
    /* 0x28 */ u8 colorFrom;
    /* 0x29 */ u8 colorTo;
    /* 0x2A */ u8 _2A;
} RibbonEffect;

void KinokoTevHook(void* arg0, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* arg4, u8* arg5);
void KinokoTexAnimate(void);
void fn_3_1695A0(void);
void KinokoApplyTevHook(s8 arg0, u8 arg1);
void KinokoBuildTextures(void);
void KinokoQuadsDrawSetup(void);
void KinokoQuadsDraw(void);
void KinokoRibbonEmitQuads(RibbonEffect* ribbon, u32* count);
void KinokoRibbonBuildEdges(RibbonEffect* ribbon);
void KinokoRibbonsTask(void);
void KinokoRibbonEffectPos(Vec* pos, s8 id);
void KinokoRibbonUpdatePoint(RibbonEffect* ribbon, s8 id, int frame);
void KinokoRibbonsInitPoints(void);
void KinokoRibbonsStart(s8 arg0);

#endif // !__GAME_kinoko_H_
