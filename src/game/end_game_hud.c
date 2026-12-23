#include "game/end_game_hud.h"
#include "game/hud_state.h"
#include "game/pause_state.h"
#include "game/scoreboard.h"
#include "static/lineup.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/hud_elements.h"
#include "static/char_select.h"
#include "game/play_state.h"
#include "static/spani_enums.h"
#include "static/task.h"

typedef struct EndGameHudTask {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0x14 - 0x4];
    /* 0x14 */ u16 _14;
    /* 0x16 */ u8 _16[0x18 - 0x16];
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 _1C;
    /* 0x1E */ u16 _1E;
    /* 0x20 */ u16 _20;
} EndGameHudTask;

typedef struct {
    /* 0x00 */ u8 _00[0x54];
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x64 - 0x60];
    /* 0x64 */ u16 _64;
    /* 0x66 */ u8 _66;
    /* 0x67 */ u8 _67;
    /* 0x68 */ u8 _68;
} Sprite3BD8;

typedef struct {
    /* 0x00 */ Sprite3BD8* _00;
    /* 0x04 */ u8 _04[0x8 - 0x4];
} SlotEntry3BD8; // size: 0x8

// .data of hud_elements
extern u8 lbl_3_data_F430[12][2];

extern SlotEntry3BD8 gSlotTable[];
extern void* gCurrentTask;

extern void SlotTaskRelease(EndGameHudTask* task);
extern void SlotTaskCreate(EndGameHudTask* task, void* desc);
extern void SlotObjClearLayerCells(EndGameHudTask* task, s32 id);
extern void SlotObjSetLayerCell(EndGameHudTask* task, s32 id, s32 part, s32 kind, s32 value);

