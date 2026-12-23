#include "game/UnknownHomes_Game.h"
#include "menus/map_data.h"
#include "menus/scene_storage.h"
#include "static/stadium_lights.h"
#define REP_HEADER_DATA repHeaderData_2_1028
#include "header_rep_data.h"
#include "menus/map_props.h"
#include "menus/menu_models.h"
#include "menus/challenge_tasks.h"
#include "menus/rep_08E8.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "stl/math.h"
#include "string.h"
#include "static/static_80062578.h"
#include "C3/DisplayObject.h"
#include "C3/actorAnim.h"
#include "static/sound_system.h"

typedef void (*Item1028Fn)(struct Item1028* item);
typedef void (*Item1028IndexFn)(s32 index);

// One of the 29 items in the star-mission tracker's array at 0x21E0
typedef struct Item1028 {
    /* 0x00 */ Vec _00;
    /* 0x0C */ Vec _0C;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ f32 _30;
    /* 0x34 */ u8 _34[0x38 - 0x34];
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ u8 _40[0x44 - 0x40];
    /* 0x44 */ f32 _44;
    /* 0x48 */ u8 _48[0x78 - 0x48];
    /* 0x78 */ s32 _78;
    /* 0x7C */ s32 _7C;
    /* 0x80 */ f32 _80;
    /* 0x84 */ f32 _84;
    /* 0x88 */ f32 _88;
    /* 0x8C */ f32 _8C;
    /* 0x90 */ s16 _90;
    /* 0x92 */ s16 _92;
    /* 0x94 */ s16 _94;
    /* 0x96 */ u8 _96[0x9C - 0x96];
    /* 0x9C */ s16 _9C;
    /* 0x9E */ u8 _9E[0xA0 - 0x9E];
    /* 0xA0 */ s16 _A0;
    /* 0xA2 */ u8 _A2[0xA6 - 0xA2];
    /* 0xA6 */ s16 _A6;
    /* 0xA8 */ u8 _A8;
    /* 0xA9 */ u8 _A9;
    /* 0xAA */ u8 _AA;
    /* 0xAB */ u8 _AB;
    /* 0xAC */ u8 _AC;
    /* 0xAD */ u8 _AD;
    /* 0xAE */ s8 _AE;
    /* 0xAF */ u8 _AF[0xB2 - 0xAF];
    /* 0xB2 */ u8 _B2;
    /* 0xB3 */ u8 _B3;
    /* 0xB4 */ u8 _B4;
    /* 0xB5 */ u8 _B5;
    /* 0xB6 */ u8 _B6[0xB8 - 0xB6];
    /* 0xB8 */ Item1028Fn _B8;
} Item1028; // size: 0xBC

// One of 14 objects in the star-mission tracker's array at 0x1610
typedef struct Obj1028 {
    /* 0x00 */ Vec _00;
    /* 0x0C */ u8 _0C[0xD8 - 0xC];
} Obj1028; // size: 0xD8

typedef struct Tracker1028 {
    /* 0x0000 */ u8 _0000[0x1610];
    /* 0x1610 */ Obj1028 _1610[14];
    /* 0x21E0 */ Item1028 _21E0[42];
    /* 0x40B8 */ u8 _40B8[0x43BE - 0x40B8];
    /* 0x43BE */ s16 _43BE;
    /* 0x43C0 */ u8 _43C0[0x44F2 - 0x43C0];
    /* 0x44F2 */ u8 _44F2;
} Tracker1028;

// A model in the array at 0x34 of gModelSystem._68
typedef struct Model1028 {
    /* 0x00 */ void* _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ u8 _08[0xE - 0x8];
    /* 0x0E */ s16 _0E;
    /* 0x10 */ u8 _10[0x54 - 0x10];
    /* 0x54 */ f32 _54;
    /* 0x58 */ u8 _58;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 _5A;
    /* 0x5B */ u8 _5B;
    /* 0x5C */ f32 _5C;
    /* 0x60 */ f32 _60;
    /* 0x64 */ u8 _64[0x90 - 0x64];
} Model1028; // size: 0x90

typedef struct ModelSet1028 {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ Model1028 _34[1];
} ModelSet1028;

// One of the entries at gModelSystem._2D94, one per item
typedef struct Shadow1028 {
    /* 0x00 */ Item1028IndexFn _00;
    /* 0x04 */ Vec _04;
    /* 0x10 */ u8 _10[0x14 - 0x10];
    /* 0x14 */ f32 _14;
    /* 0x18 */ u8 _18[0x26 - 0x18];
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} Shadow1028; // size: 0x28

