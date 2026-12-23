#include "menus/cursors.h"
#include "menus/lineup_state.h"
#include "menus/lineup_labels.h"
#include "static/menu_flags.h"
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/mission_state.h"
#include "static/scene.h"
#include "menus/rep_0C50.h"
#include "menus/scene.h"
#include "menus/selection.h"
#include "header_rep_data.h"
#include "static/spani_desc.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "musyx/musyx.h"
#include "menus/rep_0318.h"
#include "menus/rep_0568.h"
#include "static/static_8001FE00.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"

typedef struct UnkTask0C50 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0x14 - 0x4];
    /* 0x14 */ u16 _14;
} UnkTask0C50;

typedef struct {
    /* 0x00 */ u8 _00[0x54];
    /* 0x54 */ s32 _54;
    /* 0x58 */ s32 _58;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x64 - 0x60];
    /* 0x64 */ s16 _64;
    /* 0x66 */ u8 _66[0x68 - 0x66];
    /* 0x68 */ u8 _68;
} UnkSprite0C50;

typedef struct {
    /* 0x00 */ UnkSprite0C50* _00;
    /* 0x04 */ u8 _04[0x8 - 0x4];
} UnkSpriteRef0C50; // size: 0x8

extern UnkSpriteRef0C50 lbl_80371C30[];
extern void* lbl_803CC1B8;

extern struct {
    /* 0x00 */ u8 _00[6][9];
    /* 0x36 */ u8 _36[0xF4 - 0x36];
    /* 0xF4 */ u8 _F4;
} lbl_80361B20;

extern u8 lbl_800FE930[2][6];

// MWCC emits these in reverse declaration order.
s32 lbl_2_bss_A844[0x37C / 4];
s32 lbl_2_bss_A840;

extern u8 lbl_800FE5D4[];
extern u8 lbl_80108EC4[];
extern u8 lbl_803CB8D0[];

extern s32 SlotObjStopAtFrame(UnkTask0C50* task, s32 index, s32 value);
extern void SlotTaskCreate(UnkTask0C50* task, SpaniDesc* desc);
extern void* fn_800B0A5C_insertQueue(void (*callback)(void), s32 priority);
extern void SlotObjSetLayerCell(UnkTask0C50* task, s32 id, s32 part, s32 kind, s32 value);
extern s32 SlotObjGetKeyValue(UnkTask0C50* task, s32 id, s32 arg2, s32 arg3);
extern void SlotTaskRelease(UnkTask0C50* task);
extern void fn_800B0A14_removeQueue(void);
extern void CaptainSelectBuildPortrait(void);
extern void CaptainSelectBuildGrid(void);
extern void ScreenBannerTaskInit(void);
extern void CharSelectGridBuildSprites(void);
extern s8 translateStarPitchHitIndex(u8 index);
extern s16 translateStarPitch(u8 index);
extern s16 translateStarSwing(u8 index);
extern s32 fn_80064918(s16 id);
extern u8 lbl_800EFBA4[0x10];
extern u8 MarkCharVariantGroup(u8 team, u8 charID, s32 arg2);
extern u8 lbl_80108ED0[0xC];

// The roster and team selection screens each carry this file table.
typedef struct LineupFile {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
} LineupFile;

#define LINEUP_FILES { \
        { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 }, \
        { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 }, \
        { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 }, \
        { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC }, \
        { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 }, \
        { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 }, \
        { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 }, \
        { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C }, \
        { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 }, \
        { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC }, \
        { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 }, \
        { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC }, \
        { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C }, \
        { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC }, \
        { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 }, \
        { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 }, \
    }

#define LINEUP_ORDER { \
        2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4, \
        4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6, \
    }

#define LINEUP_SPRITE(anim, alpha, mode, layer, parent, file, index) \
    { 0, anim, 0.0f, 0.0f, { 255, 255, 255, alpha }, mode, layer, parent, file, { 0 }, 0.0f, 0, 1, index }

static LineupMenuLabels lbl_2_data_2A3C0 = LINEUP_MENU_LABELS;
static u8 lbl_2_data_2A668[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};
static char lbl_2_data_2A684[8][0x20] = {
    "BATTING", "DEFENCE", "RUN", "FALL", "BATTING_2", "DEFENCE_2", "RUN_2", "FALL_2",
};
static char lbl_2_data_2A784[5][0x20] = {
    "ONE   INNING", "THREE INNING", "FIVE  INNING", "SEVEN INNING", "NINE  INNING",
};
static char lbl_2_data_2A824[2][0x20] = { "OFF", "ON" };
static char lbl_2_data_2A864[2][0x20] = { "MANUAL", "AUTO" };
static char lbl_2_data_2A8A4[2][0x20] = { "NO", "YES" };
static char lbl_2_data_2A8E4[2][0x20] = { "NORMAL", "EASY" };
static char lbl_2_data_2A924[2][8] = { "FIRST", "LAST" };
static char lbl_2_data_2A934[4][0x20] = {
    "EASY      MODE", "NORMAL    MODE", "HARD      MODE", "VERY HARD MODE",
};
static LineupFile lbl_2_data_2A9B4[16] = LINEUP_FILES;
static u8 lbl_2_data_2AAB4[40] = LINEUP_ORDER;

SpaniDesc lbl_2_data_2AADC[] = {
    LINEUP_SPRITE(47, 255, 0, 2, 0xFF, 9, 0),
    LINEUP_SPRITE(52, 255, 1, 5, 0xFF, 9, 0),
    LINEUP_SPRITE(51, 255, 0, 2, 0, 9, 0),
    LINEUP_SPRITE(49, 255, 0, 2, 0, 9, 1),
    LINEUP_SPRITE(49, 255, 0, 2, 0, 9, 2),
    LINEUP_SPRITE(49, 255, 0, 2, 0, 9, 3),
    LINEUP_SPRITE(49, 255, 0, 2, 0, 9, 4),
    LINEUP_SPRITE(46, 255, 0, 2, 0, 9, 5),
    LINEUP_SPRITE(46, 255, 0, 2, 0, 9, 6),
    LINEUP_SPRITE(46, 255, 0, 2, 0, 9, 7),
    LINEUP_SPRITE(46, 255, 0, 2, 0, 9, 8),
    { 3 },
};

static LineupMenuLabels lbl_2_data_2AC60 ATTRIBUTE_ALIGN(8) = LINEUP_MENU_LABELS;
u8 lbl_2_data_2AF08[12] = { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 };
static u8 lbl_2_data_2AF14[14] = { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0 };
static u8 lbl_2_data_2AF24[40] = LINEUP_ORDER;

SpaniDesc lbl_2_data_2AF4C[] = {
    LINEUP_SPRITE(44, 255, 1, 20, 0xFF, 9, 0),
    LINEUP_SPRITE(43, 255, 0, 8, 0, 9, 0),
    LINEUP_SPRITE(0, 255, 0, 6, 0, 15, 10),
    LINEUP_SPRITE(1, 255, 0, 6, 0, 15, 9),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 8),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 7),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 6),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 5),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 4),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 3),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 2),
    LINEUP_SPRITE(25, 255, 0, 6, 0, 9, 1),
    { 3 },
};

static LineupMenuLabels lbl_2_data_2B0F0 ATTRIBUTE_ALIGN(8) = LINEUP_MENU_LABELS;
static u8 lbl_2_data_2B398[12] = { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 };
u8 lbl_2_data_2B3A4[14] = { 0, 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7, 0 };
static u8 lbl_2_data_2B3B4[40] = LINEUP_ORDER;
static LineupFile lbl_2_data_2B3DC[16] = LINEUP_FILES;

SpaniDesc lbl_2_data_2B4DC[] = {
    LINEUP_SPRITE(301, 255, 1, 22, 0xFF, 1, 0),
    LINEUP_SPRITE(301, 255, 1, 22, 0xFF, 1, 0),
    LINEUP_SPRITE(291, 255, 1, 22, 0, 1, 0),
    LINEUP_SPRITE(291, 255, 0, 22, 1, 1, 0),
    LINEUP_SPRITE(302, 255, 1, 21, 0xFF, 1, 0),
    { 3 },
};

SpaniDesc lbl_2_data_2B59C[] = {
    LINEUP_SPRITE(71, 255, 0, 20, 0xFF, 1, 0),
    LINEUP_SPRITE(71, 255, 0, 20, 0xFF, 1, 0),
    LINEUP_SPRITE(71, 255, 0, 7, 0xFF, 1, 0),
    LINEUP_SPRITE(71, 255, 0, 7, 0xFF, 1, 0),
    LINEUP_SPRITE(80, 255, 0, 19, 0, 1, 1),
    LINEUP_SPRITE(80, 255, 0, 19, 1, 1, 0),
    LINEUP_SPRITE(74, 255, 0, 19, 0, 1, 1),
    LINEUP_SPRITE(74, 255, 0, 19, 1, 1, 0),
    LINEUP_SPRITE(75, 255, 0, 19, 0, 1, 1),
    LINEUP_SPRITE(75, 255, 0, 19, 1, 1, 0),
    LINEUP_SPRITE(76, 255, 2, 19, 0, 1, 1),
    LINEUP_SPRITE(76, 255, 2, 19, 1, 1, 0),
    LINEUP_SPRITE(306, 255, 0, 19, 0, 1, 1),
    LINEUP_SPRITE(306, 255, 0, 19, 1, 1, 0),
    LINEUP_SPRITE(307, 255, 0, 7, 12, 1, 0),
    LINEUP_SPRITE(307, 255, 0, 7, 13, 1, 0),
    LINEUP_SPRITE(2, 255, 0, 7, 14, 15, 0),
    LINEUP_SPRITE(2, 255, 0, 7, 15, 15, 0),
    LINEUP_SPRITE(309, 255, 0, 6, 0, 1, 1),
    LINEUP_SPRITE(309, 255, 0, 6, 1, 1, 0),
    LINEUP_SPRITE(0, 255, 0, 6, 18, 15, 0),
    LINEUP_SPRITE(0, 255, 0, 6, 19, 15, 0),
    LINEUP_SPRITE(69, 255, 0, 18, 2, 1, 1),
    LINEUP_SPRITE(69, 255, 0, 18, 3, 1, 0),
    LINEUP_SPRITE(70, 255, 0, 6, 22, 1, 0),
    LINEUP_SPRITE(70, 255, 0, 6, 23, 1, 0),
    LINEUP_SPRITE(1, 255, 0, 17, 0, 6, 1),
    LINEUP_SPRITE(1, 255, 0, 17, 1, 6, 0),
    LINEUP_SPRITE(22, 255, 0, 19, 0, 6, 1),
    LINEUP_SPRITE(22, 255, 0, 19, 1, 6, 0),
    LINEUP_SPRITE(21, 255, 0, 19, 28, 6, 0),
    LINEUP_SPRITE(21, 255, 0, 19, 29, 6, 0),
    LINEUP_SPRITE(14, 255, 0, 8, 28, 6, 0),
    LINEUP_SPRITE(14, 255, 0, 8, 29, 6, 0),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 0),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 8),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 7),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 6),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 5),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 4),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 3),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 2),
    LINEUP_SPRITE(16, 255, 0, 8, 30, 6, 1),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 0),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 8),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 7),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 6),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 5),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 4),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 3),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 2),
    LINEUP_SPRITE(16, 255, 0, 8, 31, 6, 1),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 0),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 8),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 7),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 6),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 5),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 4),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 3),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 2),
    LINEUP_SPRITE(15, 255, 0, 19, 30, 6, 1),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 0),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 8),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 7),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 6),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 5),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 4),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 3),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 2),
    LINEUP_SPRITE(15, 255, 0, 19, 31, 6, 1),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 0),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 8),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 7),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 6),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 5),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 4),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 3),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 2),
    LINEUP_SPRITE(17, 255, 0, 8, 30, 6, 1),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 0),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 8),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 7),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 6),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 5),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 4),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 3),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 2),
    LINEUP_SPRITE(17, 255, 0, 8, 31, 6, 1),
    LINEUP_SPRITE(131, 255, 0, 8, 52, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 53, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 54, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 55, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 56, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 57, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 58, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 59, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 60, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 61, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 62, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 63, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 64, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 65, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 66, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 67, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 68, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 8, 69, 1, 0),
    LINEUP_SPRITE(13, 255, 0, 8, 0, 6, 1),
    LINEUP_SPRITE(13, 255, 0, 8, 1, 6, 0),
    LINEUP_SPRITE(11, 255, 0, 7, 106, 6, 0),
    LINEUP_SPRITE(11, 255, 0, 7, 107, 6, 0),
    LINEUP_SPRITE(12, 255, 0, 7, 106, 6, 5),
    LINEUP_SPRITE(12, 255, 0, 7, 106, 6, 4),
    LINEUP_SPRITE(12, 255, 0, 7, 106, 6, 3),
    LINEUP_SPRITE(12, 255, 0, 7, 106, 6, 2),
    LINEUP_SPRITE(12, 255, 0, 7, 106, 6, 1),
    LINEUP_SPRITE(12, 255, 0, 7, 107, 6, 5),
    LINEUP_SPRITE(12, 255, 0, 7, 107, 6, 4),
    LINEUP_SPRITE(12, 255, 0, 7, 107, 6, 3),
    LINEUP_SPRITE(12, 255, 0, 7, 107, 6, 2),
    LINEUP_SPRITE(12, 255, 0, 7, 107, 6, 1),
    LINEUP_SPRITE(6, 255, 0, 18, 0, 6, 1),
    LINEUP_SPRITE(6, 255, 0, 18, 1, 6, 0),
    LINEUP_SPRITE(5, 255, 0, 18, 120, 6, 0),
    LINEUP_SPRITE(5, 255, 0, 18, 121, 6, 0),
    LINEUP_SPRITE(7, 255, 0, 18, 0, 6, 1),
    LINEUP_SPRITE(7, 255, 0, 18, 1, 6, 0),
    LINEUP_SPRITE(8, 255, 0, 18, 124, 6, 0),
    LINEUP_SPRITE(8, 255, 0, 18, 125, 6, 0),
    LINEUP_SPRITE(9, 255, 0, 18, 0, 6, 1),
    LINEUP_SPRITE(9, 255, 0, 18, 1, 6, 0),
    LINEUP_SPRITE(10, 255, 0, 17, 128, 6, 0),
    LINEUP_SPRITE(10, 255, 0, 17, 129, 6, 0),
    LINEUP_SPRITE(4, 255, 0, 18, 0xFF, 6, 0),
    LINEUP_SPRITE(2, 255, 0, 19, 0, 6, 1),
    LINEUP_SPRITE(2, 255, 0, 19, 1, 6, 0),
    LINEUP_SPRITE(2, 255, 0, 19, 0, 6, 1),
    LINEUP_SPRITE(2, 255, 0, 19, 1, 6, 0),
    LINEUP_SPRITE(0, 255, 0, 18, 133, 6, 0),
    LINEUP_SPRITE(0, 255, 0, 18, 134, 6, 0),
    LINEUP_SPRITE(0, 255, 0, 18, 135, 6, 0),
    LINEUP_SPRITE(0, 255, 0, 18, 136, 6, 0),
    LINEUP_SPRITE(77, 255, 0, 7, 0, 1, 1),
    LINEUP_SPRITE(77, 255, 0, 7, 1, 1, 0),
    LINEUP_SPRITE(7, 255, 0, 19, 0xFF, 1, 0),
    LINEUP_SPRITE(7, 255, 0, 19, 0xFF, 1, 0),
    LINEUP_SPRITE(19, 255, 0, 8, 143, 1, 1),
    LINEUP_SPRITE(19, 255, 0, 8, 144, 1, 0),
    LINEUP_SPRITE(9, 255, 0, 19, 0xFF, 1, 0),
    LINEUP_SPRITE(9, 255, 0, 19, 0xFF, 1, 0),
    LINEUP_SPRITE(18, 255, 0, 8, 147, 1, 1),
    LINEUP_SPRITE(18, 255, 0, 8, 148, 1, 0),
    LINEUP_SPRITE(120, 255, 1, 8, 0, 1, 1),
    LINEUP_SPRITE(120, 255, 1, 8, 1, 1, 0),
    LINEUP_SPRITE(118, 255, 1, 8, 151, 1, 0),
    LINEUP_SPRITE(118, 255, 1, 8, 152, 1, 0),
    LINEUP_SPRITE(116, 255, 0, 8, 151, 1, 4),
    LINEUP_SPRITE(116, 255, 0, 8, 151, 1, 3),
    LINEUP_SPRITE(116, 255, 0, 8, 151, 1, 2),
    LINEUP_SPRITE(116, 255, 0, 8, 151, 1, 1),
    LINEUP_SPRITE(116, 255, 0, 8, 152, 1, 4),
    LINEUP_SPRITE(116, 255, 0, 8, 152, 1, 3),
    LINEUP_SPRITE(116, 255, 0, 8, 152, 1, 2),
    LINEUP_SPRITE(116, 255, 0, 8, 152, 1, 1),
    LINEUP_SPRITE(115, 255, 0, 8, 151, 1, 4),
    LINEUP_SPRITE(115, 255, 0, 8, 151, 1, 3),
    LINEUP_SPRITE(115, 255, 0, 8, 151, 1, 2),
    LINEUP_SPRITE(115, 255, 0, 8, 151, 1, 1),
    LINEUP_SPRITE(115, 255, 0, 8, 152, 1, 4),
    LINEUP_SPRITE(115, 255, 0, 8, 152, 1, 3),
    LINEUP_SPRITE(115, 255, 0, 8, 152, 1, 2),
    LINEUP_SPRITE(115, 255, 0, 8, 152, 1, 1),
    LINEUP_SPRITE(117, 0, 0, 9, 0xFF, 1, 0),
    LINEUP_SPRITE(124, 255, 1, 8, 0, 1, 1),
    LINEUP_SPRITE(124, 255, 1, 8, 1, 1, 0),
    LINEUP_SPRITE(123, 255, 0, 8, 151, 1, 0),
    LINEUP_SPRITE(123, 255, 0, 8, 152, 1, 0),
    LINEUP_SPRITE(130, 255, 0, 8, 172, 1, 1),
    LINEUP_SPRITE(130, 255, 0, 8, 173, 1, 1),
    LINEUP_SPRITE(122, 255, 0, 8, 151, 1, 0),
    LINEUP_SPRITE(122, 255, 0, 8, 152, 1, 0),
    LINEUP_SPRITE(172, 255, 0, 5, 2, 1, 1),
    LINEUP_SPRITE(172, 255, 0, 5, 3, 1, 0),
    LINEUP_SPRITE(165, 255, 0, 5, 2, 1, 1),
    LINEUP_SPRITE(165, 255, 0, 5, 3, 1, 0),
    LINEUP_SPRITE(170, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(170, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(167, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(169, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(169, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(166, 255, 1, 5, 182, 1, 0),
    LINEUP_SPRITE(166, 255, 1, 5, 183, 1, 0),
    LINEUP_SPRITE(130, 255, 0, 5, 184, 1, 3),
    LINEUP_SPRITE(130, 255, 0, 5, 185, 1, 3),
    LINEUP_SPRITE(175, 255, 0, 5, 184, 1, 2),
    LINEUP_SPRITE(175, 255, 0, 5, 185, 1, 2),
    LINEUP_SPRITE(176, 255, 0, 5, 184, 1, 1),
    LINEUP_SPRITE(176, 255, 0, 5, 185, 1, 1),
    LINEUP_SPRITE(176, 255, 0, 5, 184, 1, 0),
    LINEUP_SPRITE(176, 255, 0, 5, 185, 1, 0),
    LINEUP_SPRITE(168, 255, 0, 5, 186, 1, 5),
    LINEUP_SPRITE(168, 255, 0, 5, 187, 1, 5),
    LINEUP_SPRITE(168, 255, 0, 5, 188, 1, 4),
    LINEUP_SPRITE(168, 255, 0, 5, 189, 1, 4),
    LINEUP_SPRITE(168, 255, 0, 5, 190, 1, 3),
    LINEUP_SPRITE(168, 255, 0, 5, 191, 1, 3),
    LINEUP_SPRITE(168, 255, 0, 5, 192, 1, 2),
    LINEUP_SPRITE(168, 255, 0, 5, 193, 1, 2),
    LINEUP_SPRITE(168, 255, 0, 5, 194, 1, 1),
    LINEUP_SPRITE(168, 255, 0, 5, 195, 1, 1),
    LINEUP_SPRITE(168, 255, 0, 5, 196, 1, 0),
    LINEUP_SPRITE(168, 255, 0, 5, 197, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 5, 198, 1, 0),
    LINEUP_SPRITE(131, 255, 0, 5, 199, 1, 0),
    LINEUP_SPRITE(174, 255, 2, 5, 182, 1, 0),
    LINEUP_SPRITE(174, 255, 2, 5, 183, 1, 0),
    LINEUP_SPRITE(165, 255, 0, 5, 2, 1, 1),
    LINEUP_SPRITE(165, 255, 0, 5, 3, 1, 0),
    LINEUP_SPRITE(156, 255, 0, 5, 226, 1, 0),
    LINEUP_SPRITE(156, 255, 0, 5, 227, 1, 0),
    LINEUP_SPRITE(133, 255, 0, 5, 226, 1, 0),
    LINEUP_SPRITE(133, 255, 0, 5, 227, 1, 0),
    LINEUP_SPRITE(132, 255, 0, 5, 226, 1, 0),
    LINEUP_SPRITE(132, 255, 0, 5, 227, 1, 0),
    LINEUP_SPRITE(173, 255, 1, 5, 226, 1, 0),
    LINEUP_SPRITE(173, 255, 1, 5, 227, 1, 0),
    { 3 },
};

SpaniDesc lbl_2_data_2D33C[] = {
    LINEUP_SPRITE(52, 255, 1, 20, 0xFF, 6, 0),
    LINEUP_SPRITE(58, 255, 1, 8, 0xFF, 6, 0),
    LINEUP_SPRITE(56, 255, 1, 8, 0xFF, 6, 0),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 6),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 5),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 4),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 3),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 2),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 1),
    LINEUP_SPRITE(57, 255, 0, 8, 2, 6, 0),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 6),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 5),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 4),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 3),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 2),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 1),
    LINEUP_SPRITE(59, 255, 1, 8, 2, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 3, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 4, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 5, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 6, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 7, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 8, 6, 0),
    LINEUP_SPRITE(55, 255, 0, 7, 9, 6, 0),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 6),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 5),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 4),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 3),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 2),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 1),
    LINEUP_SPRITE(53, 255, 0, 7, 2, 6, 0),
    LINEUP_SPRITE(49, 255, 1, 8, 0xFF, 6, 0),
    LINEUP_SPRITE(48, 255, 1, 7, 31, 6, 0),
    LINEUP_SPRITE(48, 255, 0, 7, 31, 6, 0),
    { 3 },
};

