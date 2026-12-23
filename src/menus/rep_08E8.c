#include "game/UnknownHomes_Game.h"
#include "menus/map_data.h"
#include "static/team_setup.h"
#include "static/mission_tables.h"
#include "game/scoreboard.h"
#include "static/text_state.h"
#include "static/save_flags.h"
#include "static/heap.h"
#define REP_HEADER_DATA repHeaderData_2_8E8
#include "header_rep_data.h"
#include "menus/rep_08E8.h"
#include "menus/menu_camera.h"
#include "menus/camera.h"
#include "menus/scene.h"
#include "static/UnknownHomes_Static.h"
#include "menus/menu_models.h"
#include "static/model_work.h"
#include "static/anim.h"
#include "C3/actor.h"
#include "Dolphin/gx.h"
#include "Dolphin/vec.h"
#include "musyx/musyx.h"
#include "stdlib.h"
#include "math.h"
#include "string.h"
#include "menus/menu_dialog.h"
#include "menus/map_walkers.h"
#include "menus/map_props.h"
#include "static/objinit.h"
#include "static/sound_system.h"
#include "static/cameras.h"
#include "static/static_80062578.h"
#include "static/graphic.h"
#include "static/challenge_missions.h"
#include "static/spani_default.h"
#include "static/particle.h"
#include "static/mcard_tasks.h"

typedef struct MenuTask08E8 {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ struct MenuTask08E8* _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x16 - 0x12];
    /* 0x16 */ s16 _16;
} MenuTask08E8;

typedef struct AramEntry08E8 {
    /* 0x0 */ u32 _0[4];
} AramEntry08E8; // size: 0x10

// One entry per character, 0x34 bytes (starMissionCompletionTracker)
typedef struct MenuMissionPair08E8 {
    /* 0x0 */ s8 _0;
    /* 0x1 */ s8 _1;
} MenuMissionPair08E8; // size: 0x2

typedef struct MenuCharacter08E8 {
    /* 0x00 */ ScoutFlagTable* _00;
    /* 0x04 */ s8 _04;
    /* 0x05 */ s8 _05;
    /* 0x06 */ s8 _06;
    /* 0x07 */ s8 _07;
    /* 0x08 */ u8 _08;
    /* 0x09 */ MenuMissionPair08E8 _09[10];
    /* 0x1D */ MenuMissionPair08E8 _1D[10];
    /* 0x31 */ s8 _31;
    /* 0x32 */ u8 _32[0x34 - 0x32];
} MenuCharacter08E8; // size: 0x34

typedef struct SortEntry08E8 {
    /* 0x0 */ s32 key;
    /* 0x4 */ s32 value;
} SortEntry08E8; // size: 0x8

typedef struct MenuRosterEntry08E8 {
    /* 0x0 */ s16 _0;
    /* 0x2 */ u8 _2[0x6 - 0x2];
} MenuRosterEntry08E8; // size: 0x6

typedef struct MenuSlot08E8 {
    /* 0x0 */ u8 _0[0x2];
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3[0x5 - 0x3];
    /* 0x5 */ u8 _5;
    /* 0x6 */ u8 _6[0xA - 0x6];
} MenuSlot08E8; // size: 0xA

typedef struct MenuTracker08E8 {
    /* 0x0000 */ MenuCharacter08E8 _0000[0x36];
    /* 0x0AF8 */ MenuCharacter08E8 _0AF8[0x36];
    /* 0x15F0 */ u8 _15F0;
    /* 0x15F1 */ s8 _15F1[0x14];
    /* 0x1605 */ u8 _1605;
    /* 0x1606 */ u8 _1606;
    /* 0x1607 */ u8 _1607[0x16C0 - 0x1607];
    /* 0x16C0 */ s16 _16C0;
    /* 0x16C2 */ s16 _16C2;
    /* 0x16C4 */ u8 _16C4[0x40B8 - 0x16C4];
    /* 0x40B8 */ MenuRosterEntry08E8 _40B8[9];
    /* 0x40EE */ MenuSlot08E8 _40EE[0x33];
    /* 0x42EC */ s32 _42EC;
    /* 0x42F0 */ u8 _42F0[0x43BC - 0x42F0];
    /* 0x43BC */ s16 _43BC;
    /* 0x43BE */ s16 _43BE;
    /* 0x43C0 */ u8 _43C0[0x43C2 - 0x43C0];
    /* 0x43C2 */ s8 _43C2[0x14];
    /* 0x43D6 */ u8 _43D6[0x36];
    /* 0x440C */ u8 _440C[0x4415 - 0x440C];
    /* 0x4415 */ u8 _4415;
    /* 0x4416 */ u8 _4416[0x4418 - 0x4416];
    /* 0x4418 */ u8 _4418;
    /* 0x4419 */ u8 _4419[0x441B - 0x4419];
    /* 0x441B */ u8 _441B;
    /* 0x441C */ u8 _441C;
    /* 0x441D */ u8 _441D;
    /* 0x441E */ u8 _441E;
    /* 0x441F */ u8 _441F;
    /* 0x4420 */ u8 _4420;
    /* 0x4421 */ u8 _4421;
    /* 0x4422 */ u8 _4422;
    /* 0x4423 */ u8 _4423;
    /* 0x4424 */ u8 _4424;
    /* 0x4425 */ u8 _4425;
    /* 0x4426 */ u8 _4426;
    /* 0x4427 */ u8 _4427;
    /* 0x4428 */ u8 _4428;
    /* 0x4429 */ u8 _4429;
    /* 0x442A */ u8 _442A;
    /* 0x442B */ u8 _442B[0x444A - 0x442B];
    /* 0x444A */ u8 _444A;
    /* 0x444B */ s8 _444B;
    /* 0x444C */ u8 _444C;
    /* 0x444D */ s8 _444D[0x36];
    /* 0x4483 */ s8 _4483[0x36];
    /* 0x44B9 */ s8 _44B9[0x36];
    /* 0x44EF */ s8 _44EF;
    /* 0x44F0 */ u8 _44F0[0x44F6 - 0x44F0];
    /* 0x44F6 */ s8 _44F6;
    /* 0x44F7 */ s8 _44F7;
    /* 0x44F8 */ s8 _44F8[5];
    /* 0x44FD */ s8 _44FD;
} MenuTracker08E8;

extern MenuTracker08E8* gMissionTracker;

extern struct {
    /* 0x00 */ u8 _00[0x36];
    /* 0x36 */ u8 _36[0xC6 - 0x36];
    /* 0xC6 */ u8 _C6[5][4];
    /* 0xDA */ u8 _DA[0xF4 - 0xDA];
    /* 0xF4 */ u8 _F4;
} *lbl_2_bss_1A8244;

extern struct {
    /* 0x000000 */ u8 _000000[0x195424];
    /* 0x195424 */ void* _195424;
    /* 0x195428 */ void* _195428;
    /* 0x19542C */ s32 _19542C[15];
    /* 0x195468 */ u8 _195468[0x1972B8 - 0x195468];
    /* 0x1972B8 */ u8 _1972B8;
    /* 0x1972B9 */ u8 _1972B9[0x197450 - 0x1972B9];
    /* 0x197450 */ SortEntry08E8 _197450[55];
    /* 0x197608 */ u8 _197608[0x19769C - 0x197608];
    /* 0x19769C */ s32 _19769C;
    /* 0x1976A0 */ u8 _1976A0[0x1976A8 - 0x1976A0];
    /* 0x1976A8 */ s32 _1976A8;
    /* 0x1976AC */ u8 _1976AC[0x197746 - 0x1976AC];
    /* 0x197746 */ s16 _197746;
    /* 0x197748 */ u8 _197748[0x197766 - 0x197748];
    /* 0x197766 */ s16 _197766;
    /* 0x197768 */ s16 _197768;
    /* 0x19776A */ s16 _19776A;
    /* 0x19776C */ s16 _19776C;
    /* 0x19776E */ s16 _19776E;
    /* 0x197770 */ s16 _197770;
    /* 0x197772 */ s16 _197772;
    /* 0x197774 */ s16 _197774;
    /* 0x197776 */ s16 _197776;
    /* 0x197778 */ s16 _197778;
    /* 0x19777A */ s16 _19777A;
    /* 0x19777C */ s16 _19777C;
    /* 0x19777E */ s16 _19777E;
    /* 0x197780 */ s16 _197780;
    /* 0x197782 */ s16 _197782;
    /* 0x197784 */ u8 _197784[0x197792 - 0x197784];
    /* 0x197792 */ s16 _197792;
    /* 0x197794 */ s16 _197794;
    /* 0x197796 */ s16 _197796;
    /* 0x197798 */ s16 _197798;
    /* 0x19779A */ u8 _19779A[0x1977A2 - 0x19779A];
    /* 0x1977A2 */ s16 _1977A2[0x36];
    /* 0x19780E */ s16 _19780E[5];
    /* 0x197818 */ s16 _197818[5];
    /* 0x197822 */ u8 _197822[0x197843 - 0x197822];
    /* 0x197843 */ s8 _197843;
    /* 0x197844 */ u8 _197844[0x197846 - 0x197844];
    /* 0x197846 */ u8 _197846;
    /* 0x197847 */ u8 _197847;
    /* 0x197848 */ u8 _197848[0x19784A - 0x197848];
    /* 0x19784A */ u8 _19784A;
    /* 0x19784B */ u8 _19784B[0x19785B - 0x19784B];
    /* 0x19785B */ u8 _19785B;
    /* 0x19785C */ u8 _19785C[0x197863 - 0x19785C];
    /* 0x197863 */ s8 _197863;
    /* 0x197864 */ u8 _197864[0x197866 - 0x197864];
    /* 0x197866 */ s8 _197866;
    /* 0x197867 */ u8 _197867;
    /* 0x197868 */ s8 _197868[0x36];
    /* 0x19789E */ u8 _19789E[0x1978F1 - 0x19789E];
    /* 0x1978F1 */ u8 _1978F1;
    /* 0x1978F2 */ u8 _1978F2[0x1978F4 - 0x1978F2];
    /* 0x1978F4 */ u8 _1978F4;
    /* 0x1978F5 */ u8 _1978F5[0x1978F7 - 0x1978F5];
    /* 0x1978F7 */ u8 _1978F7;
} *gMenuScene;

typedef struct DrawCallback08E8 {
    /* 0x0 */ s32 _0;
    /* 0x4 */ void (*fn)(void);
} DrawCallback08E8; // size: 0x8

extern ModelWork* lbl_2_bss_340140;
extern u8 gSfxVolumes[0x10];
extern u8 gFrameBufferIndex;
extern u32 lbl_803CBD0C;
extern u8 lbl_800F5D98[];
extern u8 lbl_800F71D8[];

