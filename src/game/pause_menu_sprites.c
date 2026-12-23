#include "game/pause_menu_sprites.h"
#include "static/menu_screen.h"
#include "static/pause_menu.h"
#include "static/team_setup.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/hud.h"
#include "static/sound_system.h"
#include "static/char_select.h"
#include "string.h"
#include "static/game_rules_menu.h"
#include "static/orderchange.h"


#define SET_SCREEN(id)                                                                                                 \
    gScreenBanner._00 = (id);                                                                                           \
    gScreenBanner._09 = gScreenBanner._08;                                                                               \
    gScreenBanner._08 = gScreenBannerTable[(id)].frame

// .text:0x00099064 size:0x344 mapped:0x806D80F8
void PauseMenuSpawnSprites(void) {
    if ((g_GamePauseState._1D1 == 2 || g_GamePauseState._1D1 == 9) && g_GamePauseState._1D2 == 0) {
        if (gGameScene._AA == 0) {
            InsertQueue(PauseBackdropCreate, 2);
        }
        InsertQueue(PauseMenuListCreate, 2);
    }
    if (g_GamePauseState._1D1 == 4 || g_GamePauseState._1D1 == 11 || g_GamePauseState._1D1 == 14 ||
        g_GamePauseState._1D1 == 7 || g_GamePauseState._1D1 == 8 || g_GamePauseState._1D1 == 15) {
        PauseUpdateOrderChangeScreen();
    }
    if ((g_GamePauseState._1D1 == 6 || g_GamePauseState._1D1 == 13) && g_GamePauseState._1D2 == 2) {
        InsertQueue(PauseGuidePagesCreate, 2);
    }
    if ((g_GamePauseState._1D1 == 12 || g_GamePauseState._1D1 == 5) && g_GamePauseState._1D2 == 1) {
        InsertQueue(ScreenBannerTaskInit, 0);
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            SET_SCREEN(9);
        } else {
            SET_SCREEN(27);
        }
        InsertQueue(PauseControlSettingsCreate, 2);
    }
}

// .text:0x00098EA8 size:0x1BC mapped:0x806D7F3C
void PauseUpdateOrderChangeScreen(void) {
    if (g_GamePauseState._1D2 == 2) {
        InsertQueue(ScreenBannerTaskInit, 2);
        memset(&gScreenBanner, 0, sizeof(gScreenBanner));
        switch (gPauseMenu.pause.playerMode[g_GamePauseState._000]) {
        case 0:
            SET_SCREEN(g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE ? 28 : 8);
            break;
        case 1:
            SET_SCREEN(10);
            break;
        case 2:
            SET_SCREEN(30);
            break;
        case 3:
            SET_SCREEN(31);
            break;
        }
        OpenPauseMenuSelection(0, g_GameLogic.teams[g_GamePauseState._000], g_GamePauseState._000);
    }
    if (g_GamePauseState._1D2 == 5) {
        gScreenBanner._26 = 1;
    }
}

// .text:0x00098DE0 size:0xC8 mapped:0x806D7E74
void PauseBackdropCreate(void) {
    HudSpriteTask* task = gCurrentTask;

    SlotTaskCreate(&task->sprites, lbl_3_data_D7A8);
    if (g_d_GameSettings.minigamesEnabled) {
        gSlotTable[task->sprites._14].obj->_67 = 5;
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        gSlotTable[task->sprites._14].obj->_67 = 6;
    }
    gGameScene._AA = 1;
    task->_1C[0] = 0;
    ((HudSpriteTask*)gCurrentTask)->update = PauseBackdropUpdate;
}

// .text:0x00098C20 size:0x1C0 mapped:0x806D7CB4
void PauseBackdropUpdate(void) {
    HudSpriteTask* task = gCurrentTask;

    if (gGameScene._96 != 0) {
        goto kill;
    }
    if (task->_1C[0] == 0) {
        task->_1C[0] = 1;
    } else if (task->_1C[0] == 1) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!g_Practice._19F) {
                goto kill;
            }
            if (g_GamePauseState._1D2 == 4) {
                task->_1C[0] = 2;
            }
        } else if (g_d_GameSettings.minigamesEnabled) {
            if (g_GameLogic.gameStatus == 11 && g_GamePauseState._1D2 == 4) {
                task->_1C[0] = 2;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
                if (g_GamePauseState._1D2 == 4) {
                    task->_1C[0] = 2;
                }
                if (g_GamePauseState._1D2 == 7) {
                    goto kill;
                }
                if (g_GamePauseState._1D2 == 13) {
                    goto kill;
                }
            }
        } else {
            if ((g_GamePauseState._1D1 == 2 || g_GamePauseState._1D1 == 9) &&
                g_GamePauseState._1D2 == 4)
            {
                goto kill;
            }
            if (g_GamePauseState._1D9 == 2) {
                goto kill;
            }
        }
    } else if (task->_1C[0] == 2) {
        gSlotTable[task->sprites._14].obj->_68 = 4;
        if ((gSlotTable[task->sprites._14].obj->_5C >> 16) == 0) {
            goto kill;
        }
    }
    return;

