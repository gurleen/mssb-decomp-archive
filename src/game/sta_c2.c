#include "game/sta_c2.h"
#include "game/stadium_tables.h"
#include "game/stadium_visibility.h"
#include "C3/sort.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
// Must precede header_rep_data.h: its extern inline dolsqrtf2 puts weak constants first
// in .rodata, so MWCC does not pool .rodata and addresses constants one by one
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/mtx.h"
#include "musyx/musyx.h"
#include "C3/control.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/rand.h"
#include "Dolphin/mtxext.h"
#include "game/rep_1838.h"
#include "game/rep_AC8.h"
#include "game/rep_1D58.h"
#include "game/rep_23E8.h"
#include "game/rep_540.h"
#include "game/m_sound.h"
#include "string.h"
#include "static/static_8004C094.h"

typedef struct StaC2Place {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
} StaC2Place; // size: 0x10

typedef struct StaC2Place1C {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
} StaC2Place1C; // size: 0x1C

typedef struct StaC2Place20 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ Vec scale;
    /* 0x1C */ f32 rotY;
} StaC2Place20; // size: 0x20

typedef struct StaC2Place34 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ u8 _30;
} StaC2Place34; // size: 0x34

typedef struct StaC2Swing {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 _0D;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ f32 _10;
    /* 0x14 */ Vec scale;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ f32 _30;
} StaC2Swing; // size: 0x34

typedef struct {
    /* 0x00 */ u8 _00[0x74];
    /* 0x74 */ u32 _74;
} StaC2TexRegs;

typedef struct {
    /* 0x00 */ u8 _00[0x4];
    /* 0x04 */ StaC2TexRegs* _04;
} StaC2TexInfo;

typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ StaC2TexInfo* _10;
} StaC2TexMap;

typedef struct StaC2Bone {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ StaC2TexMap* _14;
    /* 0x18 */ u8 _18[0x1C - 0x18];
    /* 0x1C */ Control control;
    /* 0x60 */ u8 _60[0xEC - 0x60];
    /* 0xEC */ MtxPtr _EC;
} StaC2Bone;

typedef struct StaC2Actor {
    /* 0x00 */ u8 _00[0x06];
    /* 0x06 */ u16 _06;
    /* 0x08 */ u8 _08[0x18 - 0x08];
    /* 0x18 */ StaC2Bone** _18;
} StaC2Actor;

typedef struct {
    /* 0x000 */ u8 _000[0xC];
    /* 0x00C */ Vec _0C;
    /* 0x018 */ u8 _018[0x1CC - 0x18];
    /* 0x1CC */ Vec _1CC;
} StaC2Target;

typedef struct StaC2Model {
    /* 0x00 */ StaC2Actor* _00;
    /* 0x04 */ u8 _04[0x54 - 0x04];
    /* 0x54 */ f32 _54;
    /* 0x58 */ u8 _58;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 _5A;
    /* 0x5B */ u8 _5B;
    /* 0x5C */ f32 _5C;
    /* 0x60 */ u8 _60[0x90 - 0x60];
} StaC2Model; // size: 0x90

typedef struct StaC2ModelTable {
    /* 0x00 */ u16 count;
    /* 0x04 */ Mtx _04;
    /* 0x34 */ StaC2Model models[1];
} StaC2ModelTable;

typedef struct {
    /* 0x00 */ void* file;
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ f32 frame;
    /* 0x10 */ f32 speed;
    /* 0x14 */ u8 _14[0x1A - 0x14];
    /* 0x1A */ s16 _1A;
    /* 0x1C */ u8 _1C[0x24 - 0x1C];
    /* 0x24 */ u16 length;
    /* 0x26 */ u8 _26[0x2C - 0x26];
    /* 0x2C */ void* _2C;
    /* 0x30 */ u8 _30[0x58 - 0x30];
    /* 0x58 */ s8 _58;
    /* 0x59 */ u8 _59[0x5C - 0x59];
} StaC2Anim; // size: 0x5C

typedef struct {
    /* 0x00 */ u8 _00[0x8];
    /* 0x08 */ u32 _08;
} StaC2Link;

typedef struct StaC2Draw {
    /* 0x00 */ Control control;
    /* 0x44 */ u8 _44[0x74 - 0x44];
    /* 0x74 */ StaC2Model* _74;
    /* 0x78 */ struct StadiumObjectCollision* _78;
    /* 0x7C */ void* _7C;
    /* 0x80 */ void* _80;
    /* 0x84 */ void* _84;
    /* 0x88 */ u8 _88[0x8C - 0x88];
    /* 0x8C */ StaC2Anim* _8C;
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
    /* 0x9D */ u8 type;
    /* 0x9E */ u8 _9E[0xA0 - 0x9E];
    union {
        struct {
            /* 0xA0 */ Vec _A0;
            /* 0xAC */ Quaternion _AC;
            /* 0xBC */ f32 _BC;
            /* 0xC0 */ f32 _C0;
            /* 0xC4 */ f32 _C4;
            /* 0xC8 */ f32 _C8;
            /* 0xCC */ f32 _CCf;
            /* 0xD0 */ s8 _D0;
            /* 0xD1 */ u8 _D1;
            /* 0xD2 */ u8 _D2;
        };
        struct {
            /* 0xA0 */ u8 _A0_B0[0xB0 - 0xA0];
            /* 0xB0 */ f32 _B0;
            /* 0xB4 */ u8 _B4_CA[0xCA - 0xB4];
            /* 0xCA */ u8 _CA;
            /* 0xCB */ u8 _CB;
            /* 0xCC */ u8 _CC;
            /* 0xCD */ u8 _CD;
        };
        struct {
            /* 0xA0 */ u8 _A0_C4[0xC4 - 0xA0];
            /* 0xC4 */ StaC2Target* target;
        };
        struct {
            /* 0xA0 */ f32 frame;
            /* 0xA4 */ f32 speed;
            /* 0xA8 */ u8* trigger;
            /* 0xAC */ u8 wait;
            /* 0xAD */ u8 _AD;
        };
        struct {
            /* 0xA0 */ s32 phase;
        };
        struct {
            /* 0xA0 */ u8 _A0_AC_5[0xAC - 0xA0];
            /* 0xAC */ u8 id;
        };
        struct {
            /* 0xA0 */ u8 _A0_C0[0xC0 - 0xA0];
            /* 0xC0 */ u8 id2;
        };
        struct {
            /* 0xA0 */ StaC2Link* link;
        };
        struct {
            /* 0xA0 */ struct StaC2Emitter* smoke;
            /* 0xA4 */ u8 hit;
        };
        struct {
            /* 0xA0 */ struct StaC2Draw* host;
            /* 0xA4 */ struct StaC2Draw* follow;
            /* 0xA8 */ struct StaC2Emitter* emitter;
        };
        struct {
            /* 0xA0 */ u8 _A0_AC_3[0xAC - 0xA0];
            /* 0xAC */ Vec vel;
            /* 0xB8 */ Vec* goal;
            /* 0xBC */ u8 _BC_C8[0xC8 - 0xBC];
            /* 0xC8 */ s16 hops;
        };
        struct {
            /* 0xA0 */ u8 _A0_AC_2[0xAC - 0xA0];
            /* 0xAC */ struct StaC2Spring* from;
            /* 0xB0 */ struct StaC2Spring* to;
            /* 0xB4 */ u8 counter;
        };
        struct {
            /* 0xA0 */ u8 _A0_C4_2[0xC4 - 0xA0];
            /* 0xC4 */ struct StaC2Spring* springs;
        };
        struct {
            /* 0xA0 */ u8 _A0_AC[0xAC - 0xA0];
            /* 0xAC */ f32 halfWidth;
        };
        struct {
            /* 0xA0 */ struct StaC2Draw* parent;
            /* 0xA4 */ Vec pos;
            /* 0xB0 */ Vec offset;
            /* 0xBC */ f32 radius;
        };
        /* 0xA0 */ u8 _A0_E8[0xE8 - 0xA0];
    };
} StaC2Draw; // size: 0xE8

typedef struct StaC2Particle {
    /* 0x00 */ struct StaC2Particle* next;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
    union {
        /* 0x1C */ Vec _1C;
        struct {
            /* 0x1C */ f32 grow;
            /* 0x20 */ f32 growScale;
            /* 0x24 */ f32 alpha;
        };
    };
    /* 0x28 */ u8 _28[0x38 - 0x28];
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ u8 color[4];
    /* 0x44 */ u8 _44[0x48 - 0x44];
    /* 0x48 */ s16 delay;
    /* 0x4A */ s16 life;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 _4D;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 duration;
} StaC2Particle;

typedef struct {
    /* 0x00 */ u8 _00[0xBC];
    /* 0xBC */ f32 _BC;
} StaC2EmitterSrc;

typedef struct {
    /* 0x00 */ u8 _00[0xA0];
    /* 0xA0 */ StaC2Draw* _A0;
    /* 0xA4 */ StaC2EmitterSrc* _A4;
    /* 0xA8 */ struct StaC2Emitter* _A8;
} StaC2EmitterOwner;

typedef struct StaC2Emitter {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ StaC2Particle* particles;
    /* 0x10 */ void* _10;
    /* 0x14 */ u8 _14[0x18 - 0x14];
    /* 0x18 */ s32 _18;
    /* 0x1C */ u8 _1C[0x20 - 0x1C];
    /* 0x20 */ StaC2EmitterOwner* _20;
} StaC2Emitter;

typedef struct StadiumSort1D58 {
    /* 0x00 */ f32 depth;
    /* 0x04 */ s32 index;
} StadiumSort1D58; // size: 0x8

typedef struct {
    /* 0x00 */ u8 _00[0x48];
    /* 0x48 */ Vec _48;
    /* 0x54 */ u32 _54;
    /* 0x58 */ u8 _58[0x5C - 0x58];
    /* 0x5C */ s32 _5C;
    /* 0x60 */ u8 _60[0x69 - 0x60];
    /* 0x69 */ u8 _69;
} StaC2Sprite;

typedef struct {
    /* 0x00 */ StaC2Sprite* _00;
    /* 0x04 */ u8 _04[0x8 - 0x4];
} StaC2SpriteRef; // size: 0x8

typedef struct {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 _14;
} StaC2Task;

typedef struct StaC2Spring {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ Vec _0C[2];
    /* 0x24 */ Vec _24;
    /* 0x30 */ Vec _30;
    /* 0x3C */ u32 _3C;
} StaC2Spring; // size: 0x40

typedef struct {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ Vec _34;
} StaC2Player;

typedef struct StaC2SpringParams {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 dt;
    /* 0x1C */ f32 dt2;
    /* 0x20 */ s32 steps;
    /* 0x24 */ f32 _24;
} StaC2SpringParams; // size: 0x28

typedef struct StaC2Spawner {
    /* 0x00 */ u8 _00[0x0C];
    /* 0x0C */ StaC2Particle* particles;
    /* 0x10 */ void* _10;
    /* 0x14 */ u8 _14[0x18 - 0x14];
    /* 0x18 */ Vec pos;
    /* 0x24 */ u8 idx;
    /* 0x25 */ u8 _25;
} StaC2Spawner;

// Shared by several functions, so these are file-scope constants
static const u8 lbl_3_rodata_2498[4] = { 0x80, 0x20, 0x00, 0x00 };
static const u8 lbl_3_rodata_249C[4] = { 0x46, 0x46, 0x46, 0x00 };
static const Vec lbl_3_rodata_24A0[4] = {
    { -49.05f, -42.19f, 131.5f },
    { 49.05f, -42.19f, 131.5f },
    { 73.5f, -42.19f, 108.5f },
    { -73.5f, -42.19f, 108.5f },
};
static const Vec lbl_3_rodata_24D0 = { 60.0f, 0.0f, 40.0f };
static const Vec lbl_3_rodata_24DC = { -60.0f, 0.0f, 40.0f };
static const Vec lbl_3_rodata_24E8 = { -4.5f, 0.0f, 0.0f };
static const Vec lbl_3_rodata_24F4 = { 1.0f, 0.0f, 0.0f };
static const Vec lbl_3_rodata_2500 = { 1.0f, 0.0f, 0.0f };