extern struct {
    /* 0x0000 */ u8 _0000[0x68];
    /* 0x0068 */ ModelSet1028* _68;
    /* 0x006C */ u8 _006C[0x2D94 - 0x6C];
    /* 0x2D94 */ Shadow1028* _2D94;
    /* 0x2D98 */ u8 _2D98[0x3078 - 0x2D98];
    /* 0x3078 */ u16 _3078;
} *lbl_2_bss_340140;

extern struct {
    /* 0x000000 */ u8 _000000[0x1972BE];
    /* 0x1972BE */ s16 _1972BE;
    /* 0x1972C0 */ u8 _1972C0;
    /* 0x1972C1 */ u8 _1972C1[0x197740 - 0x1972C1];
    /* 0x197740 */ s16 _197740;
    /* 0x197742 */ u8 _197742[0x197863 - 0x197742];
    /* 0x197863 */ s8 _197863;
} *gMenuScene;

// Points to starMissionCompletionTracker
extern Tracker1028* gMissionTracker;

typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x28 - 0x12];
    /* 0x28 */ s8 _28;
} MenuTask1028;

extern MenuTask1028* gCurrentTask;


static inline f32 calcAngle(f32 dx, f32 dz) { return atan2(-dx, -dz); }
static inline Shadow1028* getShadows(void) { return lbl_2_bss_340140->_2D94; }

