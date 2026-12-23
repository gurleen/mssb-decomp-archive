#include "game/toy_field_hud.h"
#include "game/hud_state.h"
#include "game/pause_state.h"
#include "static/menu_screen.h"
#include "static/scene.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_2BF8
#include "header_rep_data.h"
#include "game/game_camera.h"
#include "musyx/musyx.h"
#include "game/hud_live_ball.h"
#include "game/hud_elements.h"
#include "game/pause_menu_sprites.h"
#include "game/hud_at_bat.h"
#include "game/minigame_flow.h"
#include "game/m_sound.h"
#include "static/sound_bank.h"
#include "static/spani_enums.h"
#include "game/play_state.h"
#include "static/char_select.h"
#include "static/game_rules_menu.h"

typedef struct SlotTask2BF8 {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0x14 - 0x4];
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 _1C;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ u16 _20;
    /* 0x22 */ u16 _22;
    union {
        /* 0x24 */ u8 _24_arr[4];
        /* 0x24 */ SND_VOICEID voice;
        /* 0x24 */ u16 _24_u16[4];
    };
    /* 0x2C */ u16 _2C[4];
    /* 0x34 */ u8 _34;
    /* 0x35 */ u8 _35;
} SlotTask2BF8;

typedef struct {
    /* 0x00 */ u8 _00[0x48];
    /* 0x48 */ f32 _48;
    /* 0x4C */ f32 _4C;
    /* 0x50 */ u8 _50[0x54 - 0x50];
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x64 - 0x60];
    /* 0x64 */ u16 _64;
    /* 0x66 */ u8 _66;
    /* 0x67 */ u8 _67;
    /* 0x68 */ u8 _68;
    /* 0x69 */ u8 _69;
} SlotSprite2BF8;

typedef struct {
    /* 0x00 */ SlotSprite2BF8* _00;
    /* 0x04 */ u8 _04[0x8 - 0x4];
} SlotTableEntry2BF8; // size: 0x8

// Read by SlotTaskCreate; a _00 of 3 ends the list.
typedef struct {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ s32 _04[3];
    /* 0x10 */ u8 _10[2];
    /* 0x12 */ s16 _12;
    /* 0x14 */ s32 _14[3];
} SlotSpriteDesc2BF8; // size: 0x20

extern u8 gSfxVolumes[0x10];
extern s16 lbl_80109410[8];
extern SlotTableEntry2BF8 gSlotTable[];
extern void* gCurrentTask;

// Screen-edge bands: x from [0] to [1] and from [3] to [2], y from [4] to [5] and from [7] to [6].
extern s16 lbl_3_data_D638[8];
extern u16 lbl_3_data_91AC[8];

extern SlotSpriteDesc2BF8 lbl_3_data_8E68[2];
extern s16 lbl_3_data_8EA8[14];
extern SlotSpriteDesc2BF8 lbl_3_data_8EC4[3];
extern SlotSpriteDesc2BF8 lbl_3_data_8F24[2];
extern SlotSpriteDesc2BF8 lbl_3_data_8F64[3];
extern u16 lbl_3_data_8FC4[4];
extern SlotSpriteDesc2BF8 lbl_3_data_8FCC[2];
extern SlotSpriteDesc2BF8 lbl_3_data_900C[13];
extern u16 lbl_3_data_81DC[0x10];
extern u16 lbl_3_data_81FC[0x39];
extern u8 lbl_3_data_8404[6][15][2];
extern u8 lbl_3_data_84B8[30][2];
extern s16 lbl_3_data_189C4[3][7];

extern void SlotTaskRelease(SlotTask2BF8* task);
extern void SlotTaskCreate(SlotTask2BF8* task, SlotSpriteDesc2BF8* desc);
extern void SlotObjSetLayerCell(SlotTask2BF8* task, s32, s32, s32, s32);
extern void RemoveQueue(void);
extern SlotTask2BF8* InsertQueue(void (*)(void), s32);

// minigame_hud: minigame_hud.h declares SlotObjWaitFrame with minigame_hud's own task type, so these stay local
extern u32 MinigameHudShouldClose(void);
extern u32 SlotObjWaitFrame(SlotTask2BF8* task, s32 i, u32 frame);
extern void MinigameLoadingIconTask(void);
extern void MinigameHowToPlayTask(void);
extern void MinigameResultTopFiveTask(void);
extern void MinigameHowToPlayTitleTask(void);
extern void ToyFieldHudResultUpdate(void);
extern void MinigameCpuCountSelectTask(void);
extern void MinigameCharSelectPanelTask(void);
extern void MinigameMenuHeaderTask(void);

static inline SND_VOICEID playStadiumSound(int id) {
    int stadium = g_d_GameSettings.StadiumID;
    SND_VOICEID voice = sndFXStartEx(lbl_3_data_81DC[stadium] + id,
                                     g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD
                                         ? lbl_3_data_84B8[id][0]
                                         : lbl_3_data_8404[stadium][id][0],
                                     0x3F, 0);

    sndFXCtrl(voice, 0x5B,
              g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD ? lbl_3_data_84B8[id][1]
                                                                      : lbl_3_data_8404[stadium][id][1]);
    return voice;
}

static inline u32 getFrame(SlotTask2BF8* task, u32 i) {
    return gSlotTable[task->_14 + i]._00->_5C >> 16;
}

static inline SlotSprite2BF8* getSprite(SlotTask2BF8* task, u32 i) {
    return gSlotTable[task->_14 + i]._00;
}

// A macro, not an inline: case 2 of ToyFieldSlotsTask indexes with `_14 + 1 + i`, its textual expansion.
#define isSpriteDone(task, i) (gSlotTable[(task)->_14 + i]._00->_69 == 2 ? TRUE : FALSE)

static inline void setScreen(u8 id) {
    gScreenBanner._00 = id;
    gScreenBanner._09 = gScreenBanner._08;
    gScreenBanner._08 = gScreenBannerTable[id].frame;
}