#undef LINEUP_SPRITE
#undef LINEUP_ORDER
#undef LINEUP_FILES
#undef LINEUP_MENU_LABELS

static inline BOOL isAnimDone(UnkTask0C50* task, s32 index, s32 value) {
    return !!SlotObjStopAtFrame(task, index, value);
}

// .text:0x00082E58 size:0x68
void PreGamePanelsShow(void) {
    if (lbl_803CBBCC->previousStep != 11 && g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
        fn_800B0A5C_insertQueue(MenuStepHeaderTaskInit, 0x3000);
    }
    fn_800B0A5C_insertQueue(PreGameSidesPanelInit, 0x3000);
}

// .text:0x00082DE8 size:0x70
void MenuStepHeaderTaskInit(void) {
    lbl_8034E9A0._4748 = lbl_803CC1B8;
    lbl_8034E9A0._48AF = 0;
    lbl_803C5EA4._37 = 0;
    lbl_803C5EA4._38 = 0;
    SlotTaskCreate(lbl_803CC1B8, lbl_2_data_2B4DC);
    ((UnkTask0C50*)lbl_803CC1B8)->_00 = MenuStepHeaderTask;
}

// .text:0x00082CF0 size:0xF8
void MenuStepHeaderTask(void) {
    UnkTask0C50* task = lbl_8034E9A0._4748;

    if (lbl_803C5EA4._36) {
        lbl_80371C30[task->_14]._00->_5C = 0;
        lbl_80371C30[task->_14 + 1]._00->_5C = 0x280000;
        lbl_80371C30[task->_14 + 2]._00->_64 = lbl_803C5EA4._38 + 0x123;
        lbl_80371C30[task->_14 + 3]._00->_64 = lbl_803C5EA4._37 + 0x123;
        lbl_80371C30[task->_14]._00->_68 = 1;
        lbl_80371C30[task->_14 + 1]._00->_68 = 4;
        lbl_803C5EA4._36 = 0;
    }
    if (lbl_8034E9A0._48AF) {
        lbl_8034E9A0._48AF = 0;
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x0008279C size:0x554
void PreGameSidesPanelInit(void) {
    UnkTask0C50* task = lbl_803CC1B8;
    BOOL flag;
    s8 off;
    s32 value;
    s32 a;
    s16 b;
    u8 c;
    s32 i;
    int j;

    lbl_8034E9A0._474C = task;
    SlotTaskCreate(task, lbl_2_data_2B59C);
    for (i = 0; i < 2; i++) {
        if (g_d_GameSettings._10 == 0 && i != 0) {
            if (g_d_GameSettings._10 == 0) {
                if (lbl_8034E9A0.ports[0] == 0) {
                    off = 1;
                } else {
                    off = 0;
                }
            }
            lbl_80371C30[0x7A + task->_14 + i]._00->_5C = off << 16;
            lbl_80371C30[0x18 + task->_14 + i]._00->_5C = (off + 4) << 16;
        } else {
            lbl_80371C30[0x7A + task->_14 + i]._00->_5C = lbl_8034E9A0.ports[i] << 16;
            flag = FALSE;
            if (g_d_GameSettings._10 == 0 && i != 0) {
                flag = TRUE;
            }
            if (flag) {
                if (lbl_8034E9A0.ports[i] == -1) {
                    value = (i != 0) + 4;
                } else {
                    value = lbl_8034E9A0.ports[i] + 4;
                }
            } else {
                value = lbl_8034E9A0.ports[i];
            }
            lbl_80371C30[0x18 + task->_14 + i]._00->_5C = value << 16;
        }
        lbl_80371C30[0x1A + task->_14 + i]._00->_54 &= ~2;
        lbl_80371C30[0xB2 + task->_14 + i]._00->_54 &= ~2;
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        lbl_80371C30[task->_14 + 0x98]._00->_54 &= ~2;
        a = b = starMissionCompletionTracker._441D;
        c = lbl_8034E9A0.chars[a / 9][a % 9].stats.CaptainStarHitPitch;
        SlotObjSetLayerCell(task, 0x89, 1, 3, lbl_2_data_2B3A4[c]);
        SlotObjSetLayerCell(task, 0x8B, 1, 3, lbl_2_data_2B3A4[c]);
        a = b = starMissionCompletionTracker.signedOpponentCaptain;
        c = lbl_8034E9A0.chars[a / 9][a % 9].stats.CaptainStarHitPitch;
        SlotObjSetLayerCell(task, 0x8A, 1, 3, lbl_2_data_2B3A4[c]);
        SlotObjSetLayerCell(task, 0x8C, 1, 3, lbl_2_data_2B3A4[c]);
    }
    for (j = 0; j < 10; j++) {
        lbl_80371C30[j + (0x6E + task->_14)]._00->_5C = 0;
        lbl_80371C30[j + (0x6E + task->_14)]._00->_68 = 0;
    }
    lbl_80371C30[task->_14 + 0x1C]._00->_54 &= ~2;
    lbl_80371C30[task->_14 + 0x1D]._00->_54 &= ~2;
    lbl_80371C30[task->_14 + 0x1E]._00->_54 &= ~2;
    lbl_80371C30[task->_14 + 0x1F]._00->_54 &= ~2;
    lbl_80371C30[task->_14 + 0x84]._00->_54 &= ~2;
    lbl_80371C30[task->_14 + 0xAE]._00->_54 &= ~2;
    lbl_80371C30[task->_14 + 0xAF]._00->_54 &= ~2;
    lbl_8034E9A0._48B2 = 0;
    lbl_8034E9A0._48B1 = 0;
    lbl_8034E9A0._4760 = 0;
    ((UnkTask0C50*)lbl_803CC1B8)->_00 = PreGameSidesPanelTask;
}

// .text:0x00081628 size:0x1174
void PreGameSidesPanelTask(void) {
    UnkTask0C50* task = lbl_8034E9A0._474C;
    s32 i;

    if (lbl_8034E9A0._48B2) {
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
    if (lbl_803C66B0.mode == 1) {
        for (i = 0; i < 2; i++) {
            switch (lbl_803C66B0.step[i]) {
            case 1:
                PreGameSidesPanelStepShow(task, i);
                PreGameSidesPanelWaitShown(task, i);
                break;
            case 2:
                PreGameSidesPanelStepHide(task, i);
                PreGameSidesPanelWaitHidden(task, i);
                break;
            case 3:
                PreGameSidesPanelStepShowVsIcons(task, i);
                PreGameSidesPanelWaitVsIcons(task, i);
                break;
            case 4:
                PreGameSidesPanelStepShowModels(task, i);
                break;
            case 5:
                PreGameSidesPanelStepSetOnePlayer(task, i);
                break;
            case 6:
                PreGameSidesPanelStepShowCards(task);
                break;
            case 7:
                PreGameSidesPanelStepHideCard(task, i);
                break;
            case 8:
                PreGameSidesPanelStepShowCaptainCard(task, i);
                break;
            }
            CharCardTeamUpdate(task, i);
            if (i != 0 && (lbl_80371C30[task->_14 + 6]._00->_5C >> 16) == 60) {
                lbl_80371C30[task->_14 + 7]._00->_68 = 1;
                lbl_80371C30[task->_14 + 9]._00->_68 = 1;
            }
        }
    } else if (lbl_803C66B0.mode == 2) {
        for (i = 0; i < 2; i++) {
            switch (lbl_803C66B0.step[i]) {
            case 9:
                PreGameSidesPanelIntro(task, i);
                break;
            case 10:
                fn_2_7AE3C(task, i);
                fn_2_7AC64(task, i);
                break;
            case 11:
                fn_2_7A9D8(task, i);
                fn_2_7A748(task, i);
                break;
            case 14:
                PreGameSidesPanelCursorMove(task, i);
                PreGameSidesPanelCursorMoveDone(task, i);
                break;
            case 15:
                PreGameSidesPanelStepPickPlayer(task, i);
                PreGameSidesPanelPickDone(task, i);
                break;
            case 16:
                PreGameSidesPanelRemovePick(task, i);
                PreGameSidesPanelRemovePickDone(task, i);
                break;
            case 12:
                PreGameSidesPanelShowCursorSlot(task, i);
                break;
            case 13:
                PreGameSidesPanelCardToggle(task, i);
                break;
            case 17:
                ShowPlayerPanelOnce(task, i);
                PreGameSidesPanelReadyDone(task, i);
                break;
            case 18:
                PreGameSidesPanelUnready(task, i);
                PreGameSidesPanelUnreadyDone(task, i);
                break;
            case 19:
                PreGameSidesPanelLeave(task, i);
                PreGameSidesPanelLeaveDone(task, i);
                break;
            case 20:
                PreGameSidesPanelRosterFull(task, i);
                PreGameSidesPanelRosterFullDone(task, i);
                break;
            case 21:
                PreGameSidesPanelBackToSlots(task, i);
                PreGameSidesPanelBackToSlotsDone(task, i);
                break;
            case 22:
                PreGameSidesPanelAutoFill(task, i);
                PreGameSidesPanelAutoFillDone(task, i);
                break;
            case 23:
                PreGameSidesPanelCursorToDoneButton(task, i);
                PreGameSidesPanelPhaseFinish(task, i);
                break;
            case 24:
                PreGameSidesPanelCursorToButtons(task, i);
                break;
            case 25:
                PreGameSidesPanelClearPicks(task, i);
                break;
            case 26:
                fn_2_78F78(task, i);
                break;
            case 27:
                fn_2_78AC0(task, i);
                break;
            case 28:
                PreGameSidesPanelMarkPlayer(task, i);
                break;
            case 29:
                PreGameSidesPanelSwapPlayers(task, i);
                break;
            }
            CharCardTeamUpdate(task, i);
        }
        if (i != 0 && (lbl_80371C30[task->_14 + 6]._00->_5C >> 16) == 60) {
            lbl_80371C30[task->_14 + 7]._00->_68 = 1;
            lbl_80371C30[task->_14 + 9]._00->_68 = 1;
        }
    }
    if (lbl_8034E9A0._48B1) {
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x00080F5C size:0x6CC
void PreGameSidesPanelStepShow(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14 + index]._00->_64 = 71;
        lbl_80371C30[2 + task->_14 + index]._00->_64 = 71;
        lbl_80371C30[4 + task->_14 + index]._00->_64 = 80;
        lbl_80371C30[task->_14 + index]._00->_5C = 0;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[task->_14 + index]._00->_68 = 1;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[4 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[4 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[task->_14 + 6]._00->_68 = 1;
        lbl_80371C30[task->_14 + 8]._00->_68 = 1;
        lbl_80371C30[0x12 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xC + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0x99 + task->_14 + index]._00->_64 = 121;
        if (index != 0 && lbl_2_bss_100B8._10[0] == 0 && g_d_GameSettings._10 == 0) {
            lbl_80371C30[0x80 + task->_14 + index]._00->_54 &= ~2;
            lbl_80371C30[0x7A + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0x97 + task->_14 + index]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0x84]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0x84]._00->_68 = 1;
        } else {
            if (g_d_GameSettings.GameModeSelected == 5) {
                lbl_80371C30[task->_14 + 0x84]._00->_54 &= ~2;
                lbl_80371C30[task->_14 + 0x98]._00->_54 &= ~2;
                lbl_80371C30[task->_14 + 0xAD]._00->_54 &= ~2;
            } else if (index != 0 && lbl_803C5EA4._05 != 0) {
                lbl_80371C30[task->_14 + index]._00->_64 = 71;
                lbl_80371C30[2 + task->_14 + index]._00->_64 = 71;
                lbl_80371C30[4 + task->_14 + index]._00->_64 = 80;
                lbl_80371C30[task->_14 + index]._00->_5C = 0x140000;
                lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x140000;
                lbl_80371C30[task->_14 + index]._00->_68 = 1;
                lbl_80371C30[2 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[4 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[task->_14 + 0x84]._00->_54 &= ~2;
                lbl_80371C30[0x97 + task->_14 + index]._00->_54 |= 2;
                lbl_80371C30[0x97 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x97 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x7A + task->_14 + index]._00->_5C = lbl_8034E9A0.ports[1] << 16;
                lbl_80371C30[task->_14 + 0x19]._00->_5C = lbl_8034E9A0.ports[1] << 16;
                lbl_80371C30[0x1A + task->_14 + index]._00->_54 |= 2;
                lbl_80371C30[0x1A + task->_14 + index]._00->_68 = 1;
                if (lbl_803C66B0.step[0] == 4 && lbl_803C66B0.rows[2].port[0] == 1) {
                    PadUnlock(0);
                    lbl_803C66B0.rows[2].port[0] = 2;
                }
            }
            CharCardSetVsIconsForTeam(task, index);
            lbl_80371C30[0x80 + task->_14 + index]._00->_54 |= 2;
            lbl_80371C30[0x80 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x80 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x85 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x87 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x85 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x87 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x8B + task->_14 + index]._00->_5C = 0x50000;
            lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x8B + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x78 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x78 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x7C + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x7C + task->_14 + index]._00->_68 = 1;
            ShowCharCardStats(task, index);
        }
        lbl_80371C30[0xAC + task->_14 + index]._00->_54 &= ~2;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x00080E0C size:0x150
void PreGameSidesPanelWaitShown(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n;
        s32 expected = 0;

        n = isAnimDone(task, index, 20);
        expected += 2;
        n += isAnimDone(task, index + 2, 20);
        if (index == 0 || lbl_2_bss_100B8._10[0] != 0 || g_d_GameSettings._10 != 0) {
            n += isAnimDone(task, index + 0x85, 10);
            n += isAnimDone(task, index + 0x87, 10);
            n += isAnimDone(task, index + 0x89, 5);
            expected += 4;
            n += isAnimDone(task, index + 0x8B, 10);
        }
        if (n == expected) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x00080C2C size:0x1E0
void PreGameSidesPanelStepHide(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        if (lbl_803C66B0.active[index]) {
            PadUnlock(index);
            lbl_803C66B0.step[index] = 2;
        }
        lbl_80371C30[task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[task->_14 + index]._00->_68 = 4;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[4 + task->_14 + index]._00->_5C = 0x1E0000;
        lbl_80371C30[4 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x80 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x78 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x7C + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x97 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0xAC + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[task->_14 + 0x84]._00->_54 &= ~2;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x00080B5C size:0xD0
void PreGameSidesPanelWaitHidden(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, index, 0);

        n += isAnimDone(task, index + 2, 0);
        n += isAnimDone(task, index + 0x89, 10);
        if (n == 3) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

static inline void initLineupIcons(UnkTask0C50* task, u8 icon1, u8 icon2) {
    lbl_80371C30[task->_14 + 0x82]._00->_5C = lbl_2_data_2B3A4[icon1] << 16;
    SlotObjSetLayerCell(task, 0x89, 1, 3, lbl_2_data_2B3A4[icon1]);
    SlotObjSetLayerCell(task, 0x8B, 1, 3, lbl_2_data_2B3A4[icon2]);
    lbl_80371C30[task->_14 + 0x7E]._00->_5C = lbl_2_data_2B3A4[icon1] << 16;
    lbl_80371C30[task->_14 + 0x80]._00->_5C = 0;
    lbl_80371C30[task->_14 + 0x89]._00->_5C = 0;
    lbl_80371C30[task->_14 + 0x8B]._00->_5C = 0xA0000;
    lbl_80371C30[task->_14 + 0x78]._00->_5C = 0;
    lbl_80371C30[task->_14 + 0x7C]._00->_5C = 0;
    lbl_80371C30[task->_14 + 0x80]._00->_68 = 1;
    lbl_80371C30[task->_14 + 0x89]._00->_68 = 1;
    lbl_80371C30[task->_14 + 0x8B]._00->_68 = 4;
    lbl_80371C30[task->_14 + 0x78]._00->_68 = 1;
    lbl_80371C30[task->_14 + 0x7C]._00->_68 = 1;
}

static inline void initSelectedLineupIcons(UnkTask0C50* task, const s32* selection) {
    s32 slot1 = lbl_800FE930[lbl_80361B20._F4][selection[0]];
    s32 slot2 = lbl_800FE930[lbl_80361B20._F4][lbl_803C6724._00[0]];
    u8 icon1 = lbl_8034E9A0.chars[slot1 / 9][slot1 % 9].stats.CaptainStarHitPitch;
    u8 icon2 = lbl_8034E9A0.chars[slot2 / 9][slot2 % 9].stats.CaptainStarHitPitch;

    initLineupIcons(task, icon1, icon2);
}

// .text:0x000808D8 size:0x284
void PreGameSidesPanelStepShowVsIcons(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        const s32* selection = lbl_2_bss_F410._10;

        if (g_d_GameSettings.GameModeSelected != 5) {
            CharCardSetVsIconsForTeam(task, index);
        } else {
            initSelectedLineupIcons(task, selection);
        }
        ShowCharCardStats(task, index);
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0008082C size:0xAC
void PreGameSidesPanelWaitVsIcons(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, index + 0x89, 5);

        n += isAnimDone(task, index + 0x8B, 10);
        if (n == 2) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x000805DC size:0x250
void PreGameSidesPanelStepShowModels(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        u8 off;

        lbl_80371C30[task->_14 + 0x81]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x84]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x84]._00->_68 = 1;
        lbl_80371C30[task->_14 + 0x98]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x86]._00->_5C = 0xA0000;
        lbl_80371C30[task->_14 + 0x86]._00->_68 = 4;
        lbl_80371C30[task->_14 + 0x8A]._00->_5C = 0x50000;
        lbl_80371C30[task->_14 + 0x8A]._00->_68 = 4;
        lbl_80371C30[task->_14 + 0x79]._00->_5C = 0x140000;
        lbl_80371C30[task->_14 + 0x79]._00->_68 = 4;
        lbl_80371C30[task->_14 + 0x7D]._00->_5C = 0x140000;
        lbl_80371C30[task->_14 + 0x7D]._00->_68 = 4;
        off = lbl_8034E9A0.ports[0] == 0;
        lbl_80371C30[task->_14 + 0x7B]._00->_5C = off << 16;
        lbl_80371C30[task->_14 + 0x19]._00->_5C = (off + 4) << 16;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n = isAnimDone(task, 0x86, 0);

        n += isAnimDone(task, 0x8A, 0);
        if (n == 2) {
            if (g_d_GameSettings._10 == 1 && lbl_2_bss_100B8._10[0] == 0) {
                MenuModelSetEnabled(1, 0);
            }
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
            g_d_GameSettings._10 = 0;
        }
    }
}

// .text:0x00080500 size:0xDC
void PreGameSidesPanelStepSetOnePlayer(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        u8 off = lbl_8034E9A0.ports[0] == 0;

        lbl_80371C30[task->_14 + 0x7B]._00->_5C = off << 16;
        lbl_80371C30[task->_14 + 0x19]._00->_5C = (off + 4) << 16;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        PadUnlock(index);
        lbl_803C66B0.rows[2].port[index] = 2;
        g_d_GameSettings._10 = 0;
    }
}

// .text:0x000802EC size:0x214
void PreGameSidesPanelStepShowCards(UnkTask0C50* task) {
    if (lbl_803C66B0.rows[2].port[1] == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14 + 0x81]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x81]._00->_5C = 0;
        lbl_80371C30[task->_14 + 0x81]._00->_68 = 1;
        lbl_80371C30[task->_14 + 0x84]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x84]._00->_68 = 0;
        lbl_80371C30[task->_14 + 0x7D]._00->_5C = 0;
        lbl_80371C30[task->_14 + 0x7D]._00->_68 = 1;
        lbl_80371C30[task->_14 + 0x98]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x86]._00->_5C = 0;
        lbl_80371C30[task->_14 + 0x86]._00->_68 = 1;
        lbl_80371C30[task->_14 + 0x8A]._00->_5C = 0;
        lbl_80371C30[task->_14 + 0x8A]._00->_68 = 1;
        CharCardSetVsIconsForTeam(task, 1);
        ShowCharCardStats(task, 1);
        fn_800626EC(1);
        lbl_803C66B0.rows[2].port[1] = 1;
    }
    if (lbl_803C66B0.rows[2].port[1] == 1) {
        s32 n = isAnimDone(task, 0x81, 20);

        n += isAnimDone(task, 0x7D, 20);
        n += isAnimDone(task, 0x86, 10);
        n += isAnimDone(task, 0x8A, 5);
        if (n == 4) {
            PadUnlock(1);
            lbl_803C66B0.rows[2].port[1] = 2;
        }
    }
}

// .text:0x000800B0 size:0x23C
void PreGameSidesPanelStepHideCard(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[task->_14 + index]._00->_68 = 1;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x80 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x80 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x78 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x78 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x7C + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x7C + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x97 + task->_14 + index]._00->_64 = 0x77;
        lbl_80371C30[0x97 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x97 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xB0 + task->_14 + index]._00->_54 &= ~2;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n = isAnimDone(task, index, 30);

        n += isAnimDone(task, index + 2, 30);
        if (n == 2) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007FAFC size:0x5B4
void PreGameSidesPanelStepShowCaptainCard(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s32 a;
        u8 d;
        s32 b;
        u8 c;

        lbl_80371C30[task->_14 + index]._00->_5C = 0x1E0000;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x1E0000;
        lbl_80371C30[task->_14 + index]._00->_68 = 4;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[4 + task->_14 + index]._00->_64 = 0x50;
        lbl_80371C30[4 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[4 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x85 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x85 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x82 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0x7A + task->_14 + index]._00->_54 |= 2;
        if (g_d_GameSettings._10 == 0 && index != 0) {
            if (lbl_8034E9A0.ports[0] == 0) {
                lbl_80371C30[0x7A + task->_14 + index]._00->_5C = 0x10000;
            } else {
                lbl_80371C30[0x7A + task->_14 + index]._00->_5C = 0;
            }
        } else {
            lbl_80371C30[0x7A + task->_14 + index]._00->_5C = lbl_8034E9A0.ports[index] << 16;
        }
        if (g_d_GameSettings.GameModeSelected != 5) {
            a = lbl_800FE5D4[lbl_2_bss_F410._10[index]];
            b = lbl_800FE5D4[lbl_803C6724._00[index]];
        } else if (index != 0) {
            a = b = starMissionCompletionTracker.signedOpponentCaptain;
        } else {
            a = b = starMissionCompletionTracker._441D;
        }
        c = lbl_8034E9A0.chars[a / 9][a % 9].stats.CaptainStarHitPitch;
        d = lbl_8034E9A0.chars[b / 9][b % 9].stats.CaptainStarHitPitch;
        lbl_80371C30[0x82 + task->_14 + index]._00->_5C = lbl_2_data_2B3A4[c] << 16;
        lbl_80371C30[0x7E + task->_14 + index]._00->_5C = lbl_2_data_2B3A4[c] << 16;
        SlotObjSetLayerCell(task, index + 0x89, 1, 3, lbl_2_data_2B3A4[c]);
        SlotObjSetLayerCell(task, index + 0x8B, 1, 3, lbl_2_data_2B3A4[d]);
        lbl_80371C30[0x80 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x80 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x78 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x78 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x7C + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x7C + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x97 + task->_14 + index]._00->_64 = 0x78;
        lbl_80371C30[0x97 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x97 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x99 + task->_14 + index]._00->_64 = 0x79;
        ShowCharCardStats(task, index);
        lbl_80371C30[0xAC + task->_14 + index]._00->_68 = 4;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n = isAnimDone(task, index, 20);

        n += isAnimDone(task, index + 2, 20);
        n += isAnimDone(task, index + 0x85, 10);
        n += isAnimDone(task, index + 0x89, 5);
        if (n == 4) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007F8BC size:0x240
void PreGameSidesPanelStepPickPlayer(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s8 sel = lbl_2_bss_F468._00[index];
        s8 found;
        s32 value;
        s32 i;

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                found = i;
                break;
            }
        }
        value = lbl_803C6724.character[index][found];
        // Written out, this keeps PreGameSidesPanelStepPickPlayer out of PreGameSidesPanelTask, which calls it in the target.
        lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_54 =
            lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_54 | 2;
        lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_5C = 0;
        lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_68 = 1;
        lbl_80371C30[0x58 + task->_14 + sel + index * 9]._00->_5C = value << 16;
        SetTeamStarRating(task, index);
        ShowCharCardStats(task, index);
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007F714 size:0x1A8
void PreGameSidesPanelPickDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s8 sel = lbl_2_bss_F468._00[index];
        BOOL done;
        s32 i;

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                break;
            }
        }
        done = isAnimDone(task, 0x34 + sel + index * 9, 10);
        if (CharCardTeamStarsAnimDone(task, index) && done == TRUE) {
            PadUnlock(index);
            TeamRosterCheckPicksComplete(index);
        }
    }
}

