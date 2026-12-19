#include "game/rep_1038.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/rep_EA0.h"
#include "game/rep_F80.h"
#include "game/rep_FE0.h"
#include "game/rep_1090.h"
#include "game/rep_1D58.h"
#include "game/rep_16B8.h"
#include "game/rep_3A48.h"
#include "game/rep_E08.h"
#include "static/model_work.h"
#include "C3/static_800BDE8C.h"

typedef struct {
    /* 0x000 */ f32 _000;
    /* 0x004 */ f32 _004;
    /* 0x008 */ f32 _008;
    /* 0x00C */ u8 _00C[0x48 - 0xC];
    /* 0x048 */ f32 _048;
    /* 0x04C */ u8 _04C[0x178 - 0x4C];
    /* 0x178 */ s16 _178;
    /* 0x17A */ u8 _17A[0x268 - 0x17A];
} Unk1038Fielder; // size: 0x268

typedef struct {
    /* 0x000 */ u8 _000[0x240];
    /* 0x240 */ s16 _240[13];
    /* 0x25A */ u8 _25A[0x25C - 0x25A];
    /* 0x25C */ u8 _25C;
    /* 0x25D */ u8 _25D[0x261 - 0x25D];
    /* 0x261 */ u8 _261[13];
    /* 0x26E */ u8 _26E[13];
} Unk1038Replay;

extern Unk1038Fielder g_Fielders[9];
extern struct {
    /* 0x0 */ Unk1038Replay* _0;
} lbl_3_common_bss_1323C;
extern struct {
    /* 0x00 */ u8 _00[0x90];
    /* 0x90 */ s16 _90;
    /* 0x92 */ s16 _92;
    /* 0x94 */ u8 _94[0x9A - 0x94];
    /* 0x9A */ u8 _9A;
    /* 0x9B */ u8 _9B;
    /* 0x9C */ u8 _9C[2];
    /* 0x9E */ s16 _9E;
    /* 0xA0 */ s16 _A0;
    /* 0xA2 */ s16 _A2;
    /* 0xA4 */ u8 _A4[0xA9 - 0xA4];
    /* 0xA9 */ u8 _A9;
    /* 0xAA */ u8 _AA[0xAE - 0xAA];
    /* 0xAE */ u8 _AE;
    /* 0xAF */ u8 _AF[0xB5 - 0xAF];
    /* 0xB5 */ u8 _B5;
    /* 0xB6 */ u8 _B6[0xD3 - 0xB6];
    /* 0xD3 */ u8 _D3;
} lbl_3_common_bss_32724;
extern struct {
    /* 0x00 */ u8 _00[0xC3];
    /* 0xC3 */ u8 _C3;
} g_Scores;
extern VecXYZ lbl_3_data_18DD4[4];

extern struct {
    /* 0x0000 */ u8 _0000[0x46E0];
    /* 0x46E0 */ s32 _46E0[2];
    /* 0x46E8 */ u8 _46E8[0x4709 - 0x46E8];
    /* 0x4709 */ u8 _4709[2];
} lbl_8034E9A0;

extern struct {
    /* 0x000 */ u8 _000[0x103];
    /* 0x103 */ s8 _103;
} lbl_80353A90;

extern struct {
    /* 0x00 */ u8 _00[6];
    /* 0x06 */ s16 _06[4];
} g_RunningLogic;

extern u8 lbl_800E8558[54][6];
extern u8 lbl_3_data_FAA8[3][9];

// .text:0x0006C1D8 size:0x238 mapped:0x806AB26C
void fn_3_6C1D8(void) {
    u8 status;
    u8 mode;

    status = g_GameLogic.gameStatus;
    if (status == GAME_STATUS_LOAD_GAME) {
        return;
    }
    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU &&
        g_Practice.practiceType_1 == 6) {
        fn_3_6C000();
    } else if (status != GAME_STATUS_GAME_START_MOVIE && lbl_8036E548._307A != 0) {
        if (lbl_3_common_bss_1323C._0->_25C != 0) {
            fn_3_6BEA4();
        } else if ((status == GAME_STATUS_PAUSED || status == GAME_STATUS_0xC ||
                    g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_MENU ||
                    g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN ||
                    (mode == GAME_TYPE_PRACTICE && g_Practice.tutorialState == 0)) &&
                   (mode != GAME_TYPE_TOY_FIELD || status != GAME_STATUS_PAUSED)) {
            fn_3_690FC();
            fn_3_6AEE0();
            fn_3_6C454();
            fn_3_6C410();
            g_UnkSound_32718._07 = 0;
        } else {
            fn_3_697CC();
            fn_3_685F0();
            fn_3_6B144();
            fn_3_6C4D0();
            fn_3_6C428();
            fn_3_6B674();
            fn_3_6AB58();
        }
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
        fn_3_15A9F4();
    } else {
        fn_3_973EC();
    }
}