kill:
    SlotTaskRelease(&task->sprites);
    RemoveQueue();
    gGameScene._AA = 0;
}

// .text:0x0009894C size:0x2D4 mapped:0x806D79E0
void PauseMenuListCreate(void) {
    HudSpriteTask* task = gCurrentTask;
    s32 row;
    s32 i;
    u16 count;
    s32 icon;

    SlotTaskCreate(&task->sprites, lbl_3_data_D648);
    if ((!g_d_GameSettings.minigamesEnabled && g_GameLogic.gameStatus == 11) ||
        (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && g_GameLogic.gameStatus == 11) ||
        (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES && g_Minigame.pauseInd != 0))
    {
        gSlotTable[task->sprites._14].obj->_54 &= ~2;
    }
    count = lbl_3_data_D860[g_GamePauseState._1D0].count;
    row = count - 2;
    gSlotTable[task->sprites._14 + 1].obj->_64 = lbl_3_data_D7E8[row]._0;
    gSlotTable[task->sprites._14 + 2].obj->_64 = lbl_3_data_D7E8[row]._2;
    gSlotTable[task->sprites._14 + 2].obj->_5C = lbl_3_data_D860[g_GamePauseState._1D0].frame << 16;
    for (i = 0; i < count; i++) {
        gSlotTable[task->sprites._14 + 3 + i].obj->_72 = lbl_3_data_D7E8[row]._4[i + 1];
        gSlotTable[task->sprites._14 + 3 + i].obj->_54 |= 2;
        gSlotTable[task->sprites._14 + 3 + i].obj->_68 = 1;
        icon = lbl_3_data_D860[g_GamePauseState._1D0].icons[i];
        if (!g_d_GameSettings.exhibitionMatchInd && icon == 3) {
            icon = 18;
        }
        SlotObjSetLayerCell(&task->sprites, i + 3, 1, 0xCF, icon);
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_Practice._19F) {
            gSlotTable[task->sprites._14].obj->_54 &= ~2;
        } else if (g_Practice._1C7) {
            gSlotTable[task->sprites._14].obj->_67 = 5;
        }
    }
    g_GamePauseState._1D9 = 0;
    task->_1C[0] = 0;
    task->_1C[1] = count;
    task->_1C[2] = 0xFF;
    task->_18 = 0;
    gGameScene._AB = 1;
    ((HudSpriteTask*)gCurrentTask)->update = PauseMenuListUpdate;
}

