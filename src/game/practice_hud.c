#include "game/practice_hud.h"
#include "game/hud_state.h"
#include "game/pause_state.h"
#include "static/menu_screen.h"
#include "static/text_state.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/m_sound.h"
#include "game/hud_live_ball.h"
#include "game/hud_elements.h"
#include "game/pause_menu_sprites.h"
#include "game/hud_at_bat.h"
#include "game/minigame_hud.h"
#include "static/sound_bank.h"
#include "static/game_rules_menu.h"
#include "static/char_select.h"
#include "static/spani_desc.h"
#include "static/spani_enums.h"
#include "static/task.h"

typedef struct PracticeHudTask {
    /* 0x00 */ void (*_00)(void);
    /* 0x04 */ u8 _04[0x14 - 0x4];
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    union {
        /* 0x1C */ u16 _1C_arr[4]; // text window ids
        struct {
            /* 0x1C */ u16 _1C;
            /* 0x1E */ u16 _1E;
            /* 0x20 */ u16 _20;
            /* 0x22 */ u16 _22;
        };
    };
} PracticeHudTask;

typedef struct Sprite3A48 {
    /* 0x00 */ u8 _00[0x54];
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x64 - 0x60];
    /* 0x64 */ u16 _64;
    /* 0x66 */ u8 _66[0x68 - 0x66];
    /* 0x68 */ u8 _68;
    /* 0x69 */ u8 _69;
} Sprite3A48;

typedef struct {
    /* 0x00 */ Sprite3A48* _00;
    /* 0x04 */ u8 _04[0x8 - 0x4];
} SlotEntry3A48; // size: 0x8

extern SlotEntry3A48 gSlotTable[];
extern void* gCurrentTask;

// In the 0x8110-0xD5B8 block outside every unit's .data range
extern u8 lbl_3_data_9D50[][5];
extern u8 lbl_3_data_A594[4];
extern SpaniDesc lbl_3_data_B1BC[];
extern u16 lbl_3_data_B3DC[6];
extern u16 lbl_3_data_B3E8[6];
extern SpaniDesc lbl_3_data_B3F4[];
extern SpaniDesc lbl_3_data_B5D4[];
extern s16 lbl_3_data_B834[5][4];
extern SpaniDesc lbl_3_data_B85C[];
extern u16 lbl_3_data_BA5C[10];
extern SpaniDesc lbl_3_data_BA70[];
extern SpaniDesc lbl_3_data_BD50[];
extern SpaniDesc lbl_3_data_BD90[];
// In practice_menu's .data range
typedef struct {
    /* 0x0 */ s16 _00;
    /* 0x2 */ s16 _02;
} PracticeGoalLabel; // size: 0x4
extern PracticeGoalLabel lbl_3_data_103B8[4][4][4];
extern u8 lbl_3_data_FAC4[8];
extern u8 lbl_3_data_FAF4[4][4];
extern s16 lbl_3_data_104B8[16][2][3];

extern void TextReleaseTaskRefs(PracticeHudTask* task);
extern u16 TextCreateForObject(PracticeHudTask* task, s32, u16, s32, s32, s32);
extern void TextSetRevealSpeed(s32 id, s32, s32);
extern void TextSetString(s32 id, s32, s32);
extern void TextClearSlot(s32 id);
extern void SlotTaskRelease(PracticeHudTask* task);
extern void SlotTaskCreate(PracticeHudTask* task, SpaniDesc* desc);
extern void SlotObjSetLayerCell(PracticeHudTask* task, s32, s32, s32, s32);

static inline Sprite3A48* getSprite(PracticeHudTask* task, s32 i) {
    s32 idx = task->_14 + i;
    return gSlotTable[idx]._00;
}
static inline u32 getFrame(PracticeHudTask* task, s32 i) {
    i += task->_14;
    return gSlotTable[i]._00->_5C >> 16;
}

static inline BOOL isAnimDone(Sprite3A48* sprite) {
    return sprite->_69 == 2 ? TRUE : FALSE;
}

static inline void setScreen(u8 id) {
    gScreenBanner._00 = id;
    gScreenBanner._09 = gScreenBanner._08;
    gScreenBanner._08 = gScreenBannerTable[id].frame;
}

