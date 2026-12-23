#ifndef __GAME_SPRITE_BURST_FX_H_
#define __GAME_SPRITE_BURST_FX_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct KeyframeSprite;

BOOL SpriteBurstDraw(void);
f32 ChannelSetBuildMatrix(struct KeyframeSprite* anim, int frame, Mtx m, f32 t);
void SpriteBurstSetFinished(void);

typedef struct SpriteAnimKey {
    /* 0x00 */ f32 value;
    /* 0x04 */ f32 amplitude;
    /* 0x08 */ u16 type : 4;
    /* 0x08 */ u16 frame : 12;
    /* 0x0A */ u8 _A;
    /* 0x0B */ u8 _B;
} SpriteAnimKey; // size: 0xC

typedef struct SpriteAnim {
    /* 0x00 */ f32 _00[4];
    /* 0x10 */ u16 _10;
    /* 0x12 */ u16 _12;
    /* 0x14 */ SpriteAnimKey* keys[8];
    /* 0x34 */ u8 counts[8];
    /* 0x3C */ u8 current[8];
} SpriteAnim; // size: 0x44

typedef struct SpriteAnimSet {
    /* 0x00 */ SpriteAnim* anims;
    /* 0x04 */ void** _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 time;
} SpriteAnimSet; // size: 0x18

#endif // !__GAME_SPRITE_BURST_FX_H_