u32 lbl_3_data_273E0[16] = {
    0x000000BE, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x000800FF, 0x02000000, 0x00000000, 0x00010000,
    0x00030000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

u32 lbl_3_data_27420[48] = {
    0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010700FF, 0x01000000, 0x00000000, 0x00010000,
    0x0000000F, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00070000, 0x01000000, 0x00000000, 0x00010001,
    0x0000000D, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00070000, 0x01000000, 0x00000000, 0x00010000,
    0x000000CB, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010700FF, 0x02000000, 0x00000000, 0x00010000,
    0x000000CF, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010600FF, 0x02000000, 0x00000000, 0x00010000,
    0x00030000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

u32 lbl_3_data_274E0[472] = {
    0x0000000A, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010700FF, 0x0C000000, 0x00000000, 0x00010000,
    0x0000000B, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01070000, 0x0C000000, 0x00000000, 0x00010000,
    0x0000000C, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010031,
    0x0000000C, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010030,
    0x0000000C, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001002F,
    0x0000000C, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001002E,
    0x0000000C, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001002D,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010024,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010023,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010022,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010021,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010020,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001001F,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001001E,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001001D,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001001C,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001001B,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001001A,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010019,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010018,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010017,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010016,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010015,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010014,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010013,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010012,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010011,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010010,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001000F,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001000E,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001000D,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001000C,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001000B,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001000A,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010009,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010008,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010007,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010006,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010005,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010004,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010003,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010002,
    0x00000018, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010001,
    0x0000000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001002A,
    0x0000000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010029,
    0x0000000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010028,
    0x0000000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010027,
    0x0000000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010026,
    0x0000000E, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x00010025,
    0x00000004, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001002C,
    0x00000005, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x01060000, 0x0C000000, 0x00000000, 0x0001002B,
    0x00000001, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010600FF, 0x0C000000, 0x00000000, 0x00010000,
    0x0000001B, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010600FF, 0x0C000000, 0x00000000, 0x00010000,
    0x00000007, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010600FF, 0x0C000000, 0x00000000, 0x00010000,
    0x00000006, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010600FF, 0x0C000000, 0x00000000, 0x00010000,
    0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00060036, 0x0F000000, 0x00000000, 0x00010000,
    0x00000000, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x00060036, 0x10000000, 0x00000000, 0x00010000,
    0x00000002, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010600FF, 0x0C000000, 0x00000000, 0x00010000,
    0x00030000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

u8 lbl_3_data_27C40[2][6] = {
    { 0, 1, 2, 3, 4, 5 },
    { 6, 7, 8, 9, 10, 11 },
};

u8 lbl_3_data_27C4C[8] = { 0x05, 0x07, 0x09, 0x0B, 0x0D, 0x0F, 0x00, 0x00 };

u32 lbl_3_data_27C54[16] = {
    0x000000BF, 0x00000000, 0x00000000, 0xFFFFFFFF, 0x010800FF, 0x02000000, 0x00000000, 0x00010000,
    0x00030000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

// .text:0x0015F410 size:0x164 mapped:0x8079E4A4
void EndGameHudSequence(void) {
    if (g_GameLogic._125 < 3) {
        return;
    }
    if (g_GameLogic._125 == 3) {
        gGameScene._CF = g_Scores._00;
        gGameScene._D0 = g_Scores._AD;
        InsertQueue(EndGamePersistentSpriteInit, 2);
    }
    if (g_GameLogic._125 == 4 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
        InsertQueue(EndGameResultBannerInit, 2);
    }
    if (g_GameLogic._125 == 7) {
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            if (g_GamePauseState._1D8 == 0 && g_GameLogic._11A != 0) {
                InsertQueue(HudLineScoreCreate, 2);
                InsertQueue(EndGameMenuInit, 2);
                g_GameLogic._11A = 0;
            } else if (g_GameLogic._11A != 1) {
                InsertQueue(BoxScoreCreate, 2);
                g_GameLogic._11A = 1;
            }
        }
    } else if (g_GameLogic._125 == 5) {
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            InsertQueue(MessageWindowCreate, 2);
        }
    }
}

// .text:0x0015F3C4 size:0x4C mapped:0x8079E458
void EndGamePersistentSpriteInit(void) {
    SlotTaskCreate(gCurrentTask, lbl_3_data_273E0);
    ((EndGameHudTask*)gCurrentTask)->_00 = EndGamePersistentSpriteTask;
}

// .text:0x0015F380 size:0x44 mapped:0x8079E414
void EndGamePersistentSpriteTask(void) {
    EndGameHudTask* task = gCurrentTask;

    if (g_GameLogic._125 == 10) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x0015F220 size:0x160 mapped:0x8079E2B4
void EndGameMenuInit(void) {
    EndGameHudTask* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_27420);
    if (!g_d_GameSettings.exhibitionMatchInd) {
        gSlotTable[task->_14 + 1]._00->_64 = 14;
    }
    if (lbl_80353A90._104 == 3) {
        gSlotTable[task->_14 + 3]._00->_64 = 0xCC;
        gSlotTable[task->_14 + 4]._00->_64 = 0xD0;
    } else if (lbl_80353A90._104 == 2) {
        gSlotTable[task->_14 + 3]._00->_64 = 0xCD;
        gSlotTable[task->_14 + 4]._00->_64 = 0xD1;
    }
    if (!g_d_GameSettings.exhibitionMatchInd && g_GameLogic.playOverFadeOutStarted >= 0) {
        gSlotTable[task->_14 + 1]._00->_64 = 16;
    }
    task->_1A = 0;
    ((EndGameHudTask*)gCurrentTask)->_00 = EndGameMenuTask;
}

// .text:0x0015F088 size:0x198 mapped:0x8079E11C
void EndGameMenuTask(void) {
    EndGameHudTask* task = gCurrentTask;

    if (g_GameLogic._125 != 10) {
        if (g_GamePauseState._1DA == 0) {
            gSlotTable[task->_14 + 1]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 2]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            if ((gSlotTable[task->_14 + 2]._00->_5C >> 16) > 10) {
                gSlotTable[task->_14 + 2]._00->_5C = 0xA0000;
            }
        } else {
            gSlotTable[task->_14 + 1]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            if ((gSlotTable[task->_14 + 1]._00->_5C >> 16) > 10) {
                gSlotTable[task->_14 + 1]._00->_5C = 0xA0000;
            }
            gSlotTable[task->_14 + 2]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        if (gGameScene._CE != 0) {
            gSlotTable[task->_14 + 0]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 3]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 4]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            task->_1A++;
            if (task->_1A >= 45) {
                goto kill;
            }
        }
        return;
    }
kill:
    SlotTaskRelease(task);
    RemoveQueue();
}