extern void ActorObjectDrawAll(void* model, MtxPtr mtx);
extern void LITXForm(LITObj* light, Mtx view);
extern void LITAlloc(LITObj** light);
extern void LITInitAttn(LITObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
extern void LITInitPos(LITObj* light, f32 x, f32 y, f32 z);
extern void LITInitColor(LITObj* light, GXColor color);
extern void LITInitDir(LITObj* light, f32 nx, f32 ny, f32 nz);

// menu_dialog (an empty function there)

extern void* gCurrentTask;
extern void ACTSetAnimTime(ModelNode* actor, f32 frame);
extern void ACTSetAnimSpeed(ModelNode* actor, f32 speed);
extern void ACTSetAnimFlag(ModelNode* actor, u8 flag);
extern void ACTSetBoneMirrorTable(ModelNode* actor, void* arg1);
extern void ActorObjectUpdateBones(ModelSlot* ref);
extern u8 ACTCullTest(s32 arg0, ModelNode* actor, Mtx mtx);

// menu_camera

Vec lbl_2_data_12EA8 = { 0.8f, 0.8f, 0.8f };
Vec lbl_2_data_12EB4 = { 0.8f, 0.8f, 0.8f };
AramEntry08E8 lbl_2_data_12EC0[54] = {
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x400431B4, 0x0EB1D800, 0x0002B22C } },
    { { 0x0000040B, 0x400396A0, 0x0EB49000, 0x00026ED4 } },
    { { 0x0000040B, 0x4003ED8C, 0x0EB70000, 0x00028C4C } },
    { { 0x0000040B, 0x40036944, 0x0EB99000, 0x00022DF4 } },
    { { 0x0000040B, 0x40039B44, 0x0EBBC000, 0x00026618 } },
    { { 0x0000040B, 0x400320E4, 0x0EBE2800, 0x00021E2C } },
    { { 0x0000040B, 0x40030878, 0x0EC04800, 0x0001DD80 } },
    { { 0x0000040B, 0x4002D3C4, 0x0EC22800, 0x0001B3EC } },
    { { 0x0000040B, 0x40035258, 0x0EC3E000, 0x000238DC } },
    { { 0x0000040B, 0x40041ED0, 0x0EC62000, 0x00029B84 } },
    { { 0x0000040B, 0x400414AC, 0x0EC8C000, 0x0002D160 } },
    { { 0x0000040B, 0x4002E988, 0x0ECB9800, 0x0001E0BC } },
    { { 0x0000040B, 0x4002FED0, 0x0ECD8000, 0x0001C398 } },
    { { 0x0000040B, 0x4001FF28, 0x0ECF4800, 0x00015000 } },
    { { 0x0000040B, 0x40032CF4, 0x0ED09800, 0x0001F4E4 } },
    { { 0x0000040B, 0x40021EF4, 0x0ED29000, 0x00015114 } },
    { { 0x0000040B, 0x40038998, 0x0ED3E800, 0x00023948 } },
    { { 0x0000040B, 0x4001CE38, 0x0ED62800, 0x00011B30 } },
    { { 0x0000040B, 0x40032FDC, 0x0ED74800, 0x00021154 } },
    { { 0x0000040B, 0x4002ED24, 0x0ED96000, 0x0001E94C } },
    { { 0x0000040B, 0x40031490, 0x0EDB5000, 0x0001F824 } },
    { { 0x0000040B, 0x40030370, 0x0EDD5000, 0x0001EB70 } },
    { { 0x0000040B, 0x40030370, 0x0EDF4000, 0x0001EB70 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x40032428, 0x0EE58000, 0x0001F020 } },
    { { 0x0000040B, 0x40036CD8, 0x0EE77800, 0x00023828 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4 } },
    { { 0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4 } },
    { { 0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4 } },
    { { 0x0000040B, 0x40029748, 0x0F08B800, 0x0001ABF4 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
    { { 0x0000040B, 0x4003C4B8, 0x0EAF7000, 0x000265A8 } },
};
void* lbl_2_data_13220[2] = { lbl_800F5D98, lbl_800F71D8 };
DrawCallback08E8 lbl_2_data_13228[2] = { { 2, MenuDebugGridDraw }, { 2, MenuDebugGridDraw } };
u16 lbl_2_data_13238[2] = { 0x16, 0xB };
AramEntry08E8 lbl_2_data_1323C = { { 0x0000040B, 0x400B2CB8, 0x18E3F000, 0x00053454 } };
AramEntry08E8 lbl_2_data_1324C = { { 0x0000040B, 0x40076AE0, 0x18ED7000, 0x00036BC8 } };
AramEntry08E8 lbl_2_data_1325C = { { 0x0000040B, 0x4011EC24, 0x18F0E000, 0x000D8818 } };
AramEntry08E8 lbl_2_data_1326C = { { 0x0000040B, 0x40069DFC, 0x18E92800, 0x000408D0 } };
static AramEntry08E8 lbl_2_data_1327C = { { 0x0000040B, 0x4009947C, 0x18FE7000, 0x0002F758 } };
static AramEntry08E8 lbl_2_data_1328C = { { 0x0000040B, 0x4006DC60, 0x19016800, 0x00024F50 } };
static AramEntry08E8 lbl_2_data_1329C = { { 0x0000040B, 0x400A2AB4, 0x1903B800, 0x000371F8 } };
static AramEntry08E8 lbl_2_data_132AC = { { 0x0000040B, 0x400A97F4, 0x19073000, 0x00048EEC } };
static AramEntry08E8 lbl_2_data_132BC = { { 0x0000040B, 0x4007B2D0, 0x190BC000, 0x0002B520 } };
static AramEntry08E8 lbl_2_data_132CC = { { 0x0000040B, 0x400AF4E8, 0x190E7800, 0x0004D804 } };
AramEntry08E8 lbl_2_data_132DC = { { 0x0000040B, 0x4023491C, 0x19135800, 0x00082928 } };
Vec lbl_2_data_132EC = { 0.0f, 0.0f, 0.0f };
u32 lbl_2_data_132F8[3] = { 0 };
Vec lbl_2_data_13304 = { 0.0f, 0.0f, 0.0f };
Vec lbl_2_data_13310 = { 0.0f, 0.0f, 0.0f };
DrawCallback08E8 lbl_2_data_1331C = { 2, MenuDrawActors };
u32 lbl_2_data_13324[20] = {
    0x00000000, 0x00000004, 0x00000014, 0x00013880, 0x00007530, 0x000130B0, 0x0000003C, 0x0000000A, 0x0001A9C8, 0x00018A88,
    0x00000000, 0x0000003C, 0x00C35000, 0x00000000, 0x00000000, 0x00000000, 0xFFFFFF00, 0x00000000, 0x000124F8, 0x00000000,
};
u32* lbl_2_data_13374 = lbl_2_data_13324;

// .bss
static u16 lbl_2_bss_55C8[0x10];
static u16 lbl_2_bss_55C6;
static u16 lbl_2_bss_55C4;
static u16 lbl_2_bss_55C2;
static u8 lbl_2_bss_55C0;
static f32 lbl_2_bss_55BC;
static f32 lbl_2_bss_55B8;

// .text:0x0004EB64 size:0x38
s32 MenuLoadSpani8(void) {
    return SpaniLoad(&lbl_2_data_1323C, 8) != 0;
}

// .text:0x0004EB2C size:0x38
s32 MenuLoadSpani15(void) {
    return SpaniLoad(&lbl_2_data_1324C, 0x15) != 0;
}

// .text:0x0004EAF4 size:0x38
s32 MenuLoadSpaniC(void) {
    return SpaniLoad(&lbl_2_data_1325C, 0xC) != 0;
}

// .text:0x0004EABC size:0x38
s32 MovieLoadPanels(void) {
    return SpaniLoad(&lbl_2_data_1326C, 0x17) != 0;
}

// .text:0x0004E9A8 size:0x114
s32 ChallengeMapLoadStagePanels(void) {
    switch (gMissionTracker->_441C) {
    case 0:
        if (SpaniLoad(&lbl_2_data_1327C, 0x18) == 0) {
            return 0;
        }
        break;
    case 1:
        if (SpaniLoad(&lbl_2_data_1328C, 0x18) == 0) {
            return 0;
        }
        break;
    case 2:
        if (SpaniLoad(&lbl_2_data_1329C, 0x18) == 0) {
            return 0;
        }
        break;
    case 3:
        if (SpaniLoad(&lbl_2_data_132AC, 0x18) == 0) {
            return 0;
        }
        break;
    case 4:
        if (SpaniLoad(&lbl_2_data_132BC, 0x18) == 0) {
            return 0;
        }
        break;
    case 5:
        if (SpaniLoad(&lbl_2_data_132CC, 0x18) == 0) {
            return 0;
        }
        break;
    }
    return 1;
}

// .text:0x0004E970 size:0x38
s32 ChallengeMapLoadPanels(void) {
    return SpaniLoad(&lbl_2_data_132DC, 0x17) != 0;
}

// .text:0x0004E94C size:0x24
void MenuFreeSpani8(void) {
    SpaniFree(8);
}

// .text:0x0004E928 size:0x24
void MenuFreeSpani15(void) {
    SpaniFree(0x15);
}

// .text:0x0004E904 size:0x24
void MenuFreeSpaniC(void) {
    SpaniFree(0xC);
}

// .text:0x0004E8E0 size:0x24
void MenuFreeSpani17Alt(void) {
    SpaniFree(0x17);
}

// .text:0x0004E8BC size:0x24
void MenuFreeSpani18(void) {
    SpaniFree(0x18);
}

// .text:0x0004E898 size:0x24
void MenuFreeSpani17(void) {
    SpaniFree(0x17);
}

// .text:0x0004E878 size:0x20
void MenuSlotTaskCreate(void* task, u32* layout) {
    SlotTaskCreate(task, (struct SpaniDesc*)layout);
}

// .text:0x0004E858 size:0x20
void MenuSlotTaskRelease(void* task) {
    SlotTaskRelease(task);
}

// .text:0x0004E824 size:0x34
void MenuSaveHeapBounds(void) {
    gMenuScene->_195424 = gHeap.lo;
    gMenuScene->_195428 = gHeap.hi;
}

// .text:0x0004E7EC size:0x38
void MenuRestoreHeapBounds(void) {
    HeapSetBounds(gMenuScene->_195424, gMenuScene->_195428);
}

// .text:0x0004E7A4 size:0x48
void MenuStartMemcardSaveFlow(void) {
    McardTaskStart(0, 0, 0, 1, 1, 4, 1, 3, 0);
}

// .text:0x0004E1C0 size:0x5E4
void ChallengeSetupNodeOpponent(void) {
    if (gMissionTracker->_44EF == 0) {
        gMenuScene->_197843 = -1;
        gMissionTracker->_441E = gMissionTracker->_40EE[gMissionTracker->_16C2]._5;
        gMissionTracker->_441F = lbl_803CB8F0[gMissionTracker->_441E];
        ChallengePickStadium();
        gMissionTracker->_444A = 0;
        ChallengeSaveScoutCounts();
        StarMissionSaveGoalStates();
        return;
    }
    gMenuScene->_197843 = -1;
    gMissionTracker->_441E = 0;
    gMissionTracker->_441F = 0;
    ChallengePickStadium();
    gMissionTracker->_444A = 0;
    ChallengeSaveScoutCounts();
    StarMissionSaveGoalStates();
}

// .text:0x0004DEE8 size:0x2D8
void ChallengeSetupBowserJrMatch(void) {
    gMenuScene->_197843 = -1;
    gMissionTracker->_441E = 1;
    gMissionTracker->_441F = 0x13;
    gMissionTracker->_444A = 0;
    ChallengeSaveScoutCounts();
    StarMissionSaveGoalStates();
}

// .text:0x0004DC24 size:0x2C4
void ChallengeSetupWalker1Match(void) {
    gMenuScene->_197843 = -1;
    gMissionTracker->_441E = 1;
    ChallengeSaveScoutCounts();
    StarMissionSaveGoalStates();
}

// .text:0x0004D960 size:0x2C4
void ChallengeSetupWalker1MatchAlt(void) {
    gMenuScene->_197843 = -1;
    gMissionTracker->_441E = 1;
    ChallengeSaveScoutCounts();
    StarMissionSaveGoalStates();
}

// .text:0x0004D67C size:0x2E4
void ChallengeSetupRivalMatch(void) {
    s32 team;

    gMenuScene->_197843 = -1;
    team = MapWalkerGetHolder(0);
    gMissionTracker->_441E = team;
    gMissionTracker->_4420 = team - 2;
    ChallengeSaveScoutCounts();
    StarMissionSaveGoalStates();
}

// .text:0x0004D378 size:0x304
void ChallengeSetupNodeMatch(void) {
    gMenuScene->_197843 = -1;
    gMissionTracker->_441E = gMissionTracker->_40EE[gMissionTracker->_16C2]._5;
    gMissionTracker->_441F = lbl_803CB8F0[gMissionTracker->_441E];
    ChallengePickStadium();
    ChallengeSaveScoutCounts();
    StarMissionSaveGoalStates();
}

// .text:0x0004D194 size:0x1E4
void SetupChallengeMatchSettings(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 flag;
    MenuTracker08E8* tracker = gMissionTracker;

    settings->exhibitionMatchInd = 0;
    settings->bJMatchInd = 0;
    settings->miniGameStadiumIndicator = 0;
    settings->challengeDifficulty = tracker->_4415;
    flag = tracker->_44EF;
    if (flag == 1) {
        settings->home_AwaySetting = 0;
        settings->StadiumID = 1;
    } else {
        settings->StadiumID = lbl_2_data_3CC0[tracker->_441E];
        settings->home_AwaySetting = 0;
    }
    settings->bJMatchRelated = *(const volatile u8*)&gMissionTracker->_4418;
    RebuildSettingsFlags();
}

// .text:0x0004CEE0 size:0x2B4
void SetupChallengeBowserJrMatchSettings(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    u8 stadium;

    settings->exhibitionMatchInd = 0;
    settings->bJMatchInd = 1;
    g_d_GameSettings.home_AwaySetting = rand() % 2;
    g_d_GameSettings.bJMatchRelated = gMissionTracker->_4418;
    g_d_GameSettings.challengeDifficulty = gMissionTracker->_4415;
    RebuildSettingsFlags();
    stadium = gMissionTracker->_40EE[gMissionTracker->_16C2]._2;
    if (stadium >= 6) {
        if (gMissionTracker->_16C0 == 3) {
            if (stadium == 0) {
                settings->StadiumID = 0;
                settings->miniGameStadiumIndicator = 0;
            } else if (stadium == 1) {
                settings->StadiumID = 1;
                settings->miniGameStadiumIndicator = 0;
            } else {
                settings->StadiumID = 4;
                settings->miniGameStadiumIndicator = 0;
            }
        } else if (stadium == 2) {
            settings->StadiumID = 2;
            settings->miniGameStadiumIndicator = 0;
        } else if (stadium == 3) {
            settings->StadiumID = 3;
            settings->miniGameStadiumIndicator = 0;
        } else {
            settings->StadiumID = 5;
            settings->miniGameStadiumIndicator = 0;
        }
    } else {
        settings->miniGameStadiumIndicator = 0;
        settings->StadiumID = lbl_2_data_3CC0[stadium];
    }
}

// .text:0x0004CD30 size:0x1B0
void SetupMenuFromSave(void) {
    g_d_GameSettings.GameModeSelected = 7;
    g_d_GameSettings.exhibitionMatchInd = 0;
    g_d_GameSettings._33 = 6;
    g_d_GameSettings._35 = 0;
    g_d_GameSettings._36 = gMissionTracker->_441D;
    g_d_GameSettings.challengeDifficulty = gMissionTracker->_4415;
    g_d_GameSettings.bJMatchInd = 1;
    g_d_GameSettings.bJMatchRelated = gMissionTracker->_4418;
    RebuildSettingsFlags();
}

// .text:0x0004CB94 size:0x19C
void SetupMenuFromSaveMode6B(void) {
    g_d_GameSettings.GameModeSelected = 6;
    g_d_GameSettings.exhibitionMatchInd = 0;
    g_d_GameSettings._36 = gMissionTracker->_441D;
    g_d_GameSettings.bJMatchInd = 1;
    g_d_GameSettings.bJMatchRelated = gMissionTracker->_4418;
    RebuildSettingsFlags();
}

// .text:0x0004C9C4 size:0x1D0
void SetupMenuFromSaveMapped(void) {
    g_d_GameSettings.GameModeSelected = 7;
    g_d_GameSettings.exhibitionMatchInd = 0;
    g_d_GameSettings._33 = lbl_2_data_2E64[gMissionTracker->_4420];
    g_d_GameSettings._35 = 0;
    g_d_GameSettings._36 = gMissionTracker->_441D;
    g_d_GameSettings.challengeDifficulty = gMissionTracker->_4415;
    g_d_GameSettings.bJMatchRelated = *(const volatile u8*)&gMissionTracker->_4418;
    g_d_GameSettings._3A = gMenuScene->_1978F1;
    RebuildSettingsFlags();
}

// .text:0x0004C81C size:0x1A8
void SetupMenuFromSaveMode6(void) {
    g_d_GameSettings.GameModeSelected = 6;
    g_d_GameSettings.exhibitionMatchInd = 0;
    g_d_GameSettings._36 = gMissionTracker->_441D;
    g_d_GameSettings.bJMatchInd = 0;
    g_d_GameSettings.home_AwaySetting = 0;
    g_d_GameSettings.challengeDifficulty = gMissionTracker->_4415;
    g_d_GameSettings.bJMatchRelated = gMissionTracker->_4418;
    RebuildSettingsFlags();
}

// .text:0x0004C6A8 size:0x174
void RebuildSettingsFlags(void) {
    s32 i;
    GameInitVariables* settings = &g_d_GameSettings;

    for (i = 0; i < 20; i++) {
        settings->challengeCaptainStarBought[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        if (lbl_2_data_373C[i] == 0 && gMissionTracker->_43C2[i] != 0) {
            settings->challengeCaptainStarBought[i] = 1;
        }
    }
    if (gMissionTracker->_444B != -1) {
        settings->challengeCaptainStarBought[gMissionTracker->_444B] = 1;
    }
}

// .text:0x0004C3EC size:0x2BC
void ChallengePickStadium(void) {
    s32 i;
    s32 j;
    s32 teams[6];
    u8* seen = lbl_80361C18;
    u8 id;
    MenuCharacter08E8* c;

    for (i = 0; i < 6; i++) {
        teams[i] = 0;
    }
    for (i = 0; i < 0x36; i++) {
        seen[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        if (teams[i] != 0) {
            for (j = 0; j < 9; j++) {
                id = gGameSetup.lineups[i][0][j];
                seen[id] = 1;
            }
        }
    }
    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        if (c->_05 <= 3 && c->_31 == 1) {
            seen[i] = 1;
        }
    }
}

// .text:0x0004C3D8 size:0x14
s32 ChallengeMapStartNode(s32 index) {
    return lbl_2_data_3EC8[index];
}

// .text:0x0004C3C4 size:0x14
s32 ChallengeMapRivalStartNode(s32 index) {
    return lbl_2_data_3ED4[index];
}

// .text:0x0004C36C size:0x58
void ChallengeMarkLevelCleared(void) {
    gMissionTracker->_4424 = 1;
    gMissionTracker->_4425 = 1;
    gMissionTracker->_441B = 0;
    lbl_2_bss_1A8244->_C6[gMissionTracker->_441C][gMissionTracker->_4415] = 1;
    gMissionTracker->_1606 = 1;
}

// .text:0x0004C314 size:0x58
void ChallengeUpdateAllClearedFlag(void) {
    s32 i;
    s32 j;
    u8 done = 1;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            if (lbl_2_bss_1A8244->_C6[i][j] == 0) {
                done = 0;
            }
        }
    }
    lbl_2_bss_1A8244->_F4 = done;
}