u32 lbl_2_data_2FFF8[0x7F8 / 4] = {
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
    0x07000000, 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0, 0x0000040B, 0x400ADFFC, 0x18AEE800,
    0x0004BAB0, 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8, 0x0000040B, 0x4010E5A0, 0x0E97A800,
    0x0009BCAC, 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4, 0x0000040B, 0x40016980, 0x0EA24000,
    0x0000C944, 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700, 0x0000040B, 0x40016980, 0x0EA3F800,
    0x0000D64C, 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900, 0x0000040B, 0x40016980, 0x0EA5A000,
    0x0000CFFC, 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720, 0x0000040B, 0x40016980, 0x0EA74800,
    0x0000D6CC, 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C, 0x0000040B, 0x40016980, 0x0EA8F800,
    0x0000D0BC, 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544, 0x0000040B, 0x40016980, 0x0EAA8800,
    0x0000C4F8, 0x42415454, 0x494E4700, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x44454645, 0x4E434500, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x52554E00, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x46414C4C, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x42415454, 0x494E475F, 0x32000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x44454645, 0x4E43455F, 0x32000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x52554E5F, 0x32000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x46414C4C, 0x5F320000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4F4E4520, 0x2020494E, 0x4E494E47, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x54485245, 0x4520494E, 0x4E494E47, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x46495645, 0x2020494E, 0x4E494E47, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x53455645, 0x4E20494E, 0x4E494E47, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4E494E45, 0x2020494E, 0x4E494E47, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4F464600, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4F4E0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4D414E55, 0x414C0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4155544F, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4E4F0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x59455300, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x4E4F524D, 0x414C0000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x45415359, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x46495253, 0x54000000, 0x4C415354, 0x00000000, 0x45415359, 0x20202020, 0x20204D4F,
    0x44450000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4E4F524D, 0x414C2020, 0x20204D4F,
    0x44450000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x48415244, 0x20202020, 0x20204D4F,
    0x44450000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x56455259, 0x20484152, 0x44204D4F,
    0x44450000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4D555349, 0x43000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x534F554E, 0x44000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x56494252, 0x4154494F, 0x4E000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4D4F4E41, 0x5552414C, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x53544552, 0x454F0000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x53555252, 0x4F554E44, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4F4E0000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x4F464600, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

Item1028Fn lbl_2_data_307F0[2] = { MenuModelObjHide, MapPropHideDone };
Item1028Fn lbl_2_data_307F8[3] = { MenuModelObjShow, MapPropObjShowAdvance, MapPropObjShowDone };
Item1028Fn lbl_2_data_30804[3] = { MapPropIdleStart, MapPropIdleAnimRestart, MapPropIdleDone };
Item1028Fn lbl_2_data_30810[3] = { MapPropShowStart, MapPropShowWait, MapPropShowDone };
Item1028Fn lbl_2_data_3081C[3] = { MapPropNoOpStart, MapPropNoOpWait, MapPropNoOpDone };
Item1028Fn lbl_2_data_30828[3] = { MapPropShowResetAnimStart, MapPropShowResetAnimAdvance, MapPropShowResetAnimDone };
Item1028Fn lbl_2_data_30834[3] = { MapPropFadeInFixedStart, MapPropFadeInFixedAdvance, MapPropFadeInFixedDone };
Item1028Fn lbl_2_data_30840[3] = { MapPropIdxAnimStart, MapPropIdxAnimAdvance, MapPropIdxAnimDone };
Item1028Fn lbl_2_data_3084C[3] = { MapPropPipeAppearStart, MapPropPipeAppearAdvance, MapPropPipeAppearDone };
Item1028Fn lbl_2_data_30858[3] = { MapPropPipeUseStart, MapPropPipeUseAdvance, MapPropPipeUseDone };
Item1028Fn lbl_2_data_30864[3] = { MapPropBounceStart, MapPropBounce, MapPropBounceEnd };
Item1028Fn lbl_2_data_30870[4] = { MapPropHoldThenFadeStart, MapPropHoldThenFadeWait, MapPropHoldThenFadeEnd, MapPropHoldThenFadeDone };
Item1028Fn lbl_2_data_30880[3] = { MapPropAnim10Start, MapPropAnim10Advance, MapPropAnim10Done };
Item1028Fn lbl_2_data_3088C[3] = { MapPropFadeInStepStart, MapPropFadeInStepAdvance, MapPropFadeInStepDone };
Item1028Fn lbl_2_data_30898[3] = { MapPropFadeOutReleaseStart, MapPropFadeOutReleaseHide, MapPropFadeOutReleaseDone };
Item1028Fn lbl_2_data_308A4[4] = { MapPropHoldThenFadeReleaseStart, MapPropHoldThenFadeReleaseWait, MapPropHoldThenFadeReleaseEnd, MapPropHoldThenFadeReleaseDone };
Item1028Fn lbl_2_data_308B4[16] = {
    RunMapPropHideState, RunMapPropObjShowState, RunMapPropIdleState, RunMapPropShowState, RunMapPropNoOpState, RunMapPropShowResetAnimState, RunMapPropFadeInFixedState, RunMapPropIdxAnimState,
    RunMapPropPipeAppearState, RunMapPropPipeUseState, RunMapPropBounceState, RunMapPropHoldThenFadeState, RunMapPropAnim10State, RunMapPropFadeInStepState, RunMapPropFadeOutReleaseState, RunMapPropHoldThenFadeReleaseState,
};
Vec lbl_2_data_308F4 = { 0.0f, 0.0f, 0.0f };
Item1028IndexFn lbl_2_data_30900[6] = { MapPropAmbientOverrideOff, MapPropAmbientOverrideOn, MapPropAmbientFadeInFixed, MapPropAmbientFadeOut, MapPropAmbientFadeInShow, MapPropAmbientFadeOutRelease };

// The menu startup tick occupies the last word before work.c's 8-byte boundary.
u32 lbl_2_bss_B644;
f32 lbl_2_bss_B640;

// .text:0x00092654 size:0x28
void SetMapPropState(s32 index, u8 type) {
    Item1028* item = &gMissionTracker->_21E0[index];
    item->_AB = type;
    item->_90 = 0;
}

// .text:0x0009257C size:0xD8
void UpdateMapProps(void) {
    s32 i;
    if (gMissionTracker->_44F2 == 1 || gMissionTracker->_44F2 == 2 || gMissionTracker->_44F2 == 3) {
        return;
    }
    for (i = 0; i < 29; i++) {
        RunMapProp(&gMissionTracker->_21E0[i]);
    }
    if (gMenuScene->_1972C0 != 0) {
        gMenuScene->_1972C0 = 0;
        RemoveQueue();
    }
}

// .text:0x0009253C size:0x40
void RunMapProp(Item1028* item) {
    item->_B8 = lbl_2_data_308B4[item->_AB];
    item->_B8(item);
}

// .text:0x00092504 size:0x38
void RunMapPropHideState(Item1028* item) { lbl_2_data_307F0[item->_90](item); }

// .text:0x000924B0 size:0x54
void MenuModelObjHide(Item1028* item) {
    GXColor color = lbl_800F7478[0].ambient;
    MenuModelSetVisible(item->_78, 0);
    color.a = 0xFF;
    LITSetAmbientOverride(0, color);
}

// .text:0x000924A4 size:0xC
void MapPropHideDone(Item1028* item) { item->_90 = 1; }

// .text:0x0009246C size:0x38
void RunMapPropObjShowState(Item1028* item) { lbl_2_data_307F8[item->_90](item); }

// .text:0x000923E4 size:0x88
void MenuModelObjShow(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x000923D8 size:0xC
void MapPropObjShowAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x000923CC size:0xC
void MapPropObjShowDone(Item1028* item) { item->_90 = 2; }

// .text:0x00092394 size:0x38
void RunMapPropIdleState(Item1028* item) { lbl_2_data_30804[item->_90](item); }

// .text:0x00091D74 size:0x620
void MapPropIdleStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    if (item->_78 >= 1 && item->_78 <= 7) {
        MapPropSetAnimByIdx(item->_78, 0);
    } else if (item->_78 == 8) {
        MapPropSetAnimByIdxCopy(item->_78, 0);
    } else if (item->_78 >= 10 && item->_78 <= 15) {
        MapPropSetAnim10(item->_78, 0);
    } else if (item->_78 == 22) {
        MapPropSetAnim11(item->_78, 0);
    } else if (item->_78 == 24) {
        MapPropSetAnim12(item->_78, 0);
    } else if (item->_78 == 27) {
        MapPropSetAnim13(item->_78, 0);
    } else if (item->_78 == 25) {
        MapPropSetAnim14(item->_78, 0);
    } else if (item->_78 == 26) {
        MapPropSetAnim15(item->_78, 0);
    } else if (item->_78 == 28) {
        MapPropSetAnim16(item->_78, 0);
    }
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x00091C4C size:0x128
void MapPropIdleAnimRestart(Item1028* item) {
    s32 index = item->_78;
    Model1028* model;
    if (item->_A8 == 1) {
        if (lbl_2_bss_3401BC != NULL) {
            model = &lbl_2_bss_340140->_68->_34[index];
            model->_54 = 0.0f;
            model->_5A = 1;
            model->_5C = 0.0f;
            model->_59 = 1;
            model->_5B = 2;
            model->_58 = 0;
            item->_90 = 2;
        }
    } else if (item->_A8 == 2) {
        if (MapPropGetAnimTimeLeft(index) == 0.0f && lbl_2_bss_3401BC != NULL) {
            model = &lbl_2_bss_340140->_68->_34[index];
            model->_54 = 0.0f;
            model->_5A = 1;
            model->_5C = 0.0f;
            model->_59 = 1;
            model->_5B = 2;
            model->_58 = 0;
            item->_90 = 2;
        }
    }
}

// .text:0x00091C40 size:0xC
void MapPropIdleDone(Item1028* item) { item->_90 = 2; }

// .text:0x00091C08 size:0x38
void RunMapPropShowState(Item1028* item) { lbl_2_data_30810[item->_90](item); }

// .text:0x00091B80 size:0x88
void MapPropShowStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x00091B7C size:0x4
void MapPropShowWait(Item1028* item) {}

// .text:0x00091B70 size:0xC
void MapPropShowDone(Item1028* item) { item->_90 = 2; }

// .text:0x00091B38 size:0x38
void RunMapPropNoOpState(Item1028* item) { lbl_2_data_3081C[item->_90](item); }

// .text:0x00091B2C size:0xC
void MapPropNoOpStart(Item1028* item) { item->_90 = 1; }

// .text:0x00091B28 size:0x4
void MapPropNoOpWait(Item1028* item) {}

// .text:0x00091B1C size:0xC
void MapPropNoOpDone(Item1028* item) { item->_90 = 2; }

// .text:0x00091AE4 size:0x38
void RunMapPropShowResetAnimState(Item1028* item) { lbl_2_data_30828[item->_90](item); }

// .text:0x000919CC size:0x118
void MapPropShowResetAnimStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAnim0(item->_78);
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x000919C0 size:0xC
void MapPropShowResetAnimAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x000919B4 size:0xC
void MapPropShowResetAnimDone(Item1028* item) { item->_90 = 2; }

// .text:0x0009197C size:0x38
void RunMapPropFadeInFixedState(Item1028* item) { lbl_2_data_30834[item->_90](item); }

// .text:0x000918F4 size:0x88
void MapPropFadeInFixedStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 2);
    item->_90 = 1;
}

