#include "game/rep_1F58.h"
#include "static/scene.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_1F58
#include "header_rep_data.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"

typedef struct {
    /* 0x00 */ s16 id; // actor index, -1 when free
    /* 0x02 */ s16 timer;
    /* 0x04 */ VecXYZ _04;
    /* 0x10 */ VecXYZ _10;
    /* 0x1C */ f32 _1C;
} UnkSlot; // size: 0x20

typedef struct {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ s32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34;
    /* 0x38 */ s32 _38;
    /* 0x3C */ s32 _3C;
} UnkSlotParams; // size: 0x40

typedef struct {
    /* 0x00 */ u8 _00[0x12];
    /* 0x12 */ u16 _12;
    /* 0x14 */ u32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ u8 _20;
} UnkTrailTask;

typedef struct {
    /* 0x00 */ u8 _00[0x12];
    /* 0x12 */ u16 _12;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
} UnkFadeTask;

typedef struct {
    /* 0x000 */ u8 _000[0x34];
    /* 0x034 */ VecXYZ _034;
    /* 0x040 */ u8 _040[0x5C - 0x40];
    /* 0x05C */ void* _05C;
    /* 0x060 */ u8 _060[0x252 - 0x60];
    /* 0x252 */ s8 _252;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 _254;
} UnkActor1F58;

typedef struct {
    /* 0x00 */ u8 _00[0x98];
    /* 0x98 */ u8 _98;
    /* 0x99 */ u8 _99;
} UnkModel1F58;

typedef struct {
    /* 0x00 */ UnkModel1F58* _00;
} UnkModelRef1F58;

typedef struct {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ UnkModelRef1F58 _34;
} UnkObject1F58;

typedef struct Rep1F58Effect {
    /* 0x00 */ u32 _00;
    /* 0x04 */ void (*callback)(struct Rep1F58Effect* effect);
    /* 0x08 */ VecXYZ pos;
    /* 0x14 */ u32 frame;
} Rep1F58Effect; // size: 0x18

typedef struct {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ u8 _08[0xC - 0x8];
    /* 0x0C */ s16 _0C;
    /* 0x0E */ u8 _0E[0x18 - 0xE];
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _1A[0x20 - 0x1A];
    /* 0x20 */ u32 _20;
    /* 0x24 */ u8 _24[0x5C - 0x24];
} UnkAnim1F58; // size: 0x5C

typedef struct {
    /* 0x00 */ u8 _00[0x40];
    /* 0x40 */ Mtx _40;
} UnkCamera1F58;

extern struct {
    /* 0x0000 */ u8 _0000[0x2C50];
    /* 0x2C50 */ UnkActor1F58* _2C50[13];
} lbl_8036E548;

extern struct {
    /* 0x000 */ u8 _000[0x4];
    /* 0x004 */ s32 _004;
    /* 0x008 */ u8 _008[0x10 - 0x8];
    /* 0x010 */ UnkObject1F58* _010;
    /* 0x014 */ u8 _014[0x20 - 0x14];
    /* 0x020 */ UnkAnim1F58 _020[2];
    /* 0x0D8 */ u8 _0D8[0x3AC - 0xD8];
    /* 0x3AC */ u32 _3AC;
    /* 0x3B0 */ u8 _3B0[0x434 - 0x3B0];
    /* 0x434 */ VecXYZ _434;
    /* 0x440 */ u8 _440[0x467 - 0x440];
    /* 0x467 */ u8 _467;
    /* 0x468 */ u8 _468[0x477 - 0x468];
    /* 0x477 */ u8 _477[2];
} lbl_3_common_bss_35154;

extern u8 lbl_803CBBC0;
extern void* lbl_803CC1B8;