// .text:0x0004B2D0 size:0x1044
void ChallengeEvalGameResult(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    u8 result;
    u8 home;
    u8 side;

    gMenuScene->_197843 = 1;
    home = settings->home_AwaySetting;
    side = lbl_80353A90.winner;
    gMissionTracker->_4418 = settings->bJMatchRelated;
    if (home == 0 && side == 0) {
        result = 0;
    } else if (home == 1 && side == 0) {
        result = 0;
    } else if (home == 0 && side == 1) {
        result = 1;
    } else if (home == 1 && side == 1) {
        result = 1;
    } else {
        result = 2;
    }

    if (lbl_2_bss_1A823C->_30 == 3) {
        if (settings->_13) {
            gMenuScene->_197843 = 1;
            gMenuScene->_19785B = 1;
            gMenuScene->_1978F7 = 2;
            ChallengeRestoreScoutCounts();
            StarMissionRestoreGoalStates();
        } else {
            if (result == 0) {
                gMenuScene->_197843 = 0;
                gMenuScene->_19785B = 0;
                gMenuScene->_1978F7 = 0;
            } else if (result == 1) {
                gMenuScene->_197843 = 1;
                gMenuScene->_19785B = 1;
                gMenuScene->_1978F7 = 0;
            } else {
                gMenuScene->_197843 = 2;
                gMenuScene->_19785B = 2;
                gMenuScene->_1978F7 = 0;
            }
            gMissionTracker->_42EC++;
        }
    } else if (lbl_2_bss_1A823C->_30 == 5) {
        if (settings->_13) {
            gMenuScene->_197843 = 1;
            gMenuScene->_19785B = 4;
            ChallengeRestoreScoutCounts();
            StarMissionRestoreGoalStates();
            gMenuScene->_1978F7 = 2;
        } else if (gMissionTracker->_4420 == 0 || gMissionTracker->_4420 == 3) {
            if (settings->_38 == 1) {
                gMenuScene->_197843 = 0;
                gMenuScene->_19785B = 3;
                gMenuScene->_1978F7 = 1;
            } else {
                gMenuScene->_197843 = 1;
                gMenuScene->_19785B = 4;
                gMenuScene->_1978F7 = 1;
            }
        } else {
            if (settings->_38 == 1) {
                gMenuScene->_197843 = 0;
                gMenuScene->_19785B = 3;
                gMenuScene->_1978F7 = 1;
            } else if (settings->_38 == 0) {
                gMenuScene->_197843 = 2;
                gMenuScene->_19785B = 5;
                gMenuScene->_1978F7 = 1;
            } else {
                gMenuScene->_197843 = 1;
                gMenuScene->_19785B = 4;
                gMenuScene->_1978F7 = 1;
            }
        }
    } else if (lbl_2_bss_1A823C->_30 == 4) {
        if (settings->_13) {
            gMenuScene->_197843 = 1;
            gMenuScene->_19785B = 7;
            ChallengeRestoreScoutCounts();
            StarMissionRestoreGoalStates();
            gMenuScene->_1978F7 = 2;
        } else {
            if (result == 0) {
                gMenuScene->_197843 = 0;
                gMenuScene->_19785B = 6;
                gMenuScene->_1978F7 = 0;
            } else if (result == 1) {
                gMenuScene->_197843 = 1;
                gMenuScene->_19785B = 7;
                gMenuScene->_1978F7 = 1;
            } else if (result == 2) {
                gMenuScene->_197843 = 2;
                gMenuScene->_19785B = 8;
                gMenuScene->_1978F7 = 1;
            }
            gMissionTracker->_42EC++;
        }
    } else {
        if (settings->_13) {
            gMenuScene->_197843 = 1;
            gMenuScene->_19785B = 10;
            ChallengeRestoreScoutCounts();
            StarMissionRestoreGoalStates();
            gMenuScene->_1978F7 = 2;
        } else if (settings->_38 == 1) {
            gMenuScene->_197843 = 0;
            gMenuScene->_1978F7 = 1;
            gMenuScene->_19785B = 9;
        } else if (settings->_38 == 0) {
            gMenuScene->_197843 = 2;
            gMenuScene->_1978F7 = 1;
            gMenuScene->_19785B = 11;
        } else {
            gMenuScene->_197843 = 1;
            gMenuScene->_1978F7 = 1;
            gMenuScene->_19785B = 10;
        }
    }
    if (gMenuScene->_197843 == 1 || gMenuScene->_197843 == 2) {
        gMissionTracker->_44F6 = 1;
    }
}

// .text:0x0004B1AC size:0x124
void ChallengeApplyLossPenalty(void) {
    s32 delta;

    ChallengeEvalGameResult();
    if (gMenuScene->_197843 == 0) {
        gMenuScene->_197778 = 0;
        gMenuScene->_197798 = 0;
    } else if (gMenuScene->_197843 == 1) {
        if (gMissionTracker->_43BC == 1) {
            delta = -1;
        } else {
            delta = -gMissionTracker->_43BC / 2;
        }
        ChallengeAddCoins(delta);
        gMenuScene->_19777A = delta;
        gMenuScene->_197798 = delta;
    } else if (gMenuScene->_197843 == 2) {
        gMenuScene->_197796 = 0;
        gMenuScene->_197798 = 0;
    }
    starMissionRelated2();
}

// .text:0x0004AEE4 size:0x2C8
void ChallengeApplyGameRewards(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    s32 total;

    ChallengeEvalGameResult();
    if (gMenuScene->_197843 == 0) {
        gMenuScene->_19777C = lbl_2_data_3840[gMissionTracker->_4420][settings->_3A];
        gMenuScene->_19777E = settings->_20[settings->_35][0] * lbl_2_data_3804[gMissionTracker->_4420][settings->_3A];
        total = gMenuScene->_19777C + gMenuScene->_19777E;
        ChallengeAddCoins(total);
        gMenuScene->_197780 = total;
        gMenuScene->_197798 = total;
    } else if (gMenuScene->_197843 == 1) {
        total = lbl_2_data_387C[gMissionTracker->_4420][settings->_3A];
        ChallengeAddCoins(total);
        gMenuScene->_197782 = total;
        gMenuScene->_197798 = total;
    } else if (gMenuScene->_197843 == 2) {
        gMenuScene->_197796 = 0;
        gMenuScene->_197798 = 0;
    }
    if (gMissionTracker->_44F8[gMissionTracker->_4420] > 0) {
        gMissionTracker->_44F8[gMissionTracker->_4420]--;
    }
    if (gMenuScene->_197843 == 0 && !(gMissionTracker->_4428 & (1 << gMissionTracker->_4420))) {
        gMissionTracker->_4423++;
        gMissionTracker->_4428 |= 1 << gMissionTracker->_4420;
    }
}

// .text:0x0004ACF8 size:0x1EC
void ChallengeApplyEarnedCoins(void) {
    GameInitVariables* settings = &g_d_GameSettings;

    ChallengeEvalGameResult();
    if (gMenuScene->_197843 == 0) {
        ChallengeAddCoins(settings->challengeMinigame_baseCoinsEarned);
        gMenuScene->_197792 = settings->challengeMinigame_baseCoinsEarned;
        gMenuScene->_197798 = settings->challengeMinigame_baseCoinsEarned;
    } else if (gMenuScene->_197843 == 1) {
        ChallengeAddCoins(lbl_2_data_38B8);
        gMenuScene->_197794 = lbl_2_data_38B8;
        gMenuScene->_197798 = lbl_2_data_38B8;
    } else if (gMenuScene->_197843 == 2) {
        gMenuScene->_197796 = 0;
        gMenuScene->_197798 = 0;
    }
    if (gMissionTracker->_44FD > 0) {
        gMissionTracker->_44FD--;
    }
    if (gMenuScene->_197843 == 0 && gMissionTracker->_4429 == 0) {
        gMissionTracker->_4429 = 1;
    }
}