// .text:0x0015A9F4 size:0x3A0 mapped:0x80799A88
void PracticeHudUpdate(void) {
    if (g_GameLogic.secondaryGameMode == 17 || g_GameLogic.framesOfExitingToMenu != 0) {
        return;
    }
    if (g_GameLogic.secondaryGameMode == 10) {
        gGameScene._A7 = 0;
        PracticeHudMenuUpdate();
        return;
    }
    if (g_Practice.practiceType_2 == 0 || g_Practice.practiceType_2 == 1 || g_Practice.practiceType_2 == 2 || g_Practice.practiceType_2 == 3) {
        PracticeDiagramTextSpawnCheck();
    }
    if (g_Practice._1C7 != 0) {
        if (g_Practice.frames_onPauseScreen == 1) {
            InsertQueue(PauseMenuListCreate, 2);
        }
    } else if (g_Practice._19F != 0) {
        if (g_GamePauseState._1D2 == 1 && g_Practice.frames_onPauseScreen2 == 1) {
            if (gGameScene._AA == 0) {
                InsertQueue(PauseBackdropCreate, 2);
            }
            InsertQueue(PauseMenuListCreate, 2);
        }
        if (g_GamePauseState._1D2 == 3 && g_GamePauseState._1D3 == 3) {
            InsertQueue(PauseGuidePagesCreate, 2);
        }
    }
    if (g_Practice.loadingGuidedPractice != 0 && g_Practice._1D5 == 0) {
        InsertQueue(PracticeTipWindowInit, 2);
        g_Practice._1D5 = 1;
    }
    UpdatePlayCallQueue();
    if ((g_Practice.practiceType_2 == 4 || g_Practice.practiceType_2 == 3) && g_Practice.practiceLevel != 4 && g_Practice.practiceLevel != 5) {
        HudDiamondSpawn();
    }
    PracticeHudCreateElements();
    if (g_Practice.practiceLevel == 7 || g_Practice.practiceLevel == 6) {
        HudSpawnLiveBallElements();
    }
    PracticeGoalHudSpawnCheck();
}

// .text:0x0015A75C size:0x298 mapped:0x807997F0
void PracticeHudCreateElements(void) {
    if (g_GameLogic.hudElementLoadingInd != 0 && gGameScene._A5 == 0 && g_Practice.instructionNumber < 0) {
        gGameScene._A5 = 1;
        gGameScene._A6 = 0;
        gGameScene._A7 = 255;
        if (g_Practice.practiceLevel == 4) {
            InsertQueue(HudBatChargeCreate, 2);
        } else if (g_Practice.practiceLevel == 5) {
            InsertQueue(HudPitchChargeCreate, 2);
        } else if (g_Practice.practiceType_2 == 4) {
            InsertQueue(HudCountLampsCreate, 2);
            InsertQueue(HudBatterPitcherPanelCreate, 2);
        } else if (g_Practice.practiceType_2 == 0) {
            if (g_Practice.practiceLevel == 1) {
                InsertQueue(HudPitchChargeCreate, 2);
            }
        } else if (g_Practice.practiceType_2 == 1) {
            if (g_Practice.practiceLevel == 1) {
                InsertQueue(HudBatChargeCreate, 2);
            }
        }
    }
    if (gGameScene._A5 != 0 && gGameScene._A6 < 255) {
        if (gGameScene._A6 < 240) {
            gGameScene._A6 += 16;
        } else {
            gGameScene._A6 = 255;
        }
    }
    if (gGameScene._A7 != 0 && gGameScene._A7 < 255) {
        if (gGameScene._A7 <= 16) {
            gGameScene._A7 = 0;
            gGameScene._A5 = 0;
        } else {
            gGameScene._A7 -= 16;
        }
    } else if (gGameScene._A5 != 0) {
        if (g_GameLogic.gameStatus != GAME_STATUS_AT_BAT && g_GameLogic.gameStatus != GAME_STATUS_DEFAULT && g_GameLogic.gameStatus != GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY) {
            gGameScene._A7 = 240;
        }
        if (g_GamePauseState._1D5 != 0) {
            gGameScene._A7 = 240;
        }
        if (g_Practice._19F != 0 && (g_GamePauseState._1D2 == 7 || g_GamePauseState._1D2 == 9 || g_GamePauseState._1D2 == 11)) {
            gGameScene._A7 = 0;
            gGameScene._A5 = 0;
        }
        if (g_Practice._1C7 != 0 && (g_GamePauseState._1D2 == 5 || g_GamePauseState._1D2 == 11 || g_GamePauseState._1D2 == 7)) {
            gGameScene._A7 = 0;
            gGameScene._A5 = 0;
        }
    }
    if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION) {
        gGameScene._A7 = 0;
        gGameScene._A5 = 0;
    }
}

