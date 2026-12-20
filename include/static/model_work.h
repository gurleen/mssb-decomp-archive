#ifndef __STATIC_MODEL_WORK_H_
#define __STATIC_MODEL_WORK_H_

#include "static/model.h"
#include "C3/control.h"
#include "C3/anim.h"

typedef struct LITObj LITObj;

typedef struct ModelEntry28 {
    /* 0x0000 */ void (*cb)(void);
    /* 0x0004 */ f32 _04;
    /* 0x0008 */ f32 _08;
    /* 0x000C */ f32 _0C;
    /* 0x0010 */ f32 _10;
    /* 0x0014 */ f32 _14;
    /* 0x0018 */ f32 _18;
    /* 0x001C */ u8 _001C[0x26 - 0x1C];
    /* 0x0026 */ u8 _26;
    /* 0x0027 */ u8 _0027[0x28 - 0x27];
} ModelEntry28; // size: 0x28

typedef struct ModelNode {
    /* 0x0000 */ u16 id;
    /* 0x0002 */ u8 _0002[0x6 - 0x2];
    /* 0x0006 */ u16 numBones;
    /* 0x0008 */ u8 _0008[0x14 - 0x8];
    /* 0x0014 */ struct DODisplayObj* dispObj;
    /* 0x0018 */ struct ModelNode** bones;
    /* 0x001C */ u8 _001C[0x64 - 0x1C];
    /* 0x0064 */ MtxPtr skinMtx;
    /* 0x0068 */ MtxPtr skinInvMtx;
    /* 0x006C */ u8 _006C[0x74 - 0x6C];
    /* 0x0074 */ struct ModelNode* child;
    /* 0x0078 */ u8 _0078[0x7C - 0x78];
    /* 0x007C */ void* _7C;
    /* 0x0080 */ u16 joint;
    /* 0x0082 */ u8 _0082[0x84 - 0x82];
    /* 0x0084 */ u16 _84;
    /* 0x0086 */ u8 _0086[0x8C - 0x86];
    /* 0x008C */ f32 _8C;
    /* 0x0090 */ u8 _0090[0x98 - 0x90];
    /* 0x0098 */ u8 flags;
    /* 0x0099 */ u8 _99;
    /* 0x009A */ u8 _009A[0xE8 - 0x9A];
    /* 0x00E8 */ struct ANIMPipe* animPipe;
    /* 0x00EC */ MtxPtr mtx;
    /* 0x00F0 */ u8 _00F0[0x100 - 0xF0];
    /* 0x0100 */ struct ModelNode* next;
    /* 0x0104 */ u8 _0104[0x136 - 0x104];
    /* 0x0136 */ u8 _136;
    /* 0x0137 */ u8 _0137[0x138 - 0x137];
} ModelNode; // size: 0x138

typedef struct AnimSub {
    /* 0x00 */ f32 frame;
    /* 0x04 */ f32 speed;
    /* 0x08 */ u8 _08[0x10 - 0x8];
    /* 0x10 */ u8 _10;
    /* 0x11 */ u8 active : 1;
    /* 0x11 */ u8 _11_1 : 7;
    /* 0x12 */ u8 _12[0x20 - 0x12];
} AnimSub; // size: 0x20

typedef struct AnimState {
    /* 0x0000 */ void* hdr;
    /* 0x0004 */ void* clips;
    /* 0x0008 */ void* sets;
    /* 0x000C */ AnimSub sub;
    /* 0x002C */ void* file;
    /* 0x0030 */ u8 setPtrs[0x58 - 0x30];
    /* 0x0058 */ s8 current;
    /* 0x0059 */ u8 _59;
    /* 0x005A */ u8 _005A[0x5C - 0x5A];
} AnimState; // size: 0x5C

typedef struct ModelSub2C {
    /* 0x0000 */ void** files;
    /* 0x0004 */ AnimState state;
    /* 0x0060 */ u8 _60;
    /* 0x0061 */ s8 _61;
    /* 0x0062 */ u8 _0062[0x64 - 0x62];
} ModelSub2C; // size: 0x64

