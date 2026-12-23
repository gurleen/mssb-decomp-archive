#ifndef __GAME_EFFECTS_STATE_H_
#define __GAME_EFFECTS_STATE_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"
#include "static/texture_desc.h"

typedef struct {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0x10 - 0x4];
    /* 0x10 */ s16 _10;
    /* 0x12 */ u16 _12;
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ s16 _18;
} StadiumFxTask;

typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s16 textureIndex;
    /* 0x0E */ u8 type;
    /* 0x0F */ u8 depthMode;
} StadiumFlareKey; // size: 0x10

typedef struct {
    /* 0x00 */ u8 _00[0x4];
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
    /* 0x1C */ u8 _1C[0x20 - 0x1C];
    /* 0x20 */ s16 _20;
    /* 0x22 */ u8 _22[0x26 - 0x22];
    /* 0x26 */ u8 visible;
    /* 0x27 */ u8 _27;
} StadiumFxProp; // size: 0x28

typedef struct {
    /* 0x00 */ void* actor;
    /* 0x04 */ void* anim;
    /* 0x08 */ u8 _08[0xE - 0x8];
    /* 0x0E */ u16 _0E;
    /* 0x10 */ u8 _10[0x60 - 0x10];
    /* 0x60 */ f32 _60;
    /* 0x64 */ u8 _64[0x90 - 0x64];
} StadiumFxActor; // size: 0x90

typedef struct {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ StadiumFxActor models[7];
} StadiumFxActorTable;

typedef struct {
    /* 0x00 */ void* _00;
    /* 0x04 */ u8 _04[0x2C - 0x4];
    /* 0x2C */ void* _2C;
    /* 0x30 */ u8 _30[0x5C - 0x30];
} StadiumFxAnim; // size: 0x5C

// Animation cursors inside StadiumFxState._014, offset 0xC from its elements.
typedef struct StadiumFxCursor {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ u8 _08[0xC - 0x8];
    /* 0x0C */ u16 _0C;
    /* 0x0E */ u8 _0E[0x18 - 0xE];
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _1A[0x20 - 0x1A];
    /* 0x20 */ u32 _20;
    /* 0x24 */ u8 _24[0x5C - 0x24];
} StadiumFxCursor; // size: 0x5C

typedef struct {
    /* 0x00 */ void* files[6];
    /* 0x18 */ u8* _18;
} StadiumFxFiles;

typedef struct {
    /* 0x00 */ TextureDesc* textures;
    /* 0x04 */ StadiumFlareKey* keys;
    /* 0x08 */ Vec pos;
    /* 0x14 */ u32 frame;
    /* 0x18 */ u32 period;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ u8 _2C;
    /* 0x2D */ u8 visible;
    /* 0x2E */ u8 _2E;
    /* 0x2F */ u8 _2F;
    /* 0x30 */ StadiumFxProp marker;
} StadiumSunState; // size: 0x58

typedef struct {
    /* 0x000 */ StadiumFxTask* _000;
    /* 0x004 */ void* _004;
    /* 0x008 */ StadiumFxFiles* _008;
    /* 0x00C */ u32* _00C;
    /* 0x010 */ StadiumFxActorTable* _010;
    /* 0x014 */ union {
        StadiumFxAnim _014[10];
        struct {
            u8 _014pad[0x20 - 0x14];
            StadiumFxCursor cursors[5]; // at 0x20
        };
    };
    /* 0x3AC */ u32 _3AC;
    /* 0x3B0 */ u8 _3B0;
    /* 0x3B1 */ u8 _3B1;
    /* 0x3B2 */ u8 _3B2[0x3B4 - 0x3B2];
    /* 0x3B4 */ StadiumSunState effects;
    /* 0x40C */ s32 _40C[3];
    /* 0x418 */ u8 _418;
    /* 0x419 */ u8 _419;
    /* 0x41A */ u8 _41A[0x41C - 0x41A];
    /* 0x41C */ Vec _41C;
    /* 0x428 */ Vec _428[2];
    /* 0x440 */ Vec _440;
    /* 0x44C */ Vec _44C;
    /* 0x458 */ Vec _458;
    /* 0x464 */ union {
        struct {
            s16 _464;
            u8 _466;
            u8 _467[0x470 - 0x467];
        };
        struct {
            u8 _464pad[4];
            u32 _468; // at 0x468
        };
    };
    /* 0x470 */ u8 _470;
    /* 0x471 */ u8 _471;
    /* 0x472 */ u8 _472[5];
    /* 0x477 */ u8 _477[2];
    /* 0x479 */ u8 _479;
    /* 0x47A */ u16 _47A[2];
    /* 0x47E */ u8 _47E[0x480 - 0x47E];
} StadiumFxState; // size: 0x480

extern StadiumFxState gStadiumFx;

#endif // !__GAME_EFFECTS_STATE_H_