// .text:0x0007F2BC size:0x458
void PreGameSidesPanelRemovePick(UnkTask0C50* task, s32 index) {
    s32 foundPrev;
    s32 sel;
    s32 prev;
    s32 i;
    s32 foundSel;

    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        sel = lbl_2_bss_F468._00[index];
        prev = lbl_2_bss_F468._00[index + 2];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                foundSel = i;
            }
            if (lbl_803C6724.position[index][i] == prev) {
                foundPrev = i;
            }
        }
        if (sel != 9 && sel != 10) {
            if (lbl_803C6724.character[index][foundSel] != -1 && lbl_803C6724.character[index][foundSel] != 0x36) {
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_5C = 0;
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_68 = 1;
            }
            lbl_80371C30[0x46 + task->_14 + sel + index * 9]._00->_5C = 0;
            lbl_80371C30[0x46 + task->_14 + sel + index * 9]._00->_68 = 1;
            lbl_80371C30[0x22 + task->_14 + sel + index * 9]._00->_54 |= 2;
        }
        if (prev != 9 && prev != 10) {
            if (lbl_2_bss_F468._00[index + 2] != lbl_2_bss_F468._00[index]) {
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_5C = 0xF0000;
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 4;
                if (lbl_8034E9A0.captains[index] == lbl_803C6724.character[index][foundPrev]) {
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 1;
                } else {
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 4;
                }
            }
            lbl_80371C30[0x22 + task->_14 + prev + index * 9]._00->_54 &= ~2;
        }
        SetTeamStarRating(task, index);
        ShowCharCardStats(task, index);
        if (lbl_80371C30[0x93 + task->_14 + index]._00->_5C >> 16 == 10 &&
            lbl_8034E9A0.captains[index] != lbl_803C6724.character[index][foundPrev])
        {
            lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 4;
            lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 4;
        } else if (lbl_80371C30[0x8F + task->_14 + index]._00->_5C >> 16 == 10 && sel == 10) {
            lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 4;
        }
        if (sel == prev) {
            lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_68 = 4;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007F030 size:0x28C
void PreGameSidesPanelRemovePickDone(UnkTask0C50* task, s32 index) {
    s32 n;
    s32 expected;
    s32 i;
    s32 sel;
    s32 prev;
    s32 foundPrev;
    s32 foundSel;

    sel = lbl_2_bss_F468._00[index];
    prev = lbl_2_bss_F468._00[index + 2];
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        n = 0;
        expected = 0;
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                foundSel = i;
            }
            if (lbl_803C6724.position[index][i] == prev) {
                foundPrev = i;
            }
        }
        if (sel == prev) {
            expected++;
            n += isAnimDone(task, 0x34 + sel + index * 9, 0);
        } else if (lbl_803C6724.character[index][foundSel] != -1 && lbl_803C6724.character[index][foundSel] != 0x36) {
            expected++;
            n += isAnimDone(task, 0x34 + sel + index * 9, 10);
        }
        if (lbl_8034E9A0.captains[index] == lbl_803C6724.character[index][foundPrev]) {
            expected++;
            n += isAnimDone(task, 0x34 + prev + index * 9, 20);
        }
        if (CharCardTeamStarsAnimDone(task, index) && n == expected) {
            if (sel == prev) {
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_54 &= ~2;
            }
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007EF68 size:0xC8
void PreGameSidesPanelShowCursorSlot(UnkTask0C50* task, s32 index) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (i == lbl_2_bss_F468._00[index]) {
            lbl_80371C30[0x22 + task->_14 + i + index * 9]._00->_54 |= 2;
        }
    }
}

// .text:0x0007EE7C size:0xEC
void PreGameSidesPanelCardToggle(UnkTask0C50* task, s32 index) {
    s32 sel = lbl_2_bss_F468._00[index];

    if (lbl_2_bss_F468._41[index]) {
        lbl_80371C30[0x22 + task->_14 + sel + index * 9]._00->_54 &= ~2;
    } else {
        lbl_80371C30[0x22 + task->_14 + sel + index * 9]._00->_54 |= 2;
    }
    ShowCharCardStats(task, index);
    lbl_803C66B0.step[index] = 0;
    if (lbl_2_bss_F468._59[index]) {
        RequestMovie(index, 0x1A);
    }
}

// .text:0x0007E974 size:0x508
void ShowPlayerPanelOnce(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s8 off;
        s32 i;

        lbl_80371C30[0xC + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0x12 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xC + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xC + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xE + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xE + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x10 + task->_14 + index]._00->_5C = lbl_8034E9A0.logos[index] << 16;
        lbl_80371C30[0x12 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x12 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x14 + task->_14 + index]._00->_5C = lbl_8034E9A0.logos[index] << 16;
        lbl_80371C30[0xB6 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x8F + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0x50000;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x97 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0xAC + task->_14 + index]._00->_68 = 4;
        if (g_d_GameSettings._10 == 0) {
            if (lbl_8034E9A0.ports[0] == 0) {
                off = 1;
            } else {
                off = 0;
            }
            if (lbl_2_bss_F468._37[1]) {
                lbl_80371C30[task->_14 + 0x98]._00->_68 = 4;
            }
        }
        if (g_d_GameSettings._10 == 0 && lbl_2_bss_F468._37[0] && index == 0) {
            for (i = 0; i < 9; i++) {
                lbl_80371C30[0x4F + task->_14 + i]._00->_54 |= 2;
                lbl_80371C30[0x4F + task->_14 + i]._00->_64 = off + 0x11;
                lbl_80371C30[0x4F + task->_14 + i]._00->_5C = 0;
                lbl_80371C30[0x4F + task->_14 + i]._00->_68 = 0;
            }
            lbl_80371C30[0x8F + task->_14 + off]._00->_68 = 1;
            lbl_80371C30[0x91 + task->_14 + off]._00->_5C = 0;
            lbl_80371C30[0x91 + task->_14 + off]._00->_68 = 1;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007E860 size:0x114
void PreGameSidesPanelReadyDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, index + 0xC, 10);

        n += isAnimDone(task, index + 0xE, 14);
        n += isAnimDone(task, index + 0x12, 10);
        n += isAnimDone(task, index + 0x1C, 20);
        n += isAnimDone(task, index + 0x6A, 30);
        if (n == 5) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007E380 size:0x4E0
void PreGameSidesPanelUnready(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[0xC + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0x12 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xC + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0xE + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x12 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x12 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0xB6 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0x1E0000;
        lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x8F + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x97 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xAC + task->_14 + index]._00->_68 = 1;
        if (g_d_GameSettings._10 == 0 && index == 0) {
            s8 id;
            s32 i;

            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.character[1][i] == lbl_8034E9A0.captains[1]) {
                    id = lbl_803C6724.position[1][i];
                }
            }
            for (i = 0; i < 9; i++) {
                if (index == 0) {
                    if (i != id) {
                        lbl_80371C30[0x4F + task->_14 + i]._00->_54 &= ~2;
                    } else {
                        lbl_80371C30[0x3D + task->_14 + id]._00->_68 = 1;
                        lbl_80371C30[0x4F + task->_14 + id]._00->_68 = 4;
                        lbl_80371C30[0x4F + task->_14 + id]._00->_54 |= 2;
                    }
                }
                lbl_80371C30[0x22 + task->_14 + i + 9]._00->_54 &= ~2;
            }
            lbl_80371C30[task->_14 + 0x94]._00->_68 = 4;
            lbl_80371C30[task->_14 + 0x96]._00->_68 = 4;
            lbl_80371C30[task->_14 + 0x90]._00->_68 = 4;
            lbl_80371C30[task->_14 + 0x92]._00->_68 = 4;
            lbl_80371C30[task->_14 + 0x98]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0xAD]._00->_54 &= ~2;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007E194 size:0x1EC
void PreGameSidesPanelUnreadyDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n;
        s32 expected = 2;
        s8 id;
        s32 i;

        n = isAnimDone(task, index + 0x1C, 10);
        n += isAnimDone(task, index + 0x6A, 10);
        expected++;
        n += isAnimDone(task, index + 0x89, 5);
        if (g_d_GameSettings._10 == 0 && index == 0) {
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.character[1][i] == lbl_8034E9A0.captains[1]) {
                    id = lbl_803C6724.position[1][i];
                }
            }
            expected++;
            n += isAnimDone(task, id + 0x3D, 20);
        }
        if (n == expected) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007DAB8 size:0x6DC