typedef struct ModelPose {
    /* 0x0000 */ ModelSub2C parts[2];
    /* 0x00C8 */ void* tex;
    /* 0x00CC */ u8 _CC;
    /* 0x00CD */ u8 _CD;
    /* 0x00CE */ u8 _CE;
    /* 0x00CF */ s8 _CF;
    /* 0x00D0 */ s8 _D0;
    /* 0x00D1 */ s8 _D1;
    /* 0x00D2 */ u8 _00D2[0xD4 - 0xD2];
} ModelPose; // size: 0xD4

typedef struct ModelActor {
    /* 0x0000 */ ModelNode* models[1];
    /* 0x0004 */ u8 _0004[0x8 - 0x4];
    /* 0x0008 */ u8* _08;
    /* 0x000C */ u8* _0C;
    /* 0x0010 */ void* anims[7];
    /* 0x002C */ ModelSub2C* _2C;
    /* 0x0030 */ ModelPose* _30;
    /* 0x0034 */ Vec pos;
    /* 0x0040 */ Vec _40;
    /* 0x004C */ f32 _4C;
    /* 0x0050 */ u8 _0050[0x5C - 0x50];
    /* 0x005C */ s32 _5C;
    /* 0x0060 */ s16 _60;
    /* 0x0062 */ s16 _62;
    /* 0x0064 */ s16 _64;
    /* 0x0066 */ s16 _66;
    /* 0x0068 */ s16 _68;
    /* 0x006A */ s16 _6A;
    /* 0x006C */ s16 _6C;
    /* 0x006E */ s16 _6E;
    /* 0x0070 */ s16 _70;
    /* 0x0072 */ u16 _72[120];
    /* 0x0162 */ u16 joints[120];
    /* 0x0252 */ s8 _252;
    /* 0x0253 */ u8 _0253[0x254 - 0x253];
    /* 0x0254 */ s8 _254;
    /* 0x0255 */ s8 _255;
    /* 0x0256 */ u8 _256;
    /* 0x0257 */ s8 _257;
    /* 0x0258 */ u8 _258;
    /* 0x0259 */ u8 _259;
    /* 0x025A */ u8 _25A;
    /* 0x025B */ u8 _25B;
    /* 0x025C */ s8 _25C;
    /* 0x025D */ u8 _25D;
    /* 0x025E */ u8 _25E;
    /* 0x025F */ u8 loop;
    /* 0x0260 */ u8 nextLoop;
    /* 0x0261 */ u8 queuedLoop;
    /* 0x0262 */ u8 noRoot;
    /* 0x0263 */ u8 nextNoRoot;
    /* 0x0264 */ u8 queuedNoRoot;
    /* 0x0265 */ u8 mirror;
    /* 0x0266 */ u8 nextMirror;
    /* 0x0267 */ u8 queuedMirror;
    /* 0x0268 */ u8 _268;
    /* 0x0269 */ u8 blend;
    /* 0x026A */ u8 nextBlend;
    /* 0x026B */ u8 queuedBlend;
    /* 0x026C */ u8 _26C;
    /* 0x026D */ s8 _26D;
    /* 0x026E */ s8 _26E;
    /* 0x026F */ u8 _26F;
    /* 0x0270 */ s8 _270;
    /* 0x0271 */ s8 _271;
    /* 0x0272 */ s8 _272;
    /* 0x0273 */ s8 _273;
    /* 0x0274 */ u8 _274;
    /* 0x0275 */ u8 _275;
    /* 0x0276 */ u8 _0276[0x277 - 0x276];
    /* 0x0277 */ u8 _277;
    /* 0x0278 */ u8 _278;
    /* 0x0279 */ u8 _279;
    /* 0x027A */ u8 _027A[0x27C - 0x27A];
} ModelActor; // size: 0x27C

