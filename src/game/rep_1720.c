#include "game/rep_1720.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/hud.h"
#include "static/static_80021188.h"
#include "static/static_8004C9FC.h"
#include "string.h"

extern struct {
    /* 0x0000 */ u8 _0000[0xCFA2];
    /* 0xCFA2 */ u8 _CFA2[4];
} lbl_803297E0;

extern struct {
    /* 0x00 */ u8 _00[0x8];
    /* 0x08 */ u16 _08;
    /* 0x0A */ u8 _0A[0x10 - 0xA];
} lbl_800FEF70[];

extern struct {
    /* 0x0000 */ u8 _0000[0x46E0];
    /* 0x46E0 */ s32 _46E0;
    /* 0x46E4 */ s32 _46E4;
} lbl_8034E9A0;

extern void fn_80053FE8(void);
extern void fn_800486E0(int, s8, u8);

#define SET_SCREEN(id)                                                                                                 \
    lbl_8034E978._00 = (id);                                                                                           \
    lbl_8034E978._09 = lbl_8034E978._08;                                                                               \
    lbl_8034E978._08 = lbl_800FEF70[(id)]._08

// .text:0x00099064 size:0x344 mapped:0x806D80F8
void fn_3_99064(void) {
    if ((lbl_3_common_bss_34C90._1D1 == 2 || lbl_3_common_bss_34C90._1D1 == 9) && lbl_3_common_bss_34C90._1D2 == 0) {
        if (lbl_3_common_bss_32724._AA == 0) {
            fn_800B0A5C_insertQueue(fn_3_98DE0, 2);
        }
        fn_800B0A5C_insertQueue(fn_3_9894C, 2);
    }
    if (lbl_3_common_bss_34C90._1D1 == 4 || lbl_3_common_bss_34C90._1D1 == 11 || lbl_3_common_bss_34C90._1D1 == 14 ||
        lbl_3_common_bss_34C90._1D1 == 7 || lbl_3_common_bss_34C90._1D1 == 8 || lbl_3_common_bss_34C90._1D1 == 15) {
        fn_3_98EA8();
    }
    if ((lbl_3_common_bss_34C90._1D1 == 6 || lbl_3_common_bss_34C90._1D1 == 13) && lbl_3_common_bss_34C90._1D2 == 2) {
        fn_800B0A5C_insertQueue(fn_3_983B8, 2);
    }
    if ((lbl_3_common_bss_34C90._1D1 == 12 || lbl_3_common_bss_34C90._1D1 == 5) && lbl_3_common_bss_34C90._1D2 == 1) {
        fn_800B0A5C_insertQueue(fn_80053FE8, 0);
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            SET_SCREEN(9);
        } else {
            SET_SCREEN(27);
        }
        fn_800B0A5C_insertQueue(fn_3_97CEC, 2);
    }
}