// .text:0x0006C150 size:0x88 mapped:0x806AB1E4
void fn_3_6C150(void) {
    lbl_3_common_bss_32724._9E = -1;
    lbl_3_common_bss_32724._A0 = -1;
    lbl_3_common_bss_32724._A2 = -1;
    fn_3_6916C();
    fn_3_674E0();
    fn_3_97800();
    if (g_d_GameSettings.minigamesEnabled) {
        lbl_8036E548._307E = 0;
    } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE) {
        lbl_8036E548._307A = 1;
        lbl_8036E548._307E = 1;
    }
}

// .text:0x0006C13C size:0x14 mapped:0x806AB1D0
void fn_3_6C13C(void) {
    g_Scores._C3 = 0;
}

// .text:0x0006C108 size:0x34 mapped:0x806AB19C
void fn_3_6C108(void) {
    fn_3_B93C8(1);
    lbl_3_common_bss_32724._AE = 0;
}

// .text:0x0006C0E0 size:0x28 mapped:0x806AB174
void fn_3_6C0E0(void) {
    lbl_3_common_bss_32724._90 = -1;
    lbl_3_common_bss_32724._92 = 0;
    lbl_3_common_bss_32724._A9 = 0;
    lbl_3_common_bss_32724._D3 = 0;
    lbl_3_common_bss_32724._B5 = 0;
}

// .text:0x0006C000 size:0xE0 mapped:0x806AB094
void fn_3_6C000(void) {
    int i;
    ModelActor* actor;

    lbl_8036E548._2D68 = -1;
    for (i = 0; i < 13; i++) {
        if (lbl_8036E548.actors[i] != NULL) {
            lbl_8036E548.actors[i]->_25D = 0;
        }
    }
    if (g_Practice.practiceState != PRACTICE_STATE_6 && g_Practice.practiceState > PRACTICE_STATE_1) {
        actor = lbl_8036E548.actors[9];
        if (actor == NULL) {
            return;
        }
        if (g_Minigame._1A13[0] == 0 && g_Minigame._19E8[0]._2 >= 0 && g_Minigame._19E8[0]._7 != 0 &&
            g_Minigame._19DA[0] >= 0) {
        actor->_25D = 1;
        actor->pos.x = lbl_3_data_18DD4[0].x;
        actor->pos.y = -lbl_3_data_18DD4[0].y;
        actor->pos.z = lbl_3_data_18DD4[0].z;
        actor->_40.x = 0.0f;
        actor->_40.y = 0.0f;
        actor->_40.z = 0.0f;
        }
    }
}

// .text:0x0006BEA4 size:0x15C mapped:0x806AAF38
void fn_3_6BEA4(void) {
    int i;
    ModelActor* actor;

    fn_3_690FC();
    fn_3_6AEE0();
    fn_3_6C454();
    g_UnkSound_32718._07 = 0;
    for (i = 0; i < 13; i++) {
        if (lbl_3_common_bss_1323C._0->_240[i] < 0) {
            continue;
        }
        actor = lbl_8036E548.actors[i];
        if (actor == NULL) {
            continue;
        }
        actor->_25D = lbl_3_common_bss_1323C._0->_261[i];
        if (i <= 8) {
            lbl_3_common_bss_1323C._0->_26E[i] = 0;
            if (g_Fielders[i]._178 != -1) {
                actor->pos.x = g_Fielders[i]._000;
                actor->pos.y = g_Fielders[i]._004;
                actor->pos.z = g_Fielders[i]._008;
                actor->_40.y = g_Fielders[i]._048;
            }
        } else if (i <= 12) {
            InMemRunnerType* runner = &g_Runners[i - 9];

            lbl_3_common_bss_1323C._0->_26E[i] = 0;
            if (runner->rosterID != -1) {
                actor->pos.x = runner->position.x;
                actor->pos.y = runner->position.y;
                actor->pos.z = runner->position.z;
                actor->_40.y = runner->runningAngle;
            }
        }
        actor->_40.x = 0.0f;
        actor->_40.z = 0.0f;
    }
}