typedef struct ModelSlot {
    /* 0x0000 */ ModelNode* node;
    /* 0x0004 */ ANIMBank* anim;
    /* 0x0008 */ void (*callback)(struct ModelSlot*);
    /* 0x000C */ u16 actorIdx;
    /* 0x000E */ u16 seqNum;
    /* 0x0010 */ Control ctrl;
    /* 0x0054 */ f32 speed;
    /* 0x0058 */ u8 _58;
    /* 0x0059 */ u8 _59;
    /* 0x005A */ u8 _5A;
    /* 0x005B */ u8 _5B;
    /* 0x005C */ f32 time;
    /* 0x0060 */ f32 _60;
    /* 0x0064 */ u16 _64;
    /* 0x0066 */ u16 _66;
    /* 0x0068 */ u16* _68;
    /* 0x006C */ u8 _6C;
    /* 0x006D */ u8 numLights;
    /* 0x006E */ u8 _006E[0x70 - 0x6E];
    /* 0x0070 */ LITObj* lights[8];
} ModelSlot; // size: 0x90

typedef struct ModelTable {
    /* 0x0000 */ u16 count;
    /* 0x0002 */ u8 _0002[0x34 - 0x2];
    /* 0x0034 */ ModelSlot slots[1];
} ModelTable; // size: 0xC4

typedef struct ModelBufRow {
    /* 0x0000 */ void* _00;
    /* 0x0004 */ void* _04;
    /* 0x0008 */ void* _08;
    /* 0x000C */ void* _0C;
    /* 0x0010 */ void* buf;
} ModelBufRow; // size: 0x14

