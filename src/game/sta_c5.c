#include "game/sta_c5.h"
#include "C3/sort.h"
#include "static/static_800ACF14.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_2C60
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "C3/control.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/os.h"
#include "musyx/musyx.h"
#include "string.h"
#include "math.h"
#include "game/rep_1D58.h"
#include "game/rep_AC8.h"
#include "game/rep_540.h"
#include "game/m_sound.h"
#include "game/rep_1838.h"
#include "game/rep_23E8.h"
#include "game/rep_D0.h"
#include "Dolphin/rand.h"


typedef struct {
    /* 0x00 */ void* data;
    /* 0x04 */ u8 _04[0x06 - 0x04];
    /* 0x06 */ u8 format;
    /* 0x07 */ u8 count;
} StaC5PosData;

typedef struct {
    /* 0x00 */ u8 type;
    /* 0x04 */ u32 flags;
    /* 0x08 */ void* list;
    /* 0x0C */ u32 size;
} StaC5DispEntry; // size: 0x10

typedef struct {
    /* 0x00 */ u8 _00[0x04];
    /* 0x04 */ StaC5DispEntry* entries;
    /* 0x08 */ u16 count;
} StaC5DispData;

typedef struct StaC5Shape {
    /* 0x00 */ StaC5PosData* _00;
    /* 0x04 */ u8 _04[0x10 - 0x04];
    /* 0x10 */ StaC5DispData* _10;
    /* 0x14 */ u8 _14[0x18 - 0x14];
    /* 0x18 */ Mtx _18;
} StaC5Shape;

typedef struct StaC5Bone {
    /* 0x000 */ u8 _000[0x14];
    /* 0x014 */ StaC5Shape* _14;
    /* 0x018 */ u8 _018[0x60 - 0x18];
    /* 0x060 */ u8 _60;
    /* 0x061 */ u8 _061[0xA4 - 0x61];
    /* 0x0A4 */ u8 _A4;
    /* 0x0A5 */ u8 _0A5[0xEC - 0xA5];
    /* 0x0EC */ MtxPtr _EC;
    /* 0x0F0 */ u8 _0F0[0x100 - 0xF0];
    /* 0x100 */ struct StaC5Bone* _100;
} StaC5Bone;

typedef struct {
    /* 0x00 */ u8 _00[0x06];
    /* 0x06 */ u16 _06;
    /* 0x08 */ u8 _08[0x18 - 0x08];
    /* 0x18 */ StaC5Bone** _18;
    /* 0x1C */ u8 _1C[0x74 - 0x1C];
    /* 0x74 */ StaC5Bone* _74;
} StaC5Actor;

typedef struct {
    /* 0x00 */ StaC5Actor* _00;
    /* 0x04 */ u8 _04[0x58 - 0x04];
    /* 0x58 */ u8 _58;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 _5A;
    /* 0x5B */ u8 _5B;
    /* 0x5C */ f32 _5C;
    /* 0x60 */ u8 _60[0x90 - 0x60];
} StaC5Model; // size: 0x90

typedef struct StaC5Draw {
    /* 0x00 */ Control control;
    /* 0x44 */ u8 _44[0x74 - 0x44];
    /* 0x74 */ StaC5Model* _74;
    /* 0x78 */ struct StadiumObjectCollision* _78;
    /* 0x7C */ void (*_7C)(void* arg);
    /* 0x80 */ void (*_80)();
    /* 0x84 */ void (*_84)(void);
    /* 0x88 */ void* _88;
    /* 0x8C */ void* _8C;
    /* 0x90 */ u8 _90_7 : 1;
    /* 0x90 */ u8 _90_6 : 1;
    /* 0x90 */ u8 _90_5 : 1;
    /* 0x90 */ u8 _90_4 : 1;
    /* 0x90 */ u8 _90_3 : 1;
    /* 0x90 */ u8 _90_2 : 1;
    /* 0x90 */ u8 _90_1 : 1;
    /* 0x90 */ u8 _90_0 : 1;
    /* 0x91 */ u8 _91;
    /* 0x92 */ u8 _92;
    /* 0x93 */ u8 _93;
    /* 0x94 */ s16 _94;
    /* 0x96 */ s16 _96;
    /* 0x98 */ u8 _98;
    /* 0x99 */ u8 _99;
    /* 0x9A */ u8 _9A;
    /* 0x9B */ u8 _9B;
    /* 0x9C */ u8 _9C;
    /* 0x9D */ u8 _9D;
    /* 0x9E */ u8 _9E[0xA0 - 0x9E];
    /* 0xA0 */ Vec _A0;
    /* 0xAC */ f32 _AC;
    /* 0xB0 */ f32 _B0;
    /* 0xB4 */ f32 _B4;
    /* 0xB8 */ f32 _B8;
    union {
        /* 0xBC */ f32 _BC;
        /* 0xBC */ f32* _BCp;
    };
    /* 0xC0 */ u8 _C0;
    /* 0xC1 */ s8 _C1;
    /* 0xC2 */ u8 _C2;
    union {
        /* 0xC3 */ s8 _C3;
        /* 0xC3 */ u8 _C3u;
    };
    /* 0xC4 */ s8 _C4;
    /* 0xC5 */ u8 _C5;
    /* 0xC6 */ u8 _C6;
    /* 0xC7 */ u8 _C7;
    /* 0xC8 */ u8 _C8;
    /* 0xC9 */ u8 _C9[0xE8 - 0xC9];
} StaC5Draw; // size: 0xE8

typedef struct StaC5Ball {
    /* 0x00 */ Control control;
    /* 0x44 */ u8 _44[0x74 - 0x44];
    /* 0x74 */ StaC5Model* _74;
    /* 0x78 */ u8 _78[0x7C - 0x78];
    /* 0x7C */ void (*_7C)(void* arg);
    /* 0x80 */ u8 _80[0x99 - 0x80];
    /* 0x99 */ u8 _99;
    /* 0x9A */ u8 _9A[0x9C - 0x9A];
    /* 0x9C */ u8 _9C;
    /* 0x9D */ u8 _9D;
    /* 0x9E */ u8 _9E[0xA0 - 0x9E];
    /* 0xA0 */ StaC5Draw* _A0;
    /* 0xA4 */ struct StaC5Emitter* _A4;
    /* 0xA8 */ Vec pos;
    /* 0xB4 */ Vec vel;
    /* 0xC0 */ f32 _C0;
    /* 0xC4 */ u8 _C4;
    /* 0xC5 */ u8 _C5;
} StaC5Ball;

typedef struct {
    /* 0x00 */ u16 count;
    /* 0x04 */ Mtx _04;
    /* 0x34 */ StaC5Model models[];
} StaC5ModelTable;

typedef struct {
    /* 0x000 */ u8 _000[0x44];
    /* 0x044 */ f32 _44;
    /* 0x048 */ u8 _048[0x254 - 0x048];
    /* 0x254 */ s8 _254;
    /* 0x255 */ s8 _255;
    /* 0x256 */ u8 _256[0x25A - 0x256];
    /* 0x25A */ u8 _25A;
    /* 0x25B */ u8 _25B[0x25D - 0x25B];
    /* 0x25D */ u8 _25D;
} StaC5Player;

extern struct {
    /* 0x0000 */ u8 _0000[0x6C];
    /* 0x006C */ StaC5ModelTable* _6C;
    /* 0x0070 */ u8 _0070[0x2C50 - 0x0070];
    /* 0x2C50 */ StaC5Player* _2C50[9];
    /* 0x2C74 */ u8 _2C74[0x307E - 0x2C74];
    /* 0x307E */ u8 _307E;
    /* 0x307F */ u8 _307F[0x3088 - 0x307F];
    /* 0x3088 */ u8 _3088;
} lbl_8036E548;

extern u8 lbl_803CBBC0;
extern void GraphicAddToDrawList(s32, void*);
extern void fn_800B0A14_removeQueue(void);
extern void ActorObjectUpdateBones(StaC5Model* model);

extern void AnimateActorBones(StaC5Actor* actor);
extern void ACTSetAnimTime(StaC5Actor* actor, f32 frame);
extern f32 ACTGetAnimTimeLeft(StaC5Actor* actor);

typedef struct StaC5Particle {
    /* 0x00 */ struct StaC5Particle* next;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ u8 _30[0x38 - 0x30];
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ u8 color[4];
    /* 0x44 */ u8 _44[0x48 - 0x44];
    /* 0x48 */ s16 delay;
    /* 0x4A */ s16 life;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 _4D;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 index;
} StaC5Particle;

typedef struct StaC5Emitter {
    /* 0x00 */ struct StaC5Emitter* prev;
    /* 0x04 */ struct StaC5Emitter* next;
    /* 0x08 */ BOOL (*_08)(struct StaC5Emitter*);
    /* 0x0C */ StaC5Particle* particles;
    /* 0x10 */ void* _10;
} StaC5Emitter;

typedef struct {
    /* 0x00 */ void* _00;
    /* 0x04 */ u8 _04[0x10 - 0x04];
    /* 0x10 */ f32 _10;
    /* 0x14 */ u8 _14[0x5C - 0x14];
} StaC5Anim; // size: 0x5C

extern StaC5ModelTable* ActorObjectInitTable(u16 count);
extern void ActorObjectCreate(StaC5ModelTable* table, u16 first, u16 last, void* model, void* anim, s32 arg5);
extern void ActorObjectSetDrawArgs(void* model, s32 count, ...);
extern void AnimHdr_Bind(void* anim, void* model);
extern void AnimHdr_Relocate(void* anim);
extern void AnimInst_Init(void* anim, StaC5Anim* state);
extern void AnimInst_SetClip(StaC5Anim* state, s32, s32);
extern void ACTSetAnimFlag(StaC5Actor* actor, s32 flag);
extern void fn_800B0A5C_insertQueue(void (*func)(void), s32 arg);

extern void ParticleListSortDepth(StaC5Emitter* emitter);
extern void ParticleGroupFree(StaC5Emitter* emitter);
extern StaC5Emitter* ParticleGroupCreate(BOOL (*update)(StaC5Emitter*), u8, s32, s32, s32, u8);
extern void ParticleSetQuadSizeRot(f32, f32, f32);
extern void ParticleDrawQuad(StaC5Particle* particle, void* arg1);

typedef struct StadiumSort1D58 {
    /* 0x00 */ f32 depth;
    /* 0x04 */ s32 index;
} StadiumSort1D58; // size: 0x8

extern struct {
    /* 0x00 */ StaC5Draw* _00;
    /* 0x04 */ StaC5Draw* _04;
    /* 0x08 */ u8 _08[0x14 - 0x08];
    /* 0x14 */ StadiumSort1D58* _14;
    /* 0x18 */ void (*_18)(void);
    /* 0x1C */ void (*_1C)(void);
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ s32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32* _34;
    /* 0x38 */ u8 _38[0x3C - 0x38];
    /* 0x3C */ u32* _3C;
    /* 0x40 */ u16* _40;
    /* 0x44 */ u32* _44;
    /* 0x48 */ Vec* _48;
    /* 0x4C */ u8 _4C[0x64 - 0x4C];
    /* 0x64 */ u16 _64;
    /* 0x66 */ u8 _66[0x6C - 0x66];
    /* 0x6C */ u8 _6C;
    /* 0x6D */ u8 _6D;
} lbl_3_common_bss_350E4;

typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ u8 type;
    /* 0x11 */ u8 _11;
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13;
} StaC5Prop; // size: 0x14

typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ f32 rotY;
    /* 0x10 */ u8 type;
    /* 0x11 */ u8 _11;
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 _14;
} StaC5Prop2; // size: 0x18

typedef struct {
    /* 0x00 */ u32 _00;
    /* 0x04 */ void (*_04)(void);
} StaC5View; // size: 0x8

typedef struct {
    /* 0x000 */ Vec pos;
    /* 0x00C */ u8 _00C[0x15C - 0x00C];
    /* 0x15C */ f32 _15C;
    /* 0x160 */ u8 _160[0x16C - 0x160];
    /* 0x16C */ f32 _16C;
    /* 0x170 */ u8 _170[0x17A - 0x170];
    /* 0x17A */ s16 _17A;
    /* 0x17C */ u8 _17C[0x210 - 0x17C];
    /* 0x210 */ u8 _210;
    /* 0x211 */ u8 _211[0x217 - 0x211];
    /* 0x217 */ u8 _217;
    /* 0x218 */ u8 _218[0x268 - 0x218];
} StaC5Fielder; // size: 0x268

extern StaC5Fielder g_Fielders[9];
extern s32 TexelOffset4x4(s32 x, s32 y, s32 width, s32 bytes);
extern bool IsPointInView(Vec* pos);
extern void SpawnBallImpactEffect(Vec* pos, s32 type, f32 arg2, f32 arg3);
extern BOOL ModelPartTransformPoint(s32, s32, Vec*);
extern s32 GetCurrentCamera(void);
extern void CopyScreenToTexture(void);
extern void* GetScreenCopyDesc(void);
extern void SetDisplayStateTexture(void* tex, s32, s32);
extern void DOSetWorldMatrix(StaC5Shape* shape, MtxPtr m);

extern struct {
    /* 0x00 */ u8 _00[0x1D];
    /* 0x1D */ u8 _1D;
} lbl_803C5090;
extern camera_803c639c_s* GetCameraSnapshot(s32 idx);

extern u16 lbl_3_data_81DC[16];
extern u8 lbl_3_data_8404[6][15][2];
extern u8 lbl_3_data_84B8[30][2];