// .text:0x0006BD6C size:0x138 mapped:0x806AAE00
BOOL fn_3_6BD6C(void) {
    s32 i, team;

    if (lbl_3_common_bss_32724._9B == 0) {
        fn_8001196C();
        lbl_8036E548._2D77 = 0;
        lbl_8036E548._2D7B = 0;
        lbl_8036E548._2D7C = 0;
        lbl_3_common_bss_32724._9B = 1;
        if (g_GameLogic.gameStatus == GAME_STATUS_END_OF_GAME) {
            lbl_8036E548._2D7C = 1;
            for (team = 0; team < 2; team++) {
                for (i = 0; i < 9; i++) {
                    if (lbl_800E8558[inMemRoster[team][i].stats.CharID][2] == 25) {
                        inMemRoster[team][i].stats.FieldingArm = 0;
                        inMemRoster[team][i].stats.BattingStance = BATTING_HAND_LEFT;
                    }
                }
            }
        }
    }
    if (fn_8001594C(g_GameLogic.teamFielding)) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x0006BA64 size:0x308 mapped:0x806AAAF8
BOOL fn_3_6BA64(void) {
    s32 idx;
    s16 roster;
    s32 next;
    s32 player;
    u8 mode;

    if (lbl_3_common_bss_32724._9A == 0) {
        lbl_8036E548._2D7A = 0;
        lbl_8036E548._2D77 = 0;
        lbl_3_common_bss_32724._9A = 1;
    }
    do {
        idx = 3 - lbl_8036E548._2D7A;
        roster = g_Runners[idx].rosterID;
        if (roster >= 0 && fn_8001500C(g_GameLogic.teamBatting, roster, idx + 9) == 0) {
            return FALSE;
        }
        lbl_8036E548._2D7A++;
    } while (lbl_8036E548._2D7A < 4);

    mode = g_d_GameSettings.GameModeSelected;
    if (mode == GAME_TYPE_EXHIBITION_GAME || mode == GAME_TYPE_DEMO || mode == GAME_TYPE_CHALLENGE ||
        (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING)) {
        lbl_3_common_bss_32724._9E = g_Runners[0].charID;
    } else if (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        lbl_3_common_bss_32724._9E = lbl_3_data_FAA8[0][g_Practice.rosterID];
    }

    if (mode == GAME_TYPE_EXHIBITION_GAME || mode == GAME_TYPE_DEMO || mode == GAME_TYPE_CHALLENGE ||
        (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_FIELDING)) {
        next = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam] + 1;
        if (next > 9) {
            next = 1;
        }
        player = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][next][0];
        lbl_3_common_bss_32724._A0 = inMemRoster[g_GameLogic.teamBatting][player].stats.CharID;
    } else if (mode == GAME_TYPE_PRACTICE && g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
        next = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam];
        player = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][next][0];
        lbl_3_common_bss_32724._A0 = inMemRoster[g_GameLogic.teamBatting][player].stats.CharID;
    }

    if (mode == GAME_TYPE_EXHIBITION_GAME || mode == GAME_TYPE_CHALLENGE || mode == GAME_TYPE_DEMO) {
        next = g_GameLogic.currentBatterPerTeam[g_GameLogic.homeTeamBattingInd_fieldingTeam] + 1;
        if (next > 9) {
            next = 1;
        }
        player = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.homeTeamBattingInd_fieldingTeam][next][0];
        lbl_3_common_bss_32724._A2 = inMemRoster[g_GameLogic.teamBatting][player].stats.CharID;
    }
    return TRUE;
}