// fn_3_D67CC reads these from one pool base, so they are static
static SND_VOICEID lbl_3_data_182C0 = -1;
static s32 lbl_3_data_182C4 = -1;
static StaC2Place34 lbl_3_data_182C8[3] = {
    { { 55.0f, 0.0f, 40.0f }, 0, 1, 1, 0, 0.0f, 180.0f, 0.0f, 0.0f, 180.0f, 0.0f, 160.0f, 120.0f, 1 },
    { { -55.0f, 0.0f, 40.0f }, 0, 1, 2, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 290.0f, 100.0f, 0 },
    { { 0.0f, 0.0f, 0.0f }, 13, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
};
static StaC2Swing lbl_3_data_18364[6] = {
    { { 28.5f, 7.0f, 37.5f }, 3, 1, 1, 0, 30.0f, { 1.0f, 1.0f, 1.0f }, -60.0f, 45.0f, 60.0f, 10.0f, 4.0f },
    { { -28.5f, 7.0f, 37.5f }, 3, 1, 3, 0, 330.0f, { 1.0f, 1.0f, 1.0f }, -60.0f, -10.0f, 60.0f, -45.0f, 4.0f },
    { { 0.0f, 0.0f, 0.0f }, 13, 0, 0, 0, 0.0f, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};
StaC2Place1C lbl_3_data_1849C[11] = {
    { { 0.0f, -5.0f, 40.0f }, 6, 1, 1, 0, 10.0f, 0.0f, 360.0f },
    { { 20.0f, -5.0f, 40.0f }, 6, 1, 2, 0, 10.0f, 0.0f, 360.0f },
    { { -20.0f, -5.0f, 40.0f }, 6, 1, 3, 0, 10.0f, 0.0f, 360.0f },
    { { 0.0f, 0.0f, 0.0f }, 13, 0, 0, 0, 0.0f, 0.0f, 0.0f },
};
static StaC2Place20 lbl_3_data_185D0[11] = {
    { { 37.4f, 0.0f, 8.0f }, 7, 1, 1, 0, { 1.0f, 1.0f, 1.0f }, -35.0f },
    { { 22.5f, 0.0f, -7.3f }, 7, 1, 1, 0, { 1.0f, 1.0f, 1.0f }, -25.0f },
    { { -22.5f, 0.0f, -7.3f }, 7, 1, 1, 0, { 1.0f, 1.0f, 1.0f }, 20.0f },
    { { -37.4f, 0.0f, 8.0f }, 7, 1, 1, 0, { 1.0f, 1.0f, 1.0f }, 0.0f },
    { { -43.34f, -3.6f, 87.797f }, 7, 1, 1, 0, { 1.0f, 0.85f, 1.0f }, -25.0f },
    { { -32.055f, -3.6f, 101.771f }, 7, 1, 1, 0, { 1.0f, 0.8f, 1.0f }, -15.0f },
    { { 31.884f, -3.6f, 101.246f }, 7, 1, 1, 0, { 1.0f, 0.8f, 1.0f }, 20.0f },
    { { 43.626f, -3.6f, 87.915f }, 7, 1, 1, 0, { 1.0f, 0.88f, 1.0f }, 25.0f },
    { { 0.0f, 0.0f, 0.0f }, 13, 0, 0, 0, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
static StaC2Place lbl_3_data_18730[11] = {
    { { 0.0f, 0.15f, 60.0f }, 8, 1, 1, 0 },
    { { 20.0f, 0.15f, 60.0f }, 8, 1, 2, 0 },
    { { -20.0f, 0.15f, 60.0f }, 8, 1, 3, 0 },
    { { 0.0f, 0.0f, 0.0f }, 13, 0, 0, 0 },
};
static StaC2Place lbl_3_data_187E0[11] = {
    { { 0.0f, 0.0f, 0.0f }, 11, 1, 1, 0 },
    { { 0.0f, 0.0f, 0.0f }, 13, 0, 0, 0 },
};
StaC2Place34 lbl_3_data_18890 = { { 0.0f, 0.0f, 10.0f }, 0, 1, 1, 0, 0.0f, -90.0f, 0.0f, 30.0f, -120.0f, 0.0f, 0.0f, 360.0f, 0 };
static u8 lbl_3_data_188C4[0x1A] = {
    1, 2, 2, 4, 2, 2, 2, 2, 4, 2, 2, 2, 2, 6, 6, 8, 8, 9, 8, 9, 8, 8, 8, 9, 0, 0,
};
f32 lbl_3_data_188E0 = 0.1f;

typedef struct {
    /* 0x000 */ Vec pos;
    /* 0x00C */ u8 _00C[0x210 - 0xC];
    /* 0x210 */ u8 _210;
    /* 0x211 */ u8 _211[0x268 - 0x211];
} StaC2Fielder; // size: 0x268

extern StaC2Fielder g_Fielders[9];

extern struct {
    /* 0x00 */ StaC2Draw* _00;
    /* 0x04 */ StaC2Draw* _04;
    /* 0x08 */ u8 _08[0x14 - 0x08];
    /* 0x14 */ StadiumSort1D58* _14;
    /* 0x18 */ void (*_18)(void);
    /* 0x1C */ u8 _1C[0x20 - 0x1C];
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ s32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32* _34;
    /* 0x38 */ u8 _38[0x3C - 0x38];
    /* 0x3C */ u32* _3C;
    /* 0x40 */ u16* _40;
    /* 0x44 */ s32* _44;
    /* 0x48 */ Vec* _48;
    /* 0x4C */ u8 _4C[0x64 - 0x4C];
    /* 0x64 */ s16 _64;
    /* 0x66 */ u8 _66[0x6B - 0x66];
    /* 0x6B */ u8 _6B;
    /* 0x6C */ u8 _6C;
    /* 0x6D */ u8 _6D;
} lbl_3_common_bss_350E4;

extern void fn_800528C0(f32 x, f32 y, f32 z, s16* screenX, s16* screenY);
extern struct {
    /* 0x0000 */ u8 _0000[0x6C];
    /* 0x006C */ StaC2ModelTable* _6C;
    /* 0x0070 */ u8 _0070[0x2C50 - 0x70];
    /* 0x2C50 */ StaC2Player* _2C50[13];
} lbl_8036E548;

extern u32 fn_8005268C(void);
extern camera_803c639c_s* fn_80052734(s32 idx);
extern void fn_80033CC8(StaC2Particle* p, void* texture);
extern void fn_8003403C(f32 width, f32 height);
extern void fn_80025EEC(StaC2Anim* anim, s32, s32);
extern u16 lbl_3_data_81DC[16];
extern void fn_80033620(StaC2Emitter* emitter);
extern void* lbl_803CC1B8;
extern void fn_80034CEC(StaC2Task* task);
extern void fn_800B0A14_removeQueue(void);
extern StaC2Task* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
extern void fn_80034E20(StaC2Task* task, SpaniDesc* desc);
extern StaC2ModelTable* ActorObjectInitTable(u16 count);
extern void fn_800BDC88(StaC2ModelTable* table, u16 first, u16 last, void* model, void* anim, s32 arg5);
extern void fn_800BD548(StaC2Model* model, s32 count, ...);
extern void fn_80025DDC(void* anim);
extern void fn_80025C58(void* anim, StaC2Model* model);
extern void fn_80025FFC(void* anim, StaC2Anim* state);
extern void fn_80035750(void* arg0, void* arg1, s32 arg2);
extern StaC2Emitter* fn_80033A24(BOOL (*update)(StaC2Emitter*), u8, s32, s32, s32, u8);
extern void fn_80033964(StaC2Emitter* emitter);
extern u8 lbl_3_data_8404[6][15][2];
extern u8 lbl_3_data_84B8[30][2];
extern StaC2SpriteRef lbl_80371C30[];

extern void AnimateActorBones(StaC2Actor* actor);
extern void fn_800B4CA0(StaC2Actor* actor, f32 frame);

// MWCC lays out .bss statics in reverse order of declaration
static void* lbl_3_bss_ADD0[12];
static StaC2Spring lbl_3_bss_ABD0[8];
static StaC2Spring lbl_3_bss_A9D0[8];
static StaC2Spring lbl_3_bss_A8D0[4];
static StaC2SpringParams lbl_3_bss_A8A8;
static StaC2Task* lbl_3_bss_A8A4;
static u8 lbl_3_bss_A898[0xC];
static Vec lbl_3_bss_A820[10];
static u8 lbl_3_bss_A81C;
static StaC2Anim lbl_3_bss_A764[2];
static StaC2Anim lbl_3_bss_A3CC[10];
static StaC2Anim lbl_3_bss_A034[10];
static f32 lbl_3_bss_A030;
static u8 lbl_3_bss_A02D;
static u8 lbl_3_bss_A02C;
static u8 lbl_3_bss_A02B;
static u8 lbl_3_bss_A02A;
static u8 lbl_3_bss_A029;
static u8 lbl_3_bss_A028;
static u8 lbl_3_bss_A027;
static u8 lbl_3_bss_A026;
static u8 lbl_3_bss_A025;
static u8 lbl_3_bss_A024;
static u8 lbl_3_bss_A023;
static u8 lbl_3_bss_A022;
static u8 lbl_3_bss_A021;
static u8 lbl_3_bss_A020;
static u8* lbl_3_bss_A01C;
static u8 lbl_3_bss_A018;

static inline void stopVoice(SND_VOICEID* voice) {
    sndFXKeyOff(*voice);
    sndFXCtrl(*voice, 7, 0);
}

static inline SND_VOICEID playStadiumSound(s32 sound) {
    SND_VOICEID voice;
    u8 vol;
    s32 stadium = g_d_GameSettings.StadiumID;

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
    return voice;
}

static inline BOOL isSpriteDone(StaC2Task* task, s32 i) {
    return lbl_80371C30[task->_14 + i]._00->_69 == 2 ? TRUE : FALSE;
}

// .text:0x000D67CC size:0x2244 mapped:0x80715860
void fn_3_D67CC(void** files) {
    struct {
        StaC2Place34* place34;
        StaC2Place20* place20;
        StaC2Place* place;
        StaC2Place* light;
    } info;
    s32* cursor;
    u32 slot;
    u32 modelNumber;
    u32 swingSlot;
    Mtx m;
    Vec offset;
    u32 i;
    StaC2Draw* draw;
    StaC2Draw* entry;
    StaC2Draw* host;
    StaC2Swing* swing;
    StaC2Spring* springs;
    StaC2Anim* anim;
    s32* indices;
    u32 count;
    u32 j;
    u32 n0;
    u32 n1;
    u32 n2;
    u32 n3;
    u32 n4;
    u32 total;
    u32 n0x3;
    u32 k;
    u32 crowdModel;
    u32 springModel;
    u32 swingModel;
    u32 seatModel;
    u32 chainModel;
    u32 placeModel;
    u32 bushModel;
    u32 lightModel;
    StaC2Draw* sp;
    f32 rot;
    u8 end;

    lbl_3_common_bss_350E4._18 = fn_3_B939C;
    end = FALSE;
    count = 0;
    indices = lbl_3_common_bss_350E4._34 = _OSAllocFromHeap(4, 26 * sizeof(s32));
    fn_3_B9D68(lbl_3_data_188C4, 26, files, indices);
    lbl_3_bss_ADD0[0] = files[0];
    lbl_3_data_182C0 = -1;
    lbl_3_data_182C4 = -1;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        fn_3_CCC24(files, indices);
        return;
    }

    n3 = 0;
    n4 = 0;
    n2 = 0;
    n1 = 0;
    n0 = 0;
    j = 0;
    info.place34 = lbl_3_data_182C8;
    for (; n0 < 2; n0++) {
        if (info.place34[n0].type == 13) {
            break;
        }
    }
    swing = lbl_3_data_18364;
    n0x3 = n0 * 3;
    total = n0 + n0x3;
    total += 1;
    for (; n1 < 5; n1++) {
        if (swing[n1].type == 13) {
            break;
        }
    }
    total += n1;
    total += 3;
    info.place20 = lbl_3_data_185D0;
    for (; n2 < 10; n2++) {
        if (info.place20[n2].type == 13) {
            break;
        }
    }
    total += n2;
    info.place = lbl_3_data_18730;
    for (; n3 < 10; n3++) {
        if (info.place[n3].type == 13) {
            break;
        }
    }
    total += n3;
    info.light = lbl_3_data_187E0;
    for (; n4 < 10; n4++) {
        if (info.light[n4].type == 13) {
            break;
        }
    }
    total += n4;
    lbl_3_common_bss_350E4._6D = total;
    lbl_8036E548._6C = ActorObjectInitTable(total);

    for (i = 0; i < n0; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[i + 1]], NULL, 0);
    }
    crowdModel = j;
    for (i = 0; i < n0x3; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[3]], NULL, 0);
        fn_3_B97DC(&lbl_8036E548._6C->models[j], files[indices[3] + 2]);
    }
    springModel = j;
    fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[4]], NULL, 0);
    j++;
    swingModel = j;
    for (i = 0; i < n1; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[5]], NULL, 0);
    }
    seatModel = j;
    fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[6]], NULL, 0);
    chainModel = j + 1;
    fn_800BDC88(lbl_8036E548._6C, j + 1, j + 1, files[indices[7]], NULL, 0);
    j += 2;
    placeModel = j;
    for (i = 0; i < n2; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[8]], NULL, 0);
        fn_3_B97DC(&lbl_8036E548._6C->models[j], files[indices[8] + 2]);
    }
    bushModel = j;
    for (i = 0; i < n3; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[i + 9]], NULL, 0);
    }
    lightModel = j;
    for (i = 0; i < n4; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[12]], NULL, 0);
    }
    for (i = 0; i < total; i++) {
        fn_800BD548(&lbl_8036E548._6C->models[i], 4, lbl_3_common_bss_350E4._20, lbl_3_common_bss_350E4._24,
                    lbl_3_common_bss_350E4._28, lbl_3_common_bss_350E4._2C);
    }

    if (files[indices[15]] != NULL && files[indices[16]] != NULL && files[indices[17]] != NULL) {
        fn_80025DDC(files[indices[15]]);
        fn_80025DDC(files[indices[16]]);
        for (cursor = indices, k = 0; k < n0; cursor++, k++) {
            // The paired unsigned updates keep MWCC multiplying the model index in the loop.
            fn_80025C58(files[cursor[15]], &lbl_8036E548._6C->models[--k + 1]);
            k++;
        }
        for (i = 0; i < n0; i++) {
            anim = &lbl_3_bss_A764[i];
            if (i == 0) {
                anim->file = files[indices[17]];
                fn_80025FFC(files[indices[15]], anim);
            } else {
                memcpy(anim, &lbl_3_bss_A764[i - 1], sizeof(StaC2Anim));
                anim->_2C = files[indices[i + 15]];
            }
            fn_80025EEC(anim, 0, 1);
        }
    }
    if (files[indices[18]] != NULL && files[indices[19]] != NULL) {
        fn_80025DDC(files[indices[18]]);
        for (i = 0; i < n4; i++) {
            fn_80025C58(files[indices[i + 18]], &lbl_8036E548._6C->models[lightModel + i]);
        }
        for (i = 0; i < n4; i++) {
            anim = &lbl_3_bss_A3CC[i];
            if (i == 0) {
                anim->file = files[indices[19]];
                fn_80025FFC(files[indices[18]], anim);
            } else {
                memcpy(anim, &lbl_3_bss_A3CC[i - 1], sizeof(StaC2Anim));
                anim->_2C = files[indices[i + 18]];
            }
            fn_80025EEC(anim, 0, 0);
        }
    }
    if (files[indices[20]] != NULL && files[indices[21]] != NULL && files[indices[22]] != NULL &&
        files[indices[23]] != NULL) {
        fn_80025DDC(files[indices[20]]);
        fn_80025DDC(files[indices[21]]);
        fn_80025DDC(files[indices[22]]);
        for (i = 0; i < n3; i++) {
            fn_80025C58(files[indices[i + 20]], &lbl_8036E548._6C->models[bushModel + i]);
        }
        for (i = 0; i < n3; i++) {
            anim = &lbl_3_bss_A034[i];
            if (i == 0) {
                anim->file = files[indices[23]];
                fn_80025FFC(files[indices[20]], anim);
            } else {
                memcpy(anim, &lbl_3_bss_A034[i - 1], sizeof(StaC2Anim));
                anim->_2C = files[indices[i + 20]];
            }
            fn_80025EEC(anim, 0, 0);
        }
    }
    fn_80035750(files[indices[25]], files[indices[24]], 5);
    lbl_3_bss_A8A4 = fn_800B0A5C_insertQueue(fn_3_CE954, 2);
    fn_80034E20(lbl_3_bss_A8A4, lbl_3_data_10D3C);
    fn_3_D511C();

    lbl_3_common_bss_350E4._30 = 67;
    lbl_3_common_bss_350E4._00 = _OSAllocFromHeap(32, 67 * sizeof(StaC2Draw));
    memset(lbl_3_common_bss_350E4._00, 0, 67 * sizeof(StaC2Draw));
    lbl_3_common_bss_350E4._04 = _OSAllocFromHeap(32, 67 * sizeof(StaC2Draw));
    memset(lbl_3_common_bss_350E4._04, 0, 67 * sizeof(StaC2Draw));

    draw = lbl_3_common_bss_350E4._00;
    entry = draw;
    lbl_3_bss_A02C = 0;
    j = 0;
    for (i = 0; i < 2; count++, j++, info.place34++, i++) {
        sp = (StaC2Draw*)&entry->control;
        if (info.place34->type == 13) {
            end = TRUE;
        }
        if (end) {
            for (slot = i; slot < 2; slot++) {
                lbl_3_data_182C8[slot].type = 13;
            }
            break;
        }
        modelNumber = i + 1;
        entry->type = info.place34->type;
        if (info.place34->_30 == 0) {
            entry->goal = (Vec*)&lbl_3_rodata_24DC;
        } else {
            entry->goal = (Vec*)&lbl_3_rodata_24D0;
        }
        draw->_74 = &lbl_8036E548._6C->models[modelNumber - 1];
        draw->_78 = files[indices[13]];
        draw->_7C = fn_3_D3F54;
        draw->_80 = fn_3_D196C;
        draw->_90_6 = 1;
        draw->_90_5 = 1;
        entry->_9C = i;
        draw->_92 = 0xFF;
        draw->_84 = fn_3_D1AC4;
        draw->_8C = &lbl_3_bss_A764[i];
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        if (info.place34->_30 == 0) {
            entry->springs = lbl_3_bss_ABD0;
        } else {
            entry->springs = lbl_3_bss_A9D0;
        }
        fn_3_D4E00(sp);
        entry = ++draw;
        lbl_3_bss_A02D++;
    }

    end = FALSE;
    for (i = 0; i < 6; i++) {
        if (lbl_3_data_182C8[i / 3].type == 13) {
            end = TRUE;
        }
        if (end) {
            break;
        }
        host = &lbl_3_common_bss_350E4._00[i / 3];
        rot = -lbl_3_data_182C8[i / 3]._20;
        entry->type = 1;
        draw->_74 = &lbl_8036E548._6C->models[crowdModel + i];
        draw->_78 = NULL;
        draw->_7C = fn_3_D1848;
        draw->_80 = NULL;
        draw->_90_7 = 0;
        draw->_90_6 = 0;
        entry->speed = draw->_74->_54;
        draw->_90_5 = 0;
        draw->control.type = 0;
        PSMTXRotRad(m, 'Y', 0.017453292f * rot);
        offset.x = 4.5f;
        offset.y = 9.0f;
        offset.z = 0.0f;
        PSMTXMultVec(m, &offset, &offset);
        CTRLSetTranslation(&draw->control, offset.x + lbl_3_data_182C8[i / 3].pos.x,
                           lbl_3_data_182C8[i / 3].pos.y - offset.y, offset.z + lbl_3_data_182C8[i / 3].pos.z);
        CTRLSetScale(&draw->control, 0.75f, 0.75f, 0.75f);
        draw->_92 = 0xFF;
        draw->_84 = fn_3_D173C;
        draw->_8C = NULL;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        count++;
        j++;
        entry->trigger = &host->_CA;
        entry->_9C = i;
        entry->wait = i % 3 * 30;
        entry->_AD = 0;
        entry = ++draw;
    }

    for (i = 0; i < 14; i++) {
        sp = (StaC2Draw*)&entry->control;
        springs = lbl_3_bss_A9D0;
        if (i / 7 == 0) {
            springs = lbl_3_bss_ABD0;
        }
        sp->from = &springs[i % 7];
        sp->to = &springs[i % 7 + 1];
        sp->type = 2;
        draw->_74 = &lbl_8036E548._6C->models[springModel];
        if (springModel != j) {
            j++;
        }
        draw->_78 = NULL;
        draw->_7C = fn_3_D1280;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = 0;
        draw->_90_5 = 1;
        fn_3_D141C(sp);
        PSVECAdd(sp->to->_0C, sp->from->_0C, &sp->_A0);
        PSVECScale(&sp->_A0, 0.5f, &sp->_A0);
        CTRLSetTranslation(&draw->control, sp->_A0.x, -sp->_A0.y, sp->_A0.z);
        CTRLSetScale(&draw->control, 0.75f, 0.75f, 0.75f);
        draw->_92 = 0xFF;
        draw->_84 = fn_3_D127C;
        draw->_8C = NULL;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        count++;
        entry = ++draw;
        sp->_9C = i;
    }

    end = FALSE;
    lbl_3_bss_A02A = count;
    for (i = 0; i < 5; i++, swing++) {
        if (swing->type == 13) {
            end = TRUE;
        }
        if (end) {
            // The game repeatedly clears the same swing, indexed by i.
            for (swingSlot = i; swingSlot < 6; swingSlot++) {
                lbl_3_data_18364[i].type = 13;
            }
            break;
        }
        entry->type = swing->type;
        entry->_9C = i;
        sp = (StaC2Draw*)&entry->control;
        entry->_D2 = count;
        draw->_74 = &lbl_8036E548._6C->models[swingModel + i];
        draw->_78 = NULL;
        draw->_7C = fn_3_D0918;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        CTRLGetQuat(&sp->_74->_00->_18[3]->control, &sp->_AC.x, &sp->_AC.y, &sp->_AC.z, &sp->_AC.w);
        fn_3_D1110(sp);
        draw->_90_5 = 1;
        draw->_92 = 0xFF;
        draw->_8C = NULL;
        draw->_84 = fn_3_D0528;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        draw->_9A = 1;
        count++;
        entry = ++draw;
        lbl_3_bss_A02B++;
    }

    lbl_3_bss_A028 = count;
    for (i = 0; i < lbl_3_bss_A02B; count++, i++) {
        entry->type = 4;
        entry->_9C = i;
        entry->parent = &lbl_3_common_bss_350E4._00[lbl_3_bss_A02A + i];
        entry->id2 = count;
        entry->radius = 1.0f;
        draw->_74 = &lbl_8036E548._6C->models[seatModel];
        draw->_78 = NULL;
        draw->_7C = fn_3_D0284;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        draw->control.type = 0;
        CTRLSetTranslation(&draw->control, entry->parent->_A0.x, 0.0f, entry->parent->_A0.z);
        entry->pos = entry->parent->_A0;
        entry->pos.y = 0.0f;
        draw->_90_5 = entry->parent->_90_5;
        draw->_92 = 0xFF;
        draw->_8C = NULL;
        draw->_84 = fn_3_D0280;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = entry->parent->_98;
        entry = ++draw;
        lbl_3_bss_A029++;
    }

    lbl_3_bss_A026 = count;
    for (i = 0; i < lbl_3_bss_A02B; count++, i++) {
        entry->type = 5;
        entry->_9C = i;
        entry->host = &lbl_3_common_bss_350E4._00[lbl_3_bss_A02A + i];
        entry->follow = &lbl_3_common_bss_350E4._00[lbl_3_bss_A028 + i];
        entry->id = count;
        draw->_74 = &lbl_8036E548._6C->models[chainModel];
        draw->_78 = NULL;
        draw->_7C = fn_3_D00D0;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = 0;
        draw->control.type = 0;
        CTRLSetTranslation(&draw->control, entry->host->_A0.x, 0.0f, entry->host->_A0.z);
        draw->_90_5 = entry->host->_90_5;
        draw->_92 = 0xFF;
        draw->_8C = NULL;
        draw->_84 = fn_3_D00CC;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = entry->host->_90_5;
        entry = ++draw;
        lbl_3_bss_A027++;
    }

    end = FALSE;
    for (i = 0; i < 10; count++, info.place20++) {
        if (info.place20->type == 13) {
            end = TRUE;
        }
        if (end) {
            for (k = i; k < 11; k++) {
                lbl_3_data_185D0[k].type = 13;
            }
            break;
        }
        entry->type = info.place20->type;
        entry->phase = i * 30;
        draw->_74 = &lbl_8036E548._6C->models[placeModel + i];
        draw->_78 = NULL;
        draw->_7C = fn_3_CFA8C;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        draw->control.type = 0;
        CTRLSetScale(&draw->control, info.place20->scale.x, info.place20->scale.y, info.place20->scale.z);
        CTRLSetTranslation(&draw->control, info.place20->pos.x, info.place20->pos.y, info.place20->pos.z);
        CTRLSetRotation(&draw->control, 0.0f, -info.place20->rotY, 0.0f);
        draw->_90_5 = 0;
        draw->_92 = 0xFF;
        draw->_8C = NULL;
        draw->_84 = fn_3_CFA88;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        i++;
        entry = ++draw;
    }

    lbl_3_bss_A022 = count;
    end = FALSE;
    for (i = 0; i < 10; i++, info.place++) {
        if (info.place->type == 13) {
            end = TRUE;
        }
        if (end) {
            for (k = i; k < 11; k++) {
                memset(&lbl_3_data_18730[k], 0, sizeof(StaC2Place));
                lbl_3_data_18730[k].type = 13;
            }
            break;
        }
        entry->type = i + 8;
        entry->_9C = i;
        entry->hit = 0;
        entry->smoke = NULL;
        draw->_74 = &lbl_8036E548._6C->models[bushModel + i];
        draw->_78 = files[indices[14]];
        draw->_7C = fn_3_CF930;
        draw->_80 = fn_3_CF72C;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        draw->control.type = 0;
        CTRLSetTranslation(&draw->control, info.place->pos.x, -info.place->pos.y, info.place->pos.z);
        draw->_90_5 = 1;
        draw->_92 = 0xFF;
        count++;
        draw->_8C = NULL;
        draw->_84 = fn_3_CF92C;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        entry = ++draw;
        lbl_3_bss_A023++;
    }

    end = FALSE;
    for (i = 0; i < 10; i++, info.light++, count++) {
        if (info.light->type == 13) {
            end = TRUE;
        }
        if (end) {
            for (k = i; k < 11; k++) {
                lbl_3_data_185D0[k].type = 13;
            }
            break;
        }
        entry->type = info.light->type;
        draw->_74 = &lbl_8036E548._6C->models[lightModel + i];
        draw->_78 = NULL;
        draw->_7C = fn_3_CED3C;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        draw->control.type = 0;
        CTRLSetTranslation(&draw->control, info.light->pos.x, info.light->pos.y, info.light->pos.z);
        draw->_90_5 = 1;
        draw->_92 = 0xFF;
        draw->_8C = &lbl_3_bss_A3CC[i];
        draw->_84 = fn_3_CED38;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        draw->_90_4 = 1;
        draw->_90_3 = 1;
        draw->_90_2 = 1;
        draw->_90_1 = 0;
        entry = ++draw;
    }

    lbl_3_common_bss_350E4._48 = NULL;
    fn_3_D6514();
    fn_3_CE8E4();
    fn_3_B97C8(fn_3_CD958);
}