// .text:0x000918E8 size:0xC
void MapPropFadeInFixedAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x000918DC size:0xC
void MapPropFadeInFixedDone(Item1028* item) { item->_90 = 2; }

// .text:0x000918A4 size:0x38
void RunMapPropIdxAnimState(Item1028* item) { lbl_2_data_30840[item->_90](item); }

// .text:0x00091788 size:0x11C
void MapPropIdxAnimStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAnimByIdx(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x0009177C size:0xC
void MapPropIdxAnimAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x000916F8 size:0x84
void MapPropIdxAnimDone(Item1028* item) {
    if (MapPropGetAnimTimeLeft(item->_78) == 0.0f) {
        SetMapPropState(item->_78, 2);
    }
}

// .text:0x000916C0 size:0x38
void RunMapPropPipeAppearState(Item1028* item) { lbl_2_data_3084C[item->_90](item); }

// .text:0x00091518 size:0x1A8
void MapPropPipeAppearStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    if (item->_78 == 25) {
        MapPropSetAnim14(item->_78, 1);
    } else {
        MapPropSetAnim15(item->_78, 1);
    }
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x0009150C size:0xC
void MapPropPipeAppearAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x00091488 size:0x84
void MapPropPipeAppearDone(Item1028* item) {
    if (MapPropGetAnimTimeLeft(item->_78) == 0.0f) {
        SetMapPropState(item->_78, 2);
    }
}

// .text:0x00091450 size:0x38
void RunMapPropPipeUseState(Item1028* item) { lbl_2_data_30858[item->_90](item); }

// .text:0x000912A8 size:0x1A8
void MapPropPipeUseStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    if (item->_78 == 25) {
        MapPropSetAnim14(item->_78, 3);
    } else {
        MapPropSetAnim15(item->_78, 3);
    }
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x0009129C size:0xC
void MapPropPipeUseAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x00091218 size:0x84
void MapPropPipeUseDone(Item1028* item) {
    if (MapPropGetAnimTimeLeft(item->_78) == 0.0f) {
        SetMapPropState(item->_78, 2);
    }
}

// .text:0x000911E0 size:0x38
void RunMapPropBounceState(Item1028* item) { lbl_2_data_30864[item->_90](item); }

// .text:0x00091058 size:0x188
void MapPropBounceStart(Item1028* item) {
    Tracker1028* tracker = gMissionTracker;
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAnim16(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 0);
    item->_B5 = 1;
    item->_88 = 0.07f;
    item->_00.y = 0.0f;
    item->_28 = 0.0f;
    item->_28 = 0.0f;
    StartSoundEffect(0x40);
    item->_2C = calcAngle(tracker->_1610[0]._00.x - tracker->_1610[1]._00.x,
                          tracker->_1610[0]._00.z - tracker->_1610[1]._00.z);
    item->_90 = 1;
}

// .text:0x00090EC4 size:0x194
void MapPropBounce(Item1028* item) {
    MenuTask1028* task = gCurrentTask;
    MenuTask1028* sub;
    Mtx mtx;
    Vec step;
    MapPropHopArc(item, 0.0f);
    PSMTXRotRad(mtx, 'Y', item->_2C);
    step.x = 0.0f;
    step.y = 0.0f;
    step.z = 0.02f;
    PSMTXMultVec(mtx, &step, &step);
    item->_00.x -= step.x;
    item->_00.z -= step.z;
    if (item->_00.y >= 0.0f) {
        ChallengeAddCoins(lbl_2_data_38BC[0]);
        if (gMissionTracker->_43BE < 999) {
            sub = InsertQueue(ChallengeCoinCountUpTask, 2);
            sub->_28 = 0;
            task->_10 = 0;
        } else {
            gMenuScene->_197740 = 1;
        }
        item->_90 = 2;
    }
}

// .text:0x00090E98 size:0x2C
void MapPropBounceEnd(Item1028* item) { SetMapPropState(item->_78, 0); }

// .text:0x00090DE4 size:0xB4
void MapPropHopArc(Item1028* item, f32 floor) {
    f32 y;
    f32 s;
    if (item->_B5 != 0) {
        s = sin(item->_88);
        y = 1.5f * -s;
        item->_88 += 0.07f;
        if (y >= floor) {
            item->_88 = 0.0f;
            y = 0.0f;
            item->_B5 = 0;
        }
        item->_00.y = y;
    } else {
        item->_00.y = 0.0f;
    }
}

// .text:0x00090DAC size:0x38
void RunMapPropHoldThenFadeState(Item1028* item) { lbl_2_data_30870[item->_90](item); }

// .text:0x00090CD0 size:0xDC
void MapPropHoldThenFadeStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAnimByIdx(item->_78, 0);
    item->_9C = 28;
    item->_90 = 1;
}