// .text:0x0006B870 size:0x1F4 mapped:0x806AA904
void fn_3_6B870(void) {
    s32 i;

    if (g_Strikes.outs >= 3) {
        for (i = 0; i < 4; i++) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
                g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING && i == 0) {
                continue;
            }
            fn_80011BE4(i + 9);
        }
    } else if (g_GameLogic.gameStatus == GAME_STATUS_0xA) {
        for (i = 1; i < 4; i++) {
            if (g_RunningLogic._06[i] == -1) {
                fn_80011BE4(i + 9);
            }
        }
    } else {
        for (i = 1; i < 4; i++) {
            if (g_RunningLogic._06[i] == -1) {
                fn_80011BE4(i + 9);
            }
        }
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE ||
            g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING) {
            fn_80011BE4(9);
        }
    }
    for (i = 9; i < 13; i++) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
            g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING && i == 9) {
            continue;
        }
        lbl_8036E548.actors[i] = NULL;
    }
}

// .text:0x0006B674 size:0x1FC mapped:0x806AA708
void fn_3_6B674(void) {
    ModelActor* actor;
    s32 i;
    BOOL shadow;
    ModelNode* node;

    if (!g_d_GameSettings.minigamesEnabled || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_NONE) {
        if (g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
            fn_800BDE8C(2);
        } else {
            fn_800BDE8C(1);
        }
    } else {
        switch (g_Minigame.GameMode_MiniGame) {
        case MINI_GAME_ID_BOBOMB_DERBY:
        case MINI_GAME_ID_BARREL_BATTER:
            fn_800BDE8C(2);
            break;
        case MINI_GAME_ID_WALLBALL:
        case MINI_GAME_ID_CHAINCHOMP_SPRINT:
        case MINI_GAME_ID_PIRANHA_PANIC:
        case MINI_GAME_ID_STAR_DASH:
            fn_800BDE8C(1);
            break;
        }
    }
    for (i = 0; i < 13; i++) {
        actor = lbl_8036E548.actors[i];
        if (actor == NULL || fn_800111D8(actor)->node == NULL) {
            continue;
        }
        shadow = TRUE;
        if (g_d_GameSettings.minigamesEnabled) {
            if (g_GameLogic.gameStatus == GAME_STATUS_MINIGAME_SELECT ||
                g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_LOAD ||
                g_GameLogic.gameStatus == GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT ||
                g_GameLogic.gameStatus == GAME_STATUS_0x1F) {
                if (g_GameLogic.gameStatus == GAME_STATUS_0x1F) {
                    shadow = FALSE;
                }
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD &&
                g_GameLogic.sceneID == SCENE_ID_AT_BAT && g_Minigame.shadowActorIndex[i] >= 1) {
                shadow = FALSE;
            }
        } else if (g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING &&
                   !g_Stats.replayInd && i != 0 && i != 9 && g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
            shadow = FALSE;
        }
        if (actor->_25D == 2) {
            shadow = FALSE;
        }
        node = fn_800111D8(actor)->node;
        if (shadow) {
            node->flags |= 4;
        } else {
            node->flags &= (u8)~4;
        }
    }
}

// .text:0x0006B5D8 size:0x9C mapped:0x806AA66C
BOOL fn_3_6B5D8(void) {
    switch (lbl_3_common_bss_32724._9A) {
    case 0:
        lbl_8036E548._2D77 = 0;
        lbl_3_common_bss_34C58._2C = 0;
        lbl_3_common_bss_32724._9A++;
        break;
    case 1:
        if (fn_80016344(lbl_80353A90._103, 9, 0, 0)) {
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// .text:0x0006B4C8 size:0x110 mapped:0x806AA55C
BOOL fn_3_6B4C8(void) {
    s32 i;

    if (lbl_3_common_bss_32724._9A == 0) {
        fn_80011A60();
        lbl_8036E548._2D77 = 0;
        lbl_3_common_bss_32724._9A = 1;
    }
    if (fn_80016344(lbl_8034E9A0._46E0[g_d_GameSettings.humanTeamNumber], 12, 1,
                    lbl_8034E9A0._4709[g_d_GameSettings.humanTeamNumber])) {
        for (i = 0; i < 9; i++) {
            if (lbl_8036E548.actors[i]->_252 == lbl_8034E9A0._46E0[g_d_GameSettings.humanTeamNumber]) {
                lbl_8036E548.actors[i] = &lbl_8036E548.actorData[12];
                lbl_8036E548.actors[12] = NULL;
                break;
            }
        }
        return TRUE;
    }
    return FALSE;
}