// Several functions reach these tables from one pool base, so most are statics.
static SlotSpriteDesc2BF8 lbl_3_data_19770[6] = {
    { 0, 0xA, { 0, 0, -1 }, { 1, 9 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0xB, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0xC, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0xD, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0xE, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 3 },
};
SlotSpriteDesc2BF8 lbl_3_data_19830[7] = {
    { 0, 1, { 0, 0, -1 }, { 1, 9 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x67, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 2, { 0, 0, -1 }, { 1, 7 }, 1, { 0x0E000000, 0, 0x00010003 } },
    { 0, 2, { 0, 0, -1 }, { 1, 7 }, 1, { 0x0E000000, 0, 0x00010002 } },
    { 0, 2, { 0, 0, -1 }, { 1, 7 }, 1, { 0x0E000000, 0, 0x00010001 } },
    { 0, 2, { 0, 0, -1 }, { 1, 7 }, 1, { 0x0E000000, 0, 0x00010000 } },
    { 3 },
};
static SlotSpriteDesc2BF8 lbl_3_data_19910[3] = {
    { 0, 0x11, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0xF, { 0, 0, -1 }, { 1, 7 }, 0, { 0x0E000000, 0, 0x00010000 } },
    { 3 },
};
static u16 lbl_3_data_19970[4] = { 0x11, 0x12, 0x13, 0x14 };
static u16 lbl_3_data_19978[4] = { 0x87, 0x87, 0x87, 0x87 };
static u16 lbl_3_data_19980[4] = { 0xBE, 0xBE, 0xBE, 0xBE };
SlotSpriteDesc2BF8 lbl_3_data_19988[16] = {
    { 0, 0x1B, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x1E, { 0, 0, -1 }, { 0, 7 }, 0, { 0x0E000000, 0, 0x00010002 } },
    { 0, 0x1E, { 0, 0, -1 }, { 0, 7 }, 0, { 0x0E000000, 0, 0x00010001 } },
    { 0, 0x1E, { 0, 0, -1 }, { 0, 7 }, 0, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x1C, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x1A, { 0, 0, -1 }, { 0, 7 }, 1, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x1A, { 0, 0, -1 }, { 0, 7 }, 2, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x1A, { 0, 0, -1 }, { 0, 7 }, 3, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x1A, { 0, 0, -1 }, { 0, 7 }, 1, { 0x0E000000, 0, 0x00010001 } },
    { 0, 0x1A, { 0, 0, -1 }, { 0, 7 }, 2, { 0x0E000000, 0, 0x00010001 } },
    { 0, 0x1A, { 0, 0, -1 }, { 0, 7 }, 3, { 0x0E000000, 0, 0x00010001 } },
    { 0, 0x1D, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x17, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x19, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x0E000000, 0, 0x00010000 } },
    { 0, 0x18, { 0, 0, -1 }, { 0, 7 }, 0xD, { 0x0E000000, 0, 0x00010000 } },
    { 3 },
};
u16 lbl_3_data_19B88[8] = { 0, 1, 2, 3, 4, 6, 7, 5 };
SlotSpriteDesc2BF8 lbl_3_data_19B98[46] = {
    { 0, 0x71, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x4B, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x4B, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x4B, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x4B, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 9, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xA, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xB, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xC, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 1, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 1, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 1, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 1, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 2, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 2, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 2, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 2, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 0, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 0, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 0, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 0, { 0x03000000, 0, 0x00010000 } },
    { 3 },
};
u16 lbl_3_data_1A158[8] = { 0x6C, 0x6B, 0x6E, 0x6D, 0x70, 0x6F, 0x72, 0x71 };
SlotSpriteDesc2BF8 lbl_3_data_1A168[46] = {
    { 0, 0x67, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x63, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x63, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x63, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x63, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x55, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x55, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x55, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x55, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 7, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5C, { 0, 0, -1 }, { 0, 7 }, 8, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 7, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x60, { 0, 0, -1 }, { 0, 7 }, 8, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xD, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xE, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xF, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0x10, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 7, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 8, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 7, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 8, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 7, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 7, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 7, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 8, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 8, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 8, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 1, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x5D, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010000 } },
    { 3 },
};
u16 lbl_3_data_1A728[4] = { 0x67, 0x68, 0x69, 0x6A };
SlotSpriteDesc2BF8 lbl_3_data_1A730[22] = {
    { 0, 0x67, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x57, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x57, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x57, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x57, { 0, 0, -1 }, { 0, 7 }, 0, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 1, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x56, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010003 } },
    { 3 },
};
static SlotSpriteDesc2BF8 lbl_3_data_1A9F0[44] = {
    { 0, 0x21, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x25, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x2A, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x29, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x29, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x29, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x29, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x2E, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x2E, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x2E, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x2E, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x53, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x53, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x53, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x53, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x17E, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x17F, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x180, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x181, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x5F, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010008 } },
    { 3 },
};
static u16 lbl_3_data_1AF70[8] = { 0x21, 0x1B, 0x1C, 0x1D, 0x1F, 0x1E, 0x20, 0 };
static u16 lbl_3_data_1AF80[4] = { 0x25, 0x26, 0x27, 0x28 };
static u16 lbl_3_data_1AF88[4] = { 0x22, 0x23, 0x24, 0 };
static u16 lbl_3_data_1AF90[4] = { 0x2A, 0x2B, 0x2C, 0x2D };
static u16 lbl_3_data_1AF98[8] = { 6, 0, 1, 2, 4, 3, 5, 0 };
static u16 lbl_3_data_1AFA8[4] = { 0x17E, 0x17F, 0x180, 0x181 };
static SlotSpriteDesc2BF8 lbl_3_data_1AFB0[65] = {
    { 0, 0x16F, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x16E, { 0, 0, -1 }, { 1, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x183, { 0, 0, -1 }, { 0, 7 }, 0xFF, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x182, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x182, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x182, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x182, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x17C, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x17C, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x17C, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x17C, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x17D, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x17D, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x17D, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x17D, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xB, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xB, { 0x01000000, 0, 0x00010001 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xC, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xC, { 0x01000000, 0, 0x00010001 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xD, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xD, { 0x01000000, 0, 0x00010001 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xE, { 0x01000000, 0, 0x00010000 } },
    { 0, 0x83, { 0, 0, -1 }, { 0, 7 }, 0xE, { 0x01000000, 0, 0x00010001 } },
    { 0, 0x177, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x178, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x179, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x175, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x176, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x17E, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x17F, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x180, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x181, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010004 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x62, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010005 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 3, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 4, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 5, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010006 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010007 } },
    { 0, 0x64, { 0, 0, -1 }, { 0, 7 }, 6, { 0x03000000, 0, 0x00010008 } },
    { 0, 0x17A, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x00010009 } },
    { 0, 0x17A, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x00010009 } },
    { 0, 0x17A, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x00010009 } },
    { 0, 0x17A, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x00010009 } },
    { 0, 0x17B, { 0, 0, -1 }, { 1, 7 }, 3, { 0x03000000, 0, 0x0001000A } },
    { 0, 0x17B, { 0, 0, -1 }, { 1, 7 }, 4, { 0x03000000, 0, 0x0001000A } },
    { 0, 0x17B, { 0, 0, -1 }, { 1, 7 }, 5, { 0x03000000, 0, 0x0001000A } },
    { 0, 0x17B, { 0, 0, -1 }, { 1, 7 }, 6, { 0x03000000, 0, 0x0001000A } },
    { 0, 0x172, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x172, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x172, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x172, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 0, 0x173, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010003 } },
    { 0, 0x173, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010002 } },
    { 0, 0x173, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010001 } },
    { 0, 0x173, { 0, 0, -1 }, { 0, 7 }, 2, { 0x03000000, 0, 0x00010000 } },
    { 3 },
};
static u16 lbl_3_data_1B7D0[4] = { 0x177, 0x178, 0x179, 0x175 };

