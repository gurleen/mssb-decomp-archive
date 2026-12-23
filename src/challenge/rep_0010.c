#define SQRT2_LINKAGE extern
#include "challenge/rep_0010.h"
#include "static/static_800A8518.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/pad.h"
#include "C3/anim.h"
#include "challenge/rep_0138.h"
#include "challenge/rep_0250.h"
#include "challenge/rep_02A8.h"
#include "challenge/rep_0610.h"
#include "challenge/rep_74A0.h"
#include "challenge/rep_7730.h"
#include "challenge/rep_7A28.h"
#include "challenge/rep_7BA0.h"
#include "challenge/rep_7BF0.h"
#include "static/dvd_work.h"

typedef struct Task0010 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ struct Task0010* _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ s16 _14;
    /* 0x16 */ s16 _16;
} Task0010;

// The model viewer task run by FileStreamCheckTask
typedef struct ViewTask0010 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ Task0010* _04;
    /* 0x08 */ u8 _08[0x14 - 0x8];
    /* 0x14 */ void* _14;
    /* 0x18 */ u8 _18;
} ViewTask0010;

// The task of the unused loader chain BackdropQuadLoad, BackdropQuadConvert and BackdropQuadTask
typedef struct LoadTask0010 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0x14 - 0x4];
    /* 0x14 */ void* _14;
    /* 0x18 */ void* _18;
} LoadTask0010;

typedef struct Model0010 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u32 _10;
} Model0010;

// A texture file: a count, then 0x20-byte entries
typedef struct Tex0010 {
    /* 0x00 */ s32 _00;
    /* 0x04 */ struct {
        u8 _00[0x20];
    } _04[1];
} Tex0010;

typedef struct Draw0010 {
    /* 0x00 */ s32 _00;
    /* 0x04 */ void (*_04)(struct Draw0010* draw);
    /* 0x08 */ Tex0010* _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ u32 _10;
    /* 0x14 */ GXColor _14;
} Draw0010; // size: 0x18

extern void* lbl_803CC1B8;
extern u8 lbl_803CBBC0;

extern void* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
extern void TaskPoolSetFunc(void (*callback)(void));
extern void GraphicAddToDrawList(s32 arg0, void* arg1);
extern void* ARAMTransfer(void* entry, int arg1, int arg2, u32 aram);
extern void convertTextureHeader(void* tex);
extern void resetAllDrawingStructs(void);
extern void LoadActorLayout(void* layout);
extern void convertGeometryAndSknHeader(void* geo, void* skn);
extern void haveActLayoutPointToGeoHeader(void* layout, void* geo);
extern void AnimHdr_Relocate(void* anim);
extern void SetDisplayStateTexture(void* tex, s32 arg1, s32 arg2);
extern void gOz_GXSetTexture(s32 arg0, s32 arg1, s32 arg2);
extern void fn_800B0A14_removeQueue(void);
extern u8 lbl_800F1D78[][16];
extern void StartRootTasks(void);

static s32 lbl_1_data_0[7][4] = {
    { 0x40B, 0x40022EF0, 0x07684800, 0x16B18 },
    { 0x40B, 0x40020260, 0x0769B800, 0x12864 },
    { 0x40B, 0x4002FDC0, 0x076AE800, 0x207F8 },
    { 0x40B, 0x40024E2C, 0x076CF000, 0x159AC },
    { 0x40B, 0x4001CB88, 0x076E5000, 0xEE60 },
    { 0x40B, 0x40035BD0, 0x076F4000, 0x257FC },
    { 0x40B, 0x400397CC, 0x07719800, 0x23FF4 },
};
static Draw0010 lbl_1_data_70[2] = {
    { 0, DrawBackdropQuad },
    { 0, DrawBackdropQuad },
};
static s32 lbl_1_data_A0 = 2;
static GXColor lbl_1_data_A4 = { 0xFF, 0xFF, 0xFF, 0xFF };
GXColor lbl_1_data_A8 = { 0x11, 0x77, 0x55, 0x00 };
FileEntry lbl_1_data_AC[15] = {
    { NULL, 0x01070000, 0x00000000, 0x01070000 },
    { NULL, 0x01040000, 0x01070000, 0x01040000 },
    { NULL, 0x01020000, 0x020B0000, 0x01020000 },
    { NULL, 0x01070000, 0x030D0000, 0x01070000 },
    { NULL, 0x01088000, 0x04140000, 0x01088000 },
    { NULL, 0x01040000, 0x051C8000, 0x01040000 },
    { NULL, 0x00A18000, 0x06208000, 0x00A18000 },
    { NULL, 0x00A18000, 0x06C20000, 0x00A18000 },
    { NULL, 0x00AC0000, 0x07638000, 0x00AC0000 },
    { NULL, 0x01010000, 0x080F8000, 0x01010000 },
    { NULL, 0x009A8000, 0x09108000, 0x009A8000 },
    { NULL, 0x00198000, 0x09AB0000, 0x00198000 },
    { NULL, 0x00038000, 0x09C48000, 0x00038000 },
    { NULL, 0x00C40000, 0x09C80000, 0x00C40000 },
    { NULL, 0x00040000, 0x0A8C0000, 0x00040000 },
};