void PreGameSidesPanelCursorMove(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s32 sel;
        s32 i;
        s32 foundSel;
        s32 foundPrev;
        s32 prev;

        prev = lbl_2_bss_F468._00[index + 2];
        sel = lbl_2_bss_F468._00[index];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                foundSel = i;
            }
            if (lbl_803C6724.position[index][i] == prev) {
                foundPrev = i;
            }
        }
        if (prev != 9 && prev != 10 && prev < 9) {
            if (prev != lbl_2_bss_F468._61[index]) {
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_5C = 0xF0000;
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 4;
                if (lbl_803C6724.character[index][foundPrev] != -1 && lbl_803C6724.character[index][foundPrev] != 0x36) {
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_5C = 0xA0000;
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 1;
                }
            }
            lbl_80371C30[0x22 + task->_14 + prev + index * 9]._00->_54 &= ~2;
        }
        if (sel != 9 && sel != 10 && sel < 9 && sel != lbl_2_bss_F468._61[index]) {
            lbl_80371C30[0x46 + task->_14 + sel + index * 9]._00->_5C = 0;
            lbl_80371C30[0x46 + task->_14 + sel + index * 9]._00->_68 = 1;
            if (lbl_803C6724.character[index][foundSel] != -1 && lbl_803C6724.character[index][foundSel] != 0x36) {
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_5C = 0x140000;
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_68 = 4;
            }
            if (lbl_2_bss_F468._41[index] == 0) {
                lbl_80371C30[0x22 + task->_14 + sel + index * 9]._00->_54 |= 2;
                lbl_80371C30[0x22 + task->_14 + sel + index * 9]._00->_68 = 1;
            }
        }
        ShowCharCardStats(task, index);
        if (sel == 9) {
            lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
        } else if (sel == 10) {
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 1;
        } else {
            if ((lbl_80371C30[0x95 + task->_14 + index]._00->_5C >> 16) > 10) {
                lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0xA0000;
                lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 4;
            }
            if ((lbl_80371C30[0x91 + task->_14 + index]._00->_5C >> 16) > 10 || prev == 10) {
                lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0xA0000;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 4;
            }
        }
        if (lbl_2_bss_F468._5F[index]) {
            if (prev == lbl_2_bss_F468._61[index] || sel == lbl_2_bss_F468._61[index]) {
                s32 found;

                for (i = 0; i < 9; i++) {
                    if (lbl_803C6724.position[index][i] == lbl_2_bss_F468._61[index]) {
                        found = i;
                    }
                }
                // The target stores the byte back unchanged.
                lbl_2_bss_F468._61[index] = lbl_2_bss_F468._61[index];
                if (lbl_803C6724.character[index][found] != -1 && lbl_803C6724.character[index][found] != 0x36) {
                    lbl_80371C30[0x34 + task->_14 + lbl_2_bss_F468._61[index] + index * 9]._00->_5C = 0xA0000;
                    lbl_80371C30[0x34 + task->_14 + lbl_2_bss_F468._61[index] + index * 9]._00->_68 = 0;
                }
                lbl_80371C30[0x46 + task->_14 + lbl_2_bss_F468._61[index] + index * 9]._00->_5C = 0xF0000;
                lbl_80371C30[0x46 + task->_14 + lbl_2_bss_F468._61[index] + index * 9]._00->_68 = 0;
                if (sel == lbl_2_bss_F468._61[index]) {
                    lbl_80371C30[0x22 + task->_14 + lbl_2_bss_F468._61[index] + index * 9]._00->_54 |= 2;
                }
            } else {
                lbl_80371C30[0x22 + task->_14 + lbl_2_bss_F468._61[index] + index * 9]._00->_54 &= ~2;
            }
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007D85C size:0x25C
void PreGameSidesPanelCursorMoveDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n;
        s32 expected;
        s32 i;
        s32 foundSel;
        s32 prev;
        s32 sel;
        s32 foundPrev;

        n = 0;
        expected = 0;
        sel = lbl_2_bss_F468._00[index];
        prev = lbl_2_bss_F468._00[index + 2];

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                foundSel = i;
            }
            if (lbl_803C6724.position[index][i] == prev) {
                foundPrev = i;
            }
        }
        if (prev != 9 && prev != 10 && prev < 9 && lbl_803C6724.character[index][foundPrev] != -1 &&
            lbl_803C6724.character[index][foundPrev] != 0x36 && prev != lbl_2_bss_F468._61[index] && prev != sel)
        {
            expected++;
            n += isAnimDone(task, 0x34 + prev + index * 9, 20);
        }
        if (sel != 9 && sel != 10 && sel < 9 && lbl_803C6724.character[index][foundSel] != -1 &&
            lbl_803C6724.character[index][foundSel] != 0x36 && sel != lbl_2_bss_F468._61[index])
        {
            expected++;
            n += isAnimDone(task, 0x34 + sel + index * 9, 10);
        }
        if (n == expected) {
            lbl_2_bss_F468._00[index + 2] = lbl_2_bss_F468._00[index];
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
            if (lbl_2_bss_F468._63[index]) {
                lbl_2_bss_F468._63[index] = 0;
                RequestMovie(index, 0x1A);
            }
        }
    }
}