// .text:0x000D6514 size:0x2B8 mapped:0x807155A8
void fn_3_D6514(void) {
    u32 n;
    s32 size;

    size = (lbl_3_common_bss_350E4._30 * sizeof(u16)) + (lbl_3_common_bss_350E4._30 * sizeof(u32)) + (lbl_3_common_bss_350E4._30 * sizeof(s32)) + ((lbl_3_common_bss_350E4._30 * sizeof(Vec)) * 2);
    if (lbl_3_common_bss_350E4._48 == NULL) {
        lbl_3_common_bss_350E4._48 = _OSAllocFromHeap(4, size);
        lbl_3_common_bss_350E4._3C = (u32*)(lbl_3_common_bss_350E4._48 + lbl_3_common_bss_350E4._30 * 2);
        lbl_3_common_bss_350E4._44 = (s32*)(lbl_3_common_bss_350E4._3C + lbl_3_common_bss_350E4._30);
        lbl_3_common_bss_350E4._40 = (u16*)(lbl_3_common_bss_350E4._44 + lbl_3_common_bss_350E4._30);
    }
    memset(lbl_3_common_bss_350E4._48, 0, size);
    n = 0;
    fn_3_D62F0(&n);
    fn_3_D5C8C(&n);
    lbl_3_common_bss_350E4._64 = n;
}

// .text:0x000D62F0 size:0x224 mapped:0x80715384
void fn_3_D62F0(u32* n) {
    Mtx m;
    Control control;
    StaC2Draw* draw;
    s32 idx;
    s32 i;
    u16 next;

    for (i = 0; i < lbl_3_bss_A02D; i++) {
        next = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
        idx = lbl_3_bss_A02C + i;
        lbl_3_common_bss_350E4._44[next] = idx;
        lbl_3_common_bss_350E4._3C[*n]++;
        draw = &lbl_3_common_bss_350E4._00[idx];
        control = draw->control;
        CTRLBuildMatrix(&control, m);
        fn_3_B8464(m, draw->_78);
        CTRLSetTranslation(&control, 14.250000447034836 + lbl_3_data_182C8[draw->_9C].pos.x,
                           -(9.375f + lbl_3_data_182C8[draw->_9C].pos.y),
                           14.250000447034836 + lbl_3_data_182C8[draw->_9C].pos.z);
        CTRLBuildMatrix(&control, m);
        fn_3_B8464(m, draw->_78);
        CTRLSetTranslation(&control, lbl_3_data_182C8[draw->_9C].pos.x - 14.250000447034836,
                           -(9.375f + lbl_3_data_182C8[draw->_9C].pos.y),
                           lbl_3_data_182C8[draw->_9C].pos.z - 14.250000447034836);
        CTRLBuildMatrix(&control, m);
        fn_3_B8464(m, draw->_78);
        if (lbl_3_common_bss_350E4._3C[*n] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
            (*n)++;
        }
    }
}

// .text:0x000D60C0 size:0x230 mapped:0x80715154
void fn_3_D60C0(u32* n) {
    StaC2Draw* draw;
    s32 next;
    s32 idx;
    Mtx m;
    s32 group;
    Control control;
    s32 i;

    for (group = 0; group < 3; group++) {
        next = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
        fn_3_B8574();
        for (i = 0; i < lbl_3_bss_A02B; i++) {
            if (group == lbl_3_data_18364[i]._0E && lbl_3_data_18364[i].type != 13) {
                if (lbl_3_common_bss_350E4._00[i + lbl_3_bss_A02A]._90_6) {
                    idx = i + lbl_3_bss_A02A;
                    lbl_3_common_bss_350E4._44[next] = idx;
                    next++;
                    lbl_3_common_bss_350E4._3C[*n]++;
                    draw = &lbl_3_common_bss_350E4._00[idx];
                    control = draw->control;
                    CTRLSetTranslation(&control, lbl_3_data_18364[draw->_9C].pos.x,
                                       -(lbl_3_data_18364[draw->_9C].pos.y - 0.5),
                                       lbl_3_data_18364[draw->_9C].pos.z);
                    CTRLBuildMatrix(&control, m);
                    fn_3_B8464(m, draw->_78);
                    CTRLSetTranslation(&control, lbl_3_data_18364[draw->_9C].pos.x,
                                       -(0.5 + lbl_3_data_18364[draw->_9C].pos.y),
                                       lbl_3_data_18364[draw->_9C].pos.z);
                    CTRLBuildMatrix(&control, m);
                    fn_3_B8464(m, draw->_78);
                }
            }
        }
        if (lbl_3_common_bss_350E4._3C[*n] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
            (*n)++;
        }
    }
}

// .text:0x000D5E80 size:0x240 mapped:0x80714F14
void fn_3_D5E80(u32* n) {
    StaC2Draw* draw;
    s32 next;
    s32 idx;
    Mtx m;
    s32 group;
    Control control;
    s32 i;

    for (group = 0; group < 5; group++) {
        next = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
        fn_3_B8574();
        for (i = 0; i < lbl_3_bss_A025; i++) {
            if (group == lbl_3_data_1849C[i]._0E && lbl_3_data_1849C[i].type != 13) {
                idx = i + lbl_3_bss_A024;
                if (lbl_3_common_bss_350E4._00[idx]._90_6) {
                    lbl_3_common_bss_350E4._44[next] = idx;
                    next++;
                    lbl_3_common_bss_350E4._3C[*n]++;
                    draw = &lbl_3_common_bss_350E4._00[idx];
                    control = draw->control;
                    CTRLBuildMatrix(&control, m);
                    fn_3_B8464(m, draw->_78);
                    CTRLSetTranslation(&control, draw->halfWidth + lbl_3_data_1849C[draw->_9C].pos.x, 0.0f,
                                       draw->halfWidth + lbl_3_data_1849C[draw->_9C].pos.z);
                    CTRLBuildMatrix(&control, m);
                    fn_3_B8464(m, draw->_78);
                    CTRLSetTranslation(&control, lbl_3_data_1849C[draw->_9C].pos.x - draw->halfWidth, 0.0f,
                                       lbl_3_data_1849C[draw->_9C].pos.z - draw->halfWidth);
                    CTRLBuildMatrix(&control, m);
                    fn_3_B8464(m, draw->_78);
                }
            }
        }
        if (lbl_3_common_bss_350E4._3C[*n] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
            (*n)++;
        }
    }
}