// .text:0x000EDD10 size:0x29C mapped:0x8072CDA4
void ToyFieldHudUpdate(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_SELECT ||
        (u8)(g_GameLogic.gameStatus - GAME_STATUS_TOY_STADIUM_LOAD) <= 3 ||
        g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_READY) {
        ToyFieldHudMenuUpdate();
        return;
    }
    gGameScene._DA = 0;
    UpdatePlayCallQueue();
    HudDiamondSpawn();
    ToyFieldHudFadeUpdate();
    HudSpawnLiveBallElements();
    if (g_Minigame.framesSincePanelHit == 1) {
        InsertQueue(ToyFieldResultBannerCreate, 2);
    }
    if (g_Minigame.panelHitInd != 0 && gGameScene._D6 == 0 &&
        g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL) {
        InsertQueue(ToyFieldPointChangeTask, 2)->_18 = 1;
        InsertQueue(ToyFieldPlayResultsTask, 2);
    }
    if (g_Minigame._19CE != 0 && g_Minigame._19BA == 1) {
        InsertQueue(ToyFieldAllSlotsBannerCreate, 2);
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME || g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU) {
        ToyFieldHudResultUpdate();
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_GAME_START_MOVIE) {
        if (g_Minigame._1E02 == 0) {
            InsertQueue(MinigameLoadingIconTask, 2);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU) {
        if (g_GamePauseState._1D2 == 1) {
            InsertQueue(PauseMenuListCreate, 2);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION) {
        if (g_GameLogic._125 == 0 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 0) {
            InsertQueue(GrandPrixStandingsTask, 2)->_18 = 0;
        }
    } else if (g_GameLogic.gameStatus == 36) {
        if (g_GameLogic._125 == 5 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 0) {
            InsertQueue(MinigameResultTopFiveTask, 2);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_END_OF_GAME) {
    } else if (g_GameLogic.gameStatus == GAME_STATUS_HOW_TO_PLAY_SCREEN) {
        if (g_GamePauseState._1D2 == 2) {
            InsertQueue(MinigameHowToPlayTitleTask, 2);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_PAUSED) {
        if (g_GamePauseState._1D2 == 8 && g_GamePauseState._1D4 == 2) {
            InsertQueue(MinigameHowToPlayTask, 2);
        }
    }
}

// .text:0x000EDA3C size:0x2D4 mapped:0x8072CAD0
void ToyFieldHudMenuUpdate(void) {
    if (g_GameLogic.gameStatus >= GAME_STATUS_MINIGAME_SELECT && g_GameLogic.gameStatus <= 32 &&
        gGameScene._D9 == 0 && g_GameLogic.framesOfExitingToMenu == 0) {
        InsertQueue(MinigameMenuHeaderTask, 2);
        InsertQueue(ScreenBannerTaskInit, 2);
        setScreen(0x2E);
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT) {
        if (g_GameLogic._125 == 1 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 0) {
            if (gGameScene._DC == 0) {
                InsertQueue(CharSelectGridBuildSprites, 2);
                gGameScene._DC = 1;
            }
            if (gGameScene._DA != 1) {
                InsertQueue(MinigameCharSelectPanelTask, 2);
            }
        }
        if (g_GameLogic._125 == 2) {
            if (gGameScene._DC == 0 && g_Minigame._19DE != 5 && g_Minigame._19DE != 8) {
                InsertQueue(CharSelectGridBuildSprites, 2);
                gGameScene._DC = 1;
            }
            if (g_Minigame._19DE == 1 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
                InsertQueue(MinigameCpuCountSelectTask, 2);
            }
        }
        if (g_GameLogic._125 == 7) {
            CharSelectGridClose(1);
            gGameScene._DC = 0;
        }
        if (g_GameLogic._125 == 3 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            MessageWindowOpen(0, 1, 1, 0, 0x89);
            InsertQueue(MessageWindowCreate, 2);
        }
        if (g_GameLogic._125 == 5) {
            CharSelectGridClose(1);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_READY) {
        if (g_GameLogic._125 == 2 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            InsertQueue(MinigameHowToPlayTask, 2);
            setScreen(0x32);
            if (g_d_GameSettings.exhibitionMatchInd == 0 && gGameScene._D9 == 0) {
                InsertQueue(MinigameMenuHeaderTask, 2);
            }
        }
    }
}

// .text:0x000ED818 size:0x224 mapped:0x8072C8AC
void ToyFieldHudFadeUpdate(void) {
    if (g_GameLogic.hudElementLoadingInd != 0 && gGameScene._A5 == 0) {
        gGameScene._A5 = 1;
        gGameScene._A6 = 0;
        gGameScene._A7 = 0xFF;
        InsertQueue(HudCountLampsCreate, 2);
        InsertQueue(ToyFieldPointChangeTask, 2)->_18 = 0;
        InsertQueue(MinigameHudScoreTask, 2);
    }
    if (g_Ball.totalFramesAtPlay == 15 && g_Minigame.toyfield_waitFor_CoinsX2_AnimationToEnd == 0 &&
        g_Minigame.toyField_pointMultiplier > 1 && g_Pitcher.nPitchesThisAB == 0) {
        InsertQueue(ToyFieldMultiplierBannerCreate, 2);
    }
    if (gGameScene._A5 != 0 && gGameScene._A6 < 0xFF) {
        if (gGameScene._A6 < 0xF0) {
            gGameScene._A6 += 0x10;
        } else {
            gGameScene._A6 = 0xFF;
        }
    }
    if (gGameScene._A7 != 0 && gGameScene._A7 < 0xFF) {
        if (gGameScene._A7 <= 0x10) {
            gGameScene._A7 = 0;
            gGameScene._A5 = 0;
        } else {
            gGameScene._A7 -= 0x10;
        }
    } else if (gGameScene._A5 != 0) {
        if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
            gGameScene._A7 = 0;
            gGameScene._A5 = 0;
        } else if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_DEFAULT &&
                   g_GameLogic.gameStatus != GAME_STATUS_PAUSED &&
                   g_GameLogic.gameStatus != GAME_STATUS_HOW_TO_PLAY_SCREEN) {
            gGameScene._A7 = 0xF0;
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_PAUSED && g_GamePauseState._1D2 == 1) {
        InsertQueue(PauseMenuListCreate, 2);
        if (gGameScene._AA == 0) {
            InsertQueue(PauseBackdropCreate, 2);
        }
    }
}

// .text:0x000ED784 size:0x94 mapped:0x8072C818
void ToyFieldResultBannerCreate(void) {
    SlotTask2BF8* task = gCurrentTask;
    int id;

    if (g_Minigame.toyFieldBallStateResult2 == 11) {
        task->_00 = ToyFieldSlotsTask;
        return;
    }
    id = lbl_3_data_8EA8[g_Minigame.toyFieldBallStateResult2];
    if (id < 0) {
        RemoveQueue();
        return;
    }
    lbl_3_data_8E68[0]._02 = id;
    SlotTaskCreate(task, lbl_3_data_8E68);
    ((SlotTask2BF8*)gCurrentTask)->_00 = ToyFieldResultBannerUpdate;
}

// .text:0x000ED6E0 size:0xA4 mapped:0x8072C774
void ToyFieldResultBannerUpdate(void) {
    SlotTask2BF8* task = gCurrentTask;

    if (gGameScene._96 != 0 || gSlotTable[task->_14]._00->_69 == 2 ||
        g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        if (g_Minigame._1921 != 0) {
            InsertQueue(ToyFieldRunsBannerCreate, 2);
        }
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x000ED574 size:0x16C mapped:0x8072C608
void ToyFieldTurnCounterCreate(void) {
    SlotTask2BF8* task = gCurrentTask;
    int turn;

    SlotTaskCreate(task, lbl_3_data_8EC4);
    SlotObjSetLayerCell(task, 1, 6, 0x4A, g_Minigame.toyField_selectedTurns % 10);
    SlotObjSetLayerCell(task, 1, 5, 0x4A, g_Minigame.toyField_selectedTurns / 10);
    turn = g_Minigame.toyField_turnNumber;
    if (turn > g_Minigame.toyField_selectedTurns) {
        turn = g_Minigame.toyField_selectedTurns;
    }
    SlotObjSetLayerCell(task, 1, 2, 0x4A, turn % 10);
    if (turn >= 10) {
        SlotObjSetLayerCell(task, 1, 1, 0x4A, turn / 10);
    } else {
        SlotObjSetLayerCell(task, 1, 1, 0x4A, 10);
    }
    ((SlotTask2BF8*)gCurrentTask)->_00 = ToyFieldTurnCounterUpdate;
}

// .text:0x000ED4FC size:0x78 mapped:0x8072C590
void ToyFieldTurnCounterUpdate(void) {
    SlotTask2BF8* task = gCurrentTask;

    if (gGameScene._96 != 0 || g_GameLogic.hudLoadingRelated != 0 ||
        g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION || g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME ||
        g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x000ED490 size:0x6C mapped:0x8072C524
void ToyFieldMultiplierBannerCreate(void) {
    SlotTask2BF8* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_8F24);
    g_Minigame.toyfield_waitFor_CoinsX2_AnimationToEnd = 1;
    task->_1C = 0;
    ((SlotTask2BF8*)gCurrentTask)->_00 = ToyFieldMultiplierBannerUpdate;
}

// .text:0x000ED2F4 size:0x19C mapped:0x8072C388
void ToyFieldMultiplierBannerUpdate(void) {
    SlotTask2BF8* task = gCurrentTask;

    if (gGameScene._96 == 0) {
        if (g_PlayCallQueue._07 == 0) {
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            if (task->_1C == 0) {
                if (gSoundSystem._398 == 1) {
                    playStadiumSound(0x1B);
                }
                task->_1C = 1;
            }
        } else {
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
        }
        if (gSlotTable[task->_14]._00->_69 != 2) {
            return;
        }
    }
    SlotTaskRelease(task);
    RemoveQueue();
    g_Minigame.toyfield_waitFor_CoinsX2_AnimationToEnd = 0;
}

// .text:0x000ED2A8 size:0x4C mapped:0x8072C33C
void ToyFieldAllSlotsBannerCreate(void) {
    SlotTaskCreate(gCurrentTask, lbl_3_data_8FCC);
    ((SlotTask2BF8*)gCurrentTask)->_00 = ToyFieldAllSlotsBannerUpdate;
}

// .text:0x000ED244 size:0x64 mapped:0x8072C2D8
void ToyFieldAllSlotsBannerUpdate(void) {
    SlotTask2BF8* task = gCurrentTask;

    if (gGameScene._96 != 0 || gSlotTable[task->_14]._00->_69 == 2) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x000ED0F4 size:0x150 mapped:0x8072C188
void ToyFieldRunsBannerCreate(void) {
    SlotTask2BF8* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_8F64);
    gSlotTable[task->_14 + 1]._00->_64 = lbl_3_data_8FC4[g_Minigame._1921 - 1];
    playStadiumSound(0x1C);
    task->_18 = 0;
    g_Minigame._19CD = 1;
    ((SlotTask2BF8*)gCurrentTask)->_00 = ToyFieldRunsBannerUpdate;
}

// .text:0x000ED058 size:0x9C mapped:0x8072C0EC
void ToyFieldRunsBannerUpdate(void) {
    SlotTask2BF8* task = gCurrentTask;

    task->_18++;
    if (gGameScene._96 != 0 ||
        (g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT) ||
        gSlotTable[task->_14]._00->_69 == 2) {
        SlotTaskRelease(task);
        RemoveQueue();
        g_Minigame._19CD = 3;
    }
}

// .text:0x000ECD48 size:0x310 mapped:0x8072BDDC
void ToyFieldSlotsCollectFromAllTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    u8* flags = g_Minigame._1DF4_u8;
    u32 i;

    if (gGameScene._96 != 0) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_19770);
        playStadiumSound(0x11);
        task->_1C = 1;
        task->_1E = 0;
        break;
    case 1:
        if ((gSlotTable[task->_14]._00->_5C >> 16) == 160) {
            i = 0;
            do {
                gSlotTable[task->_14 + 1 + g_Minigame._1935[i + 1]]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            } while (++i < g_Minigame.miniGameNumberOfParticipants - 1);
            task->_1C = 2;
        }
        task->_1E++;
        if (task->_1E == 60) {
            playStadiumSound(0x12);
        }
        break;
    case 2:
        if ((gSlotTable[task->_14 + 1 + g_Minigame._1935[1]]._00->_5C >> 16) >= 6) {
            i = 0;
            do {
                flags[g_Minigame._1935[i + 1]] = 2;
            } while (++i < g_Minigame.miniGameNumberOfParticipants - 1);
            g_Minigame._1934 = 2;
            task->_1C = 3;
        }
        break;
    case 3:
        break;
    }
}

// .text:0x000ECBB0 size:0x198 mapped:0x8072BC44
void ToyFieldSlotsSwapPointsTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    u8* flags = g_Minigame._1DF4_u8;
    u32 i;

    if (gGameScene._96 != 0) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_19830);
        gSlotTable[task->_14 + 1]._00->_5C = 10 << 16;
        i = 0;
        do {
            gSlotTable[task->_14 + 2 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        } while (++i < 4);
        gSlotTable[task->_14 + 2 + g_Minigame._1935[0]]._00->_54 |= SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 2 + g_Minigame._1935[1]]._00->_54 |= SPANI_FLAG_VISIBLE;
        flags[g_Minigame._1935[0]] = 1;
        flags[g_Minigame._1935[1]] = 1;
        task->_1C = 1;
        break;
    case 1:
        g_Minigame._1934 = 2;
        task->_1C = 2;
        break;
    case 2:
        break;
    }
}

