#include "header_rep_data.h"
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/mission_state.h"
#include "static/text_state.h"
#include "static/save_flags.h"
#include "static/scene.h"
#include "static/heap.h"
#include "menus/catalog_menu.h"
#include "menus/work.h"
#include "menus/scene.h"
#include "menus/yd_step.h"
#include "menus/challenge_map.h"
#include "menus/map_walkers.h"
#include "menus/menu_camera.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/vec.h"
#include "musyx/musyx.h"
#include "string.h"
#include "menus/rep_08E8.h"
#include "menus/menu_models.h"
#include "static/screen_fade.h"
#include "static/static_80062578.h"
#include "static/sound_bank.h"
#include "static/dvd_work.h"
#include "static/sound_system.h"
#include "static/game_rules_menu.h"
#include "static/model.h"
#include "static/load_queue.h"
#include "static/model_work.h"
#include "static/spani_enums.h"
#include "menus/menu_enums.h"

typedef struct MenuTask0A58 {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ struct MenuTask0A58* _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ u8 _12[0x14 - 0x12];
    /* 0x14 */ u16 _14;
    /* 0x16 */ s16 _16;
    /* 0x18 */ s16 _18;
    /* 0x1A */ s16 _1A;
    /* 0x1C */ u16 _1C;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ u8 _20[0x28 - 0x20];
    /* 0x28 */ s8 _28;
} MenuTask0A58;

// One cell of a menu grid, copied from a MenuEntry0A58
typedef struct MenuEntry0A58 {
    /* 0x0 */ void (*fn)(MenuTask0A58* task, MenuItem0A58* item);
    /* 0x4 */ s16 _04; // column
    /* 0x6 */ s16 _06;
    /* 0x8 */ s16 _08; // row
    /* 0xA */ s16 _0A;
    /* 0xC */ s16 _0C;
    /* 0xE */ s16 _0E;
} MenuEntry0A58; // size: 0x10

typedef struct AramEntry0A58 {
    /* 0x0 */ u32 _0[4];
} AramEntry0A58; // size: 0x10

typedef struct MenuSprite0A58 {
    /* 0x00 */ u8 _00[0x54];
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x68 - 0x60];
    /* 0x68 */ u8 _68;
} MenuSprite0A58;

typedef struct MenuSpriteRef0A58 {
    /* 0x0 */ MenuSprite0A58* _00;
    /* 0x4 */ u8 _04[0x8 - 0x4];
} MenuSpriteRef0A58; // size: 0x8

extern void* gCurrentTask;
extern MenuSpriteRef0A58 gSlotTable[];
extern void* lbl_2_bss_1A8244;

extern struct {
    /* 0x0000 */ u8 _0000[0x44F2];
    /* 0x44F2 */ u8 _44F2;
} *gMissionTracker;

extern u8 gSfxVolumes[0x10];

extern void SpaniFree(s32);
extern int SpaniLoad(AramEntry0A58* entry, int count);
extern void SlotObjMoveToKeyPos(MenuTask0A58* task, s32, s32, s32);
extern void TextClearAllSlots(void);
extern void TextSetPadMask(s32, s32, s32, s32);
extern u16 TextCreateForObject(MenuTask0A58* task, s32, u16, s32, s32, s32);
extern void TextSetString(s32 id, s32, s32);
extern void SlotObjSetLayerCell(MenuTask0A58* task, s32, s32, s32, s32);
extern u32 SlotObjGetKeyValue(MenuTask0A58* task, s32, s32, s32);
extern void TextReleaseTaskRefs(MenuTask0A58* task);

// challenge_map's header declares these two stubs void(void); the callers here pass an index