// .text:0x000D5C8C size:0x1F4 mapped:0x80714D20
void fn_3_D5C8C(u32* n) {
    Control control;
    Mtx m;
    Mtx scale;
    s32 group;
    s32 i;
    s32 next;
    s32 idx;
    StaC2Draw* draw;
    StaC2Place* place;

    PSMTXIdentity(scale);
    PSMTXScale(scale, 2.0f, 2.0f, 2.0f);
    for (group = 0; group < 5; group++) {
        next = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
        fn_3_B8574();
        for (i = 0; i < lbl_3_bss_A023; i++) {
            place = &lbl_3_data_18730[i];
            if (group == place->_0E && place->type != 13) {
                idx = i + lbl_3_bss_A022;
                if (lbl_3_common_bss_350E4._00[idx]._90_6) {
                    lbl_3_common_bss_350E4._44[next] = idx;
                    next++;
                    lbl_3_common_bss_350E4._3C[*n]++;
                    draw = &lbl_3_common_bss_350E4._00[idx];
                    control = draw->control;
                    CTRLBuildMatrix(&control, m);
                    PSMTXConcat(m, scale, m);
                    fn_3_B8464(m, draw->_78);
                    m[1][3] *= 100.0f;
                    fn_3_B8464(m, draw->_78);
                }
            }
        }
        if (lbl_3_common_bss_350E4._3C[*n] != 0) {
            fn_3_B8414(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
            (*n)++;
        }
    }
}

// .text:0x000D5B6C size:0x120 mapped:0x80714C00
void fn_3_D5B6C(u32* n) {
    Control control;
    Mtx m;
    u16 next;
    StaC2Draw* draw;

    next = lbl_3_common_bss_350E4._40[*n] = lbl_3_common_bss_350E4._40[*n - 1] + lbl_3_common_bss_350E4._3C[*n - 1];
    lbl_3_common_bss_350E4._44[next] = lbl_3_bss_A020;
    lbl_3_common_bss_350E4._3C[*n]++;
    draw = &lbl_3_common_bss_350E4._00[lbl_3_bss_A020];
    control = draw->control;
    CTRLBuildMatrix(&control, m);
    fn_3_B8464(m, draw->_78);
    fn_3_B8414(&lbl_3_common_bss_350E4._48[*n * 2], &lbl_3_common_bss_350E4._48[*n * 2 + 1]);
    (*n)++;
}

// .text:0x000D55EC size:0x580 mapped:0x80714680
void fn_3_D55EC(Mtx view, StadiumSort1D58* sort) {
    s32 idx[3];
    Vec pos;
    StadiumSort1D58 entries[3];
    StaC2Draw* tri;
    StaC2Draw* draw;
    void* tmp;
    s32 n;
    s32 m;
    s32 i;

    if (lbl_3_common_bss_350E4._6C) {
        n = 0;
        draw = &lbl_3_common_bss_350E4._00[lbl_3_common_bss_350E4._30 - 1];
        i = lbl_3_common_bss_350E4._30 - 1;
        do {
            if (!draw->_90_7) {
                sort[n].depth = -512.0f;
                sort[n].index = i;
                n++;
            }
            draw--;
        } while (i-- != 0);
        draw = &lbl_3_common_bss_350E4._00[lbl_3_common_bss_350E4._30 - 1];
        i = lbl_3_common_bss_350E4._30 - 1;
        m = lbl_3_common_bss_350E4._30;
        do {
            if (draw->_90_7) {
                if (draw->_90_5) {
                    CTRLGetTranslation(&draw->control, &pos.x, &pos.y, &pos.z);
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
            draw--;
        } while (i-- != 0);
        tmp = fn_800ACF34(0x20, (lbl_3_common_bss_350E4._30 - m) * sizeof(StadiumSort1D58));
        fn_800C07BC(&sort[m], tmp, lbl_3_common_bss_350E4._30 - m, sizeof(StadiumSort1D58), fn_3_D5470);
        fn_800ACF14(tmp);
        tmp = fn_800ACF34(0x20, (lbl_3_common_bss_350E4._30 - m) * sizeof(StadiumSort1D58));
        for (i = 0; i < lbl_3_bss_A027; i++) {
            tri = &lbl_3_common_bss_350E4._00[lbl_3_bss_A026 + i];
            if (tri->host->_D1 != 0) {
                idx[0] = fn_3_D53C0(tri->id);
                idx[1] = fn_3_D53C0(tri->host->_D2);
                idx[2] = fn_3_D53C0(tri->follow->id2);
                entries[0] = sort[idx[0]];
                entries[1] = sort[idx[1]];
                entries[2] = sort[idx[2]];
                fn_800C07BC(idx, tmp, 3, sizeof(s32), fn_3_D5444);
                sort[idx[0]] = entries[0];
                sort[idx[1]] = entries[1];
                sort[idx[2]] = entries[2];
            }
        }
        fn_800ACF14(tmp);
        fn_3_D5494(view);
    } else {
        draw = lbl_3_common_bss_350E4._00;
        for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
            CTRLGetTranslation(&draw->control, &pos.x, &pos.y, &pos.z);
            sort[i].depth = 1.0f;
            sort[i].index = i;
        }
    }
}

// .text:0x000D5494 size:0x158 mapped:0x80714528
void fn_3_D5494(Mtx m) {
    Vec pos;
    StaC2Draw* draw;
    StadiumSort1D58* entry;
    u32 i;
    u8 type;

    memcpy(&pos, &g_Ball, sizeof(Vec));
    PSMTXMultVec(m, &pos, &pos);
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        entry = &lbl_3_common_bss_350E4._14[i];
        draw = &lbl_3_common_bss_350E4._00[entry->index];
        if (draw->_90_7) {
            type = draw->type;
            if (type == 0 || type == 4 || type == 5 || (type > 7 && type < 11)) {
                entry->depth = 1.0f;
            } else if (entry->depth < 2.0f + pos.z) {
                entry->depth = 1.0f;
            } else if (entry->depth > 10.0f + pos.z) {
                entry->depth = 0.25f;
            } else {
                entry->depth = 1.0 - 0.75f * ((entry->depth - (2.0f + pos.z)) / 8.0f);
            }
        }
    }
}

// .text:0x000D5470 size:0x24 mapped:0x80714504
s32 fn_3_D5470(const void* a, const void* b) {
    f32 fa = *(const f32*)a;
    f32 fb = *(const f32*)b;

    if (fa < fb) {
        return -1;
    }
    return fa > fb;
}

// .text:0x000D5444 size:0x2C mapped:0x807144D8
s32 fn_3_D5444(const void* a, const void* b) {
    u32 ua = *(const u32*)a;
    u32 ub = *(const u32*)b;

    if (ua < ub) {
        return -1;
    }
    return ua > ub;
}

// .text:0x000D53C0 size:0x84 mapped:0x80714454
s32 fn_3_D53C0(u8 id) {
    u32 i;

    for (i = lbl_3_common_bss_350E4._30; i != 0; i--) {
        if (id == lbl_3_common_bss_350E4._14[i - 1].index) {
            return i - 1;
        }
    }
    // "came to a part with no return value"
    OSPanic("sta_c2.c", 2147, "//OZ \x96\xdf\x82\xe8\x92\x6c\x82\xcc\x96\xb3\x82\xa2\x95\x94\x95\xaa\x82\xc9\x97\x88\x82\xdc\x82\xb5\x82\xbd\x81\x42\n");
    return 0;
}

// .text:0x000D511C size:0x2A4 mapped:0x807141B0
void fn_3_D511C(void) {
    memset(&lbl_3_bss_A8A8, 0, sizeof(lbl_3_bss_A8A8));
    lbl_3_bss_A8A8._00 = 1.755f;
    lbl_3_bss_A8A8._04 = 0.5f;
    lbl_3_bss_A8A8._08 = 300.0f;
    lbl_3_bss_A8A8._0C = 20.0f;
    lbl_3_bss_A8A8._10 = 1.5f;
    lbl_3_bss_A8A8._14 = 0.001f;
    lbl_3_bss_A8A8.steps = 8;
    lbl_3_bss_A8A8.dt = 1.0f / lbl_3_bss_A8A8.steps / 60.0f;
    lbl_3_bss_A8A8.dt2 = lbl_3_bss_A8A8.dt * lbl_3_bss_A8A8.dt;
    lbl_3_bss_A8A8._24 = 1.0f / (2.0f * lbl_3_bss_A8A8.dt);
    fn_3_D501C(lbl_3_bss_ABD0);
    fn_3_D501C(lbl_3_bss_A9D0);
}

// .text:0x000D501C size:0x100 mapped:0x807140B0
void fn_3_D501C(StaC2Spring* springs) {
    u32 i;

    if (springs != NULL) {
        memset(springs, 0, sizeof(StaC2Spring));
        for (i = 0; i < 8; i++) {
            if (i == 7) {
                springs[i]._00 = lbl_3_data_188E0;
                springs[i]._08 = 0.504375f;
                springs[i]._3C = 1;
            } else {
                if (i == 0) {
                    springs[i]._3C = 1;
                }
                springs[i]._00 = lbl_3_data_188E0;
                springs[i]._08 = 0.504375f;
            }
            springs[i]._04 = 1.0f / springs[i]._00;
            memset(springs[i]._0C, 0, sizeof(springs[i]._0C));
            memset(&springs[i]._24, 0, sizeof(springs[i]._24));
            memset(&springs[i]._30, 0, sizeof(springs[i]._30));
        }
    }
}

// .text:0x000D4E00 size:0x21C mapped:0x80713E94
void fn_3_D4E00(StaC2Draw* draw) {
    draw->_CA = rand() % 10;
    if (draw->_CA < 3) {
        draw->_CA = 0;
        fn_80025EEC(draw->_8C, 0, 2);
    } else {
        draw->_CA = 1;
        fn_80025EEC(draw->_8C, 0, 1);
    }
    draw->_CB = draw->_CA;
    draw->_90_7 = 1;
    fn_3_D4CA4(draw);
    draw->_99 = 0;
    draw->hops = 1;
    if (lbl_3_data_182C4 != -1) {
        fn_3_8B890(lbl_3_data_182C4);
        lbl_3_data_182C4 = -1;
    }
    draw->_CD = 1;
}

// .text:0x000D4CA4 size:0x15C mapped:0x80713D38
void fn_3_D4CA4(StaC2Draw* draw) {
    draw->control.type = 0;
    CTRLSetScale(&draw->control, 0.75f, 0.75f, 0.75f);
    if (draw->_CA == 0) {
        CTRLSetRotation(&draw->control, lbl_3_data_182C8[draw->_9C]._1C, -lbl_3_data_182C8[draw->_9C]._20,
                        lbl_3_data_182C8[draw->_9C]._24);
        draw->_C0 = -lbl_3_data_182C8[draw->_9C]._20;
    } else {
        CTRLSetRotation(&draw->control, lbl_3_data_182C8[draw->_9C]._10, -lbl_3_data_182C8[draw->_9C]._14,
                        lbl_3_data_182C8[draw->_9C]._18);
        draw->_C0 = -lbl_3_data_182C8[draw->_9C]._14;
    }
    CTRLSetTranslation(&draw->control, lbl_3_data_182C8[draw->_9C].pos.x, lbl_3_data_182C8[draw->_9C].pos.y,
                       lbl_3_data_182C8[draw->_9C].pos.z);
    draw->_A0.x = lbl_3_data_182C8[draw->_9C].pos.x;
    draw->_A0.y = -lbl_3_data_182C8[draw->_9C].pos.y;
    draw->_A0.z = lbl_3_data_182C8[draw->_9C].pos.z;
    fn_3_D4780(draw);
}

// .text:0x000D4780 size:0x524 mapped:0x80713814
void fn_3_D4780(StaC2Draw* draw) {
    Control control;
    Mtx m;
    Vec top;
    Vec offset = lbl_3_rodata_24E8;
    Vec diff;
    u32 i;
    f32 len;

    memcpy(&offset, &lbl_3_rodata_24E8, sizeof(Vec));
    if (lbl_3_data_182C8[draw->_9C]._30 == 0) {
        memcpy(&top, &lbl_3_rodata_24DC, sizeof(Vec));
    } else {
        memcpy(&top, &lbl_3_rodata_24D0, sizeof(Vec));
    }
    top.y = 0.5f;
    offset.y = -0.5f;
    control.type = 0;
    if (draw->_CA == 0) {
        CTRLSetRotation(&control, lbl_3_data_182C8[draw->_9C]._1C, -lbl_3_data_182C8[draw->_9C]._20,
                        lbl_3_data_182C8[draw->_9C]._24);
    } else {
        CTRLSetRotation(&control, lbl_3_data_182C8[draw->_9C]._10, -lbl_3_data_182C8[draw->_9C]._14,
                        lbl_3_data_182C8[draw->_9C]._18);
    }
    CTRLBuildMatrix(&control, m);
    PSMTXMultVec(m, &offset, &offset);
    offset.y *= -1.0f;
    offset.x += draw->_A0.x;
    offset.y += draw->_A0.y;
    offset.z += draw->_A0.z;
    PSVECSubtract(&offset, &top, &diff);
    len = PSVECMag(&diff);
    for (i = 0; i < 8; i++) {
        draw->springs[i]._0C[0].x = (i / 7.0f) * diff.x + top.x;
        draw->springs[i]._0C[0].y = (i / 7.0f) * diff.y + top.y;
        draw->springs[i]._0C[0].z = (i / 7.0f) * diff.z + top.z;
    }
    for (i = 0; i < 8; i++) {
        draw->springs[i]._0C[0].y -= (7.125f - len / 2) * sinf_kludge(3.1415927f * (i / 7.0f));
        if (draw->springs[i]._0C[0].y < draw->springs[i]._08) {
            draw->springs[i]._0C[0].y = draw->springs[i]._08;
        }
    }
    for (i = 0; i < 8; i++) {
        memcpy(&draw->springs[i]._0C[1], &draw->springs[i]._0C[0], sizeof(Vec));
        memset(&draw->springs[i]._24, 0, sizeof(Vec));
        memset(&draw->springs[i]._30, 0, sizeof(Vec));
    }
}

// .text:0x000D3F54 size:0x82C mapped:0x80712FE8
void fn_3_D3F54(void* arg) {
    StaC2Draw* draw = arg;

    if (g_GameLogic.gameStatus == 3) {
        if (draw->_CD == 0) {
            fn_3_D4E00(draw);
        }
    } else {
        if (draw->_CD != 0) {
            draw->_CD = 0;
        }
        if (g_GameLogic.gameStatus == 0) {
            if (draw->_CA != 0) {
                draw->_CA = 1;
                fn_80025EEC(draw->_8C, 0, 1);
            }
            fn_3_D4CA4(draw);
            draw->hops = 1;
            return;
        }
        if (g_GameLogic.gameStatus == 2) {
            draw->_90_7 = 1;
        }
        switch (draw->_CA) {
        case 0:
            fn_3_D3CDC(draw);
            break;
        case 1:
            fn_3_D3880(draw);
            break;
        case 2:
            fn_3_D36B0(draw);
            break;
        case 3:
            fn_3_D30D0(draw);
            break;
        case 4:
            fn_3_D2A0C(draw);
            break;
        case 5:
            fn_3_D278C(draw);
            break;
        }
    }
}

// .text:0x000D3CDC size:0x278 mapped:0x80712D70
void fn_3_D3CDC(StaC2Draw* draw) {
    Vec diff;
    u8 right[4] = { 2, 3, 7, 8 };
    u8 left[4] = { 4, 5, 6, 7 };
    u32 i;
    u8* order;
    StaC2Player* player;
    Vec* pos;

    if (g_GameLogic.gameStatus != 2) {
        if (draw->_99 & 2) {
            draw->_99 &= 0xFD;
        }
    } else if (!(draw->_99 & 2)) {
        if (draw->_A0.x > 0.0f) {
            order = right;
        } else {
            order = left;
        }
        for (i = 0; i < 4; i++) {
            player = lbl_8036E548._2C50[order[i]];
            if (player != NULL) {
                pos = &player->_34;
                PSVECSubtract(&draw->_A0, pos, &diff);
                if (PSVECMag(&diff) <= 12.5f) {
                    draw->_99 |= 2;
                    if (fn_3_B7F70(10) < 4) {
                        draw->_99 &= 0xFB;
                        draw->_CC = 5;
                        draw->_CB = draw->_CA;
                        draw->_CA = 2;
                        draw->_B0 = 0.5f;
                        fn_80025EEC(draw->_8C, 0, 3);
                    }
                    break;
                }
            }
        }
    }
    fn_3_D2220(draw);
}

// .text:0x000D3880 size:0x45C mapped:0x80712914
void fn_3_D3880(StaC2Draw* draw) {
    Vec diff;
    Vec dir;
    Vec pos;
    Vec fwd = { 1.0f, 0.0f, 0.0f };
    Vec facing;
    Vec sndPos;
    Vec sndDir;
    f32 dot;
    f32 angle;
    f32 dist;
    BOOL zero;

    memcpy(&pos, &draw->_A0, sizeof(Vec));
    pos.y += 4.5;
    if (g_GameLogic.gameStatus == 2 && !(g_Ball.AtBat_Contact_BallPos.y > 10.0)) {
        PSVECSubtract((Vec*)&g_Ball, &pos, &diff);
        memcpy(&dir, &diff, sizeof(Vec));
        dir.y = 0.0f;
        zero = !PSVECMag(&dir);
        if (zero) {
            dir.x = 1.0f;
        }
        PSVECNormalize(&dir, &dir);
        memset(&facing, 0, sizeof(Vec));
        facing.x = cosf_kludge(0.017453292f * -draw->_C0);
        facing.z = sinf_kludge(0.017453292f * -draw->_C0);
        PSVECNormalize(&facing, &facing);
        if (57.29578f * acosf_kludge(PSVECDotProduct(&dir, &facing)) <= 60.0f) {
            PSVECNormalize(&fwd, &fwd);
            dot = PSVECDotProduct(&dir, &fwd);
            if (dot > 1.0f) {
                dot = 1.0f;
            } else if (dot < -1.0f) {
                dot = -1.0f;
            }
            angle = 57.29578f * acosf_kludge(dot);
            if (dir.z < 0.0f) {
                angle *= -1.0f;
            }
            draw->_C0 = -angle;
            dist = PSVECMag(&diff);
            if (dist <= 21.250000447034836 && draw->hops > 0) {
                draw->_BC = angle;
                if (dist <= 12.5f || g_Ball.ballState == 1) {
                    draw->_CA = 4;
                    draw->vel.x = 0.26f * cosf_kludge(0.017453292f * draw->_BC);
                    draw->vel.y = 0.3f;
                    draw->vel.z = 0.26f * sinf_kludge(0.017453292f * draw->_BC);
                    draw->hops--;
                } else {
                    draw->_CA = 3;
                    draw->vel.y = 0.4f;
                }
                fn_80025EEC(draw->_8C, 0, 4);
                fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 4, &sndPos, &sndDir, 12);
            }
        }
    }
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    fn_3_D2220(draw);
}

// .text:0x000D36B0 size:0x1D0 mapped:0x80712744
void fn_3_D36B0(StaC2Draw* draw) {
    draw->_A0.y += draw->_B0;
    draw->_B0 -= 0.04f;
    if (draw->_A0.y < 0.0f) {
        draw->_A0.y = 0.0f;
        if (!(draw->_99 & 4)) {
            draw->_CB = draw->_CA;
            draw->_CA = 1;
            fn_80025EEC(draw->_8C, 0, 1);
        }
        draw->_99 &= 0xFB;
        fn_8004C094(&draw->_A0);
    }
    fn_3_D2220(draw);
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
}

// .text:0x000D30D0 size:0x5E0 mapped:0x80712164
void fn_3_D30D0(StaC2Draw* draw) {
    Vec fwd = { 1.0f, 0.0f, 0.0f };
    Vec to;
    Vec from;
    Vec diff;
    Vec dir;
    Vec pos;
    f32 prevVy;
    f32 vy;
    f32 dot;
    f32 rad;
    f32 angle;
    s8 fielder;

    prevVy = draw->vel.y;
    draw->_A0.y += prevVy;
    draw->vel.y -= 0.04f;
    vy = draw->vel.y;
    if (prevVy > 0.0f && vy <= 0.0f) {
        memcpy(&pos, &draw->_A0, sizeof(Vec));
        pos.y *= -1.0f;
        fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 3, &pos, NULL, 11);
    }
    if (draw->_A0.y < 0.0f) {
        draw->_A0.y = 0.0f;
        draw->vel.y = 0.4f;
        from.x = draw->_A0.x;
        from.y = 0.0f;
        from.z = draw->_A0.z;
        to.x = g_Ball.AtBat_Contact_BallPos.x;
        to.y = 0.0f;
        to.z = g_Ball.AtBat_Contact_BallPos.z;
        PSVECSubtract(&to, &from, &diff);
        if (!PSVECMag(&diff)) {
            diff.y = diff.z = 0.0f;
            diff.x = 1.0f;
        }
        PSVECNormalize(&diff, &dir);
        dot = PSVECDotProduct(&fwd, &dir);
        if (dot > 1.0f) {
            dot = 1.0f;
        } else if (dot < -1.0f) {
            dot = -1.0f;
        }
        rad = acosf_kludge(dot);
        if (dir.z < 0.0f) {
            rad = 6.2831855f - rad;
        }
        angle = 57.29578f * rad;
        if ((PSVECMag(&diff) <= 12.5f || g_Ball.ballState == 1) && draw->hops > 0 &&
            g_Ball.AtBat_Contact_BallPos.y <= 10.0) {
            draw->_CA = 4;
            draw->_BC = angle;
            draw->vel.x = 0.26f * cosf_kludge(0.017453292f * draw->_BC);
            draw->vel.y = 0.0f;
            draw->vel.z = 0.26f * sinf_kludge(0.017453292f * draw->_BC);
            draw->hops--;
        } else if (PSVECMag(&diff) > 21.250000447034836) {
            draw->_CA = 1;
            draw->vel.y = 0.0f;
            fn_80025EEC(draw->_8C, 0, 1);
        }
        memcpy(&pos, &draw->_A0, sizeof(Vec));
        pos.y *= -1.0f;
        fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 2, &pos, NULL, 10);
        draw->_C0 = -angle;
        fn_8004C094(&draw->_A0);
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    fn_3_D2220(draw);
    fielder = fn_3_D255C(draw);
    if (fielder >= 0) {
        fn_3_D24E8(draw, fielder);
    }
}

