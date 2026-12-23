#include "challenge/rigid_body_test.h"
#include "challenge/scene.h"
#include "challenge/work.h"
#include "C3/frustum.h"
#include "static/scene.h"
#include "static/physics.h"
#include "game/UnknownHomes_Game.h"
#include "static/task.h"
#define REP_HEADER_DATA repHeaderData_1_7BF0
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "challenge/test_menu.h"
#include "challenge/debug_camera.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"
#include "Dolphin/pad.h"
#include "static/heap.h"
#include "static/sub.h"
#include "static/pad_read.h"

// A rigid-body simulation viewer: a bat swung by the settings in its menus

typedef struct Menu7BF0 {
    /* 0x00 */ char* _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ struct MenuItem7BF0* _18;
} Menu7BF0; // size: 0x1C

// One line of a debug menu: an integer setting, or a button that runs _28
typedef struct MenuItem7BF0 {
    /* 0x00 */ s32 _00;
    /* 0x04 */ char* _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32* _1C;
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 (*_28)(Menu7BF0* menu, u16 pressed);
} MenuItem7BF0; // size: 0x2C

typedef struct Settings7BF0 {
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
    /* 0x38 */ s8 _38;
    /* 0x39 */ s8 _39;
} Settings7BF0; // size: 0x3C

typedef struct Task7BF0Parent {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ u16 _10;
} Task7BF0Parent;

typedef struct Task7BF0 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0xC - 0x4];
    /* 0x0C */ Task7BF0Parent* _0C;
    /* 0x10 */ u8 _10[0x14 - 0x10];
    /* 0x14 */ u8 _14;
    /* 0x15 */ s8 _15;
} Task7BF0;

extern void* gCurrentTask;

extern s32 DebugValueMenuInput(Menu7BF0* menu, u16 held, u16 pressed, u16 repeat, u8 trigger);
#ifdef __MWERKS__
extern void DebugValueMenuDraw(Menu7BF0* menu, s32 arg1, s32 arg2); // passes an argument the function ignores
#else
extern void DebugValueMenuDraw(Menu7BF0* menu);
#define DebugValueMenuDraw(menu, arg1, arg2) DebugValueMenuDraw(menu)
#endif