static u32 lbl_2_data_1F8F0[0xB1] = {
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
s16 lbl_2_data_1FBB4[0xE8] = {
    0x00E8, 0x00EA, 0x00EB, 0x00EC, 0x00ED, 0x00EF, 0x00F0, 0x00F1, 0x00F2, 0x00F3, 0x00F4, 0x00F5,
    0x00F8, 0x00F9, 0x00FF, 0x0101, 0x0103, 0x0104, 0x0105, 0x0106, 0x0107, 0x0109, 0x010A, 0x010B,
    0x010C, 0x010D, 0x010E, 0x0111, 0x0112, 0x0113, 0x0115, 0x0116, 0x0117, 0x0119, 0x011A, 0x011B,
    0x011C, 0x011D, 0x011E, 0x011F, 0x0120, 0x0121, 0x0122, 0x0123, 0x0124, 0x0125, 0x0126, 0x0128,
    0x0129, 0x012A, 0x012B, 0x012C, 0x012D, 0x012E, 0x012F, 0x0130, 0x0131, 0x0133, 0x0134, 0x0135,
    0x0136, 0x0137, 0x0138, 0x0139, 0x013B, 0x013C, 0x013D, 0x013E, 0x013F, 0x0140, 0x0142, 0x0143,
    0x0144, 0x0145, 0x0146, 0x0147, 0x0148, 0x0149, 0x014A, 0x014B, 0x014C, 0x014D, 0x014E, 0x0150,
    0x0159, 0x015A, 0x015C, 0x015D, 0x015E, 0x015F, 0x0160, 0x0161, 0x0162, 0x0163, 0x0164, 0x0165,
    0x0166, 0x0167, 0x0168, 0x0169, 0x016A, 0x016B, 0x016D, 0x016E, 0x016F, 0x0170, 0x0171, 0x0172,
    0x0173, 0x0174, 0x0175, 0x0176, 0x0178, 0x0179, 0x017B, 0x017C, 0x017D, 0x017E, 0x017F, 0x0180,
    0x0183, 0x0185, 0x0187, 0x0188, 0x0189, 0x018A, 0x018B, 0x018C, 0x018D, 0x018F, 0x0190, 0x0191,
    0x0192, 0x0194, 0x0195, 0x0196, 0x0197, 0x0198, 0x0199, 0x019A, 0x019B, 0x019C, 0x019D, 0x019E,
    0x01A1, 0x01A4, 0x01A6, 0x01A7, 0x01A8, 0x01A9, 0x01AA, 0x01AC, 0x01AD, 0x01AE, 0x01AF, 0x01B0,
    0x01B1, 0x01B2, 0x01B3, 0x01B4, 0x01B5, 0x01B6, 0x01B8, 0x01B9, 0x01BA, 0x01BC, 0x01BE, 0x01BF,
    0x01C0, 0x01C2, 0x01C3, 0x01C4, 0x01C5, 0x01C7, 0x01C9, 0x01CD, 0x01CE, 0x01CF, 0x01D0, 0x01D2,
    0x01D3, 0x01D4, 0x01D5, 0x01D7, 0x01DA, 0x01DB, 0x01DC, 0x01DD, 0x01DE, 0x01DF, 0x01E0, 0x01E1,
    0x01E3, 0x01E5, 0x01E6, 0x01E8, 0x01E9, 0x01EA, 0x01EB, 0x01ED, 0x01EF, 0x01F0, 0x01F2, 0x01F7,
    0x01F8, 0x01F9, 0x01FA, 0x01FB, 0x01FC, 0x01FD, 0x01FE, 0x01FF, 0x0200, 0x0201, 0x0202, 0x0203,
    0x0204, 0x0205, 0x0206, 0x0207, 0x0208, 0x0209, 0x020A, 0x020B, 0x020C, 0x020D, 0x020E, 0x020F,
    0x0210, 0x0211, 0x0212, 0x0000,
};
static s16 lbl_2_data_1FD84[0xE8] = {
    0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0005, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0009,
    0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0002, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001,
    0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002,
    0x0002, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0002, 0x0002, 0x0001, 0x0001,
    0x0002, 0x0001, 0x0001, 0x0001, 0x0002, 0x0002, 0x0001, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001,
    0x0001, 0x0001, 0x0002, 0x0003, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0001, 0x0002, 0x0001, 0x0001, 0x0002, 0x0005, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001, 0x0001,
    0x0001, 0x0001, 0x0001, 0x0000,
};
static s16 lbl_2_data_1FF54[12] = {
    0x0000, 0x001A, 0x0034, 0x006A, 0x008C, 0x0091, 0x00C1, 0x00C3, 0x00C4, 0x00D2, 0x00D5, 0x0000,
};
static char lbl_2_data_1FF6C[12][2] = {
    "A", "K", "S", "T", "N", "H", "M", "Y", "R", "W", "D", "",
};
AramEntry0A58 lbl_2_data_1FF84 = { {
    0x0000040B, 0x4000A820, 0x18ED3800, 0x00003758,
} };
AramEntry0A58 lbl_2_data_1FF94[2] = {
    { { 0x00000000, 0x00006526, 0x08EAE000, 0x00006528 } },
    { { 0x0000040B, 0x40036CD8, 0x1945F800, 0x00023828 } },
};
u32 lbl_2_data_1FFB4[0x188] = {
    0x00000013, 0x00000000, 0x00000000, 0xFFFFFF00, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000123, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x001400FF, 0x01000000, 0x00000000, 0x00010000,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x001100FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000000D, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x001300FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000011, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000800FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001A, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001A, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001A, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001A, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001A, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000012, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000010, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001B, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001B, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001D, 0x42C80000, 0x42480000, 0xFFFFFFFF, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000014, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000500FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000017, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000013, 0x00000000, 0x00000000, 0xFFFFFF00, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000016, 0x00000000, 0x00000000, 0xFFFFFF00, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0000001C, 0x00000000, 0x00000000, 0xFFFFFF00, 0x000600FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000019, 0x00000000, 0x00000000, 0xFFFFFF00, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000015, 0x00000000, 0x00000000, 0xFFFFFF00, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000F, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000F, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000F, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000007, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000700FF, 0x0A000000, 0x00000000, 0x00010000,
    0x00000006, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0007002B, 0x0A000000, 0x00000000, 0x00010000,
    0x00000008, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0007002B, 0x0A000000, 0x00000000, 0x00010000,
    0x00000009, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0007002D, 0x0A000000, 0x00000000, 0x00010000,
    0x00000009, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x0007002D, 0x0A000000, 0x00000000, 0x00010001,
    0x00030000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};
static MenuEntry0A58 lbl_2_data_205D4[43] = {
    { GridCellHideObj, 0x0000, 0x0000, 0x0000, 0x001B, 0x0000, 0x0000 },
    { GridCellStateOnly, 0x0001, 0x0000, 0x0000, 0x0001, 0x0000, 0x0000 },
    { GridCellInOutAnimObj2, 0x0002, 0x0000, 0x0000, 0x0002, 0x0000, 0x0000 },
    { GridCellInOutAnimObj3, 0x0003, 0x0000, 0x0000, 0x0003, 0x0000, 0x0000 },
    { GridCellInOutAnimObj4, 0x0004, 0x0000, 0x0003, 0x0004, 0x0000, 0x0000 },
    { GridCellListRow, 0x0005, 0x0000, 0x0003, 0x0005, 0x0000, 0x0000 },
    { GridCellListRow, 0x0006, 0x0001, 0x0003, 0x0006, 0x0000, 0x0000 },
    { GridCellListRow, 0x0007, 0x0002, 0x0003, 0x0007, 0x0000, 0x0000 },
    { GridCellListRow, 0x0008, 0x0003, 0x0003, 0x0008, 0x0000, 0x0000 },
    { GridCellListRow, 0x0009, 0x0004, 0x0003, 0x0009, 0x0000, 0x0000 },
    { GridCellInOutAnimObj10, 0x000A, 0x0000, 0x0002, 0x000A, 0x0000, 0x0000 },
    { GridCellShowIfMultiPage, 0x000B, 0x0000, 0x0003, 0x000B, 0x0000, 0x0000 },
    { GridCellInOutAnimObj12, 0x000C, 0x0000, 0x0003, 0x000C, 0x0000, 0x0000 },
    { GridCellInOutAnimObj13, 0x000D, 0x0001, 0x0003, 0x000D, 0x0000, 0x0000 },
    { GridCellListCursor, 0x000E, 0x0000, 0x0005, 0x000E, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x000F, 0x0000, 0x0000, 0x000F, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0010, 0x0001, 0x0000, 0x0010, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0011, 0x0002, 0x0000, 0x0011, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0012, 0x0003, 0x0000, 0x0012, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0013, 0x0004, 0x0000, 0x0013, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0014, 0x0005, 0x0000, 0x0014, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0015, 0x0006, 0x0000, 0x0015, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0016, 0x0007, 0x0000, 0x0016, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0017, 0x0008, 0x0000, 0x0017, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0018, 0x0009, 0x0000, 0x0018, 0x0000, 0x0000 },
    { GridCellCatalogTab, 0x0019, 0x000A, 0x0000, 0x0019, 0x0000, 0x0000 },
    { GridCellTabCursor, 0x001A, 0x0000, 0x0004, 0x001A, 0x0000, 0x0000 },
    { GridCellTextId215, 0x001B, 0x0000, 0x0002, 0x0020, 0x0006, 0x0000 },
    { GridCellTextId215, 0x001C, 0x0001, 0x0002, 0x0021, 0x0007, 0x0000 },
    { GridCellTextId213, 0x001D, 0x0000, 0x0002, 0x0022, 0x0000, 0x0000 },
    { GridCellTextId213, 0x001E, 0x0001, 0x0002, 0x0023, 0x0001, 0x0000 },
    { GridCellTextPageNumber, 0x001F, 0x0000, 0x0003, 0x0024, 0x0002, 0x0000 },
    { GridCellTextWrappedNumber, 0x0020, 0x0000, 0x0003, 0x0025, 0x0000, 0x0000 },
    { GridCellTextWrappedNumber, 0x0021, 0x0001, 0x0003, 0x0026, 0x0001, 0x0000 },
    { GridCellTextWrappedNumber, 0x0022, 0x0002, 0x0003, 0x0027, 0x0002, 0x0000 },
    { GridCellTextWrappedNumber, 0x0023, 0x0003, 0x0003, 0x0028, 0x0003, 0x0000 },
    { GridCellTextWrappedNumber, 0x0024, 0x0004, 0x0003, 0x0029, 0x0004, 0x0000 },
    { GridCellTextTableNumber, 0x0025, 0x0000, 0x0003, 0x002A, 0x0008, 0x0000 },
    { GridCellPagedEntryAnim, 0x0026, 0x0000, 0x0006, 0x002B, 0x0000, 0x0000 },
    { GridCellShowDelayedHide, 0x0027, 0x0000, 0x0006, 0x002C, 0x0000, 0x0000 },
    { GridCellPageFlipAnim, 0x0028, 0x0000, 0x0006, 0x002D, 0x0000, 0x0000 },
    { GridCellPageCountFrame, 0x0029, 0x0000, 0x0006, 0x002E, 0x0000, 0x0000 },
    { GridCellPageIndexFrame, 0x002A, 0x0000, 0x0006, 0x002F, 0x0000, 0x0000 },
};

// Nothing reads it; it fills the unit's .bss range after lbl_2_bss_9E10
static u8 lbl_2_bss_9E14[0x354];
s8 lbl_2_bss_9E10;

// .text:0x00058510 size:0x2C
void GridCellHideObj(MenuTask0A58* task, MenuItem0A58* item) {
    gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
}

// .text:0x00058470 size:0xA0
void GridCellStateOnly(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00058328 size:0x148
void GridCellInOutAnimObj2(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x000581E0 size:0x148
void GridCellInOutAnimObj3(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00058098 size:0x148
void GridCellInOutAnimObj4(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00057F50 size:0x148
void GridCellInOutAnimObj10(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00057BF8 size:0x358
void GridCellListRow(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
        SlotObjMoveToKeyPos(task, 0x1E, item->_0A, item->_0A + 5);
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWING;
        break;
    case MENU_CELL_STATE_SHOWING:
        if (gMenuScene->_1976FA == item->_0A) {
            if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) >= 0x14) {
                gSlotTable[task->_14 + item->_0E]._00->_5C = 0x140000;
                gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
                item->_04 = MENU_CELL_STATE_SHOWN;
            }
        } else {
            if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) >= 0xA) {
                gSlotTable[task->_14 + item->_0E]._00->_5C = 0xA0000;
                gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
                item->_04 = MENU_CELL_STATE_SHOWN;
            }
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        if (gMenuScene->_1976FA == item->_0A) {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) >= 0x14) {
                gSlotTable[task->_14 + item->_0E]._00->_5C = 0x140000;
            }
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) <= 0xA) {
                gSlotTable[task->_14 + item->_0E]._00->_5C = 0xA0000;
            }
        }
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) == 0) {
            gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
        }
        break;
    case 1:
    case 4:
        break;
    }
}