// .text:0x000D2A0C size:0x6C4 mapped:0x80711AA0
void fn_3_D2A0C(StaC2Draw* draw) {
    Vec center;
    Vec diff;
    Vec dir;
    Vec n;
    Vec fwd = { 1.0f, 0.0f, 0.0f };
    Vec pos;
    Vec snd;
    f32 prevVy;
    f32 vy;
    f32 angle;
    s8 fielder;

    prevVy = draw->vel.y;
    draw->_A0.x += draw->vel.x;
    draw->_A0.y += draw->vel.y;
    draw->_A0.z += draw->vel.z;
    draw->vel.y -= 0.04f;
    vy = draw->vel.y;
    if (prevVy > 0.0f && vy <= 0.0f) {
        memcpy(&pos, &draw->_A0, sizeof(Vec));
        pos.y *= -1.0f;
        fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 3, &pos, NULL, 11);
    }
    if (draw->_A0.y < 0.0f) {
        draw->_A0.y = 0.0f;
        draw->vel.y = 0.3f;
        memcpy(&pos, &draw->_A0, sizeof(Vec));
        pos.y *= -1.0f;
        fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 2, &pos, NULL, 10);
        fn_8004C094(&draw->_A0);
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    fn_3_D2220(draw);
    if (g_Ball.AtBat_ContactResult < 2) {
        center = draw->_A0;
        center.y += 4.5;
        PSVECSubtract((Vec*)&g_Ball, &center, &diff);
        if (g_Ball.AtBat_Contact_BallPos.y < center.y) {
            diff.y = 0.0f;
        }
        if (PSVECMag(&diff) < 4.5) {
            PSVECNormalize(&diff, &dir);
            g_Ball.AtBat_Contact_BallPos.x = 4.5 * dir.x + center.x;
            g_Ball.AtBat_Contact_BallPos.z = 4.5 * dir.z + center.z;
            g_Ball.physicsSubstruct.velocity.x = 0.3 * dir.x;
            g_Ball.physicsSubstruct.velocity.y = 0.3 * dir.y;
            g_Ball.physicsSubstruct.velocity.z = 0.3 * dir.z;
            draw->_CA = 5;
            memcpy(&snd, &g_Ball, sizeof(Vec));
            snd.y *= -1.0f;
            fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 5, &snd, NULL, 13);
            fn_3_27648();
            g_FieldingLogic._13B = 1;
            fn_3_6530();
            lbl_3_bss_A898[1] = 1;
            lbl_3_bss_A820[1].x = g_Ball.AtBat_Contact_BallPos.x;
            lbl_3_bss_A820[1].y = -g_Ball.AtBat_Contact_BallPos.y;
            lbl_3_bss_A820[1].z = g_Ball.AtBat_Contact_BallPos.z;
        }
    }
    if (fn_3_D249C(draw)) {
        draw->_CA = 5;
    }
    fielder = fn_3_D255C(draw);
    if (fielder >= 0) {
        fn_3_D24E8(draw, fielder);
        draw->_CA = 5;
    }
    if (draw->_CA == 5) {
        PSVECNormalize(&draw->vel, &n);
        n.x *= -1.0f;
        n.z *= -1.0f;
        draw->vel.x = 0.15 * n.x;
        draw->vel.y = 0.2f;
        draw->vel.z = 0.15 * n.z;
        angle = -(57.29578f * acosf_kludge(PSVECDotProduct(&fwd, &n)));
        if (n.z < 0.0f) {
            angle *= -1.0f;
        }
        draw->_C0 = angle;
        fn_80025EEC(draw->_8C, 0, 1);
    }
}

// .text:0x000D278C size:0x280 mapped:0x80711820
void fn_3_D278C(StaC2Draw* draw) {
    Vec diff;
    Vec pos;

    draw->_A0.x += draw->vel.x;
    draw->_A0.y += draw->vel.y;
    draw->_A0.z += draw->vel.z;
    draw->vel.y -= 0.04f;
    if (draw->_A0.y < 0.0f) {
        draw->_A0.y = 0.0f;
        PSVECSubtract(draw->goal, &draw->_A0, &diff);
        if (5.0f >= PSVECMag(&diff)) {
            draw->_CA = 1;
            if (draw->goal->x < 0.0f) {
                draw->_C0 = 0.0f;
            } else {
                draw->_C0 = 180.0f;
            }
        } else {
            draw->vel.y = 0.2f;
        }
        memcpy(&pos, &draw->_A0, sizeof(Vec));
        pos.y *= -1.0f;
        fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 2, &pos, NULL, 10);
        fn_8004C094(&draw->_A0);
    }
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    fn_3_D2220(draw);
}

// The vectors at 2538, 2574, 2598, 25EC and 2610 have no surviving references.
// Keep them between the corresponding groups of local initializers.
static const Vec lbl_3_rodata_2538 = { 1.0f, 0.0f, 0.0f };

// .text:0x000D2684 size:0x108 mapped:0x80711718
Vec* fn_3_D2684(StaC2Draw* draw) {
    Vec diff;
    u8 right[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    u8 left[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    u8* order;
    u32 i;
    StaC2Player* player;

    if (draw->_A0.x > 0.0f) {
        order = right;
    } else {
        order = left;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_8036E548._2C50[order[i]];
        if (player != NULL) {
            PSVECSubtract(&draw->_A0, &player->_34, &diff);
            if (PSVECMag(&diff) <= 12.5f) {
                return &player->_34;
            }
        }
    }
    return NULL;
}

// .text:0x000D255C size:0x128 mapped:0x807115F0
s8 fn_3_D255C(StaC2Draw* draw) {
    Vec diff;
    u8 right[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    u8 left[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    u32 i;
    u8* order;
    StaC2Fielder* fielder;

    if (draw->_A0.y > 3.0) {
        return -1;
    }
    if (draw->_A0.x > 0.0f) {
        order = right;
    } else {
        order = left;
    }
    for (i = 0; i < 9; i++) {
        fielder = &g_Fielders[order[i]];
        if (fielder != NULL && fielder->_210 == 0) {
            PSVECSubtract(&draw->_A0, &fielder->pos, &diff);
            if (PSVECMag(&diff) <= 4.5) {
                return order[i];
            }
        }
    }
    return -1;
}

// .text:0x000D24E8 size:0x74 mapped:0x8071157C
void fn_3_D24E8(StaC2Draw* draw, s8 fielder) {
    Vec dir;
    s32 angle;

    PSVECSubtract(&g_Fielders[fielder].pos, &draw->_A0, &dir);
    dir.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    angle = fn_3_9FB8C(dir.x, dir.z);
    fn_3_253A4(fielder, angle);
}

// .text:0x000D249C size:0x4C mapped:0x80711530
BOOL fn_3_D249C(StaC2Draw* draw) {
    Vec diff;

    PSVECSubtract(&draw->target->_1CC, &draw->target->_0C, &diff);
    return PSVECMag(&diff) > 14.250000447034836;
}

static const Vec lbl_3_rodata_2574 = { 1.0f, 0.0f, 0.0f };

// .text:0x000D233C size:0x160 mapped:0x807113D0
InMemBallType* fn_3_D233C(StaC2Draw* draw) {
    Mtx m;
    Vec diff;
    Vec dir;
    Vec fwd = { 1.0f, 0.0f, 0.0f };
    Vec axis = { 0.0f, 1.0f, 0.0f };
    Vec pos = draw->_A0;

    if (g_Ball.AtBat_ContactResult >= 2) {
        return NULL;
    }
    pos.y = 4.5f;
    PSVECSubtract((Vec*)&g_Ball, &pos, &diff);
    diff.y = 0.0f;
    if (PSVECMag(&diff) < 23.0f) {
        PSVECNormalize(&diff, &diff);
        PSMTXRotAxisRad(m, &axis, 0.017453292f * draw->_C0);
        PSMTXMultVec(m, &fwd, &dir);
        if (57.29578f * acosf_kludge(PSVECDotProduct(&diff, &dir)) <= 60.0f) {
            return &g_Ball;
        }
    }
    return NULL;
}

static const Vec lbl_3_rodata_2598[2] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } };

// .text:0x000D2220 size:0x11C mapped:0x807112B4
void fn_3_D2220(StaC2Draw* draw) {
    StaC2Spring* springs = draw->springs;
    Mtx m;
    Vec axis = { 0.0f, 1.0f, 0.0f };
    Vec force = { 0.0f, 0.0f, 0.0f };
    Vec pos;

    PSMTXRotAxisRad(m, &axis, 0.017453292f * draw->_C0);
    PSMTXMultVec(m, &lbl_3_rodata_24E8, &pos);
    PSVECAdd(&pos, &draw->_A0, &pos);
    pos.y += 4.5;
    springs[7]._0C[0] = pos;
    springs[7]._0C[1] = springs[7]._0C[0];
    fn_3_D1F2C(&lbl_3_bss_A8A8, draw->springs, 8, &force, draw);
}

// .text:0x000D1F2C size:0x2F4 mapped:0x80710FC0
void fn_3_D1F2C(StaC2SpringParams* params, StaC2Spring* springs, s32 count, Vec* force, StaC2Draw* draw) {
    Vec accel;
    Vec scaled;
    Vec center;
    Vec diff;
    Vec dir;
    Vec push;
    Vec tmp;
    Vec next;
    StaC2Spring* s;
    f32 dt2;
    f32 damp;
    f32 pen;
    f32 dist;
    s32 i;
    s32 step;

    center = draw->_A0;
    center.y += 4.5;
    PSVECScale(force, params->dt, &scaled);
    for (step = 0; step < params->steps; step++) {
        fn_3_D1B24(params, springs, count, &scaled);
        s = springs;
        for (i = 0; i < count; s++, i++) {
            PSVECScale(&s->_30, s->_04, &accel);
            damp = params->_24;
            dt2 = params->dt2;
            PSVECScale(&s->_0C[0], 2.0f, &next);
            PSVECSubtract(&next, &s->_0C[1], &next);
            PSVECScale(&accel, dt2, &tmp);
            PSVECAdd(&next, &tmp, &next);
            PSVECSubtract(&next, &s->_0C[1], &s->_24);
            PSVECScale(&s->_24, damp, &s->_24);
            memcpy(&s->_0C[1], &s->_0C[0], sizeof(Vec));
            memcpy(&s->_0C[0], &next, sizeof(Vec));
            if (!s->_3C) {
                pen = s->_0C[0].y - s->_08;
                if (pen < 0.0f) {
                    s->_0C[0].y -= pen * params->_04;
                    pen = s->_0C[1].y - s->_08;
                    s->_0C[1].y -= pen * params->_04;
                }
                PSVECSubtract(&s->_0C[0], &center, &diff);
                dist = PSVECMag(&diff);
                if (4.5 + s->_08 > dist) {
                    PSVECNormalize(&diff, &dir);
                    PSVECScale(&dir, (4.5 + s->_08) - dist, &push);
                    s->_0C[0].x += push.x * params->_04;
                    s->_0C[0].y += push.y * params->_04;
                    s->_0C[0].z += push.z * params->_04;
                    PSVECSubtract(&s->_0C[1], &center, &diff);
                    dist = PSVECMag(&diff);
                    PSVECNormalize(&diff, &dir);
                    PSVECScale(&dir, (4.5 + s->_08) - dist, &push);
                    s->_0C[1].x += push.x * params->_04;
                    s->_0C[1].y += push.y * params->_04;
                    s->_0C[1].z += push.z * params->_04;
                }
            }
        }
    }
}

// .text:0x000D1B24 size:0x408 mapped:0x80710BB8
void fn_3_D1B24(StaC2SpringParams* params, StaC2Spring* springs, s32 count, Vec* force) {
    Vec v;
    Vec d;
    Vec acc;
    StaC2Spring* current = springs;
    StaC2Spring* s;
    StaC2Spring* a;
    StaC2Spring* b;
    s32 i;
    s32 j;
    s32 idx;
    f32 len;
    f32 f;
    f32 damp;
    f32 speed;
    f32 friction;
    f32 k;
    f32 fmag;
    f32 vmag;

    for (i = 0; i < count; i++) {
        s = &springs[i];
        memset(&s->_30, 0, sizeof(Vec));
        if (!s->_3C && i != count - 1) {
            s->_30.y = -9.80665f * s->_00;
        }
        if (i == count - 1) {
            PSVECAdd(&s->_30, force, &s->_30);
        }
    }
    j = count;
    while (--j != 0) {
        a = &springs[j];
        b = &springs[j - 1];
        PSVECSubtract(&a->_0C[0], &b->_0C[0], &d);
        PSVECSubtract(&a->_24, &b->_24, &v);
        len = PSVECMag(&d);
        k = params->_08 * (len - params->_00);
        damp = params->_0C * (PSVECDotProduct(&v, &d) / len);
        f = -(k + damp);
        if (!PSVECMag(&d)) {
            d.x = d.z = 0.0f;
            d.y = -1.0f;
        }
        PSVECNormalize(&d, &d);
        PSVECScale(&d, f, &d);
        if (!a->_3C) {
            PSVECAdd(&a->_30, &d, &a->_30);
        }
        PSVECScale(&d, -1.0f, &d);
        if (!b->_3C) {
            PSVECAdd(&b->_30, &d, &b->_30);
        }
    }
    for (idx = 0; idx < count; current++, idx++) {
        if (!current->_3C) {
            memcpy(&v, &current->_24, sizeof(Vec));
            memcpy(&d, &current->_30, sizeof(Vec));
            PSVECScale(&d, current->_04, &d);
            PSVECScale(&d, params->dt, &d);
            PSVECAdd(&v, &d, &v);
            memset(&acc, 0, sizeof(Vec));
            speed = PSVECMag(&v);
            if (speed) {
                PSVECScale(&v, -1.0f, &d);
                PSVECNormalize(&d, &d);
                PSVECScale(&d, params->_14 * (speed * speed), &d);
                PSVECAdd(&acc, &d, &acc);
            }
            if (current->_0C[0].y <= current->_08 && current->_30.y < 0.0f) {
                friction = current->_30.y * params->_10;
                if (friction < 0.0f) {
                    friction = -friction;
                }
                memcpy(&d, &current->_30, sizeof(Vec));
                d.y = 0.0f;
                fmag = PSVECMag(&d);
                v.y = 0.0f;
                vmag = PSVECMag(&v);
                if (vmag || fmag > friction) {
                    if (vmag) {
                        PSVECNormalize(&v, &d);
                    } else {
                        PSVECNormalize(&d, &d);
                    }
                    PSVECScale(&d, -friction, &d);
                    PSVECAdd(&acc, &d, &acc);
                } else {
                    PSVECScale(&current->_30, -1.0f, &d);
                    PSVECAdd(&acc, &d, &acc);
                }
            }
            PSVECAdd(&current->_30, &acc, &current->_30);
        }
    }
}

// .text:0x000D1AC4 size:0x60 mapped:0x80710B58
void fn_3_D1AC4(StaC2Draw* draw) {
    StaC2TexRegs* regs = draw->_74->_00->_18[0]->_14->_10->_04;

    if (draw->_CA == 0) {
        regs->_74 &= ~0x1FFF;
        regs->_74 |= 3;
    } else {
        regs->_74 &= ~0x1FFF;
        regs->_74 |= 2;
    }
}

// .text:0x000D196C size:0x158 mapped:0x80710A00
void fn_3_D196C(s32 idx) {
    StaC2Draw* draw = &lbl_3_common_bss_350E4._00[idx];
    Vec pos;
    s32 slot;

    if (g_Ball.ballState != 1) {
        if (draw->_CA == 0) {
            draw->_99 &= 0xFB;
            draw->_CC = 5;
            draw->_CB = draw->_CA;
            draw->_CA = 2;
            draw->_B0 = 0.5f;
            fn_80025EEC(draw->_8C, 0, 3);
        }
        memcpy(&pos, &g_Ball, sizeof(Vec));
        pos.y *= -1.0f;
        fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 5, &pos, NULL, 13);
        slot = g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0;
        lbl_3_bss_A898[slot] = 1;
        lbl_3_bss_A820[slot].x = g_Ball.AtBat_Contact_BallPos.x;
        lbl_3_bss_A820[slot].y = -g_Ball.AtBat_Contact_BallPos.y;
        lbl_3_bss_A820[slot].z = g_Ball.AtBat_Contact_BallPos.z;
        fn_3_65A8();
        fn_3_27648();
        g_FieldingLogic._13B = 1;
    }
}

// .text:0x000D1848 size:0x124 mapped:0x807108DC
void fn_3_D1848(StaC2Draw* draw) {
    StaC2Model* model = draw->_74;

    if (*draw->trigger != 0) {
        if (draw->_90_7) {
            draw->_90_7 = 0;
            draw->wait = draw->_9C % 3 * 30;
            draw->frame = 0.0f;
            model->_5C = draw->frame;
            model->_59 = 1;
            fn_800B4CA0(model->_00, model->_5C);
        }
    } else if (draw->wait != 0) {
        if (draw->_90_7) {
            draw->_90_7 = 0;
        }
        draw->wait--;
    } else {
        if (!draw->_90_7) {
            draw->_90_7 = 1;
        }
        draw->frame += draw->speed;
        if (draw->frame > 100.0f) {
            draw->frame -= 100.0f;
            draw->wait = 90;
        }
        AnimateActorBones(model->_00);
    }
}

// .text:0x000D173C size:0x10C mapped:0x807107D0
void fn_3_D173C(StaC2Draw* draw) {
    Mtx m;
    Mtx rot;
    u32 i;
    f32 angle = 3.1415927f;

    PSMTXInverse(fn_80052734(fn_8005268C())->view, m);
    PSMTXIdentity(rot);
    rot[0][0] = cosf_kludge(angle);
    rot[0][2] = -sinf_kludge(angle);
    rot[2][0] = sinf_kludge(angle);
    rot[2][2] = cosf_kludge(angle);
    PSMTXConcat(m, rot, m);
    m[0][3] = m[1][3] = m[2][3] = 0.0f;
    for (i = 0; i < draw->_74->_00->_06; i++) {
        PSMTXConcat(m, draw->_74->_00->_18[i]->_EC, draw->_74->_00->_18[i]->_EC);
    }
}

// .text:0x000D141C size:0x320 mapped:0x807104B0
void fn_3_D141C(StaC2Draw* draw) {
    Vec dir;
    Vec vert;
    Vec horiz;
    Quaternion q;
    Quaternion qx;
    Quaternion qy;
    Quaternion qz;
    Vec xAxis = { 1.0f, 0.0f, 0.0f };
    Vec yAxis = { 0.0f, 1.0f, 0.0f };
    Vec zAxis = { 0.0f, 0.0f, 1.0f };
    f32 angleX;
    f32 angleY;
    f32 angleZ;

    angleX = angleY = angleZ = 0.0f;
    PSVECSubtract(draw->to->_0C, draw->from->_0C, &dir);
    vert = horiz = dir;
    horiz.x = sqrt(pow(horiz.x, 2.0) + pow(horiz.z, 2.0));
    horiz.z = 0.0f;
    vert.y = 0.0f;
    PSVECNormalize(&dir, &dir);
    if (PSVECMag(&vert)) {
        PSVECNormalize(&vert, &vert);
        angleY = acosf_kludge(PSVECDotProduct(&xAxis, &vert));
        if (vert.z > 0.0f) {
            angleY *= -1.0f;
        }
    }
    if (PSVECMag(&horiz)) {
        PSVECNormalize(&horiz, &horiz);
        angleZ = acosf_kludge(PSVECDotProduct(&xAxis, &horiz));
        if (horiz.y > 0.0f) {
            angleZ *= -1.0f;
        }
    }
    if (angleX || angleY || angleZ) {
        C_QUATRotAxisRad(&qy, &yAxis, angleY);
        C_QUATRotAxisRad(&qz, &zAxis, angleZ);
        if (draw->_9C % 2 == 0) {
            angleX = 1.5707964f;
        }
        C_QUATRotAxisRad(&qx, &xAxis, angleX);
        q = qy;
        PSQUATMultiply(&q, &qz, &q);
        PSQUATMultiply(&q, &qx, &q);
        PSQUATNormalize(&q, &q);
        if (!PSQUATDotProduct(&q, &q)) {
            C_QUATRotAxisRad(&q, &xAxis, 0.0f);
        }
        CTRLSetQuat(&draw->control, q.x, q.y, q.z, q.w);
    }
}

// .text:0x000D1280 size:0x19C mapped:0x80710314
void fn_3_D1280(StaC2Draw* draw) {
    Vec mid;
    Vec diff;
    Vec pos;
    f32 dist;

    if (g_GameLogic.gameStatus == 1 || g_GameLogic.gameStatus == 0) {
        draw->control.type = 0;
    }
    fn_3_D141C(draw);
    PSVECAdd(draw->to->_0C, draw->from->_0C, &mid);
    PSVECScale(&mid, 0.5f, &mid);
    if (g_GameLogic.gameStatus == 2 && g_GameLogic.bOD_framesInLiveBallScene >= 0) {
        PSVECSubtract(&mid, &draw->_A0, &diff);
        dist = PSVECMag(&diff);
        if (draw->counter + 1 < 256) {
            draw->counter++;
        }
        if (dist >= 0.3f && draw->counter > 10) {
            memcpy(&pos, &draw->_A0, sizeof(Vec));
            pos.y *= -1.0f;
            fn_3_8BBC4(lbl_3_data_81DC[g_d_GameSettings.StadiumID] + 6, &pos, NULL, 14);
            draw->counter = 0;
        }
    }
    PSVECScale(&mid, 1.0f, &draw->_A0);
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetScale(&draw->control, 0.75f, 0.75f, 0.75f);
}

// .text:0x000D127C size:0x4 mapped:0x80710310
void fn_3_D127C(StaC2Draw* draw) {
    return;
}

// .text:0x000D1110 size:0x16C mapped:0x807101A4
void fn_3_D1110(StaC2Draw* draw) {
    fn_3_D1004(draw, lbl_3_data_18364[draw->_9C].pos.x, lbl_3_data_18364[draw->_9C].pos.y,
               lbl_3_data_18364[draw->_9C].pos.z, lbl_3_data_18364[draw->_9C]._10, 0.0f);
    draw->_C8 = lbl_3_data_18364[draw->_9C].pos.y;
    draw->_BC = 0.0f;
    draw->_C4 = 0.0f;
    draw->_D1 = 0;
}

static const Vec lbl_3_rodata_25EC = { 1.0f, 0.0f, 0.0f };

// .text:0x000D1004 size:0x10C mapped:0x80710098
void fn_3_D1004(StaC2Draw* draw, f32 x, f32 y, f32 z, f32 rotY, f32 tilt) {
    StaC2Bone* bone = draw->_74->_00->_18[3];
    Vec axis = { 0.0f, 1.0f, 0.0f };
    Quaternion q;

    draw->_A0.x = x;
    draw->_A0.y = y;
    draw->_A0.z = z;
    draw->_C0 = tilt;
    draw->control.type = 0;
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, rotY, 0.0f);
    C_QUATRotAxisRad(&q, &axis, 0.017453292f * draw->_C0);
    PSQUATMultiply(&q, &draw->_AC, &q);
    PSQUATNormalize(&q, &q);
    CTRLSetQuat(&bone->control, q.x, q.y, q.z, q.w);
}