// .text:0x0004AB1C size:0x1DC
// The original keeps the unused score clamps. A discarded comparison
// keeps both totals live through the second clamp.
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void ChallengeResultTallyScores(void) {
    s32 runs0;
    s32 runs1;
    BOOL firstLeads;

    ChallengeEvalGameResult();
    runs0 = lbl_80353A90.runs[0][0];
    runs1 = lbl_80353A90.runs[1][0];
    if (runs0 < 0) {
        runs0 = 0;
    }
    if (runs0 > 99) {
        runs0 = 99;
    }
    if (runs1 > 99) {
        runs1 = 99;
    }
    firstLeads = runs0 > runs1;
    (void)firstLeads;

    if (gMenuScene->_197843 == 0) {
        gMenuScene->_19776E = 0;
        gMenuScene->_197772 = 0;
        gMenuScene->_197776 = 0;
        gMenuScene->_197798 = gMenuScene->_19776E + gMenuScene->_197772 + gMenuScene->_197776;
    } else if (gMenuScene->_197843 == 1) {
        gMenuScene->_197770 = 0;
        gMenuScene->_197774 = 0;
        gMenuScene->_197798 = gMenuScene->_197770 + gMenuScene->_197774;
    } else if (gMenuScene->_197843 == 2) {
        gMenuScene->_197796 = 0;
        gMenuScene->_197798 = 0;
    }
    if (gMissionTracker->_441C != 5 || gMissionTracker->_44EF != 1) {
        if (!(gMissionTracker->_4427 & (1 << gMissionTracker->_441E))) {
            gMissionTracker->_4427 |= 1 << gMissionTracker->_441E;
        }
    }
    if (gMenuScene->_197843 == 0) {
        if (gMissionTracker->_441C == 5 && gMissionTracker->_44EF == 1) {
            gMissionTracker->_4422++;
        } else if (!(gMissionTracker->_4426 & (1 << gMissionTracker->_441E))) {
            gMissionTracker->_4422++;
            gMissionTracker->_4426 |= 1 << gMissionTracker->_441E;
        }
    }
    starMissionRelated2();
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x0004A6E8 size:0x434
void ChallengeSetResultCoinValues(void) {
    if (lbl_2_bss_1A823C->_30 == 3) {
        if (gMenuScene->_197843 == 0) {
            gMenuScene->_197766 = gMenuScene->_19776E;
            gMenuScene->_197768 = gMenuScene->_197772;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
        } else if (gMenuScene->_197843 == 1) {
            gMenuScene->_197766 = gMenuScene->_197770;
            gMenuScene->_197768 = gMenuScene->_197774;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
        } else {
            gMenuScene->_197766 = gMenuScene->_197796;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
        }
    } else if (lbl_2_bss_1A823C->_30 == 5) {
        if (gMenuScene->_197843 == 0) {
            gMenuScene->_197766 = gMenuScene->_19777C;
            gMenuScene->_197768 = gMenuScene->_19777E;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
            gMenuScene->_1976A8 = StartSoundEffect(14);
        } else if (gMenuScene->_197843 == 1) {
            gMenuScene->_197766 = gMenuScene->_197782;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
            gMenuScene->_1976A8 = StartSoundEffect(15);
        } else {
            gMenuScene->_197766 = gMenuScene->_197796;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
            gMenuScene->_1976A8 = StartSoundEffect(15);
        }
    } else if (lbl_2_bss_1A823C->_30 == 4) {
        if (gMenuScene->_197843 == 0) {
            gMenuScene->_197766 = gMenuScene->_197778;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
        } else if (gMenuScene->_197843 == 1) {
            gMenuScene->_197766 = gMenuScene->_19777A;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
        } else {
            gMenuScene->_197766 = gMenuScene->_197796;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
        }
    } else {
        if (gMenuScene->_197843 == 0) {
            gMenuScene->_197766 = gMenuScene->_197792;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
            gMenuScene->_1976A8 = StartSoundEffect(14);
        } else if (gMenuScene->_197843 == 1) {
            gMenuScene->_197766 = gMenuScene->_197794;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
            gMenuScene->_1976A8 = StartSoundEffect(15);
        } else {
            gMenuScene->_197766 = gMenuScene->_197796;
            gMenuScene->_197768 = 10000;
            gMenuScene->_19776A = 10000;
            gMenuScene->_19776C = gMenuScene->_197798;
            gMenuScene->_1976A8 = StartSoundEffect(15);
        }
    }
}

// .text:0x0004A340 size:0x3A8
void FillDummyGameResult(void) {
    s32 i;
    s32 home;
    s32 away;
    s32 j;

    g_d_GameSettings.maybeHomeAway = gMissionTracker->_441C;
    g_d_GameSettings.maybeHomeAway2 = gMissionTracker->_40EE[gMissionTracker->_16C2]._5;
    home = g_d_GameSettings.home_AwaySetting;
    away = home ^ 1;
    lbl_80353A90._F6 = 9;
    lbl_80353A90.rows[0][0] = 0;
    lbl_80353A90.rows[0][1] = 4;
    lbl_80353A90.rows[0][2] = 0;
    lbl_80353A90.rows[0][3] = 2;
    lbl_80353A90.rows[0][4] = 0;
    lbl_80353A90.rows[0][5] = 10;
    lbl_80353A90.rows[0][6] = 0;
    lbl_80353A90.rows[0][7] = 0;
    lbl_80353A90.rows[0][8] = 0;
    lbl_80353A90.rows[0][9] = 0;
    lbl_80353A90.rows[home][10] = 0;
    lbl_80353A90.rows[1][0] = 0;
    lbl_80353A90.rows[1][1] = 0;
    lbl_80353A90.rows[1][2] = 0;
    lbl_80353A90.rows[1][3] = 0;
    lbl_80353A90.rows[1][4] = 0;
    lbl_80353A90.rows[1][5] = 0;
    lbl_80353A90.rows[1][6] = 0;
    lbl_80353A90.rows[1][7] = 0;
    lbl_80353A90.rows[1][8] = 0;
    lbl_80353A90.rows[1][9] = 0;
    lbl_80353A90.rows[1][10] = 0;
    lbl_80353A90.rows[1][11] = 0;
    lbl_80353A90.rows[home + 2][0] = 0;
    lbl_80353A90.rows[away + 2][0] = 0;
    lbl_80353A90.rows[2][0] = 0;
    lbl_80353A90.rows[2][1] = 0;
    lbl_80353A90.rows[2][2] = 1;
    lbl_80353A90.rows[2][3] = 2;
    lbl_80353A90.rows[2][4] = 0;
    lbl_80353A90.rows[2][5] = 0;
    lbl_80353A90.rows[2][6] = 0;
    lbl_80353A90.rows[2][7] = 3;
    lbl_80353A90.rows[2][8] = 0;
    lbl_80353A90.rows[2][9] = 0;
    lbl_80353A90.rows[2][10] = 0;
    lbl_80353A90.rows[2][11] = 0;
    lbl_80353A90.rows[3][0] = 1;
    lbl_80353A90.rows[3][1] = 0;
    lbl_80353A90.rows[3][2] = 0;
    lbl_80353A90.rows[3][3] = 3;
    lbl_80353A90.rows[3][4] = 0;
    lbl_80353A90.rows[3][5] = 0;
    lbl_80353A90.rows[3][6] = 0;
    lbl_80353A90.rows[3][7] = 0;
    lbl_80353A90.rows[3][8] = 0;
    lbl_80353A90.rows[3][9] = 12;
    lbl_80353A90.rows[3][10] = 0;
    lbl_80353A90.rows[3][11] = 0;
    lbl_80353A90._F0[home] = 1;
    lbl_80353A90._F0[away] = 1;
    for (i = 1; i <= lbl_80353A90._F6; i++) {
        lbl_80353A90.rows[0][0] += lbl_80353A90.rows[0][i];
        lbl_80353A90.rows[1][0] += lbl_80353A90.rows[1][i];
        lbl_80353A90.rows[2][0] += lbl_80353A90.rows[2][i];
        lbl_80353A90.rows[3][0] += lbl_80353A90.rows[3][i];
    }
    if (lbl_80353A90.rows[0][0] > lbl_80353A90.rows[1][0]) {
        lbl_80353A90.winner = 0;
    } else if (lbl_80353A90.rows[0][0] < lbl_80353A90.rows[1][0]) {
        lbl_80353A90.winner = 1;
    } else {
        lbl_80353A90.winner = 2;
    }
    for (i = 0; i < 30; i++) {
        lbl_80353A90._A0[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        lbl_803532A8[0][i]._2 = 0;
        lbl_803532A8[0][i]._1b = 1;
        lbl_803532A8[0][i]._3 = 10;
        lbl_80353A90._A0[i] = i;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 9; j++) {
            lbl_803537E4[i][j]._04 = (1 - i) * 12 + i * j;
            lbl_803537E4[i][j]._05 = i + j;
            lbl_803537E4[i][j]._18 = j;
            lbl_803537E4[i][j]._10 = j * 2;
            lbl_803537E4[i][j]._12 = i + 1;
            lbl_803535C8[i][j]._1A = i * 10 + j * 3;
            lbl_803535C8[i][j]._1C = 2;
            lbl_803535C8[i][j]._0A = i + j + 2;
            lbl_803535C8[i][j]._02 = 3;
        }
    }
}

// .text:0x0004A310 size:0x30
s16 AngleDiff4096(s16 a, s16 b) {
    s16 d = __abs(a - b);
    if (d > 0x800) {
        d = 0x1000 - d;
    }
    return d;
}

// .text:0x0004A2C4 size:0x4C
s32 RadToAngle4096(f32 angle) {
    if (angle < 0.0f) {
        angle = 6.2831855f + angle;
    }
    return 2048.0f * angle / 3.1415927f;
}

// .text:0x0004A234 size:0x90
s16 MenuAtan2ToAngle4096(f32 x, f32 y) {
    s16 angle;

    if (0.0f == x) {
        if (y >= 0.0f) {
            return 0x400;
        }
        return 0xC00;
    }
    angle = 2048.0f * (f32)atan2(y, x) / 3.1415927f;
    if (angle < 0) {
        angle += 0x1000;
    }
    return angle;
}

// .text:0x0004A1E8 size:0x4C
f32 MenuAtan2Safe(f32 x, f32 y) {
    if (0.0f == x && 0.0f == y) {
        return 0.0f;
    }
    return atan2(y, x);
}

// .text:0x0004A18C size:0x5C
f32 MenuWrapAnglePi(f32 angle) {
    if (angle >= 3.1415927f) {
        while (angle >= 3.1415927f) {
            angle -= 6.2831855f;
        }
    }
    if (angle < -3.1415927f) {
        while (angle < -3.1415927f) {
            angle = 6.2831855f + angle;
        }
    }
    return angle;
}

// .text:0x0004A150 size:0x3C
s16 MenuWrapAngle4096(s16 angle) {
    if (angle < 0) {
        while (angle < 0) {
            angle += 0x1000;
        }
    }
    if (angle >= 0x1000) {
        while (angle >= 0x1000) {
            angle -= 0x1000;
        }
    }
    return angle;
}

// .text:0x0004A0C4 size:0x8C
s32 MenuStrCompare16(u16* a, u16* b) {
    while (1) {
        if ((*a & 0xC000) == 0xC000) {
            return -1;
        }
        if ((*b & 0xC000) == 0xC000) {
            return 1;
        }
        if (*a == 0x4000 && *b == 0x4000) {
            break;
        }
        if (*a == 0x4000) {
            return -1;
        }
        if (*b == 0x4000) {
            return 1;
        }
        if (*a - *b != 0) {
            return *a - *b;
        }
        a++;
        b++;
    }
    return 0;
}

// .text:0x0004A094 size:0x30
u16* TextStrCopy16(u16* dst, u16* src) {
    u16* ret = dst;
    while (*src != 0x4000) {
        *dst++ = *src++;
    }
    *dst = *src;
    return ret;
}

// .text:0x0004A068 size:0x2C
s32 MenuStrLen16(u16* str) {
    u16* p = str;
    while (*p != 0x4000) {
        p++;
    }
    return p - str;
}

// .text:0x00049F7C size:0xEC
s32 StrInsert16(u16* str, s32 max, u16 c, s32 pos) {
    s32 len = MenuStrLen16(str);

    if (len < pos || c == 0x4000 || len + 2 > max) {
        return 0;
    } else {
        while (len >= pos) {
            str[len + 1] = str[len];
            len--;
        }
        str[pos] = c;
        return (s32)str;
    }
}

// .text:0x00049EFC size:0x80
s32 MenuStrWidth16(u16* str, u16 font) {
    s32 width = 0;

    while (*str != 0x4000) {
        if (*str == 0x4003) {
            width += lbl_2_data_13238[font];
        } else if (*str == 0x4002) {
            width += lbl_2_data_13238[font] / 2;
        } else if (!(*str & 0x4000)) {
            if (*str & 0x8000) {
                width += lbl_2_data_13238[font];
            } else {
                width += lbl_2_data_13238[font] / 2;
            }
        }
        str++;
    }
    return width;
}

// .text:0x00049E5C size:0xA0
void MenuDrawNumber(s32 arg0, s32 arg1, s32 value, s32 flags, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    void* text = _OSAllocFromHeap(0x10, 0x40);

    MenuFormatNumber(text, value, flags, arg4, arg5);
    MenuDrawTextStub(text, arg0, arg1, 0, arg5, arg6, arg7, arg8);
    if (text != NULL) {
        HeapFreeLow(text);
    }
}

// .text:0x00049DB8 size:0xA4
void MenuDrawNumberStyled(s32 arg0, s32 arg1, s32 value, s32 flags, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    void* text = _OSAllocFromHeap(0x10, 0x40);

    MenuFormatNumber(text, value, flags, arg5, arg6);
    MenuDrawTextStub(text, arg0, arg1, arg4, arg6, arg7, arg8, arg9);
    if (text != NULL) {
        HeapFreeLow(text);
    }
}

// .text:0x0004917C size:0xC3C
u16* MenuFormatNumber(u16* text, s32 value, s32 flags, s32 width, s32 arg4) {
    char buf[12];
    char* p;
    s32 count = 0;
    s32 i;
    s32 j;
    s32 digit;
    s32 v;
    s32 n;

    if (flags & 0x20) {
        flags |= 4;
        if (value < 0) {
            width = 3;
        } else {
            width = 3;
        }
    } else if (flags & 0x40) {
        flags |= 4;
        width = 4;
    } else if (flags & 0x80) {
        flags |= 4;
        width = 2;
    }

    if (flags & 8) {
        if (value == 0) {
            buf[0] = ' ';
            buf[1] = ' ';
            buf[2] = ' ';
            buf[3] = ' ';
            buf[4] = ' ';
            buf[5] = ' ';
            buf[6] = ' ';
            buf[7] = '0';
            buf[8] = 0;
        } else {
            buf[8] = 0;
            v = value;
            i = 7;
            p = &buf[7];
            while (v != 0) {
                digit = v % 16;
                if (digit < 10) {
                    *p = digit + '0';
                } else {
                    *p = digit + 'a' - 10;
                }
                v /= 16;
                p--;
                i--;
            }
            for (; i >= 0; i--) {
                buf[i] = ' ';
            }
        }
    } else if (value == 0) {
        for (i = 0; i < 9; i++) {
            buf[i] = ' ';
        }
        buf[9] = '0';
        buf[10] = 0;
    } else {
        j = (value < -999999999) + 10;
        buf[j] = 0;
        j--;
        n = value;
        if (n < 0) {
            n *= -1;
        }
        p = &buf[j];
        while (n != 0) {
            *p = n % 10 + '0';
            n /= 10;
            j--;
            p--;
        }
        if (value < 0) {
            if ((flags & 0x20) || (flags & 0x40) || (flags & 0x80)) {
                buf[j] = ' ';
            } else {
                buf[j] = '-';
            }
            j--;
        }
        for (; j >= 0; j--) {
            buf[j] = ' ';
        }
    }

    if (!(flags & 6)) {
        width = 0;
    }
    p = buf + strlen(buf) - width;
    while (p != buf && p[-1] != ' ') {
        p--;
    }

    if ((flags & 4) && (flags & 1)) {
        lbl_2_bss_55C6 = *(u16*)gMenuScene->_19542C[8];
    } else if ((flags & 4) && (flags & 0x10)) {
        lbl_2_bss_55C6 = *(u16*)gMenuScene->_19542C[14];
    } else if (flags & 4) {
        lbl_2_bss_55C6 = *(u16*)gMenuScene->_19542C[13];
    } else if (flags & 1) {
        lbl_2_bss_55C6 = 0x4003;
    } else {
        lbl_2_bss_55C6 = 0x4002;
    }
    lbl_2_bss_55C2 = (flags & 1) + 0x4002;

    while (*p != 0) {
        if (*p == ' ') {
            lbl_2_bss_55C8[count] = lbl_2_bss_55C6;
        } else if (*p == '-') {
            if (flags & 0x10) {
                lbl_2_bss_55C8[count] = *(u16*)gMenuScene->_19542C[12];
            } else if (flags & 1) {
                lbl_2_bss_55C8[count] = *(u16*)gMenuScene->_19542C[11];
            } else {
                lbl_2_bss_55C8[count] = *(u16*)gMenuScene->_19542C[12];
            }
        } else if (*p >= '0' && *p <= '9') {
            if (flags & 0x10) {
                lbl_2_bss_55C8[count] = ((u16*)gMenuScene->_19542C[14])[*p - '0'];
            } else if (flags & 1) {
                lbl_2_bss_55C8[count] = ((u16*)gMenuScene->_19542C[8])[*p - '0'];
            } else {
                lbl_2_bss_55C8[count] = ((u16*)gMenuScene->_19542C[13])[*p - '0'];
            }
        } else {
            if (flags & 0x10) {
                lbl_2_bss_55C8[count] = ((u16*)gMenuScene->_19542C[14])[*p - 'a' + 12];
            } else if (flags & 1) {
                lbl_2_bss_55C8[count] = ((u16*)gMenuScene->_19542C[6])[*p - 'a'];
            } else {
                lbl_2_bss_55C8[count] = ((u16*)gMenuScene->_19542C[9])[*p - 'a'];
            }
        }
        count++;
        p++;
    }
    lbl_2_bss_55C8[count] = 0x4000;

    if (flags & 0x10) {
        lbl_2_bss_55C6 = ((u16*)gMenuScene->_19542C[14])[10];
    } else if (flags & 1) {
        lbl_2_bss_55C6 = ((u16*)gMenuScene->_19542C[13])[10];
    } else {
        lbl_2_bss_55C6 = ((u16*)gMenuScene->_19542C[13])[10];
    }
    if (flags & 0x10) {
        lbl_2_bss_55C4 = *(u16*)gMenuScene->_19542C[12];
    } else if (flags & 1) {
        lbl_2_bss_55C4 = *(u16*)gMenuScene->_19542C[11];
    } else {
        lbl_2_bss_55C4 = *(u16*)gMenuScene->_19542C[12];
    }

    if (flags & 0x20) {
        StrInsert16(lbl_2_bss_55C8, 16, lbl_2_bss_55C6, count - 2);
        if (value < 0) {
            StrInsert16(lbl_2_bss_55C8, 16, lbl_2_bss_55C4, count - 4);
        }
    } else if (flags & 0x40) {
        StrInsert16(lbl_2_bss_55C8, 16, lbl_2_bss_55C6, count - 3);
        if (value < 0) {
            StrInsert16(lbl_2_bss_55C8, 16, lbl_2_bss_55C4, count - 5);
        }
    } else if (flags & 0x80) {
        StrInsert16(lbl_2_bss_55C8, 16, lbl_2_bss_55C6, count - 1);
        if (value < 0) {
            StrInsert16(lbl_2_bss_55C8, 16, lbl_2_bss_55C4, count - 3);
        }
    }
    if (text != NULL) {
        TextStrCopy16(text, lbl_2_bss_55C8);
    }
    return lbl_2_bss_55C8;
}

// .text:0x0004906C size:0x110
void MenuSceneCopyTextWords(void) {
    s32 i;

    for (i = 0; i < 15; i++) {
        const u8* entries = (const u8*)gText.fonts[gMenuScene->_1972B8]->strings;
        gMenuScene->_19542C[i] = *(const s32*)(entries + i * (s32)sizeof(s32));
    }
}

// .text:0x00048DB4 size:0x2B8
void MenuLightsInit(void) {
    GXColor color0 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor color1 = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor color2 = { 0xFF, 0xFF, 0xFF, 0xFF };
    // The fourth light has a matching white initializer but never reads it.
    GXColor color3 = { 0xFF, 0xFF, 0xFF, 0xFF };
    (void)color3;

    LITAlloc(&gModelSystem.lights[0]);
    LITAlloc(&gModelSystem.lights[1]);
    LITAlloc(&gModelSystem.lights[2]);
    LITAlloc(&gModelSystem.lights[3]);
    LITInitAttn(gModelSystem.lights[0], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(gModelSystem.lights[0], 5.0f, -40.0f, -35.0f);
    LITInitDir(gModelSystem.lights[0], 0.0f, 0.0f, 0.0f);
    LITInitColor(gModelSystem.lights[0], color2);
    LITInitDir(gModelSystem.lights[0], -5.0f, -40.0f, -35.0f);
    LITInitAttn(gModelSystem.lights[1], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(gModelSystem.lights[1], -5.0f, -45.0f, -30.0f);
    LITInitDir(gModelSystem.lights[1], 0.0f, 0.0f, 0.0f);
    LITInitColor(gModelSystem.lights[1], color1);
    LITInitAttn(gModelSystem.lights[2], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(gModelSystem.lights[2], 0.0f, -40.0f, -35.0f);
    LITInitDir(gModelSystem.lights[2], 0.0f, 0.0f, 0.0f);
    LITInitColor(gModelSystem.lights[2], color0);
    LITInitAttn(gModelSystem.lights[3], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(gModelSystem.lights[3], 0.0f, -40.0f, -35.0f);
    LITInitDir(gModelSystem.lights[3], 0.0f, 0.0f, 0.0f);
    LITInitColor(gModelSystem.lights[3], color0);
}

// .text:0x00048D54 size:0x60
void MenuLightsTransform(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        LITXForm(gModelSystem.lights[i], GetCamera(0)->view);
    }
}

// .text:0x00048D08 size:0x4C
void MenuModelClearTransform(void) {
    ModelActor* player = &gModelSystem.actorData[gMenuScene->_19769C];

    player->pos.x = 0.0f;
    player->pos.y = 0.0f;
    player->pos.z = 0.0f;
    player->_40.x = 0.0f;
    player->_40.y = 0.0f;
    player->_40.z = 0.0f;
}

// .text:0x00048BE0 size:0x128
void MenuModelUpdateFacing(void) {
    Vec pos;
    Vec delta;
    ModelActor* player = &gModelSystem.actorData[gMenuScene->_19769C];

    memcpy(&pos, &player->pos, sizeof(Vec));
    PSVECSubtract(&pos, (Vec*)lbl_2_data_132F8, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    if (0.0f != delta.x || 0.0f != delta.z) {
        lbl_2_bss_55B8 = MenuAtan2Safe(delta.z, delta.x);
    }
    memcpy(lbl_2_data_132F8, &player->pos, sizeof(Vec));
    player->pos.x = pos.x;
    player->pos.y = pos.y;
    player->pos.z = pos.z;
    player->_40.x = lbl_2_data_132EC.x;
    player->_40.y = lbl_2_bss_55B8;
    player->_40.z = lbl_2_data_132EC.z;
}

// .text:0x00048A1C size:0x1C4
void MenuModelUpdateFacingPadMove(void) {
    Vec pos;
    Vec delta;
    ModelActor* player = &gModelSystem.actorData[gMenuScene->_19769C];

    memcpy(&pos, &player->pos, sizeof(Vec));
    PSVECSubtract(&pos, &lbl_2_data_13310, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    pos.x += gPadStates[gMenuScene->_197863].sticks.stickX / 768.0f;
    pos.z += gPadStates[gMenuScene->_197863].sticks.stickY / 768.0f;
    if (0.0f != delta.x || 0.0f != delta.z) {
        lbl_2_bss_55BC = MenuAtan2Safe(delta.z, delta.x);
    }
    memcpy(&lbl_2_data_13310, &player->pos, sizeof(Vec));
    player->pos.x = pos.x;
    player->pos.y = pos.y;
    player->pos.z = pos.z;
    player->_40.x = lbl_2_data_13304.x;
    player->_40.y = lbl_2_bss_55BC;
    player->_40.z = lbl_2_data_13304.z;
}

// .text:0x000489DC size:0x40
void MenuDebugGridQueueDraw(void) {
    GraphicAddToDrawList(0xC, &lbl_2_data_13228[gFrameBufferIndex]);
}

// .text:0x000487A0 size:0x23C
void MenuDebugGridDraw(void) {
    s32 i;
    f32 f;

    GXLoadPosMtxImm(GetCamera(0)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetColorUpdate(GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    for (i = -24; i < 25; i++) {
        f = i;
        GXBegin(GX_LINES, GX_VTXFMT0, 4);
        GXPosition3f32(-24.0f, 0.0f, f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXPosition3f32(24.0f, 0.0f, f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXPosition3f32(f, 0.0f, -24.0f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXPosition3f32(f, 0.0f, 24.0f);
        GXColor4u8(0, 0xFF, 0, 0xC8);
        GXEnd();
    }
}

// .text:0x000481F4 size:0x5AC
void MenuPickedCharModelLoadTask(void) {
    MenuTask08E8* task = gCurrentTask;
    u8 team = gMissionTracker->_441D;

    switch (lbl_2_bss_55C0) {
    case 0:
        MenuSaveHeapBounds();
        MenuLightsInit();
        MenuCamUpdate();
        MenuModelSystemInit();
        gModelSystem._2D77 = 0;
        lbl_2_bss_55C0 = 1;
        break;
    case 1:
        if (ModelLoadPickedCharStep(team, task->_16) != 0) {
            gMenuScene->_19769C = task->_16;
            MenuModelClearTransform();
            lbl_2_bss_55C0 = 0;
            gModelSystem._2D77 = 0;
            ((MenuTask08E8*)gCurrentTask)->_0C->_10 = 1;
            RemoveQueue();
        }
        break;
    }
}

// .text:0x000481B8 size:0x3C
void MenuDrawActors(void) {
    CameraView* camera = GetCamera(0);
    ActorObjectDrawAll(gModelSystem._0060, camera->view);
}

// .text:0x00047FF8 size:0x1C0
void MenuApplyCamera(void) {
    Mtx44 proj;

    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    MenuLightsTransform();
    if (gMenuScene->_19784A != 0) {
        if (gMenuScene->_197846 == 1) {
            if (gMenuScene->_197847 == 0) {
                MapPlayerFreeMoveUpdate();
            } else {
                MapPlayerFreeMoveUpdate();
                MenuPadCamUpdate(&lbl_2_bss_1A81D4.withZoom);
            }
        } else if (gMenuScene->_197846 == 2) {
            MapPropDebugPadMove();
        } else {
            MenuPadCamUpdate(&lbl_2_bss_1A81D4.withZoom);
        }
    } else {
        MenuPadCamUpdate(&lbl_2_bss_1A81D4.withZoom);
    }
    memcpy(&GetCamera(0)->eye, &lbl_2_bss_1A81D4.withZoom.pos, sizeof(Vec));
    memcpy(&GetCamera(0)->target, &lbl_2_bss_1A81D4.withZoom.target, sizeof(Vec));
    GetCamera(0)->zoom = lbl_2_bss_1A81D4.withZoom.zoom;
    PSMTXCopy(lbl_2_bss_1A81D4.withZoom.mtx, GetCamera(0)->view);
    SetupCameras();
}

static inline void MenuUpdateModels_startAnim(AnimSub* anim, f32 speed) {
    if (anim != NULL) {
        anim->speed = speed;
    }
    if (anim != NULL) {
        anim->active = 1;
    }
    AnimCursor_Advance(anim);
}

static inline void MenuUpdateModels_startPose(AnimState* block, ModelSlot* model) {
    AnimSub* anim = &block->sub;

    if (anim != NULL) {
        anim->speed = 0.5f;
    }
    if (anim != NULL) {
        anim->active = 1;
    }
    AnimCursor_Advance(anim);
    AnimApplyKeys((struct Model*)model, block->file, &block->sub, -1);
}

// .text:0x00047CFC size:0x2FC
void MenuUpdateModels(void) {
    Mtx44 proj;
    Vec scale;
    ModelSlot* ref;
    ModelActor* player;
    ModelPose* pose;
    AnimState* block;
    s32 i;

    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    MenuModelsUpdateMotions();
    for (i = 0; i < gMenuScene->_197746; i++) {
        player = &gModelSystem.actorData[i];
        ref = &gModelSystem._0060->slots[i];
        ref->_6C = player->_25D & 1;
        CTRLSetTranslation(&ref->ctrl, gModelSystem.actorData[i].pos.x, gModelSystem.actorData[i].pos.y,
                           gModelSystem.actorData[i].pos.z);
        CTRLSetRotation(&ref->ctrl, 57.295776f * player->_40.x, 57.295776f * player->_40.y,
                        57.295776f * player->_40.z);
        if (gMenuScene->_197848[0] == 0) {
            memcpy(&scale, &lbl_2_data_12EA8, sizeof(Vec));
            if (gMissionTracker->_441C == 5 && i == 0) {
                PSVECScale(&scale, 0.8f, &scale);
                CTRLSetScale(&ref->ctrl, scale.x, scale.y, scale.z);
            } else {
                CTRLSetScale(&ref->ctrl, scale.x, scale.y, scale.z);
            }
        } else {
            memcpy(&scale, &lbl_2_data_12EB4, sizeof(Vec));
            CTRLSetScale(&ref->ctrl, scale.x, scale.y, scale.z);
        }
        ref->speed = 0.5f;
        ref->_5A = 1;
        pose = player->_30;
        if (pose != NULL) {
            block = &pose->parts[0].state;
            if (block->hdr != NULL && pose->parts[1].state.hdr != NULL && pose->_CC != 0) {
                MenuUpdateModels_startPose(block, &gModelSystem._013C->slots[pose->parts[0].modelSlot]);
                MenuUpdateModels_startPose(&player->_30->parts[1].state,
                                     &gModelSystem._013C->slots[player->_30->parts[1].modelSlot]);
            }
        }
    }
    MenuModelsAnimate(gModelSystem._0060);
}

// .text:0x00047B24 size:0x1D8
void MenuModelsAnimate(ModelTable* list) {
    Mtx m;
    MtxPtr view;
    ModelNode* actor;
    u16 i;
    u16 j;
    ModelSlot* ref;
    ModelActor* fielder;

    if (lbl_2_bss_340140->_307A == 3) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        fielder = gModelSystem.actors[i];
        if (fielder == NULL || fielder->_25D == 0) {
            continue;
        }
        ref = ModelGetActorRef(fielder);
        if (ref->node == NULL) {
            continue;
        }
        if (ref->_58 != 0) {
            ACTSetAnimation((Actor*)ref->node, ref->anim, NULL, ref->seqNum, 0.0f, ref->_60);
        }
        if (ref->_59 != 0) {
            ACTSetAnimTime(ref->node, ref->time);
        }
        if (ref->_5A != 0) {
            ACTSetAnimSpeed(ref->node, ref->speed);
        }
        if (ref->_5B & 2) {
            ACTSetAnimFlag(ref->node, ref->_5B & 1);
        }
        ACTSetBoneMirrorTable(ref->node, ref->_68);
        if (ref->_6C != 0) {
            ActorObjectUpdateBones(ref);
        }
        for (j = 0; j < GetNumScreenViews(); j++) {
            view = GetCameraSnapshot(j)->view;
            PSMTXTrans(m, fielder->pos.x, fielder->pos.y, fielder->pos.z);
            PSMTXConcat(view, m, m);
            actor = ref->node;
            actor->flags = (actor->flags & (u8)~(3 << (j * 3))) | (ACTCullTest(j, actor, m) << (j * 3));
        }
        ref->_58 = 0;
        ref->_59 = 0;
        ref->_5A = 0;
        ref->_5B &= 1;
    }
}

// .text:0x00047AFC size:0x28
void fn_2_47AFC(void) {
    s32 i;
    for (i = 0; i < 13; i++) {
    }
}

// .text:0x000478F4 size:0x208
void MenuModelSystemInit(void) {
    s32 i;

    MenuModelSystemAllocSlotBuffers();
    MenuModelSystemAllocPartBuffers();
    AllocActorBuffers(0xD);
    ModelAllocPlayerBuffers(4);
    gModelSystem._013C = AllocSmallActorBuffers();
    for (i = 0; i < 4; i++) {
        gModelSystem.actorData[i]._255 = i;
        gModelSystem.actors[i] = NULL;
        gModelSystem._2D6A[i] = -1;
        gModelSystem.actorData[i]._257 = -1;
    }
    for (i = 0; i < 9; i++) {
        gModelSystem._2D7F[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        gModelSystem._2D89[i] = -1;
    }
    gModelSystem._2D77 = 0;
    gModelSystem._2D7B = 0;
    gModelSystem._2D7C = 0;
}

// .text:0x000477C0 size:0x134
void MenuModelSystemAllocSlotBuffers(void) {
    u32 max = 0;
    u32 size;
    s32 idx;
    s32 i;
    u8* buf;
    u8* ptr;

    for (i = 0; i < 54; i++) {
        idx = i * 19;
        size = lbl_2_data_12EC0[idx]._0[1] & 0x0FFFFFFF;
        if (max < size) {
            max = size;
        }
    }
    max = (max + 0x1F) & ~0x1F;
    buf = _OSAllocFromHeap(0x20, max * 4);
    gModelSystem._2C8C = buf;
    ptr = buf;
    for (i = 0; i < 4; i++) {
        gModelSystem.actorData[i]._08 = ptr;
        ptr += max;
    }
}

// .text:0x0004777C size:0x44
void MenuModelFreeBuf0Pool(void) {
    if (gModelSystem._2C8C != NULL) {
        HeapFreeLow(gModelSystem._2C8C);
        gModelSystem._2C8C = NULL;
    }
}

// .text:0x00047540 size:0x23C
void MenuModelSystemAllocPartBuffers(void) {
    u32 max1;
    u32 max2;
    u32 max3;
    u32 max0;
    s32 i;
    u32 size;
    u8* buf;

    max1 = 0;
    max0 = 0;
    max3 = 0;
    max2 = 0;
    for (i = 0; i < 4; i++) {
        size = lbl_2_data_12EC0[i * 19 + 4]._0[1] & 0x0FFFFFFF;
        if (max2 < size) {
            max2 = size;
        }
        size = lbl_2_data_12EC0[i * 19 + 3]._0[1] & 0x0FFFFFFF;
        if (max1 < size) {
            max1 = size;
        }
        size = lbl_2_data_12EC0[i * 19 + 5]._0[1] & 0x0FFFFFFF;
        if (max3 < size) {
            max3 = size;
        }
        size = lbl_2_data_12EC0[i * 19 + 2]._0[1] & 0x0FFFFFFF;
        if (max0 < size) {
            max0 = size;
        }
    }
    max2 = (max2 + 0x1F) & ~0x1F;
    gModelSystem._2C98 = max2;
    max1 = (max1 + 0x1F) & ~0x1F;
    max3 = (max3 + 0x1F) & ~0x1F;
    max0 = (max0 + 0x1F) & ~0x1F;
    gModelSystem._2C94 = max1;
    gModelSystem._2C9C = max3;
    gModelSystem._2C90 = max0;
    buf = _OSAllocFromHeap(0x20, (max0 + (max2 + max1 + max3)) * 4);
    gModelSystem._2C88 = buf;
    for (i = 0; i < 4; i++) {
        gModelSystem.rows[i]._00 = buf;
        buf += max2;
        gModelSystem.rows[i]._04 = buf;
        buf += max1;
        gModelSystem.rows[i]._08 = buf;
        buf += max3;
        gModelSystem.rows[i]._0C = buf;
        buf += max0;
        gModelSystem.actorData[i].anims[0] = NULL;
        gModelSystem.actorData[i].anims[3] = NULL;
        gModelSystem.actorData[i].anims[4] = NULL;
        gModelSystem.actorData[i].anims[1] = NULL;
        gModelSystem.actorData[i].anims[2] = NULL;
    }
}

// .text:0x000474FC size:0x44
void MenuModelFreeBuf8Pool(void) {
    if (gModelSystem._2C88 != NULL) {
        HeapFreeLow(gModelSystem._2C88);
        gModelSystem._2C88 = NULL;
    }
}

// .text:0x000474F8 size:0x4
void fn_2_474F8(void) {
}

// .text:0x000472C4 size:0x234
void MenuListPageInput(s16* cursor, s16* page, s16 count, s16 cols, s16 flags) {
    s16 last;
    s16 rem;
    s16 step;
    s16 pos;

    if (count == 0) {
        return;
    }
    if ((cols == 0) | (count < cols)) {
        cols = count;
    }
    if (count % cols != 0) {
        rem = count % cols;
    } else {
        rem = cols;
    }
    if (flags & 4) {
        last = count - rem;
    } else {
        last = count - cols;
    }
    switch (gPadStates[gMenuScene->_197863].repeat) {
    case 0x20:
    case 0x4:
        if (!(flags & 8) && page != NULL && count > cols) {
            pos = *page;
            step = cols - pos % cols;
            if (pos == last) {
                if (flags & 2) {
                    *page = 0;
                } else {
                    *page = last;
                    return;
                }
            } else {
                pos = *page = pos + step;
                if (pos > last) {
                    *page = last;
                }
            }
            *cursor = 0;
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        }
        break;
    case 0x40:
    case 0x8:
        if (!(flags & 8) && page != NULL && count > cols) {
            step = *page % cols;
            if (step == 0) {
                step = cols;
            }
            if (*page <= 0) {
                if (flags & 2) {
                    *page = last;
                    *cursor = 0;
                    sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
                }
            } else {
                *page -= step;
                *cursor = 0;
                sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
            }
        }
        break;
    }
}

// .text:0x00046D94 size:0x530
void MenuListCursorInput(s16* cursor, s16* page, s16 count, s16 cols, u32 flags) {
    s16 last;
    s16 rem;
    s16 step;
    s16 pos;

    if (count == 0) {
        return;
    }
    if ((cols == 0) | (count < cols)) {
        cols = count;
    }
    if (count % cols != 0) {
        rem = count % cols;
    } else {
        rem = cols;
    }
    if (flags & 4) {
        last = count - rem;
    } else {
        last = count - cols;
    }
    switch (gPadStates[gMenuScene->_197863].repeat) {
    case 0x8:
        if (page != NULL) {
            if (--*cursor < 0) {
                if (*page != 0) {
                    (*page)--;
                    if (!(flags & 0x10)) {
                        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                    }
                } else if (flags & 1) {
                    if (flags & 4) {
                        *cursor = rem - 1;
                    } else {
                        *cursor = cols - 1;
                    }
                    *page = last;
                    if (!(flags & 0x10)) {
                        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                    }
                    break;
                }
                (*cursor)++;
            } else if (!(flags & 0x10)) {
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        } else {
            if (--*cursor < 0) {
                if (flags & 1) {
                    *cursor = count - 1;
                    if (!(flags & 0x10)) {
                        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                    }
                } else {
                    (*cursor)++;
                }
            } else if (!(flags & 0x10)) {
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
        break;
    case 0x4:
        if (page != NULL) {
            if (*cursor + *page >= count - 1) {
                if (*page < last) {
                    (*page)++;
                    (*cursor)--;
                } else if (flags & 1) {
                    *cursor = 0;
                    *page = 0;
                } else {
                    break;
                }
                if (!(flags & 0x10)) {
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
            } else if (*cursor >= cols - 1) {
                if (*page < last) {
                    (*page)++;
                } else if (flags & 1) {
                    *cursor = 0;
                    *page = 0;
                } else {
                    break;
                }
                if (!(flags & 0x10)) {
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
            } else {
                (*cursor)++;
                if (!(flags & 0x10)) {
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
            }
        } else {
            if (++*cursor >= count) {
                if (flags & 1) {
                    *cursor = 0;
                } else {
                    (*cursor)--;
                    break;
                }
            }
            if (!(flags & 0x10)) {
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
        break;
    case 0x20:
        if (!(flags & 8) && page != NULL && count > cols) {
            pos = *page;
            step = cols - pos % cols;
            if (pos == last) {
                if (flags & 2) {
                    *page = 0;
                } else {
                    *page = last;
                    return;
                }
            } else {
                pos = *page = pos + step;
                if (pos > last) {
                    *page = last;
                }
            }
            *cursor = 0;
            if (!(flags & 0x10)) {
                sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
            }
        }
        break;
    case 0x40:
        if (!(flags & 8) && page != NULL && count > cols) {
            step = *page % cols;
            if (step == 0) {
                step = cols;
            }
            if (*page <= 0) {
                if (flags & 2) {
                    *page = last;
                    *cursor = 0;
                    if (!(flags & 0x10)) {
                        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
                    }
                }
            } else {
                *page -= step;
                *cursor = 0;
                if (!(flags & 0x10)) {
                    sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
                }
            }
        }
        break;
    }
}

// .text:0x00046D34 size:0x60
void ChallengeAddCoins(s32 delta) {
    gMissionTracker->_43BE = gMissionTracker->_43BC;
    gMissionTracker->_43BC += delta;
    if (gMissionTracker->_43BC > 999) {
        gMissionTracker->_43BC = 999;
    }
    if (gMissionTracker->_43BC < 0) {
        gMissionTracker->_43BC = 0;
    }
}

// .text:0x00046D00 size:0x34
s32 ChallengeIsWorld5FinalStepReached(void) {
    if (gMissionTracker->_441C == 5 && gMissionTracker->_4422 >= 6) {
        return 1;
    }
    return 0;
}

// .text:0x00046C88 size:0x78
void MapWalkerSpawnParticle(s32 id, s32 unused) {
    Vec pos;

    MapWalkerGetHolder(0);
    MapWalkerGetPos(id, &pos);
    PSVECScale(&pos, 2.0f, &pos);
    *lbl_2_data_13374 = lbl_803CBD0C;
    ParticleSpawnKind5(&pos, (struct EffectParams*)lbl_2_data_13374);
}

// .text:0x00046C2C size:0x5C
void MapSpawnParticleAt(s32 unused, Vec* src) {
    Vec pos;

    pos.x = src->x;
    pos.y = src->y;
    pos.z = src->z;
    *lbl_2_data_13374 = lbl_803CBD0C;
    ParticleSpawnKind5(&pos, (struct EffectParams*)lbl_2_data_13374);
}

// .text:0x00046C24 size:0x8
s32 fn_2_46C24(void) {
    return 0;
}

// .text:0x00046ADC size:0x148
void ChallengeInitCharRecords(void) {
    s32 i;
    s32 j;
    s32 team;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        c->_00 = &lbl_801094E4[i];
        c->_04 = c->_00->captain;
        c->_05 = c->_00->variant;
        c->_07 = 0;
        c->_06 = 0;
        c->_08 = 0;
        for (j = 0; j < 10; j++) {
            c->_09[j]._0 = c->_1D[j]._0 = 0;
            c->_09[j]._1 = c->_1D[j]._1 = 0;
        }
        team = c->_04;
        if (team == gMissionTracker->_441C && c->_05 <= 3) {
            c->_31 = 1;
        } else {
            c->_31 = 0;
        }
    }
}

// .text:0x000468DC size:0x200
void ChallengeRefreshCharRecords(void) {
    s32 i;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        c->_00 = &lbl_801094E4[i];
        c->_04 = c->_00->captain;
        c->_05 = c->_00->variant;
    }
}

// .text:0x000467FC size:0xE0
void ChallengeUpdateTeamFlags(void) {
    s32 i;

    for (i = 0; i < 0x36; i++) {
        s32 team = ((MenuCharacter08E8*)gMissionTracker)[i]._04;
        if (team == gMissionTracker->_441C && ((MenuCharacter08E8*)gMissionTracker)[i]._05 <= 3) {
            ((MenuCharacter08E8*)gMissionTracker)[i]._31 = 1;
        } else {
            ((MenuCharacter08E8*)gMissionTracker)[i]._31 = 0;
        }
    }
}

// .text:0x000466AC size:0x150
void StarMissionRecheckGoals(void) {
    s32 i;
    s32 j;
    s32 goal;
    s32 kind;
    s32 need;
    s32 level;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        for (j = 0; j < 10; j++) {
            goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
            kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
            need = lbl_8010A768[gCharInfoTable[i].set][j].count;
            level = lbl_8010A768[gCharInfoTable[i].set][j].level;
            if (kind == 0) {
                c->_09[j]._1 = 1;
            }
            if (kind == 1) {
                if (StarMissionCountDone(i) >= need && gMissionTracker->_4415 >= level) {
                    c->_09[j]._1 = 1;
                } else {
                    c->_09[j]._1 = 0;
                }
            }
            if (kind == 19 && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                c->_09[j]._1 = 1;
            }
            if (goal != -1 && c->_09[j]._0 < 0) {
                c->_09[j]._1 = 1;
            }
        }
    }
}

// .text:0x0004668C size:0x20
void ChallengeMarkCharOnTeam(s32 id) {
    ((MenuCharacter08E8*)gMissionTracker)[id]._31 = 1;
}

// .text:0x00046418 size:0x274
void ChallengeRestoreCharRecords(void) {
    s32 i;

    memcpy(gMissionTracker, gMissionTracker->_0AF8, sizeof(gMissionTracker->_0AF8));
    for (i = 0; i < 0x36; i++) {
        ((MenuCharacter08E8*)gMissionTracker)[i]._07 = 0;
        ((MenuCharacter08E8*)gMissionTracker)[i]._06 = 0;
        ((MenuCharacter08E8*)gMissionTracker)[i]._08 = 0;
        ((MenuCharacter08E8*)gMissionTracker)[i]._31 = 0;
    }
    gMissionTracker->_442A = gMissionTracker->_15F0;
}

// .text:0x000460F8 size:0x320
void ChallengeSnapshotCharRecords(void) {
    s32 i;

    for (i = 0; i < 0x36; i++) {
        ((MenuCharacter08E8*)gMissionTracker)[i]._07 = 0;
        ((MenuCharacter08E8*)gMissionTracker)[i]._06 = 0;
        ((MenuCharacter08E8*)gMissionTracker)[i]._08 = 0;
        ((MenuCharacter08E8*)gMissionTracker)[i]._31 = 0;
    }
    memcpy(gMissionTracker->_0AF8, gMissionTracker, sizeof(gMissionTracker->_0AF8));
    gMissionTracker->_15F0 = gMissionTracker->_442A;
    for (i = 0; i < 20; i++) {
        if (gMissionTracker->_15F1[i] == 0) {
            gMissionTracker->_15F1[i] = gMissionTracker->_43C2[i];
        }
    }
}

// .text:0x000460F4 size:0x4
void fn_2_460F4(void) {
}

// .text:0x000460F0 size:0x4
void fn_2_460F0(void) {
}

// .text:0x000460EC size:0x4
void fn_2_460EC(s32 arg0) {
}

// .text:0x00045FDC size:0x110
void ChallengeSaveScoutCounts(void) {
    MenuCharacter08E8* c;
    s32 i;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        c->_07 = c->_06;
    }
}

// .text:0x00045E48 size:0x194
void StarMissionSaveGoalStates(void) {
    s32 j;
    s32 i;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        for (j = 0; j < 10; j++) {
            c->_1D[j]._0 = c->_09[j]._0;
            c->_1D[j]._1 = c->_09[j]._1;
        }
    }
}

// .text:0x00045D38 size:0x110
void ChallengeRestoreScoutCounts(void) {
    s32 i;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        c->_06 = c->_07;
    }
}

// .text:0x00045BA4 size:0x194
void StarMissionRestoreGoalStates(void) {
    s32 j;
    s32 i;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        for (j = 0; j < 10; j++) {
            c->_09[j]._0 = c->_1D[j]._0;
            c->_09[j]._1 = c->_1D[j]._1;
        }
    }
}

// .text:0x00045A84 size:0x120
s32 StarMissionFindNewCompletions(void) {
    s32 i;
    s32 j;
    s32 found = 0;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        for (j = 0; j < 10; j++) {
            if (c->_1D[j]._0 >= 0 && c->_09[j]._0 < 0) {
                found = 1;
                gMissionTracker->_44B9[i] = 1;
            }
        }
    }
    return found == 1;
}

// .text:0x00045978 size:0x10C
void StarMissionSnapshotProgress(void) {
    s32 i;
    s32 j;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        c = &((MenuCharacter08E8*)gMissionTracker)[i];
        c->_07 = c->_06;
        for (j = 0; j < 10; j++) {
            c->_1D[j]._0 = c->_09[j]._0;
            c->_1D[j]._1 = c->_09[j]._1;
        }
        gMissionTracker->_444D[i] = 0;
        gMissionTracker->_4483[i] = 0;
        gMissionTracker->_44B9[i] = 0;
    }
}

// .text:0x00045938 size:0x40
s32 MapNodeCharNotOnTeam(s32 slot) {
    return ((MenuCharacter08E8*)gMissionTracker)[lbl_803CB8F0[gMissionTracker->_40EE[slot]._5]]._31 == 0;
}

// .text:0x00045810 size:0x128
void ChallengeClearCharFlags(void) {
    s32 i;

    for (i = 0; i < 0x36; i++) {
        gMissionTracker->_43D6[i] = 0;
    }
}

// .text:0x000454E8 size:0x328
void ChallengeMarkCompletedChars(void) {
    s32 i;
    s32 j;
    s32 done;
    s32 total;
    u8 mission;
    CharacterEntry* entry;

    ChallengeClearCharFlags();
    for (i = 0; i < 0x36; i++) {
        done = StarMissionCountDone(i);
        if (gCharInfoTable[i].isBase == 1) {
            mission = gCharInfoTable[i].set;
            total = 0;
            for (j = 0; j < 10; j++) {
                if (gStarMissionDefs[mission][j].type != -1) {
                    total++;
                }
            }
            gCharInfoTable[i].set = mission;
        } else {
            total = 0;
        }
        if (done == total && total != 0) {
            gMissionTracker->_43D6[i] = 1;
            for (j = 0; j < 0x36; j++) {
                entry = &gCharInfoTable[j];
                if (entry->baseId == i) {
                    gMissionTracker->_43D6[j] = 1;
                }
            }
        }
    }
}

// .text:0x00045354 size:0x194
void ChallengeBuildFlaggedCharList(void) {
    s32 i;

    gMenuScene->_197866 = 0;
    for (i = 0; i < 0x36; i++) {
        gMenuScene->_197868[i] = -1;
    }
    for (i = 0; i < 0x36; i++) {
        if (gMissionTracker->_4483[i] == 1) {
            gMenuScene->_197868[gMenuScene->_197866] = i;
            gMenuScene->_197866++;
        }
    }
}

// .text:0x00045204 size:0x150
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void StarMissionFlagFullyCompletedChars(void) {
    BOOL more;
    s32 i;
    s32 j;
    s32 done;
    s32 total;
    u8 mission;

    i = 0;
    do {
        done = StarMissionCountDone(i);
        if (gCharInfoTable[i].isBase == 1) {
            mission = gCharInfoTable[i].set;
            total = 0;
            for (j = 0; j < 10; j++) {
                if (gStarMissionDefs[mission][j].type != -1) {
                    total++;
                }
            }
            gCharInfoTable[i].set = mission;
        } else {
            total = 0;
        }
        if (done == total && total != 0 && gMissionTracker->_43D6[i] == 0) {
            gMissionTracker->_4483[i] = 1;
        }
        i++;
        more = i < (s32)ARRAY_SIZE(gCharInfoTable);
    } while (more);
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x000450E4 size:0x120
void ChallengeMarkListedChars(void) {
    s32 id;
    s32 i;
    s32 j;
    CharacterEntry* entry;

    for (i = 0; i < gMenuScene->_197866; i++) {
        id = gMenuScene->_197868[i];
        gMissionTracker->_43D6[id] = 1;
        for (j = 0; j < 0x36; j++) {
            entry = &gCharInfoTable[j];
            if (entry->baseId == id) {
                gMissionTracker->_43D6[j] = 1;
            }
        }
    }
}

// .text:0x00044F64 size:0x180
void ChallengeMergeCharFlags(void) {
    s32 i;

    for (i = 0; i < 0x36; i++) {
        lbl_2_bss_1A8244->_00[i] |= gMissionTracker->_43D6[i];
    }
}

// .text:0x00044F34 size:0x30
s32 StarMissionCharGoalCountAtMost3(s32 id) {
    return ((MenuCharacter08E8*)gMissionTracker)[id]._05 <= 3;
}

// .text:0x00044F14 size:0x20
s32 StarMissionCharGoalCount(s32 id) {
    return ((MenuCharacter08E8*)gMissionTracker)[id]._05;
}

// .text:0x00044E2C size:0xE8
s32 StarMissionGoalCount(s32 id) {
    s32 i;
    s32 count;
    CharacterEntry* entry = &gCharInfoTable[id];
    u8 mission;
    u8* p;

    if (entry->isBase == 1) {
        p = &entry->set;
        mission = *p;
        count = 0;
        for (i = 0; i < 10; i++) {
            if (gStarMissionDefs[mission][i].type != -1) {
                count++;
            }
        }
        *p = mission;
        return count;
    }
    return 0;
}

// .text:0x00044504 size:0x928
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void ChallengeCreditsBuildList(void) {
    s32 i;
    s32 n;
    s32 stars;
    s16 id;
    s32 k;
    s16 tmp;

    for (i = 0; i < 0x36; i++) {
        gMenuScene->_1977A2[i] = 10000;
    }
    for (i = 0; i < 5; i++) {
        gMenuScene->_19780E[i] = -1;
        gMenuScene->_197818[i] = -1;
    }
    stars = ChallengeCountOwned();
    n = 0;
    for (i = 0; i < 0x36; i++) {
        const MenuCharacter08E8* roster = gMissionTracker->_0000;
        const MenuCharacter08E8* player = roster + i;
        if (player->_31 == 1 && i != lbl_803CB8F0[gMissionTracker->_441C]) {
            gMenuScene->_1977A2[n] = i;
            n++;
        }
    }
    for (i = 0, k = 0; i < 9; i++) {
        if (stars + k < 0x20) {
            id = gMissionTracker->_40B8[i]._0;
            if (gMissionTracker->_0000[id]._05 == 4) {
                gMenuScene->_1977A2[n] = id;
                n++;
                k++;
            }
        }
    }
    for (i = 0, k = 0; i < n; i++) {
        const s16* item = &gMenuScene->_1977A2[i];
        if (*item != 10000 && gMissionTracker->_0000[*item]._00->_02 == 4) {
            gMenuScene->_197818[k] = *item;
            k++;
            gMenuScene->_1977A2[i] = 10000;
        }
    }
    if (stars >= 10) {
        for (i = 0, k = 0; i < n; i++) {
            const s16* item = &gMenuScene->_1977A2[i];
            if (*item != 10000 && gMissionTracker->_0000[*item]._00->_03 == 1) {
                gMenuScene->_19780E[k] = *item;
                k++;
                gMenuScene->_1977A2[i] = 10000;
            }
        }
    }
    for (i = 0; i < 55; i++) {
        gMenuScene->_197450[i].key = 10000;
        gMenuScene->_197450[i].value = 10000;
    }
    for (i = 0; i < n + 1; i++) {
        id = gMenuScene->_1977A2[i];
        if (id != 10000) {
            gMenuScene->_197450[i + 1].key = gMissionTracker->_0000[id]._00->_02;
            gMenuScene->_197450[i + 1].value = gMenuScene->_1977A2[i];
        } else {
            gMenuScene->_197450[i + 1].key = 10000;
            gMenuScene->_197450[i + 1].value = 10000;
        }
    }
    InsertionSortEntries(gMenuScene->_197450);
    for (i = 0; i < 0x36; i++) {
        gMenuScene->_1977A2[i] = -1;
    }
    for (k = 0, i = 0; i < 0x36; i++) {
        if (gMenuScene->_197450[i + 1].value != 10000) {
            gMenuScene->_1977A2[k] = gMenuScene->_197450[i + 1].value;
            k++;
        }
    }
    for (i = 0; i < 5; i++) {
        if (gMenuScene->_197818[i] == 38) {
            tmp = gMenuScene->_197818[2];
            gMenuScene->_197818[2] = gMenuScene->_197818[i];
            gMenuScene->_197818[i] = tmp;
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x00044414 size:0xF0
void InsertionSortEntries(SortEntry08E8* entries) {
    s32 i;
    s32 j;
    SortEntry08E8 tmp;

    for (i = 1; i < 55; i++) {
        tmp = entries[i];
        entries[0] = tmp;
        j = i - 1;
        while (tmp.key < entries[j].key) {
            entries[j + 1] = entries[j];
            j--;
        }
        entries[j + 1] = tmp;
    }
}

// .text:0x00044368 size:0xAC
s32 ChallengeRosterHasFiveToads(void) {
    s32 i;
    s32 count = 0;
    s32 id;

    for (i = 0; i < 9; i++) {
        id = gMissionTracker->_40B8[i]._0;
        if (id == 13 || id == 29 || id == 30 || id == 31 || id == 32) {
            count++;
        }
    }
    return count >= 5;
}

// .text:0x000442E8 size:0x80
s32 ChallengeRosterHasMarioAndLuigi(void) {
    s32 i;
    s32 count = 0;
    s32 id;

    for (i = 0; i < 9; i++) {
        id = gMissionTracker->_40B8[i]._0;
        if (id == 0 || id == 1) {
            count++;
        }
    }
    return count == 2;
}

// .text:0x00044238 size:0xB0
s32 ChallengeRosterCountChar(s32 id) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < 9; i++) {
        if (gMissionTracker->_40B8[i]._0 == id) {
            count++;
        }
    }
    return count != 0;
}

// .text:0x00044184 size:0xB4
void ChallengeFlagRosterLackingGreenKoopa(void) {
    s32 i;
    s32 count = 0;

    for (i = 0; i < 9; i++) {
        if (gMissionTracker->_40B8[i]._0 == 12) {
            count++;
        }
    }
    if (count == 0) {
        gMissionTracker->_44F7 = 1;
    }
}

// .text:0x00044014 size:0x170
void StarMissionEvalShopItemGoals(void) {
    s32 i;
    s32 j;
    s16 goal;
    s16 kind;
    s16 level;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    kind = gStarMissionDefs[gCharInfoTable[i].set][j].target;
                    level = gStarMissionDefs[gCharInfoTable[i].set][j].level;
                    if (goal != -1 && c->_09[j]._0 == 0 && goal == 58 && gMissionTracker->_43C2[kind] == 1 &&
                        gMissionTracker->_4415 >= level) {
                        c->_09[j]._0 = -2;
                    }
                }
            }
        }
    }
}

// .text:0x00043E8C size:0x188
void StarMissionEvalShopBuyGoals(void) {
    s32 i;
    s32 j;
    s16 goal;
    s16 level;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    level = gStarMissionDefs[gCharInfoTable[i].set][j].level;
                    if (goal != -1 && c->_09[j]._0 == 0 && goal == 59 && gMenuScene->_1978F4 == 1 &&
                        gMissionTracker->_4415 >= level) {
                        c->_09[j]._0 = -2;
                    }
                }
            }
        }
    }
    gMenuScene->_1978F4 = 0;
}

// .text:0x000439D0 size:0x4BC
void StarMissionEvalMatchGoals(void) {
    s32 i;
    s32 j;
    s32 goal;
    s32 team;
    s32 cup;
    s32 level;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    team = gStarMissionDefs[gCharInfoTable[i].set][j].target;
                    cup = gStarMissionDefs[gCharInfoTable[i].set][j].flags;
                    level = gStarMissionDefs[gCharInfoTable[i].set][j].level;
                    if (goal == -1 || c->_09[j]._0 != 0) {
                        continue;
                    }
                    switch (goal) {
                    case 61:
                        if (gMissionTracker->_441C == cup && gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 60:
                        if (gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 69:
                        if (gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 66:
                        if (gMissionTracker->_44F7 == 0) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 62:
                        if (ChallengeRosterHasFiveToads() == 1 && gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 63:
                        if (gMissionTracker->_441C == team && gMissionTracker->_44F6 == 0 &&
                            gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 64:
                        if (ChallengeRosterHasMarioAndLuigi() == 1 && gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 67:
                        if (ChallengeRosterCountChar(i) == 1 && gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    case 68:
                        if (ChallengeRosterCountChar(i) == 1 && gMissionTracker->_4415 >= level) {
                            c->_09[j]._0 = -2;
                        }
                        break;
                    }
                }
            }
        }
    }
}

// .text:0x0004358C size:0x444
void StarMissionEvalRosterGoals(void) {
    GameInitVariables* settings = &g_d_GameSettings;
    MenuCharacter08E8* c;
    s32 i;
    s32 j;
    s32 goal;
    s32 k;
    s32 team;
    s32 count;
    s32 level;
    s32 player;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    team = gStarMissionDefs[gCharInfoTable[i].set][j].target;
                    level = gStarMissionDefs[gCharInfoTable[i].set][j].level;
                    if (goal == -1 || c->_09[j]._0 != 0) {
                        continue;
                    }
                    if (lbl_2_bss_1A823C->_30 == 3) {
                        switch (goal) {
                        case 73:
                            if (gMenuScene->_197843 == 0 && gMissionTracker->_441E == team &&
                                gMissionTracker->_4415 >= level) {
                                count = 0;
                                for (k = 0; k < 9; k++) {
                                    if (gMissionTracker->_40B8[k]._0 == i) {
                                        count++;
                                    }
                                }
                                if (count > 0) {
                                    c->_09[j]._0 = -2;
                                }
                            }
                            break;
                        case 66:
                            count = 0;
                            for (k = 0; k < 9; k++) {
                                if (gMissionTracker->_40B8[k]._0 == 12 && gMissionTracker->_4415 >= level) {
                                    count++;
                                }
                            }
                            if (count == 0) {
                                gMissionTracker->_44F7 = 1;
                            }
                            break;
                        }
                    } else if (lbl_2_bss_1A823C->_30 == 5) {
                        player = settings->_36;
                        if (goal == 65 && gMenuScene->_197843 == 0 && player == i &&
                            gMissionTracker->_4415 >= level) {
                            if (!(c->_08 & (1 << gMissionTracker->_4420))) {
                                c->_08 |= 1 << gMissionTracker->_4420;
                            }
                            if (c->_08 == 31) {
                                c->_09[j]._0 = -2;
                            }
                        }
                    } else if (lbl_2_bss_1A823C->_30 == 4) {
                        if (goal == 72 && gMenuScene->_197843 == 0 && gMissionTracker->_4415 >= level &&
                            ChallengeCharOwned(19) == FALSE) {
                            count = 0;
                            for (k = 0; k < 9; k++) {
                                if (gMissionTracker->_40B8[k]._0 == i) {
                                    count++;
                                }
                            }
                            if (count > 0) {
                                c->_09[j]._0 = -2;
                            }
                        }
                    }
                    if (goal == 71 && ChallengeCountActive() == 1 && gMissionTracker->_4415 >= level &&
                        team == gMissionTracker->_441C) {
                        c->_09[j]._0 = -2;
                    }
                }
            }
        }
    }
}

// .text:0x00043404 size:0x188
void StarMissionEvalCoinGoals(void) {
    s32 i;
    s32 j;
    s32 goal;
    s32 team;
    s32 level;
    s32 coins;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    team = gStarMissionDefs[gCharInfoTable[i].set][j].target;
                    level = gStarMissionDefs[gCharInfoTable[i].set][j].level;
                    coins = gStarMissionDefs[gCharInfoTable[i].set][j]._8;
                    if (goal != -1 && c->_09[j]._0 == 0 && goal == 70 && gMissionTracker->_441C == team &&
                        gMissionTracker->_43BC >= coins * 100 && gMissionTracker->_4415 >= level) {
                        c->_09[j]._0 = -2;
                    }
                }
            }
        }
    }
}