// .text:0x000579B4 size:0x244
void GridCellShowIfMultiPage(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] >= 2) {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_SHOWN:
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] >= 2) {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 1:
        break;
    }
}

// .text:0x0005786C size:0x148
void GridCellInOutAnimObj12(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00057724 size:0x148
void GridCellInOutAnimObj13(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 8:
    case 1:
    case 0x24:
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x0005754C size:0x1D8
void GridCellListCursor(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        SlotObjMoveToKeyPos(task, 0x1D, gMenuScene->_1976FA, 0xE);
        gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_SHOWN:
        SlotObjMoveToKeyPos(task, 0x1D, gMenuScene->_1976FA, 0xE);
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 4:
    case 1:
        break;
    }
}

// .text:0x00057294 size:0x2B8
void GridCellCatalogTab(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        SlotObjMoveToKeyPos(task, 0x1B, item->_0A, item->_0A + 0xF);
        gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
        SlotObjSetLayerCell(task, item->_0E, 1, 0x15, item->_0A);
        item->_06 = item->_0A;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        if (item->_06-- <= 0) {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            item->_04 = MENU_CELL_STATE_SHOWING;
        }
        break;
    case MENU_CELL_STATE_SHOWING:
        if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) >= 5) {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
            item->_04 = MENU_CELL_STATE_SHOWN;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        if (gMenuScene->_1976F4 == item->_0A) {
            if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) >= 0xF) {
                gSlotTable[task->_14 + item->_0E]._00->_5C = 0xF0000;
            } else {
                gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        } else {
            if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) <= 5) {
                gSlotTable[task->_14 + item->_0E]._00->_5C = 0x50000;
            } else {
                gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 1:
    case 4:
        break;
    }
}

// .text:0x000570E4 size:0x1B0
void GridCellTabCursor(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        SlotObjMoveToKeyPos(task, 0x1C, gMenuScene->_1976F4, 0x1A);
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_SHOWN:
        SlotObjMoveToKeyPos(task, 0x1C, gMenuScene->_1976F4, 0x1A);
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case 1:
        break;
    }
}

// .text:0x00056E8C size:0x258
void GridCellTextId215(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_12 = 0;
        item->_14 = TextCreateForObject(task, item->_0E, item->_10, 2, 0x215, 0);
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        TextSetString(item->_14, 2, item->_0A + 0x215);
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_SHOWING;
        break;
    case MENU_CELL_STATE_SHOWING:
        item->_12 += (0xFF - item->_12) / 4;
        item->_12++;
        if (item->_12 > 0xFF) {
            item->_12 = 0xFF;
        }
        if (item->_12 >= 0xFF) {
            item->_04 = MENU_CELL_STATE_SHOWN;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        item->_12 += -item->_12 / 4;
        item->_12--;
        if (item->_12 < 0) {
            item->_12 = 0;
        }
        break;
    case 1:
    case 4:
        break;
    }
    gText.boxes[item->_14].alignX = 1;
    gSlotTable[task->_14 + item->_0E]._00->_58 = item->_12 | (gSlotTable[task->_14 + item->_0E]._00->_58 & 0xFFFFFF00);
}