// .text:0x000D0918 size:0x6EC mapped:0x8070F9AC
void fn_3_D0918(void* arg) {
    StaC2Draw* draw = arg;
    StaC2Bone* bone = draw->_74->_00->_18[3];
    Vec ball;
    Vec diff;
    Vec axis = { 0.0f, 1.0f, 0.0f };
    Quaternion q;
    f32 dist;

    draw->_C4 += 0.03;
    if (draw->_C4 >= 6.2831855f) {
        draw->_C4 = 0.0f;
    }
    draw->_A0.y = 0.5 * sinf_kludge(draw->_C4) + draw->_C8;
    if (g_GameLogic.gameStatus != 2) {
        if (draw->_D1 != 0) {
            if (draw->_D1 == 2) {
                fn_3_65F4();
                lbl_3_common_bss_350E4._6B = 0;
                lbl_3_bss_A030 = 0.0f;
                stopVoice(&lbl_3_data_182C0);
            }
            draw->_D1 = 0;
        }
        if (lbl_3_data_182C0 != -1) {
            stopVoice(&lbl_3_data_182C0);
        }
    }
    switch (draw->_D1) {
    case 0:
        ball.x = g_Ball.AtBat_Contact_BallPos.x;
        ball.y = g_Ball.AtBat_Contact_BallPos.y;
        ball.z = g_Ball.AtBat_Contact_BallPos.z;
        PSVECSubtract(&ball, &draw->_A0, &diff);
        diff.y = 0.0f;
        if (!(g_Ball.currentStarSwing2 == 3 | g_Ball.currentStarSwing2 == 4 | g_Ball.currentStarSwing2 == 11 |
              g_Ball.currentStarSwing2 == 12) &&
            PSVECMag(&diff) < 5.0f && ball.y > 5.5 &&
            ball.y < 10.0f && g_Ball.AtBat_ContactResult < 2) {
            draw->_D1 = 1;
            // the target stores the direction twice
            draw->_D0 = draw->_D0 = fn_3_B7F70(2) * -2 + 1;
            draw->_BC = lbl_3_data_18364[draw->_9C]._30;
        }
        break;
    case 1:
        draw->_C0 += draw->_D0 * draw->_BC;
        ball.x = g_Ball.AtBat_Contact_BallPos.x;
        ball.y = 0.0f;
        ball.z = g_Ball.AtBat_Contact_BallPos.z;
        PSVECSubtract(&ball, &draw->_A0, &diff);
        diff.y = 0.0f;
        dist = PSVECMag(&diff);
        if (dist < 5.0f) {
            PSVECNormalize(&diff, &diff);
            PSVECScale(&diff, 5.0f, &diff);
            g_Ball.AtBat_Contact_BallPos.x = draw->_A0.x + diff.x;
            g_Ball.AtBat_Contact_BallPos.z = draw->_A0.z + diff.z;
            draw->_D1 = 2;
            fn_3_6620();
            lbl_3_common_bss_350E4._6B = 1;
            draw->_CCf = fn_3_D0854(draw);
            if (draw->_CCf < 0.0f) {
                draw->_CCf = 360.0 + draw->_CCf;
            }
            lbl_3_data_182C0 = playStadiumSound(1);
        } else {
            ball.x = g_Ball.pastCoordinates[0].x;
            ball.y = 0.0f;
            ball.z = g_Ball.pastCoordinates[0].z;
            PSVECSubtract(&ball, &draw->_A0, &diff);
            diff.y = 0.0f;
            if (dist > PSVECMag(&diff)) {
                draw->_D1 = 3;
            }
        }
        break;
    case 2:
        draw->_C0 += draw->_D0 * draw->_BC;
        fn_3_D0534(draw);
        break;
    case 3:
        draw->_BC -= lbl_3_data_18364[draw->_9C]._30 / 150.0f;
        draw->_C0 += draw->_D0 * draw->_BC;
        if (draw->_BC <= 0.0f) {
            draw->_D1 = 0;
        }
        break;
    }
    C_QUATRotAxisRad(&q, &axis, 0.017453292f * draw->_C0);
    PSQUATMultiply(&draw->_AC, &q, &q);
    PSQUATNormalize(&q, &q);
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetQuat(&bone->control, q.x, q.y, q.z, q.w);
}

// .text:0x000D0854 size:0xC4 mapped:0x8070F8E8
f32 fn_3_D0854(StaC2Draw* draw) {
    f32 base;
    f32 range;

    if (draw->_D0 > 0) {
        base = lbl_3_data_18364[draw->_9C]._20;
        range = lbl_3_data_18364[draw->_9C]._24;
    } else {
        base = lbl_3_data_18364[draw->_9C]._28;
        range = lbl_3_data_18364[draw->_9C]._2C;
    }
    return base + range * (fn_3_B7F70(1000) / 1000.0);
}

// .text:0x000D0534 size:0x320 mapped:0x8070F5C8
void fn_3_D0534(StaC2Draw* draw) {
    Mtx m;
    Vec ball;
    Vec diff;
    Vec b;
    Vec a;
    Vec rel;
    Vec dir;
    f32 limit;
    f32 mag;
    f32 x;
    f32 z;

    lbl_3_bss_A030 += draw->_BC;
    ball.x = g_Ball.AtBat_Contact_BallPos.x;
    ball.y = g_Ball.AtBat_Contact_BallPos.y;
    ball.z = g_Ball.AtBat_Contact_BallPos.z;
    PSVECSubtract(&ball, &draw->_A0, &diff);
    diff.y = 0.0f;
    rel = diff;
    PSMTXRotRad(m, 'Y', 0.017453292f * (draw->_D0 * draw->_BC));
    PSMTXMultVec(m, &diff, &diff);
    if (lbl_3_bss_A030 / 360.0f >= 1.0f) {
        b.y = a.y = 0.0f;
        if (draw->_D0 > 0) {
            b.x = rel.z;
            b.z = -rel.x;
        } else {
            b.x = -rel.z;
            b.z = rel.x;
        }
        if (draw->_D0 > 0) {
            a.x = diff.z;
            a.z = -diff.x;
        } else {
            a.x = -diff.z;
            a.z = diff.x;
        }
        PSVECNormalize(&b, &b);
        PSVECNormalize(&a, &a);
        limit = acosf_kludge(PSVECDotProduct(&b, &a));
        dir.x = sinf_kludge(0.017453292f * draw->_CCf);
        dir.y = 0.0f;
        dir.z = cosf_kludge(0.017453292f * draw->_CCf);
        if (acosf_kludge(PSVECDotProduct(&b, &dir)) <= limit) {
            PSVECSubtract(&diff, &rel, &diff);
            mag = PSVECMag(&diff);
            g_Ball.physicsSubstruct.velocity.x = dir.x * mag;
            g_Ball.physicsSubstruct.velocity.y = 0.0f;
            g_Ball.physicsSubstruct.velocity.z = dir.z * mag;
            draw->_D1 = 3;
            fn_3_65F4();
            lbl_3_common_bss_350E4._6B = 0;
            lbl_3_bss_A030 = 0.0f;
            stopVoice(&lbl_3_data_182C0);
            lbl_3_data_182C0 = -1;
            return;
        }
    }
    z = diff.z + draw->_A0.z;
    x = diff.x + draw->_A0.x;
    g_Ball.AtBat_Contact_BallPos.y = ball.y;
    g_Ball.AtBat_Contact_BallPos.x = x;
    g_Ball.AtBat_Contact_BallPos.z = z;
}

// .text:0x000D052C size:0x8 mapped:0x8070F5C0
s32 fn_3_D052C(void) {
    return 0;
}

// .text:0x000D0528 size:0x4 mapped:0x8070F5BC
void fn_3_D0528(void) {
    return;
}

// .text:0x000D0490 size:0x98 mapped:0x8070F524
void fn_3_D0490(void) {
    s32 idx = (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0) + 2;

    lbl_3_bss_A898[idx] = 1;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + idx]._00->_48.x = g_Ball.AtBat_Contact_BallPos.x;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + idx]._00->_48.y = -g_Ball.AtBat_Contact_BallPos.y;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + idx]._00->_48.z = g_Ball.AtBat_Contact_BallPos.z;
}

// .text:0x000D0284 size:0x20C mapped:0x8070F318
void fn_3_D0284(void* arg) {
    StaC2Draw* draw = arg;
    u8 state = draw->parent->_D1;
    f32 angle;
    s32 alpha;

    if (state == 0) {
        if (draw->_90_7) {
            draw->_90_7 = 0;
        }
        if (draw->_92 != 255) {
            draw->_92 = 255;
        }
        if (draw->radius != 1.0) {
            draw->radius = 1.0f;
        }
    } else {
        if (!draw->_90_7) {
            draw->_90_7 = 1;
        }
        CTRLSetRotation(&draw->control, 0.0f, draw->parent->_C0, 0.0f);
        angle = 0.017453292f * (rand() % 360);
        draw->offset.x = draw->radius * cosf_kludge(angle);
        draw->offset.z = draw->radius * sinf_kludge(angle);
        CTRLSetTranslation(&draw->control, draw->pos.x + draw->offset.x, 0.0f, draw->pos.z + draw->offset.z);
        if (state == 3) {
            alpha = draw->_92;
            alpha -= 1.7f;
            if (alpha < 0) {
                alpha = 0;
            }
            draw->_92 = alpha;
            draw->radius -= 1.0 / 150.0;
            if (draw->radius < 0.0f) {
                draw->radius = 0.0f;
            }
        }
    }
}

// .text:0x000D0280 size:0x4 mapped:0x8070F314
void fn_3_D0280(void) {
    return;
}

// .text:0x000D00D0 size:0x1B0 mapped:0x8070F164
void fn_3_D00D0(void* arg) {
    StaC2Draw* draw = arg;
    Vec pos;
    StaC2Draw* follow = draw->follow;
    u8 state = draw->host->_D1;

    if (state == 0) {
        if (draw->_90_7) {
            draw->_90_7 = 0;
        }
        if (draw->_92 != 255) {
            draw->_92 = 255;
        }
        if (draw->emitter != NULL) {
            fn_80033964(draw->emitter);
            draw->emitter = NULL;
        }
    } else {
        if (!draw->_90_7) {
            draw->_90_7 = 1;
        }
        if (draw->emitter == NULL) {
            draw->emitter = fn_80033A24(fn_3_CFB44, 128, 0, 30, 0, 1);
            if (draw->emitter != NULL) {
                fn_3_CFD58(draw);
            }
        }
        CTRLSetRotation(&draw->control, 0.0f, draw->host->_C0, 0.0f);
        if (state == 3) {
            draw->_92 = draw->_92 - 1.7f;
            if (draw->_92 > 253.3f) {
                draw->_92 = 0;
            }
        }
    }
    CTRLGetTranslation(&follow->control, &pos.x, &pos.y, &pos.z);
    CTRLSetTranslation(&draw->control, pos.x, pos.y, pos.z);
}

// .text:0x000D00CC size:0x4 mapped:0x8070F160
void fn_3_D00CC(void) {
    return;
}

// .text:0x000CFD58 size:0x374 mapped:0x8070EDEC
void fn_3_CFD58(StaC2Draw* draw) {
    StaC2Emitter* emitter = draw->emitter;
    StaC2Particle* p = emitter->particles;
    s32 i;
    f32 angle;
    s32 alpha;

    emitter->_20 = (StaC2EmitterOwner*)draw;
    emitter->_10 = lbl_3_bss_ADD0[0];
    for (i = 0; p != NULL; i++, p = p->next) {
        angle = 360.0 * (i % 5) / 5.0;
        angle += -draw->host->_D0 * (i / 5) * 10;
        angle = 0.017453292f * angle;
        p->_1C.x = p->pos.x = 6.0f * cosf_kludge(angle) + draw->host->_A0.x;
        p->_1C.y = p->pos.y = 0.0f;
        p->_1C.z = p->pos.z = 6.0f * sinf_kludge(angle) + draw->host->_A0.z;
        rand();
        p->vel.x = 0.0f;
        p->vel.y = 0.03f;
        p->vel.z = 0.0f;
        p->life = (i / 5 + 1) * 5;
        p->pos.x += p->vel.x * (30 - p->life);
        p->pos.y += p->vel.y * (30 - p->life);
        p->pos.z += p->vel.z * (30 - p->life);
        p->_38 = p->_3C = 3.0 + 3.0 * ((30 - p->life) / 30.0f);
        p->color[0] = p->color[1] = p->color[2] = 255;
        alpha = 255.0f + -255.0f * ((30 - p->life) / 30.0f);
        if (alpha < 0) {
            alpha = 0;
        }
        p->color[3] = alpha;
        p->delay = 0;
        p->_4D = 9;
        p->_4E = 0;
    }
}