// .text:0x000432EC size:0x118
void StarMissionUpdateUnlocks(void) {
    s32 i;
    s32 j;
    s32 goal;
    s32 kind;
    s32 need;
    s32 level;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
                    need = lbl_8010A768[gCharInfoTable[i].set][j].count;
                    level = lbl_8010A768[gCharInfoTable[i].set][j].level;
                    if (goal != -1 && c->_09[j]._0 < 0) {
                        c->_09[j]._1 = 1;
                    }
                    if (kind == 1 && StarMissionCountDone(i) >= need && gMissionTracker->_4415 >= level) {
                        c->_09[j]._1 = 1;
                    }
                }
            }
        }
    }
}

// .text:0x000430F4 size:0x1F8
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void StarMissionEvalLevelGoals(void) {
    struct {
        s16 goal;
        MenuCharacter08E8* character;
    } current;
    s32 i;
    s32 j;
    s16 kind;
    s16 need;
    s16 level;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            current.character = &gMissionTracker->_0000[i];
            if (current.character->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    current.goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    need = lbl_8010A768[gCharInfoTable[i].set][j].count;
                    level = lbl_8010A768[gCharInfoTable[i].set][j].level;
                    kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
                    if (kind != -1 && current.character->_09[j]._1 == 0) {
                        switch (kind) {
                        case 2:
                            if (gMissionTracker->_4415 >= need) {
                                current.character->_09[j]._1 = 1;
                            }
                            break;
                        case 21:
                            if (ChallengeRosterCountChar(need) == 1 && gMissionTracker->_4415 >= level) {
                                current.character->_09[j]._1 = 1;
                            }
                            break;
                        }
                    }
                    if (current.goal != -1 && current.character->_09[j]._0 < 0) {
                        current.character->_09[j]._1 = 1;
                    }
                }
            }
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x00042FC8 size:0x12C
void StarMissionEvalCountGoals(void) {
    s32 i;
    s32 j;
    s16 kind;
    s16 goal;
    s16 need;
    s16 level;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
                    need = lbl_8010A768[gCharInfoTable[i].set][j].count;
                    level = lbl_8010A768[gCharInfoTable[i].set][j].level;
                    if (kind != -1 && c->_09[j]._1 == 0 && kind == 1 && StarMissionCountDone(i) >= need && gMissionTracker->_4415 >= level) {
                        c->_09[j]._1 = 1;
                    }
                    if (goal != -1 && c->_09[j]._0 < 0) {
                        c->_09[j]._1 = 1;
                    }
                }
            }
        }
    }
}