// .text:0x00056C34 size:0x258
void GridCellTextId213(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_12 = 0;
        item->_14 = TextCreateForObject(task, item->_0E, item->_10, 2, 0x213, 0);
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        TextSetString(item->_14, 2, item->_0A + 0x213);
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_SHOWING;
        break;
    case MENU_CELL_STATE_SHOWING:
        item->_12 += (0xFF - item->_12) / 4;
        item->_12++;
        if (item->_12 > 0xFF) {
            item->_12 = 0xFF;
        }
        if (item->_12 >= 0xFF) {
            item->_04 = MENU_CELL_STATE_SHOWN;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        item->_12 += -item->_12 / 4;
        item->_12--;
        if (item->_12 < 0) {
            item->_12 = 0;
        }
        break;
    case 1:
    case 4:
        break;
    }
    gText.boxes[item->_14].alignX = 1;
    gSlotTable[task->_14 + item->_0E]._00->_58 = item->_12 | (gSlotTable[task->_14 + item->_0E]._00->_58 & 0xFFFFFF00);
}

// .text:0x0005699C size:0x298
void GridCellTextPageNumber(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);
    s16 n;

    if (state != -1) {
        item->_04 = state;
    }
    n = gMenuScene->_1976FE + gMenuScene->_1976FA;
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_12 = 0;
        item->_14 = TextCreateForObject(task, item->_0E, item->_10, 2, 0, 0);
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        TextSetString(item->_14, 2, n);
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        TextSetString(item->_14, 2, n);
        item->_04 = MENU_CELL_STATE_SHOWING;
        break;
    case MENU_CELL_STATE_SHOWING:
        item->_12 += (0xFF - item->_12) / 4;
        item->_12++;
        if (item->_12 > 0xFF) {
            item->_12 = 0xFF;
        }
        if (item->_12 >= 0xFF) {
            item->_04 = MENU_CELL_STATE_SHOWN;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        TextSetString(item->_14, 2, n);
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        item->_12 += -item->_12 / 4;
        item->_12--;
        if (item->_12 < 0) {
            item->_12 = 0;
        }
        break;
    case 1:
    case 4:
        break;
    }
    gText.boxes[item->_14].alignX = 1;
    gSlotTable[task->_14 + item->_0E]._00->_58 = item->_12 | (gSlotTable[task->_14 + item->_0E]._00->_58 & 0xFFFFFF00);
}

// .text:0x00056688 size:0x314
void GridCellTextWrappedNumber(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);
    s16 n;
    u32 color;

    if (state != -1) {
        item->_04 = state;
    }
    n = (gMenuScene->_1976FE + item->_0A) % gMenuScene->_19772E;
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_12 = 0;
        item->_14 = TextCreateForObject(task, item->_0E, item->_10, 2, 0, 1);
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        TextSetString(item->_14, 2, n);
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        TextSetString(item->_14, 2, n);
        item->_04 = MENU_CELL_STATE_SHOWING;
        break;
    case MENU_CELL_STATE_SHOWING:
        item->_12 += (0xFF - item->_12) / 4;
        item->_12++;
        if (item->_12 > 0xFF) {
            item->_12 = 0xFF;
        }
        if (item->_12 >= 0xFF) {
            item->_04 = MENU_CELL_STATE_SHOWN;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        TextSetString(item->_14, 2, n);
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        item->_12 += -item->_12 / 4;
        item->_12--;
        if (item->_12 < 0) {
            item->_12 = 0;
        }
        break;
    case 1:
    case 4:
        break;
    }
    if (item->_0A == gMenuScene->_1976FA) {
        color = SlotObjGetKeyValue(task, 0x25, 0, 1);
    } else {
        color = SlotObjGetKeyValue(task, 0x26, 0, 0);
    }
    gSlotTable[task->_14 + item->_0E]._00->_58 = (gSlotTable[task->_14 + item->_0E]._00->_58 & 0xFF) | (color & 0xFFFFFF00);
    gText.boxes[item->_14].alignX = 0;
    gSlotTable[task->_14 + item->_0E]._00->_58 = item->_12 | (gSlotTable[task->_14 + item->_0E]._00->_58 & 0xFFFFFF00);
}

// .text:0x000563C0 size:0x2C8
void GridCellTextTableNumber(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);
    s16 n;

    if (state != -1) {
        item->_04 = state;
    }
    n = gMenuScene->_197822 + lbl_2_data_1FBB4[gMenuScene->_1976FE + gMenuScene->_1976FA];
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_12 = 0;
        item->_14 = TextCreateForObject(task, item->_0E, item->_10, 2, lbl_2_data_1FBB4[0], 0);
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
        TextSetString(item->_14, 2, n);
        gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        TextSetString(item->_14, 2, n);
        item->_04 = MENU_CELL_STATE_SHOWING;
        break;
    case MENU_CELL_STATE_SHOWING:
        item->_12 += (0xFF - item->_12) / 4;
        item->_12++;
        if (item->_12 > 0xFF) {
            item->_12 = 0xFF;
        }
        if (item->_12 >= 0xFF) {
            item->_04 = MENU_CELL_STATE_SHOWN;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        TextSetString(item->_14, 2, n);
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        item->_12 += -item->_12 / 4;
        item->_12--;
        if (item->_12 < 0) {
            item->_12 = 0;
        }
        break;
    case 1:
    case 4:
        break;
    }
    gText.boxes[item->_14].alignX = 0;
    gText.boxes[item->_14].alignY = 1;
    gSlotTable[task->_14 + item->_0E]._00->_58 = item->_12 | (gSlotTable[task->_14 + item->_0E]._00->_58 & 0xFFFFFF00);
}