// .text:0x000EC804 size:0x3AC mapped:0x8072B898
void ToyFieldSlotsTakeFromOneTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    u8* flags = g_Minigame._1DF4_u8;

    if (gGameScene._96 != 0) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_19910);
        gSlotTable[task->_14]._00->_64 = lbl_3_data_19970[g_Minigame._1935[1]];
        gSlotTable[task->_14 + 1]._00->_64 = (task->_18 != 0) + 15;
        task->_1E = lbl_3_data_19978[g_Minigame._1935[1]];
        task->_20 = lbl_3_data_19980[g_Minigame._1935[1]];
        playStadiumSound(0x10);
        task->_1C = 1;
        break;
    case 1:
        if (task->_1E == (gSlotTable[task->_14]._00->_5C >> 16)) {
            if (task->_18 != 0) {
                playStadiumSound(7);
            } else {
                playStadiumSound(6);
            }
        }
        if ((gSlotTable[task->_14]._00->_5C >> 16) >= task->_20) {
            flags[g_Minigame._1935[1]] = 2;
            g_Minigame._1934 = 2;
            task->_1C = 2;
        }
        break;
    case 2:
        break;
    }
}

// .text:0x000EC014 size:0x7F0 mapped:0x8072B0A8
void ToyFieldSlotsTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    SlotTask2BF8* soundTask = gCurrentTask;
    MiniGameStruct* minigame;
    u32 count;
    u32 i;
    s32 sym;

    if (gGameScene._96 != 0 || g_GameLogic.gameStatus == GAME_STATUS_TRANSITION || task->_1C == 7) {
        if (task->_1C != 0 && soundTask->voice != SND_ID_ERROR) {
            sndFXKeyOff(soundTask->voice);
            sndFXCtrl(soundTask->voice, 7, 0);
            soundTask->voice = SND_ID_ERROR;
        }
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    minigame = &g_Minigame;
    if (g_Minigame._19CE != 0) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_19988);
        i = 0;
        do {
            g_Minigame._1931[i] = 0;
        } while (++i < 3);
        soundTask->voice = SND_ID_ERROR;
        task->_1C = 1;
        break;
    case 1:
        if (isSpriteDone(task, 0) && gSlotTable[task->_14 + 12]._00->_69 == 2) {
            i = 0;
            do {
                gSlotTable[task->_14 + 1 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            } while (++i < 3);
            gSlotTable[task->_14 + 13]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            soundTask->voice = playStadiumSound(2);
            task->_1C = 2;
        }
        break;
    case 2:
        i = 0;
        do {
            if (isSpriteDone(task, 1 + i)) {
                gSlotTable[task->_14 + 1 + i]._00->_5C = 0;
                g_Minigame._192A[i]++;
                if (g_Minigame._192A[i] >= 7) {
                    g_Minigame._192A[i] = 0;
                }
                switch (g_Minigame._1931[i]) {
                case 0:
                    if (g_Minigame._1927[i] >= 1) {
                        gSlotTable[task->_14 + 1 + i]._00->_64 = 31;
                        g_Minigame._1931[i] = 1;
                    }
                    break;
                case 1:
                    if (g_Minigame._1927[i] >= 2 &&
                        g_Minigame._192E[i] == lbl_3_data_189C4[i][(g_Minigame._192A[i] + 1) % 7]) {
                        gSlotTable[task->_14 + 1 + i]._00->_64 = 32;
                        g_Minigame._1931[i] = 2;
                    }
                    break;
                case 2:
                    if (g_Minigame._192E[i] == lbl_3_data_189C4[i][g_Minigame._192A[i]]) {
                        gSlotTable[task->_14 + 1 + i]._00->_68 = SPANI_PLAY_MODE_STOP;
                        g_Minigame._1927[i] = 3;
                        playStadiumSound(3);
                        if (i == 2) {
                            sndFXKeyOff(soundTask->voice);
                            sndFXCtrl(soundTask->voice, 7, 0);
                            soundTask->voice = SND_ID_ERROR;
                        }
                        g_Minigame._1931[i] = 3;
                    }
                    break;
                case 3:
                    break;
                }
            }
        } while (++i < 3);
        count = 0;
        i = 0;
        do {
            if (g_Minigame._1931[i] == 3) {
                count++;
            }
        } while (++i < 3);
        if (count >= 3) {
            task->_1C = 3;
        }
        break;
    case 3:
        i = 0;
        do {
            gSlotTable[task->_14 + 5 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        } while (++i < 3);
        switch (g_Minigame._192D) {
        case 0:
        case 3:
        case 4:
        case 5:
            g_Minigame._1934 = 1;
            task->_1C = 4;
            break;
        case 1:
        case 2:
        case 6:
        case 7:
        case 8:
            g_Minigame._1934 = 2;
            task->_1C = 8;
            break;
        }
        break;
    case 4:
        if (gSlotTable[task->_14 + 5]._00->_69 == 2) {
            task->_1C = 5;
        }
        break;
    case 5:
        gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 12]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 13]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        task->_1C = 6;
        break;
    case 6:
        if (getFrame(task, 0) == 0 && getFrame(task, 12) == 0 && getFrame(task, 13) == 0) {
            switch (minigame->_192D) {
            case 0:
                InsertQueue(ToyFieldSlotsCollectFromAllTask, 2);
                break;
            case 3:
                InsertQueue(ToyFieldSlotsTakeFromOneTask, 2)->_18 = 0;
                break;
            case 4:
                InsertQueue(ToyFieldSlotsTakeFromOneTask, 2)->_18 = 1;
                break;
            case 5:
                InsertQueue(ToyFieldSlotsSwapPointsTask, 2);
                break;
            }
            task->_1C = 7;
        }
        break;
    case 7:
    case 8:
        break;
    }
    i = 0;
    do {
        sym = lbl_3_data_189C4[i][g_Minigame._192A[i]];
        SlotObjSetLayerCell(task, i + 5, 1, 33, lbl_3_data_19B88[sym]);
        SlotObjSetLayerCell(task, i + 5, 2, 34, lbl_3_data_19B88[sym]);
        sym = lbl_3_data_189C4[i][(g_Minigame._192A[i] + 1) % 7];
        SlotObjSetLayerCell(task, i + 8, 1, 33, lbl_3_data_19B88[sym]);
        SlotObjSetLayerCell(task, i + 8, 2, 34, lbl_3_data_19B88[sym]);
    } while (++i < 3);
}