// .text:0x00090C4C size:0x84
void MapPropHoldThenFadeWait(Item1028* item) {
    if (item->_9C-- == 0) {
        item->_8C = 0.06f;
        item->_A0 = 0;
        MapPropSetAmbientMode(item->_78, 3);
        item->_90 = 2;
    }
}

// .text:0x00090C14 size:0x38
void MapPropHoldThenFadeEnd(Item1028* item) {
    if (item->_A0 == 1) {
        SetMapPropState(item->_78, 0);
    }
}

// .text:0x00090C08 size:0xC
void MapPropHoldThenFadeDone(Item1028* item) { item->_90 = 3; }

// .text:0x00090BD0 size:0x38
void RunMapPropAnim10State(Item1028* item) { lbl_2_data_30880[item->_90](item); }

// .text:0x00090ABC size:0x114
void MapPropAnim10Start(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAnim10(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 0);
    item->_90 = 1;
}

// .text:0x00090AB0 size:0xC
void MapPropAnim10Advance(Item1028* item) { item->_90 = 2; }

// .text:0x00090A2C size:0x84
void MapPropAnim10Done(Item1028* item) {
    if (MapPropGetAnimTimeLeft(item->_78) == 0.0f) {
        SetMapPropState(item->_78, 2);
    }
}

// .text:0x000909F4 size:0x38
void RunMapPropFadeInStepState(Item1028* item) { lbl_2_data_3088C[item->_90](item); }