static Settings7BF0 lbl_1_data_11300 = {
    150000, 50000, 6250, 12500, 5000, 500000, 2000000, 0, 0, 0, 0, 0, 0, 19, 0, 0,
};
PhysEnv lbl_1_data_1133C = { 100000000, 100, 100, 980665, 100, 100, 1000, 314000, 0 };
static Vec lbl_1_data_11360[8] = {
    { -0.5f, -0.5f, -0.5f }, { 0.5f, -0.5f, -0.5f }, { 0.5f, 0.5f, -0.5f }, { -0.5f, 0.5f, -0.5f },
    { -0.5f, -0.5f, 0.5f },  { 0.5f, -0.5f, 0.5f },  { 0.5f, 0.5f, 0.5f },  { -0.5f, 0.5f, 0.5f },
};
static u32 lbl_1_data_113C0[6] = { 0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFFFF00FF, 0xFF00FFFF, 0x00FFFFFF };
static u8 lbl_1_data_113E0[0x40] ATTRIBUTE_ALIGN(32) = {
    0x80, 0x00, 0x18, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04, 0x01, 0x07, 0x01, 0x06, 0x01,
    0x05, 0x01, 0x00, 0x02, 0x04, 0x02, 0x05, 0x02, 0x01, 0x02, 0x01, 0x03, 0x05, 0x03, 0x06, 0x03, 0x02,
    0x03, 0x02, 0x04, 0x06, 0x04, 0x07, 0x04, 0x03, 0x04, 0x03, 0x05, 0x07, 0x05, 0x04, 0x05, 0x00, 0x05,
    0x00,
};
static char* lbl_1_data_11420 = "MAIN MENU";
static char* lbl_1_data_11424[3] = {
    "A:Sim Start X:Sim Step",
    "A:Sim Start X:SimStep B:Reset",
    "A:Sim Stop  B:Reset",
};
static MenuItem7BF0 lbl_1_data_11430[3] = {
    { 8, "BACK TO PREV MENU", 0, 0, 0, 0, 0, NULL, 256, -1, DebugSubmenuEnter },
    { 8, "BAT MENU", 0, 0, 0, 0, 0, NULL, 256, 1, DebugSubmenuEnter },
    { 0 },
};
static MenuItem7BF0 lbl_1_data_114B4[26] = {
    { 8, "MAIN MENU", 0, 0, 0, 0, 0, NULL, 256, 0, DebugSubmenuEnter },
    { 8, NULL, 0, 0, 0, 0, 0, NULL, 1792, 0, DebugScreenSimControl },
    { 0, "SIM NUM  ", 1, 100, 1, 10, 20, &lbl_1_data_11300._34 },
    { 1, "LENGTH   ", 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300._00 },
    { 1, "CENTER   ", 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300._04 },
    { 1, "RADIUS   ", 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300._08 },
    { 1, "MASS     ", 0, 1000000, 1000, 100, 10000, &lbl_1_data_11300._0C },
    { 1, "FIRST POS", -10000000, 10000000, 1000, 100, 10000, &lbl_1_data_11300._14 },
    { 1, "FIRST ROT", -18000000, 18000000, 100000, 10000, 1000000, &lbl_1_data_11300._18 },
    { 1, "VEL   X  ", -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300._1C },
    { 1, "VEL   Y  ", -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300._20 },
    { 1, "VEL   Z  ", -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300._24 },
    { 1, "OMEGA X  ", -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300._28 },
    { 1, "OMEGA Y  ", -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300._2C },
    { 1, "OMEGA Z  ", -10000000, 10000000, 100, 1000, 10000, &lbl_1_data_11300._30 },
    { 1, "AIR REG  ", -10000000, 10000000, 10, 100, 1000, &lbl_1_data_11300._10 },
    { 1, "ENV K    ", -100000000, 100000000, 10000, 100000, 1000000, &lbl_1_data_1133C.stiffness },
    { 1, "ENV D    ", -100000000, 100000000, 100, 1000, 10000, &lbl_1_data_1133C.damping },
    { 1, "ENV E    ", -100000000, 100000000, 10, 100, 1000, &lbl_1_data_1133C._08 },
    { 1, "ENV MK   ", 0, 100000000, 1000, 10000, 100000, &lbl_1_data_1133C.friction },
    { 1, "ENV R CAP", 0, 100000000, 1000, 10000, 100000, &lbl_1_data_1133C.maxForce },
    { 1, "ENV R CUT", 0, 100000000, 10, 100, 1000, &lbl_1_data_1133C.minForce },
    { 1, "ENV M CUT", 0, 100000000, 1000, 10000, 100000, &lbl_1_data_1133C.restTorque },
    { 1, "ENV S CAP", 0, 100000000, 100, 1000, 10000, &lbl_1_data_1133C.maxDepth },
    { 1, "ENV O CAP", 0, 100000000, 1000, 10000, 100000, &lbl_1_data_1133C.maxSpin },
    { 0 },
};
static MenuItem7BF0* lbl_1_data_1192C[2] = { lbl_1_data_11430, lbl_1_data_114B4 };

// Unreferenced between the menu strings and the camera constants. The type is tentative.
static const Vec lbl_1_rodata_7DCC = { 0.0f, 0.0f, 0.0f };

// The common area starts four bytes off an eight-byte section boundary.
// Keep its first two records with the preceding BSS to retain that offset.
#ifdef __MWERKS__
#define KEEP_STORAGE __declspec(export)
#else
#define KEEP_STORAGE
#endif
#ifdef __MWERKS__
KEEP_STORAGE u8 lbl_1_common_bss_47688[sizeof(ChallengeFlags)];
#endif
ChallengeSelection lbl_1_common_bss_47674;
KEEP_STORAGE u8 lbl_1_common_bss_474F4[0x180];
Scene0138 lbl_1_common_bss_472B4;

static Camera7978 lbl_1_bss_471D8;
static Menu7BF0 lbl_1_bss_471BC;
static RigidBody lbl_1_bss_47068;

