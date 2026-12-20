#include "game/rep_1D58.h"
// Must precede header_rep_data.h: its extern inline dolsqrtf2 puts weak constants first
// in .rodata, so MWCC does not pool .rodata and addresses constants one by one
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/rand.h"
#include "C3/actor.h"
#include "C3/anim.h"
#include "C3/control.h"
#include "C3/geoPalette.h"
#include "game/rep_D0.h"
#include "game/rep_1C0.h"
#include "game/rep_1FD8.h"
#include "game/rep_2998.h"
#include "game/sta_c2.h"
#include "game/sta_c5.h"
#include "game/sta_c6.h"
#include "game/m_sound.h"
#include "game/rep_4138.h"
#include "string.h"
#include "math.h"

typedef struct LITObj {
    /* 0x00 */ u8 _00[0x58];
    /* 0x58 */ Vec _58;
    /* 0x64 */ u8 _64[0xC0 - 0x64];
} LITObj; // size: 0xC0

typedef struct {
    /* 0x00 */ u8 _00[0xA];
} LightData1D58; // size: 0xA

typedef struct {
    /* 0x00 */ LightData1D58 lights[4];
    /* 0x28 */ GXColor ambient;
} StadiumLights1D58; // size: 0x2C

typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ GXColor color;
} Light1D58; // size: 0x10

typedef struct {
    /* 0x00 */ u32 _00[4];
} AramEntry1D58; // size: 0x10

typedef struct BoneData1D58 {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ u16 _14;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
    /* 0x18 */ u8 _18;
} BoneData1D58; // size: 0x1C

typedef struct ObjAnim1D58 {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ u8 _0C[0x2C - 0xC];
    /* 0x2C */ u32 _2C;
} ObjAnim1D58;

typedef struct {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ ModelActor1D58* _34;
    /* 0x38 */ u8 _38[0x90 - 0x38];
} StadiumActor1D58; // size: 0x90

typedef struct StadiumObjectCollision {
    /* 0x00 */ u8 _00[8];
    /* 0x08 */ TriangleGroup* triangles;
} StadiumObjectCollision;

typedef struct StadiumSort1D58 {
    /* 0x00 */ f32 depth;
    /* 0x04 */ s32 index;
} StadiumSort1D58; // size: 0x8

typedef struct {
    /* 0x00 */ u8 _00[0x40];
    /* 0x40 */ Mtx _40;
} UnkCamera1D58;

typedef struct {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ UnkCamera1D58* _14;
} UnkView1D58;

extern struct {
    /* 0x00 */ StadiumObject1D58* _00;
    /* 0x04 */ StadiumObject1D58* _04;
    /* 0x08 */ void* _08;
    /* 0x0C */ void* _0C;
    /* 0x10 */ u8 _10[0x14 - 0x10];
    /* 0x14 */ StadiumSort1D58* _14;
    /* 0x18 */ void (*_18)(void);
    /* 0x1C */ void (*_1C)(void);
    /* 0x20 */ LITObj* _20[4];
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32* _34;
    /* 0x38 */ void* _38;
    /* 0x3C */ u32* _3C;
    /* 0x40 */ u16* _40;
    /* 0x44 */ s32* _44;
    /* 0x48 */ Vec* _48;
    /* 0x4C */ Vec _4C;
    /* 0x58 */ u8 _58[0x64 - 0x58];
    /* 0x64 */ s16 numAreas;
    /* 0x66 */ s16 randomSeed;
    /* 0x68 */ s16 savedRandomSeed;
    /* 0x6A */ u8 _6A;
    /* 0x6B */ u8 _6B;
    /* 0x6C */ u8 _6C;
    /* 0x6D */ u8 _6D;
} lbl_3_common_bss_350E4; // size: 0x70

extern StadiumLights1D58 lbl_800F7478[14];
extern Light1D58 lbl_80367318[4];
extern AramEntry1D58 lbl_3_data_10ACC[21];
extern void (*lbl_3_data_10AB0[7])(void* file);

extern struct {
    /* 0x0000 */ u8 _0000[0x8];
    /* 0x0008 */ void* _0008;
    /* 0x000C */ u8 _000C[0x6C - 0xC];
    /* 0x006C */ StadiumActor1D58* _006C;
    /* 0x0070 */ u8 _0070[0x3088 - 0x70];
    /* 0x3088 */ u8 _3088;
} lbl_8036E548;

extern struct {
    /* 0x00 */ u8 _00[0x28];
    /* 0x28 */ u8 _28;
} lbl_80366158;

extern struct {
    /* 0x000 */ u8 _000[0x715];
    /* 0x715 */ s8 _715;
} lbl_803C6CF8;