// .text:0x0015EE2C size:0x25C mapped:0x8079DEC0
void BoxScoreCreate(void) {
    EndGameHudTask* task = gCurrentTask;
    s32 team;
    s32 i;

    SlotTaskCreate(task, lbl_3_data_274E0);
    gSlotTable[task->_14 + 55]._00->_64 = lbl_3_data_F430[g_GameLogic.logo[0].captain][0];
    gSlotTable[task->_14 + 56]._00->_64 = lbl_3_data_F430[g_GameLogic.logo[1].captain][0];
    gSlotTable[task->_14 + 55]._00->_5C = g_GameLogic.logo[0].variationID << 16;
    gSlotTable[task->_14 + 56]._00->_5C = g_GameLogic.logo[1].variationID << 16;
    if (g_GameLogic.scoreBook_teamDisplayed == 0) {
        gSlotTable[task->_14 + 56]._00->_54 &= ~SPANI_FLAG_VISIBLE;
    } else {
        gSlotTable[task->_14 + 55]._00->_54 &= ~SPANI_FLAG_VISIBLE;
    }
    team = g_GameLogic.homeTeamInd ^ g_GameLogic.scoreBook_teamDisplayed;
    if (g_GameLogic._13E[team] != 0) {
        SlotObjSetLayerCell(task, 57, 1, 3, g_GameLogic.teams[team] + 4);
    } else {
        SlotObjSetLayerCell(task, 57, 1, 3, g_GameLogic.teams[team]);
    }
    for (i = 0; i < 6; i++) {
        SlotObjSetLayerCell(task, i + 43, 1, 15, lbl_3_data_27C40[g_GameLogic.scoreBook_batter_pitcherStatsDisplayed][i]);
    }
    if (g_GameLogic.scoreBook_batter_pitcherStatsDisplayed == 0) {
        gSlotTable[task->_14 + 53]._00->_5C = 0x50000;
    } else {
        gSlotTable[task->_14 + 53]._00->_5C = 0x330000;
    }
    gGameScene._D2 = 0;
    task->_18 = 0;
    task->_1A = 0;
    task->_1C = g_GameLogic.scoreBook_teamDisplayed;
    task->_1E = g_GameLogic.scoreBook_batter_pitcherStatsDisplayed;
    task->_20 = g_GameLogic.scoreBook_scrollIndex;
    BoxScoreFillRows(task);
    ((EndGameHudTask*)gCurrentTask)->_00 = BoxScoreStep;
}