// .text:0x1510 size:0x1C0
void DebugScreenSetup(void) {
    char* title = NULL;

    DebugScreenInitBody(&lbl_1_bss_47068);
    DebugCamInit(&lbl_1_bss_471D8);
    lbl_1_data_11300._38 = 0;
    DebugMenuOpenPage(&lbl_1_bss_471BC, 0, title);
    CullViewSetFrustum(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);
    ((Task7BF0*)gCurrentTask)->_00 = DebugScreenFrame;
}

// .text:0x14BC size:0x54
void DebugScreenExit(void) {
    HeapSetLow(gSystem.moduleHeapLo);
    PadSetStickThreshold(0x10, 0x1E);
    ((Task7BF0*)gCurrentTask)->_0C->_10 = 1;
    RemoveQueue();
}

// .text:0x105C size:0x460
void DebugScreenFrame(void) {
    Task7BF0* task = gCurrentTask;

    DebugScreenInput(task);
    DebugScreenStepBody();
    DebugScreenDraw(task);
}

static inline void Menu7BF0Control(Menu7BF0* menu, u16 held, u16 pressed, u16 repeat) {
    DebugValueMenuInput(menu, held, pressed, repeat, (held & PAD_BUTTON_Y) ? 0x91 : ((held & PAD_BUTTON_X) ? 0x50 : 0));
}

// .text:0xF00 size:0x15C
void DebugScreenInput(Task7BF0* task) {
    u16 held = gPadStates[0].held;
    u16 pressed = gPadStates[0].pressed;
    u16 repeat = gPadStates[0].repeat;

    if (pressed & PAD_BUTTON_START) {
        task->_14 ^= 1;
        if (task->_14 != 0) {
            PadSetStickThreshold(0x20, 0);
        } else {
            PadSetStickThreshold(0x10, 0x1E);
        }
    } else if (task->_14 != 0) {
        Menu7BF0Control(&lbl_1_bss_471BC, gPadStates[0].held, gPadStates[0].pressed, repeat);
        held &= ~(PAD_BUTTON_X | PAD_BUTTON_Y);
        pressed &= ~(PAD_BUTTON_X | PAD_BUTTON_Y);
        repeat &= ~(PAD_BUTTON_X | PAD_BUTTON_Y);
    } else if (pressed & PAD_BUTTON_B) {
        DebugScreenExit();
    }
    DebugCamUpdate(&lbl_1_bss_471D8, held, pressed, repeat, &gPadStates[0].sticks.stickX);
    DebugCamBuildMatrices(&lbl_1_bss_471D8);
}

// .text:0xE88 size:0x78
void DebugScreenDraw(Task7BF0* task) {
    if (task->_14 != 0) {
        DebugValueMenuDraw(&lbl_1_bss_471BC, 0, 0);
    }
    DebugCamLoad(&lbl_1_bss_471D8, 0);
    DrawGroundGrid(10, 10, 1.0f);
    DrawBodyAxes(task);
}

// .text:0xDD0 size:0xB8
void DebugScreenInitBody(RigidBody* sim) {
    BodyInitAlongAxis(sim, 2, lbl_1_data_11300._00 / 100000.0f, lbl_1_data_11300._04 / 100000.0f,
                lbl_1_data_11300._08 / 100000.0f, lbl_1_data_11300._0C / 100000.0f, lbl_1_data_11300._34);
}