extern void* _OSAllocFromHeap(u32 align, u32 size);
extern void* ARAMTransfer(AramEntry1D58* entry, int arg1, int arg2, u32 aram);
extern void LoadActorLayout(void* layout);
extern void convertGeometryAndSknHeader(void* geo, void* skn);
extern void haveActLayoutPointToGeoHeader(void* layout, void* geo);
extern void convertTextureHeader(void* tex);
extern void LITAlloc(LITObj** light);
extern void LITInitAttn(LITObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
extern void LITInitPos(LITObj* light, f32 x, f32 y, f32 z);
extern void LITInitColor(LITObj* light, GXColor color);
extern void LITInitDir(LITObj* light, f32 nx, f32 ny, f32 nz);
extern void LITXForm(LITObj* light, Mtx view);
extern void minigamesSetSomePointers(void);
extern void minigamesGXStuff(void);
extern void minigamesSetSomePointers2(void);
extern void fn_800B0A5C_insertQueue(void (*callback)(void), s32 arg1);
extern void fn_800B0A14_removeQueue(void);
extern void fn_800116DC(StadiumModel1D58* model, Mtx mtx, u16 arg2);
extern void fn_800117CC(Mtx src, Mtx view, Mtx dst);
extern void fn_8001B200(void);
extern void fn_8001B214(void (*callback)(void));
extern void fn_8001E460(void (*draw)(MtxPtr view, s32, u32));
extern void fn_8001E474(void);
extern void fn_80023B90(LightData1D58* data, Light1D58* light);
extern int fn_80024DB0(void* anim);
extern void fn_80024FA4(StadiumModel1D58* model, u32 arg1, void* anim, s32 arg3);
extern void fn_8003A548(void (*callback)(void));
extern void fn_8003A8A0(struct DODisplayObj* obj, MtxPtr view, s32 arg2);
extern s32 fn_8005268C(void);
extern void fn_800528B4(void);
extern void fn_800638CC(void);
extern void fn_800ACF14(void* data);
extern void* fn_800ACF34(u32 align, u32 size);
extern void fn_800ACFB0(void* data);
extern void fn_800B2BFC(ModelActor1D58* actor, u16 arg1, u16 arg2);
extern void fn_800B313C(ModelActor1D58* actor);
extern u8 fn_800B3C04(s32 arg0, ModelActor1D58* actor, Mtx mtx);
extern void fn_800B3F20(ModelActor1D58* actor);
extern void fn_800B4278(ModelActor1D58* actor);
extern void fn_800B4AFC(ModelActor1D58* actor, s32 arg1);
extern void fn_800B4BC8(ModelActor1D58* actor, s32 arg1);
extern void fn_800B4C04(ModelActor1D58* actor, f32 speed);
extern void fn_800B4CA0(ModelActor1D58* actor, f32 time);
extern void fn_800B9AA8(LITObj* light);
extern void fn_800BD190(void* geo, void* tex);
extern void fn_800BD2CC(s32 arg0, GXColor color);
extern void fn_800BDA94(StadiumModel1D58* model, Mtx mtx);
extern void fn_800BEA04(Vec pos);
extern UnkView1D58* fn_800BF068(void);
extern void fn_800C07BC(void* base, void* tmp, s32 count, s32 size, s32 (*compare)(const void* a, const void* b));

u8 lbl_3_data_11168[0x10] = { 0 };
f32 lbl_3_data_11178[5] = { 18.0f, 90.0f, 162.0f, 234.0f, 306.0f };

// Unreferenced, like lbl_3_bss_1900: the target's .bss runs to 0x9950, past MWCC's 8-byte section alignment.
static u8 lbl_3_bss_9944[0xC];
static void (*lbl_3_bss_9940)(void);
static u8 lbl_3_bss_1940[0x8000] ATTRIBUTE_ALIGN(32);
static Vec lbl_3_bss_1910[2];
static StadiumObject1D58* lbl_3_bss_190C;
static f32 lbl_3_bss_1908;
static void* lbl_3_bss_1904;
static u8 lbl_3_bss_1902;
static u8 lbl_3_bss_1901;
static u8 lbl_3_bss_1900;

// .text:0x000B9FB8 size:0x198 mapped:0x806F904C
void fn_3_B9FB8(s32 stadium, void* file) {
    Light1D58 data;
    LITObj* light;
    s32 i;

    fn_8001E474();
    memset(&lbl_3_common_bss_350E4, 0, sizeof(lbl_3_common_bss_350E4));
    fn_3_35E4(NULL);
    if (file != NULL) {
        for (i = 0; i < 4; i++) {
            fn_80023B90(&lbl_800F7478[g_d_GameSettings._54].lights[i], &data);
            LITAlloc(&light);
            LITInitAttn(light, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            LITInitPos(light, data.pos.x, data.pos.y, data.pos.z);
            LITInitColor(light, data.color);
            lbl_3_common_bss_350E4._20[i] = light;
        }
        lbl_3_common_bss_350E4._38 = file;
        lbl_3_common_bss_350E4._08 = NULL;
        lbl_3_common_bss_350E4._0C = NULL;
        lbl_3_data_10AB0[stadium](file);
        lbl_3_common_bss_350E4._14 = _OSAllocFromHeap(4, lbl_3_common_bss_350E4._30 * sizeof(StadiumSort1D58));
        fn_8001B214(fn_3_B8298);
        lbl_3_common_bss_350E4.randomSeed = rand();
        lbl_8036E548._3088 = 1;
        lbl_3_bss_1901 = 0;
    }
}

// .text:0x000B9D68 size:0x250 mapped:0x806F8DFC
void fn_3_B9D68(u8* types, s32 count, void** files, s32* indices) {
    u32* table;
    u32* p;
    void* layout;
    void* geo;
    void* tex;
    void* skn;
    s32 i;
    s32 j;
    s32 n;
    s32 k;

    i = 0;
    tex = NULL;
    skn = NULL;
    k = 0;
    do {
        if (indices != NULL) {
            indices[i] = k;
        }
        switch (types[i]) {
        case 1:
            tex = (u8*)files + (u32)files[k++];
            convertTextureHeader(tex);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            layout = (u8*)files + (u32)files[k++];
            geo = (u8*)files + (u32)files[k++];
            if (!(types[i] == 2 || types[i] == 3)) {
                ANIMGet((ANIMBank*)((u8*)files + (u32)files[k++]));
            }
            if (types[i] == 3 || types[i] == 5) {
                skn = (u8*)files + (u32)files[k++];
            }
            LoadActorLayout(layout);
            convertGeometryAndSknHeader(geo, skn);
            skn = NULL;
            fn_800BD190(geo, tex);
            haveActLayoutPointToGeoHeader(layout, geo);
            break;
        case 6:
            table = (u32*)((u8*)files + (u32)files[k++]);
            n = *(u16*)table;
            for (j = 0, p = table + 1; j <= n; j++, p++) {
                *p += (u32)table;
            }
            break;
        case 7:
            ANIMGet((ANIMBank*)((u8*)files + (u32)files[k++]));
            break;
        case 8:
        case 9:
        default:
            k++;
            break;
        }
        i++;
    } while (--count);
    while (k--) {
        ((u32*)files)[k] += (u32)files;
    }
}

// .text:0x000B9BB4 size:0x1B4 mapped:0x806F8C48
s32 fn_3_B9BB4(s32 stadium) {
    if (lbl_803C6CF8._715 == 1) {
        switch (stadium) {
        case STADIUM_ID_MARIO_STADIUM:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[0], 0, 0, 0);
            break;
        case STADIUM_ID_BOWSERS_CASTLE:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[1], 0, 0, 0);
            break;
        case STADIUM_ID_WARIO_PALACE:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[2], 0, 0, 0);
            break;
        case STADIUM_ID_YOHSI_PARK:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[3], 0, 0, 0);
            break;
        case STADIUM_ID_PEACH_GARDEN:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[4], 0, 0, 0);
            break;
        case STADIUM_ID_DK_JUNGLE:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[5], 0, 0, 0);
            break;
        case STADIUM_ID_TOY_FIELD:
            lbl_8036E548._0008 = ARAMTransfer(&lbl_3_data_10ACC[6], 0, 0, 0);
            break;
        default:
            return -1;
        }
        fn_800B0A5C_insertQueue(fn_3_B99E4, 0);
        lbl_3_common_bss_350E4._6A = 1;
        return 1;
    }
    return 0;
}