// .text:0x0015A448 size:0x314 mapped:0x807994DC
void PracticeHudMenuUpdate(void) {
    if (g_GameLogic.secondaryGameMode == 10) {
        if (gGameScene._D9 == 0 && g_GameLogic.framesOfExitingToMenu == 0) {
            InsertQueue(MinigameMenuHeaderTask, 2);
            InsertQueue(ScreenBannerTaskInit, 2);
            setScreen(60);
        }
        if (g_Practice.practiceType_1 == 0) {
            if (g_Practice.practiceState == 2) {
                if (gGameScene._C0 == 0) {
                    InsertQueue(PracticeTypeMenuInit, 2);
                }
                if (gGameScene._BC == 0) {
                    InsertQueue(MinigameSelectInfoPanelTask, 2);
                }
                setScreen(60);
            }
            if (g_Practice.practiceState == 7 && g_Practice.framesSincePracticeMenuDefaultTransition == 1) {
                MessageWindowOpen(0, 1, 1, 0, 137);
                InsertQueue(MessageWindowCreate, 2);
            }
        }
        if (g_Practice.practiceType_1 == 1 || g_Practice.practiceType_1 == 2 || g_Practice.practiceType_1 == 3 || g_Practice.practiceType_1 == 4 || g_Practice.practiceType_1 == 5) {
            if (g_Practice.practiceState == 0) {
                if (gGameScene._C0 == 0) {
                    InsertQueue(PracticeTypeMenuInit, 2);
                }
                if (gGameScene._C1 == 0) {
                    InsertQueue(PracticeLessonMenuInit, 2);
                }
                if (gGameScene._BC == 0) {
                    InsertQueue(MinigameSelectInfoPanelTask, 2);
                }
                setScreen(61);
            }
        }
    }
    if (g_Practice.practiceType_1 == 6) {
        if (g_Practice.practiceState == 1 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
            if (gGameScene._C1 == 0) {
                gGameScene._C2 = 1;
                InsertQueue(PracticeLessonMenuInit, 2);
            }
            InsertQueue(CharSelectGridBuildSprites, 2);
            InsertQueue(PracticeCharPanelInit, 2);
            setScreen(62);
        }
        if (g_Practice.practiceState == 5) {
            CharSelectGridClose(0);
        }
        if (g_Practice.practiceState == 4) {
            CharSelectGridClose(1);
        }
    }
}

// .text:0x0015A244 size:0x204 mapped:0x807992D8
void PracticeTypeMenuInit(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 i;

    SlotTaskCreate(task, lbl_3_data_B1BC);
    for (i = 0; i < 5; i++) {
        gSlotTable[task->_14 + i + 6]._00->_5C = lbl_3_data_B3DC[lbl_3_data_FAC4[i]] << 16;
    }
    task->_1C = 1;
    if (g_Practice.practiceType_1 == 1 || g_Practice.practiceType_1 == 2 || g_Practice.practiceType_1 == 3 || g_Practice.practiceType_1 == 4 || g_Practice.practiceType_1 == 5) {
        gSlotTable[task->_14]._00->_64 = lbl_3_data_B3E8[g_Practice.practiceType];
        gSlotTable[task->_14]._00->_5C = 50 << 16;
        gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 1 + g_Practice.practiceType]._00->_5C = 105 << 16;
        gSlotTable[task->_14 + 11 + g_Practice.practiceType]._00->_5C = 105 << 16;
        task->_1C = 5;
    }
    gGameScene._C0 = 1;
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeTypeMenuTask;
}