// MWCC lays out initialized .data statics in order of declaration
static u8 lbl_3_data_17248[2] = { 80, 80 };
static f32 lbl_3_data_1724C[3] = { 18.849556f, 18.849556f, 37.699112f };
static u8 lbl_3_data_17258[2][3] = { { 0xFF, 0xF7, 0x88 }, { 0xFF, 0xF7, 0x88 } };
static UnkSlot lbl_3_data_17260[2] = { { -1 }, { -1 } };
static s32 lbl_3_data_172A0 = 250000;
static s32 lbl_3_data_172A4 = 150000;
static s32 lbl_3_data_172A8 = 4;
static UnkSlotParams lbl_3_data_172AC = { 0, 3, 30, 8000, 10, 20, 1, 15, 99000, 99800, -500, -899, 255, 20, 10, -1 };
static s32 lbl_3_data_172EC[54][2] = {
    { 129999, 250000 }, { 129999, 250000 }, { 150000, 270000 }, { 80000, 250000 },
    { 150000, 250000 }, { 150000, 250000 }, { 129999, 250000 }, { 60000, 250000 },
    { 60000, 250000 }, { 150000, 280000 }, { 150000, 259999 }, { 150000, 259999 },
    { 100000, 250000 }, { 50000, 250000 }, { 150000, 250000 }, { 60000, 250000 },
    { 60000, 250000 }, { 120000, 250000 }, { 70000, 250000 }, { 100000, 250000 },
    { 129999, 250000 }, { 150000, 259999 }, { 150000, 259999 }, { 150000, 259999 },
    { 100000, 250000 }, { 100000, 250000 }, { 100000, 250000 }, { 150000, 250000 },
    { 60000, 250000 }, { 60000, 250000 }, { 60000, 250000 }, { 60000, 250000 },
    { 60000, 250000 }, { 100000, 250000 }, { 100000, 250000 }, { 100000, 250000 },
    { 100000, 250000 }, { 150000, 250000 }, { 129999, 290000 }, { 80000, 250000 },
    { 60000, 250000 }, { 60000, 250000 }, { 100000, 250000 }, { 129999, 250000 },
    { 60000, 250000 }, { 60000, 250000 }, { 60000, 250000 }, { 60000, 250000 },
    { 100000, 250000 }, { 100000, 250000 }, { 100000, 250000 }, { 100000, 250000 },
    { 150000, 250000 }, { 150000, 250000 },
};
static f32 lbl_3_data_1749C = 95.0f;
static UnkTrailTask* lbl_3_data_174A0[2] = { NULL, NULL };
static Rep1F58Effect lbl_3_data_174A8[2][2] = {
    { { 0, StadiumFxStarSwingDrawEntry }, { 0, StadiumFxStarSwingDrawEntry } },
    { { 0, StadiumFxStarSwingDrawEntry }, { 0, StadiumFxStarSwingDrawEntry } },
};

extern UnkActor1F58* fn_80011570(void);
extern s32 GetCurrentCamera(void);
extern UnkCamera1F58* GetCameraSnapshot(s32);
extern int AnimCursor_Advance(UnkAnim1F58*);
extern void AnimApplyKeys(UnkModelRef1F58*, u32, UnkAnim1F58*, s32);
extern void SpawnSpray(VecXYZ*, const VecXYZ*, UnkSlotParams*, f32, u8);
extern void fn_80027918(u8, f32);
extern void GraphicAddToDrawList(s32, void*);
extern void fn_800B0A14_removeQueue(void);
extern void* fn_800B0A5C_insertQueue(void (*)(void), s32);
extern void ACTSetAnimSpeed(UnkModel1F58*, f32);
extern void ACTSetAnimTime(UnkModel1F58*, f32);
extern void ActorObjectUpdateBones(UnkModelRef1F58*);
extern void ActorObjectDraw(UnkModelRef1F58*, Mtx);

// MWCC lays out these statics in reverse order of declaration
static u8 lbl_3_bss_9D40[0x40] ATTRIBUTE_ALIGN(32);
static GXTexObj lbl_3_bss_9D20;