// .text:0x0007BFF8 size:0x1864
void PreGameSidesPanelIntro(UnkTask0C50* task, s32 index) {
    s32 a;
    s32 b;
    u8 c;
    u8 d;
    s32 i;
    s32 off;
    u8 found;
    u8 slot;
    s32 p93;
    s32 p95;
    s32 a95;
    s32 p8F;
    s32 a8F;
    s32 p91;
    s32 a93;
    s32 a91;

    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        if (g_d_GameSettings.GameModeSelected != 5) {
            a = lbl_800FE5D4[lbl_2_bss_F410._10[index]];
            b = lbl_800FE5D4[lbl_803C6724._00[index]];
        } else if (index != 0) {
            a = b = starMissionCompletionTracker.signedOpponentCaptain;
        } else {
            a = b = starMissionCompletionTracker._441D;
        }
        c = lbl_8034E9A0.chars[a / 9][a % 9].stats.CaptainStarHitPitch;
        d = lbl_8034E9A0.chars[b / 9][b % 9].stats.CaptainStarHitPitch;
        lbl_80371C30[0x82 + task->_14 + index]._00->_5C = lbl_2_data_2B3A4[c] << 16;
        lbl_80371C30[0x7E + task->_14 + index]._00->_5C = lbl_2_data_2B3A4[c] << 16;
        SlotObjSetLayerCell(task, index + 0x89, 1, 3, lbl_2_data_2B3A4[c]);
        SlotObjSetLayerCell(task, index + 0x8B, 1, 3, lbl_2_data_2B3A4[d]);
        lbl_80371C30[task->_14 + 6]._00->_68 = 1;
        lbl_80371C30[task->_14 + 8]._00->_68 = 1;
        lbl_80371C30[0x1A + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0x1A + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x85 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x85 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x82 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0x7A + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0x82 + task->_14 + index]._00->_5C = lbl_80108ED0[lbl_8034E9A0.captains[1]] << 16;
        lbl_80371C30[0x7E + task->_14 + index]._00->_5C = lbl_2_bss_F410._10[index] << 16;
        lbl_80371C30[0x7A + task->_14 + index]._00->_5C = lbl_8034E9A0.ports[1] << 16;
        lbl_80371C30[task->_14 + 0x84]._00->_54 &= ~2;
        lbl_80371C30[0x97 + task->_14 + index]._00->_64 = 0x77;
        lbl_80371C30[0x97 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x97 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xB0 + task->_14 + index]._00->_54 &= ~2;
        for (i = 0; i < 9; i++) {
            lbl_80371C30[0x22 + task->_14 + i + index * 9]._00->_54 &= ~2;
        }
        lbl_80371C30[task->_14 + index]._00->_64 = 0x48;
        lbl_80371C30[2 + task->_14 + index]._00->_64 = 0x48;
        lbl_80371C30[4 + task->_14 + index]._00->_64 = 0x51;
        lbl_80371C30[task->_14 + index]._00->_5C = 0x280000;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x280000;
        lbl_80371C30[4 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[task->_14 + index]._00->_68 = 4;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[4 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x10 + task->_14 + index]._00->_5C = lbl_8034E9A0.logos[index] << 16;
        lbl_80371C30[0x14 + task->_14 + index]._00->_5C = lbl_8034E9A0.logos[index] << 16;
        lbl_80371C30[task->_14 + 0x1C]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x1D]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x1E]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x1F]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x78]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x79]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x7C]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x7D]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x80]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x81]._00->_54 &= ~2;
        if (g_d_GameSettings.GameModeSelected != 5) {
            lbl_80371C30[4 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[4 + task->_14 + index]._00->_68 = 1;
            if (g_d_GameSettings._10 == 0 && index == 0) {
                lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xC + task->_14 + index]._00->_5C = 0x140000;
                lbl_80371C30[0xC + task->_14 + index]._00->_68 = 4;
                lbl_80371C30[0xE + task->_14 + index]._00->_5C = 0x180000;
                lbl_80371C30[0xE + task->_14 + index]._00->_68 = 4;
                lbl_80371C30[0x12 + task->_14 + index]._00->_5C = 0x140000;
                lbl_80371C30[0x12 + task->_14 + index]._00->_68 = 4;
            } else {
                lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x97 + task->_14 + index]._00->_54 &= ~2;
                lbl_80371C30[0xC + task->_14 + index]._00->_54 |= 2;
                lbl_80371C30[0x12 + task->_14 + index]._00->_54 |= 2;
                lbl_80371C30[0xC + task->_14 + index]._00->_5C = 0x140000;
                lbl_80371C30[0xC + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0xE + task->_14 + index]._00->_5C = 0x180000;
                lbl_80371C30[0xE + task->_14 + index]._00->_68 = 4;
                lbl_80371C30[0x12 + task->_14 + index]._00->_5C = 0x140000;
                lbl_80371C30[0x12 + task->_14 + index]._00->_68 = 1;
            }
            lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724.character[index][i] == lbl_8034E9A0.captains[index]) {
                    found = lbl_803C6724.position[index][i];
                }
            }
            // The target stores the word back unchanged.
            lbl_8034E9A0.captains[index] = lbl_8034E9A0.captains[index];
            for (i = 0; i < 9; i++) {
                if (g_d_GameSettings._10 == 0 && lbl_2_bss_F468._37[index] == 0 && index == 1) {
                    if (i == found) {
                        off = lbl_8034E9A0.ports[0] == 0;
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_64 = off + 17;
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 |= 2;
                    } else {
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 &= ~2;
                    }
                } else {
                    if (g_d_GameSettings._10 == 0) {
                        if (lbl_8034E9A0.ports[0] == 0) {
                            off = 1;
                        } else {
                            off = 0;
                        }
                    }
                    if (g_d_GameSettings._10 == 0 && index != 0) {
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_64 = off + 17;
                    } else {
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_64 = lbl_8034E9A0.ports[index] + 17;
                    }
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_5C = 0;
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_68 = 0;
                }
                if (lbl_803C6724.character[index][i] != -1) {
                    lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_54 |= 2;
                    if (i == lbl_2_bss_F468._00[index]) {
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_5C = 0xA0000;
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_68 = 0;
                    } else {
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_5C = 0x140000;
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_68 = 0;
                    }
                    slot = lbl_803C6724.position[index][i];
                    lbl_80371C30[0x58 + task->_14 + slot + index * 9]._00->_5C = lbl_803C6724.character[index][i] << 16;
                    lbl_80371C30[0x58 + task->_14 + slot + index * 9]._00->_68 = 0;
                } else {
                    lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_54 &= ~2;
                }
            }
            SetTeamStarRating(task, index);
            if (g_d_GameSettings._10 != 0 || index == 0) {
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 0;
            }
            lbl_80371C30[task->_14 + 0xAE]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0xAF]._00->_54 |= 2;
        } else {
            lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
            if (g_d_GameSettings._10 == 0) {
                if (lbl_8034E9A0.ports[0] == 0) {
                    off = 1;
                } else {
                    off = 0;
                }
            }
            for (i = 0; i < 9; i++) {
                if (index != 0) {
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_64 = off + 17;
                } else {
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_64 = lbl_8034E9A0.ports[index] + 17;
                }
                lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_5C = 0;
                if (i == lbl_2_bss_F468._00[index]) {
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_68 = 1;
                } else {
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_68 = 0;
                }
                if (lbl_803C6724.character[index][i] != -1) {
                    lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_54 |= 2;
                    if (i == lbl_2_bss_F468._00[index]) {
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_5C = 0xA0000;
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_68 = 0;
                    } else {
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_5C = 0x140000;
                        lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_68 = 0;
                    }
                    slot = lbl_803C6724.position[index][i];
                    lbl_80371C30[0x58 + task->_14 + slot + index * 9]._00->_5C = lbl_803C6724.character[index][i] << 16;
                    lbl_80371C30[0x58 + task->_14 + slot + index * 9]._00->_68 = 0;
                } else {
                    lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_54 &= ~2;
                }
            }
            SetTeamStarRating(task, index);
            lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
        }
        if (lbl_803CBBCC->previousStep == 11) {
            if (g_d_GameSettings.GameModeSelected != 5) {
                if (index == 0 && g_d_GameSettings._10 == 0) {
                    p93 = 0;
                    p95 = 0;
                    a93 = 0;
                    a95 = 0;
                    p8F = 0;
                    p91 = 0;
                    a8F = 0;
                    a91 = 0;
                } else {
                    p93 = 0;
                    p95 = 0;
                    a93 = 1;
                    a95 = 1;
                    p8F = 0;
                    p91 = 0;
                    a8F = 1;
                    a91 = 0;
                }
                lbl_80371C30[0x93 + task->_14 + index]._00->_5C = p93 << 16;
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = a93;
                lbl_80371C30[0x95 + task->_14 + index]._00->_5C = p95 << 16;
                lbl_80371C30[0x95 + task->_14 + index]._00->_68 = a95;
                lbl_80371C30[0x8F + task->_14 + index]._00->_5C = p8F << 16;
                lbl_80371C30[0x8F + task->_14 + index]._00->_68 = a8F;
                lbl_80371C30[0x91 + task->_14 + index]._00->_5C = p91 << 16;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = a91;
            } else {
                if (index == 1) {
                    lbl_80371C30[0x93 + task->_14 + index]._00->_54 &= ~2;
                } else {
                    lbl_80371C30[0x93 + task->_14 + index]._00->_54 |= 2;
                    lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
                    lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
                    lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
                    lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
                }
                lbl_80371C30[0x8F + task->_14 + index]._00->_54 &= ~2;
            }
        }
        if (lbl_2_bss_F468._3F[0] && lbl_2_bss_F468._37[0] && index == 0 && g_d_GameSettings.GameModeSelected == 5) {
            if (g_d_GameSettings.GameModeSelected != 5 || index == 0) {
                lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
            }
            if (g_d_GameSettings.GameModeSelected == 5) {
                lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 0;
            }
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n;
        s32 expected = 0;

        if (g_d_GameSettings.GameModeSelected != 5) {
            n = isAnimDone(task, index, 20);
            expected += 2;
            n += isAnimDone(task, index + 2, 20);
            if (g_d_GameSettings._10 == 0 && index == 0) {
                n += isAnimDone(task, index + 0x6A, 30);
                n += isAnimDone(task, index + 0xC, 10);
                n += isAnimDone(task, index + 0xE, 14);
                expected += 4;
                n += isAnimDone(task, index + 0x12, 10);
            } else {
                n += isAnimDone(task, index + 0x1C, 10);
                n += isAnimDone(task, index + 0x6A, 10);
                n += isAnimDone(task, index + 0xC, 30);
                n += isAnimDone(task, index + 0xE, 14);
                n += isAnimDone(task, index + 0x12, 30);
                expected += 6;
                n += isAnimDone(task, index + 0x89, 5);
            }
        } else {
            n = isAnimDone(task, index, 20);
            expected += 2;
            n += isAnimDone(task, index + 2, 20);
            n += isAnimDone(task, index + 0x1C, 10);
            n += isAnimDone(task, index + 0x6A, 10);
            expected += 3;
            n += isAnimDone(task, index + 0x89, 5);
        }
        expected++;
        n += isAnimDone(task, index + 0x85, 10);
        if (CharCardTeamStarsAnimDone(task, index) && n == expected) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007AE3C size:0x11BC
void fn_2_7AE3C(UnkTask0C50* task, s32 index) {
    s32 i;
    s8 found;
    s8 id;
    s32 off;

    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14 + 6]._00->_68 = 1;
        lbl_80371C30[task->_14 + 8]._00->_68 = 1;
        lbl_80371C30[task->_14 + 0x1C]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x1D]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x1E]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x1F]._00->_54 |= 2;
        lbl_80371C30[task->_14 + 0x78]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x79]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x7C]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x7D]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x80]._00->_54 &= ~2;
        lbl_80371C30[task->_14 + 0x81]._00->_54 &= ~2;
        lbl_80371C30[0x97 + task->_14 + index]._00->_64 = 0x77;
        lbl_80371C30[0x99 + task->_14 + index]._00->_64 = 0x76;
        for (i = 0; i < 9; i++) {
            lbl_80371C30[0x22 + task->_14 + i + index * 9]._00->_54 &= ~2;
        }
        lbl_80371C30[task->_14 + index]._00->_64 = 0x48;
        lbl_80371C30[2 + task->_14 + index]._00->_64 = 0x48;
        lbl_80371C30[4 + task->_14 + index]._00->_64 = 0x51;
        lbl_80371C30[task->_14 + index]._00->_5C = 0;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[4 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[task->_14 + index]._00->_68 = 1;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[4 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x12 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x12 + task->_14 + index]._00->_68 = 4;
        if (g_d_GameSettings.GameModeSelected != 5) {
            lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 1;
            {
                s32 cur = lbl_8034E9A0.captains[index];

                for (i = 0; i < 9; i++) {
                    if (lbl_803C6724.character[index][i] == cur) {
                        found = lbl_803C6724.position[index][i];
                    }
                }
                lbl_8034E9A0.captains[index] = cur;
            }
            for (i = 0; i < 9; i++) {
                id = lbl_803C6724.position[index][i];
                if (g_d_GameSettings._10 == 0 && lbl_2_bss_F468._37[index] == 0 && index == 1) {
                    if (i == found) {
                        off = lbl_8034E9A0.ports[0] == 0;
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_64 = (s8)off + 17;
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 |= 2;
                    } else {
                        lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_54 &= ~2;
                    }
                } else {
                    if (g_d_GameSettings._10 == 0) {
                        if (lbl_8034E9A0.ports[0] == 0) {
                            off = 1;
                        } else {
                            off = 0;
                        }
                    }
                    if (g_d_GameSettings._10 == 0 && index != 0) {
                        lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_64 = (s8)off + 17;
                    } else {
                        lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_64 = lbl_8034E9A0.ports[index] + 17;
                    }
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_5C = 0;
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_68 = 0;
                }
                if (lbl_803C6724.character[index][i] != -1) {
                    lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_54 |= 2;
                    if (i == lbl_2_bss_F468._00[index]) {
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_5C = 0xA0000;
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_68 = 0;
                        lbl_80371C30[0x22 + task->_14 + id + index * 9]._00->_54 |= 2;
                        lbl_80371C30[0x22 + task->_14 + id + index * 9]._00->_68 = 1;
                    } else {
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_5C = 0x140000;
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_68 = 0;
                        lbl_80371C30[0x22 + task->_14 + id + index * 9]._00->_54 &= ~2;
                    }
                    lbl_80371C30[0x58 + task->_14 + id + index * 9]._00->_5C = lbl_803C6724.character[index][i] << 16;
                    lbl_80371C30[0x58 + task->_14 + id + index * 9]._00->_68 = 0;
                } else {
                    lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_54 &= ~2;
                    lbl_80371C30[0x22 + task->_14 + id + index * 9]._00->_54 &= ~2;
                }
            }
            lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x6E + task->_14 + index * 5]._00->_5C = 0;
            lbl_80371C30[0x6E + task->_14 + index * 5]._00->_68 = 0;
            lbl_80371C30[0x6F + task->_14 + index * 5]._00->_5C = 0;
            lbl_80371C30[0x6F + task->_14 + index * 5]._00->_68 = 0;
            lbl_80371C30[0x70 + task->_14 + index * 5]._00->_5C = 0;
            lbl_80371C30[0x70 + task->_14 + index * 5]._00->_68 = 0;
            lbl_80371C30[0x71 + task->_14 + index * 5]._00->_5C = 0;
            lbl_80371C30[0x71 + task->_14 + index * 5]._00->_68 = 0;
            lbl_80371C30[0x72 + task->_14 + index * 5]._00->_5C = 0;
            lbl_80371C30[0x72 + task->_14 + index * 5]._00->_68 = 0;
            if (g_d_GameSettings._10 != 0 || index == 0) {
                lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 1;
            }
        } else {
            lbl_80371C30[0x80 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x80 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0x82 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x82 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0x78 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x78 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0x7A + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x7A + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0x97 + task->_14 + index]._00->_64 = 0x77;
            lbl_80371C30[task->_14 + 0x98]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0x97]._00->_5C = 0;
            lbl_80371C30[task->_14 + 0x97]._00->_54 &= ~2;
            lbl_80371C30[0xB0 + task->_14 + index]._00->_54 &= ~2;
            lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x85 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x85 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 1;
            if (g_d_GameSettings._10 == 0) {
                if (lbl_8034E9A0.ports[0] == 0) {
                    off = 1;
                } else {
                    off = 0;
                }
            }
            for (i = 0; i < 9; i++) {
                id = lbl_803C6724.position[index][i];
                if (index != 0) {
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_64 = (s8)off + 17;
                } else {
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_64 = lbl_8034E9A0.ports[index] + 17;
                }
                if (i == lbl_2_bss_F468._00[index]) {
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_68 = 1;
                } else {
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x46 + task->_14 + id + index * 9]._00->_68 = 0;
                }
                if (lbl_803C6724.character[index][i] != -1) {
                    lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_54 |= 2;
                    if (i == lbl_2_bss_F468._00[index]) {
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_5C = 0xA0000;
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_68 = 0;
                    } else {
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_5C = 0x140000;
                        lbl_80371C30[0x34 + task->_14 + id + index * 9]._00->_68 = 0;
                    }
                    id = lbl_803C6724.position[index][i];
                    lbl_80371C30[0x58 + task->_14 + id + index * 9]._00->_5C = lbl_803C6724.character[index][i] << 16;
                    lbl_80371C30[0x58 + task->_14 + id + index * 9]._00->_68 = 0;
                } else {
                    lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_54 &= ~2;
                }
            }
            if (lbl_803CBBCC->previousStep == 11 && index == 0 && g_d_GameSettings._10 == 0) {
                lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 0;
            } else {
                lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
            }
            SetTeamStarRating(task, index);
        }
        if (lbl_803CBBCC->previousStep == 11 || g_d_GameSettings.GameModeSelected == 5) {
            if (g_d_GameSettings.GameModeSelected != 5 || index == 0) {
                lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
            }
            if (g_d_GameSettings.GameModeSelected != 5) {
                lbl_80371C30[0x8F + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 0;
            }
        }
        if (lbl_2_bss_F468._3F[0] && lbl_2_bss_F468._37[0] && g_d_GameSettings.GameModeSelected == 5) {
            if (index == 0) {
                lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
                lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
            } else {
                lbl_80371C30[0x93 + task->_14 + index]._00->_54 &= ~2;
            }
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007AC64 size:0x1D8
void fn_2_7AC64(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n;
        s32 expected = 2;

        n = isAnimDone(task, index, 20);
        n += isAnimDone(task, index + 2, 20);
        n += isAnimDone(task, index + 0x1C, 10);
        expected += 2;
        n += isAnimDone(task, index + 0x6A, 10);
        if (g_d_GameSettings.GameModeSelected == 5) {
            n += isAnimDone(task, index + 0x89, 5);
            expected += 2;
            n += isAnimDone(task, index + 0x85, 10);
        }
        if (CharCardTeamStarsAnimDone(task, index) && n == expected) {
            PadUnlock(index);
            if (lbl_803CBBCC->previousStep == 11 && index == 0 && g_d_GameSettings._10 == 0) {
                RequestMovie(0, 0x11);
            } else {
                lbl_803C66B0.rows[2].port[index] = 2;
            }
        }
    }
}

// .text:0x0007A9D8 size:0x28C
void fn_2_7A9D8(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[task->_14 + index]._00->_68 = 4;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[4 + task->_14 + index]._00->_5C = 0x1E0000;
        lbl_80371C30[4 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x85 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x85 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0x50000;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x34 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0xB2 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xAE + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0x97 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xAC + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xC + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0x12 + task->_14 + index]._00->_54 &= ~2;
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007A748 size:0x290
void fn_2_7A748(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, index, 0);

        n += isAnimDone(task, index + 2, 0);
        n += isAnimDone(task, index + 0x85, 0);
        n += isAnimDone(task, index + 0x6A, 0);
        if (n == 4) {
            lbl_80371C30[task->_14 + index]._00->_64 = 0x47;
            lbl_80371C30[2 + task->_14 + index]._00->_64 = 0x47;
            lbl_80371C30[0x97 + task->_14 + index]._00->_64 = 0x78;
            lbl_80371C30[0x99 + task->_14 + index]._00->_64 = 0x79;
            lbl_80371C30[task->_14 + 0x1C]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0x1D]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0x1E]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0x1F]._00->_54 &= ~2;
            lbl_80371C30[task->_14 + 0x78]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0x79]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0x7C]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0x7D]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0x80]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0x81]._00->_54 |= 2;
            lbl_80371C30[task->_14 + 0xF]._00->_68 = 0;
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007A5B8 size:0x190
void PreGameSidesPanelLeave(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[2 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[task->_14 + index]._00->_68 = 1;
        lbl_80371C30[2 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x85 + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x85 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x1C + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x1C + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x6A + task->_14 + index]._00->_5C = 0x1E0000;
        lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
        if (g_d_GameSettings.GameModeSelected != 5 || index == 0) {
            lbl_80371C30[0x93 + task->_14 + index]._00->_54 &= ~2;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x0007A460 size:0x158
void PreGameSidesPanelLeaveDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, index, 40);

        n += isAnimDone(task, index + 2, 40);
        n += isAnimDone(task, index + 0x85, 30);
        n += isAnimDone(task, index + 0x1C, 30);
        n += isAnimDone(task, index + 0x6A, 50);
        if (n == 5) {
            lbl_80371C30[0xC + task->_14 + index]._00->_54 &= ~2;
            lbl_80371C30[0x12 + task->_14 + index]._00->_54 &= ~2;
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007A194 size:0x2CC
void PreGameSidesPanelRosterFull(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s32 prev = lbl_2_bss_F468._00[index + 2];
        s8 found;
        s32 i;

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == prev) {
                found = i;
                break;
            }
        }
        lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
        if (prev == 10) {
            lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 4;
        } else if (prev != 9) {
            lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_5C = 0xF0000;
            lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 4;
            if (lbl_803C6724.character[index][found] != -1 && lbl_803C6724.character[index][found] != 0x36) {
                lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_5C = 0xA0000;
                lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 1;
            }
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x00079FAC size:0x1E8
void PreGameSidesPanelRosterFullDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = 0;
        s32 expected = 0;
        s32 sel = lbl_2_bss_F468._00[index + 2];
        s8 found;
        s32 i;
        s8 id;

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == sel) {
                found = i;
                break;
            }
        }
        id = lbl_803C6724.character[index][found];
        if (id != -1 && id != 0x36 && sel < 9) {
            expected++;
            n += isAnimDone(task, 0x34 + sel + index * 9, 20);
        }
        if (n == expected) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x00079CF8 size:0x2B4
void PreGameSidesPanelBackToSlots(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s8 sel = lbl_2_bss_F468._00[index];
        s8 prev = lbl_2_bss_F468._00[index + 2];
        s8 found;
        s32 i;

        for (i = 0; i < 9; i++) {
            if (sel == lbl_803C6724.position[index][i]) {
                found = i;
                break;
            }
        }
        if (prev == 9) {
            lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 4;
        } else if (prev == 10) {
            lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 4;
        }
        lbl_80371C30[0x46 + task->_14 + sel + index * 9]._00->_5C = 0;
        lbl_80371C30[0x46 + task->_14 + sel + index * 9]._00->_68 = 1;
        if (lbl_803C6724.character[index][found] != -1) {
            lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_5C = 0x140000;
            lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_68 = 4;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x00079B24 size:0x1D4
void PreGameSidesPanelBackToSlotsDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = 0;
        s32 expected = 0;
        s8 sel = lbl_2_bss_F468._00[index];
        s32 found;
        s32 i;

        for (i = 0; i < 9; i++) {
            if (sel == lbl_803C6724.position[index][i]) {
                found = i;
                break;
            }
        }
        if (lbl_803C6724.character[index][found] != -1) {
            expected++;
            n += isAnimDone(task, 0x34 + sel + index * 9, 10);
        }
        if (n == expected) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x00079930 size:0x1F4
void PreGameSidesPanelAutoFill(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        s32 i;

        for (i = 0; i < 9; i++) {
            s32 slot = lbl_803C6724.position[index][i];
            s32 value = lbl_803C6724.character[index][i];

            lbl_80371C30[0x34 + task->_14 + slot + index * 9]._00->_54 |= 2;
            lbl_80371C30[0x34 + task->_14 + slot + index * 9]._00->_5C = 0;
            lbl_80371C30[0x34 + task->_14 + slot + index * 9]._00->_68 = 1;
            lbl_80371C30[0x58 + task->_14 + slot + index * 9]._00->_5C = value << 16;
        }
        SetTeamStarRating(task, index);
        if (lbl_2_bss_F468._00[index] == 9) {
            lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 4;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x00079764 size:0x1CC
void PreGameSidesPanelAutoFillDone(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        s32 n = 0;
        s32 total = 0;
        s32 i;

        for (i = 0; i < 9; i++) {
            total++;
            n += isAnimDone(task, 0x34 + i + index * 9, 20);
        }
        if (CharCardTeamStarsAnimDone(task, index) && n == total) {
            for (i = 0; i < 9; i++) {
                if (lbl_803C6724._4A[index][i] == 0) {
                    lbl_803C6724._4A[index][i] = 1;
                }
            }
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x00079688 size:0xDC
void PreGameSidesPanelCursorToDoneButton(UnkTask0C50* task, s32 index) {
    s32 i;

    if (lbl_803C66B0.rows[2].port[index] == 0) {
        for (i = 0; i < 9; i++) {
            lbl_80371C30[0x46 + task->_14 + i + index * 9]._00->_68 = 4;
        }
        lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0xA0000;
        lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
    }
}

// .text:0x00079634 size:0x54
void PreGameSidesPanelPhaseFinish(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 1 ? TRUE : FALSE) {
        PadUnlock(index);
        lbl_803C66B0.rows[2].port[index] = 2;
    }
}

// .text:0x00079394 size:0x2A0
void PreGameSidesPanelCursorToButtons(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        if (lbl_2_bss_F468._00[index] == 9) {
            lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 4;
        } else if (lbl_2_bss_F468._00[index] == 10) {
            lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x95 + task->_14 + index]._00->_68 = 4;
            lbl_80371C30[0x91 + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x91 + task->_14 + index]._00->_68 = 1;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n = 0;
        s32 expected = 0;

        if (lbl_2_bss_F468._00[index] == 9) {
            expected = 2;
            n = (lbl_80371C30[0x95 + task->_14 + index]._00->_5C >> 16 >= 10) +
                (lbl_80371C30[0x91 + task->_14 + index]._00->_5C >> 16 == 0);
        } else if (lbl_2_bss_F468._00[index] == 10) {
            expected = 2;
            n = (lbl_80371C30[0x95 + task->_14 + index]._00->_5C >> 16 == 0) +
                (lbl_80371C30[0x91 + task->_14 + index]._00->_5C >> 16 >= 10);
        }
        if (n == expected) {
            lbl_2_bss_F468._00[index + 2] = lbl_2_bss_F468._00[index];
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x0007912C size:0x268
void PreGameSidesPanelClearPicks(UnkTask0C50* task, s32 index) {
    s32 i;

    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        if (lbl_803C66B0.mode == 2) {
            for (i = 1; i < 9; i++) {
                s8 slot = lbl_803C6724.position[index][i];
                s8 value = lbl_803C6724.character[index][slot];

                if (value != -1 && value != 0x36) {
                    lbl_80371C30[0x34 + task->_14 + i + index * 9]._00->_68 = 4;
                }
            }
            SetTeamStarRating(task, index);
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n = 0;
        s32 expected = 0;

        for (i = 1; i < 9; i++) {
            s8 slot = lbl_803C6724.position[index][i];
            s8 value = lbl_803C6724.character[index][slot];

            if (value != -1 && value != 0x36) {
                expected++;
                n += isAnimDone(task, 0x34 + i + index * 9, 0);
            }
        }
        if ((lbl_803C66B0.mode != 2 || CharCardTeamStarsAnimDone(task, index)) && n == expected) {
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
            if (lbl_2_bss_F468._43[index]) {
                TeamRosterAutoFill(index);
                lbl_2_bss_F468._43[index] = 0;
            }
        }
    }
}

// .text:0x00078F78 size:0x1B4
void fn_2_78F78(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[0xA + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xA + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x1E + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x8D + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x8D + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 4;
        if (g_d_GameSettings.GameModeSelected != 5) {
            lbl_80371C30[0x8F + task->_14 + index]._00->_64 = 8;
            lbl_80371C30[0x8F + task->_14 + index]._00->_5C = 0;
            lbl_80371C30[0x8F + task->_14 + index]._00->_68 = 1;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        PadUnlock(index);
        lbl_803C66B0.rows[2].port[index] = 2;
    }
}

// .text:0x00078AC0 size:0x4B8
void fn_2_78AC0(UnkTask0C50* task, s32 index) {
    s8 prev;
    s8 found;
    s8 sel;
    s32 i;

    sel = lbl_2_bss_F468._00[index];
    prev = lbl_2_bss_F468._61[index];
    if (prev != -1) {
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == prev) {
                found = i;
            }
        }
    }
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_80371C30[0xA + task->_14 + index]._00->_5C = 0xF0000;
        lbl_80371C30[0xA + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x1E + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x93 + task->_14 + index]._00->_64 = 9;
        lbl_80371C30[0x89 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0x89 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0x8D + task->_14 + index]._00->_5C = 0x140000;
        lbl_80371C30[0x8D + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0x6A + task->_14 + index]._00->_68 = 1;
        if (g_d_GameSettings.GameModeSelected != 5) {
            lbl_80371C30[0x8F + task->_14 + index]._00->_64 = 7;
        }
        if (prev != -1 && prev != sel) {
            lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 4;
            if (lbl_803C6724.character[index][found] != -1 && lbl_803C6724.character[index][found] != 0x36) {
                lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_5C = 0xA0000;
                lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 1;
            }
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        s32 n;
        s32 expected = 1;

        n = isAnimDone(task, index + 0x89, 5);
        expected++;
        n += isAnimDone(task, index + 0x6A, 10);
        if (prev != -1 && lbl_2_bss_F468._56 == 0 && prev != sel && lbl_803C6724.character[index][found] != -1 &&
            lbl_803C6724.character[index][found] != 0x36)
        {
            expected++;
            n += isAnimDone(task, 0x34 + prev + index * 9, 20);
        }
        if (n == expected) {
            lbl_2_bss_F468._61[index] = -1;
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
            if (lbl_2_bss_F468._65[index]) {
                if (g_d_GameSettings.GameModeSelected == 5) {
                    RequestMovie(0, 0x13);
                    RequestMovie(1, 0x13);
                } else if (g_d_GameSettings._10 == 0) {
                    RequestMovie(index, 0x11);
                } else {
                    RequestMovie(index, 0x11);
                }
                lbl_2_bss_F468._65[index] = 0;
            } else if (lbl_2_bss_F468._56) {
                RequestMovie(index, 0xB);
            }
        }
    }
}

// .text:0x0007836C size:0x754
void PreGameSidesPanelMarkPlayer(UnkTask0C50* task, s32 index) {
    s32 n;
    s32 expected;
    s8 prev;
    s8 foundPrev;
    s8 sel;
    s8 foundSel;
    s32 i;

    if (lbl_2_bss_F468._5F[index] == 0) {
        prev = lbl_2_bss_F468._61[index];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == prev) {
                foundPrev = i;
            }
        }
        if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
            if (prev != -1) {
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_5C = 0;
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 1;
                if (lbl_803C6724.character[index][foundPrev] != -1 && lbl_803C6724.character[index][foundPrev] != 0x36) {
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_5C = 0x140000;
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 4;
                }
            }
            if (lbl_2_bss_F468._37[index]) {
                lbl_80371C30[0x93 + task->_14 + index]._00->_64 = 10;
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 1;
            }
            fn_800626EC(index);
            lbl_803C66B0.rows[2].port[index] = 1;
        }
        if (lbl_803C66B0.rows[2].port[index] == 1) {
            n = 0;
            expected = 0;
            if (lbl_803C6724.character[index][foundPrev] != -1 && lbl_803C6724.character[index][foundPrev] != 0x36 &&
                prev != -1)
            {
                expected++;
                n += isAnimDone(task, 0x34 + prev + index * 9, 10);
            }
            if (n == expected) {
                lbl_2_bss_F468._5F[index] = 1;
                PadUnlock(index);
                lbl_803C66B0.rows[2].port[index] = 2;
            }
        }
    } else {
        sel = lbl_2_bss_F468._00[index];
        prev = lbl_2_bss_F468._61[index];
        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == prev) {
                foundPrev = i;
            }
            if (lbl_803C6724.position[index][i] == sel) {
                foundSel = i;
            }
        }
        if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
            if (prev != -1) {
                if (lbl_803C6724.character[index][foundPrev] != -1 && lbl_803C6724.character[index][foundPrev] != 0x36) {
                    lbl_80371C30[0x58 + task->_14 + prev + index * 9]._00->_5C = lbl_803C6724.character[index][foundPrev]
                                                                                 << 16;
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_54 |= 2;
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_5C = 0xA0000;
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 1;
                } else {
                    lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_54 &= ~2;
                }
            }
            if (lbl_803C6724.character[index][foundSel] != -1 && lbl_803C6724.character[index][foundSel] != 0x36) {
                lbl_80371C30[0x58 + task->_14 + sel + index * 9]._00->_5C = lbl_803C6724.character[index][foundSel] << 16;
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_5C = 0xA0000;
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_68 = 0;
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_54 |= 2;
            } else {
                lbl_80371C30[0x34 + task->_14 + sel + index * 9]._00->_54 &= ~2;
            }
            if (prev != sel && prev != -1) {
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_5C = 0xF0000;
                lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 4;
            }
            if (lbl_2_bss_F468._37[index]) {
                lbl_80371C30[0x93 + task->_14 + index]._00->_64 = 9;
                lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0xA0000;
                lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 0;
            }
            ShowCharCardStats(task, index);
            fn_800626EC(index);
            lbl_803C66B0.rows[2].port[index] = 1;
        }
        if (lbl_803C66B0.rows[2].port[index] == 1) {
            n = 0;
            expected = 0;
            if (lbl_803C6724.character[index][foundPrev] != -1 && lbl_803C6724.character[index][foundPrev] != 0x36 &&
                prev != -1 && prev != sel)
            {
                expected++;
                n += isAnimDone(task, 0x34 + prev + index * 9, 20);
            }
            if (n == expected) {
                lbl_2_bss_F468._5F[index] = 0;
                lbl_2_bss_F468._61[index] = -1;
                PadUnlock(index);
                lbl_803C66B0.rows[2].port[index] = 2;
            }
        }
    }
}

// .text:0x0007805C size:0x310
void PreGameSidesPanelSwapPlayers(UnkTask0C50* task, s32 index) {
    s32 n;
    s8 prev;
    s32 expected;
    s8 found;
    s32 i;

    prev = lbl_2_bss_F468._61[index];
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.position[index][i] == prev) {
            found = i;
        }
    }
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        if (lbl_2_bss_F468._61[index] != lbl_2_bss_F468._00[index]) {
            lbl_80371C30[0x46 + task->_14 + prev + index * 9]._00->_68 = 4;
            if (lbl_803C6724.character[index][found] != -1 && lbl_803C6724.character[index][found] != 0x36) {
                lbl_80371C30[0x34 + task->_14 + prev + index * 9]._00->_68 = 1;
            }
        }
        if (lbl_2_bss_F468._37[index]) {
            lbl_80371C30[0x93 + task->_14 + index]._00->_64 = 9;
            lbl_80371C30[0x93 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x93 + task->_14 + index]._00->_68 = 0;
        }
        fn_800626EC(index);
        lbl_803C66B0.rows[2].port[index] = 1;
    }
    if (lbl_803C66B0.rows[2].port[index] == 1) {
        n = 0;
        expected = 0;
        if (lbl_2_bss_F468._61[index] != lbl_2_bss_F468._00[index] && lbl_803C6724.character[index][found] != -1 &&
            lbl_803C6724.character[index][found] != 0x36)
        {
            expected++;
            n += isAnimDone(task, 0x34 + prev + index * 9, 20);
        }
        if (n == expected) {
            lbl_2_bss_F468._5F[index] = 0;
            lbl_2_bss_F468._61[index] = -1;
            PadUnlock(index);
            lbl_803C66B0.rows[2].port[index] = 2;
        }
    }
}