// .text:0x00098EA8 size:0x1BC mapped:0x806D7F3C
void fn_3_98EA8(void) {
    if (lbl_3_common_bss_34C90._1D2 == 2) {
        fn_800B0A5C_insertQueue(fn_80053FE8, 2);
        memset(&lbl_8034E978, 0, sizeof(lbl_8034E978));
        switch (lbl_803297E0._CFA2[lbl_3_common_bss_34C90._000]) {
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
        fn_800486E0(0, g_GameLogic.teams[lbl_3_common_bss_34C90._000], lbl_3_common_bss_34C90._000);
    }
    if (lbl_3_common_bss_34C90._1D2 == 5) {
        lbl_8034E978._26 = 1;
    }
}

// .text:0x00098DE0 size:0xC8 mapped:0x806D7E74
void fn_3_98DE0(void) {
    UnkTask1770* task = lbl_803CC1B8;

    fn_80034E20(&task->sprites, lbl_3_data_D7A8);
    if (g_d_GameSettings.minigamesEnabled) {
        lbl_80371C30[task->sprites._14].obj->_67 = 5;
    } else if (g_d_GameSettings.GameModeSelected == 2) {
        lbl_80371C30[task->sprites._14].obj->_67 = 6;
    }
    lbl_3_common_bss_32724._AA = 1;
    task->_1C[0] = 0;
    ((UnkTask1770*)lbl_803CC1B8)->update = fn_3_98C20;
}

// .text:0x00098C20 size:0x1C0 mapped:0x806D7CB4
void fn_3_98C20(void) {
    UnkTask1770* task = lbl_803CC1B8;

    if (lbl_3_common_bss_32724._96 != 0) {
        goto kill;
    }
    if (task->_1C[0] == 0) {
        task->_1C[0] = 1;
    } else if (task->_1C[0] == 1) {
        if (g_d_GameSettings.GameModeSelected == 2) {
            if (!g_Practice._19F) {
                goto kill;
            }
            if (lbl_3_common_bss_34C90._1D2 == 4) {
                task->_1C[0] = 2;
            }
        } else if (g_d_GameSettings.minigamesEnabled) {
            if (g_GameLogic.gameStatus == 11 && lbl_3_common_bss_34C90._1D2 == 4) {
                task->_1C[0] = 2;
            }
            if (g_d_GameSettings.GameModeSelected == 7) {
                if (lbl_3_common_bss_34C90._1D2 == 4) {
                    task->_1C[0] = 2;
                }
                if (lbl_3_common_bss_34C90._1D2 == 7) {
                    goto kill;
                }
                if (lbl_3_common_bss_34C90._1D2 == 13) {
                    goto kill;
                }
            }
        } else {
            if ((lbl_3_common_bss_34C90._1D1 == 2 || lbl_3_common_bss_34C90._1D1 == 9) &&
                lbl_3_common_bss_34C90._1D2 == 4)
            {
                goto kill;
            }
            if (lbl_3_common_bss_34C90._1D9 == 2) {
                goto kill;
            }
        }
    } else if (task->_1C[0] == 2) {
        lbl_80371C30[task->sprites._14].obj->_68 = 4;
        if ((lbl_80371C30[task->sprites._14].obj->_5C >> 16) == 0) {
            goto kill;
        }
    }
    return;

kill:
    fn_80034CEC(&task->sprites);
    fn_800B0A14_removeQueue();
    lbl_3_common_bss_32724._AA = 0;
}

// .text:0x0009894C size:0x2D4 mapped:0x806D79E0
void fn_3_9894C(void) {
    UnkTask1770* task = lbl_803CC1B8;
    s32 row;
    s32 i;
    u16 count;
    s32 icon;

    fn_80034E20(&task->sprites, lbl_3_data_D648);
    if ((!g_d_GameSettings.minigamesEnabled && g_GameLogic.gameStatus == 11) ||
        (g_d_GameSettings.GameModeSelected == 6 && g_GameLogic.gameStatus == 11) ||
        (g_d_GameSettings.GameModeSelected == 7 && g_Minigame.pauseInd != 0))
    {
        lbl_80371C30[task->sprites._14].obj->_54 &= ~2;
    }
    count = lbl_3_data_D860[lbl_3_common_bss_34C90._1D0].count;
    row = count - 2;
    lbl_80371C30[task->sprites._14 + 1].obj->_64 = lbl_3_data_D7E8[row]._0;
    lbl_80371C30[task->sprites._14 + 2].obj->_64 = lbl_3_data_D7E8[row]._2;
    lbl_80371C30[task->sprites._14 + 2].obj->_5C = lbl_3_data_D860[lbl_3_common_bss_34C90._1D0].frame << 16;
    for (i = 0; i < count; i++) {
        lbl_80371C30[task->sprites._14 + 3 + i].obj->_72 = lbl_3_data_D7E8[row]._4[i + 1];
        lbl_80371C30[task->sprites._14 + 3 + i].obj->_54 |= 2;
        lbl_80371C30[task->sprites._14 + 3 + i].obj->_68 = 1;
        icon = lbl_3_data_D860[lbl_3_common_bss_34C90._1D0].icons[i];
        if (!g_d_GameSettings.exhibitionMatchInd && icon == 3) {
            icon = 18;
        }
        fn_800363D8(&task->sprites, i + 3, 1, 0xCF, icon);
    }
    if (g_d_GameSettings.GameModeSelected == 2) {
        if (g_Practice._19F) {
            lbl_80371C30[task->sprites._14].obj->_54 &= ~2;
        } else if (g_Practice._1C7) {
            lbl_80371C30[task->sprites._14].obj->_67 = 5;
        }
    }
    lbl_3_common_bss_34C90._1D9 = 0;
    task->_1C[0] = 0;
    task->_1C[1] = count;
    task->_1C[2] = 0xFF;
    task->_18 = 0;
    lbl_3_common_bss_32724._AB = 1;
    ((UnkTask1770*)lbl_803CC1B8)->update = fn_3_98434;
}

// .text:0x00098434 size:0x518 mapped:0x806D74C8
void fn_3_98434(void) {
    UnkTask1770* task = lbl_803CC1B8;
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
    if (lbl_3_common_bss_32724._96 != 0) {
        goto kill;
    }
    if (g_d_GameSettings.GameModeSelected == 7) {
        if (lbl_3_common_bss_34C90._1D2 == 8) {
            sel = 1;
        } else if (lbl_3_common_bss_34C90._1D2 == 9) {
            sel = 2;
        }
    } else if (g_d_GameSettings.GameModeSelected == 6) {
        if (lbl_3_common_bss_34C90._1D2 == 9) {
            sel = 1;
        } else if (lbl_3_common_bss_34C90._1D2 == 10) {
            sel = 2;
        }
    } else if (g_d_GameSettings.GameModeSelected == 2) {
        if (lbl_3_common_bss_34C90._1D2 == 12) {
            sel = 1;
        } else if (lbl_3_common_bss_34C90._1D2 == 13) {
            sel = 2;
        }
    } else {
        if (lbl_3_common_bss_34C90._1D2 == 7) {
            sel = 1;
        } else if (lbl_3_common_bss_34C90._1D2 == 8) {
            sel = 2;
        }
    }
    if (sel != 0) {
        task->_1C[2] -= 16;
        if (task->_1C[2] <= 128) {
            task->_1C[2] = 128;
        }
        lbl_80371C30[task->sprites._14 + 1].obj->rgba = (lbl_80371C30[task->sprites._14 + 1].obj->rgba & 0xFFFFFF00) | task->_1C[2];
    } else {
        task->_1C[2] += 16;
        if (task->_1C[2] >= 255) {
            task->_1C[2] = 255;
        }
        lbl_80371C30[task->sprites._14 + 1].obj->rgba = (lbl_80371C30[task->sprites._14 + 1].obj->rgba & 0xFFFFFF00) | task->_1C[2];
    }
    if (task->_1C[0] == 0) {
        task->_1C[0]++;
    } else if (task->_1C[0] == 1) {
        for (i = 0; i < task->_1C[1]; i++) {
            sprite = lbl_80371C30[task->sprites._14 + 3 + i].obj;
            frame = sprite->_5C >> 16;
            if (frame >= 3) {
                sprite->_68 = 0;
            }
        }
        frame = lbl_80371C30[task->sprites._14 + 1].obj->_5C >> 16;
        if (frame >= lbl_3_data_D7E8[task->_1C[1] - 2]._4[0]) {
            task->_1C[0] = 2;
        }
    } else if (task->_1C[0] == 2) {
        for (j = 0; j < task->_1C[1]; j++) {
            if (j == lbl_3_common_bss_34C90._1DA) {
                sprite = lbl_80371C30[task->sprites._14 + 3 + j].obj;
                frame = sprite->_5C >> 16;
                if (frame >= 8) {
                    sprite->_68 = 0;
                } else {
                    sprite->_68 = 1;
                }
            } else {
                sprite = lbl_80371C30[task->sprites._14 + 3 + j].obj;
                frame = sprite->_5C >> 16;
                if (frame <= 3) {
                    sprite->_68 = 0;
                } else {
                    sprite->_68 = 4;
                }
            }
        }
        if (lbl_3_common_bss_34C90._1D9 == 2) {
            goto kill;
        }
        if (lbl_3_common_bss_34C90._1D9 != 0) {
            task->_1C[0] = 3;
        }
    } else if (task->_1C[0] == 3) {
        frame = lbl_80371C30[task->sprites._14 + 1].obj->_5C >> 16;
        for (i = 0; i < task->_1C[1]; i++) {
            if (frame <= lbl_3_data_D9B8[task->_1C[1] - 2][i]) {
                if (i == lbl_3_common_bss_34C90._1DA) {
                    lbl_80371C30[task->sprites._14 + 3 + i].obj->_68 = 1;
                } else {
                    lbl_80371C30[task->sprites._14 + 3 + i].obj->_68 = 4;
                }
            }
        }
        lbl_80371C30[task->sprites._14 + 1].obj->_68 = 4;
        lbl_80371C30[task->sprites._14].obj->_68 = 4;
        frame = lbl_80371C30[task->sprites._14 + 1].obj->_5C >> 16;
        if (frame <= 0) {
            goto kill;
        }
    }
    if (sel == 1 && lbl_3_common_bss_34C90._012 == 1) {
        if (!g_d_GameSettings.exhibitionMatchInd) {
            fn_8004CC4C(1, 0, 1, 0, 138);
        } else {
            fn_8004CC4C(1, 0, 1, 0, 137);
        }
        fn_800B0A5C_insertQueue(fn_8004D0F0, 2);
    }
    return;

kill:
    fn_80034CEC(&task->sprites);
    fn_800B0A14_removeQueue();
    lbl_3_common_bss_34C90._1D9 = 3;
    lbl_3_common_bss_32724._AB = 0;
}

// .text:0x000983B8 size:0x7C mapped:0x806D744C
void fn_3_983B8(void) {
    UnkTask1770* task = lbl_803CC1B8;

    fn_80034E20(&task->sprites, lbl_3_data_D9E4);
    lbl_3_common_bss_32724._C3 = 0;
    task->_1C[0] = 0;
    task->_1C[1] = lbl_3_common_bss_34C90._221;
    task->_1C[2] = 0;
    ((UnkTask1770*)lbl_803CC1B8)->update = fn_3_98028;
}

// .text:0x00098028 size:0x390 mapped:0x806D70BC
void fn_3_98028(void) {
    UnkTask1770* task = lbl_803CC1B8;
    SpaniObj* sprite;
    s32 row = 0;
    s32 done;
    u8 state;

    if (lbl_3_common_bss_32724._96 != 0) {
        goto kill;
    }
    state = lbl_3_common_bss_34C90._1D2;
    if (state == 6) {
        goto kill;
    }
    if (gameInitOptions.starSkillsSetting == 0 && g_d_GameSettings.GameModeSelected != 2) {
        row = 1;
    }
    if (task->_1C[0] == 0) {
        lbl_80371C30[task->sprites._14 + 1].obj->_5C = lbl_3_data_DA44[row][task->_1C[1]] << 16;
        if (task->_1C[2] == 0) {
            lbl_80371C30[task->sprites._14].obj->_5C = 0;
            lbl_80371C30[task->sprites._14].obj->_68 = 1;
        } else {
            lbl_80371C30[task->sprites._14].obj->_5C = 15 << 16;
            lbl_80371C30[task->sprites._14].obj->_68 = 4;
        }
        lbl_3_common_bss_32724._C3 = 1;
        task->_1C[0]++;
    } else if (task->_1C[0] == 1) {
        if (task->_1C[2] == 0) {
            sprite = lbl_80371C30[task->sprites._14].obj;
            if ((sprite->_5C >> 16) >= 8) {
                sprite->_68 = 0;
                task->_1C[0]++;
            }
        } else {
            sprite = lbl_80371C30[task->sprites._14].obj;
            if ((sprite->_5C >> 16) <= 8) {
                sprite->_68 = 0;
                task->_1C[0]++;
            }
        }
        lbl_3_common_bss_32724._C3 = 1;
    } else if (task->_1C[0] == 2) {
        lbl_3_common_bss_32724._C3 = 0;
        if ((g_d_GameSettings.GameModeSelected == 2 && lbl_3_common_bss_34C90._1D3 == 6) ||
            (g_d_GameSettings.GameModeSelected != 2 && state == 5))
        {
            lbl_80371C30[task->sprites._14].obj->_68 = 1;
            task->_1C[2] = 0;
            task->_1C[0] = 4;
        } else if (lbl_3_common_bss_34C90._221 != task->_1C[1]) {
            task->_1C[1] = lbl_3_common_bss_34C90._221;
            lbl_80371C30[task->sprites._14 + 1].obj->_5C = lbl_3_data_DA44[row][task->_1C[1]] << 16;
        }
    } else {
        lbl_3_common_bss_32724._C3 = 1;
        done = 0;
        if (task->_1C[2] == 0) {
            if ((lbl_80371C30[task->sprites._14].obj->_5C >> 16) >= 15) {
                done = 1;
            }
        } else if ((lbl_80371C30[task->sprites._14].obj->_5C >> 16) == 0) {
            done = 1;
        }
        if (done) {
            task->_1C[1] = lbl_3_common_bss_34C90._221;
            lbl_80371C30[task->sprites._14].obj->_68 = 0;
            if (task->_1C[0] != 3) {
                goto kill;
            }
            task->_1C[0] = 0;
        }
    }
    return;

kill:
    fn_80034CEC(&task->sprites);
    fn_800B0A14_removeQueue();
    lbl_3_common_bss_32724._C3 = 0;
}

// .text:0x00097CEC size:0x33C mapped:0x806D6D80
void fn_3_97CEC(void) {
    UnkTask1770* task = lbl_803CC1B8;
    s32 i;
    s32 base;
    u32 logo;

    fn_80034E20(&task->sprites, lbl_3_data_DA50);
    for (i = 0; i < 2; i++) {
        if (g_GameLogic._13E[i] != 0) {
            logo = g_GameLogic.teams[i] + 4;
        } else {
            logo = g_GameLogic.teams[i];
        }
        if (i == 0) {
            fn_800363D8(&task->sprites, 4, 1, 70, logo);
        } else {
            fn_800363D8(&task->sprites, 28, 1, 70, logo);
        }
    }
    for (i = 0; i < 4; i++) {
        fn_800363D8(&task->sprites, i + 5, 1, 282, i);
        fn_800363D8(&task->sprites, i + 29, 1, 282, i);
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            base = 9;
        } else {
            base = 33;
        }
        fn_800363D8(&task->sprites, base, 1, 278, lbl_3_data_E0D0[0]);
        fn_800363D8(&task->sprites, base, 2, 278, lbl_3_data_E0D0[1]);
        if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting) {
            lbl_80371C30[task->sprites._14 + base].obj->_5C = 10 << 16;
        }
        fn_800363D8(&task->sprites, base + 1, 1, 278, lbl_3_data_E0D0[2]);
        fn_800363D8(&task->sprites, base + 1, 2, 278, lbl_3_data_E0D0[3]);
        if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding) {
            lbl_80371C30[base + 1 + task->sprites._14].obj->_5C = 10 << 16;
        }
        fn_800363D8(&task->sprites, base + 2, 1, 278, lbl_3_data_E0D0[4]);
        fn_800363D8(&task->sprites, base + 2, 2, 278, lbl_3_data_E0D0[5]);
        if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning) {
            lbl_80371C30[base + 2 + task->sprites._14].obj->_5C = 10 << 16;
        }
        fn_800363D8(&task->sprites, base + 3, 1, 278, lbl_3_data_E0D0[7]);
        fn_800363D8(&task->sprites, base + 3, 2, 278, lbl_3_data_E0D0[6]);
        if (!gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot) {
            lbl_80371C30[base + 3 + task->sprites._14].obj->_5C = 10 << 16;
        }
    }
    lbl_80371C30[task->sprites._14 + 26].obj->_5C = lbl_8034E9A0._46E0 << 16;
    lbl_80371C30[task->sprites._14 + 50].obj->_5C = lbl_8034E9A0._46E4 << 16;
    task->_18 = 0;
    ((UnkTask1770*)lbl_803CC1B8)->update = fn_3_978DC;
}