// .text:0x000B99E4 size:0x1D0 mapped:0x806F8A78
void fn_3_B99E4(void) {
    if (lbl_803C6CF8._715 == 1) {
        lbl_3_common_bss_350E4._6A = 0;
        fn_3_B9FB8(g_d_GameSettings.StadiumID, lbl_8036E548._0008);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x000B98E8 size:0xFC mapped:0x806F897C
void fn_3_B98E8(StadiumModel1D58* model) {
    u32 i;
    ModelBone1D58* bone;

    for (i = 0; i < model->actor->totalBones; i++) {
        bone = model->actor->boneArray[i];
        bone->_0E8 = _OSAllocFromHeap(0x20, sizeof(BoneData1D58));
        bone->_0E8->_00 = 0.0f;
        bone->_0E8->_04 = 0.0f;
        bone->_0E8->_08 = 1.0f;
        bone->_0E8->_0C = 0;
        bone->_0E8->_10 = 0;
        bone->_0E8->_16 = 0;
        bone->_0E8->_17 = 1;
        bone->_0E8->_18 = 1;
        bone->_0E8->_14 = 0;
    }
}

// .text:0x000B97DC size:0x10C mapped:0x806F8870
void fn_3_B97DC(void* arg, void* anim) {
    StadiumModel1D58* model = arg;

    if (model == NULL || anim == NULL) {
        return;
    }
    model->anim = anim;
    model->_0E = 0;
    model->_5C = 0.0f;
    model->_58 = 1;
    model->_59 = anim != NULL;
    model->_5A = anim != NULL;
    model->_60 = 0.0f;
    model->_5B = 3;
    model->_5C = 0.0f;
    model->_59 = 1;
    model->_54 = 1.0f;
    model->_5A = 1;
    model->_68 = 0;
    model->_58 = 1;
    if (model->_58) {
        ACTSetAnimation((Actor*)model->actor, model->anim, NULL, model->_0E, 0.0f, model->_60);
        fn_800B4BC8(model->actor, 1);
    }
    if (model->_59) {
        fn_800B4CA0(model->actor, model->_5C);
    }
    if (model->_5A) {
        fn_800B4C04(model->actor, model->_54);
    }
    if (model->_5B & 1) {
        fn_800B4AFC(model->actor, model->_5B & 1);
    }
}

// .text:0x000B97C8 size:0x14 mapped:0x806F885C
void fn_3_B97C8(void (*callback)(void)) {
    if (callback != NULL) {
        lbl_3_bss_9940 = callback;
    }
}

// .text:0x000B95EC size:0x1DC mapped:0x806F8680
void fn_3_B95EC(void) {
    u8 i;

    minigamesSetSomePointers();
    minigamesGXStuff();
    minigamesSetSomePointers2();
    if (lbl_3_bss_9940 != NULL) {
        lbl_3_bss_9940();
        lbl_3_bss_9940 = NULL;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        fn_8001B200();
        if (lbl_3_common_bss_350E4._14 != NULL) {
            fn_800ACFB0(lbl_3_common_bss_350E4._14);
        }
        if (lbl_3_common_bss_350E4._48 != NULL) {
            fn_800ACFB0(lbl_3_common_bss_350E4._48);
        }
        if (lbl_3_common_bss_350E4._04 != NULL) {
            fn_800ACFB0(lbl_3_common_bss_350E4._04);
        }
        if (lbl_3_common_bss_350E4._00 != NULL) {
            fn_800ACFB0(lbl_3_common_bss_350E4._00);
        }
        if (lbl_8036E548._006C != NULL) {
            for (i = lbl_3_common_bss_350E4._6D; i != 0; i--) {
                fn_800B4278(lbl_8036E548._006C[i - 1]._34);
            }
            fn_800ACFB0(lbl_8036E548._006C);
            lbl_8036E548._006C = NULL;
        }
        if (lbl_3_common_bss_350E4._34 != NULL) {
            fn_800ACFB0(lbl_3_common_bss_350E4._34);
        }
        for (i = 4; i != 0; i--) {
            if (lbl_3_common_bss_350E4._20[i - 1] != NULL) {
                fn_800ACFB0(lbl_3_common_bss_350E4._20[i - 1]);
            }
        }
        if (lbl_3_common_bss_350E4._38 != NULL) {
            fn_800ACFB0(lbl_3_common_bss_350E4._38);
        }
        lbl_8036E548._3088 = 0;
        fn_3_C1964();
        fn_3_16E328();
        fn_800528B4();
        fn_8001E474();
        fn_3_B9524();
        memset(&lbl_3_common_bss_350E4, 0, sizeof(lbl_3_common_bss_350E4));
        lbl_3_bss_1901 = 1;
    }
}

// .text:0x000B9534 size:0xB8 mapped:0x806F85C8
u8* fn_3_B9534(s32 width, s32 height, GXTexObj* obj) {
    if (lbl_3_bss_1902 != 0 || obj == NULL) {
        return NULL;
    }
    lbl_3_bss_1902 = 1;
    GXInitTexObj(obj, lbl_3_bss_1940, width, height, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return lbl_3_bss_1940;
}

// .text:0x000B9524 size:0x10 mapped:0x806F85B8
void fn_3_B9524(void) {
    lbl_3_bss_1902 = 0;
}

// .text:0x000B9510 size:0x14 mapped:0x806F85A4
void fn_3_B9510(s32 idx) {
    lbl_3_data_11168[idx] = 1;
}

// .text:0x000B950C size:0x4 mapped:0x806F85A0
void fn_3_B950C(void) {
    return;
}

// .text:0x000B93CC size:0x140 mapped:0x806F8460
void fn_3_B93CC(void) {
    s32 i;

    if (g_d_GameSettings._55 != 0) {
        return;
    }
    if (g_GameLogic.gameStatus == 0) {
        lbl_3_common_bss_350E4.randomSeed = rand();
    }
    if (lbl_80366158._28 != 0) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && lbl_3_common_bss_350E4._1C != NULL) {
            lbl_3_common_bss_350E4._1C();
        }
        return;
    }
    if (lbl_3_common_bss_350E4._18 != NULL) {
        lbl_3_common_bss_350E4._18();
    }
    if (lbl_3_common_bss_350E4._1C != NULL) {
        lbl_3_common_bss_350E4._1C();
    }
    if (g_GameLogic.gameStatus == 0) {
        fn_800638CC();
    }
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        if (lbl_3_common_bss_350E4._00[i]._7C != NULL) {
            lbl_3_common_bss_350E4._00[i]._7C(&lbl_3_common_bss_350E4._00[i]);
        }
    }
}