// .text:0x0009094C size:0xA8
void MapPropFadeInStepStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 0);
    item->_8C = 0.08f;
    item->_A0 = 0;
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAmbientMode(item->_78, 4);
    item->_90 = 1;
}

// .text:0x00090940 size:0xC
void MapPropFadeInStepAdvance(Item1028* item) { item->_90 = 2; }

// .text:0x00090934 size:0xC
void MapPropFadeInStepDone(Item1028* item) { item->_90 = 2; }

// .text:0x000908FC size:0x38
void RunMapPropFadeOutReleaseState(Item1028* item) { lbl_2_data_30898[item->_90](item); }

// .text:0x00090888 size:0x74
void MapPropFadeOutReleaseStart(Item1028* item) {
    item->_8C = 0.8f;
    MapPropSetAmbientMode(item->_78, 5);
    item->_A0 = 0;
    item->_90 = 1;
}

// .text:0x00090838 size:0x50
void MapPropFadeOutReleaseHide(Item1028* item) {
    if (item->_A0 == 1) {
        MenuModelSetVisible(item->_78, 0);
        item->_A0 = 2;
    }
    item->_90 = 2;
}

// .text:0x0009082C size:0xC
void MapPropFadeOutReleaseDone(Item1028* item) { item->_90 = 2; }

// .text:0x000907F4 size:0x38
void RunMapPropHoldThenFadeReleaseState(Item1028* item) { lbl_2_data_308A4[item->_90](item); }

// .text:0x00090718 size:0xDC
void MapPropHoldThenFadeReleaseStart(Item1028* item) {
    MenuModelSetVisible(item->_78, 1);
    MapPropSetAnim12(item->_78, 2);
    item->_9C = 80;
    item->_A0 = 0;
    item->_90 = 1;
}

// .text:0x00090698 size:0x80
void MapPropHoldThenFadeReleaseWait(Item1028* item) {
    if (item->_9C-- == 0) {
        item->_8C = 0.02f;
        MapPropSetAmbientMode(item->_78, 5);
        item->_90 = 2;
    }
}

// .text:0x00090628 size:0x70
void MapPropHoldThenFadeReleaseEnd(Item1028* item) {
    if (item->_A0 == 1) {
        MenuModelSetVisible(item->_78, 0);
        item->_A0 = 2;
        SetMapPropState(item->_78, 0);
    }
}

// .text:0x0009061C size:0xC
void MapPropHoldThenFadeReleaseDone(Item1028* item) { item->_90 = 3; }

// .text:0x00090538 size:0xE4
void MapPropsClear(void) {
    Item1028* item;
    s32 i;
    for (i = 0; i < 29; i++) {
        item = &gMissionTracker->_21E0[i];
        memset(item, 0, sizeof(Item1028));
        item->_78 = i;
        item->_7C = i;
        item->_84 = 0.0f;
        item->_38 = 0.0f;
        item->_3C = 0.0f;
        item->_AA = 0;
        item->_92 = i;
        item->_94 = -1;
        item->_A8 = 0;
        item->_AB = 0;
        item->_90 = 0;
        item->_AE = -1;
        item->_AC = 0;
        item->_AD = 0;
        item->_80 = 0.0f;
        item->_A6 = 0;
        item->_B2 = 0xFF;
        item->_B4 = 0;
    }
}

// .text:0x000904A8 size:0x90
void InitMapProps(void) {
    Item1028* item;
    s32 i;
    for (i = 0; i < 29; i++) {
        item = &gMissionTracker->_21E0[i];
        item->_78 = i;
        item->_7C = i;
        item->_84 = 0.0f;
        item->_38 = 0.0f;
        item->_3C = 0.0f;
        item->_AA = 0;
        item->_92 = i;
        item->_94 = -1;
        item->_A8 = 0;
        item->_AB = 0;
        item->_90 = 0;
        item->_AE = -1;
        item->_AC = 0;
        item->_AD = 0;
        item->_80 = 0.0f;
        item->_A6 = 0;
        item->_B2 = 0xFF;
        item->_B4 = 0;
    }
}

// .text:0x00090428 size:0x80
void PlaceMapProp(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    memcpy(item, &lbl_2_data_3198[index]._00, sizeof(Vec));
    item->_30 = 0.0f;
    item->_28 = lbl_2_data_3198[index]._0C;
}

// .text:0x000903A8 size:0x80
void MapPropResetPos(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    memcpy(item, &lbl_2_data_369C[index]._00, sizeof(Vec));
    item->_30 = 0.0f;
    item->_28 = lbl_2_data_369C[index]._0C;
}

// .text:0x0009033C size:0x6C
void SetMapPropPos(s32 index, Vec* pos, f32 arg2) {
    Item1028* item = &gMissionTracker->_21E0[index];
    memcpy(item, pos, sizeof(Vec));
    item->_28 = arg2;
    item->_30 = 0.0f;
    item->_28 = arg2;
}

