#include "game/UnknownHomes_Game.h"
#include "menus/lineup_state.h"
#include "static/menu_flags.h"
#include "static/pause_menu.h"
#include "static/save_flags.h"
#include "C3/frustum.h"
#define REP_HEADER_DATA repHeaderData_2_4B0
#include "header_rep_data.h"
#include "menus/rep_04B0.h"
#include "menus/camera.h"
#include "menus/scene.h"
#include "menus/selection.h"
#include "menus/cursors.h"
#include "menus/rep_0278.h"
#include "menus/rep_0318.h"
#include "menus/rep_0568.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "musyx/musyx.h"
#include "menus/rep_0438.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"
#include "static/voice_state.h"

extern u8 lbl_80108EC4[];
extern u8 lbl_800FE5D4[];
extern u8 lbl_800FE930[2][6];

extern u8 lbl_800EFBA4[0x10];

typedef struct LITObj {
    /* 0x00 */ u8 _00[0xC0];
} LITObj; // size: 0xC0

extern Vec lbl_2_data_20F8[];

typedef struct Team04B0 {
    /* 0x000 */ u8 _000[0x25D];
    /* 0x25D */ u8 _25D;
} Team04B0;

extern struct {
    /* 0x0000 */ u8 _0000[0xAC];
    /* 0x00AC */ LITObj* _00AC[4];
    /* 0x00BC */ u8 _00BC[0x2C50 - 0xBC];
    /* 0x2C50 */ Team04B0* _2C50[2];
} lbl_8036E548;

extern void AnimateCharacter(int actor, int anim, u8, u8, u8, s16, u8, int);
extern void QueueCharacterAnimation(int actor, int anim, u8, u8, s16, u8, int);
extern void LITXForm(LITObj* light, Mtx view);
extern void CaptainSelectSetCursors(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void CaptainSelectSetCellOwner(s32 arg0, s32 arg1, s32 arg2);
extern void fn_8004D4F0(s32 arg0, s32 arg1, s32 arg2);
extern s32 CaptainSelectMoveCursor(s32 player, u16 arg1, u16 arg2, u16 arg3);
extern s32 CaptainSelectStepCursor(u16 arg0, u16 arg1, u16 arg2);
extern void makeLookAtMatrix(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target);
extern void ResetCameras(void* camera);
extern void SetupCameras(void);
extern void ModelSetLightDirs(void* arg0, s32 arg1);
extern void ModelAllocSceneLights(void);

// Debug menu labels and tables that no code in the module reads
u32 lbl_2_data_19E8[0x3EC / 4] = {
    0x42415420, 0x46495253, 0x54000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x42415420, 0x4C415354, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x464C0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x50430000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x52520000, 0x524C0000, 0x4C520000, 0x4C4C0000, 0x4F464600, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4F4E0000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x53454C45, 0x43542044, 0x45425547, 0x204D454E,
    0x55000000, 0x00000000, 0x00000000, 0x00000000, 0x48494445, 0x20434841, 0x52412053, 0x45540000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x53544152, 0x20504C41, 0x59455220, 0x53455400,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4B4F4F50, 0x41205354, 0x4120464C, 0x41472053,
    0x45540000, 0x00000000, 0x00000000, 0x00000000, 0x4348414C, 0x4C45204C, 0x4556454C, 0x20465245,
    0x45205345, 0x54000000, 0x00000000, 0x00000000, 0x3150203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D31, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3250203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D32, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3350203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D33, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3450203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D34, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F,
    0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F, 0x00000004, 0x000A0006, 0x00020009, 0x00010005,
    0x000B0011, 0x00030013, 0x00020608, 0x040A0103, 0x0705090B, 0x00000602, 0x08040A05, 0x0B030901,
    0x07000000, 0x02050403, 0x08030405, 0x02060001, 0x08060701, 0x02000704, 0x04030102, 0x05010204,
    0x06080706, 0x08050303, 0x05070406, 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0, 0x0000040B,
    0x400ADFFC, 0x18AEE800, 0x0004BAB0, 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8, 0x0000040B,
    0x4010E5A0, 0x0E97A800, 0x0009BCAC, 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4, 0x0000040B,
    0x40016980, 0x0EA24000, 0x0000C944, 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700, 0x0000040B,
    0x40016980, 0x0EA3F800, 0x0000D64C, 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900, 0x0000040B,
    0x40016980, 0x0EA5A000, 0x0000CFFC, 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720, 0x0000040B,
    0x40016980, 0x0EA74800, 0x0000D6CC, 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C, 0x0000040B,
    0x40016980, 0x0EA8F800, 0x0000D0BC, 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544, 0x0000040B,
    0x40016980, 0x0EAA8800, 0x0000C4F8,
};
u8 lbl_2_data_1DD4[0x2C] = {
    0x00, 0xC8, 0x06, 0xEF, 0x0E, 0x87, 0xFF, 0xFF, 0xE4, 0x00, 0x00, 0xC8, 0x05, 0x23, 0x02,
    0x86, 0x96, 0x8C, 0x82, 0x00, 0x00, 0xC8, 0x04, 0x4A, 0x0A, 0x44, 0x58, 0x58, 0x58, 0x00,
    0x00, 0xC8, 0x01, 0x53, 0x06, 0x01, 0x21, 0x42, 0x2D, 0x00, 0x64, 0x72, 0x6C, 0xFF,
};
static Vec lbl_2_data_1E00 = { 0.0f, 0.0f, -16.5f };
static Vec lbl_2_data_1E0C = { 0.0f, 0.0f, 0.0f };
static Vec lbl_2_data_1E18 = { 0.0f, 1.0f, 0.0f };
u32 lbl_2_data_1E24[1] = { 0 };
// A second copy of the debug menu labels and tables
u32 lbl_2_data_1E28[0x2C4 / 4] = {
    0x42415420, 0x46495253, 0x54000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x42415420, 0x4C415354, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x464C0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x50430000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x52520000, 0x524C0000, 0x4C520000, 0x4C4C0000, 0x4F464600, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4F4E0000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x53454C45, 0x43542044, 0x45425547, 0x204D454E,
    0x55000000, 0x00000000, 0x00000000, 0x00000000, 0x48494445, 0x20434841, 0x52412053, 0x45540000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x53544152, 0x20504C41, 0x59455220, 0x53455400,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4B4F4F50, 0x41205354, 0x4120464C, 0x41472053,
    0x45540000, 0x00000000, 0x00000000, 0x00000000, 0x4348414C, 0x4C45204C, 0x4556454C, 0x20465245,
    0x45205345, 0x54000000, 0x00000000, 0x00000000, 0x3150203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D31, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3250203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D32, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3350203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D33, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3450203E, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x434F4D34, 0x3E000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x0000FF0F, 0x0000880F, 0x00000FFF, 0x0000088F,
    0x0000F0FF, 0x0000808F, 0x0000F00F, 0x0000800F, 0x00000004, 0x000A0006, 0x00020009, 0x00010005,
    0x000B0011, 0x00030013, 0x00020608, 0x040A0103, 0x0705090B, 0x00000602, 0x08040A05, 0x0B030901,
    0x07000000,
};
Vec lbl_2_data_20EC = { 0.8f, -1.1f, -4.9f };

// .text:0x00016724 size:0x14C
void CaptainSelectSetupProjection(void) {
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF }; // unused; its initializer is lbl_2_rodata_500
    Mtx44 proj;

    lbl_2_bss_1010C.pos.x = lbl_2_data_20EC.x;
    lbl_2_bss_1010C.pos.y = lbl_2_data_20EC.y;
    lbl_2_bss_1010C.pos.z = lbl_2_data_20EC.z;
    lbl_2_bss_1010C.target.x = 0.0f;
    lbl_2_bss_1010C.target.y = 0.0f;
    lbl_2_bss_1010C.target.z = 10.0f;
    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    CullViewSetFrustum(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);
    lbl_2_bss_1010C._54 = 0;
    lbl_2_bss_1010C._38 = 0.0f;
    lbl_2_bss_1010C._30 = 0;
    lbl_2_bss_1010C._32 = 0;
}