// .text:0x00078034 size:0x28
void PreGameSidesPanelPhaseStart(UnkTask0C50* task, s32 index) {
    if (lbl_803C66B0.rows[2].port[index] == 0 ? TRUE : FALSE) {
        lbl_803C66B0.rows[2].port[index] = 1;
    }
}

// .text:0x000776A0 size:0x994
void CharCardTeamUpdate(UnkTask0C50* task, s32 index) {
    s32 idx = lbl_803C66B0.teamForPort[index];
    u16 buttons = lbl_8034E9A0.pads[index].pressed;
    s8 sel;
    s32 n;
    s32 i;

    if (lbl_803C66B0.mode == 2 && lbl_2_bss_F468._45[idx] == 0) {
        if (lbl_2_bss_F468._41[idx] == 0) {
            if (lbl_2_bss_F468._00[idx + 2] != lbl_2_bss_F468._00[idx]) {
                ShowCharCardStats(task, idx);
            }
        } else if (lbl_2_bss_F468._20[idx] != lbl_2_bss_F410._20[idx]) {
            ShowCharCardStats(task, idx);
        }
    }
    if ((buttons & 0x800) && lbl_803CBBCC->step == 10 && lbl_2_bss_F468._52[idx] != 0 &&
        g_d_GameSettings.GameModeSelected != 5 && lbl_2_bss_F468._54[idx] == 0)
    {
        if (lbl_803C66B0.active[idx]) {
            PadUnlock(idx);
            lbl_803C66B0.rows[2].port[idx] = 2;
        } else {
            if (g_d_GameSettings._10 == 0 && idx != 0) {
                lbl_803C66B0.step[idx] = 0;
            }
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        }
        for (i = 0; i < 9; i++) {
            if (lbl_8034E9A0.captains[idx] == lbl_803C6724.character[idx][i]) {
                sel = lbl_803C6724.position[idx][i];
                break;
            }
        }
        for (i = 0; i < 9; i++) {
            if (i != sel) {
                lbl_80371C30[0x34 + task->_14 + i + idx * 9]._00->_68 = 4;
            }
        }
        lbl_80371C30[0x34 + task->_14 + sel + idx * 9]._00->_68 = 1;
        SetTeamStarRating(task, idx);
        lbl_80371C30[0x91 + task->_14 + idx]._00->_68 = 1;
        if (lbl_2_bss_F468._00[idx + 2] == 9) {
            lbl_80371C30[0x93 + task->_14 + idx]._00->_68 = 4;
            lbl_80371C30[0x95 + task->_14 + index]._00->_5C = 0xA0000;
            lbl_80371C30[0x95 + task->_14 + idx]._00->_68 = 4;
        } else if (lbl_2_bss_F468._00[idx + 2] == 10) {
            lbl_80371C30[0x93 + task->_14 + idx]._00->_68 = 4;
        } else {
            s32 prev = lbl_2_bss_F468._00[idx + 2];

            lbl_80371C30[0x46 + task->_14 + prev + idx * 9]._00->_5C = 0xF0000;
            lbl_80371C30[0x46 + task->_14 + prev + idx * 9]._00->_68 = 4;
            lbl_80371C30[0x93 + task->_14 + idx]._00->_68 = 4;
        }
        for (i = 0; i < 9; i++) {
            lbl_80371C30[0x97 + task->_14 + idx]._00->_54 &= ~2;
            lbl_80371C30[0xAC + task->_14 + idx]._00->_54 &= ~2;
            lbl_80371C30[0x22 + task->_14 + i + idx * 9]._00->_54 &= ~2;
        }
        lbl_2_bss_F468._54[idx] = 1;
    }
    if (lbl_803C66B0.mode == 2 && lbl_2_bss_F468._45[idx] == 0 && lbl_2_bss_F468._50[idx] != 0) {
        s32 cur = lbl_2_bss_F468._00[idx];

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[idx][i] == cur) {
                break;
            }
        }
        lbl_80371C30[0x58 + task->_14 + cur + idx * 9]._00->_5C = lbl_803C6724.character[idx][i] << 16;
        ShowCharCardStats(task, idx);
        lbl_2_bss_F468._50[idx] = 0;
    }
    if (lbl_2_bss_F468._54[idx]) {
        for (i = 0; i < 9; i++) {
            if (lbl_8034E9A0.captains[idx] == lbl_803C6724.character[idx][i]) {
                sel = lbl_803C6724.position[idx][i];
                break;
            }
        }
        if (isAnimDone(task, 0x34 + sel + idx * 9, 20) == TRUE) {
            lbl_2_bss_F468._54[idx] = 0;
            lbl_2_bss_F468._52[idx] = 0;
        }
    }
    if (lbl_2_bss_F468._4B[idx]) {
        if (lbl_2_bss_F468._45[idx]) {
            switch (lbl_2_bss_F468._47[idx]) {
            case 0:
                CharCardShowPlayerPage(task, idx);
                break;
            case 1:
                CharCardShowStarSkillPage(task, idx);
                break;
            }
        } else {
            if (lbl_2_bss_F468._47[idx] == 0) {
                if ((lbl_80371C30[0xB4 + task->_14 + idx]._00->_5C >> 16) > 5) {
                    lbl_80371C30[0xB4 + task->_14 + idx]._00->_5C = 0x50000;
                }
                lbl_80371C30[0xB4 + task->_14 + idx]._00->_68 = 4;
                lbl_80371C30[0xB6 + task->_14 + idx]._00->_68 = 4;
                lbl_80371C30[0xC6 + task->_14 + idx]._00->_68 = 4;
                n = isAnimDone(task, idx + 0xB4, 0);
                n += isAnimDone(task, idx + 0xB6, 0);
                n += isAnimDone(task, idx + 0xC6, 0);
                if (n == 3) {
                    lbl_2_bss_F468._4B[idx] = 0;
                }
            } else {
                if ((lbl_80371C30[0xB4 + task->_14 + idx]._00->_5C >> 16) > 5) {
                    lbl_80371C30[0xB4 + task->_14 + idx]._00->_5C = 0x50000;
                }
                lbl_80371C30[0xB4 + task->_14 + idx]._00->_68 = 4;
                lbl_80371C30[0xE2 + task->_14 + idx]._00->_68 = 4;
                if (isAnimDone(task, idx + 0xE2, 0) == TRUE) {
                    lbl_2_bss_F468._4B[idx] = 0;
                }
            }
            lbl_2_bss_F468._49[idx] = 0;
        }
    }
}

// .text:0x00076DF0 size:0x8B0
// The (s32) casts keep MWCC from reusing the promoted index for lbl_2_bss_F410, as the
// target does here and in CharCardShowStarSkillPage.
void CharCardShowPlayerPage(UnkTask0C50* task, u8 index) {
    s32 id;
    s32 j;
    u32 pos;
    u8 a;
    u8 b;
    u32 mask;
    u8 c;

    if (lbl_2_bss_F468._49[index] == 0) {
        if (lbl_803CBBCC->step == 9) {
            if (g_d_GameSettings.GameModeSelected != 5) {
                id = lbl_800FE5D4[lbl_2_bss_F410._10[(s32)index]];
            } else {
                id = lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[(s32)index]];
            }
        } else {
            if (lbl_2_bss_F468._41[index] == 0) {
                s32 sel = lbl_2_bss_F468._00[index];

                for (j = 0; j < 9; j++) {
                    if (lbl_803C6724.position[index][j] == sel) {
                        break;
                    }
                }
                id = lbl_803C6724.character[index][j];
            } else {
                id = lbl_2_bss_F410._20[(s32)index];
                if (id == -1) {
                    lbl_2_bss_F468._49[index] = 0;
                    return;
                }
            }
            lbl_2_bss_F468._4D[index] = id;
        }
        pos = id << 16;
        mask = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.FieldingStats;
        a = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.HitTrajectoryPushPull;
        b = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.HitTrajectoryHighLow;
        c = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.BattingStance;
        lbl_80371C30[0xB4 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xCA + task->_14 + index]._00->_5C = pos;
        lbl_80371C30[0xCC + task->_14 + index]._00->_5C = fn_80064918(id) << 16;
        lbl_80371C30[0xC6 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xDE + task->_14 + index]._00->_5C = pos;
        CharCardSetTraitIcons(task, index, mask);
        lbl_80371C30[0xD2 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xD4 + task->_14 + index]._00->_5C = 0x10000;
        lbl_80371C30[0xD6 + task->_14 + index]._00->_5C = 0x20000;
        lbl_80371C30[0xD8 + task->_14 + index]._00->_5C = 0x30000;
        lbl_80371C30[0xDA + task->_14 + index]._00->_5C = 0x40000;
        lbl_80371C30[0xDC + task->_14 + index]._00->_5C = 0x50000;
        lbl_80371C30[0xBA + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xBC + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xBE + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xC0 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xC2 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xC4 + task->_14 + index]._00->_5C = 0;
        switch (a) {
        case 0:
            lbl_80371C30[0xBA + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0xBC + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0xBE + task->_14 + index]._00->_68 = 0;
            break;
        case 1:
            if (c == 0) {
                lbl_80371C30[0xBA + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xBC + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0xBE + task->_14 + index]._00->_68 = 0;
            } else {
                lbl_80371C30[0xBA + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xBC + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xBE + task->_14 + index]._00->_68 = 1;
            }
            break;
        case 2:
            if (c == 0) {
                lbl_80371C30[0xBA + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xBC + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xBE + task->_14 + index]._00->_68 = 1;
            } else {
                lbl_80371C30[0xBA + task->_14 + index]._00->_68 = 0;
                lbl_80371C30[0xBC + task->_14 + index]._00->_68 = 1;
                lbl_80371C30[0xBE + task->_14 + index]._00->_68 = 0;
            }
            break;
        }
        switch (b) {
        case 0:
            lbl_80371C30[0xC0 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0xC2 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0xC4 + task->_14 + index]._00->_68 = 0;
            break;
        case 1:
            lbl_80371C30[0xC0 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0xC2 + task->_14 + index]._00->_68 = 1;
            lbl_80371C30[0xC4 + task->_14 + index]._00->_68 = 0;
            break;
        case 2:
            lbl_80371C30[0xC0 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0xC2 + task->_14 + index]._00->_68 = 0;
            lbl_80371C30[0xC4 + task->_14 + index]._00->_68 = 1;
            break;
        }
        lbl_80371C30[0xE0 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xE0 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xB6 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xC6 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xC6 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xEA + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xEA + task->_14 + index]._00->_68 = 0;
        lbl_80371C30[0xE2 + task->_14 + index]._00->_68 = 4;
        lbl_2_bss_F468._49[index] = 1;
    }
    if (lbl_803CBBCC->step == 10 && lbl_2_bss_F468._41[index] != 0 &&
        lbl_2_bss_F468._4D[index] != lbl_2_bss_F410._20[(s32)index])
    {
        ShowCharCardStats(task, index);
        lbl_2_bss_F468._49[index] = 0;
    }
}

// .text:0x00076874 size:0x57C
void CharCardShowStarSkillPage(UnkTask0C50* task, u8 index) {
    s32 id;
    s32 j;
    s32 star;
    u32 kind;
    u8 swing;
    u8 pitch;
    s8 hit;
    s16 swingId;
    s16 pitchId;

    if (lbl_2_bss_F468._49[index] == 0) {
        lbl_80371C30[0xE0 + task->_14 + index]._00->_54 &= ~2;
        lbl_80371C30[0xE0 + task->_14 + index]._00->_68 = 0;
        lbl_80371C30[0xB6 + task->_14 + index]._00->_68 = 4;
        lbl_80371C30[0xC6 + task->_14 + index]._00->_68 = 4;
        if (lbl_803CBBCC->step == 9) {
            if (g_d_GameSettings.GameModeSelected != 5) {
                id = lbl_800FE5D4[lbl_2_bss_F410._10[index]];
            } else {
                id = lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[index]];
            }
        } else if (lbl_2_bss_F468._41[index] == 0) {
            s32 sel = lbl_2_bss_F468._00[index];

            for (j = 0; j < 9; j++) {
                if (lbl_803C6724.position[index][j] == sel) {
                    break;
                }
            }
            id = lbl_803C6724.character[index][j];
        } else {
            id = lbl_2_bss_F410._20[index];
            if (id == -1) {
                lbl_2_bss_F468._49[index] = 0;
                return;
            }
        }
        lbl_2_bss_F468._4D[index] = id;
        kind = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.CaptainStarHitPitch;
        if (kind == 0) {
            swing = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.NonCaptainStarSwing + 11;
            pitch = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.NonCaptainStarPitch + 11;
        } else if (g_d_GameSettings.GameModeSelected != 5) {
            swing = kind - 1;
            pitch = swing;
        } else {
            star = kind - 1;
            hit = translateStarPitchHitIndex(star);
            if (hit != -1 && starMissionCompletionTracker._15F1[hit] == 0 && lbl_803CBBCC->step == 9) {
                swing = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.NonCaptainStarSwing + 11;
                pitch = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.NonCaptainStarPitch + 11;
            } else if (hit != -1 && starMissionCompletionTracker._43C2[hit] == 0 && lbl_803CBBCC->step == 10) {
                swing = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.NonCaptainStarSwing + 11;
                pitch = lbl_8034E9A0.chars[(s8)(id / 9)][(s8)(id % 9)].stats.NonCaptainStarPitch + 11;
            } else {
                swing = star;
                pitch = kind - 1;
            }
        }
        swingId = translateStarSwing(swing);
        pitchId = translateStarPitch(pitch);
        lbl_80371C30[0xE6 + task->_14 + index]._00->_64 = swingId;
        lbl_80371C30[0xE6 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xE6 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xE8 + task->_14 + index]._00->_64 = pitchId;
        lbl_80371C30[0xE8 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xE8 + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xEA + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xEA + task->_14 + index]._00->_68 = 1;
        lbl_80371C30[0xE2 + task->_14 + index]._00->_68 = 1;
        lbl_2_bss_F468._49[index] = 1;
    }
    // The cast keeps MWCC from reusing the promoted index here, as the target does.
    if (lbl_803CBBCC->step == 10 && lbl_2_bss_F468._41[index] != 0 &&
        lbl_2_bss_F468._4D[index] != lbl_2_bss_F410._20[(s32)index])
    {
        ShowCharCardStats(task, index);
        lbl_2_bss_F468._49[index] = 0;
    }
}

// .text:0x00076650 size:0x224
void CharCardSetTraitIcons(UnkTask0C50* task, u8 index, u32 mask) {
    s32 values[2];
    s32 n;
    s32 i;

    memset(values, -1, 2);
    for (i = 0, n = 0; i < 14; i++) {
        if (mask & (1 << i)) {
            switch (i) {
            case 0:
                i++;
                break;
            case 1:
                values[n++] = 1;
                break;
            case 2:
                values[n++] = 2;
                break;
            case 3:
                values[n++] = 3;
                break;
            case 4:
                values[n++] = 4;
                break;
            case 5:
                values[n++] = 5;
                break;
            case 6:
                values[n++] = 6;
                break;
            case 7:
                values[n++] = 7;
                break;
            case 8:
                values[n++] = 8;
                break;
            case 9:
                values[n++] = 9;
                break;
            case 10:
                values[n++] = 10;
                break;
            case 11:
                values[n++] = 11;
                break;
            case 12:
                values[n++] = 12;
                break;
            default:
                values[n++] = 13;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        values[i]--;
    }
    for (i = 0; i < 2; i++) {
        if (values[i] < 0) {
            values[i] = 12;
        }
    }
    lbl_80371C30[0xCE + task->_14 + index]._00->_5C = values[0] << 16;
    lbl_80371C30[0xD0 + task->_14 + index]._00->_5C = values[1] << 16;
}

// .text:0x0007664C size:0x4
void fn_2_7664C(void) {
}

// .text:0x0007630C size:0x340
void CharCardSetVsIconsForTeam(UnkTask0C50* task, u8 index) {
    u8 slot;
    s32 a;
    s32 b;
    u8 c;
    u8 d;

    if (g_d_GameSettings._10 == 0) {
        slot = lbl_803C66B0.teamForPort[0];
    } else {
        slot = lbl_803C66B0.teamForPort[index];
    }
    a = lbl_800FE5D4[lbl_2_bss_F410._10[slot]];
    b = lbl_800FE5D4[lbl_803C6724._00[slot]];
    c = lbl_8034E9A0.chars[a / 9][a % 9].stats.CaptainStarHitPitch;
    d = lbl_8034E9A0.chars[b / 9][b % 9].stats.CaptainStarHitPitch;
    lbl_80371C30[0x82 + task->_14 + slot]._00->_5C = lbl_2_data_2B3A4[c] << 16;
    lbl_80371C30[0x85 + task->_14 + slot]._00->_5C = 0xA0000;
    lbl_80371C30[0x87 + task->_14 + slot]._00->_5C = 0xA0000;
    lbl_80371C30[0x85 + task->_14 + slot]._00->_68 = 0;
    lbl_80371C30[0x87 + task->_14 + slot]._00->_68 = 0;
    SlotObjSetLayerCell(task, slot + 0x89, 1, 3, lbl_2_data_2B3A4[c]);
    SlotObjSetLayerCell(task, slot + 0x8B, 1, 3, lbl_2_data_2B3A4[d]);
    lbl_80371C30[0x7E + task->_14 + slot]._00->_5C = lbl_2_data_2B3A4[c] << 16;
    lbl_80371C30[0x1A + task->_14 + slot]._00->_54 |= 2;
    lbl_80371C30[0x1A + task->_14 + slot]._00->_68 = 1;
    lbl_80371C30[0x80 + task->_14 + slot]._00->_5C = 0;
    lbl_80371C30[0x89 + task->_14 + slot]._00->_5C = 0;
    lbl_80371C30[0x8B + task->_14 + slot]._00->_5C = 0xA0000;
    lbl_80371C30[0x78 + task->_14 + slot]._00->_5C = 0;
    lbl_80371C30[0x7C + task->_14 + slot]._00->_5C = 0;
    lbl_80371C30[0x80 + task->_14 + slot]._00->_68 = 1;
    lbl_80371C30[0x89 + task->_14 + slot]._00->_68 = 1;
    lbl_80371C30[0x8B + task->_14 + slot]._00->_68 = 4;
    lbl_80371C30[0x78 + task->_14 + slot]._00->_68 = 1;
    lbl_80371C30[0x7C + task->_14 + slot]._00->_68 = 1;
}

// .text:0x000760CC size:0x240
void CharCardSetVsIcons(UnkTask0C50* task) {
    s32 slot1 = lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[0]];
    s32 slot2 = lbl_800FE930[lbl_80361B20._F4][lbl_803C6724._00[0]];
    u8 icon1 = lbl_8034E9A0.chars[slot1 / 9][slot1 % 9].stats.CaptainStarHitPitch;
    u8 icon2 = lbl_8034E9A0.chars[slot2 / 9][slot2 % 9].stats.CaptainStarHitPitch;

    initLineupIcons(task, icon1, icon2);
}

// .text:0x0007609C size:0x30
void fn_2_7609C(UnkTask0C50* task, u8 flag, u8 skip) {
    if (!skip) {
        fn_2_8794(flag, 0);
    }
}

// .text:0x00076098 size:0x4
void fn_2_76098(void) {
}

// .text:0x00075BE4 size:0x4B4
void SetTeamStarRating(UnkTask0C50* task, s32 index) {
    s32 level;
    s32 i;
    s32 sum = 0;
    s32 avg = 0;
    s32 count = 0;

    level = 0;
    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.chemistry[index][i] != 0 && lbl_803C6724.character[index][i] != lbl_8034E9A0.captains[index]) {
            sum += lbl_803C6724.chemistry[index][i];
            count++;
        }
    }
    if (count != 0) {
        avg = sum / count;
    }
    if (avg >= 70) {
        level = 5;
    } else if (avg <= 69 && avg >= 55) {
        level = 4;
    } else if (avg <= 54 && avg >= 35) {
        level = 3;
    } else if (avg <= 34 && avg >= 15) {
        level = 2;
    } else if (avg <= 14 && avg > 0) {
        level = 1;
    }
    lbl_8034E9A0.stars[index] = level;
    for (i = 0; i < 5; i++) {
        if (lbl_80371C30[0x6E + task->_14 + i + index * 5]._00->_5C >> 16 == 30) {
            lbl_80371C30[0x6E + task->_14 + i + index * 5]._00->_68 = 1;
        }
    }
    for (i = 0; i < level; i++) {
        lbl_80371C30[0x6E + task->_14 + i + index * 5]._00->_5C = 0;
        lbl_80371C30[0x6E + task->_14 + i + index * 5]._00->_68 = 1;
    }
}