// .text:0x000C1930 size:0x34 mapped:0x807009C4
s32 StadiumFxStarSwingFindSlot(s32 id) {
    s32 i = 1;

    do {
        if (id == lbl_3_data_17260[i].id) {
            break;
        }
    } while (i-- != 0);
    return i;
}

// .text:0x000C1770 size:0x1C0 mapped:0x80700804
void StadiumFxStarSwingClaimSlot(s32 idx) {
    UnkActor1F58* actor = lbl_8036E548._2C50[idx];
    s32 i;
    s32 ch;

    if (actor != NULL) {
        i = StadiumFxStarSwingFindSlot(-1);
        if (i >= 0) {
            lbl_3_data_172AC._00 = lbl_3_common_bss_35154._004;
            lbl_3_data_17260[i].id = idx;
            lbl_3_data_17260[i]._10.x = actor->_034.x;
            lbl_3_data_17260[i]._10.z = actor->_034.z;
            lbl_3_data_17260[i]._10.y = -(lbl_3_data_172EC[actor->_252][0] / 100000.0f);
            memcpy(&lbl_3_data_17260[i]._04, &lbl_3_data_17260[i]._10, sizeof(VecXYZ));
            lbl_3_data_17260[i].timer = 0;
            ch = 0x18;
            if (i != 0) {
                ch = 0x17;
            }
            fn_80027918(ch, 0.0f);
            StadiumFxStarSwingTexInit();
            lbl_3_common_bss_35154._477[i] = 0;
        }
    }
}

// The first row stores alpha and red. The second stores green and blue.
// Keeping the row offset in the caller preserves the registers across memcpy.
static inline void writeSlotTexture(s32 idx, u8 r, u8 g, u8 b, u8 a, int* offset) {
    s32 row2;
    u8* secondByte = &lbl_3_bss_9D40[1];

    *offset = idx * 16;

    lbl_3_bss_9D40[*offset] = a;
    lbl_3_bss_9D40[*offset + 1] = r;
    *(u16*)&lbl_3_bss_9D40[*offset + 2] = *(u16*)&lbl_3_bss_9D40[*offset];
    *(u32*)&lbl_3_bss_9D40[*offset + 4] = *(u32*)&lbl_3_bss_9D40[*offset];
    memcpy(&lbl_3_bss_9D40[*offset + 8], &lbl_3_bss_9D40[*offset], 8);
    row2 = *offset + 0x20;
    lbl_3_bss_9D40[row2] = g;
    secondByte[row2] = b;
    *(u16*)&lbl_3_bss_9D40[*offset + 0x22] = *(u16*)&lbl_3_bss_9D40[row2];
    *(u32*)&lbl_3_bss_9D40[*offset + 0x24] = *(u32*)&lbl_3_bss_9D40[row2];
    memcpy(&lbl_3_bss_9D40[*offset + 0x28], &lbl_3_bss_9D40[row2], 8);
    DCStoreRange(lbl_3_bss_9D40, sizeof(lbl_3_bss_9D40));
}

static inline u8 readSlotBlue(s32 i, BOOL full, u32* value) {
#ifdef __MWERKS__
    BOOL nullPosition = *value == 0;
    BOOL charged = full == TRUE;
    (void)nullPosition;
    (void)charged;
#endif
    *value = lbl_3_data_17258[i][2];
    return (u8)*value;
}