// .text:0x000166CC size:0x58
void TeamSelectSetupLights(void) {
    u8 stadium = g_d_GameSettings.StadiumID;

    g_d_GameSettings.StadiumID = 0;
    ModelSetLightDirs(lbl_2_data_1DD4, 4);
    ModelAllocSceneLights();
    g_d_GameSettings.StadiumID = stadium;
}

// .text:0x00016664 size:0x68
void CaptainSelectUpdateModelLights(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        LITXForm(lbl_8036E548._00AC[i], lbl_2_bss_10164._14);
    }
}

// .text:0x00016460 size:0x204
void TeamSelectCameraUpdate(void) {
    Vec angle;
    Vec offset = { 0.0f, 0.0f, 100.0f };
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    f32 cosY;
    f32 sinY;
    camera_803c639c_s* camera;

    angle.x = lbl_2_bss_1010C._30;
    angle.y = lbl_2_bss_1010C._32;
    angle.z = 0.0f;
    PSVECScale(&angle, 0.0000958738f, &angle);
    PSMTXRotRad(rotX, 'X', angle.x);
    PSMTXRotRad(rotY, 'Y', angle.y);
    sinY = rotY[0][2];
    cosY = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &offset, &lbl_2_bss_1010C.target);
    lbl_2_bss_1010C.pos.x += lbl_2_bss_1010C._38 * sinY - lbl_2_bss_1010C._34 * cosY;
    lbl_2_bss_1010C.pos.z += lbl_2_bss_1010C._38 * cosY + lbl_2_bss_1010C._34 * sinY;
    lbl_2_bss_1010C.target.x += lbl_2_bss_1010C.pos.x;
    lbl_2_bss_1010C.target.y += lbl_2_bss_1010C.pos.y;
    lbl_2_bss_1010C.target.z += lbl_2_bss_1010C.pos.z;
    ResetCameras(&lbl_2_bss_1010C);
    camera = fn_80052768_getCamera(0);
    camera->eye.x = lbl_2_data_1E00.x;
    camera->eye.y = lbl_2_data_1E00.y;
    camera->eye.z = lbl_2_data_1E00.z;
    camera->target.x = lbl_2_data_1E0C.x;
    camera->target.y = lbl_2_data_1E0C.y;
    camera->target.z = lbl_2_data_1E0C.z;
    SetupCameras();
    makeLookAtMatrix(lbl_2_bss_1010C.mtx, &lbl_2_bss_1010C.pos, &lbl_2_data_1E18, &lbl_2_bss_1010C.target);
}