// .text:0x00159D50 size:0x4F4 mapped:0x80798DE4
void PracticeTypeMenuTask(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 i;
    s32 count;
    u32 frame;

    if (gGameScene._96 == 0 && g_Practice.practiceType_1 != 6 && g_GameLogic.secondaryGameMode == 10) {
        if (task->_1C == 1) {
            if ((gSlotTable[task->_14]._00->_5C >> 16) >= 25) {
                gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
                task->_1C = 2;
            }
        } else if (task->_1C == 2) {
            for (i = 0; i < 5; i++) {
                if (g_Practice.practiceType == i) {
                    if ((gSlotTable[task->_14 + i + 1]._00->_5C >> 16) < 90) {
                        gSlotTable[task->_14 + i + 1]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + i + 11]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    } else {
                        gSlotTable[task->_14 + i + 1]._00->_5C = 10 << 16;
                        gSlotTable[task->_14 + i + 11]._00->_5C = 10 << 16;
                    }
                } else {
                    frame = gSlotTable[task->_14 + i + 1]._00->_5C >> 16;
                    if (frame > 10) {
                        gSlotTable[task->_14 + i + 1]._00->_5C = 10 << 16;
                        gSlotTable[task->_14 + i + 1]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                        gSlotTable[task->_14 + i + 11]._00->_5C = 10 << 16;
                        gSlotTable[task->_14 + i + 11]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                    } else if (frame != 0) {
                        gSlotTable[task->_14 + i + 1]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                        gSlotTable[task->_14 + i + 11]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                    } else {
                        gSlotTable[task->_14 + i + 1]._00->_68 = SPANI_PLAY_MODE_STOP;
                        gSlotTable[task->_14 + i + 11]._00->_68 = SPANI_PLAY_MODE_STOP;
                    }
                }
            }
            if (g_Practice.practiceState == 5) {
                gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14]._00->_64 = lbl_3_data_B3E8[g_Practice.practiceType];
                gSlotTable[task->_14 + 1 + g_Practice.practiceType]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 1 + g_Practice.practiceType]._00->_5C = 90 << 16;
                gSlotTable[task->_14 + 11 + g_Practice.practiceType]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 11 + g_Practice.practiceType]._00->_5C = 90 << 16;
                task->_1C = 3;
            }
        } else if (task->_1C == 3) {
            if ((gSlotTable[task->_14]._00->_5C >> 16) >= 40) {
                gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
            }
            if (g_Practice.practiceType_1 == 1 || g_Practice.practiceType_1 == 2 || g_Practice.practiceType_1 == 3 || g_Practice.practiceType_1 == 4 ||
                g_Practice.practiceType_1 == 5)
            {
                if (g_Practice.practiceState == 3) {
                    if (g_Practice.practiceType_2 == 4) {
                        gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                        task->_1C = 9;
                    }
                } else if (g_Practice.practiceState == 6) {
                    gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                    gSlotTable[task->_14 + 1 + g_Practice.practiceType]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                    gSlotTable[task->_14 + 11 + g_Practice.practiceType]._00->_68 = SPANI_PLAY_MODE_REVERSE;
                    task->_1C = 4;
                }
            }
        } else if (task->_1C == 4) {
            count = 0;
            if ((gSlotTable[task->_14]._00->_5C >> 16) <= 25) {
                count = 1;
                gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
            }
            if ((gSlotTable[task->_14 + 1 + g_Practice.practiceType]._00->_5C >> 16) <= 90) {
                count++;
                gSlotTable[task->_14 + 1 + g_Practice.practiceType]._00->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 11 + g_Practice.practiceType]._00->_68 = SPANI_PLAY_MODE_STOP;
            }
            if (count >= 2) {
                task->_1C = 2;
            }
        } else if (task->_1C == 5) {
            if ((gSlotTable[task->_14]._00->_5C >> 16) <= 40) {
                gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
                task->_1C = 3;
            }
        }
    } else {
        SlotTaskRelease(task);
        RemoveQueue();
        gGameScene._C0 = 0;
    }
}