typedef struct ModelWork {
    /* 0x0000 */ u8 _0000[0x4 - 0x0];
    /* 0x0004 */ void* _04;
    /* 0x0008 */ void* _08;
    /* 0x000C */ void* _0C[21];
    /* 0x0060 */ ModelTable* _0060;
    /* 0x0064 */ ModelTable* _0064;
    /* 0x0068 */ ModelTable* _0068;
    /* 0x006C */ ModelTable* _006C;
    /* 0x0070 */ u32 _70;
    /* 0x0074 */ u8 _0074[0xAC - 0x74];
    /* 0x00AC */ LITObj* lights[4];
    /* 0x00BC */ u8 _00BC[0x13C - 0xBC];
    /* 0x013C */ ModelTable* _013C;
    /* 0x0140 */ ModelPose poses[13];
    /* 0x0C04 */ ModelActor actorData[13];
    /* 0x2C50 */ ModelActor* actors[13];
    /* 0x2C84 */ void** files;
    /* 0x2C88 */ void* _2C88;
    /* 0x2C8C */ u8* _2C8C;
    /* 0x2C90 */ u32 _2C90;
    /* 0x2C94 */ u32 _2C94;
    /* 0x2C98 */ u32 _2C98;
    /* 0x2C9C */ u32 _2C9C;
    /* 0x2CA0 */ u32 _2CA0;
    /* 0x2CA4 */ u32 bufSize;
    /* 0x2CA8 */ u8 _2CA8[0x2CAC - 0x2CA8];
    union {
        /* 0x2CAC */ void* bufs[16];
        struct {
            /* 0x2CAC */ void* _2CAC;
            /* 0x2CB0 */ void* _2CB0[4];
            /* 0x2CC0 */ u8 _2CC0[0x2CE4 - 0x2CC0];
            /* 0x2CE4 */ void* _2CE4;
            /* 0x2CE8 */ void* _2CE8;
        };
    };
    union {
        /* 0x2CEC */ ModelBufRow rows[9];
        /* 0x2CEC */ void* rowPtrs[9 * 5];
        struct {
            /* 0x2CEC */ u8 _2CEC[0x2CFC - 0x2CEC];
            /* 0x2CFC */ void* _2CFC;
            /* 0x2D00 */ u8 _2D00[0x2D10 - 0x2D00];
            /* 0x2D10 */ void* _2D10;
            /* 0x2D14 */ u8 _2D14[0x2D24 - 0x2D14];
            /* 0x2D24 */ void* _2D24;
            /* 0x2D28 */ u8 _2D28[0x2D38 - 0x2D28];
            /* 0x2D38 */ void* _2D38;
            /* 0x2D3C */ void* _2D3C;
            /* 0x2D40 */ u32 _2D40;
            /* 0x2D44 */ s16 _2D44;
            /* 0x2D46 */ u8 _2D46;
            /* 0x2D47 */ u8 _2D47[0x2D48 - 0x2D47];
            /* 0x2D48 */ void* _2D48;
            /* 0x2D4C */ u32 _2D4C;
            /* 0x2D50 */ s16 _2D50;
            /* 0x2D52 */ u8 _2D52;
            /* 0x2D53 */ u8 _2D53[0x2D54 - 0x2D53];
            /* 0x2D54 */ void* _2D54;
            /* 0x2D58 */ u32 _2D58;
            /* 0x2D5C */ s16 _2D5C;
            /* 0x2D5E */ u8 _2D5E;
            /* 0x2D5F */ u8 _2D5F;
            /* 0x2D60 */ u32 _2D60;
            /* 0x2D64 */ u32 _2D64;
            /* 0x2D68 */ s16 _2D68;
            /* 0x2D6A */ s8 _2D6A[13];
            /* 0x2D77 */ u8 _2D77;
            /* 0x2D78 */ u8 _2D78;
            /* 0x2D79 */ u8 _2D79;
            /* 0x2D7A */ u8 _2D7A;
            /* 0x2D7B */ u8 _2D7B;
            /* 0x2D7C */ u8 _2D7C;
            /* 0x2D7D */ u8 _2D7D;
            /* 0x2D7E */ u8 _2D7E;
            /* 0x2D7F */ s8 _2D7F[9];
            /* 0x2D88 */ s8 _2D88;
            /* 0x2D89 */ s8 _2D89[4];
            /* 0x2D8D */ u8 _2D8D;
            /* 0x2D8E */ u8 _2D8E;
            /* 0x2D8F */ u8 _2D8F[0x2D90 - 0x2D8F];
            /* 0x2D90 */ ModelEntry28* _2D90;
            /* 0x2D94 */ ModelEntry28* _2D94;
            /* 0x2D98 */ void* _2D98;
            /* 0x2D9C */ s32* _2D9C;
        };
    };
    /* 0x2DA0 */ void* _2DA0[3];
    /* 0x2DAC */ u8 _2DAC[0x3070 - 0x2DAC];
    /* 0x3070 */ void (*_3070)(MtxPtr);
    /* 0x3074 */ void (*_3074)(MtxPtr);
    /* 0x3078 */ u16 _3078;
    /* 0x307A */ u8 _307A;
    /* 0x307B */ u8 _307B;
    /* 0x307C */ u8 _307C;
    /* 0x307D */ u8 _307D;
    /* 0x307E */ u8 _307E;
    /* 0x307F */ u8 _307F[0x3082 - 0x307F];
    /* 0x3082 */ u8 _3082;
    /* 0x3083 */ u8 _3083[0x3085 - 0x3083];
    /* 0x3085 */ u8 _3085;
    /* 0x3086 */ u8 _3086;
    /* 0x3087 */ u8 _3087;
    /* 0x3088 */ u8 _3088;
    /* 0x3089 */ u8 _3089[0x308C - 0x3089];
    /* 0x308C */ void (*_308C)(void);
    /* 0x3090 */ u8 _3090[0x309C - 0x3090];
    /* 0x309C */ AnimState anim0;
    /* 0x30F8 */ AnimState anim1;
} ModelWork; // size: 0x3154

extern ModelWork lbl_8036E548;

#endif // !__STATIC_MODEL_WORK_H_