// .text:0x00042EB0 size:0x118
void StarMissionEvalEventGoals(void) {
    s32 i;
    s32 j;
    s32 need;
    s32 goal;
    s32 kind;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
                    need = lbl_8010A768[gCharInfoTable[i].set][j].count;
                    if (kind != -1 && c->_09[j]._1 == 0 && kind == 18 && gMissionTracker->_4415 >= need && gMissionTracker->_442A == 1) {
                        c->_09[j]._1 = 1;
                    }
                    if (goal != -1 && c->_09[j]._0 < 0) {
                        c->_09[j]._1 = 1;
                    }
                }
            }
        }
    }
}

// .text:0x00042BE8 size:0x2C8
void StarMissionEvalCharGoals(void) {
    s32 i;
    s32 j;
    s16 kind;
    s16 goal;
    s16 need;
    s16 level;
    s16 extra;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
                    need = lbl_8010A768[gCharInfoTable[i].set][j].count;
                    level = lbl_8010A768[gCharInfoTable[i].set][j].level;
                    extra = lbl_8010A768[gCharInfoTable[i].set][j]._8;
                    if (kind != -1 && c->_09[j]._1 == 0) {
                        switch (kind) {
                        case 1:
                            if (StarMissionCountDone(i) >= need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 22:
                            if (ChallengeCharOwned(need) == 1 && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 24:
                            if (gMissionTracker->_4426 != 0 && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 25:
                            if ((gMissionTracker->_4426 & (1 << level)) && gMissionTracker->_441C == need &&
                                gMissionTracker->_4415 >= extra) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 26:
                            if (ChallengeRosterCountChar(need) == 1 && gMissionTracker->_441E == level && gMissionTracker->_4415 >= extra) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        }
                    }
                    if (goal != -1 && c->_09[j]._0 < 0) {
                        c->_09[j]._1 = 1;
                    }
                }
            }
        }
    }
}