// .text:0x00056160 size:0x260
void GridCellPagedEntryAnim(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
    case 8:
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] > 1) {
            gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        }
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] > 1) {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            item->_04 = MENU_CELL_STATE_CLOSING;
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        break;
    case MENU_CELL_STATE_CLOSING:
        if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) == 0) {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
            item->_04 = MENU_CELL_STATE_CLOSE_DONE;
        }
        break;
    case MENU_CELL_STATE_CLOSE_DONE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        break;
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00055FD8 size:0x188
void GridCellShowDelayedHide(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
    case 8:
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] > 1) {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
        }
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        item->_06 = 10;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        if (item->_06-- <= 0) {
            gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00055DD8 size:0x200
void GridCellPageFlipAnim(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
    case 8:
    case 17:
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] > 1) {
            gSlotTable[task->_14 + item->_0E]._00->_5C = 0;
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        } else {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        if ((gSlotTable[task->_14 + item->_0E]._00->_5C >> 16) == 0) {
            gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
            item->_04 = MENU_CELL_STATE_CLOSE_DONE;
        }
        break;
    case MENU_CELL_STATE_CLOSE_DONE:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        break;
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00055C5C size:0x17C
void GridCellPageCountFrame(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);
    s16 n;

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
    case 8:
    case 17:
        n = lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE];
        if (n > 1) {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + item->_0E]._00->_5C = (n - 1) << 16;
        }
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        item->_06 = 10;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        if (item->_06-- <= 0) {
            gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00055AD4 size:0x188
void GridCellPageIndexFrame(MenuTask0A58* task, MenuItem0A58* item) {
    s16 state = GridCellRequestedState(item);

    if (state != -1) {
        item->_04 = state;
    }
    switch (item->_04) {
    case MENU_CELL_STATE_RESET:
        gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        item->_04 = MENU_CELL_STATE_HIDDEN;
        break;
    case MENU_CELL_STATE_SHOW:
    case 8:
    case 17:
        if (lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] > 1) {
            gSlotTable[task->_14 + item->_0E]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + item->_0E]._00->_5C = gMenuScene->_197822 << 16;
        }
        item->_04 = MENU_CELL_STATE_SHOWN;
        break;
    case MENU_CELL_STATE_CLOSE:
        item->_06 = 10;
        item->_04 = MENU_CELL_STATE_CLOSING;
        break;
    case MENU_CELL_STATE_CLOSING:
        if (item->_06-- <= 0) {
            gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        break;
    case MENU_CELL_STATE_SHOWN:
        break;
    }
}

// .text:0x00055A40 size:0x94
void CatalogReleaseAssets(void) {
    gMenuScene->_1972BC = 1;
    MenuRestoreHeapBounds();
    ModelSystemReset();
    PopSoundGroupsToBase();
    HeapFreeLow(gSoundSystem.groups[4]);
    SpaniFree(10);
    if (gText.fonts[2] != NULL) {
        HeapFreeLow(gText.fonts[2]);
        gText.fonts[2] = NULL;
    }
    lbl_2_bss_1A823C->_34 = 0;
}

// .text:0x0005597C size:0xC4
s32 CatalogTabOfEntry(void) {
    s32 result;
    s32 n = gMenuScene->_1976FE + gMenuScene->_1976FA;

    if (n < 0x1A) {
        result = 0;
    } else if (n < 0x34) {
        result = 1;
    } else if (n < 0x6A) {
        result = 2;
    } else if (n < 0x8C) {
        result = 3;
    } else if (n < 0x91) {
        result = 4;
    } else if (n < 0xC1) {
        result = 5;
    } else if (n < 0xC3) {
        result = 6;
    } else if (n < 0xC4) {
        result = 7;
    } else if (n < 0xD2) {
        result = 8;
    } else if (n < 0xD5) {
        result = 9;
    } else {
        result = 10;
    }
    return result;
}