// .text:0x000CFB44 size:0x214 mapped:0x8070EBD8
BOOL fn_3_CFB44(StaC2Emitter* emitter) {
    StaC2Particle* p = emitter->particles;
    StaC2EmitterOwner* owner = emitter->_20;
    s32 alpha;

    fn_80033620(emitter);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    do {
        if (p->delay <= 0 && p->life != 0) {
            fn_8003403C(p->_38, p->_3C);
            fn_80033CC8(p, emitter->_10);
            p->_38 += 0.1;
            if (p->_38 < 0.0f) {
                p->_38 = 0.0f;
            }
            p->_3C += 0.1;
            if (p->_3C < 0.0f) {
                p->_3C = 0.0f;
            }
            alpha = p->color[3];
            alpha -= 8;
            if (alpha < 0) {
                alpha = 0;
            }
            p->color[3] = alpha;
            p->pos.x += p->vel.x;
            p->pos.y -= p->vel.y;
            p->pos.z += p->vel.z;
            p->life--;
        }
        p->delay--;
        if (p->life == 0) {
            fn_3_CFAB4(p, emitter);
        }
        p = p->next;
    } while (p != NULL);
    if (owner->_A0->_D1 == 0) {
        owner->_A8 = NULL;
        return TRUE;
    }
    return FALSE;
}

// .text:0x000CFAB4 size:0x90 mapped:0x8070EB48
void fn_3_CFAB4(StaC2Particle* particle, StaC2Emitter* emitter) {
    StaC2EmitterSrc* src = emitter->_20->_A4;

    particle->pos.x = particle->_1C.x;
    particle->pos.y = particle->_1C.y;
    particle->pos.z = particle->_1C.z;
    particle->_38 = particle->_3C = 3.0 * src->_BC;
    particle->color[0] = particle->color[1] = particle->color[2] = 255;
    particle->color[3] = 255.0 * src->_BC;
    particle->life = 30;
    particle->delay = 0;
}

// .text:0x000CFA8C size:0x28 mapped:0x8070EB20
void fn_3_CFA8C(StaC2Draw* draw) {
    AnimateActorBones(draw->_74->_00);
}

// .text:0x000CFA88 size:0x4 mapped:0x8070EB1C
void fn_3_CFA88(StaC2Draw* draw) {
    return;
}

// .text:0x000CF930 size:0x158 mapped:0x8070E9C4
void fn_3_CF930(StaC2Draw* draw) {
    StaC2Anim* anim = draw->_8C;
    u16 length;
    f32 speed;
    f32 step;

    if (anim != NULL) {
        length = anim->length;
        speed = anim->speed;
        if (anim->frame == length) {
            CTRLSetTranslation(&draw->control, lbl_3_data_18730[draw->_9C].pos.x, 5.0f,
                               lbl_3_data_18730[draw->_9C].pos.z);
            draw->_8C = NULL;
            draw->_90_7 = 0;
        }
        step = 255.0f / (length / speed);
        if (draw->_92 <= step) {
            draw->_92 = 0;
        } else {
            draw->_92 -= step;
        }
    }
    if (draw->link != NULL && draw->link->_08 == 0) {
        draw->link = NULL;
    }
}

// .text:0x000CF92C size:0x4 mapped:0x8070E9C0
void fn_3_CF92C(void) {
    return;
}

// .text:0x000CF72C size:0x200 mapped:0x8070E7C0
void fn_3_CF72C(s32 idx) {
    StaC2Draw* draw = &lbl_3_common_bss_350E4._00[idx];
    Vec cpos;
    Vec ball;

    if (g_Ball.AtBat_ContactResult < 2 && draw->hit != 1) {
        if (gameInitOptions.starSkillsSetting != 0) {
            CTRLGetTranslation(&draw->control, &cpos.x, &cpos.y, &cpos.z);
            fn_3_CB7E8(cpos.x, cpos.y - 5.0f, cpos.z);
            draw->hit = 1;
        }
        if (draw->smoke != NULL) {
            fn_80033964(draw->smoke);
            draw->smoke = NULL;
        }
        draw->smoke = fn_80033A24(fn_3_CEFA8, 128, 0, 30, 1, 0);
        if (draw->smoke != NULL) {
            ball.x = g_Ball.AtBat_Contact_BallPos.x;
            ball.y = g_Ball.AtBat_Contact_BallPos.y;
            ball.z = g_Ball.AtBat_Contact_BallPos.z;
            fn_3_CF278(draw, ball);
        }
        draw->_8C = &lbl_3_bss_A034[draw->_9C];
        fn_80025EEC(draw->_8C, 0, 0);
        draw->_8C->_1A = 1;
        draw->_8C->_58 = -1;
        playStadiumSound(0);
    }
}

// .text:0x000CF278 size:0x4B4 mapped:0x8070E30C
void fn_3_CF278(StaC2Draw* draw, Vec pos) {
    StaC2Emitter* emitter = draw->smoke;
    StaC2Particle* p = emitter->particles;
    u32 j;
    u32 i;
    f32 angle;
    f32 c;

    emitter->_10 = lbl_3_bss_ADD0[0];
    emitter->_18 = 100;
    emitter->_20 = (StaC2EmitterOwner*)draw;
    i = 0;
    j = 0;
    for (; p != NULL; i++, p = p->next) {
        if (i < 10) {
            p->_38 = p->_3C = 0.1f;
            angle = 0.017453292f * (rand() % 360);
            p->vel.x = 0.01 * cosf_kludge(angle);
            p->vel.z = 0.01 * sinf_kludge(angle);
            p->vel.y = -0.01f;
            p->pos.x = pos.x + (rand() % 200 - 100) / 100.0f;
            p->pos.y = -pos.y;
            p->pos.z = pos.z + (rand() % 200 - 100) / 100.0f;
            p->delay = 0;
            p->color[0] = p->color[1] = p->color[2] = 255;
            p->color[3] = 0;
            p->duration = 0;
            p->life = 30;
        } else {
            p->_38 = p->_3C = 0.1f;
            angle = 0.017453292f * (18.0f * j + rand() % 33 - 16.0f);
            p->vel.x = 0.02 * cosf_kludge(angle);
            p->vel.z = 0.02 * sinf_kludge(angle);
            p->vel.y = -0.01f;
            c = cosf_kludge(angle);
            c = 3.0 * c + (rand() % 100 - 50) / 100.0f;
            p->pos.x = c + lbl_3_data_18730[draw->_9C].pos.x;
            p->pos.y = -lbl_3_data_18730[draw->_9C].pos.y;
            c = sinf_kludge(angle);
            c = 3.0 * c + (rand() % 100 - 50) / 100.0f;
            p->pos.z = c + lbl_3_data_18730[draw->_9C].pos.z;
            p->delay = 15;
            p->color[0] = p->color[1] = p->color[2] = 255;
            p->color[3] = 0;
            p->duration = 1;
            p->life = 45;
            j++;
        }
        p->_4D = 9;
        p->_4E = 0;
    }
}

// .text:0x000CEFA8 size:0x2D0 mapped:0x8070E03C
BOOL fn_3_CEFA8(StaC2Emitter* emitter) {
    StaC2Particle* p = emitter->particles;

    fn_80033620(emitter);
    do {
        if (p->delay <= 0 && p->life != 0) {
            if (p->duration == 0) {
                fn_3_CEE5C(p, emitter->_10);
            } else {
                fn_3_CED40(p, emitter->_10);
            }
            p->life -= (lbl_80366158._28 == 0);
        }
        p->delay -= (lbl_80366158._28 == 0);
        p = p->next;
    } while (p != NULL);
    emitter->_18 -= (lbl_80366158._28 == 0);
    if (emitter->_18 == 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000CEE5C size:0x14C mapped:0x8070DEF0
void fn_3_CEE5C(StaC2Particle* p, void* texture) {
    fn_8003403C(p->_38, p->_3C);
    fn_80033CC8(p, texture);
    if (lbl_80366158._28 == 0) {
        if (-p->delay < 5) {
            p->_38 += 0.38;
            p->_3C += 0.38;
            p->color[3] += 34.0;
        } else {
            p->color[3] += -6.8;
        }
        p->pos.x += p->vel.x;
        p->pos.y += p->vel.y;
        p->pos.z += p->vel.z;
    }
}

// .text:0x000CED40 size:0x11C mapped:0x8070DDD4
void fn_3_CED40(StaC2Particle* p, void* texture) {
    fn_8003403C(p->_38, p->_3C);
    fn_80033CC8(p, texture);
    if (lbl_80366158._28 == 0) {
        if (-p->delay < 5) {
            p->_38 += 0.38;
            p->_3C += 0.38;
            p->color[3] += 34.0;
        } else {
            p->color[3] -= 4;
        }
        p->pos.x += p->vel.x;
        p->pos.y += p->vel.y;
        p->pos.z += p->vel.z;
    }
}

// .text:0x000CED3C size:0x4 mapped:0x8070DDD0
void fn_3_CED3C(void) {
    return;
}

// .text:0x000CED38 size:0x4 mapped:0x8070DDCC
void fn_3_CED38(void) {
    return;
}

// .text:0x000CED34 size:0x4 mapped:0x8070DDC8
void fn_3_CED34(void) {
    return;
}

// .text:0x000CED30 size:0x4 mapped:0x8070DDC4
void fn_3_CED30(void) {
    return;
}

// .text:0x000CEC98 size:0x98 mapped:0x8070DD2C
void fn_3_CEC98(void) {
    s32 idx = (g_Ball.inAirOrBefore2ndBounceOrLowBallEnergy != 0) + 8;

    lbl_3_bss_A898[idx] = 1;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + idx]._00->_48.x = g_Ball.AtBat_Contact_BallPos.x;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + idx]._00->_48.y = -g_Ball.AtBat_Contact_BallPos.y;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + idx]._00->_48.z = g_Ball.AtBat_Contact_BallPos.z;
}

// .text:0x000CEBBC size:0xDC mapped:0x8070DC50
void fn_3_CEBBC(Vec* pos, s32 i) {
    s16 x;
    s16 y;

    fn_800528C0(pos->x, pos->y, pos->z, &x, &y);
    lbl_80371C30[lbl_3_bss_A8A4->_14 + i]._00->_48.x = x;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + i]._00->_48.y = y;
    lbl_80371C30[lbl_3_bss_A8A4->_14 + i]._00->_48.z = 0.0f;
}

// .text:0x000CE954 size:0x268 mapped:0x8070D9E8
void fn_3_CE954(void) {
    StaC2Task* task = lbl_803CC1B8;
    s32 i;

    for (i = 0; i < 10; i++) {
        switch (lbl_3_bss_A898[i]) {
        case 1:
            fn_3_CEBBC(&lbl_3_bss_A820[i], i);
            lbl_80371C30[task->_14 + i]._00->_5C = 0;
            lbl_80371C30[task->_14 + i]._00->_54 |= 2;
            lbl_3_bss_A898[i] = 2;
            break;
        case 2:
            fn_3_CEBBC(&lbl_3_bss_A820[i], i);
            if (isSpriteDone(task, i)) {
                lbl_80371C30[task->_14 + i]._00->_54 &= ~2;
                lbl_3_bss_A898[i] = 0;
            }
            break;
        }
    }
    if (lbl_3_bss_A81C) {
        fn_800B0A14_removeQueue();
        fn_80034CEC(lbl_3_bss_A8A4);
        lbl_3_bss_A81C = 0;
    }
}

// .text:0x000CE8E4 size:0x70 mapped:0x8070D978
void fn_3_CE8E4(void) {
    StaC2Spawner* spawner;
    u32 i;

    for (i = 0; i < 4; i++) {
        spawner = (StaC2Spawner*)fn_80033A24((BOOL (*)(StaC2Emitter*))fn_3_CDFA4, 128, 0, 21, 1, 0);
        if (spawner != NULL) {
            fn_3_CE56C(spawner, i);
        }
    }
}

// .text:0x000CE56C size:0x378 mapped:0x8070D600
// The angle and life written as separate statements make this count as larger to MWCC's
// auto-inline measure, so fn_3_CE8E4 calls it as the target does.
void fn_3_CE56C(StaC2Spawner* spawner, u8 idx) {
    StaC2Particle* p = spawner->particles;
    s32 i;
    f32 angle;
    s32 life;

    spawner->_10 = lbl_3_bss_ADD0[0];
    spawner->pos = lbl_3_rodata_24A0[idx];
    spawner->idx = idx;
    spawner->_25 = 1;
    for (i = 0; p != NULL; i++, p = p->next) {
        angle = rand() % 360;
        angle = 0.017453292f * angle;
        p->vel.x = 0.01 * cosf_kludge(angle);
        p->vel.z = 0.01 * sinf_kludge(angle);
        p->vel.y = 0.12f;
        p->delay = i * 4;
        p->grow = 0.5f;
        p->grow += (u32)rand() % 2500 / 1000.0;
        p->_38 = 2.0 * p->grow;
        p->_3C = 6.0 * p->grow;
        p->growScale = rand() % 101 / 100.0;
        p->pos.x = spawner->pos.x;
        p->pos.y = spawner->pos.y;
        p->pos.z = spawner->pos.z;
        p->color[3] = p->alpha = 255.0f;
        life = rand() % 24 + 72;
        p->life = life;
        p->duration = life;
        p->_4D = 21;
        p->_4E = 0;
        p->_4C = i;
    }
}

// .text:0x000CDFA4 size:0x5C8 mapped:0x8070D038
BOOL fn_3_CDFA4(StaC2Spawner* spawner) {
    StaC2Particle* p = spawner->particles;
    Vec pos;

    if (g_GameLogic.gameStatus >= 27 && g_GameLogic.gameStatus <= 33) {
        return FALSE;
    }
    if (g_GameLogic.gameStatus == 2 || g_GameLogic.gameStatus == 1) {
        pos = spawner->pos;
        if (!fn_3_CD968(&pos, 6.0f, 4.0f)) {
            return FALSE;
        }
    }
    fn_80033620((StaC2Emitter*)spawner);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    do {
        if (p->delay <= 0 && p->life != 0) {
            if (p->_4C % 3 == 0) {
                GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
                lbl_3_bss_A01C = (u8*)lbl_3_rodata_249C;
            } else {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
                lbl_3_bss_A01C = (u8*)lbl_3_rodata_2498;
            }
            fn_8003403C(p->_38, p->_3C);
            fn_80033CC8(p, spawner->_10);
            if (fn_8005268C() == 0) {
                fn_3_CDD90(p);
            }
        }
        p->delay -= fn_8005268C() == 0;
        if (p->life == 0) {
            fn_3_CDB48(p, spawner);
        }
        p = p->next;
    } while (p != NULL);
    spawner->_25 = 1;
    return FALSE;
}

// .text:0x000CDD90 size:0x214 mapped:0x8070CE24
void fn_3_CDD90(StaC2Particle* p) {
    p->_38 += p->growScale * (4.0 * p->grow / p->duration);
    p->_3C += p->growScale * (-2.0 * p->grow / p->duration);
    p->alpha += -255.0f / p->duration;
    if (p->alpha < 0.0f) {
        p->alpha = 0.0f;
    }
    p->color[3] = p->alpha;
    p->color[0] = lbl_3_bss_A01C[0] * (p->color[3] / 255.0);
    p->color[1] = lbl_3_bss_A01C[1] * (p->color[3] / 255.0);
    p->color[2] = lbl_3_bss_A01C[2] * (p->color[3] / 255.0);
    p->pos.x += p->vel.x;
    p->pos.y -= p->vel.y;
    p->pos.z += p->vel.z;
    p->life--;
}

// .text:0x000CDB48 size:0x248 mapped:0x8070CBDC
void fn_3_CDB48(StaC2Particle* p, StaC2Spawner* spawner) {
    f32 angle = 0.017453292f * (rand() % 360);

    p->vel.x = 0.01 * cosf_kludge(angle);
    p->vel.z = 0.01 * sinf_kludge(angle);
    p->vel.y = 0.12f;
    p->grow = 0.5f;
    p->grow += (u32)rand() % 2500 / 1000.0;
    p->_38 = 2.0 * p->grow;
    p->_3C = 6.0 * p->grow;
    p->growScale = rand() % 101 / 100.0;
    p->duration = p->life = rand() % 24 + 72;
    p->pos.x = spawner->pos.x;
    p->pos.y = spawner->pos.y;
    p->pos.z = spawner->pos.z;
    p->color[3] = p->alpha = 255.0f;
    p->life = p->duration;
    p->delay = 0;
}