// The target reaches all of these from one pool base, so they are static
static s32 lbl_3_data_1B820 = -1;
static f32 lbl_3_data_1B824[3][4][2] = {
    { { -33.216f, 75.687f }, { -36.503f, 69.506f }, { -12.026f, 64.419f }, { -15.312f, 58.239f } },
    { { -9.67f, 63.584f }, { -11.425f, 57.847f }, { 16.15f, 55.69f }, { 14.396f, 49.953f } },
    { { 20.255f, 53.422f }, { 16.481f, 58.142f }, { 34.188f, 36.839f }, { 30.415f, 33.538f } },
};
static StaC5Prop lbl_3_data_1B884[6] = {
    { { 32.536f, 4.0f, 100.625f }, -45.0f, 1, 1, 1, 0 },
    { { -32.536f, 4.0f, 100.625f }, 45.0f, 1, 1, 1, 0 },
    { { 0.0f, 0.0f, 0.0f }, 0.0f, 6, 0, 0xFF, 0 },
};
static StaC5Prop lbl_3_data_1B8FC[6] = {
    { { 32.536f, 10.0f, 100.625f }, -45.0f, 0, 1, 1, 0 },
    { { -32.536f, 10.0f, 100.625f }, 45.0f, 0, 1, 1, 0 },
    { { 0.0f, 0.0f, 0.0f }, 0.0f, 6, 0, 0xFF, 0 },
};
static s32 lbl_3_data_1B974 = 15;
static s32 lbl_3_data_1B978 = 10;
static s32 lbl_3_data_1B97C = 2;
static f32 lbl_3_data_1B980 = 1.0f;
static f32 lbl_3_data_1B984 = 1.0f;
static f32 lbl_3_data_1B988 = 1.0f;
static f32 lbl_3_data_1B98C = 0.7f;
static f32 lbl_3_data_1B990 = 0.7f;
static f32 lbl_3_data_1B994 = 0.7f;
static s32 lbl_3_data_1B998 = 2;
static f32 lbl_3_data_1B99C = 3.0f;
static f32 lbl_3_data_1B9A0 = 3.0f;
static StaC5Prop2 lbl_3_data_1B9A4[6] = {
    { { -22.621f, 0.0f, 66.963f }, 0.0f, 2, 1, 1, 0, 0 },
    { { 2.3625f, 0.0f, 56.7685f }, 0.0f, 2, 1, 1, 0, 1 },
    { { 25.3345f, 0.0f, 45.84f }, 0.0f, 2, 1, 1, 0, 2 },
    { { 0.0f, 0.0f, 0.0f }, 0.0f, 6, 0, 0xFF, 0, 0 },
};
static u8 lbl_3_data_1BA34[18] = { 1, 4, 4, 2, 3, 2, 2, 2, 2, 6, 6, 6, 8, 9, 8, 9, 7, 7 };
static f32 lbl_3_data_1BA48 = 48.0f;
static f32 lbl_3_data_1BA4C[2][2] = { { 3.0f, 0.0f }, { -3.0f, 0.0f } };
static StaC5View lbl_3_data_1BA5C[2] = {
    { 0, StaC5ScreenWarpDraw },
    { 0, StaC5ScreenWarpDraw },
};
static u8 lbl_3_data_1BA6C = 1;
static u8 lbl_3_data_1BA6D = 1;
static u8 lbl_3_data_1BA6E = 1;
static Vec lbl_3_data_1BA70 = { 0.0f, 0.0f, 0.0f };
static Vec lbl_3_data_1BA7C = { 0.0f, 0.0f, 0.0f };

// MWCC lays out .bss statics in reverse declaration order
static void* lbl_3_bss_B560[4];
static StaC5Model* lbl_3_bss_B55C;
static struct {
    /* 0x00 */ Vec pts[7];
    /* 0x54 */ u8 _54[0x2FC - 0x54];
} lbl_3_bss_B260;
static u32 lbl_3_bss_B244[7];
static f32 lbl_3_bss_B228[7];
static f32 lbl_3_bss_B224;
static u8 lbl_3_bss_B220;
static u8 lbl_3_bss_B21F;
static u8 lbl_3_bss_B21E;
static u8 lbl_3_bss_B21D;
static u8 lbl_3_bss_B21C;
static u8 lbl_3_bss_B21B;
static u8 lbl_3_bss_B21A;
static u8 lbl_3_bss_B219;
static u8 lbl_3_bss_B218;
static StaC5Anim lbl_3_bss_B1BC;
static StaC5Anim lbl_3_bss_B160;
static u8 lbl_3_bss_B15C;
static void* lbl_3_bss_B154[2];
static GXTexObj lbl_3_bss_B134;
static Mtx23 lbl_3_bss_B11C;
static u8* lbl_3_bss_B118;
static s8 lbl_3_bss_AF18[0x200];
static Vec lbl_3_bss_AF0C;
static f32 lbl_3_bss_AF08;
static f32 lbl_3_bss_AF04;
static f32 lbl_3_bss_AF00;
static s32 lbl_3_bss_AEFC;
static s32 lbl_3_bss_AEF8;
static void* lbl_3_bss_AEF4;
static s32 lbl_3_bss_AEF0;
static f32 lbl_3_bss_AEEC;
static u8 lbl_3_bss_AEE8;
static u32 lbl_3_bss_AEE4;
static u8 lbl_3_bss_AEE2;
static u8 lbl_3_bss_AEE1;
static u8 lbl_3_bss_AEE0;

// MSL's math.h defines fabs as an inline function; include/stl/math.h makes it a macro
static inline f64 fabs_inline(f64 x) {
    return __fabs(x);
}

static inline void playStadiumSound(s32 sound) {
    s32 stadium;
    u8 vol;
    SND_VOICEID voice;

    stadium = g_d_GameSettings.StadiumID;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        vol = lbl_3_data_84B8[sound][0];
    } else {
        vol = lbl_3_data_8404[stadium][sound][0];
    }
    voice = sndFXStartEx(lbl_3_data_81DC[stadium] + sound, vol, 63, 0);
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        vol = lbl_3_data_84B8[sound][1];
    } else {
        vol = lbl_3_data_8404[stadium][sound][1];
    }
    sndFXCtrl(voice, 91, vol);
}

static inline void spawnDrawEffect(StaC5Draw* draw) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && IsPointInView(&draw->_A0)) {
        switch (draw->_C6) {
        case 0:
            if (draw->_C7 % lbl_3_data_1B974 == 0) {
                SpawnBallImpactEffect(&draw->_A0, 0, lbl_3_data_1B980, 0.0f);
            }
            break;
        case 1:
            if (draw->_C7 % lbl_3_data_1B978 == 0) {
                SpawnBallImpactEffect(&draw->_A0, 0, lbl_3_data_1B984, 0.0f);
            }
            break;
        case 2:
            if (draw->_C7 % lbl_3_data_1B97C == 0) {
                SpawnBallImpactEffect(&draw->_A0, 1, lbl_3_data_1B988, lbl_3_data_1B994);
                playStadiumSound(8);
            }
            break;
        }
    }
}

static inline StaC5Model* getModel(u8 idx) {
    return &lbl_8036E548._6C->models[idx];
}

static inline void linkBallToPitcher(StaC5Ball* ball, s32 i) {
    if (g_d_GameSettings.GameModeSelected == 7) {
        ball->_A0 = NULL;
    } else {
        ball->_A0 = &lbl_3_common_bss_350E4._00[lbl_3_bss_B21D + i];
        ball->_A0->_BCp = &ball->_C0;
    }
}