// .text:0x0015DB44 size:0x12E8 mapped:0x8079CBD8
void BoxScoreStep(void) {
    EndGameHudTask* task = gCurrentTask;
    s32 i;
    s32 flag;
    s32 j;
    s32 team;
    s32 frame;
    Sprite3BD8* sprite;

    if (task->_18 < 0xFFFE) {
        task->_18++;
    } else {
        task->_18 = 0xFFFF;
    }
    flag = 0;
    gGameScene._D2 = 0;
    if (g_GameLogic._125 == 10) {
        goto kill;
    }
    if (task->_1A == 0) {
        gGameScene._D2 = 1;
        task->_1A++;
    } else if (task->_1A == 1) {
        gGameScene._D2 = 1;
        if (task->_1E == 0) {
            sprite = gSlotTable[task->_14 + 49]._00;
            if ((sprite->_5C >> 16) >= 10) {
                sprite->_68 = flag;
            }
            sprite = gSlotTable[task->_14 + 50]._00;
            if ((sprite->_5C >> 16) >= 5) {
                sprite->_68 = flag;
            }
        } else {
            sprite = gSlotTable[task->_14 + 49]._00;
            if ((sprite->_5C >> 16) >= 5) {
                sprite->_68 = flag;
            }
            sprite = gSlotTable[task->_14 + 50]._00;
            if ((sprite->_5C >> 16) >= 10) {
                sprite->_68 = flag;
            }
        }
        sprite = gSlotTable[task->_14 + 54]._00;
        if ((sprite->_5C >> 16) >= 10) {
            sprite->_68 = flag;
        }
        if (task->_18 >= 30) {
            gSlotTable[task->_14 + 0]._00->_68 = flag;
            task->_1A++;
        }
    } else if (task->_1A == 2) {
        if (task->_20 != g_GameLogic.scoreBook_scrollIndex) {
            gGameScene._D2 = 1;
            task->_18 = 0;
            task->_1A = 7;
        } else if (task->_1C != g_GameLogic.scoreBook_teamDisplayed) {
            gGameScene._D2 = 1;
            task->_18 = 0;
            task->_1A = 3;
        } else if (task->_1E != g_GameLogic.scoreBook_batter_pitcherStatsDisplayed) {
            gGameScene._D2 = 1;
            task->_18 = 0;
            task->_1A = 5;
        } else if (g_GameLogic._125 == 8) {
            gGameScene._D2 = 1;
            task->_18 = 0;
            task->_1A = 9;
        }
    } else if (task->_1A == 3) {
        gGameScene._D2 = 1;
        flag = 0;
        if (g_GameLogic.scoreBook_logoFadeDirectionLeft_Right == 0) {
            if (task->_18 == 1) {
                gSlotTable[task->_14 + 54]._00->_5C = 0x150000;
                gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            sprite = gSlotTable[task->_14 + 54]._00;
            if ((sprite->_5C >> 16) >= 31) {
                flag = 1;
                sprite->_68 = SPANI_PLAY_MODE_STOP;
            }
        } else {
            if (task->_18 == 1) {
                gSlotTable[task->_14 + 54]._00->_5C = 0xA0000;
                gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            sprite = gSlotTable[task->_14 + 54]._00;
            if ((sprite->_5C >> 16) >= 20) {
                flag = 1;
                sprite->_68 = SPANI_PLAY_MODE_STOP;
            }
        }
        for (i = 2; i <= 42; i++) {
            gSlotTable[task->_14 + i]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        }
        if (flag) {
            task->_1A = 4;
            task->_18 = 0;
        }
    } else if (task->_1A == 4) {
        gGameScene._D2 = 1;
        if (task->_18 == 1) {
            task->_1C = g_GameLogic.scoreBook_teamDisplayed;
            if (task->_1C == 0) {
                gSlotTable[task->_14 + 55]._00->_54 |= SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 56]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            } else {
                gSlotTable[task->_14 + 55]._00->_54 &= ~SPANI_FLAG_VISIBLE;
                gSlotTable[task->_14 + 56]._00->_54 |= SPANI_FLAG_VISIBLE;
            }
            team = g_GameLogic.homeTeamInd ^ task->_1C;
            if (g_GameLogic._13E[team] != 0) {
                SlotObjSetLayerCell(task, 57, 1, 3, g_GameLogic.teams[team] + 4);
            } else {
                SlotObjSetLayerCell(task, 57, 1, 3, g_GameLogic.teams[team]);
            }
            BoxScoreFillRows(task);
        }
        if (g_GameLogic.scoreBook_logoFadeDirectionLeft_Right == 1) {
            if (task->_18 == 1) {
                gSlotTable[task->_14 + 54]._00->_5C = 0x1F0000;
                gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            if ((gSlotTable[task->_14 + 54]._00->_5C >> 16) <= 21) {
                gSlotTable[task->_14 + 54]._00->_5C = 0xA0000;
                flag = 1;
                gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_STOP;
            }
        } else {
            if (task->_18 == 1) {
                gSlotTable[task->_14 + 54]._00->_5C = 0x140000;
                gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            if ((gSlotTable[task->_14 + 54]._00->_5C >> 16) <= 10) {
                gSlotTable[task->_14 + 54]._00->_5C = 0xA0000;
                flag = 1;
                gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_STOP;
            }
        }
        for (i = 2; i <= 42; i++) {
            gSlotTable[task->_14 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        if (flag) {
            task->_1A = 2;
            task->_18 = 0;
        }
    } else if (task->_1A == 5) {
        gGameScene._D2 = 1;
        if (task->_18 == 1) {
            for (i = 7; i <= 48; i++) {
                gSlotTable[task->_14 + i]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        if (task->_1E == 0) {
            sprite = gSlotTable[task->_14 + 49]._00;
            if ((sprite->_5C >> 16) <= 5) {
                sprite->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                sprite->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            sprite = gSlotTable[task->_14 + 50]._00;
            if ((sprite->_5C >> 16) >= 10) {
                sprite->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                sprite->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        } else {
            sprite = gSlotTable[task->_14 + 50]._00;
            if ((sprite->_5C >> 16) <= 5) {
                sprite->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                sprite->_68 = SPANI_PLAY_MODE_REVERSE;
            }
            sprite = gSlotTable[task->_14 + 49]._00;
            if ((sprite->_5C >> 16) >= 10) {
                sprite->_68 = SPANI_PLAY_MODE_STOP;
            } else {
                sprite->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        if (task->_18 >= 8) {
            task->_1A = 6;
            task->_18 = 0;
        }
    } else if (task->_1A == 6) {
        gGameScene._D2 = 1;
        if (task->_18 == 1) {
            task->_1E = g_GameLogic.scoreBook_batter_pitcherStatsDisplayed;
            for (i = 7; i <= 48; i++) {
                gSlotTable[task->_14 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            for (i = 0; i < 6; i++) {
                SlotObjSetLayerCell(task, i + 43, 1, 15, lbl_3_data_27C40[task->_1E][i]);
            }
            if (task->_1E == 0) {
                gSlotTable[task->_14 + 53]._00->_5C = 0x50000;
            } else {
                gSlotTable[task->_14 + 53]._00->_5C = 0x330000;
            }
            BoxScoreFillRows(task);
        }
        if (task->_18 >= 8) {
            task->_1A = 2;
            task->_18 = 0;
        }
    } else if (task->_1A == 7) {
        gGameScene._D2 = 1;
        if (task->_18 == 1) {
            for (i = 2; i <= 42; i++) {
                if (i != 12 && i != 18 && i != 24 && i != 30 && i != 36 && i != 42) {
                    gSlotTable[task->_14 + i]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                }
            }
        }
        if (task->_18 >= 8) {
            task->_1A = 8;
            task->_18 = 0;
        }
    } else if (task->_1A == 8) {
        gGameScene._D2 = 1;
        if (task->_18 == 1) {
            task->_20 = g_GameLogic.scoreBook_scrollIndex;
            for (i = 2; i <= 42; i++) {
                gSlotTable[task->_14 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            BoxScoreFillRows(task);
        }
        if (task->_18 >= 8) {
            task->_1A = 2;
            task->_18 = 0;
        }
    } else {
        gGameScene._D2 = 1;
        gSlotTable[task->_14 + 0]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        // The index is written as an offset like the others: `+ 0` makes it an int,
        // which the target scales with slwi where task->_14 alone gives rlwinm.
        frame = gSlotTable[task->_14 + 0]._00->_5C >> 16;
        if (frame == 10) {
            gSlotTable[task->_14 + 54]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 51]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            if (task->_1E == 0) {
                gSlotTable[task->_14 + 53]._00->_5C = 0x50000;
                gSlotTable[task->_14 + 53]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            } else {
                gSlotTable[task->_14 + 53]._00->_5C = 0x330000;
                gSlotTable[task->_14 + 53]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        if (frame <= lbl_3_data_27C4C[0] + 5) {
            if (task->_1E == 0) {
                gSlotTable[task->_14 + 49]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 50]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            } else {
                gSlotTable[task->_14 + 49]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 50]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            }
        }
        for (i = 0; i < 5; i++) {
            if (frame <= lbl_3_data_27C4C[i] + 5) {
                gSlotTable[task->_14 + 2 + i]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        for (i = 0; i < 6; i++) {
            if (frame <= lbl_3_data_27C4C[i] + 5) {
                gSlotTable[task->_14 + 43 + i]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            }
        }
        for (i = 0; i < 6; i++) {
            if (frame <= lbl_3_data_27C4C[i] + 5) {
                for (j = 0; j < 6; j++) {
                    gSlotTable[task->_14 + 7 + i * 6 + j]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                }
            }
        }
        if ((gSlotTable[task->_14 + 0]._00->_5C >> 16) == 0) {
            goto kill;
        }
    }
    if (task->_1A >= 2) {
        if (task->_1E == 0) {
            sprite = gSlotTable[task->_14 + 53]._00;
            if ((sprite->_5C >> 16) >= 45) {
                sprite->_5C = 0x50000;
            }
        } else {
            sprite = gSlotTable[task->_14 + 53]._00;
            if ((sprite->_5C >> 16) >= 93) {
                sprite->_5C = 0x330000;
            }
        }
    }
    if (task->_20 == 0) {
        sprite = gSlotTable[task->_14 + 52]._00;
        if ((sprite->_5C >> 16) >= 302 || (sprite->_5C >> 16) < 202) {
            sprite->_5C = 0xCA0000;
        }
    } else if (task->_20 == 4) {
        sprite = gSlotTable[task->_14 + 52]._00;
        if ((sprite->_5C >> 16) >= 201 || (sprite->_5C >> 16) < 101) {
            sprite->_5C = 0x650000;
        }
    } else {
        sprite = gSlotTable[task->_14 + 52]._00;
        if ((sprite->_5C >> 16) >= 100) {
            sprite->_5C = 0;
        }
    }
    return;
kill:
    SlotTaskRelease(task);
    RemoveQueue();
}

// .text:0x0015D1D8 size:0x96C mapped:0x8079C26C
void BoxScoreFillRows(EndGameHudTask* task) {
    s32 order[5];
    s32 i;
    s32 j;
    s32 total;
    s32 total2;
    s32 rate;
    PlayerGameStats* bat;
    PitcherGameStats* pitch;
    s32 team;

    team = task->_1C ^ g_GameLogic.homeTeamInd;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 9; j++) {
            if (i + task->_20 == lbl_80354720[team][j].battingSlot) {
                order[i] = j;
                SlotObjSetLayerCell(task, i + 2, 1, 13, inMemRoster[team][j].stats.CharID);
                break;
            }
        }
    }
    if (task->_1E == 0) {
        for (i = 0; i < 5; i++) {
            bat = &lbl_803537E4[team][order[i]];
            SlotObjSetStatDigits(task, i + 7, bat->_05, 3);
            SlotObjSetStatDigits(task, i + 13, bat->_10, 3);
            SlotObjSetStatDigits(task, i + 19, bat->_09, 3);
            SlotObjSetStatDigits(task, i + 25, bat->_12, 3);
            SlotObjSetStatDigits(task, i + 31, bat->_24, 3);
            if (bat->_04 == 0) {
                SlotObjSetStatDigits(task, i + 37, 0, 22);
            } else {
                total = bat->_05 * 10000 / bat->_04;
                if (total % 10 >= 5) {
                    total += 10;
                }
                SlotObjSetStatDigits(task, i + 37, total / 10, 10);
            }
        }
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._05;
        }
        SlotObjSetStatDigits(task, 12, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._10;
        }
        SlotObjSetStatDigits(task, 18, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._09;
        }
        SlotObjSetStatDigits(task, 24, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._12;
        }
        SlotObjSetStatDigits(task, 30, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._24;
        }
        SlotObjSetStatDigits(task, 36, total, 3);
        total = 0;
        total2 = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._05;
            total2 += lbl_803537E4[team][j]._04;
        }
        rate = total * 10000 / total2;
        if (rate % 10 >= 5) {
            rate += 10;
        }
        SlotObjSetStatDigits(task, 42, rate / 10, 10);
    } else {
        for (i = 0; i < 5; i++) {
            bat = &lbl_803537E4[team][order[i]];
            pitch = &lbl_803535C8[team][order[i]];
            SlotObjSetStatDigits(task, i + 7, bat->_23, 3);
            if (pitch->_00 == 0) {
                SlotObjSetStatDigits(task, i + 13, 0, 21);
                SlotObjSetStatDigits(task, i + 19, 0, 21);
                SlotObjSetStatDigits(task, i + 25, 0, 21);
                SlotObjSetStatDigits(task, i + 31, 0, 21);
            } else {
                SlotObjSetStatDigits(task, i + 13, pitch->_0A, 3);
                SlotObjSetStatDigits(task, i + 19, pitch->_1C, 3);
                SlotObjSetStatDigits(task, i + 25, pitch->_02, 3);
                SlotObjSetStatDigits(task, i + 31, pitch->_1D, 3);
            }
            if (pitch->_1A != 0) {
                rate = pitch->_04 * 27000 / pitch->_1A;
                if (rate % 10 >= 5) {
                    rate += 10;
                }
                rate /= 10;
            } else if (pitch->_00 != 0) {
                rate = 9999;
            } else {
                rate = 0;
            }
            if (pitch->_00 == 0) {
                SlotObjSetStatDigits(task, i + 37, 0, 22);
            } else {
                SlotObjSetStatDigits(task, i + 37, rate, 11);
            }
        }
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803537E4[team][j]._23;
        }
        SlotObjSetStatDigits(task, 12, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803535C8[team][j]._0A;
        }
        SlotObjSetStatDigits(task, 18, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803535C8[team][j]._1C;
        }
        SlotObjSetStatDigits(task, 24, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803535C8[team][j]._02;
        }
        SlotObjSetStatDigits(task, 30, total, 3);
        total = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803535C8[team][j]._1D;
        }
        SlotObjSetStatDigits(task, 36, total, 3);
        total = 0;
        total2 = 0;
        for (j = 0; j < 9; j++) {
            total += lbl_803535C8[team][j]._04;
            total2 += lbl_803535C8[team][j]._1A;
        }
        if (total2 == 0) {
            rate = 9999;
        } else {
            rate = total * 27000 / total2;
            if (rate % 10 >= 5) {
                rate += 10;
            }
            rate /= 10;
        }
        SlotObjSetStatDigits(task, 42, rate, 11);
    }
}

// .text:0x0015C6E4 size:0xAF4 mapped:0x8079B778
void SlotObjSetStatDigits(EndGameHudTask* task, s32 id, s32 value, s32 type) {
    s32 rem;
    s32 whole;

    SlotObjClearLayerCells(task, id);
    if (type == 21) {
        gSlotTable[task->_14 + id]._00->_64 = 0x10;
        SlotObjSetLayerCell(task, id, 1, 0x1A, 14);
        SlotObjSetLayerCell(task, id, 2, 0x1A, 14);
    } else if (type == 22) {
        gSlotTable[task->_14 + id]._00->_64 = 0x15;
        SlotObjSetLayerCell(task, id, 3, 0x1A, 14);
        SlotObjSetLayerCell(task, id, 2, 0x1A, 14);
        SlotObjSetLayerCell(task, id, 1, 0x1A, 14);
        SlotObjSetLayerCell(task, id, 6, 0x1A, 14);
        SlotObjSetLayerCell(task, id, 5, 0x1A, 14);
        SlotObjSetLayerCell(task, id, 4, 0x1A, 14);
    } else if (type == 10) {
        if (value >= 1000) {
            gSlotTable[task->_14 + id]._00->_64 = 0x18;
            SlotObjSetLayerCell(task, id, 1, 0x1A, 1);
            SlotObjSetLayerCell(task, id, 3, 0x1A, 0);
            SlotObjSetLayerCell(task, id, 4, 0x1A, 0);
            SlotObjSetLayerCell(task, id, 5, 0x1A, 0);
            SlotObjSetLayerCell(task, id, 6, 0x1A, 1);
            SlotObjSetLayerCell(task, id, 8, 0x1A, 0);
            SlotObjSetLayerCell(task, id, 9, 0x1A, 0);
            SlotObjSetLayerCell(task, id, 10, 0x1A, 0);
        } else {
            gSlotTable[task->_14 + id]._00->_64 = 0x19;
            SlotObjSetLayerCell(task, id, 2, 0x1A, value / 100);
            SlotObjSetLayerCell(task, id, 3, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 4, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 6, 0x1A, value / 100);
            SlotObjSetLayerCell(task, id, 7, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 8, 0x1A, value % 10);
        }
    } else if (type == 11) {
        if (value >= 1000) {
            if (value >= 10000) {
                value = 9999;
            }
            gSlotTable[task->_14 + id]._00->_64 = 0x17;
            SlotObjSetLayerCell(task, id, 1, 0x1A, value / 1000);
            SlotObjSetLayerCell(task, id, 2, 0x1A, (value / 100) % 10);
            SlotObjSetLayerCell(task, id, 4, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 5, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 6, 0x1A, value / 1000);
            SlotObjSetLayerCell(task, id, 7, 0x1A, (value / 100) % 10);
            SlotObjSetLayerCell(task, id, 9, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 10, 0x1A, value % 10);
        } else {
            gSlotTable[task->_14 + id]._00->_64 = 0x16;
            SlotObjSetLayerCell(task, id, 1, 0x1A, (value / 100) % 10);
            SlotObjSetLayerCell(task, id, 3, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 4, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 5, 0x1A, (value / 100) % 10);
            SlotObjSetLayerCell(task, id, 7, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 8, 0x1A, value % 10);
        }
    } else {
        if (type == 12) {
            rem = value % 3;
            whole = value / 3;
            if (value == 0) {
                gSlotTable[task->_14 + id]._00->_64 = 0x11;
                SlotObjSetLayerCell(task, id, 1, 0x1A, 11);
                SlotObjSetLayerCell(task, id, 2, 0x1A, 11);
                return;
            }
            if (rem != 0) {
                if (whole >= 10) {
                    gSlotTable[task->_14 + id]._00->_64 = 0x14;
                    SlotObjSetLayerCell(task, id, 1, 0x1A, whole / 10);
                    SlotObjSetLayerCell(task, id, 2, 0x1A, whole % 10);
                    SlotObjSetLayerCell(task, id, 3, 0x1A, rem + 11);
                    SlotObjSetLayerCell(task, id, 4, 0x1A, whole / 10);
                    SlotObjSetLayerCell(task, id, 5, 0x1A, whole % 10);
                    SlotObjSetLayerCell(task, id, 6, 0x1A, rem + 11);
                } else if (whole != 0) {
                    gSlotTable[task->_14 + id]._00->_64 = 0x12;
                    SlotObjSetLayerCell(task, id, 1, 0x1A, whole);
                    SlotObjSetLayerCell(task, id, 2, 0x1A, rem + 11);
                    SlotObjSetLayerCell(task, id, 3, 0x1A, whole);
                    SlotObjSetLayerCell(task, id, 4, 0x1A, rem + 11);
                } else {
                    gSlotTable[task->_14 + id]._00->_64 = 0x11;
                    SlotObjSetLayerCell(task, id, 1, 0x1A, rem + 11);
                    SlotObjSetLayerCell(task, id, 2, 0x1A, rem + 11);
                }
                return;
            }
            value = whole;
        }
        if (value < 10) {
            gSlotTable[task->_14 + id]._00->_64 = 0x10;
            SlotObjSetLayerCell(task, id, 1, 0x1A, value);
            SlotObjSetLayerCell(task, id, 2, 0x1A, value);
        } else if (type == 2 || value < 100) {
            if (value >= 100) {
                value = 99;
            }
            gSlotTable[task->_14 + id]._00->_64 = 0x13;
            SlotObjSetLayerCell(task, id, 2, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 1, 0x1A, value / 10);
            SlotObjSetLayerCell(task, id, 4, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 3, 0x1A, value / 10);
        } else {
            if (value >= 1000) {
                value = 999;
            }
            gSlotTable[task->_14 + id]._00->_64 = 0x15;
            SlotObjSetLayerCell(task, id, 3, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 2, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 1, 0x1A, value / 100);
            SlotObjSetLayerCell(task, id, 6, 0x1A, value % 10);
            SlotObjSetLayerCell(task, id, 5, 0x1A, (value / 10) % 10);
            SlotObjSetLayerCell(task, id, 4, 0x1A, value / 100);
        }
    }
}

// .text:0x0015C638 size:0xAC mapped:0x8079B6CC
void EndGameResultBannerInit(void) {
    EndGameHudTask* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_27C54);
    if (lbl_80353A90._104 == 2) {
        gSlotTable[task->_14 + 0]._00->_64 = 0xD3;
    } else if (lbl_80353A90._104 == 3) {
        gSlotTable[task->_14 + 0]._00->_64 = 0xC0;
    }
    ((EndGameHudTask*)gCurrentTask)->_00 = EndGameResultBannerTask;
}

// .text:0x0015C5F4 size:0x44 mapped:0x8079B688
void EndGameResultBannerTask(void) {
    EndGameHudTask* task = gCurrentTask;

    if (g_GameLogic._125 == 7) {
        SlotTaskRelease(task);
        RemoveQueue();
    }
}