// .text:0x001599B8 size:0x398 mapped:0x80798A4C
void PracticeLessonMenuInit(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 i;

    SlotTaskCreate(task, lbl_3_data_B5D4);
    task->_1C = 0xFFFF;
    task->_1E = 0xFFFF;
    task->_20 = 0xFFFF;
    task->_22 = 0xFFFF;
    for (i = 0; i < 4; i++) {
        SlotObjSetLayerCell(task, i + 2, 1, 119, i);
        SlotObjSetLayerCell(task, i + 2, 2, 119, i + 4);
        if (g_Practice.practiceType_1 == 5 || g_Practice.practiceType_1 == 6) {
            gSlotTable[task->_14 + 10 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        } else if (g_Practice._1B2[g_Practice.practiceType_2][i] == 0) {
            gSlotTable[task->_14 + 10 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        task->_1C_arr[i] = TextCreateForObject(task, i + 14, i, 5, lbl_3_data_B834[g_Practice.practiceType_2][i], 0);
    }
    for (; i < 4; i++) {
        gSlotTable[task->_14 + 2 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 6 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 14 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        gSlotTable[task->_14 + 10 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
    }
    task->_18 = 0;
    if (gGameScene._C2 != 0) {
        task->_18 = 2;
        gSlotTable[task->_14]._00->_5C = 15 << 16;
    }
    gGameScene._C1 = 1;
    task->_1A = 0;
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeLessonMenuTask;
}

// .text:0x001595F4 size:0x3C4 mapped:0x80798688
void PracticeLessonMenuTask(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 i;

    if (g_GameLogic.secondaryGameMode == 10 &&
        (g_Practice.practiceType_1 == 1 || g_Practice.practiceType_1 == 2 || g_Practice.practiceType_1 == 3 || g_Practice.practiceType_1 == 4 ||
         g_Practice.practiceType_1 == 5 || g_Practice.practiceType_1 == 6))
    {
        if (task->_18 == 0) {
            task->_18 = 1;
        } else if (task->_18 == 1) {
            if ((s32)(gSlotTable[task->_14]._00->_5C >> 16) >= 15) {
                task->_18 = 2;
            }
        } else if (task->_18 == 2) {
            task->_1A += 32;
            if (task->_1A > 255) {
                task->_1A = 255;
            }
            for (i = 0; i < 4; i++) {
                if (g_Practice.subMenuCursor == i) {
                    if (g_Practice.practiceState == 3 || g_Practice.practiceState == 4) {
                        gSlotTable[task->_14 + 2 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 6 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                    } else {
                        if ((s32)(gSlotTable[task->_14 + 2 + i]._00->_5C >> 16) < 9) {
                            gSlotTable[task->_14 + 2 + i]._00->_68 = SPANI_PLAY_MODE_FORWARD;
                        } else {
                            gSlotTable[task->_14 + 2 + i]._00->_68 = SPANI_PLAY_MODE_STOP;
                        }
                        gSlotTable[task->_14 + 6 + i]._00->_5C = 1 << 16;
                        gSlotTable[task->_14 + 6 + i]._00->_68 = SPANI_PLAY_MODE_STOP;
                    }
                } else {
                    gSlotTable[task->_14 + 2 + i]._00->_5C = 0;
                    gSlotTable[task->_14 + 2 + i]._00->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 6 + i]._00->_5C = 0;
                    gSlotTable[task->_14 + 6 + i]._00->_68 = SPANI_PLAY_MODE_STOP;
                }
            }
            if (g_Practice.practiceType_1 != 6 && g_Practice.practiceState == 6) {
                task->_18 = 3;
            }
        } else if (task->_18 == 3) {
            if (task->_1A >= 32) {
                task->_1A -= 32;
            } else {
                task->_1A = 0;
            }
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 1]._00->_68 = SPANI_PLAY_MODE_REVERSE;
        }
        for (i = 0; i < 4; i++) {
            gSlotTable[task->_14 + 14 + i]._00->_58 = task->_1A | (gSlotTable[task->_14 + 14 + i]._00->_58 & ~0xFF);
        }
        return;
    }
    gGameScene._C1 = 0;
    gGameScene._C2 = 0;
    for (i = 0; i < 4; i++) {
        if (task->_1C_arr[i] != 0xFFFF) {
            TextClearSlot(task->_1C_arr[i]);
        }
    }
    TextReleaseTaskRefs(task);
    SlotTaskRelease(task);
    RemoveQueue();
}

// .text:0x00159590 size:0x64 mapped:0x80798624
void PracticeCharPanelInit(void) {
    PracticeHudTask* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_B3F4);
    task->_18 = 0;
    task->_1A = 0;
    task->_1C = 0;
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeCharPanelTask;
}

// .text:0x00159114 size:0x47C mapped:0x807981A8
void PracticeCharPanelTask(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 done;
    s32 id;
    CharacterEntry* entry;

    if (task->_1A < 0xFFFE) {
        task->_1A++;
    } else {
        task->_1A = 0xFFFF;
    }
    if (gGameScene._96 != 0 || g_Practice.practiceType_1 != 6) {
        goto remove;
    }
    if (task->_1E == 0) {
        task->_1E = 1;
        task->_1A = 0;
    } else if (task->_1E == 1) {
        done = 0;
        if ((s32)(gSlotTable[task->_14]._00->_5C >> 16) >= 14) {
            done |= 16;
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
            gSlotTable[task->_14 + 2]._00->_68 = SPANI_PLAY_MODE_STOP;
        }
        if (done == 16) {
            task->_1E = 2;
        }
    } else if (task->_1E == 2) {
        id = g_Minigame._19E8[g_Practice.homeAway]._0;
        gSlotTable[task->_14 + 5]._00->_5C = lbl_3_data_A594[g_Minigame.battingHandedness[g_Practice.homeAway]] << 16;
        if (gCharInfoTable[id]._0 != 0 && g_Minigame._19E8[g_Practice.homeAway]._1 == 0 &&
            g_Minigame._19E8[g_Practice.homeAway]._6 == 0)
        {
            gSlotTable[task->_14 + 7]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + 7]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        if (g_Practice.practiceState == 4) {
            goto remove;
        }
        if (g_Practice.practiceState == 5) {
            task->_1E = 3;
            task->_1A = 0;
        }
    } else if (task->_1E == 3) {
        if (task->_1A == 1) {
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 2]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        }
    }
    if (g_Minigame._19DA[0] >= 0) {
        if (g_Minigame._19E8[0]._0 != getFrame(task, 13)) {
            getSprite(task, 8)->_5C = 0;
            getSprite(task, 9)->_5C = 0;
        }
        getSprite(task, 8)->_54 |= SPANI_FLAG_VISIBLE;
        getSprite(task, 8)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSprite(task, 9)->_54 |= SPANI_FLAG_VISIBLE;
        getSprite(task, 9)->_68 = SPANI_PLAY_MODE_FORWARD;
        getSprite(task, 13)->_5C = g_Minigame._19E8[0]._0 << 16;
        getSprite(task, 11)->_54 |= SPANI_FLAG_VISIBLE;
        getSprite(task, 11)->_68 = SPANI_PLAY_MODE_FORWARD;
        entry = &gCharInfoTable[g_Minigame._19E8[0]._0];
        getSprite(task, 12)->_5C = lbl_3_data_9D50[entry->_0][entry->_5] << 16;
    } else {
        getSprite(task, 8)->_5C = 0;
        getSprite(task, 8)->_54 &= ~SPANI_FLAG_VISIBLE;
        getSprite(task, 9)->_5C = 0;
        getSprite(task, 9)->_54 &= ~SPANI_FLAG_VISIBLE;
        getSprite(task, 13)->_5C = 54 << 16;
        getSprite(task, 11)->_5C = 0;
        getSprite(task, 11)->_54 &= ~SPANI_FLAG_VISIBLE;
    }
    return;

remove:
    SlotTaskRelease(task);
    RemoveQueue();
}

// .text:0x001590C8 size:0x4C mapped:0x8079815C
void PracticeDiagramTextSpawnCheck(void) {
    if (g_Practice.tutorialState == 0 && g_Practice.practiceState == 7) {
        InsertQueue(PracticeDiagramTextInit, 2);
    }
}

// .text:0x00158FE4 size:0xE4 mapped:0x80798078
void PracticeDiagramTextInit(void) {
    PracticeHudTask* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_B85C);
    gSlotTable[task->_14 + 8]._00->_54 &= ~SPANI_FLAG_VISIBLE;
    SlotObjSetLayerCell(task, 13, 1, 14, g_Practice.practiceLevel);
    SlotObjSetLayerCell(task, 13, 2, 14, g_Practice.practiceLevel);
    g_Practice.laukituTextChannelIndex = -1;
    g_Practice.diagramTextChannelIndex = -1;
    task->_18 = 0;
    task->_1A = 0;
    task->_1C = 0;
    task->_1E = 0;
    task->_20 = 0;
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeDiagramTextTask;
}

// .text:0x00158B64 size:0x480 mapped:0x80797BF8
void PracticeDiagramTextTask(void) {
    PracticeHudTask* task = gCurrentTask;
    BOOL done = FALSE;
    s16 text;
    Sprite3A48* sprite;
    s32 frame;

    if (gGameScene._96 == 0 && (g_Practice.tutorialState != 2 || g_Practice.practiceState != 3)) {
        if (task->_1C == 0) {
            task->_1C++;
            g_Practice.laukituTextChannelIndex = TextCreateForObject(task, 9, 0, 5, 0, 0);
            gText.boxes[g_Practice.laukituTextChannelIndex].alignX = 0;
            gText.boxes[g_Practice.laukituTextChannelIndex].alignY = 1;
            TextSetRevealSpeed(g_Practice.laukituTextChannelIndex, 2, 0);
            g_Practice.diagramTextChannelIndex = TextCreateForObject(task, 10, 0, 5, 0, 0);
            gText.boxes[g_Practice.diagramTextChannelIndex].alignX = 1;
            gText.boxes[g_Practice.diagramTextChannelIndex].alignY = 1;
        }
        if (g_Practice.instructionComplete_readyToAdvance != 0 || g_Practice.allInstructionsComplete != 0) {
            gSlotTable[task->_14 + 7]._00->_54 |= SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + 7]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        }
        sprite = gSlotTable[task->_14]._00;
        frame = sprite->_5C >> 16;
        if (g_Practice.textRelatedIndicator != 0) {
            if (frame <= 15) {
                sprite->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (sprite->_69 == 2) {
                done = TRUE;
            }
        } else if (frame > 15) {
            sprite->_68 = SPANI_PLAY_MODE_REVERSE;
        } else if (frame < 15) {
            sprite->_68 = SPANI_PLAY_MODE_FORWARD;
        } else {
            sprite->_68 = SPANI_PLAY_MODE_STOP;
        }
        if (g_Practice.maybeControlFlag1 != 0 && done) {
            gSlotTable[task->_14 + 8]._00->_64 = lbl_3_data_BA5C[g_Practice.maybeControlFlag1];
            gSlotTable[task->_14 + 8]._00->_54 |= SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 4]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 5]._00->_68 = SPANI_PLAY_MODE_FORWARD;
            if (isAnimDone(gSlotTable[task->_14 + 4]._00)) {
                gSlotTable[task->_14 + 10]._00->_58 = (gSlotTable[task->_14 + 10]._00->_58 & ~0xFF) | 0xFF;
            } else {
                gSlotTable[task->_14 + 10]._00->_58 &= ~0xFF;
            }
        } else {
            gSlotTable[task->_14 + 8]._00->_54 &= ~SPANI_FLAG_VISIBLE;
            gSlotTable[task->_14 + 4]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 5]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 10]._00->_58 &= ~0xFF;
        }
        gSlotTable[task->_14 + 6]._00->_5C = g_Practice.maybeControlFlag2 << 16;
        text = g_Practice.lakituTextIndex;
        if (text >= 0) {
            g_Practice.lakituTextIndex_stored = text;
            g_Practice.lakituTextIndex = -1;
            TextSetString(g_Practice.laukituTextChannelIndex, 5, text);
        }
        text = g_Practice.diagramTitleTextIndex;
        if (text >= 0) {
            g_Practice.diagramTitleTextIndex_stored = text;
            g_Practice.diagramTitleTextIndex = -1;
            TextSetString(g_Practice.diagramTextChannelIndex, 5, text);
        }
        g_Practice.currentMessageDoneTyping = gText.boxes[g_Practice.laukituTextChannelIndex].doneTyping;
    } else {
        g_Practice.currentMessageDoneTyping = 1;
        if (g_Practice.laukituTextChannelIndex >= 0) {
            TextClearSlot(g_Practice.laukituTextChannelIndex);
        }
        if (g_Practice.diagramTextChannelIndex >= 0) {
            TextClearSlot(g_Practice.diagramTextChannelIndex);
        }
        if (g_Practice.laukituTextChannelIndex >= 0 || g_Practice.diagramTextChannelIndex >= 0) {
            TextReleaseTaskRefs(task);
        }
        gScreenBanner._26 = 1;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x001589C4 size:0x1A0 mapped:0x80797A58
void PracticeGoalHudSpawnCheck(void) {
    if (g_Practice.practiceType_2 == 0 || g_Practice.practiceType_2 == 1 || g_Practice.practiceType_2 == 2) {
        if (g_Practice.tutorialState == 3 && g_Practice._1C7 == 0) {
            if (gGameScene._C6 == 0) {
                InsertQueue(PracticeCounterIconsInit, 2);
                gGameScene._C6 = 1;
            }
            if (g_Practice.practiceType_2 == 2 && g_Ball.totalFramesAtPlay == 1) {
                InsertQueue(HudDiamondCreate, 2);
            }
            if (g_Practice.practiceType_2 == 2) {
                if (g_Practice._186 == 60) {
                    InsertQueue(PracticeClearBannerInit, 2);
                }
            } else if (g_Practice._186 == 1) {
                InsertQueue(PracticeClearBannerInit, 2);
            }
        }
    } else if (g_Practice.practiceType_2 == 3) {
        if (g_Practice.tutorialState == 3 && g_Practice._1C7 == 0) {
            if (gGameScene._C7 == 0) {
                InsertQueue(PracticeCounterIconsInit, 2);
                InsertQueue(HudDiamondCreate, 2);
            }
            if (g_Practice._186 == 1) {
                InsertQueue(PracticeClearBannerInit, 2);
            }
        }
    }
}

// .text:0x001586B0 size:0x314 mapped:0x80797744
void PracticeCounterIconsInit(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 i;

    SlotTaskCreate(task, lbl_3_data_BA70);
    if (g_Practice.practiceType_2 == 2 || g_Practice.practiceType_2 == 3) {
        gSlotTable[task->_14]._00->_64 = 59;
    }
    task->_1A = g_Practice.guidedPracticeCounter;
    if (g_Practice.practiceType_2 == 3) {
        gSlotTable[task->_14 + 1]._00->_54 &= ~SPANI_FLAG_VISIBLE;
    } else {
        PracticeCounterDigitsUpdate(task);
    }
    for (i = 0; i < 4; i++) {
        if (lbl_3_data_103B8[g_Practice.practiceType_2][g_Practice.practiceLevel][i]._00 == 0) {
            gSlotTable[task->_14 + 2 + i]._00->_54 &= ~SPANI_FLAG_VISIBLE;
        } else {
            gSlotTable[task->_14 + 14 + i]._00->_5C = lbl_3_data_103B8[g_Practice.practiceType_2][g_Practice.practiceLevel][i]._00 << 16;
        }
    }
    task->_18 = 0;
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeCounterIconsTask;
}

// .text:0x001583AC size:0x304 mapped:0x80797440
void PracticeCounterIconsTask(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 i;
    BOOL shown;

    if (gGameScene._96 == 0 && (g_Practice._1C7 == 0 || g_GamePauseState._1D2 != 0) &&
        (g_Practice._19F == 0 || (g_GamePauseState._1D2 != 7 && g_GamePauseState._1D2 != 11)))
    {
        if (task->_18 == 0) {
            for (i = 0; i < 4; i++) {
                if (lbl_3_data_103B8[g_Practice.practiceType_2][g_Practice.practiceLevel][i]._00 != 0) {
                    task->_1C_arr[i] = TextCreateForObject(task, i + 18, 0, 5, lbl_3_data_103B8[g_Practice.practiceType_2][g_Practice.practiceLevel][i]._02, 0);
                    gText.boxes[task->_1C_arr[i]].alignX = 1;
                    gText.boxes[task->_1C_arr[i]].alignY = 1;
                }
            }
            task->_18++;
        }
        PracticeCounterDigitsUpdate(task);
    } else {
        shown = FALSE;
        for (i = 0; i < 4; i++) {
            if (lbl_3_data_103B8[g_Practice.practiceType_2][g_Practice.practiceLevel][i]._00 > 0) {
                TextClearSlot(task->_1C_arr[i]);
                shown = TRUE;
            }
        }
        if (shown) {
            TextReleaseTaskRefs(task);
        }
        gGameScene._C6 = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x00158264 size:0x148 mapped:0x807972F8
void PracticeCounterDigitsUpdate(PracticeHudTask* task) {
    s32 n;

    n = lbl_3_data_FAF4[g_Practice.practiceType_2][g_Practice.practiceLevel];
    SlotObjSetLayerCell(task, 1, 3, 50, n);
    SlotObjSetLayerCell(task, 1, 4, 50, n);
    n = g_Practice.guidedPracticeCounter;
    SlotObjSetLayerCell(task, 1, 1, 50, n);
    SlotObjSetLayerCell(task, 1, 2, 50, n);
    if (n != task->_1A) {
        if ((gSlotTable[task->_14 + 1]._00->_5C >> 16) <= 9) {
            gSlotTable[task->_14 + 1]._00->_5C = 10 << 16;
            gSlotTable[task->_14 + 1]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        if ((gSlotTable[task->_14 + 1]._00->_5C >> 16) >= 19) {
            gSlotTable[task->_14 + 1]._00->_5C = 9 << 16;
            gSlotTable[task->_14 + 1]._00->_68 = SPANI_PLAY_MODE_STOP;
            task->_1A = n;
        }
    }
}

// .text:0x001581FC size:0x68 mapped:0x80797290
void PracticeClearBannerInit(void) {
    SlotTaskCreate(gCurrentTask, lbl_3_data_BD50);
    if (gSoundSystem._398 == 1) {
        playSoundEffect(429);
    }
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeClearBannerTask;
}

// .text:0x0015810C size:0xF0 mapped:0x807971A0
void PracticeClearBannerTask(void) {
    PracticeHudTask* task = gCurrentTask;
    s32 n;

    if (gGameScene._96 == 0) {
        n = 150;
        if (g_Practice.practiceType_2 == 0) {
            n = 90;
        }
        if (g_Practice._186 < n - 20) {
            if ((gSlotTable[task->_14]._00->_5C >> 16) >= 33) {
                gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
            }
        } else {
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_FORWARD;
        }
        if (g_Practice._1C7 == 0 || g_GamePauseState._1D2 != 0) {
            return;
        }
    }
    SlotTaskRelease(task);
    RemoveQueue();
}

// .text:0x001580AC size:0x60 mapped:0x80797140
void PracticeTipWindowInit(void) {
    PracticeHudTask* task = gCurrentTask;

    SlotTaskCreate(task, lbl_3_data_BD90);
    task->_1C = 0;
    task->_1E = 0;
    ((PracticeHudTask*)gCurrentTask)->_00 = PracticeTipWindowTask;
}

// .text:0x00157E28 size:0x284 mapped:0x80796EBC
void PracticeTipWindowTask(void) {
    PracticeHudTask* task = gCurrentTask;

    if (gGameScene._96 != 0) {
        goto remove;
    }
    if (task->_1C == 0) {
        task->_1E = TextCreateForObject(task, 4, 0, 5, 0, 0);
        gText.boxes[task->_1E].alignX = 0;
        gText.boxes[task->_1E].alignY = 1;
        TextSetRevealSpeed(task->_1E, 2, 0);
        task->_1C++;
    } else if (task->_1C == 1) {
        if ((gSlotTable[task->_14]._00->_5C >> 16) >= 15) {
            gSlotTable[task->_14]._00->_68 = SPANI_PLAY_MODE_STOP;
        }
        if (g_Practice.loadingGuidedPractice == 0) {
            if (g_Practice._1C7 != 0) {
                goto remove;
            }
            gSlotTable[task->_14 + 1]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 2]._00->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 2]._00->_5C = 9 << 16;
            task->_1C++;
        }
    } else if (task->_1C == 2) {
        if ((gSlotTable[task->_14 + 1]._00->_5C >> 16) == 0) {
            goto remove;
        }
    }
    if (g_Practice._1C7 != 0) {
        gSlotTable[task->_14 + 3]._00->_54 &= ~SPANI_FLAG_VISIBLE;
    } else {
        gSlotTable[task->_14 + 3]._00->_54 |= SPANI_FLAG_VISIBLE;
    }
    if (g_Practice._188 == 1) {
        TextSetString(task->_1E, 5, lbl_3_data_104B8[g_Practice.practiceLevel_2][g_Practice._1D7][g_Practice._1D8]);
    }
    g_Practice.currentMessageDoneTyping = gText.boxes[task->_1E].doneTyping;
    return;

remove:
    TextClearSlot(task->_1E);
    TextReleaseTaskRefs(task);
    SlotTaskRelease(task);
    RemoveQueue();
}