// .text:0x00098434 size:0x518 mapped:0x806D74C8
void PauseMenuListUpdate(void) {
    HudSpriteTask* task = gCurrentTask;
    SpaniObj* sprite;
    s32 sel = 0;
    s32 i;
    s32 j;
    s32 frame;

    if (task->_18 < 0xFFFE) {
        task->_18++;
    } else {
        task->_18 = 0xFFFF;
    }
    if (gGameScene._96 != 0) {
        goto kill;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        if (g_GamePauseState._1D2 == 8) {
            sel = 1;
        } else if (g_GamePauseState._1D2 == 9) {
            sel = 2;
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        if (g_GamePauseState._1D2 == 9) {
            sel = 1;
        } else if (g_GamePauseState._1D2 == 10) {
            sel = 2;
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        if (g_GamePauseState._1D2 == 12) {
            sel = 1;
        } else if (g_GamePauseState._1D2 == 13) {
            sel = 2;
        }
    } else {
        if (g_GamePauseState._1D2 == 7) {
            sel = 1;
        } else if (g_GamePauseState._1D2 == 8) {
            sel = 2;
        }
    }
    if (sel != 0) {
        task->_1C[2] -= 16;
        if (task->_1C[2] <= 128) {
            task->_1C[2] = 128;
        }
        gSlotTable[task->sprites._14 + 1].obj->rgba = (gSlotTable[task->sprites._14 + 1].obj->rgba & 0xFFFFFF00) | task->_1C[2];
    } else {
        task->_1C[2] += 16;
        if (task->_1C[2] >= 255) {
            task->_1C[2] = 255;
        }
        gSlotTable[task->sprites._14 + 1].obj->rgba = (gSlotTable[task->sprites._14 + 1].obj->rgba & 0xFFFFFF00) | task->_1C[2];
    }
    if (task->_1C[0] == 0) {
        task->_1C[0]++;
    } else if (task->_1C[0] == 1) {
        for (i = 0; i < task->_1C[1]; i++) {
            sprite = gSlotTable[task->sprites._14 + 3 + i].obj;
            frame = sprite->_5C >> 16;
            if (frame >= 3) {
                sprite->_68 = 0;
            }
        }
        frame = gSlotTable[task->sprites._14 + 1].obj->_5C >> 16;
        if (frame >= lbl_3_data_D7E8[task->_1C[1] - 2]._4[0]) {
            task->_1C[0] = 2;
        }
    } else if (task->_1C[0] == 2) {
        for (j = 0; j < task->_1C[1]; j++) {
            if (j == g_GamePauseState._1DA) {
                sprite = gSlotTable[task->sprites._14 + 3 + j].obj;
                frame = sprite->_5C >> 16;
                if (frame >= 8) {
                    sprite->_68 = 0;
                } else {
                    sprite->_68 = 1;
                }
            } else {
                sprite = gSlotTable[task->sprites._14 + 3 + j].obj;
                frame = sprite->_5C >> 16;
                if (frame <= 3) {
                    sprite->_68 = 0;
                } else {
                    sprite->_68 = 4;
                }
            }
        }
        if (g_GamePauseState._1D9 == 2) {
            goto kill;
        }
        if (g_GamePauseState._1D9 != 0) {
            task->_1C[0] = 3;
        }
    } else if (task->_1C[0] == 3) {
        frame = gSlotTable[task->sprites._14 + 1].obj->_5C >> 16;
        for (i = 0; i < task->_1C[1]; i++) {
            if (frame <= lbl_3_data_D9B8[task->_1C[1] - 2][i]) {
                if (i == g_GamePauseState._1DA) {
                    gSlotTable[task->sprites._14 + 3 + i].obj->_68 = 1;
                } else {
                    gSlotTable[task->sprites._14 + 3 + i].obj->_68 = 4;
                }
            }
        }
        gSlotTable[task->sprites._14 + 1].obj->_68 = 4;
        gSlotTable[task->sprites._14].obj->_68 = 4;
        frame = gSlotTable[task->sprites._14 + 1].obj->_5C >> 16;
        if (frame <= 0) {
            goto kill;
        }
    }
    if (sel == 1 && g_GamePauseState._012 == 1) {
        if (!g_d_GameSettings.exhibitionMatchInd) {
            MessageWindowOpen(1, 0, 1, 0, 138);
        } else {
            MessageWindowOpen(1, 0, 1, 0, 137);
        }
        InsertQueue(MessageWindowCreate, 2);
    }
    return;

kill:
    SlotTaskRelease(&task->sprites);
    RemoveQueue();
    g_GamePauseState._1D9 = 3;
    gGameScene._AB = 0;
}

// .text:0x000983B8 size:0x7C mapped:0x806D744C
void PauseGuidePagesCreate(void) {
    HudSpriteTask* task = gCurrentTask;

    SlotTaskCreate(&task->sprites, lbl_3_data_D9E4);
    gGameScene._C3 = 0;
    task->_1C[0] = 0;
    task->_1C[1] = g_GamePauseState._221;
    task->_1C[2] = 0;
    ((HudSpriteTask*)gCurrentTask)->update = PauseGuidePagesUpdate;
}

// .text:0x00098028 size:0x390 mapped:0x806D70BC
void PauseGuidePagesUpdate(void) {
    HudSpriteTask* task = gCurrentTask;
    SpaniObj* sprite;
    s32 row = 0;
    s32 done;
    u8 state;

    if (gGameScene._96 != 0) {
        goto kill;
    }
    state = g_GamePauseState._1D2;
    if (state == 6) {
        goto kill;
    }
    if (gameInitOptions.starSkillsSetting == 0 && g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        row = 1;
    }
    if (task->_1C[0] == 0) {
        gSlotTable[task->sprites._14 + 1].obj->_5C = lbl_3_data_DA44[row][task->_1C[1]] << 16;
        if (task->_1C[2] == 0) {
            gSlotTable[task->sprites._14].obj->_5C = 0;
            gSlotTable[task->sprites._14].obj->_68 = 1;
        } else {
            gSlotTable[task->sprites._14].obj->_5C = 15 << 16;
            gSlotTable[task->sprites._14].obj->_68 = 4;
        }
        gGameScene._C3 = 1;
        task->_1C[0]++;
    } else if (task->_1C[0] == 1) {
        if (task->_1C[2] == 0) {
            sprite = gSlotTable[task->sprites._14].obj;
            if ((sprite->_5C >> 16) >= 8) {
                sprite->_68 = 0;
                task->_1C[0]++;
            }
        } else {
            sprite = gSlotTable[task->sprites._14].obj;
            if ((sprite->_5C >> 16) <= 8) {
                sprite->_68 = 0;
                task->_1C[0]++;
            }
        }
        gGameScene._C3 = 1;
    } else if (task->_1C[0] == 2) {
        gGameScene._C3 = 0;
        if ((g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_GamePauseState._1D3 == 6) ||
            (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE && state == 5))
        {
            gSlotTable[task->sprites._14].obj->_68 = 1;
            task->_1C[2] = 0;
            task->_1C[0] = 4;
        } else if (g_GamePauseState._221 != task->_1C[1]) {
            task->_1C[1] = g_GamePauseState._221;
            gSlotTable[task->sprites._14 + 1].obj->_5C = lbl_3_data_DA44[row][task->_1C[1]] << 16;
        }
    } else {
        gGameScene._C3 = 1;
        done = 0;
        if (task->_1C[2] == 0) {
            if ((gSlotTable[task->sprites._14].obj->_5C >> 16) >= 15) {
                done = 1;
            }
        } else if ((gSlotTable[task->sprites._14].obj->_5C >> 16) == 0) {
            done = 1;
        }
        if (done) {
            task->_1C[1] = g_GamePauseState._221;
            gSlotTable[task->sprites._14].obj->_68 = 0;
            if (task->_1C[0] != 3) {
                goto kill;
            }
            task->_1C[0] = 0;
        }
    }
    return;

kill:
    SlotTaskRelease(&task->sprites);
    RemoveQueue();
    gGameScene._C3 = 0;
}

// .text:0x00097CEC size:0x33C mapped:0x806D6D80
void PauseControlSettingsCreate(void) {
    HudSpriteTask* task = gCurrentTask;
    s32 i;
    s32 base;
    u32 logo;

    SlotTaskCreate(&task->sprites, lbl_3_data_DA50);
    for (i = 0; i < 2; i++) {
        if (g_GameLogic._13E[i] != 0) {
            logo = g_GameLogic.teams[i] + 4;
        } else {
            logo = g_GameLogic.teams[i];
        }
        if (i == 0) {
            SlotObjSetLayerCell(&task->sprites, 4, 1, 70, logo);
        } else {
            SlotObjSetLayerCell(&task->sprites, 28, 1, 70, logo);
        }
    }
    for (i = 0; i < 4; i++) {
        SlotObjSetLayerCell(&task->sprites, i + 5, 1, 282, i);
        SlotObjSetLayerCell(&task->sprites, i + 29, 1, 282, i);
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            base = 9;
        } else {
            base = 33;
        }
        SlotObjSetLayerCell(&task->sprites, base, 1, 278, lbl_3_data_E0D0[0]);
        SlotObjSetLayerCell(&task->sprites, base, 2, 278, lbl_3_data_E0D0[1]);
        if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting) {
            gSlotTable[task->sprites._14 + base].obj->_5C = 10 << 16;
        }
        SlotObjSetLayerCell(&task->sprites, base + 1, 1, 278, lbl_3_data_E0D0[2]);
        SlotObjSetLayerCell(&task->sprites, base + 1, 2, 278, lbl_3_data_E0D0[3]);
        if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding) {
            gSlotTable[base + 1 + task->sprites._14].obj->_5C = 10 << 16;
        }
        SlotObjSetLayerCell(&task->sprites, base + 2, 1, 278, lbl_3_data_E0D0[4]);
        SlotObjSetLayerCell(&task->sprites, base + 2, 2, 278, lbl_3_data_E0D0[5]);
        if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning) {
            gSlotTable[base + 2 + task->sprites._14].obj->_5C = 10 << 16;
        }
        SlotObjSetLayerCell(&task->sprites, base + 3, 1, 278, lbl_3_data_E0D0[7]);
        SlotObjSetLayerCell(&task->sprites, base + 3, 2, 278, lbl_3_data_E0D0[6]);
        if (!gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot) {
            gSlotTable[base + 3 + task->sprites._14].obj->_5C = 10 << 16;
        }
    }
    gSlotTable[task->sprites._14 + 26].obj->_5C = gGameSetup.captains[0] << 16;
    gSlotTable[task->sprites._14 + 50].obj->_5C = gGameSetup.captains[1] << 16;
    task->_18 = 0;
    ((HudSpriteTask*)gCurrentTask)->update = PauseControlSettingsUpdate;
}