// MWCC lays out .bss in reverse declaration order
struct {
    /* 0x00 */ StreamEntry stream;
    /* 0x50 */ u8 _50[0xC];
} lbl_1_bss_4;
s32 lbl_1_bss_0;

// .text:0x00001948 size:0x24
void TestMenuWaitChild(void) {
    Task0010* task = lbl_803CC1B8;

    if (task->_10 != 0) {
        task->_00 = TestMenuReset;
    }
}

// .text:0x000016A0 size:0x2A8
void TestMenu(void) {
    Task0010* task = lbl_803CC1B8;

    if (lbl_803C77B8[0].repeat == PAD_BUTTON_UP) {
        if (--task->_16 < 0) {
            task->_16 = 9;
        }
    } else if (lbl_803C77B8[0].repeat == PAD_BUTTON_DOWN) {
        if (++task->_16 >= 10) {
            task->_16 = 0;
        }
    } else if (lbl_803C77B8[0].pressed == PAD_BUTTON_A) {
        switch ((u8)task->_16) {
        case 0:
            fn_800B0A5C_insertQueue(StageTestEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 1:
            fn_800B0A5C_insertQueue(SpaniTestMenu, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 2:
            fn_800B0A5C_insertQueue(MotionViewerEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 3:
            fn_800B0A5C_insertQueue(FxEditorEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 4:
            fn_800B0A5C_insertQueue(ModelTestEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 5:
            fn_800B0A5C_insertQueue(SpriteViewerEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 6:
            fn_800B0A5C_insertQueue(SndTestEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 7:
            fn_800B0A5C_insertQueue(SimTestEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 8:
            fn_800B0A5C_insertQueue(MovieTestEnter, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 9:
            fn_800B0A5C_insertQueue(DebugScreenSetup, 10);
            ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitChild;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
            break;
        }
    } else if (lbl_803C77B8[0].pressed == PAD_BUTTON_START) {
        task->_0C->_10 = 1;
    } else if ((lbl_803C77B8[0].held & (PAD_BUTTON_B | PAD_BUTTON_Y)) == (PAD_BUTTON_B | PAD_BUTTON_Y)) {
        task->_00 = TestMenuStartStreamCheck;
    }
}

// .text:0x00001634 size:0x6C
void BackdropQuadLoad(void) {
    if (lbl_803C6CF8.transfer.idle == 1) {
        ((LoadTask0010*)lbl_803CC1B8)->_14 = ARAMTransfer(lbl_1_data_0[3], 0, 0, 0);
        ((LoadTask0010*)lbl_803CC1B8)->_00 = BackdropQuadConvert;
    }
}

// .text:0x000015CC size:0x68
void BackdropQuadConvert(void) {
    LoadTask0010* task = lbl_803CC1B8;

    if (lbl_803C6CF8.transfer.idle == 1) {
        task->_18 = (u8*)task->_14 + *(u32*)task->_14;
        convertTextureHeader(task->_18);
        ((LoadTask0010*)lbl_803CC1B8)->_00 = BackdropQuadTask;
    }
}

// .text:0x00001538 size:0x94
void BackdropQuadTask(void) {
    LoadTask0010* task = lbl_803CC1B8;

    GraphicAddToDrawList(0, &lbl_1_data_70[lbl_803CBBC0]);
    lbl_1_data_70[lbl_803CBBC0]._08 = task->_18;
    lbl_1_data_70[lbl_803CBBC0]._0C = lbl_1_bss_0;
    lbl_1_data_70[lbl_803CBBC0]._10 = lbl_1_data_A0;
    lbl_1_data_70[lbl_803CBBC0]._14 = lbl_1_data_A4;
}

// .text:0x00001240 size:0x2F8
void DrawBackdropQuad(Draw0010* draw) {
    Mtx44 proj;
    Mtx mtx;
    GXColor color;

    SetDisplayStateTexture(&draw->_08->_04[draw->_0C], 0, 0);
    PSMTXIdentity(mtx);
    C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    gOz_GXSetTexture(0, 0, 0);
    color.r = draw->_14.r;
    color.g = draw->_14.g;
    color.b = draw->_14.b;
    color.a = draw->_14.a;
    GXSetChanMatColor(GX_COLOR0A0, color);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_RASA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    if (draw->_10 == 1) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    } else if (draw->_10 == 2) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor1u32(0xFFFFFFFF);
    GXTexCoord2u16(0, 0);
    GXPosition3f32(256.0f, 0.0f, 0.0f);
    GXColor1u32(0xFFFFFFFF);
    GXTexCoord2u16(1, 0);
    GXPosition3f32(256.0f, 256.0f, 0.0f);
    GXColor1u32(0xFFFFFFFF);
    GXTexCoord2u16(1, 1);
    GXPosition3f32(0.0f, 256.0f, 0.0f);
    GXColor1u32(0xFFFFFFFF);
    GXTexCoord2u16(0, 1);
}

// .text:0x000011D0 size:0x70
void TestMenuReset(void) {
    resetAllDrawingStructs();
    StartRootTasks();
    HeapSetBounds(lbl_80366158.moduleHeapLo, lbl_80366158.heapHi);
    GXSetCopyClear(lbl_1_data_A8, 0xFFFFFF);
    ((Task0010*)lbl_803CC1B8)->_00 = TestMenu;
}

// .text:0x00001148 size:0x88
void TestMenuStart(void) {
    Task0010* task = lbl_803CC1B8;

    task->_16 = 0;
    task->_14 = 0;
    resetAllDrawingStructs();
    StartRootTasks();
    HeapSetBounds(lbl_80366158.moduleHeapLo, lbl_80366158.heapHi);
    GXSetCopyClear(lbl_1_data_A8, 0xFFFFFF);
    ((Task0010*)lbl_803CC1B8)->_00 = TestMenu;
}

// .text:0x0000110C size:0x3C
void _prolog(void) {
    TaskPoolSetFunc(TestMenuStart);
    HeapSetBounds(lbl_80366158.moduleHeapLo, lbl_80366158.heapHi);
}

// .text:0x00001108 size:0x4
void _unresolved(void) {}

// .text:0x00001104 size:0x4
void _epilog(void) {}

// .text:0x00000F2C size:0x1D8
void SetDirectDrawMode(s32 mode, s32 frac, s32 normals) {
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (normals != 0) {
        GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_NBT, GX_F32, 0);
    }
    switch (mode) {
    case GX_MODULATE:
    case GX_PASSCLR:
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        if (mode == GX_PASSCLR) {
            break;
        }
    case GX_REPLACE:
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        if (frac == -1) {
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        } else {
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, frac);
        }
        break;
    }
    GXSetTevOrder(GX_TEVSTAGE0, mode == GX_PASSCLR ? GX_TEXCOORD_NULL : GX_TEXCOORD0,
                  mode == GX_PASSCLR ? GX_TEXMAP_NULL : GX_TEXMAP0, mode == GX_REPLACE ? GX_COLOR_NULL : GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(mode != GX_REPLACE);
    GXSetNumTexGens(mode != GX_PASSCLR);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, mode);
}

// .text:0x00000AF4 size:0x438
void DrawGroundGrid(s32 nx, s32 nz, f32 size) {
    s32 i;
    f32 x0;
    f32 x;
    f32 z0;
    f32 w;
    f32 d;

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    w = nx * size;
    d = nz * size;
    x0 = -size * nz / 2.0f;
    z0 = -size * nx / 2.0f;
    x = x0;
    GXBegin(GX_LINES, GX_VTXFMT0, (nz + 1) * 2);
    for (i = nz; i >= 0; i--) {
        GXPosition3f32(x, 0.0f, z0);
        GXColor1u32(0xFFFFFFFF);
        GXPosition3f32(x, 0.0f, z0 + w);
        GXColor1u32(0xFFFFFFFF);
        x += size;
    }
    GXBegin(GX_LINES, GX_VTXFMT0, (nx + 1) * 2);
    for (i = nx; i >= 0; i--) {
        GXPosition3f32(x0, 0.0f, z0);
        GXColor1u32(0xFFFFFFFF);
        GXPosition3f32(x0 + d, 0.0f, z0);
        GXColor1u32(0xFFFFFFFF);
        z0 += size;
    }
}

// .text:0x000005EC size:0x508
void DrawColorTestQuads(void) {
    Mtx44 proj;
    Mtx mtx;

    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, -0.5f);
    GXColor1u32(0x808080FF);
    GXPosition3f32(0.0f, 448.0f, -0.5f);
    GXColor1u32(0x808080FF);
    GXPosition3f32(640.0f, 448.0f, -0.5f);
    GXColor1u32(0x808080FF);
    GXPosition3f32(640.0f, 0.0f, -0.5f);
    GXColor1u32(0x808080FF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(100.0f, 100.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXPosition3f32(50.0f, 150.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXPosition3f32(100.0f, 200.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXPosition3f32(150.0f, 150.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(120.0f, 100.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXPosition3f32(70.0f, 150.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXPosition3f32(120.0f, 200.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXPosition3f32(170.0f, 150.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(120.0f, 220.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXPosition3f32(70.0f, 270.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXPosition3f32(120.0f, 320.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXPosition3f32(170.0f, 270.0f, -0.5f);
    GXColor1u32(0xFF000080);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(100.0f, 220.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXPosition3f32(50.0f, 270.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXPosition3f32(100.0f, 320.0f, -0.5f);
    GXColor1u32(0x00FF0080);
    GXPosition3f32(150.0f, 270.0f, -0.5f);
    GXColor1u32(0x00FF0080);
}

// .text:0x000005E8 size:0x4
void fn_1_5E8(void) {}

// .text:0x0000058C size:0x5C
void TestMenuStartStreamCheck(void) {
    s32 zero = 0;

    ((Task0010*)fn_800B0A5C_insertQueue(FileStreamCheckTask, zero))->_10 = zero;
    ((Task0010*)lbl_803CC1B8)->_00 = TestMenuWaitStreamCheck;
    ((Task0010*)lbl_803CC1B8)->_10 = 0;
}

// .text:0x00000568 size:0x24
void TestMenuWaitStreamCheck(void) {
    Task0010* task = lbl_803CC1B8;

    if (task->_10 == 1) {
        task->_00 = TestMenu;
    }
}

// .text:0x000001E0 size:0x388
void FileStreamCheckTask(void) {
    ViewTask0010* task = lbl_803CC1B8;

    switch (((Task0010*)lbl_803CC1B8)->_10) {
    case 0:
        LoadFile(lbl_1_data_AC, &lbl_1_bss_4.stream, 0, NULL, 1);
        ((Task0010*)lbl_803CC1B8)->_10++;
    case 1:
        if (StreamControl(1) != 0) {
            ((Task0010*)lbl_803CC1B8)->_10++;
        }
        break;
    case 2:
        if (lbl_803C77B8[0].repeat & PAD_BUTTON_A) {
            task->_14 = ARAMTransfer(lbl_800F1D78[task->_18], 0, 0, 0);
            ((Task0010*)lbl_803CC1B8)->_10++;
        }
        break;
    case 3:
        if (lbl_803C6CF8.transfer.idle == 1) {
            switch (task->_18 % 19) {
            case 0:
                RelocateModelRes(task->_14);
                break;
            case 1:
                RelocateModelResCopy(task->_14);
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
                AnimGetThunk(task->_14);
                break;
            }
            HeapFreeLow(task->_14);
            if (lbl_803C77B8[0].held & PAD_BUTTON_B) {
                ((Task0010*)lbl_803CC1B8)->_10++;
            } else {
                task->_14 = ARAMTransfer(lbl_800F1D78[++task->_18], 0, 0, 0);
            }
        }
        break;
    case 4:
        if (StreamControl(3) != 0) {
            ((Task0010*)lbl_803CC1B8)->_10++;
        }
        break;
    case 5:
        if (StreamGetState() == 0) {
            StreamRemove(&lbl_1_bss_4.stream);
            ((Task0010*)lbl_803CC1B8)->_10++;
        }
        break;
    case 6:
        task->_04->_10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x000001B0 size:0x30
void RelocateOffsetTable(u32* base, s32 count) {
    s32 i;
    u32* p = base;

    for (i = 0; i < count; i++, p++) {
        if (*p != 0) {
            *p += (u32)base;
        }
    }
}

// .text:0x000000E8 size:0xC8
void RelocateModelResCopy(Model0010* model) {
    s32 i;
    u32* data = (u32*)model;

    for (i = 0; i < 5; i++) {
        if (data[i] != 0) {
            data[i] += (u32)model;
        }
    }
    convertTextureHeader((void*)model->_00);
    LoadActorLayout((void*)model->_04);
    convertGeometryAndSknHeader((void*)model->_08, (void*)model->_0C);
    haveActLayoutPointToGeoHeader((void*)model->_04, (void*)model->_08);
    if (model->_10 != 0) {
        AnimHdr_Relocate((void*)model->_10);
    }
}

// .text:0x00000020 size:0xC8
void RelocateModelRes(Model0010* model) {
    s32 i;
    u32* data = (u32*)model;

    for (i = 0; i < 5; i++) {
        if (data[i] != 0) {
            data[i] += (u32)model;
        }
    }
    convertTextureHeader((void*)model->_00);
    LoadActorLayout((void*)model->_04);
    convertGeometryAndSknHeader((void*)model->_08, (void*)model->_0C);
    haveActLayoutPointToGeoHeader((void*)model->_04, (void*)model->_08);
    if (model->_10 != 0) {
        AnimHdr_Relocate((void*)model->_10);
    }
}

// .text:0x00000000 size:0x20
void AnimGetThunk(ANIMBank* bank) {
    ANIMGet(bank);
}