// .text:0x0009007C size:0x2C0
void MapPropDebugPadMove(void) {
    s32 index = gMenuScene->_1972BE;
    MapPropPadMove(index);
    MapPropStepForward(index);
}

// .text:0x0008FE9C size:0x1E0
void MapPropPadMove(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    Vec pos;
    Vec diff;
    memcpy(&pos, item, sizeof(Vec));
    PSVECSubtract(&pos, &lbl_2_data_308F4, &diff);
    diff.x *= -1.0f;
    diff.z *= -1.0f;
    pos.x += gPadStates[gMenuScene->_197863].sticks.stickX / 768.0f;
    pos.z += gPadStates[gMenuScene->_197863].sticks.stickY / 768.0f;
    if (diff.x != 0.0f || diff.z != 0.0f) {
        lbl_2_bss_B640 = MenuAtan2Safe(diff.z, diff.x);
    }
    if (gPadStates[gMenuScene->_197863].repeat & 0x40) {
        pos.y -= 0.05f;
    } else if (gPadStates[gMenuScene->_197863].repeat & 0x20) {
        pos.y += 0.05f;
    }
    memcpy(&lbl_2_data_308F4, item, sizeof(Vec));
    item->_00.x = pos.x;
    item->_00.y = pos.y;
    item->_00.z = pos.z;
    item->_44 = lbl_2_bss_B640;
}

// .text:0x0008FDB0 size:0xEC
void MapPropStepForward(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    Mtx mtx;
    Vec step;
    if (!(item->_30 <= 0.0f)) {
        PSMTXRotRad(mtx, 'Y', item->_44);
        step.x = 0.0f;
        step.y = 0.0f;
        step.z = -item->_30;
        PSMTXMultVec(mtx, &step, &step);
        item->_18 = step.x;
        item->_1C = step.z;
        item->_00.x += item->_18;
        item->_00.z += item->_1C;
    }
    item->_0C.x = item->_00.x;
    item->_0C.z = item->_00.z;
    if (item->_30 == 0.0f) {
        item->_20 = 0.0f;
        item->_24 = 0.0f;
    }
}

// .text:0x0008FD14 size:0x9C
void MapPropsSyncModels(void) {
    Shadow1028* shadow;
    Item1028* item;
    s32 i;
    for (i = 0; i < lbl_2_bss_340140->_3078; i++) {
        if (lbl_2_bss_340140->_2D94 != NULL) {
            shadow = &lbl_2_bss_340140->_2D94[i];
            item = &gMissionTracker->_21E0[i];
            memcpy(&shadow->_04, item, sizeof(Vec));
            shadow->_14 = item->_28;
            shadow->_26 = item->_AA;
        }
    }
}