// .text:0x000B93C8 size:0x4 mapped:0x806F845C
void fn_3_B93C8(int arg0) {
    return;
}

// .text:0x000B93C4 size:0x4 mapped:0x806F8458
void fn_3_B93C4(void) {
    return;
}

// .text:0x000B939C size:0x28 mapped:0x806F8430
void fn_3_B939C(void) {
    lbl_3_common_bss_350E4._6C = g_GameLogic.gameStatus == 2;
}

// .text:0x000B91C8 size:0x1D4 mapped:0x806F825C
StadiumObjectCollision* fn_3_B91C8(int stadium, s32 object, Mtx mtx) {
    if (stadium == STADIUM_ID_BOWSERS_CASTLE) {
        return fn_3_C823C(object, mtx);
    } else if (stadium == STADIUM_ID_WARIO_PALACE) {
        if (g_Ball.AtBat_ContactResult >= 2) {
            return NULL;
        }
        CTRLBuildMatrix(&lbl_3_common_bss_350E4._00[object].control, mtx);
        return lbl_3_common_bss_350E4._00[object]._78;
    } else if (stadium == STADIUM_ID_YOHSI_PARK) {
        if (g_Ball.currentStarSwing2 == 11 | g_Ball.currentStarSwing2 == 12) {
            return NULL;
        }
        return fn_3_E4BE8(object, mtx);
    } else if (stadium == STADIUM_ID_PEACH_GARDEN) {
        if (g_Ball.AtBat_ContactResult >= 2 | g_Ball.currentStarSwing2 == 11 | g_Ball.currentStarSwing2 == 12) {
            return NULL;
        }
        CTRLBuildMatrix(&lbl_3_common_bss_350E4._00[object].control, mtx);
        return lbl_3_common_bss_350E4._00[object]._78;
    } else if (stadium == STADIUM_ID_DK_JUNGLE) {
        if (g_Ball.AtBat_ContactResult >= 2) {
            return NULL;
        }
        return fn_3_F6504(object, mtx);
    } else if (stadium == STADIUM_ID_TOY_FIELD) {
        return fn_3_E751C(object, mtx);
    } else {
        CTRLBuildMatrix(&lbl_3_common_bss_350E4._00[object].control, mtx);
        return lbl_3_common_bss_350E4._00[object]._78;
    }
}

// .text:0x000B916C size:0x5C mapped:0x806F8200
void processStadiumObjectFunction(int stadium, s32 object, int type, struct _CollisionStruct* collision) {
    if (object < lbl_3_common_bss_350E4._30) {
        if (lbl_3_common_bss_350E4._00[object]._80 != NULL) {
            lbl_3_common_bss_350E4._00[object]._80(object, type, collision);
        }
    }
}

// .text:0x000B9124 size:0x48 mapped:0x806F81B8
void fn_3_B9124(void) {
    memcpy(lbl_3_common_bss_350E4._04, lbl_3_common_bss_350E4._00,
           lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
    lbl_3_common_bss_350E4.savedRandomSeed = lbl_3_common_bss_350E4.randomSeed;
}

// .text:0x000B908C size:0x98 mapped:0x806F8120
void fn_3_B908C(void) {
    if (lbl_3_bss_1904 == NULL) {
        lbl_3_bss_1904 = _OSAllocFromHeap(0x20, lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
        memcpy(lbl_3_bss_1904, lbl_3_common_bss_350E4._00, lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
    }
    memcpy(lbl_3_common_bss_350E4._00, lbl_3_common_bss_350E4._04,
           lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
    lbl_3_common_bss_350E4.randomSeed = lbl_3_common_bss_350E4.savedRandomSeed;
}

// .text:0x000B902C size:0x60 mapped:0x806F80C0
void fn_3_B902C(void) {
    if (lbl_3_bss_1904 != NULL) {
        memcpy(lbl_3_common_bss_350E4._00, lbl_3_bss_1904, lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
        fn_800ACFB0(lbl_3_bss_1904);
        lbl_3_bss_1904 = NULL;
    }
}

// .text:0x000B8C08 size:0x424 mapped:0x806F7C9C
void fn_3_B8C08(Mtx view) {
    Mtx m;
    Mtx mv;
    StadiumObject1D58* obj;
    ModelActor1D58* actor;
    StadiumSort1D58* sort;
    s32 i;

    if (lbl_3_common_bss_350E4._38 == NULL) {
        return;
    }
    fn_3_38E8(fn_3_B8828);
    fn_8001E460(fn_3_B8828);
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        obj = &lbl_3_common_bss_350E4._00[i];
        if (!obj->_90_7 || obj->_74 == NULL) {
            continue;
        }
        actor = obj->_74->actor;
        fn_800B2BFC(obj->_74->actor, obj->_74->_64, obj->_74->_66);
        fn_800B3F20(actor);
        fn_800B313C(actor);
        CTRLBuildMatrix(&obj->control, m);
        PSMTXCopy(m, obj->_44);
        PSMTXConcat(view, obj->_44, mv);
        if (obj->_94 != 0) {
            if (obj->_96 == -1) {
                fn_800117CC(obj->_44, view, obj->_44);
            } else {
                fn_800116DC(obj->_74, mv, obj->_96);
            }
        }
        obj->_93 = (obj->_93 & 0xFC) | fn_800B3C04(0, obj->_74->actor, mv);
        if (obj->_9A != 0) {
            Vec offset = { 0.0f, 0.0f, 0.0f };

            PSMTXMultVec(m, &offset, &offset);
            fn_800BEA04(offset);
        }
        if (obj->_8C != NULL && lbl_80366158._28 == 0 && obj->_93 != 0) {
            fn_80024DB0(obj->_8C->_0C);
            fn_80024FA4(obj->_74, obj->_8C->_2C, obj->_8C->_0C, -1);
        }
    }
    if (g_d_GameSettings.StadiumID == STADIUM_ID_WARIO_PALACE && g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        fn_3_D55EC(view, lbl_3_common_bss_350E4._14);
    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_DK_JUNGLE && g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        fn_3_F6084(view, lbl_3_common_bss_350E4._14);
    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_TOY_FIELD) {
        fn_3_E7388(view, lbl_3_common_bss_350E4._14);
    } else {
        fn_3_B867C(view, lbl_3_common_bss_350E4._14);
        if (lbl_3_common_bss_350E4._6C) {
            Vec ball;

            if (g_GameLogic.gameStatus == 2) {
                lbl_3_bss_1908 = 0.25f;
            } else {
                lbl_3_bss_1908 = 0.0f;
            }
            memcpy(&ball, &g_Ball.AtBat_Contact_BallPos, sizeof(Vec));
            PSMTXMultVec(view, &ball, &ball);
            for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
                sort = &lbl_3_common_bss_350E4._14[i];
                if (!lbl_3_common_bss_350E4._00[sort->index]._90_7) {
                    continue;
                }
                if (sort->depth < 2.0f + ball.z) {
                    sort->depth = 1.0f;
                } else if (sort->depth > 22.0f + ball.z) {
                    sort->depth = 1.0 - (1.0f - lbl_3_bss_1908);
                } else {
                    sort->depth = 1.0 - (1.0f - lbl_3_bss_1908) * ((sort->depth - (2.0f + ball.z)) / 20.0f);
                }
            }
        } else {
            for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
                lbl_3_common_bss_350E4._14[i].depth = 1.0f;
            }
        }
    }
}

// .text:0x000B8828 size:0x3E0 mapped:0x806F78BC
void fn_3_B8828(MtxPtr view, s32 arg1, u32 arg2) {
    LITObj lit;
    Mtx m;
    Mtx mv;
    Vec dir;
    GXColor ambient;
    GXColor ambient2;
    StadiumObject1D58* obj;
    Light1D58* lights;
    s32 i;
    s32 j;

    ambient2 = ambient = lbl_800F7478[g_d_GameSettings._54].ambient;
    lights = lbl_80367318;
    if (lbl_8036E548._3088 == 0) {
        return;
    }
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < 4; i++) {
        if (lbl_3_common_bss_350E4._20[i] != NULL) {
            LITInitAttn(lbl_3_common_bss_350E4._20[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            LITInitPos(lbl_3_common_bss_350E4._20[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
            LITInitColor(lbl_3_common_bss_350E4._20[i], lights[i].color);
            dir.x = lights[i].pos.x;
            dir.y = lights[i].pos.y;
            dir.z = lights[i].pos.z;
            if (PSVECMag(&dir)) {
                PSVECNormalize(&dir, &dir);
                LITInitDir(lbl_3_common_bss_350E4._20[i], dir.x, dir.y, dir.z);
            }
        }
    }
    GXSetProjection(fn_80052768_getCamera(fn_8005268C())->proj, GX_PERSPECTIVE);
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        obj = &lbl_3_common_bss_350E4._00[lbl_3_common_bss_350E4._14[i].index];
        if (!obj->_90_7 || obj->_74 == NULL || arg2 != obj->_98) {
            continue;
        }
        if (arg2 == 1 && arg1 != obj->_90_5) {
            continue;
        }
        PSMTXConcat(view, obj->_44, mv);
        if (obj->_90_5) {
            ambient.a = obj->_92 * lbl_3_common_bss_350E4._14[i].depth;
        } else {
            ambient.a = obj->_92;
        }
        fn_800BD2CC(1, ambient);
        for (j = 0; j < 4; j++) {
            LITXForm(lbl_3_common_bss_350E4._20[j], view);
        }
        CTRLBuildMatrix(&obj->control, m);
        PSMTXInverse(m, m);
        lit = *lbl_3_common_bss_350E4._20[0];
        PSMTXMultVecSR(m, &lit._58, &lit._58);
        fn_800B9AA8(&lit);
        obj->_74->actor->_98 = obj->_93;
        if (obj->_90_4) {
            GXSetZMode(obj->_90_3, obj->_90_2 ? GX_ALWAYS : GX_LEQUAL, obj->_90_1);
        } else if (arg1 != 0) {
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        } else {
            GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
        }
        if (obj->_84 != NULL) {
            obj->_84(obj);
        }
        fn_800BDA94(obj->_74, mv);
        for (j = 0; j < 16; j++) {
            if (lbl_3_data_11168[j] != 0) {
                GXSetTevDirect(j);
                lbl_3_data_11168[j] = 0;
            }
        }
        fn_800BD2CC(1, ambient2);
        if (obj->_88 != NULL) {
            obj->_88(obj);
        }
    }
    fn_800B9AA8(lbl_3_common_bss_350E4._20[0]);
}

// .text:0x000B867C size:0x1AC mapped:0x806F7710
void fn_3_B867C(Mtx view, StadiumSort1D58* sort) {
    Vec pos;
    StadiumObject1D58* obj;
    void* tmp;
    s32 n;
    s32 m;
    s32 i;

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
        m = lbl_3_common_bss_350E4._30;
        do {
            if (obj->_90_7) {
                if (obj->_90_5) {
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
            obj--;
        } while (i-- != 0);
        tmp = fn_800ACF34(0x20, (lbl_3_common_bss_350E4._30 - m) * sizeof(StadiumSort1D58));
        fn_800C07BC(&sort[m], tmp, lbl_3_common_bss_350E4._30 - m, sizeof(StadiumSort1D58), fn_3_B8658);
        fn_800ACF14(tmp);
    } else {
        for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
            sort[i].index = i;
        }
    }
}

// .text:0x000B8658 size:0x24 mapped:0x806F76EC
s32 fn_3_B8658(const void* a, const void* b) {
    f32 da = ((const StadiumSort1D58*)a)->depth;
    f32 db = ((const StadiumSort1D58*)b)->depth;

    if (da < db) {
        return -1;
    }
    return da > db;
}

// .text:0x000B85DC size:0x7C mapped:0x806F7670
void fn_3_B85DC(s32 area, Vec* min, Vec* max) {
    memcpy(min, &lbl_3_common_bss_350E4._48[area * 2], sizeof(Vec));
    memcpy(max, &lbl_3_common_bss_350E4._48[area * 2 + 1], sizeof(Vec));
}

// .text:0x000B85A8 size:0x34 mapped:0x806F763C
u32 fn_3_B85A8(s32 area, s32** objects) {
    *objects = &lbl_3_common_bss_350E4._44[lbl_3_common_bss_350E4._40[area]];
    return lbl_3_common_bss_350E4._3C[area];
}

// .text:0x000B8574 size:0x34 mapped:0x806F7608
void fn_3_B8574(void) {
    lbl_3_bss_1910[0].x = 10000.0f;
    lbl_3_bss_1910[0].y = 10000.0f;
    lbl_3_bss_1910[0].z = 10000.0f;
    lbl_3_bss_1910[1].x = -10000.0f;
    lbl_3_bss_1910[1].y = -10000.0f;
    lbl_3_bss_1910[1].z = -10000.0f;
}

// .text:0x000B8464 size:0x110 mapped:0x806F74F8
void fn_3_B8464(Mtx mtx, StadiumObjectCollision* collision) {
    Vec v;
    s32 n;
    TriangleGroup* group = collision->triangles;
    u16 count;

    while (TRUE) {
        count = group->count;
        if (count == 0) {
            break;
        }
        n = group->isTriangleList ? count + 2 : count * 3;
        group = (TriangleGroup*)group->tris;
        do {
            PSMTXMultVec(mtx, &((CollisionTriangle*)group)->trianglePoint, &v);
            group = (TriangleGroup*)((CollisionTriangle*)group + 1);
            if (lbl_3_bss_1910[0].x > v.x) {
                lbl_3_bss_1910[0].x = v.x;
            }
            if (lbl_3_bss_1910[0].y > v.y) {
                lbl_3_bss_1910[0].y = v.y;
            }
            if (lbl_3_bss_1910[0].z > v.z) {
                lbl_3_bss_1910[0].z = v.z;
            }
            if (lbl_3_bss_1910[1].x < v.x) {
                lbl_3_bss_1910[1].x = v.x;
            }
            if (lbl_3_bss_1910[1].y < v.y) {
                lbl_3_bss_1910[1].y = v.y;
            }
            if (lbl_3_bss_1910[1].z < v.z) {
                lbl_3_bss_1910[1].z = v.z;
            }
        } while (--n);
    }
}

// .text:0x000B8414 size:0x50 mapped:0x806F74A8
void fn_3_B8414(Vec* min, Vec* max) {
    memcpy(min, &lbl_3_bss_1910[0], sizeof(Vec));
    memcpy(max, &lbl_3_bss_1910[1], sizeof(Vec));
}

// .text:0x000B8298 size:0x17C mapped:0x806F732C
void fn_3_B8298(void) {
    StadiumObject1D58* obj;
    u32 i;

    switch (g_d_GameSettings.StadiumID) {
    case STADIUM_ID_YOHSI_PARK:
        fn_8003A548(fn_3_B80D0);
        break;
    }
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        obj = &lbl_3_common_bss_350E4._00[i];
        if (obj->_90_7 && obj->_74 != NULL && obj->_9A != 0) {
            fn_3_B828C(obj);
            fn_3_B8184(obj->_74, fn_800BF068()->_14->_40);
        }
    }
    fn_8003A548(NULL);
}

// .text:0x000B828C size:0xC mapped:0x806F7320
void fn_3_B828C(StadiumObject1D58* obj) {
    lbl_3_bss_190C = obj;
}

// .text:0x000B827C size:0x10 mapped:0x806F7310
StadiumObject1D58* fn_3_B827C(void) {
    return lbl_3_bss_190C;
}

// .text:0x000B8184 size:0xF8 mapped:0x806F7218
void fn_3_B8184(StadiumModel1D58* model, Mtx view) {
    Mtx mv;
    Mtx m;
    ModelActor1D58* actor;
    ModelBone1D58* bone;

    CTRLBuildMatrix(&lbl_3_bss_190C->control, m);
    if (m[1][3] > 0.0f && g_d_GameSettings.StadiumID == STADIUM_ID_BOWSERS_CASTLE) {
        return;
    }
    PSMTXConcat(view, m, mv);
    actor = model->actor;
    bone = actor->drawHead;
    if (actor->skinObject != NULL) {
        if (actor->_7C != NULL) {
            fn_8003A8A0(actor->skinObject, mv, 1);
        } else {
            DOVARenderSkin(actor->skinObject, mv, actor->skinMtxArray, actor->skinInvTransposeMtxArray, 0, NULL);
        }
    }
    while (bone != NULL) {
        if (bone->_014 != NULL) {
            DOSetWorldMatrix(bone->_014, bone->_0EC);
            fn_8003A8A0(bone->_014, mv, 0);
        }
        bone = bone->_100;
    }
}

// .text:0x000B80D0 size:0xB4 mapped:0x806F7164
void fn_3_B80D0(void) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

// .text:0x000B7FC8 size:0x108 mapped:0x806F705C
s32 fn_3_B7FC8(u32 id, s32 arg1) {
    Vec pos = { 0.0f, 0.0f, 37.0f };
    f32 angle = 0.017453292f * lbl_3_data_11178[rand() % 5];

    pos.x += 100.0f * (f32)cos(angle);
    pos.y += -30.0f;
    pos.z += 100.0f * (f32)sin(angle);
    return fn_3_8BBC4(id, &pos, NULL, arg1);
}

// .text:0x000B7F70 size:0x58 mapped:0x806F7004
s16 fn_3_B7F70(s16 range) {
    if (range < 0) {
        range *= -1;
    }
    lbl_3_common_bss_350E4.randomSeed = (lbl_3_common_bss_350E4.randomSeed * 5 + 1) % 32768;
    return lbl_3_common_bss_350E4.randomSeed % range;
}