// .text:0xAD0 size:0x300
void DebugScreenStepBody(void) {
    Mtx m;

    switch (lbl_1_data_11300._38) {
    case 0:
        DebugScreenInitBody(&lbl_1_bss_47068);
        lbl_1_bss_47068.pos.x = 0.0f;
        lbl_1_bss_47068.pos.y = lbl_1_data_11300._14 / 100000.0f;
        lbl_1_bss_47068.pos.z = 0.0f;
        lbl_1_bss_47068.vel.x = lbl_1_data_11300._1C / 100000.0f;
        lbl_1_bss_47068.vel.y = lbl_1_data_11300._20 / 100000.0f;
        lbl_1_bss_47068.vel.z = lbl_1_data_11300._24 / 100000.0f;
        PSMTXMultVec(lbl_1_bss_47068.invRot, &lbl_1_bss_47068.vel, &lbl_1_bss_47068.localVel);
        lbl_1_bss_47068.angVel.x = lbl_1_data_11300._28 / 100000.0f;
        lbl_1_bss_47068.angVel.y = lbl_1_data_11300._2C / 100000.0f;
        lbl_1_bss_47068.angVel.z = lbl_1_data_11300._30 / 100000.0f;
        PSMTXRotRad(m, 'X', 0.017453292f * (lbl_1_data_11300._18 / 100000.0f));
        C_QUATMtx(&lbl_1_bss_47068.quat, m);
        BodyUpdateMatrices(&lbl_1_bss_47068);
        break;
    case 1:
        if (lbl_1_data_11300._39 == 0) {
            break;
        }
        lbl_1_data_11300._39 = 0;
    case 2:
        lbl_1_bss_47068._50 = lbl_1_data_11300._10 / 100000.0f;
        BodySimulate(&lbl_1_bss_47068, &lbl_1_data_1133C);
        break;
    }
}

// .text:0x75C size:0x374
void DrawBodyAxes(Task7BF0* task) {
    Mtx m;
    Vec v;
    f32 radius = lbl_1_data_11300._08 / 100000.0f;

    PSMTXScale(m, radius, radius, lbl_1_data_11300._00 / 100000.0f);
    PSMTXConcat(lbl_1_bss_47068.world, m, m);
    PSMTXConcat(lbl_1_bss_471D8._00, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    gOz_GXSetTexture(4, 0, 0);
    GXBegin(GX_LINES, GX_VTXFMT0, 6);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor1u32(0xFF0000FF);
    GXPosition3f32(1.0f, 0.0f, 0.0f);
    GXColor1u32(0xFF0000FF);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor1u32(0x00FF00FF);
    GXPosition3f32(0.0f, 1.0f, 0.0f);
    GXColor1u32(0x00FF00FF);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor1u32(0x0000FFFF);
    GXPosition3f32(0.0f, 0.0f, 1.0f);
    GXColor1u32(0x0000FFFF);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX8);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetArray(GX_VA_POS, lbl_1_data_11360, sizeof(Vec));
    GXSetArray(GX_VA_CLR0, lbl_1_data_113C0, sizeof(u32));
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXCallDisplayList(lbl_1_data_113E0, sizeof(lbl_1_data_113E0));
    PSMTXMultVec(lbl_1_bss_47068.world, &lbl_1_bss_47068.tip, &v);
    PSMTXMultVec(lbl_1_bss_47068.world, &lbl_1_bss_47068.pivot, &v);
    PSVECCrossProduct(&lbl_1_bss_47068.tip, &lbl_1_bss_47068.angVel, &v);
    PSMTXMultVec(lbl_1_bss_47068.rot, &v, &v);
    PSVECCrossProduct(&lbl_1_bss_47068.pivot, &lbl_1_bss_47068.angVel, &v);
    PSMTXMultVec(lbl_1_bss_47068.rot, &v, &v);
    PSVECScale(&lbl_1_bss_47068.worldForce, lbl_1_bss_47068.invMass, &v);
}

// .text:0x6A8 size:0xB4
void DebugMenuOpenPage(Menu7BF0* menu, s32 index, char* title) {
    menu->_00 = title != NULL ? title : lbl_1_data_11420;
    menu->_08 = 16;
    menu->_0C = 0;
    menu->_10 = 0;
    menu->_14 = 1;
    menu->_18 = lbl_1_data_1192C[index];
    if (index == 1 && lbl_1_data_114B4[1]._04 == NULL) {
        lbl_1_data_114B4[1]._04 = lbl_1_data_11424[lbl_1_data_11300._38];
    }
    menu->_04 = 0;
    while (menu->_18[menu->_04]._04 != NULL) {
        menu->_04++;
    }
}