// .text:0x000978DC size:0x410 mapped:0x806D6970
void PauseControlSettingsUpdate(void) {
    HudSpriteTask* task = gCurrentTask;
    s32 j;
    s32 i;
    s32 k;
    s32 m;
    s32 a;
    s32 b;
    s32 c;
    u8 state;
    s32 flag;

    if (gGameScene._96 != 0) {
        goto kill;
    }
    state = g_GamePauseState._1D2;
    if (state == 6) {
        goto kill;
    }
    if (state == 4) {
        gSlotTable[task->sprites._14].obj->_68 = 4;
        gSlotTable[task->sprites._14 + 2].obj->_68 = 4;
        gScreenBanner._26 = 1;
        task->_18 = 9;
    }
    if (task->_18 == 9) {
        return;
    }
    if (g_GamePauseState._23F[g_GamePauseState._000] == 0) {
        gSlotTable[task->sprites._14 + 1].obj->_68 = 1;
    } else {
        if ((gSlotTable[task->sprites._14 + 1].obj->_5C >> 16) > 10) {
            gSlotTable[task->sprites._14 + 1].obj->_5C = 10 << 16;
        }
        gSlotTable[task->sprites._14 + 1].obj->_68 = 4;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (i == 0) {
                k = j + 5;
            } else {
                k = j + 29;
            }
            if (g_GamePauseState._23F[i] == j + 1) {
                gSlotTable[task->sprites._14 + k].obj->_68 = 1;
            } else {
                if ((gSlotTable[task->sprites._14 + k].obj->_5C >> 16) > 10) {
                    gSlotTable[task->sprites._14 + k].obj->_5C = 10 << 16;
                }
                gSlotTable[task->sprites._14 + k].obj->_68 = 4;
            }
            if (i == 0) {
                m = j + 9;
            } else {
                m = j + 33;
            }
            if (j == 0) {
                flag = gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting;
            } else if (j == 1) {
                flag = gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding;
            } else if (j == 2) {
                flag = gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning;
            } else {
                flag = gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot ^ 1;
            }
            if (flag) {
                gSlotTable[task->sprites._14 + m].obj->_68 = 1;
            } else {
                gSlotTable[task->sprites._14 + m].obj->_68 = 4;
            }
            if (i == 0) {
                if (flag) {
                    a = j + 17;
                    b = j + 21;
                } else {
                    a = j + 21;
                    b = j + 17;
                }
                c = j + 13;
            } else {
                if (flag) {
                    a = j + 41;
                    b = j + 45;
                } else {
                    a = j + 45;
                    b = j + 41;
                }
                c = j + 37;
            }
            if (g_GamePauseState._23F[i] == j + 1) {
                gSlotTable[task->sprites._14 + a].obj->_54 |= 2;
                gSlotTable[task->sprites._14 + c].obj->_68 = 1;
            } else {
                gSlotTable[task->sprites._14 + a].obj->_54 &= ~2;
                gSlotTable[task->sprites._14 + c].obj->_68 = 4;
            }
            gSlotTable[task->sprites._14 + b].obj->_54 &= ~2;
        }
    }
    return;

kill:
    SlotTaskRelease(&task->sprites);
    RemoveQueue();
}