// .text:0x000F6FDC size:0x1468 mapped:0x80736070
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void StaC5Setup(void** files) {
    StaC5Prop* prop;
    StaC5Prop2* fieldCursor;
    s32 n1;
    StaC5Prop2* prop2;
    s32 i;
    s32 ballIndex;
    StaC5Draw* draw;
    s32* indices;
    u8 pitcherModel;
    s32 modelIndex;
    StaC5Prop* slots;
    s32 count;
    u8 fieldModel;
    u8 j;
    s32 x;
    s32 y;
    s32 off;
    u8 end;
    u8 idx;
    u8 numModels;
    s32 n2;
    s32 total;
    StaC5Draw* entry;
    u8 ballModel;
    u8 extraModel;

#ifdef __MWERKS__
    // Keep the slot, model index and prop in separate registers.
    slots = NULL;
    modelIndex = 0;
    prop = NULL;
#endif
    count = 0;
    end = FALSE;
    lbl_3_common_bss_350E4._18 = StadiumObjSetSorted;
    lbl_3_common_bss_350E4._1C = StadiumSoundUpdate;
    lbl_3_bss_B15C = 1;
    if (g_d_GameSettings.GameModeSelected != 7) {
        StadiumSetFreeHook(StaC5OnFree);
    }
    lbl_3_bss_AEE8 = 0;
    indices = lbl_3_common_bss_350E4._34 = _OSAllocFromHeap(4, 18 * sizeof(s32));
    RelocateStadiumResources(lbl_3_data_1BA34, 18, files, indices);
    lbl_3_bss_B560[0] = files[0];

    prop = lbl_3_data_1B8FC;
    n2 = 0;
    for (n1 = 0; n1 < 5; n1++) {
        if (prop[n1].type == 6) {
            break;
        }
    }
    total = n1 + 2;
    prop2 = lbl_3_data_1B9A4;
    for (; n2 < 5; n2++) {
        if (prop2[n2].type == 6) {
            break;
        }
    }
    total += n2;
    numModels = total;
    lbl_8036E548._6C = ActorObjectInitTable((u8)(numModels + 4));
    lbl_3_common_bss_350E4._6D = numModels + 4;
    j = 0;
    lbl_3_bss_B219 = i = 0;
#ifdef __MWERKS__
    // Keep the first index live across the table setup.
    {
        BOOL first = i == 0;
        (void)first;
    }
#endif
    for (; i < (u8)n1; j++, i++) {
        ActorObjectCreate(lbl_8036E548._6C, j, j, files[indices[1]], NULL, 0);
        AnimCtrlSetBank(&lbl_8036E548._6C->models[j], files[indices[1] + 2]);
    }
    lbl_3_bss_B218 = j;
    pitcherModel = j;
    ActorObjectCreate(lbl_8036E548._6C, j, j, files[indices[2]], NULL, 0);
    AnimCtrlSetBank(&lbl_8036E548._6C->models[j], files[indices[2] + 2]);
#ifdef __MWERKS__
    ((StaC5Model*)((u8*)lbl_8036E548._6C + (u32)j * sizeof(StaC5Model) +
                   OFFSET_OF(StaC5ModelTable, models)))->_5B = 2;
#else
    getModel(j)->_5B = 2;
#endif
    ACTSetAnimFlag(lbl_8036E548._6C->models[j]._00, lbl_8036E548._6C->models[j]._5B & 1);
    ballModel = j + 1;
    ActorObjectCreate(lbl_8036E548._6C, (u8)(j + 1), (u8)(j + 1), files[indices[3]], NULL, 0);
    j += 2;
    fieldModel = j;
    for (i = 0; i < (u8)n2; j++, i++) {
        ActorObjectCreate(lbl_8036E548._6C, j, j, files[indices[4]], NULL, (s32)files[indices[4] + 2]);
        StadiumAllocNodeExtras((struct StadiumModel1D58*)&lbl_8036E548._6C->models[j]);
    }
    ActorObjectCreate(lbl_8036E548._6C, j, j, files[indices[5]], NULL, 0);
    extraModel = j + 1;
    ActorObjectCreate(lbl_8036E548._6C, extraModel, extraModel, files[indices[6]], NULL, 0);
    ActorObjectCreate(lbl_8036E548._6C, (u8)(j + 2), (u8)(j + 2), files[indices[7]], NULL, 0);
    lbl_3_bss_B55C = &lbl_8036E548._6C->models[(u8)(j + 2)];
    ActorObjectCreate(lbl_8036E548._6C, (u8)(j + 3), (u8)(j + 3), files[indices[8]], NULL, 0);
    lbl_3_bss_B154[0] = files[indices[16]];
    lbl_3_bss_B154[1] = files[indices[17]];
    for (i = 0; i < (u8)(numModels + 4); i++) {
        ActorObjectSetDrawArgs(&lbl_8036E548._6C->models[i], 4, lbl_3_common_bss_350E4._20, lbl_3_common_bss_350E4._24,
                    lbl_3_common_bss_350E4._28, lbl_3_common_bss_350E4._2C);
    }
    AnimHdr_Relocate(files[indices[14]]);
    AnimHdr_Bind(files[indices[14]], &lbl_8036E548._6C->models[extraModel]);
    lbl_3_bss_B1BC._00 = files[indices[15]];
    AnimInst_Init(files[indices[14]], &lbl_3_bss_B1BC);
    AnimInst_SetClip(&lbl_3_bss_B1BC, 0, 0);
    lbl_3_bss_B1BC._10 = 0.3f;
    AnimHdr_Relocate(files[indices[12]]);
    AnimHdr_Bind(files[indices[12]], &lbl_8036E548._6C->models[j]);
    lbl_3_bss_B160._00 = files[indices[13]];
    AnimInst_Init(files[indices[12]], &lbl_3_bss_B160);
    AnimInst_SetClip(&lbl_3_bss_B160, 0, 0);

    lbl_3_common_bss_350E4._30 = 25;
    lbl_3_common_bss_350E4._00 = _OSAllocFromHeap(0x20, 25 * sizeof(StaC5Draw));
    memset(lbl_3_common_bss_350E4._00, 0, 25 * sizeof(StaC5Draw));
    lbl_3_common_bss_350E4._04 = _OSAllocFromHeap(0x20, 25 * sizeof(StaC5Draw));
    memset(lbl_3_common_bss_350E4._04, 0, 25 * sizeof(StaC5Draw));
    draw = lbl_3_common_bss_350E4._00;
    entry = draw;

    if (g_d_GameSettings.GameModeSelected != 7) {
#ifdef __MWERKS__
        u8 previousPitcher = pitcherModel;
#endif
        slots = lbl_3_data_1B884;
        lbl_3_bss_B21D = 0;
        idx = count;
        for (i = 0, modelIndex = idx; i < 5; count++, slots++, prop++, modelIndex++, i++) {
            StaC5ModelTable* table;
#ifdef __MWERKS__
            // Preserve the pitcher model across draw setup.
            BOOL hasPitcher = previousPitcher != 0;
            (void)hasPitcher;
#endif

            if (slots->type == 6 || prop->type != 0) {
                break;
            }
            entry->_9D = 0;
            table = lbl_8036E548._6C;
            draw->_74 = &table->models[i + idx];
#ifdef __MWERKS__
            {
                BOOL hasModel = table->count > i;
                (void)hasModel;
            }
#endif
            entry->_C2 = modelIndex;
#ifdef __MWERKS__
            previousPitcher = entry->_C3u = pitcherModel;
#else
            entry->_C3u = pitcherModel;
#endif
            draw->_78 = files[indices[9]];
            draw->_7C = NULL;
            draw->_80 = StaC5PropTakeBall;
            draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
            entry->_9C = i;
            entry->_C5 = count;
            StaC5BezierObjReset(entry);
            draw->_90_5 = 1;
            draw->_92 = 0xFF;
            draw->_8C = NULL;
            draw->_84 = NULL;
            draw->_94 = 0;
            draw->_96 = -1;
            draw->_98 = 1;
            draw->_9A = 1;

            entry = ++draw;
            lbl_3_bss_B21E++;
        }
        end = FALSE;
        StaC5BinomialTableInit();
    }

    lbl_3_bss_B21F = count;
    for (ballIndex = 0; ballIndex < 5; ballIndex++) {
        if (lbl_3_data_1B884[ballIndex].type == 6) {
            end = TRUE;
        }
        if (end) {
            for (; ballIndex < 5; ballIndex++) {
                lbl_3_data_1B884[ballIndex].type = 6;
            }
            break;
        }
        entry->_9D = 1;
        entry->_9C = ballIndex;
        entry->_C5 = count;
        linkBallToPitcher((StaC5Ball*)entry, ballIndex);
        entry->_C4 = 0;
        draw->_74 = &lbl_8036E548._6C->models[ballModel];
        draw->_78 = files[indices[10]];
        draw->_7C = StaC5BezierObjTick;
        draw->_80 = StaC5BallPathChanged;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        StaC5BezierObjStop((StaC5Ball*)entry);
        draw->_90_5 = 1;
        draw->_92 = 0xFF;
        draw->_8C = NULL;
        draw->_84 = fn_3_F469C;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        entry = ++draw;
        lbl_3_bss_B220++;
        count++;
    }

    end = FALSE;
    if (g_d_GameSettings.GameModeSelected != 7) {
        fieldCursor = prop2;
        lbl_3_bss_B21B = count;
        for (i = 0; i < 5; i++, count++) {
            if (prop2->type == 6) {
                end = TRUE;
            }
            if (end) {
                for (; i < 6; i++) {
                    lbl_3_data_1B9A4[i].type = 6;
                    lbl_3_data_1B9A4[i]._12 = 0xFF;
                }
                break;
            }
            entry->_9D = 2;
            draw->_74 = &lbl_8036E548._6C->models[i + fieldModel];
            draw->_78 = files[indices[11]];
            draw->_7C = StaC5RollingObjTick;
            draw->_80 = StaC5PropBallHit;
            draw->_90_7 = 1;
            draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
            entry->_9C = i;
            StaC5RollingObjReset(entry);
            draw->_90_5 = 1;
            draw->_92 = 0xFF;
            draw->_8C = NULL;
            draw->_84 = NULL;
            draw->_94 = 0;
            draw->_96 = -1;
            draw->_98 = 1;
            entry = ++draw;
            lbl_3_bss_B21C++;
            prop2 = ++fieldCursor;
        }
        fn_800B0A5C_insertQueue(fn_3_F0184, 0x6001);
    }

    entry->_9D = 3;
    draw->_74 = &lbl_8036E548._6C->models[j];
    draw->_78 = NULL;
    draw->_7C = NULL;
    draw->_80 = NULL;
    draw->_90_7 = 1;
    draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
    draw->control.type = 0;
    CTRLSetTranslation(&draw->control, 0.0f, -0.15f, 0.0f);
    CTRLSetRotation(&draw->control, 0.0f, 0.0f, 0.0f);
    draw->_90_5 = 1;
    draw->_92 = 0xFF;
    draw->_8C = &lbl_3_bss_B160;
    draw->_84 = NULL;
    draw->_94 = 0;
    draw->_96 = -1;
    draw->_98 = 1;

    lbl_3_bss_B21A = count + 1;
    draw[1]._9D = 4;
    draw[1]._74 = &lbl_8036E548._6C->models[extraModel];
    draw[1]._78 = NULL;
    draw[1]._7C = NULL;
    draw[1]._80 = NULL;
    draw[1]._90_7 = 1;
    draw[1]._90_6 = draw[1]._90_7 && draw[1]._78 != NULL;
    draw[1].control.type = 0;
    CTRLSetTranslation(&draw[1].control, 0.0f, -0.1f, 0.0f);
    CTRLSetRotation(&draw[1].control, 0.0f, 0.0f, 0.0f);
    draw[1]._90_5 = 1;
    draw[1]._92 = 0xFF;
    draw[1]._8C = &lbl_3_bss_B1BC;
    draw[1]._84 = fn_3_EEFA4;
    draw[1]._88 = NULL;
    draw[1]._94 = 0;
    draw[1]._96 = -1;
    draw[1]._98 = 1;
    fn_800B0A5C_insertQueue(StaC5ScreenWarpTask, 5);

    draw[2]._9D = 5;
    draw[2]._74 = &lbl_8036E548._6C->models[(u8)(j + 3)];
    draw[2]._78 = NULL;
    draw[2]._7C = NULL;
    draw[2]._80 = NULL;
    draw[2]._90_7 = 1;
    draw[2]._90_6 = draw[2]._90_7 && draw[2]._78 != NULL;
    draw[2].control.type = 0;
    CTRLSetTranslation(&draw[2].control, 0.0f, -0.2f, 0.0f);
    CTRLSetRotation(&draw[2].control, 0.0f, 0.0f, 0.0f);
    draw[2]._90_5 = 1;
    draw[2]._92 = 0xFF;
    draw[2]._8C = NULL;
    draw[2]._84 = NULL;
    draw[2]._94 = 0;
    draw[2]._96 = -1;
    draw[2]._98 = 1;
    draw[2]._90_4 = 1;
    draw[2]._90_3 = 1;
    draw[2]._90_2 = 0;
    draw[2]._90_1 = 0;
    draw += 3;
    entry = draw;
    count += 3;
    if (lbl_3_common_bss_350E4._30 > count) {
        for (i = count; i < lbl_3_common_bss_350E4._30; i++) {
            entry->_9D = 0;
            draw->_74 = NULL;
            draw->_78 = NULL;
            draw->_7C = NULL;
            draw->_80 = NULL;
            draw->_90_7 = 0;
            draw->_90_6 = 0;
            draw->_90_5 = 0;
            draw->control.type = 0;
            CTRLSetTranslation(&draw->control, 0.0f, 0.0f, 0.0f);
            CTRLSetRotation(&draw->control, 0.0f, 0.0f, 0.0f);
            draw->_92 = 0;
            draw->_8C = NULL;
            draw->_94 = 0;
            draw->_96 = -1;
            entry = ++draw;
        }
    }

    lbl_3_common_bss_350E4._48 = NULL;
    if (g_d_GameSettings.GameModeSelected != 7) {
        RebuildSlotGroups();
    }
    lbl_3_bss_B11C[0][0] = 0.01f;
    lbl_3_bss_B11C[0][1] = 0.0f;
    lbl_3_bss_B11C[0][2] = 0.0f;
    lbl_3_bss_B11C[1][0] = 0.0f;
    lbl_3_bss_B11C[1][1] = 0.01f;
    lbl_3_bss_B11C[1][2] = 0.0f;
    GXSetIndTexMtx(GX_ITM_0, lbl_3_bss_B11C, 2);
    lbl_3_bss_B118 = StadiumClaimScratchTexture(16, 16, &lbl_3_bss_B134);
    if (lbl_3_bss_B118 == NULL) {
        OSPanic("sta_c5.c", 4136, "error\n");
    }
    for (y = 0; y < 16U; y++) {
        for (x = 0; x < 16U; x++) {
            off = TexelOffset4x4(x, y, 16, 2);
            lbl_3_bss_B118[off] = (u8)(rand() % 200) + 27;
            lbl_3_bss_B118[off + 1] = (u8)(rand() % 200) + 27;
        }
    }
    memset(lbl_3_bss_AF18, 1, sizeof(lbl_3_bss_AF18));
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x000F6FCC size:0x10 mapped:0x80736060
void StaC5OnFree(void) {
    lbl_3_bss_AEE8 = 1;
}

// .text:0x000F6C60 size:0x36C mapped:0x80735CF4
void RebuildSlotGroups(void) {
    s32 n;
    u32 size;

    size = (lbl_3_common_bss_350E4._30 * sizeof(u16)) + (lbl_3_common_bss_350E4._30 * sizeof(u32)) +
           (lbl_3_common_bss_350E4._30 * sizeof(s32)) + (lbl_3_common_bss_350E4._30 * sizeof(Vec) * 2);
    if (lbl_3_common_bss_350E4._48 == NULL) {
        lbl_3_common_bss_350E4._48 = _OSAllocFromHeap(4, size);
        lbl_3_common_bss_350E4._3C = (u32*)(lbl_3_common_bss_350E4._48 + lbl_3_common_bss_350E4._30 * 2);
        lbl_3_common_bss_350E4._44 = (u32*)(lbl_3_common_bss_350E4._3C + lbl_3_common_bss_350E4._30);
        lbl_3_common_bss_350E4._40 = (u16*)(lbl_3_common_bss_350E4._44 + lbl_3_common_bss_350E4._30);
    }
    memset(lbl_3_common_bss_350E4._48, 0, size);
    n = 0;
    if (lbl_3_bss_B21E) {
        AddOffsetSlotGroup(&n);
    }
    if (lbl_3_bss_B220) {
        AddPlacedSlotGroups(&n);
    }
    if (lbl_3_bss_B21C) {
        AddSlotGroups(&n);
    }
    lbl_3_common_bss_350E4._64 = n;
}

// .text:0x000F6A94 size:0x1CC mapped:0x80735B28
void AddOffsetSlotGroup(s32* n) {
    Mtx m;
    Control control;
    struct StadiumObjectCollision* collision;
    s32 i;
    s32 index;

    index = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
    for (i = 0; i < lbl_3_bss_B21E; i++, index++) {
        lbl_3_common_bss_350E4._44[index] = lbl_3_bss_B21D + i;
        lbl_3_common_bss_350E4._3C[*n]++;
    }
    BoundsReset();
    collision = lbl_3_common_bss_350E4._00[lbl_3_bss_B21D]._78;
    control.type = 0;
    CTRLSetTranslation(&control, -50.0f, 0.0f, 40.0f);
    CTRLBuildMatrix(&control, m);
    BoundsAddModel(m, collision);
    control.type = 0;
    CTRLSetTranslation(&control, 50.0f, -20.0f, 95.0f);
    CTRLBuildMatrix(&control, m);
    BoundsAddModel(m, collision);
    if (lbl_3_common_bss_350E4._3C[*n] != 0) {
        BoundsGet(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
        (*n)++;
    }
}

// .text:0x000F6938 size:0x15C mapped:0x807359CC
void AddPlacedSlotGroups(s32* n) {
    Mtx m;
    Control control;
    s32 i;
    s32 idx;
    StaC5Draw* draw;
    struct StadiumObjectCollision* collision;
    u16 start;

    for (i = 0; i < lbl_3_bss_B220; i++) {
        start = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
        idx = lbl_3_bss_B21F + i;
        lbl_3_common_bss_350E4._44[start] = idx;
        lbl_3_common_bss_350E4._3C[*n]++;
        draw = &lbl_3_common_bss_350E4._00[idx];
        collision = draw->_78;
        control.type = 0;
        CTRLSetTranslation(&control, lbl_3_data_1B884[draw->_9C].pos.x, -lbl_3_data_1B884[draw->_9C].pos.y,
                           lbl_3_data_1B884[draw->_9C].pos.z);
        CTRLSetScale(&control, 1.5f, 1.5f, 1.5f);
        CTRLBuildMatrix(&control, m);
        BoundsReset();
        BoundsAddModel(m, collision);
        BoundsGet(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
        (*n)++;
    }
}

// .text:0x000F66C8 size:0x270 mapped:0x8073575C
void AddSlotGroups(s32* n) {
    Mtx m;
    Control control;
    s32 i;
    s32 j;
    s32 idx;
    u16 start;
    f32 minX;
    f32 minZ;
    f32 maxX;
    f32 maxZ;
    struct StadiumObjectCollision* collision;
    StaC5Draw* draw;

    BoundsReset();
    for (i = 0; i < lbl_3_bss_B21C; i++) {
        start = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
        idx = lbl_3_bss_B21B + i;
        lbl_3_common_bss_350E4._44[start] = idx;
        lbl_3_common_bss_350E4._3C[*n]++;
        draw = &lbl_3_common_bss_350E4._00[idx];
        minX = maxX = lbl_3_data_1B824[draw->_9C][0][0];
        minZ = maxZ = lbl_3_data_1B824[draw->_9C][0][1];
        for (j = 1; j < 4; j++) {
            f32* c = lbl_3_data_1B824[draw->_9C][j];

            if (minX > c[0]) {
                minX = c[0];
            } else if (maxX < c[0]) {
                maxX = c[0];
            }
            if (minZ > c[1]) {
                minZ = c[1];
            } else if (maxZ < c[1]) {
                maxZ = c[1];
            }
        }
        collision = lbl_3_common_bss_350E4._00[lbl_3_bss_B21B]._78;
        CTRLSetTranslation(&control, minX, 0.0f, maxZ);
        CTRLBuildMatrix(&control, m);
        BoundsAddModel(m, collision);
        CTRLSetTranslation(&control, maxX, -5.0f, minZ);
        CTRLBuildMatrix(&control, m);
        BoundsAddModel(m, collision);
        BoundsGet(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
        (*n)++;
        BoundsReset();
    }
}

// .text:0x000F65C8 size:0x100 mapped:0x8073565C
void StaC5AddObjBoundsGroup(s32* n) {
    Mtx m;
    Control control;
    StaC5Draw* draw;
    struct StadiumObjectCollision* collision;
    u16 start;

    draw = &lbl_3_common_bss_350E4._00[lbl_3_bss_B21A];
    start = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
    lbl_3_common_bss_350E4._44[start] = lbl_3_bss_B21A;
    lbl_3_common_bss_350E4._3C[*n]++;
    collision = draw->_78;
    control.type = 0;
    CTRLBuildMatrix(&control, m);
    BoundsAddModel(m, collision);
    BoundsGet(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
    (*n)++;
}

// .text:0x000F6504 size:0xC4 mapped:0x80735598
struct StadiumObjectCollision* StaC5HazardMatrix(s32 idx, MtxPtr mtx) {
    if (lbl_3_common_bss_350E4._00[idx]._9D == 2) {
        if (lbl_3_common_bss_350E4._00[idx]._C6 < 3 && g_Ball.ballState != BALL_STATE_HELD) {
            CTRLBuildMatrix(&lbl_3_common_bss_350E4._00[idx].control, mtx);
        } else {
            return NULL;
        }
    } else if (lbl_3_common_bss_350E4._00[idx]._9D == 0) {
        if ((u8)lbl_3_common_bss_350E4._00[idx]._C1 == 2) {
            return NULL;
        }
        if (g_Ball.AtBat_ContactResult >= 2) {
            return NULL;
        }
        CTRLBuildMatrix(&lbl_3_common_bss_350E4._00[idx].control, mtx);
    } else {
        CTRLBuildMatrix(&lbl_3_common_bss_350E4._00[idx].control, mtx);
    }
    return lbl_3_common_bss_350E4._00[idx]._78;
}

// .text:0x000F6084 size:0x480 mapped:0x80735118
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void BuildSlotEntryList(MtxPtr view, StadiumSort1D58* sort) {
    Vec pos;
    int partnerId;
    StaC5Draw* obj;
    StaC5Draw* draw;
    s32 i;
    s32 n;
    StaC5Ball* ball;
    StadiumSort1D58 tmp;
    void* buf;
    s32 m;
    u32 a;
    u32 b;

    if (lbl_3_common_bss_350E4._6C) {
        n = 0;
        obj = &lbl_3_common_bss_350E4._00[lbl_3_common_bss_350E4._30 - 1];
        i = lbl_3_common_bss_350E4._30 - 1;
        do {
            if (!obj->_90_7) {
                sort[n].depth = -512.0f;
                sort[n].index = i;
                n++;
            }
            obj--;
        } while (i-- != 0);
        obj = &lbl_3_common_bss_350E4._00[lbl_3_common_bss_350E4._30 - 1];
        i = lbl_3_common_bss_350E4._30 - 1;
        m = lbl_3_common_bss_350E4._30 - 1;
        // StaC5Setup leaves the last slots inactive, so the first pass
        // assigns draw before the type check can use it.
        do {
            if (obj->_90_7) {
                if (draw->_9D == 4) {
                    sort[lbl_3_common_bss_350E4._30 - 1].depth = -1.0f;
                    sort[lbl_3_common_bss_350E4._30 - 1].index = i;
                } else if (obj->_90_5) {
                    CTRLGetTranslation(&obj->control, &pos.x, &pos.y, &pos.z);
                    PSMTXMultVec(view, &pos, &pos);
                    m--;
                    sort[m].depth = pos.z;
                    sort[m].index = i;
                } else {
                    sort[n].depth = -512.0f;
                    sort[n].index = i;
                    n++;
                }
            }
            draw = --obj;
        } while (i-- != 0);
        buf = HeapAllocHigh(0x20, (lbl_3_common_bss_350E4._30 - m) * sizeof(StadiumSort1D58));
        MergeSort(&sort[m], buf, lbl_3_common_bss_350E4._30 - m, sizeof(StadiumSort1D58), StaC5DepthCompare);
        HeapFreeHigh(buf);
        for (i = 0; i < lbl_3_bss_B220; i++) {
            ball = (StaC5Ball*)&lbl_3_common_bss_350E4._00[lbl_3_bss_B21F + i];
            a = StaC5FindObjByKey(ball->_C5);
#ifdef __MWERKS__
            // Keep the sort table in a separate register for the inlined partner lookup.
            {
                StadiumSort1D58* list = lbl_3_common_bss_350E4._14;
                (void)list;
            }
#endif
            partnerId = ball->_A0->_C5;
            b = StaC5FindObjByKey(partnerId);
            if (a > b) {
                tmp = sort[a];
                sort[a] = sort[b];
                sort[b] = tmp;
            }
        }
        FadeSlotEntriesByDepth(view);
    } else {
        obj = lbl_3_common_bss_350E4._00;
        for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
            CTRLGetTranslation(&obj->control, &pos.x, &pos.y, &pos.z);
            sort[i].depth = 1.0f;
            sort[i].index = i;
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x000F5F4C size:0x138 mapped:0x80734FE0
void FadeSlotEntriesByDepth(MtxPtr mtx) {
    Vec pos;
    StaC5Draw* draw;
    StadiumSort1D58* sort;
    u32 i;

    memcpy(&pos, &g_Ball.AtBat_Contact_BallPos, sizeof(Vec));
    PSMTXMultVec(mtx, &pos, &pos);
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        sort = &lbl_3_common_bss_350E4._14[i];
        draw = &lbl_3_common_bss_350E4._00[sort->index];
        if (draw->_90_7) {
            if (draw->_9D == 1) {
                sort->depth = 1.0f;
            } else if (sort->depth < (2.0f + pos.z)) {
                sort->depth = 1.0f;
            } else if (sort->depth > 10.0f + pos.z) {
                sort->depth = 0.25f;
            } else {
                sort->depth = 1.0 - 0.75f * ((sort->depth - (2.0f + pos.z)) / 8);
            }
        }
    }
}

// .text:0x000F5F28 size:0x24 mapped:0x80734FBC
s32 StaC5DepthCompare(const void* a, const void* b) {
    f32 da = *(const f32*)a;
    f32 db = *(const f32*)b;

    if (da < db) {
        return -1;
    }
    return da > db;
}

// .text:0x000F5EFC size:0x2C mapped:0x80734F90
s32 StaC5CompareU32(const void* a, const void* b) {
    u32 da = *(const u32*)a;
    u32 db = *(const u32*)b;

    if (da < db) {
        return -1;
    }
    return da > db;
}

// .text:0x000F5E78 size:0x84 mapped:0x80734F0C
s32 StaC5FindObjByKey(u8 id) {
    u32 i;
    StadiumSort1D58* sort = &lbl_3_common_bss_350E4._14[lbl_3_common_bss_350E4._30];

    for (i = lbl_3_common_bss_350E4._30; i != 0; i--) {
        if (id == sort[-1].index) {
            return i - 1;
        }
        sort--;
    }
    OSPanic("sta_c5.c", 0x637, "//OZ \x96\xDF\x82\xE8\x92\x6C\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\n");
    return 0;
}

// .text:0x000F5C30 size:0x248 mapped:0x80734CC4
void StaC5BezierObjStop(StaC5Ball* obj) {
    obj->pos.x = lbl_3_data_1B884[obj->_9C].pos.x;
    obj->pos.y = lbl_3_data_1B884[obj->_9C].pos.y;
    obj->pos.z = lbl_3_data_1B884[obj->_9C].pos.z;
    obj->_C0 = -lbl_3_data_1B884[obj->_9C].rotY;
    obj->control.type = 0;
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    CTRLSetRotation(&obj->control, 0.0f, obj->_C0, 0.0f);
    obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
    if (obj->_A4 != NULL) {
        if (obj->_A4->_08 != NULL) {
            ParticleGroupFree(obj->_A4);
            obj->_A4 = NULL;
        } else {
            obj->_A4 = NULL;
        }
    }
    if (obj->_A0 != NULL) {
        StaC5BezierObjReset(obj->_A0);
    }
    obj->_99 = 1;
    obj->_C4 = 0;
    if (lbl_3_data_1B820 != -1) {
        SoundRemoveEmitter(lbl_3_data_1B820);
        lbl_3_data_1B820 = -1;
    }
}

// .text:0x000F56CC size:0x564 mapped:0x80734760
void StaC5BezierObjTick(void* arg) {
    StaC5Ball* obj = arg;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION) {
        StaC5BezierObjStop(obj);
        obj->_7C = fn_3_F46A0;
    } else if (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL) {
        if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
            StaC5BezierObjStop(obj);
        }
        if (lbl_3_bss_AEE1) {
            lbl_3_bss_AEE1 = 0;
        }
        if (lbl_3_bss_AEE2) {
            lbl_3_bss_AEE2 = 0;
        }
    } else {
        if (obj->_99) {
            obj->_99 = 0;
        }
        if (obj->_A0 != NULL) {
            StaC5BezierObjUpdate(obj->_A0);
        }
        switch (obj->_C4) {
        case 0:
        case 1:
        case 2:
            StaC5BezierObjAimAtBall(obj);
            break;
        case 3:
            fn_3_F4BA0(obj);
            break;
        }
    }
}

// .text:0x000F4FBC size:0x710 mapped:0x80734050
void StaC5BezierObjAimAtBall(StaC5Ball* obj) {
    Vec dir;
    Vec unit;
    Vec fwd = { 0.0f, 0.0f, -1.0f };
    f32 dot;
    f32 angle;
    f32 dist;

    if (!g_Ball.deadBallReason) {
        dir.x = g_Ball.AtBat_Contact_BallPos.x - obj->pos.x;
        dir.y = 0.0f;
        dir.z = g_Ball.AtBat_Contact_BallPos.z - obj->pos.z;
        PSVECNormalize(&dir, &dir);
        dot = PSVECDotProduct(&dir, &fwd);
        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }
        angle = 57.29578f * (f32)acos(dot);
        if (angle > 90.0f) {
            angle = 90.0f;
        }
        if (dir.x < 0.0f) {
            angle = 360.0f - angle;
        }
        obj->_C0 = -angle;
        CTRLSetRotation(&obj->control, 0.0f, obj->_C0, 0.0f);
    }
    switch (obj->_C4) {
    case 0:
        if (g_Ball.AtBat_ContactResult >= 2) {
            break;
        }
        if (!lbl_3_bss_AEE2) {
            lbl_3_bss_AEE2 = 1;
            if (RandomIntBelow(100) + 1 > 63) {
                lbl_3_bss_AEE1 = 1;
            }
        }
        if (!lbl_3_bss_AEE1) {
            StaC5PickObjForBall();
            lbl_3_bss_AEE1 = 1;
        }
        break;
    case 1:
        if (g_Ball.physicsSubstruct.velocity.y < 0.0f) {
            obj->_A0->_C1 = 1;
            fn_3_F4C4C(obj);
            obj->_C4 = 3;
            dir.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
            dir.y = 0.0f;
            dir.z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
            dist = PSVECMag(&dir);
            if (dist > 68.0f) {
                PSVECNormalize(&dir, &unit);
                PSVECScale(&unit, 68.0f, &dir);
            }
            if (dist < 52.0f) {
                PSVECNormalize(&dir, &unit);
                PSVECScale(&unit, 52.0f, &dir);
            }
            StaC5BezierObjStartPath(obj->_A0, dir.x, dir.z);
            playStadiumSound(0);
        }
        break;
    case 2:
        dir.x = g_Ball.AtBat_Contact_BallPos.x;
        dir.y = 0.0f;
        dir.z = g_Ball.AtBat_Contact_BallPos.z;
        if (g_Ball.AtBat_ContactResult >= 2) {
            obj->_C4 = 0;
            break;
        }
        if (PSVECMag(&dir) > 52.0f) {
            if (dir.z < 45.0f) {
                dir.z = 45.0f;
            }
            StaC5BezierObjStartPath(obj->_A0, dir.x, dir.z);
            fn_3_F4C4C(obj);
            obj->_A0->_C1 = 1;
            obj->_C4 = 3;
            playStadiumSound(0);
        }
        break;
    }
}

// .text:0x000F4DAC size:0x210 mapped:0x80733E40
void StaC5PickObjForBall(void) {
    Vec vel;
    Vec dir;
    Vec forward = { 0.0f, 0.0f, 1.0f };
    u8 roll;
    u8 step = 100 / lbl_3_bss_B220;
    f32 speed;
    f32 angle;
    f32 t;
    u8 n = 0;
    StaC5Draw* draw;

    vel.x = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.x;
    vel.y = 0.0f;
    vel.z = g_Ball.physicsSubstruct.ballLandingSpotOrHeldSpot.z;
    PSVECNormalize(&vel, &dir);
    speed = PSVECMag(&vel);
    angle = 57.29578f * (f32)acos(PSVECDotProduct(&dir, &forward));
    if (angle < 18.0f) {
        roll = RandomIntBelow(100);
        while (roll / step != 0) {
            step += 100 / lbl_3_bss_B220;
            n++;
        }
        draw = &lbl_3_common_bss_350E4._00[n + lbl_3_bss_B21F];
    } else if (dir.x < 0.0f) {
        draw = &lbl_3_common_bss_350E4._00[lbl_3_bss_B21F];
    } else {
        draw = &lbl_3_common_bss_350E4._00[lbl_3_bss_B21F + 1];
    }
    t = angle / 45.0f;
    if (speed > 90.0 * (1.0 - t) + 73.0f * t) {
        return;
    }
    if (speed > 52.0f) {
        draw->_C4 = 1;
    } else {
        draw->_C4 = 2;
    }
}

// .text:0x000F4D00 size:0xAC mapped:0x80733D94
void fn_3_F4D00(StaC5Ball* obj) {
    Vec d;
    Vec target;

    PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    target.x = lbl_3_data_1B884[obj->_9C].pos.x;
    target.y = lbl_3_data_1B884[obj->_9C].pos.y;
    target.z = lbl_3_data_1B884[obj->_9C].pos.z;
    PSVECSubtract(&target, &obj->pos, &d);
    obj->vel.x = 0.2f * d.x;
    obj->vel.z = 0.2f * d.z;
}

// .text:0x000F4C4C size:0xB4 mapped:0x80733CE0
void fn_3_F4C4C(StaC5Ball* obj) {
    f32 angle = -obj->_C0;

    angle = 0.017453292f * angle;

    obj->vel.x = 3.0f * sinf_kludge(angle);
    obj->vel.y = 0.0f;
    obj->vel.z = 3.0f * -cosf_kludge(angle);
    PSVECScale(&obj->vel, -1.0f, &obj->vel);
}

// .text:0x000F4BA0 size:0xAC mapped:0x80733C34
void fn_3_F4BA0(StaC5Ball* obj) {
    Vec target;
    Vec d;

    PSVECAdd(&obj->pos, &obj->vel, &obj->pos);
    CTRLSetTranslation(&obj->control, obj->pos.x, -obj->pos.y, obj->pos.z);
    target.x = lbl_3_data_1B884[obj->_9C].pos.x;
    target.y = lbl_3_data_1B884[obj->_9C].pos.y;
    target.z = lbl_3_data_1B884[obj->_9C].pos.z;
    PSVECSubtract(&target, &obj->pos, &d);
    obj->vel.x = 0.2f * d.x;
    obj->vel.z = 0.2f * d.z;
}

// .text:0x000F46A0 size:0x500 mapped:0x80733734
void fn_3_F46A0(void* arg) {
    StaC5Ball* obj = arg;
    Vec dir;
    Vec fwd = { 0.0f, 0.0f, -1.0f };
    Vec up = { 0.0f, 1.0f, 0.0f }; // Unused, retained next to fwd in .rodata
    f32 angle;

    dir.x = lbl_3_bss_AEEC - obj->pos.x;
    dir.y = 0.0f;
    dir.z = lbl_3_data_1BA48 - obj->pos.z;
    PSVECNormalize(&dir, &dir);
    angle = 57.29578f * (f32)acos(PSVECDotProduct(&dir, &fwd));
    if (dir.x < 0.0f) {
        angle = 360.0f - angle;
    }
    obj->_C0 = -angle;
    CTRLSetRotation(&obj->control, 0.0f, obj->_C0, 0.0f);
    if (g_GameLogic.gameStatus != GAME_STATUS_INNING_TRANSITION) {
        StaC5BezierObjStop(obj);
        obj->_7C = StaC5BezierObjTick;
        return;
    }
    StaC5BezierObjUpdate(obj->_A0);
    switch (obj->_C4) {
    case 0:
        if (!lbl_3_bss_AEE1) {
            StaC5BezierObjStartPath(obj->_A0, lbl_3_bss_AEEC, lbl_3_data_1BA48);
            fn_3_F4C4C(obj);
            obj->_A0->_C1 = 1;
            obj->_C4 = 3;
            lbl_3_bss_AEE1 = 1;
            playStadiumSound(0);
        }
        break;
    case 3:
        fn_3_F4BA0(obj);
        if ((u8)obj->_A0->_C1 == 0) {
            lbl_3_bss_AEE1 = 0;
        }
        break;
    }
}

// .text:0x000F469C size:0x4 mapped:0x80733730
void fn_3_F469C(void) {
    return;
}

// .text:0x000F466C size:0x30 mapped:0x80733700
void StaC5BallPathChanged(void) {
    EndFielderCatchActions();
    g_FieldingLogic._13B = 1;
}

// .text:0x000F42A0 size:0x3CC mapped:0x80733334
void StaC5PathFxCreate(void) {
    StaC5Emitter* emitter = ParticleGroupCreate(StaC5PathFxUpdate, 0x80, 0, 8, 1, 0);

    if (emitter != NULL) {
        StaC5PathFxFillNodes(emitter);
    }
}

// .text:0x000F3EFC size:0x3A4 mapped:0x80732F90
void StaC5PathFxFillNodes(StaC5Emitter* emitter) {
    StaC5Particle* p = emitter->particles;
    u32 i = 0;

    emitter->_10 = lbl_3_bss_B560[0];
    while (p != NULL) {
        p->_38 = p->_3C = 10.0f;
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = -0.05f;
        p->pos.x = lbl_3_bss_B260.pts[0].x + (rand() % 600 - 300) / 100.0;
        p->pos.y = -16.5 + (rand() % 600 - 300) / 100.0;
        p->pos.z = lbl_3_bss_B260.pts[0].z + (rand() % 600 - 300) / 100.0;
        p->_28 = 25.0 + (rand() % 300 - 150) / 10.0f;
        p->_2C = 40.0 + (rand() % 300 - 150) / 10.0f;
        p->index = i;
        p->delay = (u8)i;
        p->color[0] = p->color[1] = p->color[2] = 0xFF;
        p->color[3] = 0;
        p->life = 500 - p->index;
        p->_1C = 0.3 + (rand() % 50) / 100.0f;
        p->_20 = 0.0f;
        p->_24 = 1 - (rand() % 2) * 2;
        p->_4D = 15;
        p->_4E = 0;
        i++;
        p = p->next;
    }
}

// .text:0x000F3CD0 size:0x22C mapped:0x80732D64
BOOL StaC5PathFxUpdate(StaC5Emitter* emitter) {
    StaC5Particle* p = emitter->particles;
    u32 alive = 0;

    ParticleListSortDepth(emitter);
    do {
        if (p->delay <= 0 && p->life != 0) {
            ParticleSetQuadSizeRot(p->_38, p->_3C, p->_20);
            ParticleDrawQuad(p, emitter->_10);
            if (-p->delay < 5) {
                p->_38 += (p->_28 - 10.0) / 5.0;
                p->_3C = p->_38;
                p->color[3] += 12.0;
            } else {
                p->_38 += (p->_2C - p->_28) / 495.0f;
                p->_3C = p->_38;
                p->color[3] += -60.0 / (495 - p->index);
                if (p->color[3] >= 60) {
                    p->color[3] = 0;
                }
            }
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->_20 += p->_1C * p->_24;
            p->life--;
        }
        p->delay--;
        if (p->life != 0) {
            alive++;
        }
    } while ((p = p->next) != NULL);
    return alive == 0;
}

// .text:0x000F3BB0 size:0x120 mapped:0x80732C44
void StaC5BezierObjReset(StaC5Draw* draw) {
    fn_3_F3AE0(draw);
    draw->_C1 = 0;
    draw->_90_7 = 1;
    draw->_74 = &lbl_8036E548._6C->models[lbl_3_bss_B219 + draw->_9C];
    draw->_C4 = 0;
    draw->_99 = 1;
}

// .text:0x000F3AE0 size:0xD0 mapped:0x80732B74
void fn_3_F3AE0(StaC5Draw* draw) {
    f32 angle;
    f32 x;
    f64 z;

    draw->_AC = lbl_3_data_1B884[draw->_9C].pos.x;
    draw->_B0 = lbl_3_data_1B884[draw->_9C].pos.z;
    z = draw->_B0;
    x = draw->_AC;
    angle = lbl_3_data_1B884[draw->_9C].rotY;
    StaC5ObjSetPose(draw, x, 10.0f, z, -angle);
}

// .text:0x000F3A5C size:0x84 mapped:0x80732AF0
void StaC5ObjSetPose(StaC5Draw* draw, f32 x, f32 y, f32 z, f32 rotY) {
    draw->_A0.x = x;
    draw->_A0.y = y;
    draw->_A0.z = z;
    draw->_B4 = rotY;
    draw->control.type = 0;
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, rotY, 0.0f);
}

// .text:0x000F3A04 size:0x58 mapped:0x80732A98
void fn_3_F3A04(StaC5Draw* draw) {
    u32 i;
    StaC5Actor* actor = draw->_74->_00;

    for (i = 0; i < actor->_06; i++) {
    }
}

// .text:0x000F38D4 size:0x130 mapped:0x80732968
void StaC5BinomialTableInit(void) {
    u32 i;

    for (i = 0; i < 7; i++) {
        lbl_3_bss_B244[i] = StaC5Binomial(6, i);
    }
}

// .text:0x000F37BC size:0x118 mapped:0x80732850
u32 StaC5Binomial(u32 n, u32 k) {
    u32 result = 1;
    u32 i;

    for (i = 1; i <= k; i++) {
        result = result * (n - i + 1) / i;
    }
    return result;
}

// .text:0x000F31E0 size:0x5DC mapped:0x80732274
void StaC5BezierObjStartPath(StaC5Draw* draw, f32 x, f32 z) {
    lbl_3_bss_B224 = 0.01f;
    draw->_B8 = 0.7f;
    LayoutPathControlPoints(draw, x, z);
    StaC5PathFxCreate();
    StaC5ObjSetPose(draw, lbl_3_bss_B260.pts[0].x, 16.5f, lbl_3_bss_B260.pts[0].z, *draw->_BCp);
    lbl_3_bss_AEE4 = 0;
}

// .text:0x000F2FFC size:0x1E4 mapped:0x80732090
void LayoutPathControlPoints(StaC5Draw* draw, f32 x, f32 z) {
    Vec dir;
    s8 side;

    side = (x - draw->_AC) / fabs_inline(x - draw->_AC);
    if (side == 0) {
        side = -(draw->_AC / fabs_inline(draw->_AC));
    }
    dir.x = x - draw->_AC;
    dir.y = 0.0f;
    dir.z = z - draw->_B0;
    PSVECNormalize(&dir, &dir);
    lbl_3_bss_B260.pts[0].x = draw->_AC + 10.0f * dir.x;
    lbl_3_bss_B260.pts[0].y = 0.0f;
    lbl_3_bss_B260.pts[0].z = draw->_B0 + 10.0f * dir.z;
    lbl_3_bss_B260.pts[1].x = draw->_AC + 0.33333334f * (x - draw->_AC);
    lbl_3_bss_B260.pts[1].y = 0.0f;
    lbl_3_bss_B260.pts[1].z = draw->_B0 + 0.33333334f * (z - draw->_B0);
    lbl_3_bss_B260.pts[2].x = draw->_AC + 0.6666667f * (x - draw->_AC);
    lbl_3_bss_B260.pts[2].y = 0.0f;
    lbl_3_bss_B260.pts[2].z = draw->_B0 + 0.6666667f * (z - draw->_B0);
    lbl_3_bss_B260.pts[3].x = x;
    lbl_3_bss_B260.pts[3].y = 0.0f;
    lbl_3_bss_B260.pts[3].z = z;
    lbl_3_bss_B260.pts[4].x = x + (side * 80 - x) / 3.0f;
    lbl_3_bss_B260.pts[4].y = 0.0f;
    lbl_3_bss_B260.pts[4].z = z;
    lbl_3_bss_B260.pts[5].x = x + 2.0f * (side * 80 - x) / 3.0f;
    lbl_3_bss_B260.pts[5].y = 0.0f;
    lbl_3_bss_B260.pts[5].z = z;
    lbl_3_bss_B260.pts[6].x = side * 80;
    lbl_3_bss_B260.pts[6].y = 0.0f;
    lbl_3_bss_B260.pts[6].z = z;
}

// .text:0x000F2938 size:0x6C4 mapped:0x807319CC
void MoveBallAlongBezier(StaC5Draw* draw) {
    Vec pos;
    Vec dir;
    Vec fwd = { 0.0f, 0.0f, -1.0f };
    StaC5Draw* other;
    f32 s;
    f32 t;
    f32 angle;
    u32 i;

    t = 0.42f * lbl_3_bss_B224 * lbl_3_bss_AEE4;
    s = 1.0f - t;
    for (i = 0; i < 7; i++) {
        lbl_3_bss_B228[i] = lbl_3_bss_B244[i] * pow(t, i) * pow(s, 6 - i);
    }
    pos = draw->_A0;
    pos.z = 0.0f;
    pos.x = 0.0f;
    for (i = 0; i < 7; i++) {
        pos.x += lbl_3_bss_B228[i] * lbl_3_bss_B260.pts[i].x;
        pos.z += lbl_3_bss_B228[i] * lbl_3_bss_B260.pts[i].z;
    }
    pos.y += draw->_B8;
    PSVECSubtract(&pos, &draw->_A0, &dir);
    if (pos.y < 0.0f) {
        pos.y = 0.0f;
        draw->_B8 = 0.5f * -draw->_B8;
        if (draw->_B8 > 0.022f) {
            playStadiumSound(1);
        } else if (lbl_3_data_1B820 == -1) {
            lbl_3_data_1B820 = SoundAddEmitter(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 2, &pos, &dir, 3);
        } else {
            SoundUpdateEmitter(lbl_3_data_1B820, &pos, &dir);
        }
    }
    draw->_B8 -= 0.044f;
    dir.y = 0.0f;
    if (PSVECMag(&dir)) {
        PSVECNormalize(&dir, &dir);
        PSVECNormalize(&fwd, &fwd);
        angle = 57.29578f * (f32)acos(PSVECDotProduct(&dir, &fwd));
        if (dir.x < 0.0f) {
            angle = 360.0f - angle;
        }
    } else {
        angle = -draw->_B4;
    }
    StaC5ObjSetPose(draw, pos.x, pos.y, pos.z, -angle);
    if (draw->_A0.y < 0.5 && draw->_B8 <= 0.0f) {
        for (i = 0; i < lbl_3_bss_B21C; i++) {
            other = &lbl_3_common_bss_350E4._00[lbl_3_bss_B21B + i];
            if (other->_C6 < 3) {
                fn_3_F2724(draw, other);
            }
        }
    }
    StaC5BezierObjGroundFx(draw);
    lbl_3_bss_AEE4++;
}

// .text:0x000F2724 size:0x214 mapped:0x807317B8
void fn_3_F2724(StaC5Draw* draw, StaC5Draw* target) {
    Vec d;
    f32 sn;
    f32 cs;
    f32 m00;
    f32 m01;
    f32 m10;
    f32 m11;
    f32 x;
    f32 z;

    sn = sinf_kludge(-(0.017453292f * draw->_B4));
    cs = cosf_kludge(-(0.017453292f * draw->_B4));
    PSVECSubtract(&target->_A0, &draw->_A0, &d);
    d.y = 0.0f;
    m00 = cosf_kludge(-(0.017453292f * draw->_B4));
    m01 = sinf_kludge(-(0.017453292f * draw->_B4));
    m10 = sinf_kludge(-(0.017453292f * draw->_B4));
    m11 = cosf_kludge(-(0.017453292f * draw->_B4));
    x = fabs_inline(d.x * m00 + d.z * m01);
    z = fabs_inline(d.x * -m10 + d.z * m11);
    if (x <= 3.0 && z <= 1.75) {
        target->_C6 = 5;
        playStadiumSound(11);
    }
}

// .text:0x000F2448 size:0x2DC mapped:0x807314DC
s32 StaC5BezierObjFindHitFielder(StaC5Draw* draw) {
    Vec d;
    Vec pos;
    u8 fielders[7] = { 2, 3, 4, 5, 6, 7, 8 };
    f32 sn;
    f32 cs;
    f32 m00;
    f32 m01;
    f32 m10;
    f32 m11;
    f32 x;
    f32 z;
    f32 range;
    u32 i;
    StaC5Fielder* fielder;

    sn = sin(-(0.017453292f * draw->_B4));
    cs = cos(-(0.017453292f * draw->_B4));
    for (i = 0; i < 7; i++) {
        fielder = &g_Fielders[fielders[i]];
        memset(&pos, 0, sizeof(Vec));
        ModelPartTransformPoint(fielders[i], 4, &pos);
        pos.y *= -1.0f;
        if (pos.y < draw->_A0.y) {
            range = fielder->_16C;
        } else {
            range = 4.6666665f;
        }
        if (range < fabs_inline(pos.y - draw->_A0.y) || fielder == NULL || fielder->_210 != 0) {
            continue;
        }
        PSVECSubtract(&fielder->pos, &draw->_A0, &d);
        m00 = cos(-(0.017453292f * draw->_B4));
        m01 = sin(-(0.017453292f * draw->_B4));
        m10 = sin(-(0.017453292f * draw->_B4));
        m11 = cos(-(0.017453292f * draw->_B4));
        x = d.x * m00 + d.z * m01;
        z = d.x * -m10 + d.z * m11;
        x = fabs_inline(x);
        z = fabs_inline(z);
        if (x <= 3.0 && z <= 1.75) {
            playStadiumSound(4);
            return (s8)fielders[i];
        }
    }
    return -1;
}

// .text:0x000F22FC size:0x14C mapped:0x80731390
void StaC5KnockFielder(StaC5Draw* draw, s8 idx) {
    Vec dir;
    StaC5Draw* other;
    u32 i;
    s32 angle;

    PSVECSubtract(&g_Fielders[idx].pos, &draw->_A0, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    angle = Atan2Angle(dir.x, dir.z);
    FielderStartKnockback(idx, angle);
    IsPointInView(&draw->_A0);
    for (i = 0; i < lbl_3_bss_B21C; i++) {
        other = &lbl_3_common_bss_350E4._00[lbl_3_bss_B21B + i];
        if (other->_C6 == 3 && other->_C1 == idx) {
            other->_B8 = 0.017453292f * (-other->_AC - 180.0f);
            other->_C6 = 4;
            other->_BC = 0.5f;
            g_Fielders[idx]._217--;
        }
    }
}

// .text:0x000F1E2C size:0x4D0 mapped:0x80730EC0
void StaC5BezierObjGroundFx(StaC5Draw* draw) {
    VecSrcDst line;
    CollisionStruct hit;
    Vec mid0;
    Vec mid1;
    Vec front;
    Vec fwd = { 0.0f, 0.0f, -1.0f };
    f32 angle;
    u8 hitFront;
    u8 hitLeft;
    u8 hitRight;

    if (draw->_A0.y > 0.0f) {
        return;
    }
    angle = -(0.017453292f * draw->_B4);
    front.x = 5.5 * (fwd.x * cosf_kludge(angle) + fwd.z * -sinf_kludge(angle));
    front.z = 5.5 * (fwd.x * sinf_kludge(angle) + fwd.z * cosf_kludge(angle));
    PSVECAdd(&front, &draw->_A0, &front);
    front.y = 0.0f;
    line.src.x = line.dst.x = front.x;
    line.src.z = line.dst.z = front.z;
    line.src.y = -1.0f;
    line.dst.y = 1.0f;
    hitFront = checkCollision(&line, &hit, 0, FALSE) & 0x7F;
    if (hitFront == BALL_COLLISION_TYPE_WATER) {
        if ((u8)draw->_C4 % lbl_3_data_1B998 != 0) {
            draw->_C4++;
            return;
        }
        SpawnBallImpactEffect(&line.src, 1, 0.0f, lbl_3_data_1B99C);
    }
    line.src.x = lbl_3_data_1BA4C[0][0] * cosf_kludge(angle) + lbl_3_data_1BA4C[0][1] * -sinf_kludge(angle);
    line.src.z = lbl_3_data_1BA4C[0][0] * sinf_kludge(angle) + lbl_3_data_1BA4C[0][1] * cosf_kludge(angle);
    PSVECAdd(&front, &line.src, &line.src);
    line.dst.x = line.src.x;
    line.dst.z = line.src.z;
    line.src.y = -1.0f;
    line.dst.y = 1.0f;
    hitLeft = checkCollision(&line, &hit, 0, FALSE) & 0x7F;
    if (hitLeft == BALL_COLLISION_TYPE_WATER) {
        if ((u8)draw->_C4 % lbl_3_data_1B998 != 0) {
            draw->_C4++;
            return;
        }
        SpawnBallImpactEffect(&line.src, 1, 0.0f, lbl_3_data_1B99C);
    }
    line.src.x = lbl_3_data_1BA4C[1][0] * cosf_kludge(angle) + lbl_3_data_1BA4C[1][1] * -sinf_kludge(angle);
    line.src.z = lbl_3_data_1BA4C[1][0] * sinf_kludge(angle) + lbl_3_data_1BA4C[1][1] * cosf_kludge(angle);
    PSVECAdd(&front, &line.src, &line.src);
    line.dst.x = line.src.x;
    line.dst.z = line.src.z;
    line.src.y = -1.0f;
    line.dst.y = 1.0f;
    hitRight = checkCollision(&line, &hit, 0, FALSE) & 0x7F;
    if (hitRight == BALL_COLLISION_TYPE_WATER) {
        if ((u8)draw->_C4 % lbl_3_data_1B998 != 0) {
            draw->_C4++;
            return;
        }
        SpawnBallImpactEffect(&line.src, 1, 0.0f, lbl_3_data_1B99C);
    }
    if (hitFront == BALL_COLLISION_TYPE_WATER) {
        if (hitLeft == BALL_COLLISION_TYPE_WATER) {
            PSVECSubtract(&line.src, &front, &mid0);
            mid0.x *= 0.5f;
            mid0.z *= 0.5f;
            PSVECAdd(&mid0, &front, &mid0);
            SpawnBallImpactEffect(&mid0, 1, 0.0f, lbl_3_data_1B99C);
        }
        if (hitRight == BALL_COLLISION_TYPE_WATER) {
            PSVECSubtract(&line.src, &front, &mid1);
            mid1.x *= 0.5f;
            mid1.z *= 0.5f;
            PSVECAdd(&mid1, &front, &mid1);
            SpawnBallImpactEffect(&mid1, 1, 0.0f, lbl_3_data_1B99C);
        }
    }
    draw->_C4 += ((hitFront | hitLeft | hitRight) & BALL_COLLISION_TYPE_WATER) != 0;
}

// .text:0x000F193C size:0x4F0 mapped:0x807309D0
void StaC5BezierObjUpdate(StaC5Draw* draw) {
    VecSrcDst line;
    CollisionStruct hit;
    StaC5Model* model = draw->_74;
    f32 rotY;
    u8 type;
    s32 idx;

    switch ((u8)draw->_C1) {
    case 0:
        rotY = *draw->_BCp;
        draw->_B4 = rotY;
        draw->control.type = 0;
        CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
        CTRLSetRotation(&draw->control, 0.0f, rotY, 0.0f);
        break;
    case 1:
        if (!draw->_90_7) {
            draw->_90_7 = 1;
        }
        memcpy(&line.src, &draw->_A0, sizeof(Vec));
        line.src.y *= -1.0f;
        MoveBallAlongBezier(draw);
        memcpy(&line.dst, &draw->_A0, sizeof(Vec));
        line.dst.y *= -1.0f;
        AnimateActorBones(model->_00);
        type = checkCollision(&line, &hit, 0, FALSE) & 0xF;
        if (type == BALL_COLLISION_TYPE_WALL || type == BALL_COLLISION_TYPE_UNCLIMBABLE_WALL) {
            draw->_C1 = 2;
            SoundRemoveEmitter(lbl_3_data_1B820);
            lbl_3_data_1B820 = -1;
            playStadiumSound(3);
            fn_3_F3A04(draw);
            fn_3_F18A4(draw);
        } else if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
            idx = StaC5BezierObjFindHitFielder(draw);
            if ((s8)idx > -1) {
                StaC5KnockFielder(draw, idx);
            }
        }
        break;
    case 2:
        StaC5BezierObjFinishAnim(draw);
        break;
    }
}

// .text:0x000F18A4 size:0x98 mapped:0x80730938
void fn_3_F18A4(StaC5Draw* draw) {
    StaC5Model* model = &lbl_8036E548._6C->models[lbl_3_bss_B218];

    draw->_74 = model;
    model->_5C = 0.0f;
    model->_59 = 1;
    ACTSetAnimTime(model->_00, model->_5C);
    draw->_B4 += 180.0;
    AnimateActorBones(model->_00);
}

// .text:0x000F1750 size:0x154 mapped:0x807307E4
void StaC5BezierObjFinishAnim(StaC5Draw* draw) {
    StaC5Model* model = draw->_74;

    if (!ACTGetAnimTimeLeft(model->_00)) {
        StaC5BezierObjReset(draw);
    } else {
        AnimateActorBones(model->_00);
    }
}

// .text:0x000F1674 size:0xDC mapped:0x80730708
void StaC5PropTakeBall(void) {
    playStadiumSound(5);
    SetBallHeldIfThrown();
    StaC5BallPathChanged();
}

// .text:0x000F1518 size:0x15C mapped:0x807305AC
void StaC5RollingObjReset(StaC5Draw* draw) {
    draw->_C5 = lbl_3_data_1B9A4[draw->_9C]._14;
    draw->_C6 = 1;
    draw->_C7 = 0;
    draw->_C1 = -1;
    if (!draw->_90_7) {
        draw->_90_7 = 1;
    }
    draw->_99 = 1;
    draw->_B0 = 0.0f;
    StaC5RollingObjInitPose(draw);
    AnimCtrlSetBank(draw->_74, lbl_3_bss_B154[0]);
    draw->_74->_58 = 1;
    draw->_C0 = 0;
}

// .text:0x000F1448 size:0xD0 mapped:0x807304DC
void StaC5RollingObjInitPose(StaC5Draw* draw) {
    draw->_A0.x = lbl_3_data_1B9A4[draw->_9C].pos.x;
    draw->_A0.y = lbl_3_data_1B9A4[draw->_9C].pos.y;
    draw->_A0.z = lbl_3_data_1B9A4[draw->_9C].pos.z;
    draw->_AC = -lbl_3_data_1B9A4[draw->_9C].rotY;
    draw->control.type = 0;
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_AC, 0.0f);
    CTRLSetScale(&draw->control, 1.0f, 1.0f, 1.0f);
}

// .text:0x000F13F8 size:0x50 mapped:0x8073048C
void StaC5ClearBoneCtrlFlags(StaC5Draw* draw) {
    StaC5Actor* actor = draw->_74->_00;
    u32 i;

    for (i = 0; i < actor->_06; i++) {
        StaC5Bone* bone = actor->_18[i];
        bone->_60 = 0;
        bone->_A4 = 0;
    }
    draw->_74->_58 = 0;
}

// .text:0x000F0FA4 size:0x454 mapped:0x80730038
void StaC5RollingObjTick(void* arg) {
    StaC5Draw* draw = arg;
    StaC5Model* model = draw->_74;

    if (g_GameLogic.gameStatus == GAME_STATUS_PAUSED) {
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION) {
        if (!draw->_99) {
            StaC5RollingObjReset(draw);
        }
        return;
    }
    if (draw->_99) {
        draw->_99 = 0;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT) {
        if (draw->_C6 >= 4) {
            StaC5RollingObjReset(draw);
        }
        return;
    }
    if (model->_58) {
        AnimateActorBones(model->_00);
    }
    switch (draw->_C6) {
    case 0:
    case 1:
        StaC5RollingObjFindFielder(draw);
        break;
    case 2:
        StaC5RollingObjFollowFielder(draw);
        break;
    case 4:
        StaC5RollingObjUpdate(draw);
        break;
    case 5:
        StaC5RollingObjSquash(draw);
        break;
    case 6:
        StaC5RollingObjBlinkOut(draw);
        break;
    }
}

static inline void offsetPos(Vec* out, Vec* pos, f32 x, f32 y, f32 z) {
    out->x = pos->x + x;
    out->y = pos->y + y;
    out->z = pos->z + z;
}

static inline void turnTowardHome(StaC5Draw* draw) {
    Vec to;
    Vec fwd;
    Vec cross;
    f32 angle;
    f32 dot;

    to.x = lbl_3_data_1B9A4[draw->_9C].pos.x - draw->_A0.x;
    to.y = 0.0f;
    to.z = lbl_3_data_1B9A4[draw->_9C].pos.z - draw->_A0.z;
    PSVECNormalize(&to, &to);
    angle = -(0.017453292f * draw->_AC);
    fwd.x = cos(angle);
    fwd.y = 0.0f;
    fwd.z = sin(angle);
    PSVECNormalize(&fwd, &fwd);
    dot = PSVECDotProduct(&to, &fwd);
    if (dot < -1.0) {
        dot = -1.0f;
    }
    draw->_B4 = 57.29578f * (f32)acos(dot);
    PSVECCrossProduct(&to, &fwd, &cross);
    if (cross.y < 0.0f) {
        draw->_C4 = 1;
    } else {
        draw->_C4 = -1;
    }
}

// .text:0x000F082C size:0x778 mapped:0x8072F8C0
void StaC5RollingObjFindFielder(StaC5Draw* draw) {
    Vec next;
    StaC5Fielder* fielder;
    u32 i;
    f32 x;
    f32 z;
    f32 angle;

    for (i = 0; i < 9; i++) {
        fielder = &g_Fielders[i];
        if (fielder == NULL) {
            break;
        }
        if (!StaC5PointInQuad(fielder->pos, draw->_C5) && fielder->_15C <= 0.0f) {
            draw->_C1 = i;
            draw->_C6 = 2;
            AnimCtrlSetBank(draw->_74, lbl_3_bss_B154[1]);
            return;
        }
    }
    switch (draw->_C6) {
    case 0:
        spawnDrawEffect(draw);
        if (draw->_B4 > 0.0f) {
            if (draw->_B4 < 0.5) {
                draw->_AC += draw->_C4 * draw->_B4;
                draw->_B4 = 0.0f;
            } else {
                draw->_AC += 0.5 * draw->_C4;
                draw->_B4 -= 0.5;
            }
            draw->_C7++;
        } else {
            draw->_C7 = 0;
            draw->_C6 = 1;
        }
        break;
    case 1:
        if (draw->_C7 < 20) {
            draw->_C7++;
            x = -draw->_AC;
            angle = 0.017453292f * x;
            x = cos(angle);
            z = sin(angle);
            offsetPos(&next, &draw->_A0, 0.08 * x, 0.0f, 0.08 * z);
            if (StaC5PointInQuadByValue(next, draw->_C5) != FALSE) {
                turnTowardHome(draw);
                draw->_C6 = 0;
            } else {
                draw->_A0.x = next.x;
                draw->_A0.y = next.y;
                draw->_A0.z = next.z;
            }
        } else {
            if (RandomIntBelow(10) < 8) {
                draw->_C6 = 0;
                draw->_B4 = RandomIntBelow(60) + 1;
                draw->_C4 = RandomIntBelow(2) * -1 + 1;
            }
            draw->_C7 = 0;
        }
        spawnDrawEffect(draw);
        break;
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_AC, 0.0f);
}

// .text:0x000F0224 size:0x608 mapped:0x8072F2B8
void StaC5RollingObjFollowFielder(StaC5Draw* draw) {
    Vec next;
    Vec diff;
    Vec dir;
    Vec right = { 1.0f, 0.0f, 0.0f };
    StaC5Player* player;
    StaC5Fielder* fielder;
    StaC5Draw* other;
    f32 angle;
    u32 i;

    player = lbl_8036E548._2C50[draw->_C1];
    fielder = &g_Fielders[draw->_C1];
    if (StaC5PointInQuad(fielder->pos, draw->_C5)) {
        draw->_C6 = 1;
        draw->_C1 = -1;
        AnimCtrlSetBank(draw->_74, lbl_3_bss_B154[0]);
        draw->_C7 = 0;
        return;
    }
    diff.x = fielder->pos.x - draw->_A0.x;
    diff.y = 0.0f;
    diff.z = fielder->pos.z - draw->_A0.z;
    PSVECNormalize(&diff, &dir);
    next.x = draw->_A0.x + 0.12 * dir.x;
    next.y = draw->_A0.y;
    next.z = draw->_A0.z + 0.12 * dir.z;
    if (StaC5PointInQuadByValue(next, draw->_C5) == FALSE) {
        draw->_A0.x = next.x;
        draw->_A0.y = next.y;
        draw->_A0.z = next.z;
    }
    PSVECNormalize(&right, &right);
    angle = 57.29578f * (f32)acos(PSVECDotProduct(&dir, &right));
    if (diff.z < 0.0f) {
        angle = 360.0f - angle;
    }
    draw->_AC = -angle;
    memset(&diff, 0, sizeof(Vec));
    ModelPartTransformPoint(draw->_C1, 0x23, &diff);
    diff.y *= -1.0f;
    if ((f32)sqrt(pow(fielder->pos.x - draw->_A0.x, 2.0) + pow(fielder->pos.z - draw->_A0.z, 2.0)) < 1.25f &&
        fabs_inline(diff.y) <= 0.5)
    {
        StaC5ClearBoneCtrlFlags(draw);
        for (i = 0; i < lbl_3_bss_B21C; i++) {
            if (i != draw->_9C) {
                other = &lbl_3_common_bss_350E4._00[i + lbl_3_bss_B21B];
                if (other->_C6 == 3 && other->_C1 == draw->_C1) {
                    draw->_C0++;
                }
            }
        }
        draw->_C7 = 0;
        draw->_C6 = 3;
        if (IsPointInView(&fielder->pos)) {
            playStadiumSound(10);
        }
        g_Fielders[draw->_C1]._217++;
        draw->_C2 = fielder->_17A;
        draw->_C3 = player->_255;
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_AC, 0.0f);
    spawnDrawEffect(draw);
    draw->_C7++;
}

// .text:0x000F0184 size:0xA0 mapped:0x8072F218
void fn_3_F0184(void) {
    u32 i;
    StaC5Draw* draw;

    if (lbl_3_bss_AEE8) {
        fn_800B0A14_removeQueue();
        lbl_3_bss_AEE8 = 0;
        return;
    }
    for (i = 0; i < lbl_3_bss_B21C; i++) {
        draw = &lbl_3_common_bss_350E4._00[i + lbl_3_bss_B21B];
        if (draw != NULL && draw->_C6 == 3) {
            fn_3_EFB54(draw);
        }
    }
}

// .text:0x000EFB54 size:0x630 mapped:0x8072EBE8
void fn_3_EFB54(StaC5Draw* draw) {
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec off;
    Vec right = { 1.0f, 0.0f, 0.0f };
    Vec u;
    Vec w;
    Vec axis;
    Quaternion q;
    Quaternion q1;
    Quaternion q2;
    StaC5Player* player;
    s32 i;
    s8 side;
    f32 angle;
    f32 depth;
    f32 radius;
    f32 yaw;

    player = lbl_8036E548._2C50[draw->_C1];
    if (player == NULL) {
        return;
    }
    if (player->_255 != draw->_C3) {
        for (i = 0; i < 9; i++) {
            player = lbl_8036E548._2C50[i];
            if (player != NULL && draw->_C3 == player->_255) {
                draw->_C1 = player->_254;
                break;
            }
        }
    }
    if (player == NULL) {
        return;
    }
    memset(&pos, 0, sizeof(Vec));
    if (!player->_25A) {
        ModelPartTransformPoint(player->_254, 0x22, &pos);
        side = -1;
    } else {
        ModelPartTransformPoint(player->_254, 0x1E, &pos);
        side = 1;
    }
    switch (draw->_C0) {
    case 0:
        angle = -player->_44 - 0.017453292f * (side * 30 + 90);
        break;
    case 1:
        angle = -player->_44 - 0.017453292f * (side * 30 + 60);
        break;
    case 2:
        angle = -player->_44 - 0.017453292f * (side * 30 + 120);
        break;
    }
    if (pos.y < 0.0f) {
        depth = pos.y;
        if (pos.y < -2.5f) {
            depth = -2.5f;
        }
        radius = sqrt(6.25f - depth * depth);
    } else {
        depth = 0.0f;
        radius = 2.5f;
    }
    off.x = -radius * (f32)cos(angle);
    off.y = -depth;
    off.z = -radius * (f32)sin(angle);
    pos.x += off.x / 2.0f;
    pos.y += off.y / 2.0f;
    pos.z += off.z / 2.0f;
    pos.y *= -1.0f;
    off.x *= -1.0f;
    off.y *= -1.0f;
    off.z *= -1.0f;
    draw->_A0 = pos;
    u = w = off;
    w.z = 0.0f;
    u.y = 0.0f;
    w.x = sqrt(pow(off.x, 2.0) + pow(off.z, 2.0));
    if (0.0f != radius) {
        PSVECNormalize(&u, &u);
    }
    PSVECNormalize(&w, &w);
    yaw = acos(PSVECDotProduct(&u, &right));
    draw->_AC = 57.29578f * -yaw;
    if (u.z < 0.0f) {
        draw->_AC = 360.0f - draw->_AC;
    }
    axis.x = axis.z = 0.0f;
    axis.y = 1.0f;
    C_QUATRotAxisRad(&q1, &axis, 0.017453292f * draw->_AC);
    draw->_B0 = 57.29578f * (f32)acos(PSVECDotProduct(&w, &right));
    if (w.y < 0.0f) {
        draw->_B0 = 360.0f - draw->_B0;
    }
    axis.x = axis.y = 0.0f;
    axis.z = 1.0f;
    C_QUATRotAxisRad(&q2, &axis, 0.017453292f * draw->_B0);
    PSQUATMultiply(&q1, &q2, &q);
    PSQUATNormalize(&q, &q);
    if (!PSQUATDotProduct(&q, &q)) {
        axis.x = axis.z = 0.0f;
        axis.y = 1.0f;
        C_QUATRotAxisRad(&q, &axis, 0.0f);
    }
    if (player->_25D != 1) {
        draw->_90_7 = 0;
    } else {
        draw->_90_7 = 1;
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetQuat(&draw->control, q.x, q.y, q.z, q.w);
}

// .text:0x000EF930 size:0x224 mapped:0x8072E9C4
void StaC5RollingObjUpdate(StaC5Draw* draw) {
    Quaternion q;
    Quaternion rot;
    Vec cross;
    Vec vel;
    Vec down;
    f32 angle;
    Vec axis = { 0.0f, -1.0f, 0.0f };

    vel.x = 0.3 * cosf_kludge(draw->_B8);
    vel.y = draw->_BC;
    vel.z = 0.3 * sinf_kludge(draw->_B8);
    PSVECAdd(&draw->_A0, &vel, &draw->_A0);
    if (draw->_BC < 0.0f && draw->_A0.y - 1.0f < 0.0f) {
        draw->_A0.x -= vel.x;
        draw->_A0.y = 1.0f;
        draw->_A0.z -= vel.z;
        draw->_C6 = 6;
        draw->_C7 = 75;
    } else {
        draw->_BC -= 0.044;
    }
    C_QUATRotAxisRad(&rot, &axis, -(0.017453292f * draw->_AC));
    vel.y = -vel.y;
    down.x = -vel.x;
    down.y = -0.5f;
    down.z = -vel.z;
    PSVECNormalize(&vel, &vel);
    PSVECNormalize(&down, &down);
    PSVECCrossProduct(&down, &vel, &cross);
    angle = acos(PSVECDotProduct(&vel, &down));
    if (1.0f != angle && -1.0f != angle) {
        C_QUATRotAxisRad(&q, &cross, angle);
        PSQUATMultiply(&q, &rot, &q);
        PSQUATNormalize(&q, &q);
        CTRLSetQuat(&draw->control, q.x, q.y, q.z, q.w);
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
}

// .text:0x000EF890 size:0xA0 mapped:0x8072E924
void StaC5RollingObjSquash(StaC5Draw* draw) {
    StaC5ClearBoneCtrlFlags(draw);
    CTRLSetScale(&draw->control, 2.0f, 0.1f, 2.0f);
    draw->_C6 = 6;
    draw->_C7 = 75;
}

// .text:0x000EF800 size:0x90 mapped:0x8072E894
void StaC5RollingObjBlinkOut(StaC5Draw* draw) {
    if (draw->_C7 == 0) {
        CTRLSetTranslation(&draw->control, draw->_A0.x, 100.0f, draw->_A0.z);
    } else {
        if (draw->_C7 % 6 == 0) {
            draw->_90_7 = 0;
        } else {
            draw->_90_7 = 1;
        }
        draw->_C7--;
    }
}

// .text:0x000EF7B4 size:0x4C mapped:0x8072E848
BOOL StaC5PointInQuadByValue(Vec pos, u8 block) {
    return StaC5PointInQuad(pos, block) != 0;
}

// .text:0x000EF55C size:0x258 mapped:0x8072E5F0
u8 StaC5PointInQuad(Vec pos, u8 block) {
    Vec to;
    Vec edge;
    Vec cross;
    u8 sidesA[2][2] = { { 1, 3 }, { 0, 2 } };
    u8 sidesB[2][2] = { { 0, 1 }, { 2, 3 } };
    f32 (*corners)[2];
    u8 (*side)[2];
    u32 j;
    u32 i;
    s8 sign;

    if (pos.y > 0.0f) {
        return 1;
    }
    corners = lbl_3_data_1B824[block];
    side = sidesA;
    for (i = 0, sign = -1; i < 2; i++, sign += 2, side++) {
        to.x = pos.x - corners[(*side)[0]][0];
        to.z = pos.z - corners[(*side)[0]][1];
        edge.x = corners[(*side)[1]][0] - corners[(*side)[0]][0];
        edge.y = 0.0f;
        edge.z = corners[(*side)[1]][1] - corners[(*side)[0]][1];
        to.y = 0.0f;
        PSVECNormalize(&to, &to);
        PSVECNormalize(&edge, &edge);
        PSVECCrossProduct(&edge, &to, &cross);
        if (cross.y * sign < 0.0f) {
            return 1;
        }
    }
    side = sidesB;
    for (j = 0, sign = -1; j < 2; j++, sign += 2, side++) {
        to.x = pos.x - corners[(*side)[0]][0];
        to.z = pos.z - corners[(*side)[0]][1];
        edge.x = corners[(*side)[1]][0] - corners[(*side)[0]][0];
        edge.y = 0.0f;
        edge.z = corners[(*side)[1]][1] - corners[(*side)[0]][1];
        to.y = 0.0f;
        PSVECNormalize(&to, &to);
        PSVECNormalize(&edge, &edge);
        PSVECCrossProduct(&edge, &to, &cross);
        if (cross.y * sign < 0.0f) {
            return 1;
        }
    }
    return 0;
}

// .text:0x000EF408 size:0x154 mapped:0x8072E49C
void StaC5RollingObjFaceHome(StaC5Draw* draw) {
    Vec to;
    Vec facing;
    Vec cross;
    f32 angle;
    f32 dot;

    to.x = lbl_3_data_1B9A4[draw->_9C].pos.x - draw->_A0.x;
    to.y = 0.0f;
    to.z = lbl_3_data_1B9A4[draw->_9C].pos.z - draw->_A0.z;
    PSVECNormalize(&to, &to);
    angle = -(0.017453292f * draw->_AC);
    facing.x = cos(angle);
    facing.y = 0.0f;
    facing.z = sin(angle);
    PSVECNormalize(&facing, &facing);
    dot = PSVECDotProduct(&to, &facing);
    if (dot < -1.0) {
        dot = -1.0f;
    }
    draw->_B4 = 57.29578f * (f32)acos(dot);
    PSVECCrossProduct(&to, &facing, &cross);
    if (cross.y < 0.0f) {
        draw->_C4 = 1;
    } else {
        draw->_C4 = -1;
    }
    draw->_C6 = 0;
}

// .text:0x000EF3D4 size:0x34 mapped:0x8072E468
void StaC5RollingObjSetBank(StaC5Draw* draw, u8 idx) {
    AnimCtrlSetBank(draw->_74, lbl_3_bss_B154[idx]);
}

// .text:0x000EF21C size:0x1B8 mapped:0x8072E2B0
void StaC5RollingObjDustFx(StaC5Draw* draw) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && IsPointInView(&draw->_A0)) {
        switch (draw->_C6) {
        case 0:
            if (draw->_C7 % lbl_3_data_1B974 == 0) {
                SpawnBallImpactEffect(&draw->_A0, 0, lbl_3_data_1B980, 0.0f);
            }
            break;
        case 1:
            if (draw->_C7 % lbl_3_data_1B978 == 0) {
                SpawnBallImpactEffect(&draw->_A0, 0, lbl_3_data_1B984, 0.0f);
            }
            break;
        case 2:
            if (draw->_C7 % lbl_3_data_1B97C == 0) {
                SpawnBallImpactEffect(&draw->_A0, 1, lbl_3_data_1B988, lbl_3_data_1B994);
                playStadiumSound(8);
            }
            break;
        }
    }
}

// .text:0x000EF218 size:0x4 mapped:0x8072E2AC
void fn_3_EF218(void) {
    return;
}

// .text:0x000EEFD4 size:0x244 mapped:0x8072E068
void StaC5PropBallHit(s32 idx) {
    StaC5Draw* draw = &lbl_3_common_bss_350E4._00[idx];
    Vec dir;
    Vec ref = { 1.0f, 0.0f, 0.0f };
    Vec pos;
    f32 angle;

    if (draw->_C6 < 3) {
        dir.x = g_Ball.physicsSubstruct.velocity.x;
        dir.y = 0.0f;
        dir.z = g_Ball.physicsSubstruct.velocity.z;
        PSVECNormalize(&dir, &dir);
        angle = acosf_kludge(PSVECDotProduct(&ref, &dir));
        if (dir.z < 0.0f) {
            angle = 360.0 * 0.017453292f - angle;
        }
        draw->_B8 = angle;
        draw->_BC = 0.5f;
        draw->_C6 = 4;
        StaC5ClearBoneCtrlFlags(draw);
        if (g_Ball.AtBat_ContactResult != 2 && gameInitOptions.starSkillsSetting) {
            CTRLGetTranslation(&draw->control, &pos.x, &pos.y, &pos.z);
            StadiumFxSetPropPosition(pos.x, pos.y - 5.0f, pos.z);
            draw->_C8 = 1;
        }
        playStadiumSound(9);
        StaC5BallPathChanged();
    }
}

// .text:0x000EEFD0 size:0x4 mapped:0x8072E064
void fn_3_EEFD0(void) {
    return;
}

// .text:0x000EEFA4 size:0x2C mapped:0x8072E038
void fn_3_EEFA4(void) {
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
}

// .text:0x000EEF24 size:0x80 mapped:0x8072DFB8
void StaC5ScreenWarpTask(void) {
    if (!lbl_8036E548._3088) {
        fn_800B0A14_removeQueue();
    } else if (lbl_8036E548._307E) {
        ActorObjectUpdateBones(lbl_3_bss_B55C);
        StaC5ScreenWarpDrift();
        StaC5NoiseTextureUpdate();
        GraphicAddToDrawList(1, &lbl_3_data_1BA5C[lbl_803CBBC0]);
    }
}

// .text:0x000EEE3C size:0xE8 mapped:0x8072DED0
void StaC5ScreenWarpDraw(void) {
    StaC5Actor* actor = lbl_3_bss_B55C->_00;
    StaC5Bone* bone;
    Vec pos;

    lbl_803C5090._1D = 1;
    CopyScreenToTexture();
    SetDisplayStateTexture(GetScreenCopyDesc(), 0, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    bone = actor->_74;
    while (bone != NULL) {
        pos.x = bone->_EC[0][3];
        pos.y = bone->_EC[1][3];
        pos.z = bone->_EC[2][3];
        StaC5ScreenWarpSetupTev(&pos);
        if (bone->_14 != NULL) {
            DOSetWorldMatrix(bone->_14, bone->_EC);
            StaC5ScreenWarpDrawModel(bone->_14, GetCameraSnapshot(GetCurrentCamera())->view);
        }
        bone = bone->_100;
        GXSetTevDirect(GX_TEVSTAGE0);
    }
}

// .text:0x000EECF4 size:0x148 mapped:0x8072DD88
void StaC5BuildNoiseTexture(void) {
    u32 x;
    u32 y;
    s32 offset;

    lbl_3_bss_B11C[0][0] = 0.01f;
    lbl_3_bss_B11C[0][1] = 0.0f;
    lbl_3_bss_B11C[0][2] = 0.0f;
    lbl_3_bss_B11C[1][0] = 0.0f;
    lbl_3_bss_B11C[1][1] = 0.01f;
    lbl_3_bss_B11C[1][2] = 0.0f;
    GXSetIndTexMtx(GX_ITM_0, lbl_3_bss_B11C, 2);
    lbl_3_bss_B118 = StadiumClaimScratchTexture(0x10, 0x10, &lbl_3_bss_B134);
    if (lbl_3_bss_B118 == NULL) {
        OSErrorLine(4136, "error\n");
    }
    for (y = 0; y < 0x10; y++) {
        for (x = 0; x < 0x10; x++) {
            offset = TexelOffset4x4(x, y, 0x10, 2);
            lbl_3_bss_B118[offset] = (u8)(rand() % 200) + 27;
            lbl_3_bss_B118[offset + 1] = (u8)(rand() % 200) + 27;
        }
    }
    memset(lbl_3_bss_AF18, 1, sizeof(lbl_3_bss_AF18));
}

// .text:0x000EEB94 size:0x160 mapped:0x8072DC28
void StaC5NoiseTextureUpdate(void) {
    u32 x;
    u32 y;
    s32 offset;
    s32 s;
    s32 t;
    s32 r;

    for (y = 0; y < 0x10; y++) {
        for (x = 0; x < 0x10; x++) {
            offset = TexelOffset4x4(x, y, 0x10, 2);
            s = lbl_3_bss_B118[offset];
            t = lbl_3_bss_B118[offset + 1];
            r = rand() % 14 + 8;
            s += lbl_3_bss_AF18[offset] * r;
            r = rand() % 14 + 8;
            t += lbl_3_bss_AF18[offset + 1] * r;
            if (s >= 227) {
                s--;
                lbl_3_bss_AF18[offset] = -1;
            } else if (s <= 27) {
                s++;
                lbl_3_bss_AF18[offset] = 1;
            }
            if (t >= 227) {
                t--;
                lbl_3_bss_AF18[offset + 1] = -1;
            } else if (t <= 27) {
                t++;
                lbl_3_bss_AF18[offset + 1] = 1;
            }
            lbl_3_bss_B118[offset] = s;
            lbl_3_bss_B118[offset + 1] = t;
        }
    }
}

// .text:0x000EE96C size:0x228 mapped:0x8072DA00
void StaC5ScreenWarpSetupTev(Vec* pos) {
    Mtx view;
    Vec dir;
    Vec down = { 0.0f, -1.0f, 0.0f };
    camera_803c639c_s* camera;
    f32 dist;
    f32 scale;
    f32 range;
    s32 scaleS;
    s32 scaleT;
    f32 tilt;

    camera = fn_80052768_getCamera(GetCurrentCamera());
    PSVECSubtract(&camera->eye, &camera->target, &dir);
    if (PSVECMag(&dir)) {
        PSVECNormalize(&dir, &dir);
    } else {
        dir.y = 0.0f;
        dir.x = 0.0f;
        dir.z = 1.0f;
    }
    acos(PSVECDotProduct(&dir, &down));
    PSVECSubtract(&camera->eye, pos, &dir);
    range = dist = PSVECMag(&dir);
    if (dist < 20.0f) {
        dist = 20.0f;
    }
    PSMTXCopy(camera->view, view);
    tilt = 1.0 - fabs_inline(0.5f * (down.y * view[1][1]));
    scale = 0.19999999f / dist;
    lbl_3_bss_B11C[0][0] = scale;
    lbl_3_bss_B11C[1][1] = scale * tilt;
    if (range < 35.0f) {
        scaleS = GX_ITS_16;
        scaleT = GX_ITS_16;
    } else if (range < 55.0f) {
        scaleS = GX_ITS_8;
        scaleT = GX_ITS_8;
    } else {
        scaleS = GX_ITS_4;
        scaleT = GX_ITS_4;
    }
    lbl_3_bss_AEF4 = NULL;
    DCFlushRange(lbl_3_bss_B118, 0x200);
    GXSetIndTexMtx(GX_ITM_0, lbl_3_bss_B11C, 2);
    GXLoadTexObj(&lbl_3_bss_B134, GX_TEXMAP7);
    GXSetIndTexOrder(GX_IND_TEX_STAGE_0, GX_TEXCOORD0, GX_TEXMAP7);
    GXSetNumIndStages(1);
    GXSetIndTexCoordScale(GX_IND_TEX_STAGE_0, scaleS, scaleT);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_IND_TEX_STAGE_0, GX_TRUE, GX_FALSE, GX_ITM_0);
}

// .text:0x000EE67C size:0x2F0 mapped:0x8072D710
void StaC5ScreenWarpDrawModel(StaC5Shape* shape, MtxPtr view) {
    Mtx mv;
    GXVtxDescList desc[27];
    StaC5DispEntry* entry;
    s32 i;
    s32 n;
    s32 attr;
    s32 shift;
    u32 type;

    PSMTXConcat(view, shape->_18, mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetArray(GX_VA_POS, shape->_00->data, shape->_00->count * VertexComponentSize(shape->_00->format));
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, shape->_00->format >> 4, shape->_00->format & 0xF);
    GXSetNumTexGens(1);
    entry = shape->_10->entries;
    for (i = 0; i < shape->_10->count; entry++, i++) {
        switch (entry->type) {
        case 1:
            break;
        case 2:
            GXClearVtxDesc();
            n = 0;
            if (entry->flags & 3) {
                desc[0].mAttr = GX_VA_PNMTXIDX;
                desc[0].mType = entry->flags & 3;
                n = 1;
            }
            for (attr = GX_VA_POS, shift = 2; attr <= GX_VA_TEX7; attr++, shift += 2) {
                type = (entry->flags >> shift) & 3;
                if (type != 0) {
                    desc[n].mAttr = attr;
                    desc[n].mType = type;
                    n++;
                }
            }
            type = (entry->flags >> 26) & 3;
            if (type != 0) {
                desc[n].mAttr = attr;
                desc[n].mType = type;
                n++;
            }
            desc[n].mAttr = GX_VA_NULL;
            GXSetVtxDescv(desc);
            break;
        case 3:
            GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
            StaC5ScreenWarpModelTev(shape, view);
            break;
        case 4:
            break;
        }
        if (entry->list != NULL) {
            GXCallDisplayList(entry->list, entry->size);
        }
    }
}

// .text:0x000EE388 size:0x2F4 mapped:0x8072D41C
void StaC5ScreenWarpDrift(void) {
    f32 angle;
    f32 limit;

    if (lbl_3_data_1BA6D) {
        rand();
        angle = 6.2831855f * (rand() / 32767.0f);
        lbl_3_bss_AF0C.x = 0.01f * cosf_kludge(angle);
        lbl_3_bss_AF0C.y = 0.01f * sinf_kludge(angle);
        lbl_3_bss_AF0C.z = 0.0f;
        PSVECSubtract(&lbl_3_bss_AF0C, &lbl_3_data_1BA70, &lbl_3_data_1BA7C);
        if (PSVECMag(&lbl_3_data_1BA7C)) {
            PSVECNormalize(&lbl_3_data_1BA7C, &lbl_3_data_1BA7C);
        }
        PSVECScale(&lbl_3_data_1BA7C, 0.0005f, &lbl_3_data_1BA7C);
        lbl_3_data_1BA6D = 0;
    }
    PSVECAdd(&lbl_3_data_1BA70, &lbl_3_data_1BA7C, &lbl_3_data_1BA70);
    limit = PSVECMag(&lbl_3_bss_AF0C);
    if (PSVECMag(&lbl_3_data_1BA70) > limit) {
        lbl_3_data_1BA7C.x *= -1.0f;
        lbl_3_data_1BA7C.y *= -1.0f;
        PSVECScale(&lbl_3_bss_AF0C, 2.0f, &lbl_3_bss_AF0C);
    } else if (PSVECDotProduct(&lbl_3_data_1BA70, &lbl_3_bss_AF0C) <= 0.0f) {
        lbl_3_data_1BA70.x = lbl_3_data_1BA70.y = 0.0f;
        lbl_3_data_1BA6D = 1;
    }
    if (lbl_3_data_1BA6E) {
        lbl_3_bss_AF08 = 0.0005f * (2.0 * (rand() / 32767.0f - 0.5));
        lbl_3_data_1BA6E = 0;
        lbl_3_bss_AF00 = 0.000025f * (fabs_inline(lbl_3_bss_AF08) / lbl_3_bss_AF08);
        lbl_3_bss_AF04 = 0.0f;
    }
    lbl_3_bss_AF04 += lbl_3_bss_AF00;
    if (fabs_inline(lbl_3_bss_AF04) >= fabs_inline(lbl_3_bss_AF08)) {
        lbl_3_bss_AF00 *= -1.0f;
    } else if ((s32)(fabs_inline(lbl_3_bss_AF04) / lbl_3_bss_AF04) != (s32)(fabs_inline(lbl_3_bss_AF08) / lbl_3_bss_AF08)) {
        lbl_3_data_1BA6E = 1;
    }
}

// .text:0x000EE100 size:0x288 mapped:0x8072D194
void StaC5ScreenWarpModelTev(StaC5Shape* shape, MtxPtr view) {
    Mtx world;
    Mtx tex;
    Mtx m;
    Mtx44 proj;
    GXColor white;
    f32 wobble;
    f32 scale;

    white.r = 0xFF;
    white.g = 0xFF;
    white.b = 0xFF;
    white.a = 0xFF;
    GXSetChanMatColor(GX_COLOR0A0, white);
    GXSetNumChans(1);
    wobble = lbl_3_bss_AF04;
    PSMTXCopy(shape->_18, tex);
    PSMTXCopy(view, world);
    world[0][3] += lbl_3_data_1BA70.x;
    world[1][3] += lbl_3_data_1BA70.y;
    scale = 1.0f + wobble;
    world[0][0] *= scale;
    world[0][1] *= scale;
    world[0][2] *= scale;
    world[1][0] *= scale;
    world[1][1] *= scale;
    world[1][2] *= scale;
    PSMTXConcat(world, tex, tex);
    PSMTXIdentity(m);
    PSMTX44Copy(GetCameraSnapshot(GetCurrentCamera())->proj, proj);
    m[0][0] = proj[0][0];
    m[0][2] = proj[0][2];
    m[1][1] = proj[1][1];
    m[1][2] = proj[1][2];
    m[2][2] = proj[3][2];
    PSMTXConcat(m, tex, tex);
    PSMTXIdentity(m);
    m[0][0] = 0.5f;
    m[0][2] = 0.5f;
    m[1][1] = -0.5f;
    m[1][2] = 0.5f;
    m[2][2] = 1.0f;
    m[2][3] = 0.0f;
    m[1][3] = 0.0f;
    m[0][3] = 0.0f;
    PSMTXConcat(m, tex, tex);
    GXLoadTexMtxImm(tex, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3X4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

// .text:0x000EE0BC size:0x44 mapped:0x8072D150
s32 VertexComponentSize(u8 format) {
    switch ((u8)(format >> 4)) {
    case 0:
    case 1:
        return 1;
    case 2:
    case 3:
        return 2;
    case 4:
        return 4;
    default:
        return 0;
    }
}

// .text:0x000EDFAC size:0x110 mapped:0x8072D040
void StadiumSoundUpdate(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_READY) {
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_PAUSED) {
        if (!lbl_3_bss_B15C) {
            SoundRemoveEmitter(lbl_3_bss_AEFC);
            SoundRemoveEmitter(lbl_3_bss_AEF8);
            lbl_3_bss_B15C = 1;
        }
        return;
    }
    if (lbl_3_bss_B15C) {
        lbl_3_bss_AEFC = SoundAddEmitter(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 6, NULL, NULL, 4);
        lbl_3_bss_AEF8 = SoundAddEmitter(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 7, NULL, NULL, 5);
        lbl_3_bss_B15C = 0;
    } else {
        SoundUpdateEmitter(lbl_3_bss_AEFC, NULL, NULL);
        SoundUpdateEmitter(lbl_3_bss_AEF8, NULL, NULL);
    }
}