// .text:0x000C1344 size:0x42C mapped:0x807003D8
#ifdef __MWERKS__
// The position and blue channel share r27. The discarded checks keep the
// flag and slot offset live through the two inlined texture updates.
#pragma push
#pragma opt_lifetimes off
#pragma opt_dead_assignments off
#endif
void StadiumFxStarSwingUpdate(s32 idx, f32 chargeUp, f32 chargeDown, BOOL full) {
    u32 positionOrBlue;
    u8 blue;
#ifdef __MWERKS__
    u32 slotOffset;
#endif
    u8 alpha;
    int offset;
    UnkActor1F58* actor;
    UnkSlot* slot;
    s32 i;
    s32 ch;

    if (lbl_80366158._28 != 0) {
        return;
    }
    actor = lbl_8036E548._2C50[idx];
    if (actor == NULL) {
        return;
    }
    i = StadiumFxStarSwingFindSlot(idx);
    if (i < 0) {
        return;
    }
    slot = &lbl_3_data_17260[i];
#ifdef __MWERKS__
    slotOffset = i * sizeof(UnkSlot);
    {
        BOOL charged = full == TRUE;
        (void)charged;
    }
    positionOrBlue = (u32)&slot->_04;
#endif
    getAnimRelatedCoordinates(idx, 4, &slot->_04);
    if (chargeUp > 0.0f && chargeUp < lbl_3_data_1749C) {
        if (lbl_3_data_17260[i].timer-- == 0) {
            lbl_3_data_17260[i].timer = lbl_3_data_172AC._1C;
            {
                VecXYZ* to = &slot->_10;
                UnkSlotParams* params = &lbl_3_data_172AC;
#ifdef __MWERKS__
                const VecXYZ* from = (VecXYZ*)positionOrBlue;
#else
                const VecXYZ* from = &slot->_04;
#endif
                f32 scale = lbl_3_data_172A0 / 100000.0f;

                ch = 0x18;
                if (i != 0) {
                    ch = 0x17;
                }
                SpawnSpray(to, from, params, scale, ch);
            }
            actor->_05C = StadiumFxStarSwingTevHook;
        }
    }
    sin(chargeUp * lbl_3_data_1724C[i] / 100.0f);
    if (chargeUp < 100.0f) {
        alpha = lbl_3_data_17248[i] * (0.5 * sin(chargeUp * lbl_3_data_1724C[i] / 100.0f) + 0.5);
        blue = readSlotBlue(i, full, &positionOrBlue);
        writeSlotTexture(i, lbl_3_data_17258[i][0], lbl_3_data_17258[i][1], blue, alpha, &offset);
        lbl_3_data_17260[i]._1C = chargeUp;
    } else {
        alpha = lbl_3_data_17248[i] * (0.5 * sin(chargeDown * lbl_3_data_1724C[i] / 100.0f) + 0.5);
        blue = readSlotBlue(i, full, &positionOrBlue);
        writeSlotTexture(i, lbl_3_data_17258[i][0], lbl_3_data_17258[i][1], blue, alpha, &offset);
        lbl_3_data_17260[i]._1C = chargeDown;
    }
    if (full && lbl_3_common_bss_35154._477[i] == 0) {
        lbl_3_common_bss_35154._477[i] = 1;
        StadiumFxStarSwingDrawStart(i);
    }
#ifdef __MWERKS__
    {
        BOOL noBlue = positionOrBlue == 0;
        BOOL firstSlot = slotOffset == 0;
        BOOL pending = full == 0;
        (void)noBlue;
        (void)firstSlot;
        (void)pending;
    }
#endif
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x000C11CC size:0x178 mapped:0x80700260
void StadiumFxStarSwingStop(s32 idx, BOOL remove) {
    UnkActor1F58* actor;
    UnkFadeTask* task;
    s32 ch;
    s32 i = StadiumFxStarSwingFindSlot(idx);

    if (i >= 0) {
        if (remove) {
            actor = lbl_8036E548._2C50[idx];
            if (actor != NULL) {
                actor->_05C = NULL;
            }
            lbl_3_data_17260[i].id = -1;
            ch = 0x18;
            if (i != 0) {
                ch = 0x17;
            }
            fn_80027918(ch, 0.0f);
        } else {
            task = fn_800B0A5C_insertQueue(StadiumFxStarSwingFadeTask, ((UnkFadeTask*)lbl_803CC1B8)->_12);
            task->_14 = idx;
            task->_15 = lbl_3_data_17248[i] *
                        (0.5 * sin(lbl_3_data_1724C[i] * lbl_3_data_17260[i]._1C / 100.0f) + 0.5);
            task->_16 = 10;
        }
    }
}

// .text:0x000C1004 size:0x1C8 mapped:0x80700098
void StadiumFxStarSwingFadeTask(void) {
    int offset;
    UnkFadeTask* task = lbl_803CC1B8;
    UnkActor1F58* actor = lbl_8036E548._2C50[task->_14];
    s32 i = StadiumFxStarSwingFindSlot(task->_14);
    s32 ch;

    if (i >= 0) {
        if (--task->_16 == 0) {
            if (actor != NULL) {
                actor->_05C = NULL;
            }
            lbl_3_data_17260[i].id = -1;
            fn_800B0A14_removeQueue();
        }
        writeSlotTexture(i, lbl_3_data_17258[i][0], lbl_3_data_17258[i][1], lbl_3_data_17258[i][2],
                         task->_15 * task->_16 / 10, &offset);
        ch = 0x18;
        if (i != 0) {
            ch = 0x17;
        }
        fn_80027918(ch, task->_16 / 10.0f);
    }
}

// .text:0x000C0F8C size:0x78 mapped:0x80700020
void StadiumFxStarSwingTexInit(void) {
    GXInitTexObj(&lbl_3_bss_9D20, lbl_3_bss_9D40, 4, 4, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&lbl_3_bss_9D20, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

// .text:0x000C0DD8 size:0x1B4 mapped:0x806FFE6C
void StadiumFxStarSwingTevHook(void* arg0, s32* tevStage, s32* texCoord, s32* texMap, u8* arg4, u8* arg5) {
    Mtx mtx;
    s32 i = StadiumFxStarSwingFindSlot(fn_80011570()->_254);

    if (i >= 0) {
        GXLoadTexObj(&lbl_3_bss_9D20, *texMap);
        memset(mtx, 0, sizeof(Mtx));
        mtx[0][3] = 0.0f;
        mtx[1][3] = i;
        GXLoadTexMtxImm(mtx, *texMap * 3 + GX_TEXMTX0, GX_MTX2x4);
        GXSetTexCoordGen2(*texCoord, GX_TG_MTX2X4, GX_TG_TEX0, *texMap * 3 + GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
        GXSetTevOrder(*tevStage, *texCoord, *texMap, GX_COLOR0A0);
        GXSetTevColorIn(*tevStage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_CPREV);
        GXSetTevColorOp(*tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(*tevStage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevAlphaOp(*tevStage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        (*tevStage)++;
        (*texMap)++;
        (*arg5)++;
        (*arg4)++;
    }
}

// .text:0x000C0D10 size:0xC8 mapped:0x806FFDA4
void StadiumFxStarSwingSetColor(s32 idx, u8 r, u8 g, u8 b, u8 a) {
    int offset;

    writeSlotTexture(idx, r, g, b, a, &offset);
}

// .text:0x000C0CE8 size:0x28 mapped:0x806FFD7C
void StadiumFxStartStarSwing(int type, f32 x, f32 y, f32 z) {
    lbl_3_common_bss_35154._434.x = x;
    lbl_3_common_bss_35154._434.y = y;
    lbl_3_common_bss_35154._434.z = z;
    lbl_3_common_bss_35154._467 = type;
    lbl_3_common_bss_35154._3AC |= 0x100;
}

// .text:0x000C0C4C size:0x9C mapped:0x806FFCE0
void StadiumFxStarSwingDrawStart(s32 idx) {
    UnkTrailTask* task = fn_800B0A5C_insertQueue(StadiumFxStarSwingDrawTask, 1);

    task->_14 = 0;
    task->_1C = lbl_3_data_17260[idx].id;
    task->_20 = 0;
    for (idx = 0; idx < 2; idx++) {
        if (lbl_3_data_174A0[idx] == NULL) {
            lbl_3_data_174A0[idx] = task;
            task->_18 = idx;
            break;
        }
    }
}

// .text:0x000C0AD8 size:0x174 mapped:0x806FFB6C
void StadiumFxStarSwingDrawTask(void) {
    UnkTrailTask* task = lbl_803CC1B8;
    UnkActor1F58* actor = lbl_8036E548._2C50[task->_1C];

    if (task->_20 == 0 && actor != NULL) {
        GraphicAddToDrawList(0, &lbl_3_data_174A8[task->_18][lbl_803CBBC0]);
        lbl_3_data_174A8[task->_18][lbl_803CBBC0].frame = task->_14;
        lbl_3_data_174A8[task->_18][lbl_803CBBC0].pos.x = actor->_034.x;
        lbl_3_data_174A8[task->_18][lbl_803CBBC0].pos.y = actor->_034.y;
        lbl_3_data_174A8[task->_18][lbl_803CBBC0].pos.z = actor->_034.z;
        if (lbl_80366158._28 == 0) {
            task->_14++;
        }
    } else {
        lbl_3_data_174A0[task->_18] = NULL;
        fn_800B0A14_removeQueue();
    }
    if (task->_14 >= lbl_3_common_bss_35154._020[0]._18) {
        lbl_3_data_174A0[task->_18] = NULL;
        fn_800B0A14_removeQueue();
    }
}

// .text:0x000C095C size:0x17C mapped:0x806FF9F0
void StadiumFxStarSwingDrawEntry(Rep1F58Effect* effect) {
    Mtx mtx;
    u32 animIds[2];
    UnkAnim1F58* anims[2];
    UnkModelRef1F58* model = &lbl_3_common_bss_35154._010->_34;
    s32 i;

    animIds[0] = lbl_3_common_bss_35154._020[0]._20;
    anims[0] = &lbl_3_common_bss_35154._020[0];
    animIds[1] = lbl_3_common_bss_35154._020[1]._20;
    anims[1] = &lbl_3_common_bss_35154._020[1];
    PSMTXTrans(mtx, effect->pos.x, effect->pos.y, effect->pos.z);
    PSMTXConcat(GetCameraSnapshot(GetCurrentCamera())->_40, mtx, mtx);
    i = 1;
    do {
        anims[i]->_00 = 0.0f;
        anims[i]->_0C = 0;
        anims[i]->_04 = effect->frame;
        AnimCursor_Advance(anims[i]);
        AnimApplyKeys(model, animIds[i], anims[i], -1);
    } while (i-- != 0);
    model->_00->_99 = 1;
    ACTSetAnimTime(model->_00, effect->frame);
    ACTSetAnimSpeed(model->_00, 1.0f);
    ActorObjectUpdateBones(model);
    model->_00->_98 = 0xFF;
    ActorObjectDraw(model, mtx);
}

// .text:0x000C0854 size:0x108 mapped:0x806FF8E8
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void StadiumFxStarSwingReset(void) {
    UnkActor1F58* actor;
    s32 i;
    s32 j;
    s32 ch;

    for (i = 0; i < 2; i++) {
        if (lbl_3_data_174A0[i] != NULL) {
            lbl_3_data_174A0[i]->_20 = 1;
        }
        if (lbl_3_data_17260[i].id >= 0) {
            j = StadiumFxStarSwingFindSlot(lbl_3_data_17260[i].id);
            if (j >= 0) {
                actor = lbl_8036E548._2C50[lbl_3_data_17260[i].id];
                if (actor != NULL) {
                    actor->_05C = NULL;
                }
                lbl_3_data_17260[j].id = -1;
#ifdef __MWERKS__
                // The slot comparison keeps the release offset in r4.
                {
                    BOOL earlierSlot = i > j;
                    (void)earlierSlot;
                }
#endif
                ch = 0x18;
                if (j != 0) {
                    ch = 0x17;
                }
                fn_80027918(ch, 0.0f);
            }
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif
