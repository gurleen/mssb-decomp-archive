#include "game/rep_1D58.h"
#include "static/static_80023B90.h"
#include "game/stadium_tables.h"
#include "game/stadium_state.h"
#include "C3/sort.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_1D58
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/rand.h"
#include "C3/actor.h"
#include "C3/anim.h"
#include "C3/control.h"
#include "C3/geoPalette.h"
#include "C3/shadow.h"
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
#include "static/dvd_work.h"
#include "static/dvdsys.h"

typedef struct LITObj {
    /* 0x00 */ u8 _00[0x58];
    /* 0x58 */ Vec _58;
    /* 0x64 */ u8 _64[0xC0 - 0x64];
} LITObj; // size: 0xC0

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
    /* 0x0000 */ u8 _0000[0x8];
    /* 0x0008 */ void* _0008;
    /* 0x000C */ u8 _000C[0x6C - 0xC];
    /* 0x006C */ StadiumActor1D58* _006C;
    /* 0x0070 */ u8 _0070[0x3088 - 0x70];
    /* 0x3088 */ u8 _3088;
} lbl_8036E548;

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
extern void ModelJointBillboard(StadiumModel1D58* model, Mtx mtx, u16 arg2);
extern void ViewMtxBillboardAt(Mtx src, Mtx view, Mtx dst);
extern void ModelClearFrameHook(void);
extern void ModelSetFrameHook(void (*callback)(void));
extern void SetModelFrameCallback(void (*draw)(MtxPtr view, s32, u32));
extern void ClearModelFrameCallbacks(void);
extern int AnimCursor_Advance(void* anim);
extern void AnimApplyKeys(StadiumModel1D58* model, u32 arg1, void* anim, s32 arg3);
extern void fn_8003A548(void (*callback)(void));
extern void DrawDecalModel(struct DODisplayObj* obj, MtxPtr view, s32 arg2);
extern s32 GetCurrentCamera(void);
extern void ClearCameraSetupHook(void);
extern void ClearAllContactSlots(void);
extern void ACTSetBoneRange(ModelActor1D58* actor, u16 arg1, u16 arg2);
extern void fn_800B313C(ModelActor1D58* actor);
extern u8 ACTCullTest(s32 arg0, ModelActor1D58* actor, Mtx mtx);
extern void ACTBuildBoneRange(ModelActor1D58* actor);
extern void fn_800B4278(ModelActor1D58* actor);
extern void ACTSetAnimFlag(ModelActor1D58* actor, s32 arg1);
extern void ACTSetAnimMode(ModelActor1D58* actor, s32 arg1);
extern void ACTSetAnimSpeed(ModelActor1D58* actor, f32 speed);
extern void ACTSetAnimTime(ModelActor1D58* actor, f32 time);
extern void DOSetLight(LITObj* light);
extern void GEOSetTexPalette(void* geo, void* tex);
extern void LITSetAmbientOverride(s32 arg0, GXColor color);
extern void ActorObjectDraw(StadiumModel1D58* model, Mtx mtx);
extern UnkView1D58* GetShadowState(void);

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
void StadiumObjsInit(s32 stadium, void** files) {
    LightPos data;
    LITObj* light;
    s32 i;

    ClearModelFrameCallbacks();
    memset(&lbl_3_common_bss_350E4, 0, sizeof(lbl_3_common_bss_350E4));
    StadiumSetDrawCallback(NULL);
    if (files != NULL) {
        for (i = 0; i < 4; i++) {
            LightPolarToWorld(&lbl_800F7478[g_d_GameSettings._54].lights[i], &data);
            LITAlloc(&light);
            LITInitAttn(light, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            LITInitPos(light, data.pos.x, data.pos.y, data.pos.z);
            LITInitColor(light, data.color);
            lbl_3_common_bss_350E4._20[i] = light;
        }
        lbl_3_common_bss_350E4._38 = files;
        lbl_3_common_bss_350E4._08 = NULL;
        lbl_3_common_bss_350E4._0C = NULL;
        lbl_3_data_10AB0[stadium](files);
        lbl_3_common_bss_350E4._14 = _OSAllocFromHeap(4, lbl_3_common_bss_350E4._30 * sizeof(StadiumSort1D58));
        ModelSetFrameHook(fn_3_B8298);
        lbl_3_common_bss_350E4.randomSeed = rand();
        lbl_8036E548._3088 = 1;
        lbl_3_bss_1901 = 0;
    }
}

// .text:0x000B9D68 size:0x250 mapped:0x806F8DFC
void RelocateStadiumResources(u8* types, s32 count, void** files, s32* indices) {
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
            GEOSetTexPalette(geo, tex);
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
s32 StadiumLoadResource(s32 stadium) {
    if (lbl_803C6CF8.transfer.idle == 1) {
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
        fn_800B0A5C_insertQueue(StadiumObjsLoadTask, 0);
        lbl_3_common_bss_350E4._6A = 1;
        return 1;
    }
    return 0;
}

// .text:0x000B99E4 size:0x1D0 mapped:0x806F8A78
void StadiumObjsLoadTask(void) {
    if (lbl_803C6CF8.transfer.idle == 1) {
        lbl_3_common_bss_350E4._6A = 0;
        StadiumObjsInit(g_d_GameSettings.StadiumID, lbl_8036E548._0008);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x000B98E8 size:0xFC mapped:0x806F897C
void StadiumAllocNodeExtras(StadiumModel1D58* model) {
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
void AnimCtrlSetBank(void* arg, void* anim) {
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
        ACTSetAnimMode(model->actor, 1);
    }
    if (model->_59) {
        ACTSetAnimTime(model->actor, model->_5C);
    }
    if (model->_5A) {
        ACTSetAnimSpeed(model->actor, model->_54);
    }
    if (model->_5B & 1) {
        ACTSetAnimFlag(model->actor, model->_5B & 1);
    }
}

// .text:0x000B97C8 size:0x14 mapped:0x806F885C
void StadiumSetFreeHook(void (*callback)(void)) {
    if (callback != NULL) {
        lbl_3_bss_9940 = callback;
    }
}

// .text:0x000B95EC size:0x1DC mapped:0x806F8680
void MinigameStadiumFree(void) {
    u8 i;

    minigamesSetSomePointers();
    minigamesGXStuff();
    minigamesSetSomePointers2();
    if (lbl_3_bss_9940 != NULL) {
        lbl_3_bss_9940();
        lbl_3_bss_9940 = NULL;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        ModelClearFrameHook();
        if (lbl_3_common_bss_350E4._14 != NULL) {
            HeapFreeLow(lbl_3_common_bss_350E4._14);
        }
        if (lbl_3_common_bss_350E4._48 != NULL) {
            HeapFreeLow(lbl_3_common_bss_350E4._48);
        }
        if (lbl_3_common_bss_350E4._04 != NULL) {
            HeapFreeLow(lbl_3_common_bss_350E4._04);
        }
        if (lbl_3_common_bss_350E4._00 != NULL) {
            HeapFreeLow(lbl_3_common_bss_350E4._00);
        }
        if (lbl_8036E548._006C != NULL) {
            for (i = lbl_3_common_bss_350E4._6D; i != 0; i--) {
                fn_800B4278(lbl_8036E548._006C[i - 1]._34);
            }
            HeapFreeLow(lbl_8036E548._006C);
            lbl_8036E548._006C = NULL;
        }
        if (lbl_3_common_bss_350E4._34 != NULL) {
            HeapFreeLow(lbl_3_common_bss_350E4._34);
        }
        for (i = 4; i != 0; i--) {
            if (lbl_3_common_bss_350E4._20[i - 1] != NULL) {
                HeapFreeLow(lbl_3_common_bss_350E4._20[i - 1]);
            }
        }
        if (lbl_3_common_bss_350E4._38 != NULL) {
            HeapFreeLow(lbl_3_common_bss_350E4._38);
        }
        lbl_8036E548._3088 = 0;
        TextureScrollTaskStop();
        fn_3_16E328();
        ClearCameraSetupHook();
        ClearModelFrameCallbacks();
        StadiumReleaseScratchTexture();
        memset(&lbl_3_common_bss_350E4, 0, sizeof(lbl_3_common_bss_350E4));
        lbl_3_bss_1901 = 1;
    }
}

// .text:0x000B9534 size:0xB8 mapped:0x806F85C8
u8* StadiumClaimScratchTexture(s32 width, s32 height, GXTexObj* obj) {
    if (lbl_3_bss_1902 != 0 || obj == NULL) {
        return NULL;
    }
    lbl_3_bss_1902 = 1;
    GXInitTexObj(obj, lbl_3_bss_1940, width, height, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return lbl_3_bss_1940;
}

// .text:0x000B9524 size:0x10 mapped:0x806F85B8
void StadiumReleaseScratchTexture(void) {
    lbl_3_bss_1902 = 0;
}

// .text:0x000B9510 size:0x14 mapped:0x806F85A4
void StadiumQueueTevDirectReset(s32 idx) {
    lbl_3_data_11168[idx] = 1;
}

// .text:0x000B950C size:0x4 mapped:0x806F85A0
void fn_3_B950C(void) {
    return;
}

// .text:0x000B93CC size:0x140 mapped:0x806F8460
void StadiumObjsTick(void) {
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
        ClearAllContactSlots();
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
void StadiumObjSetSorted(void) {
    lbl_3_common_bss_350E4._6C = g_GameLogic.gameStatus == 2;
}

// .text:0x000B91C8 size:0x1D4 mapped:0x806F825C
StadiumObjectCollision* StadiumHazardGetMatrix(int stadium, s32 object, Mtx mtx) {
    if (stadium == STADIUM_ID_BOWSERS_CASTLE) {
        return StaC1HazardMatrix(object, mtx);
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
        return BuildControlMatrix(object, mtx);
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
        return StaC5HazardMatrix(object, mtx);
    } else if (stadium == STADIUM_ID_TOY_FIELD) {
        return StaC6HazardMatrix(object, mtx);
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
void StadiumObjsSnapshot(void) {
    memcpy(lbl_3_common_bss_350E4._04, lbl_3_common_bss_350E4._00,
           lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
    lbl_3_common_bss_350E4.savedRandomSeed = lbl_3_common_bss_350E4.randomSeed;
}

// .text:0x000B908C size:0x98 mapped:0x806F8120
void StadiumObjsSave(void) {
    if (lbl_3_bss_1904 == NULL) {
        lbl_3_bss_1904 = _OSAllocFromHeap(0x20, lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
        memcpy(lbl_3_bss_1904, lbl_3_common_bss_350E4._00, lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
    }
    memcpy(lbl_3_common_bss_350E4._00, lbl_3_common_bss_350E4._04,
           lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
    lbl_3_common_bss_350E4.randomSeed = lbl_3_common_bss_350E4.savedRandomSeed;
}

// .text:0x000B902C size:0x60 mapped:0x806F80C0
void StadiumObjsRestore(void) {
    if (lbl_3_bss_1904 != NULL) {
        memcpy(lbl_3_common_bss_350E4._00, lbl_3_bss_1904, lbl_3_common_bss_350E4._30 * sizeof(StadiumObject1D58));
        HeapFreeLow(lbl_3_bss_1904);
        lbl_3_bss_1904 = NULL;
    }
}

// .text:0x000B8C08 size:0x424 mapped:0x806F7C9C
void StadiumObjsPrepareFrame(Mtx view) {
    Mtx m;
    Mtx mv;
    StadiumObject1D58* obj;
    ModelActor1D58* actor;
    StadiumSort1D58* sort;
    s32 i;

    if (lbl_3_common_bss_350E4._38 == NULL) {
        return;
    }
    StadiumQueueFrameDraw(StadiumObjsDraw);
    SetModelFrameCallback(StadiumObjsDraw);
    for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
        obj = &lbl_3_common_bss_350E4._00[i];
        if (!obj->_90_7 || obj->_74 == NULL) {
            continue;
        }
        actor = obj->_74->actor;
        ACTSetBoneRange(obj->_74->actor, obj->_74->_64, obj->_74->_66);
        ACTBuildBoneRange(actor);
        fn_800B313C(actor);
        CTRLBuildMatrix(&obj->control, m);
        PSMTXCopy(m, obj->_44);
        PSMTXConcat(view, obj->_44, mv);
        if (obj->_94 != 0) {
            if (obj->_96 == -1) {
                ViewMtxBillboardAt(obj->_44, view, obj->_44);
            } else {
                ModelJointBillboard(obj->_74, mv, obj->_96);
            }
        }
        obj->_93 = (obj->_93 & 0xFC) | ACTCullTest(0, obj->_74->actor, mv);
        if (obj->_9A != 0) {
            Vec offset = { 0.0f, 0.0f, 0.0f };

            PSMTXMultVec(m, &offset, &offset);
            AddShadowBoundsPoint(offset);
        }
        if (obj->_8C != NULL && lbl_80366158._28 == 0 && obj->_93 != 0) {
            AnimCursor_Advance(obj->_8C->_0C);
            AnimApplyKeys(obj->_74, obj->_8C->_2C, obj->_8C->_0C, -1);
        }
    }
    if (g_d_GameSettings.StadiumID == STADIUM_ID_WARIO_PALACE && g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        StaC2SortObjsByDepth(view, lbl_3_common_bss_350E4._14);
    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_DK_JUNGLE && g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES) {
        BuildSlotEntryList(view, lbl_3_common_bss_350E4._14);
    } else if (g_d_GameSettings.StadiumID == STADIUM_ID_TOY_FIELD) {
        fn_3_E7388(view, lbl_3_common_bss_350E4._14);
    } else {
        StadiumObjsDepthSort(view, lbl_3_common_bss_350E4._14);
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
void StadiumObjsDraw(MtxPtr view, s32 arg1, u32 arg2) {
    LITObj lit;
    Mtx m;
    Mtx mv;
    Vec dir;
    GXColor ambient;
    GXColor ambient2;
    StadiumObject1D58* obj;
    LightPos* lights;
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
    GXSetProjection(fn_80052768_getCamera(GetCurrentCamera())->proj, GX_PERSPECTIVE);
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
        LITSetAmbientOverride(1, ambient);
        for (j = 0; j < 4; j++) {
            LITXForm(lbl_3_common_bss_350E4._20[j], view);
        }
        CTRLBuildMatrix(&obj->control, m);
        PSMTXInverse(m, m);
        lit = *lbl_3_common_bss_350E4._20[0];
        PSMTXMultVecSR(m, &lit._58, &lit._58);
        DOSetLight(&lit);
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
        ActorObjectDraw(obj->_74, mv);
        for (j = 0; j < 16; j++) {
            if (lbl_3_data_11168[j] != 0) {
                GXSetTevDirect(j);
                lbl_3_data_11168[j] = 0;
            }
        }
        LITSetAmbientOverride(1, ambient2);
        if (obj->_88 != NULL) {
            obj->_88(obj);
        }
    }
    DOSetLight(lbl_3_common_bss_350E4._20[0]);
}

// .text:0x000B867C size:0x1AC mapped:0x806F7710
void StadiumObjsDepthSort(Mtx view, StadiumSort1D58* sort) {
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
        tmp = HeapAllocHigh(0x20, (lbl_3_common_bss_350E4._30 - m) * sizeof(StadiumSort1D58));
        MergeSort(&sort[m], tmp, lbl_3_common_bss_350E4._30 - m, sizeof(StadiumSort1D58), StadiumDepthCompare);
        HeapFreeHigh(tmp);
    } else {
        for (i = 0; i < lbl_3_common_bss_350E4._30; i++) {
            sort[i].index = i;
        }
    }
}

// .text:0x000B8658 size:0x24 mapped:0x806F76EC
s32 StadiumDepthCompare(const void* a, const void* b) {
    f32 da = ((const StadiumSort1D58*)a)->depth;
    f32 db = ((const StadiumSort1D58*)b)->depth;

    if (da < db) {
        return -1;
    }
    return da > db;
}

// .text:0x000B85DC size:0x7C mapped:0x806F7670
void StadiumObjGetBounds(s32 area, Vec* min, Vec* max) {
    memcpy(min, &lbl_3_common_bss_350E4._48[area * 2], sizeof(Vec));
    memcpy(max, &lbl_3_common_bss_350E4._48[area * 2 + 1], sizeof(Vec));
}

// .text:0x000B85A8 size:0x34 mapped:0x806F763C
u32 StadiumObjGetIndexRange(s32 area, s32** objects) {
    *objects = &lbl_3_common_bss_350E4._44[lbl_3_common_bss_350E4._40[area]];
    return lbl_3_common_bss_350E4._3C[area];
}

// .text:0x000B8574 size:0x34 mapped:0x806F7608
void BoundsReset(void) {
    lbl_3_bss_1910[0].x = 10000.0f;
    lbl_3_bss_1910[0].y = 10000.0f;
    lbl_3_bss_1910[0].z = 10000.0f;
    lbl_3_bss_1910[1].x = -10000.0f;
    lbl_3_bss_1910[1].y = -10000.0f;
    lbl_3_bss_1910[1].z = -10000.0f;
}

// .text:0x000B8464 size:0x110 mapped:0x806F74F8
void BoundsAddModel(Mtx mtx, StadiumObjectCollision* collision) {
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
void BoundsGet(Vec* min, Vec* max) {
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
            StadiumSetDecalCtrl(obj);
            StadiumObjDrawDecalSkin(obj->_74, GetShadowState()->_14->_40);
        }
    }
    fn_8003A548(NULL);
}

// .text:0x000B828C size:0xC mapped:0x806F7320
void StadiumSetDecalCtrl(StadiumObject1D58* obj) {
    lbl_3_bss_190C = obj;
}

// .text:0x000B827C size:0x10 mapped:0x806F7310
StadiumObject1D58* fn_3_B827C(void) {
    return lbl_3_bss_190C;
}

// .text:0x000B8184 size:0xF8 mapped:0x806F7218
void StadiumObjDrawDecalSkin(void* slot, Mtx view) {
    StadiumModel1D58* model = slot;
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
            DrawDecalModel(actor->skinObject, mv, 1);
        } else {
            DOVARenderSkin(actor->skinObject, mv, actor->skinMtxArray, actor->skinInvTransposeMtxArray, 0, NULL);
        }
    }
    while (bone != NULL) {
        if (bone->_014 != NULL) {
            DOSetWorldMatrix(bone->_014, bone->_0EC);
            DrawDecalModel(bone->_014, mv, 0);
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
s32 StadiumPlaySoundAtRandomAngle(u32 id, s32 arg1) {
    Vec pos = { 0.0f, 0.0f, 37.0f };
    f32 angle = 0.017453292f * lbl_3_data_11178[rand() % 5];

    pos.x += 100.0f * (f32)cos(angle);
    pos.y += -30.0f;
    pos.z += 100.0f * (f32)sin(angle);
    return SoundAddEmitter(id, &pos, NULL, arg1);
}

// .text:0x000B7F70 size:0x58 mapped:0x806F7004
s16 RandomIntBelow(s16 range) {
    if (range < 0) {
        range *= -1;
    }
    lbl_3_common_bss_350E4.randomSeed = (lbl_3_common_bss_350E4.randomSeed * 5 + 1) % 32768;
    return lbl_3_common_bss_350E4.randomSeed % range;
}