// .text:0x00042708 size:0x4E0
void StarMissionEvalGoals(void) {
    s32 i;
    s32 j;
    s32 found;
    s16 kind;
    s16 goal;
    s16 need;
    s16 level;
    s16 extra;
    MenuCharacter08E8* c;

    for (i = 0; i < 0x36; i++) {
        if (gCharInfoTable[i].isBase == 1) {
            c = &((MenuCharacter08E8*)gMissionTracker)[i];
            if (c->_31 == 1) {
                for (j = 0; j < 10; j++) {
                    goal = gStarMissionDefs[gCharInfoTable[i].set][j].type;
                    kind = lbl_8010A768[gCharInfoTable[i].set][j].type;
                    need = lbl_8010A768[gCharInfoTable[i].set][j].count;
                    level = lbl_8010A768[gCharInfoTable[i].set][j].level;
                    extra = lbl_8010A768[gCharInfoTable[i].set][j]._8;
                    if (kind != -1 && c->_09[j]._1 == 0) {
                        switch (kind) {
                        case 1:
                            if (StarMissionCountDone(i) >= need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 3:
                            if ((gMissionTracker->_4428 & 1) && gMissionTracker->_4415 >= need) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 4:
                            if ((gMissionTracker->_4428 & 2) && gMissionTracker->_4415 >= need) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 5:
                            if ((gMissionTracker->_4428 & 4) && gMissionTracker->_4415 >= need) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 6:
                            if ((gMissionTracker->_4428 & 8) && gMissionTracker->_4415 >= need) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 7:
                            if ((gMissionTracker->_4428 & 0x10) && gMissionTracker->_4415 >= need) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 8:
                            if ((gMissionTracker->_4428 & 1) && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 9:
                            if ((gMissionTracker->_4428 & 2) && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 10:
                            if ((gMissionTracker->_4428 & 4) && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 11:
                            if ((gMissionTracker->_4428 & 8) && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 12:
                            if ((gMissionTracker->_4428 & 0x10) && gMissionTracker->_441C == need && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 13:
                            found = ChallengeCharOwned(i);
                            if ((gMissionTracker->_4428 & 1) && found == 1 && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 14:
                            found = ChallengeCharOwned(i);
                            if ((gMissionTracker->_4428 & 2) && found == 1 && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 15:
                            found = ChallengeCharOwned(i);
                            if ((gMissionTracker->_4428 & 4) && found == 1 && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 16:
                            found = ChallengeCharOwned(i);
                            if ((gMissionTracker->_4428 & 8) && found == 1 && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 17:
                            found = ChallengeCharOwned(i);
                            if ((gMissionTracker->_4428 & 0x10) && found == 1 && gMissionTracker->_4415 >= level) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        case 20:
                            if (gMissionTracker->_441C == need && gMissionTracker->_43BC >= level &&
                                gMissionTracker->_4415 >= extra) {
                                c->_09[j]._1 = 1;
                            }
                            break;
                        }
                    }
                    if (goal != -1 && c->_09[j]._0 < 0) {
                        c->_09[j]._1 = 1;
                    }
                }
            }
        }
    }
}