// .text:0x000978DC size:0x410 mapped:0x806D6970
void fn_3_978DC(void) {
    UnkTask1770* task = lbl_803CC1B8;
    s32 j;
    s32 i;
    s32 k;
    s32 m;
    s32 a;
    s32 b;
    s32 c;
    u8 state;
    s32 flag;

    if (lbl_3_common_bss_32724._96 != 0) {
        goto kill;
    }
    state = lbl_3_common_bss_34C90._1D2;
    if (state == 6) {
        goto kill;
    }
    if (state == 4) {
        lbl_80371C30[task->sprites._14].obj->_68 = 4;
        lbl_80371C30[task->sprites._14 + 2].obj->_68 = 4;
        lbl_8034E978._26 = 1;
        task->_18 = 9;
    }
    if (task->_18 == 9) {
        return;
    }
    if (lbl_3_common_bss_34C90._23F[lbl_3_common_bss_34C90._000] == 0) {
        lbl_80371C30[task->sprites._14 + 1].obj->_68 = 1;
    } else {
        if ((lbl_80371C30[task->sprites._14 + 1].obj->_5C >> 16) > 10) {
            lbl_80371C30[task->sprites._14 + 1].obj->_5C = 10 << 16;
        }
        lbl_80371C30[task->sprites._14 + 1].obj->_68 = 4;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            if (i == 0) {
                k = j + 5;
            } else {
                k = j + 29;
            }
            if (lbl_3_common_bss_34C90._23F[i] == j + 1) {
                lbl_80371C30[task->sprites._14 + k].obj->_68 = 1;
            } else {
                if ((lbl_80371C30[task->sprites._14 + k].obj->_5C >> 16) > 10) {
                    lbl_80371C30[task->sprites._14 + k].obj->_5C = 10 << 16;
                }
                lbl_80371C30[task->sprites._14 + k].obj->_68 = 4;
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
                lbl_80371C30[task->sprites._14 + m].obj->_68 = 1;
            } else {
                lbl_80371C30[task->sprites._14 + m].obj->_68 = 4;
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
            if (lbl_3_common_bss_34C90._23F[i] == j + 1) {
                lbl_80371C30[task->sprites._14 + a].obj->_54 |= 2;
                lbl_80371C30[task->sprites._14 + c].obj->_68 = 1;
            } else {
                lbl_80371C30[task->sprites._14 + a].obj->_54 &= ~2;
                lbl_80371C30[task->sprites._14 + c].obj->_68 = 4;
            }
            lbl_80371C30[task->sprites._14 + b].obj->_54 &= ~2;
        }
    }
    return;

kill:
    fn_80034CEC(&task->sprites);
    fn_800B0A14_removeQueue();
}