// .text:0x0008FC88 size:0x8C
void MapPropSetAnim0(s32 index) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[0];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = 0;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008FBF8 size:0x90
void MapPropSetAnimByIdxCopy(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        model = &lbl_2_bss_340140->_68->_34[index];
        anim = lbl_2_bss_3401BC->_0C[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008FB68 size:0x90
void MapPropSetAnimByIdx(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        model = &lbl_2_bss_340140->_68->_34[index];
        anim = lbl_2_bss_3401BC->_0C[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008FAE0 size:0x88
void MapPropSetAnim10(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[10];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008FA58 size:0x88
void MapPropSetAnim11(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[11];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008F9D0 size:0x88
void MapPropSetAnim12(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[12];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008F948 size:0x88
void MapPropSetAnim13(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[13];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008F8C0 size:0x88
void MapPropSetAnim14(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[14];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008F838 size:0x88
void MapPropSetAnim15(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[15];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008F7B0 size:0x88
void MapPropSetAnim16(s32 index, s16 frame) {
    s32 anim;
    Model1028* model;
    if (lbl_2_bss_3401BC != NULL) {
        anim = lbl_2_bss_3401BC->_0C[16];
        model = &lbl_2_bss_340140->_68->_34[index];
        model->_04 = anim;
        model->_0E = frame;
        model->_5C = 0.0f;
        model->_58 = 1;
        model->_5A = model->_59 = anim != 0;
        model->_60 = 0.0f;
        model->_54 = 1.0f;
        model->_5A = 1;
        model->_5C = 0.0f;
        model->_59 = 1;
        model->_5B = 3;
    }
}

// .text:0x0008F774 size:0x3C
f32 MapPropGetAnimTimeLeft(s32 index) {
    Model1028* model = &lbl_2_bss_340140->_68->_34[index];
    return ACTGetAnimTimeLeft(model->_00);
}

// .text:0x0008F758 size:0x1C
void MapPropSetAnimRestartMode(s32 index, u8 value) {
    Item1028* item = &gMissionTracker->_21E0[index];
    item->_A8 = value;
}

// .text:0x0008F73C size:0x1C
void SetMapPropFlag(s32 index, u8 value) {
    Item1028* item = &gMissionTracker->_21E0[index];
    item->_B4 = value;
}

// .text:0x0008F720 size:0x1C
u8 GetMapPropFlag(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    return item->_B4;
}

// .text:0x0008F6D0 size:0x50
void MapPropSetAmbientMode(s32 index, s32 kind) {
    Item1028* item = &gMissionTracker->_21E0[index];
    Shadow1028* shadows = getShadows();
    if (shadows != NULL) {
        item->_A6 = 0;
        shadows[index]._00 = lbl_2_data_30900[kind];
    }
}

// .text:0x0008F688 size:0x48
void MapPropAmbientOverrideOff(s32 index) {
    GXColor color = lbl_800F7478[0].ambient;
    color.a = 0xFF;
    LITSetAmbientOverride(0, color);
}

// .text:0x0008F640 size:0x48
void MapPropAmbientOverrideOn(s32 index) {
    GXColor color = lbl_800F7478[0].ambient;
    color.a = 0xFF;
    LITSetAmbientOverride(1, color);
}

// .text:0x0008F528 size:0x118
void MapPropAmbientFadeInFixed(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    GXColor color = lbl_800F7478[0].ambient;
    s32 alpha;
    switch (item->_A6) {
    case 0:
        item->_84 = 0.0f;
        item->_A6 = 1;
    case 1:
        item->_84 += 0.02;
        alpha = 256.0f * item->_84;
        if (alpha < 0xFF) {
            color.a = 1;
            color.a = alpha;
            LITSetAmbientOverride(1, color);
        } else {
            color.a = 0xFF;
            LITSetAmbientOverride(0, color);
            item->_A6 = 2;
        }
        break;
    case 2:
        item->_84 = 0.0f;
        break;
    }
}

// .text:0x0008F3D4 size:0x154
void MapPropAmbientFadeOut(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    GXColor color = lbl_800F7478[0].ambient;
    s32 alpha;
    switch (item->_A6) {
    case 0:
        color.a = 0xFF;
        item->_84 = 1.0f;
        item->_A6 = 1;
        LITSetAmbientOverride(1, color);
    case 1:
        item->_A6 = 2;
    case 2:
        item->_84 -= item->_8C;
        alpha = 255.0f * item->_84;
        if (alpha > 1) {
            color.a = alpha;
            LITSetAmbientOverride(1, color);
        } else {
            color.a = 0;
            LITSetAmbientOverride(1, color);
            item->_A6 = 3;
        }
        break;
    case 3:
        color.a = 0;
        LITSetAmbientOverride(1, color);
        item->_A0 = 1;
        item->_84 = 0.0f;
        break;
    }
}

// .text:0x0008F27C size:0x158
void MapPropAmbientFadeInShow(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    GXColor color = lbl_800F7478[0].ambient;
    s32 alpha;
    switch (item->_A6) {
    case 0:
        MenuModelSetVisible(item->_78, 1);
        item->_84 = 0.0f;
        color.a = 256.0f * item->_84;
        LITSetAmbientOverride(1, color);
        item->_A6 = 1;
        break;
    case 1:
        item->_84 += item->_8C;
        alpha = 256.0f * item->_84;
        if (alpha < 0xFF) {
            color.a = 1;
            color.a = alpha;
            LITSetAmbientOverride(1, color);
        } else {
            color.a = 0xFF;
            LITSetAmbientOverride(0, color);
            item->_A6 = 2;
        }
        break;
    case 2:
        item->_84 = 0.0f;
        break;
    }
}

// .text:0x0008F0F4 size:0x188
void MapPropAmbientFadeOutRelease(s32 index) {
    Item1028* item = &gMissionTracker->_21E0[index];
    GXColor color = lbl_800F7478[0].ambient;
    s32 alpha;
    switch (item->_A6) {
    case 0:
        color.a = 0xFF;
        item->_84 = 1.0f;
        item->_A6 = 1;
        LITSetAmbientOverride(1, color);
    case 1:
        item->_84 -= item->_8C;
        alpha = 255.0f * item->_84;
        if (alpha > 1) {
            color.a = alpha;
            LITSetAmbientOverride(1, color);
        } else {
            color.a = 0;
            LITSetAmbientOverride(1, color);
            item->_A6 = 2;
        }
        break;
    case 2:
        color.a = 0;
        LITSetAmbientOverride(1, color);
        item->_A0 = 1;
        item->_84 = 0.0f;
        item->_A6 = 3;
        break;
    case 3:
        if (item->_A0 == 2) {
            color.a = 0xFF;
            LITSetAmbientOverride(0, color);
            item->_A6 = 4;
        }
        break;
    }
}