// .text:0x554 size:0x154
s32 DebugSubmenuEnter(Menu7BF0* menu, u16 pressed) {
    Task7BF0* task = gCurrentTask;

    task->_15 = menu->_18[menu->_10]._24;
    if (task->_15 < 0) {
        DebugScreenExit();
    } else {
        DebugMenuOpenPage(menu, task->_15, menu->_18[menu->_10]._04);
    }
    return 0;
}

// .text:0x454 size:0x100
s32 DebugScreenSimControl(Menu7BF0* menu, u16 pressed) {
    switch (lbl_1_data_11300._38) {
    case 0:
        if (pressed & PAD_BUTTON_A) {
            lbl_1_data_11300._38 = 2;
        } else if (pressed & PAD_BUTTON_X) {
            lbl_1_data_11300._39 = 1;
            lbl_1_data_11300._38 = 1;
        }
        break;
    case 1:
        if (pressed & PAD_BUTTON_A) {
            lbl_1_data_11300._38 = 2;
        } else if (pressed & PAD_BUTTON_B) {
            lbl_1_data_11300._38 = 0;
        } else if (pressed & PAD_BUTTON_X) {
            lbl_1_data_11300._39 = 1;
        }
        break;
    case 2:
        if (pressed & PAD_BUTTON_A) {
            lbl_1_data_11300._38 = 1;
        } else if (pressed & PAD_BUTTON_B) {
            lbl_1_data_11300._38 = 0;
        }
        break;
    }
    menu->_18[menu->_10]._04 = lbl_1_data_11424[lbl_1_data_11300._38];
    return 0;
}

// .text:0x434 size:0x20
void DebugFreeCameraInit(Camera7978* cam) {
    DebugCamInit(cam);
}

// .text:0x0 size:0x434
void DebugFreeCamera(Camera7978* cam, u16 held, u16 pressed, u16 repeat, s8* stick) {
    Mtx m;
    Quaternion q;
    Vec v;

    if (pressed & PAD_TRIGGER_Z) {
        DebugCamInit(cam);
        return;
    }
    cam->_A4 -= 3.1415927f * cam->_B0 / 180.0f * stick[2] / 128.0f / 60.0f;
    cam->_A8 += 3.1415927f * cam->_B0 / 180.0f * stick[3] / 128.0f / 60.0f;
    while (cam->_A4 < -3.1415927f) {
        cam->_A4 += 6.2831855f;
    }
    while (cam->_A4 >= 3.1415927f) {
        cam->_A4 -= 6.2831855f;
    }
    if (cam->_A8 < -3.1385248f) {
        cam->_A8 = -3.1385248f;
    } else if (cam->_A8 > 3.1385248f) {
        cam->_A8 = 3.1385248f;
    }
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 1.0f;
    PSVECCrossProduct(&v, &cam->_88, &cam->_7C);
    PSVECNormalize(&cam->_7C, &cam->_7C);
    C_QUATRotAxisRad(&q, &cam->_7C, cam->_A8);
    PSMTXQuat(m, &q);
    PSMTXMultVec(m, &v, &cam->_7C);
    C_QUATRotAxisRad(&q, &cam->_88, cam->_A4);
    PSMTXQuat(m, &q);
    PSMTXMultVec(m, &cam->_7C, &cam->_7C);
    v.x = cam->_AC * -stick[0] / 128.0f / 60.0f;
    v.z = cam->_AC * stick[1] / 128.0f / 60.0f;
    v.y -= cam->_AC * (u8)stick[4] / 150.0f / 60.0f;
    v.y += cam->_AC * (u8)stick[5] / 150.0f / 60.0f;
    PSMTXMultVec(m, &v, &v);
    PSVECAdd(&cam->_70, &v, &cam->_70);
    cam->_B8 += cam->_B4 * ((held & PAD_BUTTON_X) != 0) / 60.0f;
    cam->_B8 -= cam->_B4 * ((held & PAD_BUTTON_Y) != 0) / 60.0f;
    cam->_B8 = 0.1f * (cam->_B8 == 0.0f) + cam->_B8 * (cam->_B8 != 0.0f);
    cam->_BC = 1.0f / cam->_B8;
}