// .text:0x000EBFD4 size:0x40 mapped:0x8072B068
u32 ToyFieldScoreHudShouldClose(void) {
    if (gGameScene._96 != 0 || g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL ||
        g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000EB6E0 size:0x8F4 mapped:0x8072A774
void MinigameHudScoreTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    u32 playSound = 0;
    MiniGameStruct* minigame = &g_Minigame;
    SlotTask2BF8* t = gCurrentTask;
    s32 leader;
    u32 tied;
    u32 n;
    s32 diff;
    s32 step;
    s32 idx;
    s32 ch;
    u32 i;

    if (minigame->GameMode_MiniGame != MINI_GAME_ID_NONE) {
        if (MinigameHudShouldClose()) {
            SlotTaskRelease(task);
            RemoveQueue();
            return;
        }
    } else if (ToyFieldScoreHudShouldClose()) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_19B98);
        if (minigame->GameMode_MiniGame != MINI_GAME_ID_NONE) {
            i = 0;
            do {
                gSlotTable[task->_14 + 1 + i]._00->_5C = 0 << 16;
            } while (++i < 4);
        } else {
            i = 0;
            do {
                gSlotTable[task->_14 + 1 + i]._00->_5C = 1 << 16;
            } while (++i < 4);
        }
        i = 0;
        do {
            gSlotTable[task->_14 + 41 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        } while (++i < 4);
        task->_1E = g_Minigame.turnNumberWithinRound;
        gSlotTable[task->_14]._00->_64 =
            lbl_3_data_1A158[g_Batter.batterHand + (g_Minigame.miniGameNumberOfParticipants - 1) * 2];
        task->_20 = 0;
        if (minigame->GameMode_MiniGame != MINI_GAME_ID_NONE && (g_Scores._00 != 1 || g_Minigame.turnNumberWithinRound != 0)) {
            task->_1E--;
            gSlotTable[task->_14]._00->_5C = 10 << 16;
            task->_20 = 1;
        }
        task->_1C = 1;
        break;
    case 1:
        g_Minigame._19A0 = 0;
        i = 0;
        do {
            idx = g_Minigame.minigameControlStruct._14[(task->_1E + i) % g_Minigame.miniGameNumberOfParticipants];
            diff = g_Minigame.miniGameCurrentPoints[idx] - g_Minigame.minigamePoints_current_Latest[idx][0];
            if (diff < 0) {
                g_Minigame._19A0 = 1;
                step = diff / 8;
                if (step != 0) {
                    g_Minigame.minigamePoints_current_Latest[idx][0] += step;
                } else {
                    g_Minigame.minigamePoints_current_Latest[idx][0] += diff / __abs(diff);
                }
                playSound = 1;
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        if (g_Minigame._19A0 == 0) {
            i = 0;
            do {
                if (g_Minigame.miniGameCurrentPoints[i] != g_Minigame.minigamePoints_current_Latest[i][0]) {
                    g_Minigame._19A0 = 1;
                    task->_1C = 2;
                }
            } while (++i < g_Minigame.miniGameNumberOfParticipants);
        }
        break;
    case 2:
        g_Minigame._19A0 = 0;
        i = 0;
        do {
            idx = g_Minigame.minigameControlStruct._14[(task->_1E + i) % g_Minigame.miniGameNumberOfParticipants];
            diff = g_Minigame.miniGameCurrentPoints[idx] - g_Minigame.minigamePoints_current_Latest[idx][0];
            if (diff > 0) {
                g_Minigame._19A0 = 1;
                t->_24_arr[idx] = 1;
                step = diff / 8;
                if (step != 0) {
                    g_Minigame.minigamePoints_current_Latest[idx][0] += step;
                } else {
                    g_Minigame.minigamePoints_current_Latest[idx][0] += diff / __abs(diff);
                }
                playSound = 1;
            } else if (diff == 0) {
                g_Minigame.minigamePoints_current_Latest[idx][0] = g_Minigame.miniGameCurrentPoints[idx];
                if (t->_24_arr[idx] != 0) {
                    t->_24_arr[idx] = 0;
                    gSlotTable[task->_14 + 21 + i]._00->_5C = 0;
                    gSlotTable[task->_14 + 21 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 25 + i * 4]._00->_5C = 0;
                    gSlotTable[task->_14 + 26 + i * 4]._00->_5C = 0;
                    gSlotTable[task->_14 + 27 + i * 4]._00->_5C = 0;
                    gSlotTable[task->_14 + 28 + i * 4]._00->_5C = 0;
                }
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        if (g_Minigame._19A0 == 0) {
            i = 0;
            do {
                if (g_Minigame.miniGameCurrentPoints[i] != g_Minigame.minigamePoints_current_Latest[i][0]) {
                    g_Minigame._19A0 = 1;
                }
            } while (++i < g_Minigame.miniGameNumberOfParticipants);
            task->_1C = 1;
        }
        break;
    }
    switch (task->_20) {
    case 0:
        if (SlotObjWaitFrame(task, 0, 10)) {
            task->_20 = 2;
        }
        break;
    case 1:
        if (gScreenFade.scene == 0) {
            getSprite(task, 0)->_68 = 1;
            if (isSpriteDone(task, 0)) {
                getSprite(task, 0)->_68 = 0;
                gSlotTable[task->_14]._00->_5C = 10 << 16;
                task->_1E++;
                task->_20 = 2;
            }
        }
        break;
    case 2:
        if (minigame->GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
            if (g_GameLogic.gameStatus == GAME_STATUS_DEFAULT || g_GameLogic.gameStatus == GAME_STATUS_AT_BAT) {
                SlotObjWaitFrame(task, 0, 10);
            } else {
                SlotObjWaitFrame(task, 0, 0);
            }
        }
        break;
    }
    leader = MinigameSortPlayers();
    tied = MinigameScoresAllTied();
    i = 0;
    do {
        idx = g_Minigame.minigameControlStruct._14[(task->_1E + i) % g_Minigame.miniGameNumberOfParticipants];
        ch = g_Minigame.minigameControlStruct.characterIndex[idx];
        SlotObjSetLayerCell(task, i + 5, 1, 0x65, ch);
        gSlotTable[task->_14 + 13 + i]._00->_5C = inMemRoster[0][ch].stats.CharID << 16;
        n = g_Minigame.minigamePoints_current_Latest[idx][0];
        if ((gSlotTable[task->_14 + 1 + i]._00->_5C >> 16) == 0) {
            if (n > 9999) {
                n = 9999;
            }
        } else if (n > 999) {
            n = 999;
        }
        SlotObjSetLayerCell(task, 25 + i * 4, 1, 0x66, (n % 10000) / 1000);
        SlotObjSetLayerCell(task, 26 + i * 4, 1, 0x66, (n % 1000) / 100);
        SlotObjSetLayerCell(task, 27 + i * 4, 1, 0x66, (n % 100) / 10);
        SlotObjSetLayerCell(task, 28 + i * 4, 1, 0x66, n % 10);
        if (tied == 0 &&
            g_Minigame.minigamePoints_current_Latest[idx][0] == g_Minigame.minigamePoints_current_Latest[leader][0]) {
            gSlotTable[task->_14 + 41 + i]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + 41 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
    } while (++i < g_Minigame.miniGameNumberOfParticipants);
    if (playSound && minigame->GameMode_MiniGame == MINI_GAME_ID_NONE) {
        sndFXStartEx(0x1C0, gSfxVolumes[9], 0x3F, 0);
    }
}

// .text:0x000EB684 size:0x5C mapped:0x8072A718
u32 ToyFieldResultsHudShouldClose(void) {
    if (gGameScene._96 != 0 || gGameScene._B7 != 0) {
        return TRUE;
    }
    if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL &&
        g_GameLogic.gameStatus != GAME_STATUS_PAUSED) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x000EAEF4 size:0x790 mapped:0x80729F88
void ToyFieldPlayResultsTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    u32 playSound = 0;
    SlotTask2BF8* t = gCurrentTask;
    u8* flags = g_Minigame._1DF4_u8;
    s32 leader;
    u32 tied;
    u32 n;
    s32 diff;
    s32 step;
    s32 ch;
    u32 i;

    if (ToyFieldResultsHudShouldClose()) {
        gGameScene._D6 = 0;
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        i = 0;
        do {
            flags[i] = 0;
        } while (++i < 4);
        gGameScene._D6 = 1;
        gGameScene._B7 = 0;
        SlotTaskCreate(task, lbl_3_data_1A168);
        i = 0;
        do {
            ch = g_Minigame.minigameControlStruct.characterIndex[i];
            SlotObjSetLayerCell(task, i + 9, 1, 0x65, ch);
            gSlotTable[task->_14 + 0x11 + i]._00->_5C = inMemRoster[0][ch].stats.CharID << 16;
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        i = 0;
        do {
            gSlotTable[task->_14 + 0x29 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        } while (++i < 4);
        task->_1C = 1;
        break;
    case 1:
        g_Minigame._19A0 = 0;
        i = 0;
        do {
            diff = g_Minigame.miniGameCurrentPoints[i] - g_Minigame.minigamePoints_current_Latest[i][0];
            if (diff < 0) {
                g_Minigame._19A0 = 1;
                if ((gSlotTable[task->_14]._00->_5C >> 16) >= 10) {
                    step = diff / 8;
                    if (step != 0) {
                        g_Minigame.minigamePoints_current_Latest[i][0] += step;
                    } else {
                        g_Minigame.minigamePoints_current_Latest[i][0] += diff / __abs(diff);
                    }
                }
                playSound = 1;
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        if (g_Minigame._19A0 == 0) {
            i = 0;
            do {
                if (g_Minigame.miniGameCurrentPoints[i] != g_Minigame.minigamePoints_current_Latest[i][0]) {
                    g_Minigame._19A0 = 1;
                    task->_1C = 2;
                }
            } while (++i < g_Minigame.miniGameNumberOfParticipants);
        }
        break;
    case 2:
        g_Minigame._19A0 = 0;
        i = 0;
        do {
            diff = g_Minigame.miniGameCurrentPoints[i] - g_Minigame.minigamePoints_current_Latest[i][0];
            if (diff > 0) {
                g_Minigame._19A0 = 1;
                t->_24_arr[i] = 1;
                if ((gSlotTable[task->_14]._00->_5C >> 16) >= 10) {
                    step = diff / 8;
                    if (step != 0) {
                        g_Minigame.minigamePoints_current_Latest[i][0] += step;
                    } else {
                        g_Minigame.minigamePoints_current_Latest[i][0] += diff / __abs(diff);
                    }
                }
                playSound = 1;
            } else if (diff == 0) {
                if (t->_24_arr[i] != 0) {
                    t->_24_arr[i] = 0;
                    gSlotTable[task->_14 + 0x19 + i]._00->_5C = 0;
                    gSlotTable[task->_14 + 0x19 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 0x1D + i * 3]._00->_5C = 0;
                    gSlotTable[task->_14 + 0x1E + i * 3]._00->_5C = 0;
                    gSlotTable[task->_14 + 0x1F + i * 3]._00->_5C = 0;
                }
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        if (g_Minigame._19A0 == 0) {
            i = 0;
            do {
                if (g_Minigame.miniGameCurrentPoints[i] != g_Minigame.minigamePoints_current_Latest[i][0]) {
                    g_Minigame._19A0 = 1;
                }
            } while (++i < g_Minigame.miniGameNumberOfParticipants);
            task->_1C = 1;
        }
        break;
    }
    if (g_PlayCallQueue._07 == 5) {
        task->_22 = 1;
    }
    gSlotTable[task->_14]._00->_64 = lbl_3_data_1A728[g_Minigame._19C6];
    if (task->_22 != 0) {
        gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
    } else {
        SlotObjWaitFrame(task, 0, 10);
    }
    leader = MinigameSortPlayers();
    tied = MinigameScoresAllTied();
    i = 0;
    do {
        n = g_Minigame.minigamePoints_current_Latest[i][0];
        if (n > 999) {
            n = 999;
        }
        SlotObjSetLayerCell(task, 0x1D + i * 3, 1, 0x66, (n % 1000) / 100);
        SlotObjSetLayerCell(task, 0x1E + i * 3, 1, 0x66, (n % 100) / 10);
        SlotObjSetLayerCell(task, 0x1F + i * 3, 1, 0x66, n % 10);
        if (tied == 0 && g_Minigame.minigamePoints_current_Latest[i][0] == g_Minigame.minigamePoints_current_Latest[leader][0]) {
            gSlotTable[task->_14 + 0x29 + i]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + 0x29 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
    } while (++i < g_Minigame.miniGameNumberOfParticipants);
    i = 0;
    do {
        if (flags[i] != 0) {
            switch (flags[i]) {
            case 1:
                gSlotTable[task->_14 + 0xD + i]._00->_64 = 0x60;
                break;
            case 2:
                gSlotTable[task->_14 + 0xD + i]._00->_64 = 0x61;
                break;
            }
            gSlotTable[task->_14 + 0xD + i]._00->_5C = 0;
            gSlotTable[task->_14 + 0xD + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            flags[i] = 0;
        }
    } while (++i < g_Minigame.miniGameNumberOfParticipants);
    if (playSound && g_Minigame._1939 == 0) {
        sndFXStartEx(0x1C0, gSfxVolumes[9], 0x3F, 0);
    }
}

// .text:0x000EA8FC size:0x5F8 mapped:0x80729990
void ToyFieldPointChangeTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    int player;
    int points;
    s32 sign;
    u32 i;

    if (task->_18 != 0) {
        if (ToyFieldResultsHudShouldClose()) {
            gGameScene._D6 = 0;
            SlotTaskRelease(task);
            RemoveQueue();
            return;
        }
    } else if (ToyFieldScoreHudShouldClose()) {
        gGameScene._D6 = 0;
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_1A730);
        if (task->_18 != 0) {
            gSlotTable[task->_14]._00->_5C = 10 << 16;
        } else {
            gSlotTable[task->_14]._00->_64 =
                lbl_3_data_1A158[g_Batter.batterHand + (g_Minigame.miniGameNumberOfParticipants - 1) * 2];
            gSlotTable[task->_14]._00->_5C = 10 << 16;
            gSlotTable[task->_14 + 1]._00->_64 = 0x58;
            gSlotTable[task->_14 + 2]._00->_64 = 0x58;
            gSlotTable[task->_14 + 3]._00->_64 = 0x58;
            gSlotTable[task->_14 + 4]._00->_64 = 0x58;
        }
        task->_1C = 1;
        break;
    case 1:
        i = 0;
        do {
            if (task->_18 != 0) {
                player = i;
            } else {
                player = g_Minigame.minigameControlStruct
                             ._14[(g_Minigame.turnNumberWithinRound + i) % g_Minigame.miniGameNumberOfParticipants];
            }
            points = g_Minigame.minigamePoints_current_Latest[player][1];
            if (points != 0) {
                if (points < 0) {
                    points *= -1;
                    sign = 89;
                } else {
                    sign = 90;
                }
                if (points > 999) {
                    points = 999;
                }
                if (task->_18 != 0) {
                    if (points >= 100) {
                        gSlotTable[task->_14 + 1 + i]._00->_5C = 2 << 16;
                    } else if (points >= 10) {
                        gSlotTable[task->_14 + 1 + i]._00->_5C = 1 << 16;
                    } else {
                        gSlotTable[task->_14 + 1 + i]._00->_5C = 0 << 16;
                    }
                } else if (points >= 100) {
                    gSlotTable[task->_14 + 1 + i]._00->_5C = ((g_Batter.batterHand != 0 ? 0 : 3) + 2) << 16;
                } else if (points >= 10) {
                    gSlotTable[task->_14 + 1 + i]._00->_5C = ((g_Batter.batterHand != 0 ? 0 : 3) + 1) << 16;
                } else {
                    gSlotTable[task->_14 + 1 + i]._00->_5C = (g_Batter.batterHand != 0 ? 0 : 3) << 16;
                }
                SlotObjSetLayerCell(task, 5 + i * 4, 1, sign, 11);
                SlotObjSetLayerCell(task, 6 + i * 4, 1, sign, points % 1000 / 100);
                SlotObjSetLayerCell(task, 7 + i * 4, 1, sign, points % 100 / 10);
                SlotObjSetLayerCell(task, 8 + i * 4, 1, sign, points % 10);
                if (g_Minigame._19A0 != 0) {
                    SlotObjWaitFrame(task, 5 + i * 4, 8);
                    SlotObjWaitFrame(task, 6 + i * 4, 8);
                    SlotObjWaitFrame(task, 7 + i * 4, 8);
                    SlotObjWaitFrame(task, 8 + i * 4, 8);
                } else {
                    gSlotTable[task->_14 + 5 + i * 4]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 6 + i * 4]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 7 + i * 4]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 8 + i * 4]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                }
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        break;
    }
}

// .text:0x000EA454 size:0x4A8 mapped:0x807294E8
void MinigameResultRanksTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    MinigameRank ranks[4];
    u32 i;
    u32 j;
    s16 points;

    if (gGameScene._96 != 0) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GamePauseState._1D2 == 5) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_POST_MENU &&
        (g_GamePauseState._1D2 == 7 || g_GameLogic.framesOfExitingToMenu != 0)) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_GameLogic.gameStatus == 38) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    if (g_GameLogic.gameStatus == 36) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_1A9F0);
        gSlotTable[task->_14]._00->_64 = lbl_3_data_1AF70[g_Minigame.GameMode_MiniGame];
        if (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_NONE && g_Minigame.multiPlayerInd == 0 && g_Minigame._1A3C == 0) {
            if (g_Minigame._190A != 0) {
                gSlotTable[task->_14 + 1]._00->_64 = lbl_3_data_1AF88[g_Minigame.soloMinigameDifficulty];
            } else {
                gSlotTable[task->_14 + 1]._00->_64 = lbl_3_data_1AF80[g_Minigame.soloMinigameDifficulty];
            }
        } else {
            gSlotTable[task->_14 + 1]._00->_64 = 0x175;
        }
        SortMinigameRanking(ranks, 0);
        gSlotTable[task->_14 + 2]._00->_64 = lbl_3_data_1AF90[g_Minigame.miniGameNumberOfParticipants - 1];
        i = 0;
        do {
            s32 ch = g_Minigame.minigameControlStruct.characterIndex[i];

            gSlotTable[task->_14 + 3 + i]._00->_5C = lbl_3_data_1AF98[g_Minigame.GameMode_MiniGame] << 16;
            gSlotTable[task->_14 + 7 + i]._00->_5C = ch << 16;
            if (MinigameFinalScoresAllTied()) {
                gSlotTable[task->_14 + 19 + i]._00->_64 = 0x175;
            } else {
                j = 0;
                do {
                    if (i == ranks[j].id) {
                        gSlotTable[task->_14 + 19 + i]._00->_64 = lbl_3_data_1AFA8[ranks[j].rank];
                        break;
                    }
                } while (++j < g_Minigame.miniGameNumberOfParticipants);
            }
            points = g_Minigame.miniGameCurrentPoints[i];
            if (points > lbl_80109410[g_Minigame.GameMode_MiniGame]) {
                points = lbl_80109410[g_Minigame.GameMode_MiniGame];
            }
            SlotObjSetLayerCell(task, 27 + i * 4, 1, 102, points % 10000 / 1000);
            SlotObjSetLayerCell(task, 28 + i * 4, 1, 102, points % 1000 / 100);
            SlotObjSetLayerCell(task, 29 + i * 4, 1, 102, points % 100 / 10);
            SlotObjSetLayerCell(task, 30 + i * 4, 1, 102, points % 10);
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        task->_1C = 1;
        break;
    case 1:
        break;
    }
}

// .text:0x000EA340 size:0x114 mapped:0x807293D4
void MinigameHudEdgeMarkersCreate(void) {
    SlotTask2BF8* task = gCurrentTask;
    int i;

    SlotTaskCreate(task, lbl_3_data_900C);
    for (i = 0; i < 3; i++) {
        if (g_Minigame.minigameControlStruct._28[i] >= 0) {
            s32 ch = g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigameControlStruct._28[i]] << 16;
            gSlotTable[task->_14 + 3 + i]._00->_5C = ch;
            gSlotTable[task->_14 + 6 + i]._00->_5C = ch;
            gSlotTable[task->_14 + 9 + i]._00->_5C =
                inMemRoster[0][g_Minigame.minigameControlStruct._28[i]].stats.CharID << 16;
        }
    }
    task->_18 = 0;
    ((SlotTask2BF8*)gCurrentTask)->_00 = MinigameHudEdgeMarkersTask;
}

// .text:0x000E9D30 size:0x610 mapped:0x80728DC4
void MinigameHudEdgeMarkersTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    VecXYZ pos;
    int x;
    int y;
    int j;
    int alphaX;
    int alphaY;
    int i;
    int dir;
    int px;
    int py;
    int dx;
    int dz;

    if (gGameScene._96 == 0 && g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && g_Minigame._19CE == 0 &&
        g_Minigame.turnOverStatus == 0) {
        for (i = 0; i < 3; i++) {
            if (g_Minigame.minigameControlStruct._28[i] < 0) {
                continue;
            }
            dir = -1;
            alphaX = 0xFF;
            alphaY = 0xFF;
            getAnimRelatedCoordinates(
                g_Minigame.minigameControlStruct.characterIndex[g_Minigame.minigameControlStruct._28[i]], 4, &pos);
            if (!ProjectWorldToScreen(&x, &y, FALSE, pos.x, pos.y, pos.z)) {
                for (j = 0; j < 3; j++) {
                    dx = g_pCamera->_284C.x - pos.x;
                    dz = g_pCamera->_284C.z - pos.z;
                    dx *= 0.2f;
                    dz *= 0.2f;
                    pos.x += dx;
                    pos.z += dz;
                    if (ProjectWorldToScreen(&x, &y, FALSE, pos.x, pos.y, pos.z)) {
                        break;
                    }
                }
            }

            if (x <= (px = lbl_3_data_D638[1])) {
                dir = 2;
                if (x > lbl_3_data_D638[0]) {
                    alphaX = 255.0f * (1.0f - (f32)(x - lbl_3_data_D638[0]) / (f32)(px - lbl_3_data_D638[0]));
                }
            } else if (x >= (px = lbl_3_data_D638[3])) {
                dir = 5;
                if (x < lbl_3_data_D638[2]) {
                    alphaX = 255.0f * (1.0f - (f32)(x - lbl_3_data_D638[2]) / (f32)(px - lbl_3_data_D638[2]));
                }
            } else {
                px = x;
            }
            if (alphaX > 0xFF) {
                alphaX = 0xFF;
            }

            if (y <= (py = lbl_3_data_D638[5])) {
                dir += 1;
                if (y > lbl_3_data_D638[4]) {
                    alphaY = 255.0f * (1.0f - (f32)(y - lbl_3_data_D638[4]) / (f32)(py - lbl_3_data_D638[4]));
                }
            } else if (y >= (py = lbl_3_data_D638[7])) {
                dir += 2;
                if (y < lbl_3_data_D638[6]) {
                    alphaY = 255.0f * (1.0f - (f32)(y - lbl_3_data_D638[6]) / (f32)(py - lbl_3_data_D638[6]));
                }
            } else {
                py = y;
            }
            if (alphaY > 0xFF) {
                alphaY = 0xFF;
            }

            if (dir < 0 || alphaX <= 0 || alphaY <= 0) {
                gSlotTable[task->_14 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
                continue;
            }
            gSlotTable[task->_14 + i]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + i]._00->_48 = px;
            gSlotTable[task->_14 + i]._00->_4C = py;
            if (dir == 2 || dir == 5) {
                gSlotTable[task->_14 + i]._00->_58 = (gSlotTable[task->_14 + i]._00->_58 & ~0xFF) | alphaX;
            } else if (dir >= 2) {
                if (alphaX > alphaY) {
                    gSlotTable[task->_14 + i]._00->_58 = (gSlotTable[task->_14 + i]._00->_58 & ~0xFF) | alphaX;
                } else {
                    gSlotTable[task->_14 + i]._00->_58 = (gSlotTable[task->_14 + i]._00->_58 & ~0xFF) | alphaY;
                }
            } else {
                gSlotTable[task->_14 + i]._00->_58 = (gSlotTable[task->_14 + i]._00->_58 & ~0xFF) | alphaY;
            }
            gSlotTable[task->_14 + i]._00->_5C = lbl_3_data_91AC[dir] << 16;
        }
    } else {
        gGameScene._97 = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x000E911C size:0xC14 mapped:0x807281B0
void GrandPrixStandingsTask(void) {
    SlotTask2BF8* task = gCurrentTask;
    SlotTask2BF8* t = gCurrentTask;
    u32 playSound = 0;
    MinigameRank ranks[4];
    u32 id;
    u32 n;
    s32 ch;
    u32 i;

    if (task->_18 != 0) {
        if (gGameScene._96 != 0 || g_GameLogic.gameStatus != 38) {
            SlotTaskRelease(task);
            RemoveQueue();
            return;
        }
    } else if (gGameScene._96 != 0 || g_GameLogic.gameStatus != GAME_STATUS_INNING_TRANSITION) {
        SlotTaskRelease(task);
        RemoveQueue();
        return;
    }
    switch (task->_1C) {
    case 0:
        SlotTaskCreate(task, lbl_3_data_1AFB0);
        if (task->_18 != 0) {
            if (g_Minigame._1E2A >= 6) {
                gSlotTable[task->_14]._00->_64 = 0x170;
                PlayMinigameSE(lbl_3_data_81FC[0x36]);
            } else {
                gSlotTable[task->_14]._00->_64 = 0x16F;
                PlayMinigameSE(lbl_3_data_81FC[0x25]);
            }
        } else {
            if (g_Minigame.toyField_turnNumber == 0) {
                gSlotTable[task->_14]._00->_64 = 0x171;
            } else {
                gSlotTable[task->_14]._00->_64 = 0x16F;
            }
            playStadiumSound(0xE);
        }
        if (task->_18 != 0) {
            task->_1E = 0;
        } else {
            task->_1E = 2;
        }
        i = 0;
        do {
            gSlotTable[task->_14 + 56 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        } while (++i < 4);
        if (task->_1E == 2 && g_Minigame.toyField_turnNumber == 0) {
            gSlotTable[task->_14 + 27]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            i = 0;
            do {
                gSlotTable[task->_14 + 28 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            } while (++i < 4);
        }
        task->_1C = 1;
        break;
    case 1:
        if (task->_18 != 0) {
            if (task->_20 != 0) {
                SortMinigameRanking(ranks, 1);
            } else {
                SortMinigameRanking(ranks, 2);
            }
        } else {
            SortMinigameRanking(ranks, 0);
        }
        if (task->_18 == 0 && g_Minigame.toyField_turnNumber == 0) {
            gSlotTable[task->_14 + 2]._00->_64 = 0x183;
        } else {
            gSlotTable[task->_14 + 2]._00->_64 = 0x184;
        }
        gSlotTable[task->_14 + 2]._00->_5C = 0;
        gSlotTable[task->_14 + 2]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        i = 0;
        do {
            id = ranks[i].id;
            ch = g_Minigame.minigameControlStruct.characterIndex[id];
            gSlotTable[task->_14 + 3 + i]._00->_5C = task->_1E << 16;
            gSlotTable[task->_14 + 7 + i]._00->_5C = ch << 16;
            gSlotTable[task->_14 + 15 + i * 2]._00->_5C = inMemRoster[0][ch].stats.CharID << 16;
            gSlotTable[task->_14 + 16 + i * 2]._00->_5C = inMemRoster[0][ch].stats.CharID << 16;
            gSlotTable[task->_14 + 23 + i]._00->_64 = lbl_3_data_1B7D0[ranks[i].rank];
            gSlotTable[task->_14 + 28 + i]._00->_64 = lbl_3_data_1AFA8[ranks[i].rank];
            if (task->_18 != 0) {
                if (task->_20 != 0) {
                    t->_24_u16[i] = g_Minigame._1E22[id];
                } else {
                    t->_24_u16[i] = g_Minigame._1E26[id];
                }
            } else {
                t->_24_u16[i] = g_Minigame.miniGameCurrentPoints[id];
            }
            gSlotTable[task->_14 + 36 + i * 3]._00->_5C = 0;
            gSlotTable[task->_14 + 37 + i * 3]._00->_5C = 0;
            gSlotTable[task->_14 + 38 + i * 3]._00->_5C = 0;
            gSlotTable[task->_14 + 36 + i * 3]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 37 + i * 3]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 38 + i * 3]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            if (task->_18 != 0 && task->_20 == 0) {
                t->_2C[i] = g_Minigame._1E22[id] - g_Minigame._1E26[id];
                n = t->_2C[i];
                if (n > 99) {
                    n = 99;
                }
                if (n >= 10) {
                    SlotObjSetLayerCell(task, i + 60, 1, 0x174, 11);
                } else {
                    SlotObjSetLayerCell(task, i + 60, 1, 0x174, 10);
                }
                if (n >= 10) {
                    SlotObjSetLayerCell(task, i + 60, 2, 0x174, n % 100 / 10);
                } else {
                    SlotObjSetLayerCell(task, i + 60, 2, 0x174, 11);
                }
                SlotObjSetLayerCell(task, i + 60, 3, 0x174, n % 10);
            }
            gSlotTable[task->_14 + 60 + i]._00->_5C = 0;
            gSlotTable[task->_14 + 60 + i]._00->_68 = SPANI_PLAY_MODE_STOP;
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        task->_1C = 2;
    case 2:
        switch (task->_1E) {
        case 0:
        case 1:
            if (task->_20 != 0) {
                if (g_GameLogic._125 >= 5) {
                    task->_1C = 7;
                }
            } else if (gSlotTable[task->_14 + 2]._00->_69 == 2) {
                task->_1C = 5;
            }
            break;
        case 2:
            if (g_Minigame.toyField_turnNumber == 0 && gSlotTable[task->_14 + 2]._00->_69 == 2) {
                task->_22 = 0;
                task->_1C = 3;
            }
            break;
        }
        break;
    case 3:
        task->_22++;
        if (task->_22 >= 4) {
            task->_22 = 0;
            t->_34++;
            if (t->_34 >= 4) {
                t->_34 = 0;
            }
            i = 0;
            do {
                if (i == t->_34) {
                    gSlotTable[task->_14 + 56 + i]._00->_54 |= SPANI_FLAG_VISIBLE;
                } else {
                    gSlotTable[task->_14 + 56 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
                }
            } while (++i < 4);
            if (t->_34 == g_Minigame.rosterID) {
                t->_35++;
                if (t->_35 >= 5) {
                    gSlotTable[task->_14 + 56 + g_Minigame.rosterID]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    task->_1C = 4;
                }
            }
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        }
        break;
    case 5:
        i = 0;
        do {
            if (t->_2C[i] != 0) {
                SlotSprite2BF8* sprite = gSlotTable[task->_14 + 60 + i]._00;

                if ((sprite->_5C >> 16) >= 9) {
                    sprite->_68 = 0;
                    task->_22 = 0;
                    task->_1C = 6;
                } else {
                    sprite->_68 = 1;
                }
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        break;
    case 6:
        task->_22++;
        if (task->_22 >= 4) {
            i = 0;
            do {
                if (t->_2C[i] != 0) {
                    playSound = 1;
                    t->_24_u16[i]++;
                    t->_2C[i]--;
                }
            } while (++i < g_Minigame.miniGameNumberOfParticipants);
            task->_22 = 0;
        }
        i = 0;
        do {
            if (t->_2C[i] != 0) {
                break;
            }
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
        if (i >= g_Minigame.miniGameNumberOfParticipants && g_GameLogic._125 >= 3) {
            task->_1C = 7;
        }
        break;
    case 7:
        if (SlotObjWaitFrame(task, 2, 0)) {
            switch (task->_1E) {
            case 0:
                if (task->_20 == 0) {
                    if (g_Minigame._1E2A >= 6) {
                        task->_1E = 1;
                    }
                    task->_20 = 1;
                    task->_1C = 1;
                }
                break;
            case 1:
            case 2:
                break;
            }
        }
        break;
    }
    if (task->_1C >= 1) {
        i = 0;
        do {
            n = t->_24_u16[i];
            if (task->_18 != 0) {
                if (n > 99) {
                    n = 99;
                }
            } else if (n > 999) {
                n = 999;
            }
            SlotObjSetLayerCell(task, 36 + i * 3, 1, 102, n % 1000 / 100);
            SlotObjSetLayerCell(task, 37 + i * 3, 1, 102, n % 100 / 10);
            SlotObjSetLayerCell(task, 38 + i * 3, 1, 102, n % 10);
        } while (++i < g_Minigame.miniGameNumberOfParticipants);
    }
    if (playSound) {
        sndFXStartEx(0x1C1, gSfxVolumes[10], 0x3F, 0);
    }
}