// .text:0x00054BB0 size:0xDCC
void CatalogMenuStep(void) {
    TeamSetup* save;
    Vec pos;
    MenuTask0A58* task = gCurrentTask;
    MenuTask0A58* child;

    gMenuScene = &gMenuSceneBuf;
    gMissionTracker = (void*)&starMissionCompletionTracker;
    lbl_2_bss_1A8244 = (void*)lbl_80361B20;
    lbl_2_bss_1A823C = &lbl_800E877C;
    gMenuGrid = &gMenuSceneBuf.main;
    gMenuGrid2 = &gMenuSceneBuf.sub;
    save = &gGameSetup;
    if (gPadStates[gMenuScene->_197863].repeatDelay == 12) {
        gPadStates[gMenuScene->_197863].repeat |= gPadStates[gMenuScene->_197863].held;
    }
    switch (gMenuState->substep) {
    case 0:
        memset(&gMenuSceneBuf, 0, sizeof(gMenuSceneBuf));
        MenuClearGridCells();
        gMenuScene->_197848 = 1;
        MenuCamSetEyePreset(0);
        MenuCamSetFollowTarget(-1);
        MenuCamSetFollowMode(0);
        MenuCamUpdate();
        g_d_GameSettings.StadiumID = 0;
        gMenuScene->_197863 = save->ports[0];
        child = InsertQueue(CatalogAssetsLoadTask, 2);
        child->_28 = 0;
        task->_10 = 0;
        TextSetPadMask(0, -1, -1, -1);
        gMenuState->substep = 1;
        break;
    case 1:
        if (task->_10 == 1) {
            gMenuState->substep = 2;
        }
        break;
    case 2:
        InsertQueue(LoopSound1Task, 2);
        changeScene(1, 6);
        InitMapWalkers();
        InsertQueue(UpdateMapWalkers, 2);
        pos.z = 0.0f;
        pos.y = 0.0f;
        pos.x = 0.0f;
        MapWalkerPlaceAt(0, &pos, 0.0f);
        SetMapWalkerState(0, 0);
        gMenuGrid->_162992 = 0;
        CatalogSpawnGrid();
        gMenuScene->_1976F6 = 0;
        gMenuScene->_1976F4 = 0;
        gMenuState->substep = 3;
        break;
    case 3:
        if (gScreenFade._12 != 0) {
            gMenuGrid->flags[1][0] = 1;
            gMenuGrid->flags[1][1] = 1;
            gMenuGrid->flags[1][2] = 1;
            gMenuGrid->_162600 = 16;
            gMenuState->substep = 4;
        }
        break;
    case 4:
        if (gMenuGrid->_162600-- == 0) {
            gMenuGrid->flags[1][4] = 1;
            gMenuState->substep = 5;
        }
        break;
    case 5:
        if (gPadStates[gMenuScene->_197863].repeat == 1) {
            gMenuScene->_1976F6 = gMenuScene->_1976F4;
            gMenuScene->_1976F4 = (gMenuScene->_1976F4 + 10) % 11;
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        } else if (gPadStates[gMenuScene->_197863].repeat == 2) {
            gMenuScene->_1976F6 = gMenuScene->_1976F4;
            gMenuScene->_1976F4 = (gMenuScene->_1976F4 + 1) % 11;
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
        if (gPadStates[gMenuScene->_197863].pressed & 0x100) {
            gMenuState->substep = 6;
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        } else if (gPadStates[gMenuScene->_197863].pressed & 0x200) {
            gMenuState->substep = 8;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        }
        break;
    case 6:
        gMenuGrid->flags[8][1] = 1;
        gMenuGrid->flags[8][2] = 1;
        gMenuState->substep = 7;
        gMenuGrid->_162600 = 16;
        break;
    case 7:
        if (gMenuGrid->_162600-- == 0) {
            gMenuState->substep = 9;
        }
        break;
    case 8:
        gMenuGrid->_162600 = 20;
        gMenuGrid->flags[8][0] = 1;
        gMenuGrid->flags[8][1] = 1;
        gMenuGrid->flags[8][2] = 1;
        gMenuGrid->flags[8][4] = 1;
        gScreenBanner._05 = 1;
        gMenuState->substep = 16;
        break;
    case 9:
        SetMapWalkerState(0, 17);
        gMenuScene->_19772E = 231;
        gMenuScene->_1976FE = gMenuScene->_197700 = lbl_2_data_1FF54[gMenuScene->_1976F4];
        gMenuScene->_1976FA = gMenuScene->_1976FC = 0;
        gMenuScene->_197822 = 0;
        gMenuGrid->flags[1][1] = 1;
        gMenuGrid->flags[1][3] = 1;
        gMenuGrid->flags[1][6] = 1;
        gMenuGrid->_162600 = 16;
        gMenuState->substep = 10;
        break;
    case 10:
        if (gMenuGrid->_162600-- == 0) {
            gMenuGrid->flags[1][5] = 1;
            gMenuState->substep = 12;
        }
        break;
    case 12:
        if (gPadStates[gMenuScene->_197863].repeat == 1) {
            gMenuScene->_1976F6 = gMenuScene->_1976F4;
            gMenuScene->_1976F4 = (gMenuScene->_1976F4 + 10) % 11;
            gMenuScene->_197700 = gMenuScene->_1976FE;
            gMenuScene->_1976FC = gMenuScene->_1976FA;
            gMenuScene->_1976FE = lbl_2_data_1FF54[gMenuScene->_1976F4];
            gMenuScene->_1976FA = 0;
            gMenuScene->_197822 = 0;
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            gMenuGrid->flags[3][6] = 1;
            gMenuState->substep = 15;
        } else if (gPadStates[gMenuScene->_197863].repeat == 2) {
            gMenuScene->_1976F6 = gMenuScene->_1976F4;
            gMenuScene->_1976F4 = (gMenuScene->_1976F4 + 1) % 11;
            gMenuScene->_197700 = gMenuScene->_1976FE;
            gMenuScene->_1976FC = gMenuScene->_1976FA;
            gMenuScene->_1976FE = lbl_2_data_1FF54[gMenuScene->_1976F4];
            gMenuScene->_1976FA = 0;
            gMenuScene->_197822 = 0;
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            gMenuGrid->flags[3][6] = 1;
            gMenuState->substep = 15;
        } else if (gPadStates[gMenuScene->_197863].repeat == 8 || gPadStates[gMenuScene->_197863].repeat == 4) {
            gMenuScene->_197700 = gMenuScene->_1976FE;
            gMenuScene->_1976FC = gMenuScene->_1976FA;
            MenuListCursorInput(&gMenuScene->_1976FA, &gMenuScene->_1976FE, gMenuScene->_19772E, 5, 9);
            gMenuScene->_1976F4 = CatalogTabOfEntry();
            gMenuScene->_197822 = 0;
            gMenuGrid->flags[3][6] = 1;
            gMenuState->substep = 15;
        } else if ((gPadStates[gMenuScene->_197863].pressed & 0x100) &&
                   lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE] >= 2) {
            gMenuScene->_197822 = (gMenuScene->_197822 + 1) %
                                        lbl_2_data_1FD84[gMenuScene->_1976FA + gMenuScene->_1976FE];
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
            gMenuGrid->flags[6][6] = 1;
        } else if (gPadStates[gMenuScene->_197863].pressed & 0x200) {
            gMenuState->substep = 13;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        }
        break;
    case 13:
        gMenuGrid->flags[8][1] = 1;
        gMenuGrid->flags[8][3] = 1;
        gMenuGrid->flags[8][5] = 1;
        gMenuGrid->flags[8][6] = 1;
        SetMapWalkerState(0, 18);
        gMenuGrid->_162600 = 16;
        gMenuState->substep = 14;
        break;
    case 14:
        if (gMenuGrid->_162600-- == 0) {
            gMenuGrid->flags[1][1] = 1;
            gMenuGrid->flags[1][2] = 1;
            gMenuGrid->_162600 = 16;
            gMenuState->substep = 4;
        }
        break;
    case 15:
        gMenuState->substep = 12;
        break;
    case 16:
        if (gMenuGrid->_162600-- == 0) {
            LoopSound1Stop();
            changeScene(3, 6);
            gMenuState->substep = 17;
        }
        break;
    case 17:
        if (gScreenFade._13 != 0) {
            gModelSystem._307A = 0;
            gMenuGrid->_162992 = 1;
            gMenuGrid2->_32A86 = 1;
            gMenuState->substep = 18;
        }
        break;
    case 18:
        CatalogReleaseAssets();
        MenuSetState_menus(5);
        break;
    case 19:
        child = InsertQueue(CatalogDebugMenuTask, 2);
        child->_28 = 0;
        task->_10 = 0;
        gMenuState->substep = 20;
        break;
    case 20:
        if (task->_10 == 1) {
            gMenuState->substep = 12;
        }
        break;
    }
    CatalogUpdateRender();
}

// .text:0x00054BAC size:0x4
void fn_2_54BAC(void) {}

// .text:0x00054B38 size:0x74
void CatalogUpdateRender(void) {
    if (gModelSystem._307A == 2) {
        if (gMissionTracker->_44F2 != 4) {
            MapWalkersSyncModels();
        }
        MenuApplyCamera();
        if (gMissionTracker->_44F2 != 4) {
            MenuUpdateModels();
        }
    }
    GXSetZCompLoc(GX_FALSE);
}