// .text:0x000CD968 size:0x1E0 mapped:0x8070C9FC
u8 fn_3_CD968(Vec* __restrict pos, f32 width, f32 height) {
    Vec out;
    Vec corners[4];
    camera_803c639c_s* camera;
    u32 i;
    u8 code;
    u8 all = 0;
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;
    Vec extent;
    Vec center;
    f32 half;
    f32 scale;
    f32 x;
    f32 halfWidth;
    f32 halfHeight;

    camera = fn_80052734(fn_8005268C());
    PSMTXMultVec(camera->view, pos, pos);
    if (pos->z > -1.0f || pos->z < -512.0f) {
        return FALSE;
    }

    // Keep the center and half extents separate so MWCC schedules the depth writes first.
    half = 0.5f;
    scale = (f32)half;
    halfHeight = height * scale;
    extent.y = halfHeight;
    x = pos->x;
    center.x = x;
    center.y = pos->y;
    stadiumDepthCorners(corners)[3].z = pos->z;
    stadiumDepthCorners(corners)[2].z = pos->z;
    halfWidth = width * scale;
    extent.x = halfWidth;
    corners[0].z = corners[1].z = pos->z;
    bottom = center.y - extent.y;
    left = center.x - extent.x;
    right = center.x + extent.x;
    top = center.y + extent.y;
    corners[0].x = corners[3].x = left;
    corners[1].x = corners[2].x = right;
    corners[0].y = corners[1].y = bottom;
    corners[3].y = corners[2].y = top;

    for (i = 0; i < 4; i++) {
        PSMTX44MultVec(camera->proj, &corners[i], &out);
        code = out.x < -1.0f;
        code |= (out.x > 1.0f) << 1;
        code |= (out.y < -1.0f) << 2;
        code |= (out.y > 1.0f) << 3;
        if (code == 0) {
            return TRUE;
        }
        all &= code;
    }
    if ((all & 3U) == 1 || (all & 3U) == 2) {
        return FALSE;
    }
    if ((all & 0xCU) == 4 || (all & 0xCU) == 8) {
        return FALSE;
    }
    return TRUE;
}

// .text:0x000CD958 size:0x10 mapped:0x8070C9EC
void fn_3_CD958(void) {
    lbl_3_bss_A81C = 1;
}

// .text:0x000CCC24 size:0xD34 mapped:0x8070BCB8
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void fn_3_CCC24(void** files, s32* indices) {
    struct {
        StaC2Place20* place;
        StaC2Draw* head;
    } info;
    StaC2Draw* draw;
    StaC2Draw* first;
    u32 i;
    u32 n;
    u32 j;
    u32 total;
    u32 placeModel;
    u32 count;
    u8 end = FALSE;
    u32 springModel;
    StaC2Draw* active;
    s16 initialValue;
    u32 k;

    info.place = lbl_3_data_185D0;
    for (n = 0; n < 10; n++) {
        if (info.place[n].type == 13) {
            break;
        }
    }
    total = n + 5;
    lbl_3_common_bss_350E4._6D = total;
    lbl_8036E548._6C = ActorObjectInitTable(total);
    j = 0;
    fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[1]], NULL, 0);
    j++;
    for (i = 0; i < 3; i++, j++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[3]], NULL, 0);
        fn_3_B97DC(&lbl_8036E548._6C->models[j], files[indices[3] + 2]);
    }
    springModel = j;
    fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[4]], NULL, 0);
    j++;
    placeModel = j;
    for (i = 0; i < n; j++, i++) {
        fn_800BDC88(lbl_8036E548._6C, j, j, files[indices[8]], NULL, 0);
        fn_3_B97DC(&lbl_8036E548._6C->models[j], files[indices[8] + 2]);
    }
    for (i = 0; i < total; i++) {
        fn_800BD548(&lbl_8036E548._6C->models[i], 4, lbl_3_common_bss_350E4._20, lbl_3_common_bss_350E4._24,
                    lbl_3_common_bss_350E4._28, lbl_3_common_bss_350E4._2C);
    }
    if (files[indices[15]] != NULL && files[indices[17]] != NULL) {
        fn_80025DDC(files[indices[15]]);
        fn_80025C58(files[indices[15]], &lbl_8036E548._6C->models[0]);
        lbl_3_bss_A764[0].file = files[indices[17]];
        fn_80025FFC(files[indices[15]], &lbl_3_bss_A764[0]);
        fn_80025EEC(&lbl_3_bss_A764[0], 0, 1);
    }
    fn_80035750(files[indices[25]], files[indices[24]], 5);
    lbl_3_bss_A8A4 = fn_800B0A5C_insertQueue(fn_3_CE954, 2);
    fn_80034E20(lbl_3_bss_A8A4, lbl_3_data_10D3C);
    fn_3_D511C();

    lbl_3_common_bss_350E4._30 = 67;
    lbl_3_common_bss_350E4._00 = _OSAllocFromHeap(32, 67 * sizeof(StaC2Draw));
    lbl_3_common_bss_350E4._04 = _OSAllocFromHeap(32, 67 * sizeof(StaC2Draw));
    memset(first = lbl_3_common_bss_350E4._00, 0, 10452);
    draw = (StaC2Draw*)&first->control;
    lbl_3_bss_A02C = 0;
    first->springs = lbl_3_bss_A8D0;
    first->_74 = &lbl_8036E548._6C->models[0];
    first->_78 = files[indices[13]];
    first->_7C = fn_3_CBC18;
    first->_80 = NULL;
    first->_90_6 = 0;
    first->_90_5 = 1;
    first->_9C = 0;
    first->_92 = 0xFF;
    first->_84 = fn_3_CBA9C;
    first->_8C = &lbl_3_bss_A764[0];
    first->_94 = 0;
    first->_96 = -1;
    first->_98 = 1;
    fn_3_CC5C4(draw);
    first->control.type = 0;
    first->_CA = 0xFF;
    lbl_3_bss_A02D++;
    draw = first + 1;
    count = 1;

    for (i = 0; i < 3; i++) {
        first = lbl_3_common_bss_350E4._00;
        active = (StaC2Draw*)&draw->control;
        draw->type = 1;
        draw->_74 = &lbl_8036E548._6C->models[i + 1];
        draw->_78 = NULL;
        draw->_7C = fn_3_D1848;
        draw->_80 = NULL;
        draw->_90_7 = 0;
        draw->_90_6 = 0;
        draw->speed = draw->_74->_54;
        draw->_90_5 = 0;
        active->control.type = 0;
        info.head = first;
        CTRLSetScale(&active->control, 0.75f, 0.75f, 0.75f);
        draw->_92 = 0xFF;
        draw->_84 = fn_3_D173C;
        draw->_8C = NULL;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        draw->trigger = &info.head->_CA;
        draw->_9C = i;
        draw->wait = i % 3 * 30;
        draw->_AD = 0;
        draw++;
        count++;
    }

    for (i = 0; i < 3; i++) {
        draw->from = &lbl_3_bss_A8D0[i];
        draw->to = &lbl_3_bss_A8D0[i + 1];
        draw->type = 2;
        draw->_74 = &lbl_8036E548._6C->models[springModel];
        draw->_78 = NULL;
        draw->_7C = fn_3_D1280;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = 0;
        draw->_90_5 = 1;
        draw->control.type = 0;
        memset(&draw->_A0, 0, sizeof(Vec));
        draw->_92 = 0xFF;
        draw->_84 = fn_3_D127C;
        draw->_8C = NULL;
        draw->_94 = 0;
        draw->_96 = initialValue = -1;
        draw->_98 = -initialValue;
        draw->_9C = i;
        draw++;
        count++;
    }

    for (i = 0; i < 10; info.place++, draw++) {
        if (info.place->type == 13) {
            end = TRUE;
        }
        if (end) {
            for (k = i; k < 11; k++) {
                lbl_3_data_185D0[k].type = 13;
            }
            break;
        }
        active = (StaC2Draw*)&draw->control;
        draw->type = info.place->type;
        draw->phase = i * 30;
        draw->_74 = &lbl_8036E548._6C->models[placeModel + i];
        draw->_78 = NULL;
        draw->_7C = fn_3_CFA8C;
        draw->_80 = NULL;
        draw->_90_7 = 1;
        draw->_90_6 = draw->_90_7 && draw->_78 != NULL;
        active->control.type = 0;
        CTRLSetScale(&active->control, info.place->scale.x, info.place->scale.y, info.place->scale.z);
        CTRLSetTranslation(&active->control, info.place->pos.x, info.place->pos.y, info.place->pos.z);
        CTRLSetRotation(&active->control, 0.0f, -info.place->rotY, 0.0f);
        draw->_90_5 = 0;
        draw->_92 = 0xFF;
        draw->_8C = NULL;
        draw->_84 = fn_3_CFA88;
        draw->_94 = 0;
        draw->_96 = -1;
        draw->_98 = 1;
        i++;
        count++;
        end = FALSE;
    }

#ifdef __MWERKS__
    // Retain the starting index to match MWCC's register allocation in the spring and placement loops.
    {
        u8 firstIndex = lbl_3_bss_A02C;
        (void)firstIndex;
    }
#endif
    if (lbl_3_common_bss_350E4._30 > count) {
        for (i = count; i < lbl_3_common_bss_350E4._30; i++, draw++) {
            draw->type = 0xFF;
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
        }
    }
    lbl_3_common_bss_350E4._48 = NULL;
    fn_3_B97C8(fn_3_CD958);
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x000CC81C size:0x408 mapped:0x8070B8B0
void fn_3_CC81C(void) {
    StaC2Draw* draw = lbl_3_common_bss_350E4._00;
    StaC2Draw* active;
    u32 i;

    for (i = 0; i < lbl_3_common_bss_350E4._30; i++, draw++) {
        active = (StaC2Draw*)&draw->control;
        if (draw->type == 0) {
            fn_3_CC5C4(active);
            break;
        }
    }
    fn_3_CC1D4();
    fn_3_CE8E4();
}

// .text:0x000CC5C4 size:0x258 mapped:0x8070B658
void fn_3_CC5C4(StaC2Draw* draw) {
    draw->_CA = g_Minigame._1B19;
    fn_80025EEC(draw->_8C, 0, 2);
    draw->_CB = draw->_CA;
    draw->_90_7 = 1;
    draw->control.type = 0;
    CTRLSetScale(&draw->control, 0.75f, 0.75f, 0.75f);
    draw->_A0.x = g_Minigame._1AE0;
    draw->_A0.y = g_Minigame._1AE4;
    draw->_A0.z = g_Minigame._1AE8;
    draw->_C0 = shortAngleToRad(g_Minigame._1AF8);
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    fn_3_CC438();
    fn_3_CBF80(draw);
}

// .text:0x000CC438 size:0x18C mapped:0x8070B4CC
void fn_3_CC438(void) {
    lbl_3_bss_A8A8._00 = 1.755f;
    lbl_3_bss_A8A8._04 = 0.5f;
    lbl_3_bss_A8A8._08 = 300.0f;
    lbl_3_bss_A8A8._0C = 20.0f;
    lbl_3_bss_A8A8._10 = 1.5f;
    lbl_3_bss_A8A8._14 = 0.001f;
    lbl_3_bss_A8A8.steps = 8;
    lbl_3_bss_A8A8.dt = 1.0f / lbl_3_bss_A8A8.steps / 60.0f;
    lbl_3_bss_A8A8.dt2 = lbl_3_bss_A8A8.dt * lbl_3_bss_A8A8.dt;
    lbl_3_bss_A8A8._24 = 1.0f / (2.0f * lbl_3_bss_A8A8.dt);
    fn_3_CC354(lbl_3_bss_A8D0);
}

// .text:0x000CC354 size:0xE4 mapped:0x8070B3E8
void fn_3_CC354(StaC2Spring* springs) {
    u32 i;

    if (springs != NULL) {
        for (i = 0; i < 4; i++) {
            if (i == 3) {
                springs[i]._00 = lbl_3_data_188E0;
                springs[i]._08 = 0.504375f;
                springs[i]._3C = 1;
            } else {
                springs[i]._00 = lbl_3_data_188E0;
                springs[i]._08 = 0.504375f;
            }
            springs[i]._04 = 1.0f / springs[i]._00;
            memset(springs[i]._0C, 0, sizeof(springs[i]._0C));
            memset(&springs[i]._24, 0, sizeof(springs[i]._24));
            memset(&springs[i]._30, 0, sizeof(springs[i]._30));
        }
    }
}

// .text:0x000CC1D4 size:0x180 mapped:0x8070B268
void fn_3_CC1D4(void) {
    Mtx m;
    f32 angle;
    Vec offset;
    StaC2Draw* draw;
    u32 start;
    u32 i;
    StaC2Model* model;

    angle = shortAngleToRad(g_Minigame._1AF8);
    PSMTXRotRad(m, 'Y', 0.017453292f * -angle);
    offset.x = 4.5f;
    offset.y = 9.0f;
    offset.z = 0.0f;
    PSMTXMultVec(m, &offset, &offset);
    for (start = 0; start < lbl_3_common_bss_350E4._30; start++) {
        if (lbl_3_common_bss_350E4._00[start].type == 1) {
            break;
        }
    }
    for (i = start; i < start + 3; i++) {
        draw = &lbl_3_common_bss_350E4._00[i];
        CTRLSetTranslation(&draw->control, g_Minigame._1AE0 + offset.x, g_Minigame._1AE4 - offset.y,
                           g_Minigame._1AE8 + offset.z);
        model = draw->_74;
        draw->wait = i % 3 * 30;
        draw->frame = 0.0f;
        model->_5C = draw->frame;
        model->_59 = 1;
        fn_800B4CA0(model->_00, model->_5C);
    }
}

// .text:0x000CBF80 size:0x254 mapped:0x8070B014
void fn_3_CBF80(StaC2Draw* draw) {
    Control control;
    Mtx m;
    Vec offset = lbl_3_rodata_24E8;
    Vec pos;
    u32 i;
    f32 dy;
    f32 dz;

    offset.y = -4.5f;
    control.type = 0;
    CTRLSetRotation(&control, 0.0f, draw->_C0, 0.0f);
    CTRLBuildMatrix(&control, m);
    PSMTXMultVec(m, &offset, &offset);
    offset.y *= -1.0f;
    offset.x += draw->_A0.x;
    offset.y += draw->_A0.y;
    offset.z += draw->_A0.z;
    pos = offset;
    for (i = 4; i != 0; i--) {
        draw->springs[i - 1]._0C[0].x = pos.x;
        draw->springs[i - 1]._0C[0].y = pos.y;
        draw->springs[i - 1]._0C[0].z = pos.z;
        pos.y -= 2.4f;
        if (pos.y - 0.15000000223517418 < 0.0) {
            dy = 0.15000000223517418 - pos.y;
            dz = 2.4f * cosf_kludge(acosf_kludge(dy / 2.4f));
            pos.y = 0.15f;
            pos.z += dz;
        }
    }
    for (i = 0; i < 4; i++) {
        draw->springs[i]._0C[1] = draw->springs[i]._0C[0];
        memset(&draw->springs[i]._24, 0, sizeof(Vec));
        memset(&draw->springs[i]._30, 0, sizeof(Vec));
    }
}

// .text:0x000CBC18 size:0x368 mapped:0x8070ACAC
void fn_3_CBC18(StaC2Draw* draw) {
    draw->_A0.x = g_Minigame._1AE0;
    draw->_A0.y = g_Minigame._1AE4;
    draw->_A0.z = g_Minigame._1AE8;
    draw->_C0 = -(57.29578f * shortAngleToRad(g_Minigame._1AF8));
    CTRLSetTranslation(&draw->control, draw->_A0.x, -draw->_A0.y, draw->_A0.z);
    CTRLSetRotation(&draw->control, 0.0f, draw->_C0, 0.0f);
    fn_3_CBAFC(draw);
    if (g_Minigame._1B19 != draw->_CA) {
        draw->_CA = g_Minigame._1B19;
        fn_3_CB8A8(draw);
        fn_3_CBF80(draw);
    }
}

static const Vec lbl_3_rodata_2610[4] = {
    { 0.0f, 0.0f, 1.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
};

// .text:0x000CBAFC size:0x11C mapped:0x8070AB90
void fn_3_CBAFC(StaC2Draw* draw) {
    StaC2Spring* spring = &draw->springs[3];
    Mtx m;
    Vec axis = { 0.0f, 1.0f, 0.0f };
    Vec force = { 0.0f, 0.0f, 0.0f };
    Vec pos;

    PSMTXRotAxisRad(m, &axis, 0.017453292f * draw->_C0);
    PSMTXMultVec(m, &lbl_3_rodata_24E8, &pos);
    PSVECAdd(&pos, &draw->_A0, &pos);
    pos.y += 4.5;
    spring->_0C[0] = pos;
    spring->_0C[1] = spring->_0C[0];
    fn_3_D1F2C(&lbl_3_bss_A8A8, draw->springs, 4, &force, draw);
}

// .text:0x000CBA9C size:0x60 mapped:0x8070AB30
void fn_3_CBA9C(StaC2Draw* draw) {
    StaC2TexRegs* regs = draw->_74->_00->_18[0]->_14->_10->_04;

    if (draw->_CA == 0) {
        regs->_74 &= ~0x1FFF;
        regs->_74 |= 3;
    } else {
        regs->_74 &= ~0x1FFF;
        regs->_74 |= 2;
    }
}

// .text:0x000CB8A8 size:0x1F4 mapped:0x8070A93C
void fn_3_CB8A8(StaC2Draw* draw) {
    switch (draw->_CA) {
    case 0:
        fn_80025EEC(draw->_8C, 0, 2);
        fn_3_CC1D4();
        break;
    case 3:
        fn_80025EEC(draw->_8C, 0, 4);
        break;
    case 1:
        fn_80025EEC(draw->_8C, 0, 3);
        break;
    case 2:
    default:
        fn_80025EEC(draw->_8C, 0, 1);
        break;
    }
}