// .text:0x00075B58 size:0x8C
u8 CharCardTeamStarsAnimDone(UnkTask0C50* task, s32 index) {
    s32 i;
    u8 count = lbl_8034E9A0.stars[index];
    s32 hits = 0;
    s32 total = 0;

    for (i = 0; i < count; i++) {
        total++;
        hits += SlotObjStopAtFrame(task, 0x6E + i + index * 5, 0x1E) != 0;
    }
    return hits == total;
}

// .text:0x00074F40 size:0xC18
void ShowCharCardStats(UnkTask0C50* task, s32 index) {
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s8 kind;
    s32 i;

    if (lbl_803CBBCC->step == 9 || lbl_803C66B0.step[index] == 11) {
        if (g_d_GameSettings.GameModeSelected != 5) {
            id = lbl_800FE5D4[lbl_2_bss_F410._10[index]];
        } else {
            id = lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[0]];
        }
        a = lbl_8034E9A0.chars[id / 9][id % 9].stats.PitchingStatBar;
        b = lbl_8034E9A0.chars[id / 9][id % 9].stats.BattingStatBar;
        c = lbl_8034E9A0.chars[id / 9][id % 9].stats.RunningStatBar;
        d = lbl_8034E9A0.chars[id / 9][id % 9].stats.FieldingStatBar;
        SetCardStatBar(task, index, a, 1);
        SetCardStatBar(task, index, c, 3);
        SetCardStatBar(task, index, b, 0);
        SetCardStatBar(task, index, d, 2);
        lbl_80371C30[0xAE + task->_14 + index]._00->_54 &= ~2;
        return;
    }
    if (lbl_2_bss_F468._41[index]) {
        id = lbl_2_bss_F410._20[index];
        lbl_80371C30[0xB2 + task->_14 + index]._00->_54 &= ~2;
    } else if (lbl_2_bss_F468._00[index] != 9 && lbl_2_bss_F468._00[index] != 10) {
        s8 cur = lbl_2_bss_F468._00[index];

        for (i = 0; i < 9; i++) {
            if (lbl_803C6724.position[index][i] == cur) {
                id = lbl_803C6724.character[index][i];
            }
        }
    } else {
        id = -1;
    }
    if (id != -1 && MarkCharVariantGroup(0, id, 2) && g_d_GameSettings.GameModeSelected != 5) {
        lbl_80371C30[0xB2 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xB2 + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xB2 + task->_14 + index]._00->_68 = 1;
        kind = CharCardIconFrame(id);
        lbl_80371C30[0xAE + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xAE + task->_14 + index]._00->_5C = kind << 16;
    } else {
        lbl_80371C30[0xB2 + task->_14 + index]._00->_54 &= ~2;
        if (lbl_2_bss_F468._00[index] != 9 && lbl_2_bss_F468._00[index] != 10) {
            lbl_80371C30[0xAE + task->_14 + index]._00->_54 |= 2;
            lbl_80371C30[0xAE + task->_14 + index]._00->_5C = 0;
        }
    }
    lbl_80371C30[0xAC + task->_14 + index]._00->_54 |= 2;
    if (id >= 0 && id < 54) {
        b = lbl_8034E9A0.chars[id / 9][id % 9].stats.BattingStatBar;
        c = lbl_8034E9A0.chars[id / 9][id % 9].stats.RunningStatBar;
        a = lbl_8034E9A0.chars[id / 9][id % 9].stats.PitchingStatBar;
        d = lbl_8034E9A0.chars[id / 9][id % 9].stats.FieldingStatBar;
        lbl_80371C30[0xB0 + task->_14 + index]._00->_54 |= 2;
        lbl_80371C30[0xB0 + task->_14 + index]._00->_5C = id << 16;
        lbl_80371C30[0xAC + task->_14 + index]._00->_5C = 0;
        lbl_80371C30[0xAC + task->_14 + index]._00->_68 = 1;
    } else {
        b = c = a = d = 0;
        lbl_80371C30[0xB0 + task->_14 + index]._00->_54 &= ~2;
    }
    if (id >= 0 && id < 54) {
        SetCardStatBar(task, index, a, 1);
        SetCardStatBar(task, index, c, 3);
        SetCardStatBar(task, index, b, 0);
        SetCardStatBar(task, index, d, 2);
    } else {
        lbl_80371C30[0x97 + task->_14 + index]._00->_54 &= ~2;
    }
}

// .text:0x00074E14 size:0x12C
void SetCardStatBar(UnkTask0C50* task, s32 index, s32 count, u8 sel) {
    s32 value;

    lbl_80371C30[0x97 + task->_14 + index]._00->_54 |= 2;
    lbl_80371C30[0x97 + task->_14 + index]._00->_5C = 0;
    lbl_80371C30[0x97 + task->_14 + index]._00->_68 = 1;
    lbl_80371C30[0x9B + task->_14 + sel + index * 4]._00->_5C = (count - 1) << 16;
    value = SlotObjGetKeyValue(task, 0xAB, 0, (count + 1) / 2 - 1);
    lbl_80371C30[0xA3 + task->_14 + sel + index * 4]._00->_5C = (count - 1) << 16;
    lbl_80371C30[0xA3 + task->_14 + sel + index * 4]._00->_58 = value;
}

// .text:0x00074DB8 size:0x5C
s32 CharCardIconFrame(s32 arg0) {
    switch (arg0) {
    case 0xD:
    case 0x10:
    case 0x14:
    case 0x16:
    case 0x19:
    case 0x22:
    case 0x2A:
    case 0x32:
    case 0x34:
        return 1;
    case 0x15:
    case 0x18:
    case 0x1D:
    case 0x21:
    case 0x2C:
    case 0x33:
    case 0x35:
        return 2;
    case 0x17:
    case 0x1E:
    case 0x24:
    case 0x2D:
        return 3;
    case 0xC:
    case 0x1A:
    case 0x1B:
    case 0x1F:
    case 0x23:
    case 0x2B:
    case 0x2E:
    case 0x31:
        return 4;
    case 0x20:
        return 5;
    case 0x2F:
        return 6;
    default:
        return 0;
    }
}

// .text:0x00074D8C size:0x2C
void ModeSelectPanelShow(void) {
    fn_800B0A5C_insertQueue(ModeSelectPanelInit, 0x1000);
}

// .text:0x00074CD8 size:0xB4
void ModeSelectPanelInit(void) {
    UnkTask0C50* task = lbl_803CC1B8;
    s32 i;

    SlotTaskCreate(task, lbl_2_data_2D33C);
    for (i = 0; i < 7; i++) {
        SlotObjSetLayerCell(task, i + 0x18, 1, 0x36, i);
    }
    SlotObjSetLayerCell(task, 0x20, 1, 0x32, 0);
    lbl_2_bss_A840 = lbl_2_bss_F410._00;
    ((UnkTask0C50*)lbl_803CC1B8)->_00 = ModeSelectPanelTask;
}

// .text:0x000747FC size:0x4DC
void ModeSelectPanelTask(void) {
    UnkTask0C50* task = lbl_803CC1B8;
    s32 sel = lbl_2_bss_F410._00;
    s32 id;

    if (lbl_8034E9A0._472A == 0) {
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
        lbl_8034E9A0._472A = 0xFF;
        return;
    }
    switch (lbl_803C66B0.step[0]) {
    case 0x54:
        ModeSelectPanelStepOpen(task);
        ModeSelectPanelWaitOpenDone(task);
        break;
    case 0x55:
        if (lbl_803C66B0.rows[1].port[0] == 0 ? TRUE : FALSE) {
            fn_800626EC(0);
            lbl_803C66B0.rows[1].port[0] = 1;
        }
        if (lbl_803C66B0.rows[1].port[0] == 1) {
            PadUnlock(0);
            lbl_803C66B0.rows[1].port[0] = 2;
        }
        break;
    case 0x56:
        ModeSelectPanelStepSwitchMode(task);
        ModeSelectPanelWaitSwitchDone(task);
        break;
    case 0x57:
        if (lbl_803C66B0.rows[1].port[0] == 0 ? TRUE : FALSE) {
            id = sel + 0x11;
            lbl_80371C30[task->_14 + id]._00->_5C = 0xE0000;
            lbl_80371C30[task->_14 + id]._00->_68 = 1;
            lbl_803C66B0.rows[1].port[0] = 1;
        }
        if (lbl_803C66B0.rows[1].port[0] == 1) {
            if (lbl_8034E9A0.pads[0].held == 0 && lbl_8034E9A0._4751 != 0) {
                lbl_8034E9A0._4752 = 1;
                if (lbl_2_bss_F410._00 != lbl_2_bss_F410._04) {
                    RequestMovie(0, 0x56);
                }
                lbl_2_bss_A840 = lbl_2_bss_A844[0];
                lbl_8034E9A0._4751 = 0;
            } else {
                id = sel + 0x11;
                if (isAnimDone(task, id, 0x37) == TRUE) {
                    lbl_80371C30[task->_14 + id]._00->_5C = 0xE0000;
                    lbl_80371C30[task->_14 + id]._00->_68 = 1;
                }
            }
        }
        break;
    case 0x58:
        if (lbl_803C66B0.rows[1].port[0] == 0 ? TRUE : FALSE) {
            lbl_80371C30[0x11 + task->_14 + sel]._00->_5C = 0x370000;
            lbl_80371C30[0x11 + task->_14 + sel]._00->_68 = 1;
            fn_800626EC(0);
            lbl_803C66B0.rows[1].port[0] = 1;
        }
        if (lbl_803C66B0.rows[1].port[0] == 1) {
            if (isAnimDone(task, sel + 0x11, 0x41) == TRUE) {
                PadUnlock(0);
                lbl_803C66B0.rows[1].port[0] = 2;
            }
        }
        break;
    }
}

// .text:0x0007463C size:0x1C0
void ModeSelectPanelStepOpen(UnkTask0C50* task) {
    s32 i;
    s32 sel;

    sel = lbl_2_bss_F410._00;
    if (lbl_803C66B0.rows[1].port[0] == 0 ? TRUE : FALSE) {
        for (i = 0; i < 7; i++) {
            if (sel == i) {
                lbl_80371C30[3 + task->_14 + i]._00->_54 |= 2;
                lbl_80371C30[3 + task->_14 + i]._00->_5C = 0;
                lbl_80371C30[3 + task->_14 + i]._00->_68 = 1;
                lbl_80371C30[0x18 + task->_14 + i]._00->_5C = 0;
                lbl_80371C30[0x18 + task->_14 + i]._00->_68 = 1;
            } else {
                lbl_80371C30[0x18 + task->_14 + i]._00->_5C = 0;
                lbl_80371C30[0x18 + task->_14 + i]._00->_68 = 0;
                lbl_80371C30[3 + task->_14 + i]._00->_54 &= ~2;
            }
        }
        if (lbl_8037169C.scene) {
            changeScene(1, 6);
        }
        lbl_80371C30[task->_14 + 0x20]._00->_5C = 0;
        lbl_80371C30[task->_14 + 0x20]._00->_68 = 1;
        fn_800626EC(0);
        lbl_803C66B0.rows[1].port[0] = 1;
    }
}

// .text:0x00074564 size:0xD8
void ModeSelectPanelWaitOpenDone(UnkTask0C50* task) {
    s32 i;
    s32 n;
    s32 expected;
    s32 sel;

    sel = lbl_2_bss_F410._00;
    if (lbl_803C66B0.rows[1].port[0] == 1 ? TRUE : FALSE) {
        n = 0;
        expected = 0;
        for (i = 0; i < 7; i++) {
            if (sel == i) {
                expected++;
                n += isAnimDone(task, i + 3, 14);
            }
        }
        n += isAnimDone(task, 0x20, 10);
        if (n == expected + 1) {
            PadUnlock(0);
            lbl_803C66B0.rows[1].port[0] = 2;
            RequestMovie(0, 0x57);
        }
    }
}

// .text:0x00074518 size:0x4C
void ModeSelectPanelLockPadOnce(void) {
    if (lbl_803C66B0.rows[1].port[0] == 0 ? TRUE : FALSE) {
        fn_800626EC(0);
        lbl_803C66B0.rows[1].port[0] = 1;
    }
}

// .text:0x000744C8 size:0x50
void ModeSelectPanelUnlockPad(void) {
    if (lbl_803C66B0.rows[1].port[0] == 1 ? TRUE : FALSE) {
        PadUnlock(0);
        lbl_803C66B0.rows[1].port[0] = 2;
    }
}

// .text:0x00073EFC size:0x5CC
void ModeSelectPanelStepSwitchMode(UnkTask0C50* task) {
    s32 i;
    s32 sel;
    s32 prev;

    sel = lbl_2_bss_F410._00;
    prev = lbl_2_bss_F410._04;
    if (lbl_803C66B0.rows[1].port[0] == 0 ? TRUE : FALSE) {
        for (i = 0; i < 7; i++) {
            if (lbl_8034E9A0.pads[0].pressed == 0 && lbl_8034E9A0.pads[0].repeat != 0) {
                lbl_8034E9A0._4751 = 1;
                if (sel == i) {
                    lbl_80371C30[3 + task->_14 + i]._00->_54 |= 2;
                    lbl_80371C30[3 + task->_14 + i]._00->_5C = 0xE0000;
                    lbl_80371C30[3 + task->_14 + i]._00->_68 = 0;
                } else {
                    lbl_80371C30[3 + task->_14 + i]._00->_54 &= ~2;
                }
                lbl_80371C30[task->_14 + 0x20]._00->_5C = 0xA0000;
                lbl_80371C30[task->_14 + 0x21]._00->_5C = 0;
                SlotObjSetLayerCell(task, 0x20, 1, 0x32, sel);
                SlotObjSetLayerCell(task, 0x21, 1, 0x32, prev);
                lbl_80371C30[task->_14 + 0x20]._00->_68 = 0;
                lbl_80371C30[task->_14 + 0x21]._00->_68 = 0;
            } else {
                s32 frame;
                s32 mode;

                lbl_8034E9A0._4751 = 0;
                frame = ModeSelectPanelSlideStartFrame(sel);
                mode = ModeSelectPanelSlidePlayMode(sel);
                if (sel == i) {
                    lbl_80371C30[3 + task->_14 + i]._00->_54 |= 2;
                    lbl_80371C30[3 + task->_14 + i]._00->_5C = frame << 16;
                    lbl_80371C30[3 + task->_14 + i]._00->_68 = mode;
                } else {
                    lbl_80371C30[3 + task->_14 + i]._00->_54 &= ~2;
                }
                if (lbl_2_bss_A840 == 0 && sel == 6 && i == lbl_2_bss_A840) {
                    lbl_80371C30[3 + task->_14 + i]._00->_54 |= 2;
                    lbl_80371C30[3 + task->_14 + i]._00->_5C = 0x80000;
                    lbl_80371C30[3 + task->_14 + i]._00->_68 = 4;
                } else if (lbl_2_bss_A840 == 6 && sel == 0 && i == lbl_2_bss_A840) {
                    lbl_80371C30[3 + task->_14 + i]._00->_54 |= 2;
                    lbl_80371C30[3 + task->_14 + i]._00->_5C = 0x2D0000;
                    lbl_80371C30[3 + task->_14 + i]._00->_68 = 1;
                }
                lbl_80371C30[task->_14 + 0x20]._00->_5C = 0;
                lbl_80371C30[task->_14 + 0x21]._00->_5C = 0xA0000;
                SlotObjSetLayerCell(task, 0x20, 1, 0x32, sel);
                SlotObjSetLayerCell(task, 0x21, 1, 0x32, prev);
                lbl_80371C30[task->_14 + 0x20]._00->_68 = 1;
                lbl_80371C30[task->_14 + 0x21]._00->_68 = 1;
            }
        }
        lbl_80371C30[0x18 + task->_14 + sel]._00->_5C = 0;
        lbl_80371C30[0x18 + task->_14 + sel]._00->_68 = 1;
        lbl_80371C30[0x18 + task->_14 + prev]._00->_5C = 0;
        lbl_80371C30[0x18 + task->_14 + prev]._00->_68 = 0;
        if (lbl_8034E9A0._4751 == 0) {
            lbl_80371C30[0x11 + task->_14 + sel]._00->_5C = 0;
            lbl_80371C30[0x11 + task->_14 + sel]._00->_68 = 1;
        } else {
            lbl_80371C30[0x11 + task->_14 + sel]._00->_5C = 0;
            lbl_80371C30[0x11 + task->_14 + sel]._00->_68 = 0;
        }
        if (lbl_8034E9A0._4751 == 0) {
            fn_800626EC(0);
        }
        lbl_803C66B0.rows[1].port[0] = 1;
    }
}