// .text:0x000549B4 size:0x184
void CatalogAssetsLoadTask(void) {
    MenuTask0A58* task = gCurrentTask;
    MenuTask0A58* child;

    switch (task->_28) {
    case 0:
        gText.fonts[2] = ARAMTransfer(lbl_2_data_1FF94, 0, 1, 0);
        task->_28 = 1;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            FixupOffsetTable(gText.fonts[2]);
            task->_28 = 2;
        }
        break;
    case 2:
        if (SpaniLoad(&lbl_2_data_1FF84, 10) != 0) {
            task->_28 = 3;
        }
        break;
    case 3:
        task->_10 = 0;
        QueueSoundFileLoad(4, CatalogPushSoundGroup);
        task->_28 = 4;
        break;
    case 4:
        if (task->_10 != 0) {
            task->_10 = 0;
            task->_28 = 5;
        }
        break;
    case 5:
        gMenuScene->_197746 = 1;
        child = InsertQueue(CatalogModelLoadTask, 2);
        child->_28 = 0;
        child->_16 = 12;
        task->_10 = 0;
        task->_28 = 6;
        break;
    case 6:
        if (task->_10 == 1) {
            task->_0C->_10 = 1;
            RemoveQueue();
            task->_28 = 0;
        }
        break;
    }
}

// .text:0x00054890 size:0x124
void CatalogSpawnGrid(void) {
    MenuTask0A58* task;

    gScreenBanner._00 = 0x5C;
    gScreenBanner._09 = gScreenBanner._08;
    gScreenBanner._08 = gScreenBannerTable[0x5C].frame;
    InsertQueue(ScreenBannerTaskInit, 0);
    task = InsertQueue(CatalogGridTask, 0);
    task->_1C = 0;
    task->_1E = 0;
    GridSpawnCells(lbl_2_data_205D4, 43);
    gMenuGrid->flags[0][0] = 1;
    gMenuGrid->flags[0][1] = 1;
    gMenuGrid->flags[0][2] = 1;
    gMenuGrid->flags[0][3] = 1;
    gMenuGrid->flags[0][6] = 1;
}

// .text:0x00054874 size:0x1C
void CatalogClearTenCountFlag(void) {
    gMenuScene->_197754 = 0;
}

// .text:0x00054848 size:0x2C
void CatalogSetTenCountFlag(void) {
    gMenuScene->_197754 = 1;
    gMenuScene->_197752 = 10;
}

// .text:0x00054844 size:0x4
void fn_2_54844(void) {}

// .text:0x00054474 size:0x3D0
void MenuClearGridCells(void) {
    MenuItem0A58* item;
    s32 i;
    s32 j;

    for (i = 0; i < 0x46; i++) {
        for (j = 0; j < 0x360; j++) {
            item = &gMenuGrid->items[i][j];
            item->fn = NULL;
            item->_04 = MENU_CELL_STATE_RESET;
            item->_06 = 0;
            item->_10 = 0;
            item->_08 = 0;
            item->_0A = 0;
            item->_0C = 0;
            item->_0E = 0;
            item->_12 = 0;
            item->_14 = 0;
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 0x360; j++) {
            item = &gMenuGrid2->items[i][j];
            item->fn = NULL;
            item->_04 = MENU_CELL_STATE_RESET;
            item->_06 = 0;
            item->_10 = 0;
            item->_08 = 0;
            item->_0A = 0;
            item->_0C = 0;
            item->_0E = 0;
            item->_12 = 0;
            item->_14 = 0;
        }
    }
}

// .text:0x00054354 size:0x120
void GridSpawnCells(MenuEntry0A58* entries, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MenuItem0A58* item = &gMenuGrid->items[entries[i]._08][entries[i]._04];
        item->fn = entries[i].fn;
        item->_08 = entries[i]._04;
        item->_0A = entries[i]._06;
        item->_0C = entries[i]._08;
        item->_0E = entries[i]._0A;
        item->_10 = entries[i]._0C;
    }
}

// .text:0x00054234 size:0x120
void GridInitCellsFromSpawnList(MenuEntry0A58* entries, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        MenuItem0A58* item = &gMenuGrid2->items[entries[i]._08][entries[i]._04];
        item->fn = entries[i].fn;
        item->_08 = entries[i]._04;
        item->_0A = entries[i]._06;
        item->_0C = entries[i]._08;
        item->_0E = entries[i]._0A;
        item->_10 = entries[i]._0C;
    }
}

// .text:0x00054120 size:0x114
void GridClearFlags(void) {
    s32 i;

    for (i = 0; i < 0x46; i++) {
        gMenuGrid->flags[0][i] = 0;
        gMenuGrid->flags[1][i] = 0;
        gMenuGrid->flags[2][i] = 0;
        gMenuGrid->flags[3][i] = 0;
        gMenuGrid->flags[4][i] = 0;
        gMenuGrid->flags[5][i] = 0;
        gMenuGrid->flags[6][i] = 0;
        gMenuGrid->flags[7][i] = 0;
        gMenuGrid->flags[8][i] = 0;
        gMenuGrid->flags[9][i] = 0;
        gMenuGrid->flags[10][i] = 0;
        gMenuGrid->flags[11][i] = 0;
        gMenuGrid->flags[12][i] = 0;
    }
}

// .text:0x0005400C size:0x114
void GridClearAllFlagRows(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        gMenuGrid2->flags[0][i] = 0;
        gMenuGrid2->flags[1][i] = 0;
        gMenuGrid2->flags[2][i] = 0;
        gMenuGrid2->flags[3][i] = 0;
        gMenuGrid2->flags[4][i] = 0;
        gMenuGrid2->flags[5][i] = 0;
        gMenuGrid2->flags[6][i] = 0;
        gMenuGrid2->flags[7][i] = 0;
        gMenuGrid2->flags[8][i] = 0;
        gMenuGrid2->flags[9][i] = 0;
        gMenuGrid2->flags[10][i] = 0;
        gMenuGrid2->flags[11][i] = 0;
        gMenuGrid2->flags[12][i] = 0;
    }
}

// .text:0x00053F88 size:0x84
void GridRunCellCallbacks(MenuTask0A58* task) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x46; i++) {
        for (j = 0; j < 0x360; j++) {
            MenuItem0A58* item = &gMenuGrid->items[i][j];
            if (item->fn != NULL) {
                item->fn(task, item);
            }
        }
    }
}

// .text:0x00053F04 size:0x84
void GridUpdateAllCells(MenuTask0A58* task) {
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 0x360; j++) {
            MenuItem0A58* item = &gMenuGrid2->items[i][j];
            if (item->fn != NULL) {
                item->fn(task, item);
            }
        }
    }
}