// .text:0x0001641C size:0x44
void CaptainSelectResetPicks(void) {
    GameSetupListConnectedPads();
    lbl_8034E9A0._46FC[0] = 0;
    lbl_8034E9A0._46FC[1] = -1;
    lbl_8034E9A0._46FC[2] = -1;
    lbl_8034E9A0._46FC[3] = -1;
    lbl_8034E9A0._4729 = 0;
}

// .text:0x00015E80 size:0x59C
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void CaptainSelectPadInput(u8 port) {
    PadButtons pad;
    s32 prev;
    s32 first;
    s32 cur;
    s32 i;
    s32 slot = lbl_8034E9A0.ports[port] + 4;
    s32 idx = lbl_803C66B0.teamForPort[port];

    if (lbl_2_bss_100B8._19 == 0 || lbl_2_bss_100B8._1A != 0 || lbl_803C66B0.active[port] != 0 ||
        lbl_803297E0.pause._25[idx] != 0) {
        pad.held = pad.pressed = pad.repeat = 0;
    } else if (g_d_GameSettings.GameModeSelected == 5 && lbl_803CBBC4._3 == 1) {
        pad.held = pad.pressed = pad.repeat = 0;
    } else if (lbl_2_bss_100B8._10[idx] != 0) {
        pad.held = lbl_8034E9A0.pads[port].held & 0x200;
        pad.pressed = lbl_8034E9A0.pads[port].pressed & 0x200;
        pad.repeat = lbl_8034E9A0.pads[port].repeat & 0x200;
        goto call;
    } else if (lbl_2_bss_F468._45[idx] != 0) {
        if (lbl_8034E9A0.pads[port].pressed & 2) {
            if (lbl_2_bss_F468._47[idx] == 0) {
                lbl_2_bss_F468._47[idx] = 1;
                lbl_2_bss_F468._49[idx] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
            pad.held = 0;
            pad.pressed = 0;
            pad.repeat = 0;
        } else if (lbl_8034E9A0.pads[port].pressed & 1) {
            if (lbl_2_bss_F468._47[idx] == 1) {
                lbl_2_bss_F468._47[idx] = 0;
                lbl_2_bss_F468._49[idx] = 0;
                sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
            }
            pad.held = 0;
            pad.pressed = 0;
            pad.repeat = 0;
        } else {
            if (lbl_8034E9A0.pads[port].pressed != 0 && !(lbl_8034E9A0.pads[port].pressed & 8) &&
                !(lbl_8034E9A0.pads[port].pressed & 4)) {
                lbl_2_bss_F468._45[idx] = 0;
                sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            }
            pad.held = 0;
            pad.pressed = 0;
            pad.repeat = 0;
        }
    } else {
        pad.held = lbl_8034E9A0.pads[port].held;
        pad.pressed = lbl_8034E9A0.pads[port].pressed;
        pad.repeat = lbl_8034E9A0.pads[port].repeat;
    }

    lbl_2_bss_100B8._4A = 0;
    lbl_2_bss_100B8._4B = 0;
#ifdef __MWERKS__
    // The discarded comparison keeps the reset value in r4 for both stores.
    {
        BOOL hasInput = pad.pressed > lbl_2_bss_100B8._4A;
        (void)hasInput;
    }
#endif
    if (lbl_2_bss_100B8._4A != 0) {
        if (lbl_2_bss_100B8._4B != 0) {
            lbl_2_bss_100B8._4A = 0;
        } else {
            TeamSelectDebugCamInput(&pad);
        }
        return;
    }
    if (lbl_2_bss_100B8._4B != 0) {
        CaptainSelectDebugInput(&pad);
        return;
    }

    if (lbl_803CBBCC->previousStep == 10 && lbl_8034E9A0.captains[port] != -1 && g_d_GameSettings._10 == 0) {
        CaptainSelectSetCellOwner(0, lbl_800FE5D4[lbl_2_bss_F410._10[0]], 1);
        for (i = 0; i < 2; i++) {
            switch (lbl_8034E9A0.ports[i]) {
            case 0:
                CaptainSelectSetCursors(0, lbl_2_bss_F410._10[i], -1, -1, -1);
                break;
            case 1:
                CaptainSelectSetCursors(0, -1, lbl_2_bss_F410._10[i], -1, -1);
                break;
            case 2:
                CaptainSelectSetCursors(0, -1, -1, lbl_2_bss_F410._10[i], -1);
                break;
            case 3:
                CaptainSelectSetCursors(0, -1, -1, -1, lbl_2_bss_F410._10[i]);
                break;
            }
        }
    }

    if (lbl_2_bss_100B8._10[idx] == 0 || pad.held != 0 || pad.pressed != 0 || pad.pressed != 0) {
        lbl_803C6724._00[port] = lbl_2_bss_F410._10[idx];
        first = lbl_2_bss_F410.words[slot];
        do {
            prev = lbl_2_bss_F410.words[slot];
            CaptainSelectStickMove(idx, &pad);
            cur = lbl_2_bss_F410.words[slot];
        } while (lbl_8034E9A0._4757[lbl_800FE5D4[cur]] != 0 && first != cur && prev != cur);
        if (lbl_2_bss_F410.words[port + 4] == lbl_2_bss_F410.words[(port ^ 1) + 4] && lbl_803C5EA4._05 != 0) {
            lbl_2_bss_F410.words[slot]++;
            if (lbl_2_bss_F410.words[slot] >= 12) {
                lbl_2_bss_F410.words[slot] = 0;
            }
        } else if ((pad.repeat & 0xF) == 0 || (pad.repeat & 0x20)) {
    call:
            CaptainSelectSideInput(port, pad.held, pad.pressed, pad.repeat);
        } else if (g_d_GameSettings.GameModeSelected == 5) {
            if (pad.repeat & 3) {
                TeamSelectFindCaptain();
                RequestMovie(0, 3);
                lbl_803CBBC4.step = 3;
            }
        } else if (!(pad.pressed & 0x1000) && (pad.repeat & 0xF) != 0) {
            RequestMovie(idx, 3);
        }
    } else {
        goto call;
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x00015AFC size:0x384
void CaptainSelectSideInput(s32 port, u16 hold, u16 trg, u16 rep) {
    s8 players[4];
    s32 id;
    s32 i;

    if (lbl_8034E9A0.ports[port] != -1) {
        if (lbl_803297E0.pause._25[lbl_803C66B0.teamForPort[port]] != 0) {
            if (g_d_GameSettings._10 == 0 && lbl_803C66B0.teamForPort[0] == 1) {
                players[lbl_803C66B0.teamForPort[port]] = lbl_803C66B0.teamForPort[0];
            } else {
                players[lbl_803C66B0.teamForPort[port]] = lbl_8034E9A0.ports[lbl_803C66B0.teamForPort[port]];
            }
            if (lbl_803C6028._7F[players[lbl_803C66B0.teamForPort[port]]] < 0 ? TRUE : FALSE) {
                if (g_d_GameSettings.GameModeSelected != 5) {
                    id = CaptainSelectMoveCursor(players[lbl_803C66B0.teamForPort[port]], hold, trg, rep);
                    for (i = 0; i < 12; i++) {
                        if (lbl_800FE5D4[i] == id) {
                            id = i;
                            break;
                        }
                    }
                    lbl_2_bss_F410._10[lbl_803C66B0.teamForPort[port]] = id;
                    RequestMovie(lbl_803C66B0.teamForPort[port], 3);
                } else {
                    id = CaptainSelectStepCursor(hold, trg, rep);
                    for (i = 0; i < 6; i++) {
                        if (id == lbl_800FE930[lbl_80361B20[0xF4]][i]) {
                            id = i;
                            break;
                        }
                    }
                    lbl_2_bss_F410._10[0] = id;
                    TeamSelectFindCaptain();
                    lbl_803CBBC4.step = 3;
                }
                lbl_803297E0.pause._25[lbl_803C66B0.teamForPort[port]] = 0;
            }
        } else if (lbl_803297E0.pause._25[lbl_803C66B0.teamForPort[port]] == 0) {
            if (trg & 0x100) {
                if (TeamSelectClosePopup(lbl_803C66B0.teamForPort[port]) == 0) {
                    CaptainSelectConfirm(lbl_803C66B0.teamForPort[port]);
                }
            } else if (trg & 0x200) {
                if (TeamSelectClosePopup(lbl_803C66B0.teamForPort[port]) == 0) {
                    CaptainSelectCancel(lbl_803C66B0.teamForPort[port]);
                }
            } else if (trg & 0x20) {
                if (TeamSelectClosePopup(lbl_803C66B0.teamForPort[port]) == 0 && g_d_GameSettings.GameModeSelected != 5) {
                    lbl_803297E0.pause._25[lbl_803C66B0.teamForPort[port]] = 1;
                }
            } else if (trg & 0x10) {
                if (TeamSelectClosePopup(lbl_803C66B0.teamForPort[port]) == 0) {
                                if (lbl_2_bss_100B8._10[lbl_803C66B0.teamForPort[port]] == 0) {
                        lbl_2_bss_F468._45[lbl_803C66B0.teamForPort[port]] = 1;
                        lbl_2_bss_F468._4B[lbl_803C66B0.teamForPort[port]] = 1;
                        lbl_2_bss_F468._47[lbl_803C66B0.teamForPort[port]] = 0;
                        sndFXStartEx(0x1BF, lbl_800EFBA4[8], 0x3F, 0);
                    }
                }
            }
        }
    }
}

// .text:0x00015A90 size:0x6C
void MenuCursorWrapInput(s32* value, u8 port, s32 max) {
    u16 buttons = lbl_8034E9A0.pads[port].repeat;

    if (buttons & 1) {
        (*value)--;
        if (*value < 0) {
            *value = max;
        }
    } else if (buttons & 2) {
        (*value)++;
        if (*value > max) {
            *value = 0;
        }
    }
}

// .text:0x0001560C size:0x484
void CaptainSelectConfirm(u8 port) {
    s32 player;

    if (g_d_GameSettings.GameModeSelected == 5) {
        if (lbl_2_bss_100B8._1C[0] != 0 || lbl_2_bss_100B8._42[0] != 0) {
            return;
        }
        lbl_8034E9A0.captains[0] = lbl_800FE930[lbl_80361B20[0xF4]][lbl_2_bss_F410._10[0]];
        lbl_2_bss_100B8._10[0] = 1;
        lbl_2_bss_100B8._12[0] = 1;
        fn_8004D4F0(lbl_8034E9A0.ports[0], lbl_8034E9A0.captains[0], 1);
        CaptainSelectPlayCharAnim(0, 0);
        lbl_803CBBCC->substep = 4;
    } else {
        if (lbl_2_bss_100B8._1C[port] != 0 || lbl_2_bss_100B8._42[port] != 0) {
            return;
        }
        if (g_d_GameSettings._10 == 0 && lbl_8036E548._2C50[port]->_25D == 0 && port != 0) {
            return;
        }
        CaptainSelectPlayCharAnim(port, 0);
        if (lbl_2_bss_100B8._10[port] != 0) {
            return;
        }
        lbl_8034E9A0.captains[port] = lbl_800FE5D4[lbl_2_bss_F410._10[(u8)port]];
        if (g_d_GameSettings._10 == 0 && port != 0) {
            if (lbl_8034E9A0.ports[0] == 0) {
                CaptainSelectSetCellOwner(1, lbl_8034E9A0.captains[port], 1);
            } else {
                CaptainSelectSetCellOwner(0, lbl_8034E9A0.captains[port], 1);
            }
        } else {
            CaptainSelectSetCellOwner(lbl_8034E9A0.ports[port], lbl_8034E9A0.captains[port], 1);
        }
        lbl_2_bss_100B8._10[port] = 1;
        lbl_2_bss_100B8._12[port] = 1;
        lbl_8034E9A0._4757[lbl_800FE5D4[lbl_2_bss_F410._10[(u8)port]]] = 1;
        if (port == 0 && g_d_GameSettings._10 == 0 && g_d_GameSettings.GameModeSelected != 5) {
            RequestMovie(1, 6);
            lbl_803C66B0.teamForPort[port] = 1;
            player = lbl_8034E9A0.ports[0] == 0;
            lbl_803C6028._74[player] = 1;
            if (lbl_2_bss_F410._10[0] == 0) {
                lbl_2_bss_F410._10[1] = 1;
            } else {
                lbl_2_bss_F410._10[1] = 0;
            }
            switch (player) {
            case 0:
                CaptainSelectSetCursors(0, lbl_2_bss_F410._10[1], -1, -1, -1);
                break;
            case 1:
                CaptainSelectSetCursors(0, -1, lbl_2_bss_F410._10[1], -1, -1);
                break;
            case 2:
                CaptainSelectSetCursors(0, -1, -1, lbl_2_bss_F410._10[1], -1);
                break;
            case 3:
                CaptainSelectSetCursors(0, -1, -1, -1, lbl_2_bss_F410._10[1]);
                break;
            }
            lbl_803C6724._00[1] = lbl_2_bss_F410._10[1];
            CaptainSelectHoldToConfirm(lbl_2_bss_F410._10[1], -1, 1, 1);
        }
    }
}

// .text:0x000151BC size:0x450
void CaptainSelectCancel(u8 port) {
    s32 i;

    if (lbl_2_bss_100B8._10[port] != 0) {
        lbl_2_bss_100B8._10[port] = 0;
        lbl_2_bss_100B8._12[port] = 0;
        lbl_8034E9A0._4757[lbl_8034E9A0.captains[port]] = 0;
        CaptainSelectSetCellOwner(port, lbl_8034E9A0.captains[port], 0);
    } else if (port != 0) {
        if (lbl_803297E0.pause._25[port] != 0) {
            lbl_803297E0.pause._25[port] = 0;
        }
        if (g_d_GameSettings._10 == 0) {
            MenuModelSetEnabled(port, 0);
            lbl_803C6028._7F[lbl_8034E9A0.ports[lbl_803C66B0.teamForPort[0]]] = -1;
            lbl_2_bss_100B8._10[0] = 0;
            lbl_2_bss_100B8._12[0] = 0;
            lbl_803C66B0.teamForPort[0] = 0;
            lbl_8034E9A0._4757[lbl_8034E9A0.captains[0]] = 0;
            CaptainSelectSetCellOwner(0, lbl_8034E9A0.captains[0], 0);
            lbl_8034E9A0.captains[0] = -1;
            lbl_8034E9A0.captains[1] = -1;
            RequestMovie(0, 4);
            CaptainSelectPlayCharAnim(port ^ 1, 1);
        } else {
            lbl_8034E9A0._46FC[lbl_8034E9A0.ports[1]] = 1;
            if (lbl_2_bss_100B8._10[0] != 0) {
                lbl_803C66B0.teamForPort[1] = 1;
                lbl_803C66B0.teamForPort[0] = 1;
            } else {
                lbl_803C66B0.teamForPort[1] = 0;
                lbl_803C66B0.teamForPort[0] = 0;
            }
            lbl_803C5EA4._05 = 0;
            lbl_803C6028._7F[lbl_8034E9A0.ports[lbl_803C66B0.teamForPort[port]]] = -1;
            if (lbl_803CBBCC->previousStep == 10 && lbl_2_bss_100B8._10[0] == 0) {
                lbl_8034E9A0._4757[lbl_8034E9A0.captains[0]] = 0;
                CaptainSelectSetCellOwner(0, lbl_8034E9A0.captains[0], 0);
                lbl_8034E9A0.captains[0] = -1;
                lbl_8034E9A0.captains[1] = -1;
            }
            lbl_2_bss_100B8._10[port] = 0;
            lbl_2_bss_100B8._12[port] = 0;
            lbl_803C66B0.teamForPort[port] = 0;
            if (lbl_2_bss_100B8._10[0] != 0) {
                RequestMovie(port, 5);
            } else {
                RequestMovie(port, 4);
            }
        }
    } else {
        lbl_803C6028._7F[lbl_8034E9A0.ports[0]] = -1;
        if (lbl_8034E9A0.ports[1] != -1) {
            lbl_803C6028._7F[lbl_8034E9A0.ports[1]] = -1;
        }
        lbl_803297E0.pause._25[1] = 0;
        lbl_803297E0.pause._25[0] = 0;
        lbl_2_bss_100B4[0] = 1;
        for (i = 0; i < lbl_2_bss_100B8._2D; i++) {
            MenuModelSetEnabled(i, 0);
        }
        if (g_d_GameSettings.GameModeSelected == 5) {
            lbl_803CBBC4.step = 2;
        } else {
            if (g_d_GameSettings._10 == 0) {
                RequestMovie(0, 2);
                RequestMovie(1, 2);
            } else if (g_d_GameSettings._10 == 1) {
                RequestMovie(0, 2);
                RequestMovie(1, 2);
            }
            lbl_803CBCD8._2 = 20;
        }
        lbl_2_bss_F468._45[1] = 0;
        lbl_2_bss_F468._45[0] = 0;
        lbl_803CBBCC->substep = 8;
    }
    if (g_d_GameSettings._10 == 1) {
        CaptainSelectPlayCharAnim(port, 1);
    }
    MenuPlayButtonSE(0x200);
}

// .text:0x00015104 size:0xB8
BOOL CaptainSelectHoldToConfirm(s32 a, s32 b, u8 port, u8 value) {
    if (b != a) {
        lbl_2_bss_100B8._1C[port] = 1;
    } else if (lbl_2_bss_100B8._1C[port] != 0) {
        if (++lbl_2_bss_100B8._1C[port] >= 15) {
            lbl_2_bss_100B8._14[port] = 1;
            lbl_2_bss_100B8._1C[port] = 0;
            fn_2_16A48(port, value);
        }
    }
    return lbl_2_bss_100B8._1C[port] == 0;
}

// .text:0x000150D0 size:0x34
void CaptainSelectMarkPicked(u8 port) {
    if (lbl_2_bss_100B8._14[port] == 0) {
        lbl_2_bss_100B8._14[port] = 1;
        lbl_2_bss_100B8._1C[port] = 0;
    }
}

// .text:0x00014FB8 size:0x118
void CaptainSelectPickRandom(s32 team) {
    s32 ids[2];
    s32 i;

    ids[0] = lbl_80108EC4[lbl_2_bss_F410._10[0]];
    ids[1] = lbl_80108EC4[lbl_2_bss_F410._10[1]];
    do {
        ids[team] = MenuRandRange(0, 19);
        for (i = 0; i < 12; i++) {
            if (lbl_80108EC4[i] == ids[team]) {
                break;
            }
        }
    } while (i == 12 || ids[0] == ids[1]);
    lbl_2_bss_F410._10[team] = i;
}

// .text:0x00014CA0 size:0x318
void CaptainSelectStickMove(u8 port, PadButtons* pad) {
    s32 player;
    s32 id;
    s32 i;

    if (g_d_GameSettings.GameModeSelected != 5) {
        if (g_d_GameSettings._10 == 0 && port != 0) {
            player = lbl_8034E9A0.ports[0] == 0;
            lbl_803C6028._74[player] = 1;
        } else {
            player = lbl_8034E9A0.ports[port];
            lbl_803C6028._74[player] = 0;
        }
        switch (player) {
        case 0:
            CaptainSelectSetCursors(0, lbl_2_bss_F410._10[port], -1, -1, -1);
            break;
        case 1:
            CaptainSelectSetCursors(0, -1, lbl_2_bss_F410._10[port], -1, -1);
            break;
        case 2:
            CaptainSelectSetCursors(0, -1, -1, lbl_2_bss_F410._10[port], -1);
            break;
        case 3:
            CaptainSelectSetCursors(0, -1, -1, -1, lbl_2_bss_F410._10[port]);
            break;
        }
        id = CaptainSelectMoveCursor(player, pad->held, pad->pressed, pad->repeat);
        for (i = 0; i < 12; i++) {
            if (lbl_800FE5D4[i] == id) {
                id = i;
                break;
            }
        }
        lbl_2_bss_F410._10[port] = id;
    } else {
        id = CaptainSelectStepCursor(pad->held, pad->pressed, pad->repeat);
        for (i = 0; i < 6; i++) {
            if (id == lbl_800FE930[lbl_80361B20[0xF4]][i]) {
                id = i;
                break;
            }
        }
        lbl_2_bss_F410._10[0] = id;
    }
}

// .text:0x00014BB8 size:0xE8
void CaptainSelectPlayCharAnim(u8 port, s32 mode) {
    switch (mode) {
    case 0:
        AnimateCharacter(port, 0x6A, 0, 1, 1, 0, 0, -1);
        QueueCharacterAnimation(port, 0x6B, 1, 1, 0, 0, -1);
        lbl_2_bss_100B8._40[port] = 0;
        break;
    case 1:
        AnimateCharacter(port, 0x69, 1, 1, 1, 0, 0, -1);
        lbl_2_bss_100B8._40[port] = 1;
        break;
    }
}

// .text:0x00014790 size:0x428
void CaptainSelectGuestPadInput(void) {
    s8 port = -1;
    s32 i;
    s32 prev;

    if (lbl_2_bss_100B8._19 == 0 || lbl_2_bss_100B8._1A != 0 || g_d_GameSettings.GameModeSelected == 5) {
        return;
    }
    if (lbl_803C66B0.rows[2].port[1] == 1) {
        return;
    }
    for (i = 1; i < 4; i++) {
        if (lbl_8034E9A0._46FC[i] != 0 && (lbl_803C77B8[i].pressed & 0x100)) {
            port = i;
            break;
        }
    }
    if (port != -1 && lbl_803C5EA4._05 == 0) {
        if (lbl_2_bss_100B8._10[1] != 0) {
            lbl_2_bss_100B8._10[1] = 0;
            lbl_2_bss_100B8._12[1] = 0;
            CaptainSelectSetCellOwner(1, lbl_8034E9A0.captains[1], 0);
            lbl_8034E9A0._4757[lbl_8034E9A0.captains[1]] = 0;
            lbl_8034E9A0.captains[1] = -1;
        }
        lbl_8034E9A0._46FC[port] = 0;
        lbl_803C5EA4._05 = 1;
        lbl_8034E9A0.ports[port] = lbl_8034E9A0.ports[1];
        lbl_8034E9A0.ports[1] = port;
        lbl_803C66B0.teamForPort[0] = 0;
        lbl_803C66B0.teamForPort[1] = 1;
        if (lbl_8034E9A0._4757[0] != 0 || lbl_2_bss_F410._10[0] == 0) {
            lbl_803C6724._00[1] = 1;
        } else {
            lbl_803C6724._00[1] = 0;
        }
        lbl_803C6028._74[lbl_8034E9A0.ports[1]] = 0;
        RequestMovie(1, 1);
        g_d_GameSettings._10 = 1;
        lbl_803297E0.pause._25[1] = 0;
        lbl_803C6028._7F[1] = -1;
        if (lbl_2_bss_F410._10[0] == 0) {
            lbl_2_bss_F410._10[1] = 1;
        } else {
            lbl_2_bss_F410._10[1] = 0;
        }
        lbl_803C6028._74[lbl_8034E9A0.ports[1]] = 0;
        switch (lbl_8034E9A0.ports[1]) {
        case 0:
            CaptainSelectSetCursors(0, lbl_2_bss_F410._10[1], -1, -1, -1);
            break;
        case 1:
            CaptainSelectSetCursors(0, -1, lbl_2_bss_F410._10[1], -1, -1);
            break;
        case 2:
            CaptainSelectSetCursors(0, -1, -1, lbl_2_bss_F410._10[1], -1);
            break;
        case 3:
            CaptainSelectSetCursors(0, -1, -1, -1, lbl_2_bss_F410._10[1]);
            break;
        }
        prev = -1;
        while (!CaptainSelectHoldToConfirm(lbl_2_bss_F410._10[1], prev, 1, 1)) {
            prev = lbl_2_bss_F410._10[1];
        }
        lbl_8034E9A0.setupFlags[4] = 0;
        if (lbl_2_bss_F468._45[1] != 0) {
            lbl_2_bss_F468._45[1] = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        }
        lbl_8034E9A0.pads[1].held = lbl_8034E9A0.pads[1].pressed = lbl_8034E9A0.pads[1].repeat = 0;
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
    }
}

// .text:0x00014574 size:0x21C
void TeamSelectDebugCamInput(PadButtons* pad) {
    f32 pos;

    if (pad->repeat & 8) {
        if (pad->held & 0x200) {
            lbl_2_bss_1010C.pos.x += 0.1f;
        } else if (pad->held & 0x100) {
            lbl_2_bss_1010C.pos.y += 1.0f;
        } else if (pad->held & 0x400) {
            lbl_2_bss_1010C.pos.z += 0.1f;
        }
    } else if (pad->repeat & 4) {
        if (pad->held & 0x200) {
            lbl_2_bss_1010C.pos.x -= 0.1f;
        } else if (pad->held & 0x100) {
            lbl_2_bss_1010C.pos.y -= 0.1f;
        } else if (pad->held & 0x400) {
            lbl_2_bss_1010C.pos.z -= 0.1f;
        }
    } else if (pad->repeat & 1) {
        if (pad->held & 0x200) {
            pos = 320.0f + lbl_2_data_20F8[0].x;
            pos -= 0.1;
            lbl_2_data_20F8[0].x = pos - 320.0f;
        } else if (pad->held & 0x100) {
            pos = 320.0f + lbl_2_data_20F8[0].y;
            pos -= 0.1;
            lbl_2_data_20F8[0].y = pos - 320.0f;
        }
    } else if (pad->repeat & 2) {
        if (pad->held & 0x200) {
            pos = 320.0f + lbl_2_data_20F8[0].x;
            pos += 0.1;
            lbl_2_data_20F8[0].x = pos - 320.0f;
        } else if (pad->held & 0x100) {
            pos = 320.0f + lbl_2_data_20F8[0].y;
            pos += 0.1;
            lbl_2_data_20F8[0].y = pos - 320.0f;
        }
    }
}

// .text:0x00014220 size:0x354
void CaptainSelectDebugInput(PadButtons* pad) {
    switch (lbl_2_bss_100B8._50) {
    case 0:
        CaptainSelectDebugMenuInput(pad);
        break;
    case 1:
        CaptainSelectDebugSettingsInput(pad);
        break;
    case 2:
        CaptainSelectDebugUnlockCharsInput(pad);
        break;
    case 3:
        CaptainSelectDebugSaveFlagInput(pad);
        break;
    case 4:
        CaptainSelectDebugSaveFlagsInput(pad);
        break;
    }
}

// .text:0x00014164 size:0xBC
void CaptainSelectDebugMenuInput(PadButtons* pad) {
    if (pad->repeat & 8) {
        lbl_2_bss_100B8._51--;
        if (lbl_2_bss_100B8._51 == 0) {
            lbl_2_bss_100B8._51 = 4;
        }
    } else if (pad->repeat & 4) {
        lbl_2_bss_100B8._51++;
        if (lbl_2_bss_100B8._51 == 5) {
            lbl_2_bss_100B8._51 = 1;
        }
    } else if (pad->pressed & 0x100) {
        lbl_2_bss_100B8._50 = lbl_2_bss_100B8._51;
    } else if (pad->pressed & 0x200) {
        lbl_2_bss_100B8._4C = 0;
        lbl_2_bss_100B8._50 = 0;
        lbl_2_bss_100B8._51 = 1;
        lbl_2_bss_100B8._4B = 0;
    }
}

// .text:0x0001406C size:0xF8
void CaptainSelectDebugSettingsInput(PadButtons* pad) {
    if (pad->repeat & 8) {
        lbl_2_bss_100B8._4C--;
        if (lbl_2_bss_100B8._4C < 0) {
            lbl_2_bss_100B8._4C = 5;
        }
    } else if (pad->repeat & 4) {
        lbl_2_bss_100B8._4C++;
        if (lbl_2_bss_100B8._4C == 6) {
            lbl_2_bss_100B8._4C = 0;
        }
    } else if (pad->repeat & 1) {
        g_d_GameSettings.characterSetUnlocked[lbl_2_bss_100B8._4C] ^= 1;
    } else if (pad->repeat & 2) {
        g_d_GameSettings.characterSetUnlocked[lbl_2_bss_100B8._4C] ^= 1;
    } else if (pad->pressed & 0x200) {
        lbl_2_bss_100B8._50 = 0;
    }
}

// .text:0x00013D70 size:0x2FC
void CaptainSelectDebugUnlockCharsInput(PadButtons* pad) {
    s32 i;

    if (pad->repeat & 8) {
        lbl_2_bss_100B8._4D--;
        if (lbl_2_bss_100B8._4D < 0) {
            lbl_2_bss_100B8._4D = 53;
        }
    } else if (pad->repeat & 4) {
        lbl_2_bss_100B8._4D++;
        if (lbl_2_bss_100B8._4D == 54) {
            lbl_2_bss_100B8._4D = 0;
        }
    } else if (pad->repeat & 1) {
        lbl_80361B20[lbl_2_bss_100B8._4D] ^= 1;
    } else if (pad->repeat & 2) {
        lbl_80361B20[lbl_2_bss_100B8._4D] ^= 1;
    } else if (pad->pressed & 0x800) {
        for (i = 0; i < 54; i++) {
            lbl_80361B20[i] = 1;
        }
    } else if (pad->pressed & 0x400) {
        for (i = 0; i < 54; i++) {
            lbl_80361B20[i] = 0;
        }
    } else if (pad->pressed & 0x200) {
        lbl_2_bss_100B8._50 = 0;
    }
}

// .text:0x00013CA0 size:0xD0
void CaptainSelectDebugSaveFlagInput(PadButtons* pad) {
    if (pad->repeat & 8) {
        lbl_2_bss_100B8._4E--;
        if (lbl_2_bss_100B8._4E < 0) {
            lbl_2_bss_100B8._4E = 5;
        }
    } else if (pad->repeat & 4) {
        lbl_2_bss_100B8._4E++;
        if (lbl_2_bss_100B8._4E == 6) {
            lbl_2_bss_100B8._4E = 0;
        }
    } else if (pad->repeat & 1) {
        lbl_80361B20[0xF5] ^= 1;
    } else if (pad->repeat & 2) {
        lbl_80361B20[0xF5] ^= 1;
    } else if (pad->pressed & 0x200) {
        lbl_2_bss_100B8._50 = 0;
    }
}

// .text:0x00013BA4 size:0xFC
void CaptainSelectDebugSaveFlagsInput(PadButtons* pad) {
    if (pad->repeat & 8) {
        lbl_2_bss_100B8._4F--;
        if (lbl_2_bss_100B8._4F < 0) {
            lbl_2_bss_100B8._4F = 3;
        }
    } else if (pad->repeat & 4) {
        lbl_2_bss_100B8._4F++;
        if (lbl_2_bss_100B8._4F == 4) {
            lbl_2_bss_100B8._4F = 0;
        }
    } else if (pad->repeat & 1) {
        lbl_80361B20[0xE4 + lbl_2_bss_100B8._4F] ^= 1;
    } else if (pad->repeat & 2) {
        lbl_80361B20[0xE4 + lbl_2_bss_100B8._4F] ^= 1;
    } else if (pad->pressed & 0x200) {
        lbl_2_bss_100B8._4F = 0;
        lbl_2_bss_100B8._50 = 0;
    }
}