// .text:0x00073CBC size:0x240
void ModeSelectPanelWaitSwitchDone(UnkTask0C50* task) {
    s32 i;
    s32 n;
    s32 expected;
    s32 sel;

    sel = lbl_2_bss_F410._00;
    if (lbl_803C66B0.rows[1].port[0] == 1 ? TRUE : FALSE) {
        n = 0;
        expected = 0;
        if (lbl_8034E9A0._4751 == 0) {
            for (i = 0; i < 7; i++) {
                s32 value = ModeSelectPanelSlideFrame(sel);

                if (lbl_2_bss_F410._00 == i) {
                    expected++;
                    n += isAnimDone(task, i + 3, value);
                }
                if (lbl_2_bss_A840 == 0 && sel == 6 && i == lbl_2_bss_A840) {
                    expected++;
                    n += isAnimDone(task, i + 3, 0);
                } else if (lbl_2_bss_A840 == 6 && sel == 0 && i == lbl_2_bss_A840) {
                    expected++;
                    n += isAnimDone(task, i + 3, 0x36);
                }
            }
            n += isAnimDone(task, sel + 0x11, 14);
            expected += 2;
            n += isAnimDone(task, 0x20, 10);
        }
        if (n == expected) {
            if (lbl_8034E9A0._4751) {
                lbl_2_bss_A844[0] = lbl_2_bss_A840;
            }
            lbl_2_bss_A840 = sel;
            lbl_8034E9A0._4752 = 0;
            if (lbl_8034E9A0._4751 == 0) {
                PadUnlock(0);
            }
            lbl_803C66B0.rows[1].port[0] = 2;
            RequestMovie(0, 0x57);
        }
    }
}

// .text:0x00073BF0 size:0xCC
s32 ModeSelectPanelSlideStartFrame(s32 arg0) {
    s32 ret;

    if (lbl_2_bss_A840 == 0 && arg0 == 6) {
        if (lbl_8034E9A0._4752) {
            ret = 54;
        } else {
            ret = 54;
        }
    } else if (lbl_2_bss_A840 == 6 && arg0 == 0) {
        if (lbl_8034E9A0._4752) {
            ret = 8;
        } else {
            ret = 0;
        }
    } else if (lbl_2_bss_A840 <= arg0) {
        if (lbl_8034E9A0._4752) {
            ret = 23;
        } else {
            ret = 15;
        }
    } else if (lbl_2_bss_A840 > arg0) {
        if (lbl_8034E9A0._4752) {
            ret = 38;
        } else {
            ret = 30;
        }
    }
    return ret;
}

// .text:0x00073B94 size:0x5C
s32 ModeSelectPanelSlideFrame(s32 arg0) {
    if (lbl_2_bss_A840 == 0 && arg0 == 6) {
        return 45;
    }
    if (lbl_2_bss_A840 == 6 && arg0 == 0) {
        return 14;
    }
    if (lbl_2_bss_A840 <= arg0) {
        return 29;
    }
    if (lbl_2_bss_A840 > arg0) {
        return 44;
    }
}

// .text:0x00073B54 size:0x40
s32 ModeSelectPanelSlidePlayMode(s32 arg0) {
    if (lbl_2_bss_A840 == 0 && arg0 == 6) {
        return 4;
    }
    if (lbl_2_bss_A840 == 6 && arg0 == 0) {
        return 1;
    }
    return 1;
}

// .text:0x00073994 size:0x1C0
void CaptainSelectSetPanelIcons(UnkTask0C50* task, s32 index) {
    s32 a;
    s32 b;
    u8 c;
    u8 d;

    if (g_d_GameSettings.GameModeSelected != 5) {
        a = lbl_800FE5D4[lbl_2_bss_F410._10[index]];
        b = lbl_800FE5D4[lbl_803C6724._00[index]];
    } else if (index != 0) {
        a = b = starMissionCompletionTracker.signedOpponentCaptain;
    } else {
        a = b = starMissionCompletionTracker._441D;
    }
    c = lbl_8034E9A0.chars[a / 9][a % 9].stats.CaptainStarHitPitch;
    d = lbl_8034E9A0.chars[b / 9][b % 9].stats.CaptainStarHitPitch;
    lbl_80371C30[0x82 + task->_14 + index]._00->_5C = lbl_2_data_2B3A4[c] << 16;
    lbl_80371C30[0x7E + task->_14 + index]._00->_5C = lbl_2_data_2B3A4[c] << 16;
    SlotObjSetLayerCell(task, index + 0x89, 1, 3, lbl_2_data_2B3A4[c]);
    SlotObjSetLayerCell(task, index + 0x8B, 1, 3, lbl_2_data_2B3A4[d]);
}

// .text:0x000738C8 size:0xCC
void CaptainSelectShowPanel(void) {
    if (lbl_803CBBCC->previousStep == 5) {
        fn_800B0A5C_insertQueue(ScreenBannerTaskInit, 0);
    }
    if (g_d_GameSettings.GameModeSelected == 5) {
        lbl_8034E978._00 = 13;
        lbl_8034E978._09 = lbl_8034E978._08;
        lbl_8034E978._08 = lbl_800FEF70[13].frame;
        fn_800B0A5C_insertQueue(CaptainSelectBuildPortrait, 0x3000);
    } else {
        lbl_8034E978._00 = 0;
        lbl_8034E978._09 = lbl_8034E978._08;
        lbl_8034E978._08 = lbl_800FEF70[0].frame;
        fn_800B0A5C_insertQueue(CaptainSelectBuildGrid, 0x3000);
    }
}

// .text:0x00073758 size:0x170
void CaptainSelectPanelCreate(void) {
    UnkTask0C50* task = lbl_803CC1B8;
    s32 i;

    SlotTaskCreate(task, lbl_2_data_2AF4C);
    for (i = 0; i < 8; i++) {
        lbl_80371C30[task->_14 + 4 + i]._00->_5C = lbl_803C6724.character[0][1 + i] << 16;
    }
    lbl_803CBCD8._5 = 0;
    ((UnkTask0C50*)lbl_803CC1B8)->_00 = CaptainSelectPanelTask;
}

// .text:0x0007308C size:0x6CC
void CaptainSelectPanelTask(void) {
    UnkTask0C50* task = lbl_803CC1B8;

    switch (lbl_803CBBC4.step) {
    case 1:
        CaptainSelectPanelOpenStart(task);
        CaptainSelectPanelOpenFinish(task);
        break;
    case 2:
        CaptainSelectPanelCloseStart(task);
        CaptainSelectPanelCloseFinish(task);
        break;
    case 3:
        CaptainSelectPanelPickStart(task);
        CaptainSelectPanelPickFinish();
        break;
    case 71:
        fn_2_728C0(task);
        fn_2_72814(task);
        break;
    }
    if (lbl_803CBCD8._5) {
        lbl_803CBCD8._5 = 0;
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x0007302C size:0x60
s32 CaptainSelectGetIndex(void) {
    s32 i;

    for (i = 0; i < (lbl_80361B20._F4 ? 6 : 5); i++) {
        if (lbl_8034E9A0.captains[0] == lbl_800FE930[lbl_80361B20._F4][i]) {
            return i;
        }
    }
    return i;
}

// .text:0x00073028 size:0x4
void fn_2_73028(void) {
}

// .text:0x00072E54 size:0x1D4
void CaptainSelectPanelOpenStart(UnkTask0C50* task) {
    s32 found = -1;
    s32 i;

    if (lbl_803CBBC4._2 == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14]._00->_5C = 0;
        lbl_80371C30[task->_14]._00->_68 = 1;
        lbl_80371C30[task->_14 + 1]._00->_5C = 0;
        lbl_80371C30[task->_14 + 1]._00->_68 = 1;
        for (i = 0; i < 6; i++) {
            if (lbl_80108EC4[i] == lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[0]]) {
                found = i;
                break;
            }
        }
        lbl_80371C30[task->_14 + 2]._00->_5C = lbl_2_data_2AF08[found] << 18;
        for (i = 0; i < 6; i++) {
            if (lbl_80108EC4[i] == lbl_800FE5D4[lbl_2_bss_F410._10[0]]) {
                break;
            }
        }
        lbl_803CBBC4._2 = 1;
        lbl_803CBBC4._3 = 1;
    }
}

// .text:0x00072DDC size:0x78
void CaptainSelectPanelOpenFinish(UnkTask0C50* task) {
    if (lbl_803CBBC4._3 == 1 ? TRUE : FALSE) {
        if ((SlotObjStopAtFrame(task, 0, 25) ? TRUE : FALSE) == TRUE) {
            lbl_803CBBC4._3 = 0;
            lbl_803CBBC4._2 = 0;
            lbl_803CBBC4.step = 0;
        }
    }
}

// .text:0x00072D60 size:0x7C
void CaptainSelectPanelCloseStart(UnkTask0C50* task) {
    if (lbl_803CBBC4._2 == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14]._00->_5C = 0x190000;
        lbl_80371C30[task->_14]._00->_68 = 4;
        lbl_80371C30[task->_14 + 1]._00->_5C = 0x190000;
        lbl_80371C30[task->_14 + 1]._00->_68 = 4;
        lbl_803CBBC4._2 = 1;
        lbl_803CBBC4._3 = 1;
    }
}

// .text:0x00072CB4 size:0xAC
void CaptainSelectPanelCloseFinish(UnkTask0C50* task) {
    if (lbl_803CBBC4._3 == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, 0, 0);

        n += isAnimDone(task, 1, 0);
        if (n == 2) {
            lbl_803CBBC4._3 = 0;
            lbl_803CBBC4._2 = 0;
            lbl_803CBBC4.step = 0;
            lbl_803CBBC4._4 = 1;
        }
    }
}

// .text:0x00072A88 size:0x22C
void CaptainSelectPanelPickStart(UnkTask0C50* task) {
    s32 found = -1;
    s32 i;

    if (lbl_803CBBC4._2 == 0 ? TRUE : FALSE) {
        for (i = 0; i < 6; i++) {
            if (lbl_80108EC4[i] == lbl_800FE930[lbl_80361B20._F4][lbl_2_bss_F410._10[0]]) {
                found = i;
                break;
            }
        }
        lbl_80371C30[task->_14 + 2]._00->_5C = lbl_2_data_2AF08[found] << 18;
        lbl_80371C30[task->_14 + 3]._00->_5C = lbl_2_data_2AF08[found] << 18;
        for (i = 0; i < 8; i++) {
            lbl_80371C30[task->_14 + 4 + i]._00->_5C = lbl_803C6724.character[0][1 + i] << 16;
        }
        lbl_803CBBC4._2 = 1;
        lbl_803CBBC4._3 = 1;
    }
}

// .text:0x00072A58 size:0x30
void CaptainSelectPanelPickFinish(void) {
    if (lbl_803CBBC4._3 == 1 ? TRUE : FALSE) {
        lbl_803CBBC4._3 = 0;
        lbl_803CBBC4._2 = 0;
        lbl_803CBBC4.step = 0;
    }
}

// .text:0x000729E0 size:0x78
void fn_2_729E0(UnkTask0C50* task) {
    if (lbl_803CBBC4._2 == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14]._00->_5C = 0x190000;
        lbl_80371C30[task->_14]._00->_68 = 1;
        lbl_80371C30[task->_14 + 1]._00->_5C = 0x190000;
        lbl_80371C30[task->_14 + 1]._00->_68 = 1;
        lbl_803CBBC4._2 = 1;
        lbl_803CBBC4._3 = 1;
    }
}

// .text:0x0007293C size:0xA4
void fn_2_7293C(UnkTask0C50* task) {
    if (lbl_803CBBC4._3 == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, 0, 25);

        n += isAnimDone(task, 1, 25);
        if (n == 2) {
            lbl_803CBBC4._3 = 0;
            lbl_803CBBC4._2 = 0;
            lbl_803CBBC4.step = 0;
        }
    }
}

// .text:0x000728C0 size:0x7C
void fn_2_728C0(UnkTask0C50* task) {
    if (lbl_803CBBC4._2 == 0 ? TRUE : FALSE) {
        lbl_80371C30[task->_14]._00->_5C = 0x190000;
        lbl_80371C30[task->_14]._00->_68 = 4;
        lbl_80371C30[task->_14 + 1]._00->_5C = 0x190000;
        lbl_80371C30[task->_14 + 1]._00->_68 = 4;
        lbl_803CBBC4._2 = 1;
        lbl_803CBBC4._3 = 1;
    }
}

// .text:0x00072814 size:0xAC
void fn_2_72814(UnkTask0C50* task) {
    if (lbl_803CBBC4._3 == 1 ? TRUE : FALSE) {
        s32 n = isAnimDone(task, 0, 0);

        n += isAnimDone(task, 1, 0);
        if (n == 2) {
            lbl_803CBBC4._3 = 0;
            lbl_803CBBC4._2 = 0;
            lbl_803CBBC4.step = 0;
            lbl_803CBBC4._4 = 1;
        }
    }
}

// .text:0x0007265C size:0x1B8
void TeamRosterShowBanner(void) {
    s32 mode;
    s32 i;
    s32 found = FALSE;

    if (g_d_GameSettings.GameModeSelected == 5 && lbl_803C5EA4._11 == 0) {
        lbl_803C5EA4._11 = 1;
        fn_800B0A5C_insertQueue(ScreenBannerTaskInit, 0x3000);
        fn_800B0A5C_insertQueue(MenuStepHeaderTaskInit, 0x3000);
    }
    for (i = 0; i < 54; i++) {
        if (((u8*)lbl_80361B20._00)[i]) {
            found = TRUE;
            break;
        }
    }
    if (g_d_GameSettings.GameModeSelected != 5) {
        if (found) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        mode = 19;
    }
    lbl_8034E978._00 = mode;
    lbl_8034E978._09 = lbl_8034E978._08;
    lbl_8034E978._08 = lbl_800FEF70[mode].frame;
    fn_800B0A5C_insertQueue(CharSelectGridBuildSprites, 0x3000);
}

// .text:0x00072630 size:0x2C
void TeamRosterReadyMenuOpen(void) {
    fn_800B0A5C_insertQueue(TeamRosterReadyMenuCreate, 0x3000);
}

// .text:0x00072594 size:0x9C
void TeamRosterReadyMenuCreate(void) {
    UnkTask0C50* task = lbl_803CC1B8;
    s32 i;

    SlotTaskCreate(task, lbl_2_data_2AADC);
    for (i = 0; i < 4; i++) {
        SlotObjSetLayerCell(task, i + 7, 1, 0x32, 3 - i);
    }
    SlotObjSetLayerCell(task, 2, 1, 0x35, 0);
    ((UnkTask0C50*)lbl_803CC1B8)->_00 = TeamRosterReadyMenuTask;
}

// .text:0x0007207C size:0x518
void TeamRosterReadyMenuTask(void) {
    UnkTask0C50* task = lbl_803CC1B8;
    s32 i;

    switch (lbl_803C66B0.step[0]) {
    case 0x1E:
        if (lbl_803C66B0.rows[5].port[0] == 0 ? TRUE : FALSE) {
            lbl_80371C30[task->_14]._00->_5C = 0;
            lbl_80371C30[task->_14]._00->_68 = 1;
            lbl_80371C30[task->_14 + 2]._00->_68 = 1;
            for (i = 0; i < 4; i++) {
                lbl_80371C30[3 + task->_14 + i]._00->_58 &= ~0xFF;
            }
            lbl_80371C30[3 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_68 = 1;
            lbl_80371C30[3 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_58 = (lbl_80371C30[3 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_58 & ~0xFF) | 0xFF;
            lbl_80371C30[7 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_5C = 0;
            lbl_80371C30[7 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_68 = 1;
            fn_800626EC(0);
            lbl_803C66B0.rows[5].port[0] = 1;
        }
        if (lbl_803C66B0.rows[5].port[0] == 1) {
            s32 n = isAnimDone(task, 0, 0x16);

            n += isAnimDone(task, lbl_803CB8D0[lbl_2_bss_F410._4C] + 7, 5);
            if (n == 2) {
                lbl_803C66B0.step[1] = 0;
                PadUnlock(0);
                lbl_803C66B0.rows[5].port[0] = 2;
            }
        }
        break;
    case 0x1F:
        if (lbl_803C66B0.rows[5].port[0] == 0 ? TRUE : FALSE) {
            lbl_80371C30[task->_14]._00->_68 = 1;
            fn_800626EC(0);
            lbl_803C66B0.rows[5].port[0] = 1;
        }
        if (lbl_803C66B0.rows[5].port[0] == 1) {
            if (SlotObjStopAtFrame(task, 0, 0x1C)) {
                PadUnlock(0);
                lbl_803C66B0.rows[5].port[0] = 2;
            }
        }
        break;
    case 0x20:
        if (lbl_803C66B0.rows[5].port[0] == 0 ? TRUE : FALSE) {
            for (i = 0; i < 4; i++) {
                lbl_80371C30[3 + task->_14 + i]._00->_68 = 0;
                lbl_80371C30[7 + task->_14 + i]._00->_68 = 0;
                lbl_80371C30[3 + task->_14 + i]._00->_5C = 0;
                lbl_80371C30[7 + task->_14 + i]._00->_5C = 0;
                lbl_80371C30[3 + task->_14 + i]._00->_58 &= ~0xFF;
            }
            lbl_80371C30[3 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_68 = 1;
            lbl_80371C30[3 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_58 = (lbl_80371C30[3 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_58 & ~0xFF) | 0xFF;
            lbl_80371C30[7 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_5C = 0;
            lbl_80371C30[7 + task->_14 + lbl_803CB8D0[lbl_2_bss_F410._4C]]._00->_68 = 1;
            fn_800626EC(0);
            lbl_803C66B0.rows[5].port[0] = 1;
        }
        if (lbl_803C66B0.rows[5].port[0] == 1) {
            if (SlotObjStopAtFrame(task, lbl_803CB8D0[lbl_2_bss_F410._4C] + 7, 5)) {
                PadUnlock(0);
                lbl_803C66B0.rows[5].port[0] = 2;
            }
        }
        break;
    case 0x21:
        if (lbl_803C66B0.rows[5].port[0] == 0 ? TRUE : FALSE) {
            lbl_80371C30[task->_14]._00->_68 = 1;
            fn_800626EC(0);
            lbl_803C66B0.rows[5].port[0] = 1;
        }
        if (lbl_803C66B0.rows[5].port[0] == 1) {
            PadUnlock(0);
            lbl_803C66B0.rows[5].port[0] = 2;
        }
        break;
    }
    if (lbl_8034E9A0._472A == 1) {
        lbl_8034E9A0._472A = 0xFF;
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}