// .text:0x00053DF8 size:0x10C
void GridResetCellSlots(MenuTask0A58* task) {
    MenuItem0A58* item;
    s32 i;
    s32 j;

    for (i = 0; i < 0x46; i++) {
        for (j = 0; j < 0x360; j++) {
            item = &gMenuGrid->items[i][j];
            if (item->fn != NULL) {
                gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            }
        }
    }
}

// .text:0x00053CEC size:0x10C
void GridHideAllCellObjs(MenuTask0A58* task) {
    MenuItem0A58* item;
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 0x360; j++) {
            item = &gMenuGrid2->items[i][j];
            if (item->fn != NULL) {
                gSlotTable[task->_14 + item->_0E]._00->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + item->_0E]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            }
        }
    }
}

// .text:0x00053BC8 size:0x124
s16 GridCellRequestedState(MenuItem0A58* item) {
    s32 state = -1;

    if (gMenuGrid->flags[0][item->_0C] != 0) {
        state = 0;
    } else if (gMenuGrid->flags[1][item->_0C] != 0) {
        state = 2;
    } else if (gMenuGrid->flags[8][item->_0C] != 0) {
        state = 5;
    } else if (gMenuGrid->flags[2][item->_0C] != 0) {
        state = 23;
    } else if (gMenuGrid->flags[3][item->_0C] != 0) {
        state = 8;
    } else if (gMenuGrid->flags[4][item->_0C] != 0) {
        state = 11;
    } else if (gMenuGrid->flags[5][item->_0C] != 0) {
        state = 14;
    } else if (gMenuGrid->flags[6][item->_0C] != 0) {
        state = 17;
    } else if (gMenuGrid->flags[7][item->_0C] != 0) {
        state = 20;
    } else if (gMenuGrid->flags[9][item->_0C] != 0) {
        state = 24;
    } else if (gMenuGrid->flags[10][item->_0C] != 0) {
        state = 27;
    } else if (gMenuGrid->flags[11][item->_0C] != 0) {
        state = 30;
    } else if (gMenuGrid->flags[12][item->_0C] != 0) {
        state = 33;
    }
    return state;
}

// .text:0x00053AA4 size:0x124
s16 GridObjRequestedState(MenuItem0A58* item) {
    s32 state = -1;

    if (gMenuGrid2->flags[0][item->_0C] != 0) {
        state = 0;
    } else if (gMenuGrid2->flags[1][item->_0C] != 0) {
        state = 2;
    } else if (gMenuGrid2->flags[8][item->_0C] != 0) {
        state = 5;
    } else if (gMenuGrid2->flags[2][item->_0C] != 0) {
        state = 23;
    } else if (gMenuGrid2->flags[3][item->_0C] != 0) {
        state = 8;
    } else if (gMenuGrid2->flags[4][item->_0C] != 0) {
        state = 11;
    } else if (gMenuGrid2->flags[5][item->_0C] != 0) {
        state = 14;
    } else if (gMenuGrid2->flags[6][item->_0C] != 0) {
        state = 17;
    } else if (gMenuGrid2->flags[7][item->_0C] != 0) {
        state = 20;
    } else if (gMenuGrid2->flags[9][item->_0C] != 0) {
        state = 24;
    } else if (gMenuGrid2->flags[10][item->_0C] != 0) {
        state = 27;
    } else if (gMenuGrid2->flags[11][item->_0C] != 0) {
        state = 30;
    } else if (gMenuGrid2->flags[12][item->_0C] != 0) {
        state = 33;
    }
    return state;
}

// .text:0x0005389C size:0x208
void CatalogGridTask(void) {
    MenuTask0A58* task = gCurrentTask;

    switch (task->_1C) {
    case 0:
        MenuSlotTaskCreate(task, lbl_2_data_1FFB4);
        task->_1C = 1;
        task->_18 = 0;
        break;
    case 1:
        break;
    }
    GridRunCellCallbacks(task);
    GridClearFlags();
    if (gMenuGrid->_162992 != 0) {
        TextReleaseTaskRefs(task);
        TextClearAllSlots();
        MenuSlotTaskRelease(task);
        RemoveQueue();
        task->_1C = 0;
        task->_1E = 0;
        gMenuGrid->_162992 = 0;
    }
}

// .text:0x000535B0 size:0x2EC
void CatalogDebugMenuTask(void) {
    MenuTask0A58* task = gCurrentTask;
    s32 i;

    switch (task->_28) {
    case 0:
        gMenuScene->_1976A4 = 0;
        gMenuScene->_1976A0 = 0;
        task->_28 = 1;
        break;
    case 1:
        DebugMenuCursorInput(2);
        for (i = 0; i < 2; i++) {
            DebugMenuItemStub(i);
            switch (i) {
            case 0:
                if (gMenuScene->_1976A0 == i && ((gPadStates[gMenuScene->_197863].pressed & 0x100) || gPadStates[0].sticks.substickY > 50)) {
                    task->_28 = 3;
                }
                break;
            case 1:
                if (gMenuScene->_1976A0 == i && (gPadStates[gMenuScene->_197863].pressed & 0x102)) {
                    gMenuScene->_19784A = 1;
                    gMenuScene->_197846 = 0;
                    gMenuScene->_197845 = 1;
                    lbl_2_bss_9E10 = 1;
                    task->_28 = 2;
                }
                break;
            }
        }
        if ((gPadStates[gMenuScene->_197863].pressed & 0x200) || gPadStates[0].sticks.substickY > 50) {
            task->_28 = 3;
        }
        break;
    case 2:
        DebugSubMenuCursorInput(1);
        for (i = 0; i < 1; i++) {
            DebugSubMenuItemStub(i);
            switch (i) {
            case 0:
                if (gMenuScene->_1976A4 == i) {
                    if (gPadStates[gMenuScene->_197863].pressed & 0x200) {
                        gMenuScene->_19784A = 0;
                        gMenuScene->_197846 = 0;
                        gMenuScene->_1976A4 = 0;
                        gMenuScene->_197845 = 0;
                        task->_28 = 1;
                    } else if (gPadStates[gMenuScene->_197863].pressed & 0x100) {
                        lbl_2_bss_9E10 ^= 1;
                    } else if (gPadStates[gMenuScene->_197863].pressed & 0x1000) {
                        MenuCamUpdate();
                    }
                    if (lbl_2_bss_9E10 != 0) {
                        MenuDebugGridQueueDraw();
                    }
                }
                break;
            }
        }
        break;
    case 3:
        task->_0C->_10 = 1;
        RemoveQueue();
        task->_28 = 0;
        break;
    }
}
