#include "game/rep_1A80.h"
#include "game/hud_state.h"
#include "game/pause_state.h"
#include "static/pause_menu.h"
#include "game/rep_D68.h"
#include "static/lineup.h"
#include "static/scene.h"
#include "game/rep_1038.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"
#include "game/rep_D18.h"
#include "game/rep_13B8.h"
#include "game/rep_1E08.h"
#include "game/rep_AC8.h"
#include "game/rep_1188.h"
#include "game/rep_1200.h"
#include "game/rep_3090.h"
#include "game/game_batter.h"
#include "game/rep_CC8.h"
#include "game/rep_720.h"
#include "static/static_8001FE00.h"

typedef struct AramEntry1A80 {
    /* 0x0 */ u32 _0[4];
} AramEntry1A80; // size: 0x10

extern struct {
    /* 0x0000 */ u8 _0000[0x2D46];
    /* 0x2D46 */ u8 _2D46;
    /* 0x2D47 */ u8 _2D47[0x2D52 - 0x2D47];
    /* 0x2D52 */ u8 _2D52;
    /* 0x2D53 */ u8 _2D53[0x2D5E - 0x2D53];
    /* 0x2D5E */ u8 _2D5E;
    /* 0x2D5F */ u8 _2D5F[0x307E - 0x2D5F];
    /* 0x307E */ u8 _307E;
} gModelSystem;

extern void MessageWindowClose(void);
extern void SpaniFree(int arg);
extern u8 gSfxVolumes[0x10];
extern u8 lbl_803CBC3C[];
extern int SpaniLoad(AramEntry1A80* entry, int count);
extern int fn_8001C588(s16);

u8 lbl_3_data_F510[0x28] = {
    0x02, 0x05, 0x04, 0x03, 0x08, 0x03, 0x04, 0x05, 0x02, 0x06, 0x00, 0x01, 0x08, 0x06, 0x07, 0x01,
    0x02, 0x00, 0x07, 0x04, 0x04, 0x03, 0x01, 0x02, 0x05, 0x01, 0x02, 0x04, 0x06, 0x08, 0x07, 0x06,
    0x08, 0x05, 0x03, 0x03, 0x05, 0x07, 0x04, 0x06,
};

AramEntry1A80 lbl_3_data_F538[62] = {
    { { 0x0000040B, 0x4013764C, 0x1A635000, 0x0007DB48 } },
    { { 0x0000040B, 0x4003E3DC, 0x1A6B3000, 0x00021420 } },
    { { 0x0000040B, 0x4002EC10, 0x1A6D4800, 0x00013108 } },
    { { 0x0000040B, 0x400E72C0, 0x1A6E8000, 0x00060768 } },
    { { 0x0000040B, 0x40049404, 0x1A748800, 0x00020E34 } },
    { { 0x0000040B, 0x40076AE0, 0x18ED7000, 0x00036BC8 } },
    { { 0x0000040B, 0x4010FD70, 0x1A769800, 0x0005E284 } },
    { { 0x0000040B, 0x400DB738, 0x1A7C8000, 0x00049AB4 } },
    { { 0x0000040B, 0x400E9864, 0x1A812000, 0x00059DC0 } },
    { { 0x0000040B, 0x400B7718, 0x1A86C000, 0x00050288 } },
    { { 0x0000040B, 0x400D87FC, 0x1A8BC800, 0x00047BC4 } },
    { { 0x0000040B, 0x400D643C, 0x1A904800, 0x0004E3AC } },
    { { 0x0000040B, 0x400D5C7C, 0x1A953000, 0x00048D9C } },
    { { 0x0000040B, 0x400B767C, 0x1A99C000, 0x00047518 } },
    { { 0x0000040B, 0x400441F8, 0x1A9E3800, 0x0001AA84 } },
    { { 0x0000040B, 0x40106568, 0x1A9FE800, 0x00068C10 } },
    { { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC } },
    { { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 } },
    { { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 } },
    { { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 } },
    { { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C } },
    { { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 } },
    { { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC } },
    { { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 } },
    { { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC } },
    { { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C } },
    { { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC } },
    { { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 } },
    { { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 } },
    { { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 } },
    { { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 } },
    { { 0x0000040B, 0x4000A820, 0x18ED3800, 0x00003758 } },
    { { 0x0000040B, 0x4011EC24, 0x18F0E000, 0x000D8818 } },
    { { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 } },
    { { 0x0000040B, 0x4006C850, 0x06C96000, 0x0002C884 } },
    { { 0x0000040B, 0x4005B178, 0x06CC3000, 0x0003555C } },
    { { 0x0000040B, 0x401EB174, 0x18D43800, 0x000FB220 } },
    { { 0x0000040B, 0x4001ED60, 0x1AA67800, 0x0000CFF0 } },
    { { 0x0000040B, 0x4000BF30, 0x1AA74800, 0x000026E0 } },
    { { 0x0000040B, 0x40003498, 0x1AA77000, 0x00000E28 } },
    { { 0x0000040B, 0x4000BDE0, 0x1AA78000, 0x000024F4 } },
    { { 0x0000040B, 0x40006088, 0x1AA7A800, 0x00001290 } },
    { { 0x0000040B, 0x400049F0, 0x1AA7C000, 0x000018F4 } },
    { { 0x0000040B, 0x40005ECC, 0x1AA7E000, 0x00001D38 } },
    { { 0x0000040B, 0x40002670, 0x1AA80000, 0x00000BE8 } },
    { { 0x00000000, 0x00028240, 0x1AA81000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AAA9800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AAD2000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AAFA800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB23000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB4B800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB74000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AB9C800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ABC5000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ABED800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC16000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC3E800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC67000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AC8F800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ACB8000, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1ACE0800, 0x00028240 } },
    { { 0x00000000, 0x00028240, 0x1AD09000, 0x00028240 } },
};

// [mode][menu]: item count, then the items
u8 lbl_3_data_F918[2][2][8] = {
    {
        { 5, 0, 3, 4, 5, 6, 0, 0 },
        { 4, 0, 4, 5, 6, 0, 0, 0 },
    },
    {
        { 7, 0, 1, 2, 3, 4, 5, 6 },
        { 6, 0, 1, 2, 4, 5, 6, 0 },
    },
};

// .text:0x000AFDA4 size:0x1C mapped:0x806EEE38
void PauseMenuClearState(void) {
    g_PracticePauseMenu._1D5 = 0;
    g_PracticePauseMenu._1D6 = 0;
    g_PracticePauseMenu._1D7 = 0;
}

// .text:0x000AFD80 size:0x24 mapped:0x806EEE14
void PauseMenuSetState(u8 arg0) {
    g_PracticePauseMenu._1D1 = arg0;
    g_PracticePauseMenu._1D2 = 0;
    g_PracticePauseMenu._00C = 0;
    g_PracticePauseMenu._00E = 0;
    g_PracticePauseMenu._010 = 0;
}

// .text:0x000AFD48 size:0x38 mapped:0x806EEDDC
s32 fn_3_AFD48(u16 buttons) {
    if (g_PracticePauseMenu._206 <= 0) {
        g_PracticePauseMenu._004 = buttons;
        g_PracticePauseMenu._006 = buttons;
        g_PracticePauseMenu._008 = buttons;
        g_PracticePauseMenu._206 = 13;
        return 1;
    }
    return 0;
}

// .text:0x000AFB64 size:0x1E4 mapped:0x806EEBF8
void PauseMenuCheckStart(void) {
    if (gModelSystem._2D46 != 0) {
        return;
    }
    if (gModelSystem._2D52 != 0) {
        return;
    }
    if (gModelSystem._2D5E != 0) {
        return;
    }
    if (!g_d_GameSettings.exhibitionMatchInd && gGameScene._B3 != 0) {
        return;
    }
    if (g_Pitcher.pitchTotalTimeCounter > 0) {
        return;
    }
    if (g_PracticePauseMenu._1D5 != 0) {
        return;
    }
    if (g_Pitcher.pitcherActionState == PITCHER_ACTION_STATE_WINDUP) {
        return;
    }
    g_PracticePauseMenu._201 = 0;
    if (g_PracticePauseMenu._202[g_GameLogic.teamFielding] != 0) {
        g_PracticePauseMenu._1D8 = 0;
        g_PracticePauseMenu._202[g_GameLogic.teamFielding] = 0;
        g_PracticePauseMenu._204[g_GameLogic.teamFielding] = 0;
    } else if (g_PracticePauseMenu._202[g_GameLogic.teamBatting] != 0) {
        g_PracticePauseMenu._1D8 = 1;
        g_PracticePauseMenu._202[g_GameLogic.teamBatting] = 0;
        g_PracticePauseMenu._204[g_GameLogic.teamBatting] = 0;
    } else if (g_GameLogic._13E[g_GameLogic.teamFielding] == 0 &&
               (g_Controls[g_GameLogic.teams[g_GameLogic.teamFielding]].newButtonInput & INPUT_BUTTON_START))
    {
        g_PracticePauseMenu._1D8 = 0;
    } else if (g_GameLogic._13E[g_GameLogic.teamBatting] == 0 &&
               (g_Controls[g_GameLogic.teams[g_GameLogic.teamBatting]].newButtonInput & INPUT_BUTTON_START))
    {
        g_PracticePauseMenu._1D8 = 1;
    } else {
        return;
    }
    g_PracticePauseMenu._1D5 = 1;
    PauseMenuSetState(0);
    QueuePlayCall(14, 0);
    gMusicState._2A = 1;
    gMusicState._24 = 59;
}

// .text:0x000AFA64 size:0x100 mapped:0x806EEAF8
void PauseMenuWaitToOpen(void) {
    if (g_PracticePauseMenu._00C < 0x7FFE) {
        g_PracticePauseMenu._00C++;
    } else {
        g_PracticePauseMenu._00C = 0x7FFF;
    }
    lbl_803CBC3C[0] = 1;
    if (g_PracticePauseMenu._00C > 60) {
        if (g_PracticePauseMenu._1D8 == 0) {
            if (!g_d_GameSettings.exhibitionMatchInd) {
                g_PracticePauseMenu._1D0 = 2;
            } else {
                g_PracticePauseMenu._1D0 = 0;
            }
        } else if (!g_d_GameSettings.exhibitionMatchInd) {
            g_PracticePauseMenu._1D0 = 3;
        } else {
            g_PracticePauseMenu._1D0 = 1;
        }
        PauseMenuSetState(1);
        SetGameStatus(11);
        ResetStadiumEffects();
        SpawnStadiumEffects();
    } else {
        FieldingUpdateInput();
        RunnersUpdate();
    }
}

// .text:0x000AF5A4 size:0x4C0 mapped:0x806EE638
void GameTickPauseMenu(void) {
    if (g_PracticePauseMenu._00C < 0x7FFE) {
        g_PracticePauseMenu._00C++;
    } else {
        g_PracticePauseMenu._00C = 0x7FFF;
    }
    if (g_PracticePauseMenu._012 < 0x7FFE) {
        g_PracticePauseMenu._012++;
    } else {
        g_PracticePauseMenu._012 = 0x7FFF;
    }
    lbl_803CBC3C[0] = 1;
    if (g_PracticePauseMenu._201 != 0) {
        g_PracticePauseMenu._004 = 0;
        g_PracticePauseMenu._006 = 0;
        g_PracticePauseMenu._008 = 0;
        g_PracticePauseMenu._206--;
        if (g_PracticePauseMenu._206 < 0) {
            g_PracticePauseMenu._206 = 12;
        }
    } else {
        g_PracticePauseMenu._004 = g_Controls[g_GameLogic.teams[g_PracticePauseMenu._000]].buttonInput;
        g_PracticePauseMenu._006 = g_Controls[g_GameLogic.teams[g_PracticePauseMenu._000]].newButtonInput;
        g_PracticePauseMenu._008 = g_Controls[g_GameLogic.teams[g_PracticePauseMenu._000]].repeatButtonInput;
    }
    switch (g_PracticePauseMenu._1D1) {
    case 0:
        break;
    case 1:
        fn_3_AF10C();
        break;
    case 2:
        fn_3_AE334();
        break;
    case 3:
        PauseMenuChangePitcherStep();
        break;
    case 4:
    case 7:
    case 8:
        fn_3_AD8CC();
        break;
    case 5:
        fn_3_AD164(0);
        break;
    case 6:
        fn_3_ACAF8();
        break;
    case 9:
        fn_3_AEC50();
        break;
    case 10:
        PauseMenuResumePlay();
        break;
    case 11:
    case 14:
    case 15:
        fn_3_AD8CC();
        break;
    case 12:
        fn_3_AD164(1);
        break;
    case 13:
        fn_3_ACAF8();
        break;
    }
}

// .text:0x000AF428 size:0x17C mapped:0x806EE4BC
void fn_3_AF428(void) {
    if (g_PracticePauseMenu._254 >= 0) {
        if (g_PracticePauseMenu._25C == g_PracticePauseMenu._254) {
            g_PracticePauseMenu._254 = -1;
        } else if (g_PracticePauseMenu._258 < 0) {
            g_PracticePauseMenu._258 = g_PracticePauseMenu._254;
            gGameScene._9C = 0;
            g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0] =
                lbl_80354720[g_PracticePauseMenu._000][g_PracticePauseMenu._254].rosterIndex;
            PracticeWaitPitcherLoad();
        } else if (PracticeWaitPitcherLoad() != 0) {
            g_PracticePauseMenu._25C = g_PracticePauseMenu._258;
            g_PracticePauseMenu._254 = -1;
            g_PracticePauseMenu._258 = -1;
        }
    } else if (g_PracticePauseMenu._256 >= 0) {
        if (g_PracticePauseMenu._25E == g_PracticePauseMenu._25A) {
            g_PracticePauseMenu._256 = -1;
            g_PracticePauseMenu._25A = -1;
        } else if (g_PracticePauseMenu._25A < 0) {
            g_PracticePauseMenu._25A = g_PracticePauseMenu._256;
            lbl_803CBC3C[3] = 0;
        } else if (fn_8001C588(inMemRoster[g_PracticePauseMenu._000]
                                          [lbl_80354720[g_PracticePauseMenu._000][g_PracticePauseMenu._256].rosterIndex]
                                              .stats.CharID) != 0)
        {
            g_PracticePauseMenu._25E = g_PracticePauseMenu._25A;
            g_PracticePauseMenu._256 = -1;
            g_PracticePauseMenu._25A = -1;
        }
    }
}

// .text:0x000AF10C size:0x31C mapped:0x806EE1A0
void fn_3_AF10C(void) {
    if (g_PracticePauseMenu._00C <= 1) {
        if (g_PracticePauseMenu._1D8 == 0) {
            g_PracticePauseMenu._000 = g_GameLogic.teamFielding;
            if (g_GameLogic._131[g_GameLogic.teamFielding] < 0xFE) {
                g_GameLogic._131[g_GameLogic.teamFielding]++;
            } else {
                g_GameLogic._131[g_GameLogic.teamFielding] = 0xFF;
            }
            if (g_GameLogic._133[g_GameLogic.teamFielding] < 0xFE) {
                g_GameLogic._133[g_GameLogic.teamFielding]++;
            } else {
                g_GameLogic._133[g_GameLogic.teamFielding] = 0xFF;
            }
        } else {
            g_PracticePauseMenu._000 = g_GameLogic.teamBatting;
            if (g_GameLogic._131[g_GameLogic.teamBatting] < 0xFE) {
                g_GameLogic._131[g_GameLogic.teamBatting]++;
            } else {
                g_GameLogic._131[g_GameLogic.teamBatting] = 0xFF;
            }
            if (g_GameLogic._133[g_GameLogic.teamBatting] < 0xFE) {
                g_GameLogic._133[g_GameLogic.teamBatting]++;
            } else {
                g_GameLogic._133[g_GameLogic.teamBatting] = 0xFF;
            }
        }
        fn_3_AEFF8();
        g_PracticePauseMenu._1DA = 0;
        g_PracticePauseMenu._206 = 13;
        g_PracticePauseMenu._201 = 0;
        g_PracticePauseMenu._207 = 0;
        g_PracticePauseMenu._208 = 0;
        if (g_GameLogic._13E[g_PracticePauseMenu._000] != 0) {
            g_PracticePauseMenu._201 = 1;
        }
        g_PracticePauseMenu._1DB = 0;
        g_PracticePauseMenu._1DC = 0;
        if (g_GameLogic.playBatterWalkupAnimation != 0) {
            g_GameLogic.playBatterWalkupAnimation = 2;
        }
        CamStartStadiumScript();
    } else if (SpaniLoad(&lbl_3_data_F538[2], 19) != 0) {
        if (g_PracticePauseMenu._1D8 == 0) {
            PauseMenuSetState(2);
        } else {
            PauseMenuSetState(9);
        }
    }
}

// .text:0x000AEFF8 size:0x114 mapped:0x806EE08C
void fn_3_AEFF8(void) {
    int i;

    g_PracticePauseMenu._254 = -1;
    g_PracticePauseMenu._258 = -1;
    g_PracticePauseMenu._256 = -1;
    g_PracticePauseMenu._25A = -1;
    for (i = 0; i < 9; i++) {
        if (lbl_80354720[g_PracticePauseMenu._000][i].position == 0) {
            g_PracticePauseMenu._25C = i;
        }
        if (lbl_80354720[g_PracticePauseMenu._000][i].position == 1) {
            g_PracticePauseMenu._25E = i;
        }
    }
}

// .text:0x000AEC50 size:0x3A8 mapped:0x806EDCE4
void fn_3_AEC50(void) {
    int mode;

    mode = 0;
    if (!g_d_GameSettings.exhibitionMatchInd) {
        mode = 1;
    }
    switch (g_PracticePauseMenu._1D2) {
    case 0:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 1;
        if (gMusicState._2A != 0) {
            gMusicState._2A = 2;
            gMusicState._24 = 120;
        }
        break;
    case 1:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 2;
        }
        break;
    case 2:
        fn_3_AE900();
        g_PracticePauseMenu._012 = 0;
        break;
    case 3:
        if (g_PracticePauseMenu._012 == 1) {
            changeScene(3, 6);
            gMusicState._2A = 1;
            gMusicState._24 = 5;
        }
        if (gScreenFade._13 != 0) {
            g_PracticePauseMenu._1D2 = 4;
        }
        break;
    case 4:
        switch (lbl_3_data_F918[mode][1][1 + g_PracticePauseMenu._1DA]) {
        case 0:
            PauseMenuSetState(10);
            break;
        }
        g_PracticePauseMenu._1D9 = 2;
        break;
    case 5:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 6;
        }
        break;
    case 6:
        switch (lbl_3_data_F918[mode][1][1 + g_PracticePauseMenu._1DA]) {
        case 3:
            PauseMenuSetState(11);
            break;
        case 5:
            g_PracticePauseMenu._220 = 0;
            PauseMenuSetState(13);
            break;
        case 4:
            PauseMenuSetState(12);
            break;
        case 1:
            PauseMenuSetState(14);
            break;
        case 2:
            PauseMenuSetState(15);
            break;
        }
        break;
    case 7:
        switch (ExitMenuPollYesNo(g_PracticePauseMenu._006)) {
        case 1:
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_PracticePauseMenu._1D2 = 8;
            break;
        case 2:
            g_PracticePauseMenu._1D2 = 2;
            break;
        }
        break;
    case 8:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 45) {
            if (!g_d_GameSettings.exhibitionMatchInd) {
                if (g_d_GameSettings.bJMatchInd == 1) {
                    changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441C]);
                } else {
                    changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441E]);
                }
            } else {
                changeScene(4, 6);
            }
        }
        if (gScreenFade._13 != 0) {
            g_GameLogic.framesOfExitingToMenu = 1;
            g_PracticePauseMenu._1D9 = 2;
            g_d_GameSettings._13 = 1;
            SpaniFree(0x13);
            MessageWindowClose();
        }
        break;
    }
}

// .text:0x000AE900 size:0x350 mapped:0x806ED994
void fn_3_AE900(void) {
    int mode;
    int i;

    mode = 0;
    if (!g_d_GameSettings.exhibitionMatchInd) {
        mode = 1;
    }
    if (g_PracticePauseMenu._006 & PAD_BUTTON_START) {
        for (i = 1; i < 7; i++) {
            if (lbl_3_data_F918[mode][1][i] == 0) {
                g_PracticePauseMenu._1DA = i - 1;
                break;
            }
        }
        g_PracticePauseMenu._1D2 = 3;
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (g_PracticePauseMenu._006 & PAD_BUTTON_A) {
        switch (lbl_3_data_F918[mode][1][1 + g_PracticePauseMenu._1DA]) {
        case 6:
            ResetExitMenuTimer();
            g_PracticePauseMenu._1D2 = 7;
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
            break;
        case 1:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 2:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 3:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 4:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 5:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._1D2 = 5;
            break;
        default:
            g_PracticePauseMenu._1D2 = 3;
            break;
        }
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (g_PracticePauseMenu._006 & PAD_BUTTON_B) {
        if (lbl_3_data_F918[mode][1][1 + g_PracticePauseMenu._1DA] != 0) {
            for (i = 1; i < 7; i++) {
                if (lbl_3_data_F918[mode][1][i] == 0) {
                    g_PracticePauseMenu._1DA = i - 1;
                    break;
                }
            }
        } else {
            g_PracticePauseMenu._1D2 = 3;
        }
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
    } else if (g_PracticePauseMenu._008 & PAD_BUTTON_UP) {
        if (g_PracticePauseMenu._1DA == 0) {
            g_PracticePauseMenu._1DA = lbl_3_data_F918[mode][1][0] - 1;
        } else {
            g_PracticePauseMenu._1DA--;
        }
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
    } else if (g_PracticePauseMenu._008 & PAD_BUTTON_DOWN) {
        g_PracticePauseMenu._1DA++;
        if (g_PracticePauseMenu._1DA >= lbl_3_data_F918[mode][1][0]) {
            g_PracticePauseMenu._1DA = 0;
        }
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
    }
}

// .text:0x000AE770 size:0x190 mapped:0x806ED804
void PauseMenuResumePlay(void) {
    int i;

    if (g_PracticePauseMenu._00C <= 1) {
        lbl_803CBC3C[2] = 0;
        SpaniFree(0x13);
    }
    PitcherResetState(TRUE);
    setBatterContactConstants();
    for (i = 0; i < 2; i++) {
        if (g_GameLogic._13E[i] == 0) {
            if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning) {
                g_GameLogic.battingAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
            } else {
                g_GameLogic.battingAIInd[g_GameLogic.homeTeamInd ^ i] = 0;
            }
            if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding) {
                g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
                g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = 1;
            } else {
                g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = 0;
                g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = 0;
            }
        }
    }
    CameraScriptStop();
    CameraScriptClearFov();
    gModelSystem._307E = 1;
    g_GameLogic.pre_PostMiniGameInd = 1;
    changeScene(1, 6);
    SetGameStatus(0);
}

// .text:0x000AE334 size:0x43C mapped:0x806ED3C8
void fn_3_AE334(void) {
    int mode;
    s32 i;

    mode = 0;
    if (!g_d_GameSettings.exhibitionMatchInd) {
        mode = 1;
    }
    switch (g_PracticePauseMenu._1D2) {
    case 0:
        for (i = 0; i < 9; i++) {
            g_PracticePauseMenu._242[i] = lbl_80354720[g_PracticePauseMenu._000][i].position;
        }
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 1;
        g_PracticePauseMenu._260 = 0;
        if (gMusicState._2A != 0) {
            gMusicState._2A = 2;
            gMusicState._24 = 120;
        }
        break;
    case 1:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 2;
        }
        break;
    case 2:
        fn_3_ADEDC();
        g_PracticePauseMenu._012 = 0;
        break;
    case 3:
        if (g_PracticePauseMenu._012 == 1) {
            changeScene(3, 6);
            gMusicState._2A = 1;
            gMusicState._24 = 5;
        }
        if (gScreenFade._13 != 0) {
            g_PracticePauseMenu._1D2 = 4;
        }
        break;
    case 4:
        switch (lbl_3_data_F918[mode][0][1 + g_PracticePauseMenu._1DA]) {
        case 0:
            PauseMenuSetState(3);
            break;
        }
        g_PracticePauseMenu._1D9 = 2;
        break;
    case 5:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 6;
        }
        break;
    case 6:
        switch (lbl_3_data_F918[mode][0][1 + g_PracticePauseMenu._1DA]) {
        case 3:
            PauseMenuSetState(4);
            break;
        case 5:
            g_PracticePauseMenu._220 = 1;
            PauseMenuSetState(6);
            break;
        case 4:
            PauseMenuSetState(5);
            break;
        case 1:
            PauseMenuSetState(7);
            break;
        case 2:
            PauseMenuSetState(8);
            break;
        }
        break;
    case 7:
        switch (ExitMenuPollYesNo(g_PracticePauseMenu._006)) {
        case 1:
            g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
            g_PracticePauseMenu._1D2 = 8;
            break;
        case 2:
            g_PracticePauseMenu._1D2 = 2;
            break;
        }
        break;
    case 8:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > 45) {
            if (!g_d_GameSettings.exhibitionMatchInd) {
                if (g_d_GameSettings.bJMatchInd == 1) {
                    changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441C]);
                } else {
                    changeSceneQuick(12, lbl_3_data_6104[starMissionCompletionTracker._441E]);
                }
            } else {
                changeScene(4, 6);
            }
        }
        if (gScreenFade._13 != 0) {
            g_GameLogic.framesOfExitingToMenu = 1;
            g_PracticePauseMenu._1D9 = 2;
            g_d_GameSettings._13 = 1;
            SpaniFree(0x13);
            MessageWindowClose();
        }
        break;
    }
}

// .text:0x000ADEDC size:0x458 mapped:0x806ECF70
void fn_3_ADEDC(void) {
    int mode;
    int i;

    mode = 0;
    if (!g_d_GameSettings.exhibitionMatchInd) {
        mode = 1;
    }
    if (g_PracticePauseMenu._201 != 0) {
        if (g_PracticePauseMenu._204[g_GameLogic.teamFielding] != 0) {
            if (lbl_3_data_F918[mode][0][1 + g_PracticePauseMenu._1DA] == 0) {
                fn_3_AFD48(PAD_BUTTON_A);
            } else {
                fn_3_AFD48(PAD_BUTTON_UP);
            }
        } else if (lbl_3_data_F918[mode][0][1 + g_PracticePauseMenu._1DA] == 3) {
            fn_3_AFD48(PAD_BUTTON_A);
        } else {
            fn_3_AFD48(PAD_BUTTON_DOWN);
        }
    }
    if (g_PracticePauseMenu._006 & PAD_BUTTON_START) {
        for (i = 1; i < 7; i++) {
            if (lbl_3_data_F918[mode][0][i] == 0) {
                g_PracticePauseMenu._1DA = i - 1;
                break;
            }
        }
        g_PracticePauseMenu._1D2 = 3;
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (g_PracticePauseMenu._006 & PAD_BUTTON_A) {
        switch (lbl_3_data_F918[mode][0][1 + g_PracticePauseMenu._1DA]) {
        case 6:
            ResetExitMenuTimer();
            g_PracticePauseMenu._1D2 = 7;
            break;
        case 1:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 2:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 4:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 3:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        case 5:
            g_PracticePauseMenu._1D9 = 1;
            g_PracticePauseMenu._012 = 0;
            g_PracticePauseMenu._1D2 = 5;
            break;
        default:
            g_PracticePauseMenu._1D2 = 3;
            break;
        }
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (g_PracticePauseMenu._006 & PAD_BUTTON_B) {
        if (lbl_3_data_F918[mode][0][1 + g_PracticePauseMenu._1DA] != 0) {
            for (i = 1; i < 7; i++) {
                if (lbl_3_data_F918[mode][0][i] == 0) {
                    g_PracticePauseMenu._1DA = i - 1;
                    break;
                }
            }
        } else {
            g_PracticePauseMenu._1D2 = 3;
        }
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
    } else if (g_PracticePauseMenu._008 & PAD_BUTTON_UP) {
        if (g_PracticePauseMenu._1DA == 0) {
            g_PracticePauseMenu._1DA = lbl_3_data_F918[mode][0][0] - 1;
        } else {
            g_PracticePauseMenu._1DA--;
        }
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
    } else if (g_PracticePauseMenu._008 & PAD_BUTTON_DOWN) {
        g_PracticePauseMenu._1DA++;
        if (g_PracticePauseMenu._1DA >= lbl_3_data_F918[mode][0][0]) {
            g_PracticePauseMenu._1DA = 0;
        }
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
    }
}

// .text:0x000ADA3C size:0x4A0 mapped:0x806ECAD0
void PauseMenuChangePitcherStep(void) {
    int i;

    if (g_PracticePauseMenu._1D2 == 0) {
        SpaniFree(0x13);
        PauseMenuApplyLineupChanges();
        gGameScene._9B = 0;
        g_PracticePauseMenu._1D2++;
    } else if (g_PracticePauseMenu._1D2 == 1) {
        if (g_PracticePauseMenu._260 == 0) {
            g_PracticePauseMenu._1D2++;
        } else if (LoadFieldingTeamModels() != 0) {
            g_PracticePauseMenu._1D2++;
        }
    } else if (g_PracticePauseMenu._1D2 == 2) {
        fn_3_AF428();
        if (g_PracticePauseMenu._254 >= 0 || g_PracticePauseMenu._258 >= 0 ||
            g_PracticePauseMenu._256 >= 0 || g_PracticePauseMenu._25A >= 0)
        {
            return;
        }
        g_PracticePauseMenu._1D2++;
    } else {
        PitcherResetState(TRUE);
        setBatterContactConstants();
        CameraScriptStop();
        CameraScriptClearFov();
        gModelSystem._307E = 1;
        g_GameLogic.pre_PostMiniGameInd = 1;
        for (i = 0; i < 2; i++) {
            if (g_GameLogic._13E[i] == 0) {
                if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning) {
                    g_GameLogic.battingAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
                } else {
                    g_GameLogic.battingAIInd[g_GameLogic.homeTeamInd ^ i] = 0;
                }
                if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding) {
                    g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = 1;
                    g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = 1;
                } else {
                    g_GameLogic.teamAIInd[g_GameLogic.homeTeamInd ^ i] = 0;
                    g_GameLogic.autoFielding[g_GameLogic.homeTeamInd ^ i] = 0;
                }
            }
        }
        changeScene(1, 6);
        if (g_GameLogic.playOverInd) {
            SetGameStatus(0x16);
        } else {
            SetGameStatus(0);
        }
    }
}

// .text:0x000AD8CC size:0x170 mapped:0x806EC960
void fn_3_AD8CC(void) {
    switch (g_PracticePauseMenu._1D2) {
    case 0:
        g_PracticePauseMenu._012 = 0;
        gPauseMenu.pause.playerMode[g_PracticePauseMenu._000] = g_PracticePauseMenu._1D1 != 4;
        if (g_PracticePauseMenu._1D1 == 14 || g_PracticePauseMenu._1D1 == 7) {
            gPauseMenu.pause.playerMode[g_PracticePauseMenu._000] = 2;
        } else if (g_PracticePauseMenu._1D1 == 15 || g_PracticePauseMenu._1D1 == 8) {
            gPauseMenu.pause.playerMode[g_PracticePauseMenu._000] = 3;
        }
        g_PracticePauseMenu._1D2 = 2;
        break;
    case 1:
        break;
    case 2:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 3;
        break;
    case 3:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 4;
        }
        break;
    case 4:
        fn_3_AD3BC();
        break;
    case 5:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 6;
        break;
    case 6:
        if (g_PracticePauseMenu._012 > 20) {
            if (g_PracticePauseMenu._1D1 == 11 || g_PracticePauseMenu._1D1 == 14 ||
                g_PracticePauseMenu._1D1 == 15)
            {
                PauseMenuSetState(9);
            } else {
                PauseMenuSetState(2);
            }
        }
        break;
    }
}

// .text:0x000AD3BC size:0x510 mapped:0x806EC450
void fn_3_AD3BC(void) {
    u16 buttons;
    int i;
    int pos;

    if (g_PracticePauseMenu._201 != 0) {
        buttons = 0;
        if (g_PracticePauseMenu._206 <= 0) {
            switch (g_PracticePauseMenu._207) {
            case 0:
                buttons = PAD_BUTTON_DOWN;
                if (++g_PracticePauseMenu._208 >= 3) {
                    g_PracticePauseMenu._208 = 0;
                    g_PracticePauseMenu._207++;
                }
                break;
            case 1:
                g_PracticePauseMenu._208 = 0;
                buttons = PAD_BUTTON_A;
                g_PracticePauseMenu._207++;
                break;
            case 2:
                if (++g_PracticePauseMenu._208 >= 2) {
                    g_PracticePauseMenu._208 = 0;
                    g_PracticePauseMenu._207++;
                }
                break;
            case 3:
                for (i = 1; i < 10; i++) {
                    if (g_PracticePauseMenu.changes[g_GameLogic.teamFielding][i].newPosition == 0) {
                        pos = g_PracticePauseMenu.changes[g_GameLogic.teamFielding][i].position;
                        break;
                    }
                }
                if (g_PracticePauseMenu._208 == 0) {
                    if (pos == 1) {
                        g_PracticePauseMenu._207++;
                        buttons = PAD_BUTTON_DOWN;
                    } else if (pos == 3 || pos == 5 || pos == 7) {
                        buttons = PAD_BUTTON_UP;
                        if (pos == 5) {
                            g_PracticePauseMenu._207++;
                        }
                    } else if (pos == 2 || pos == 8) {
                        buttons = PAD_BUTTON_RIGHT;
                        if (pos == 2) {
                            g_PracticePauseMenu._207++;
                        }
                    } else {
                        buttons = PAD_BUTTON_LEFT;
                        if (pos == 4) {
                            g_PracticePauseMenu._207++;
                        }
                    }
                    g_PracticePauseMenu._208++;
                } else {
                    if (pos == 3) {
                        buttons = PAD_BUTTON_RIGHT;
                    } else {
                        buttons = PAD_BUTTON_UP;
                    }
                    g_PracticePauseMenu._207++;
                }
                break;
            case 4:
                g_PracticePauseMenu._208 = 0;
                buttons = PAD_BUTTON_A;
                g_PracticePauseMenu._207++;
                break;
            case 5:
                if (++g_PracticePauseMenu._208 >= 2) {
                    g_PracticePauseMenu._208 = 0;
                    buttons = PAD_BUTTON_B;
                    g_PracticePauseMenu._207++;
                }
                break;
            case 6:
                if (++g_PracticePauseMenu._208 >= 2) {
                    buttons = PAD_BUTTON_A;
                    g_PracticePauseMenu._204[g_GameLogic.teamFielding] = 1;
                }
                break;
            }
        }
        for (i = 0; i < 4; i++) {
            if (i == g_PracticePauseMenu._000) {
                gPauseMenu.pads[i].held = buttons;
                gPauseMenu.pads[i].pressed = buttons;
                gPauseMenu.pads[i].repeat = buttons;
            } else {
                gPauseMenu.pads[i].held = 0;
                gPauseMenu.pads[i].pressed = 0;
                gPauseMenu.pads[i].repeat = 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (i == g_PracticePauseMenu._000) {
                gPauseMenu.pads[i].held = g_Controls[g_GameLogic.teams[g_PracticePauseMenu._000]].buttonInput;
                gPauseMenu.pads[i].pressed = g_Controls[g_GameLogic.teams[g_PracticePauseMenu._000]].newButtonInput;
                gPauseMenu.pads[i].repeat = g_Controls[g_GameLogic.teams[g_PracticePauseMenu._000]].repeatButtonInput;
            } else {
                gPauseMenu.pads[i].held = 0;
                gPauseMenu.pads[i].pressed = 0;
                gPauseMenu.pads[i].repeat = 0;
            }
        }
    }
    if (g_PracticePauseMenu._1D1 == 4 || g_PracticePauseMenu._1D1 == 11 || g_PracticePauseMenu._1D1 == 14 ||
        g_PracticePauseMenu._1D1 == 7 || g_PracticePauseMenu._1D1 == 8 || g_PracticePauseMenu._1D1 == 15)
    {
        if (gPauseMenu.pause._0A != 0) {
            g_PracticePauseMenu._1D2 = 5;
            if (g_PracticePauseMenu._1D1 == 4) {
                for (i = 0; i < 9; i++) {
                    if (g_PracticePauseMenu._242[i] != lbl_80354720[g_PracticePauseMenu._000][i].position) {
                        if (lbl_80354720[g_PracticePauseMenu._000][i].position == 0) {
                            g_PracticePauseMenu._254 = i;
                        } else if (lbl_80354720[g_PracticePauseMenu._000][i].position == 1) {
                            g_PracticePauseMenu._256 = i;
                        }
                        g_PracticePauseMenu._242[i] = lbl_80354720[g_PracticePauseMenu._000][i].position;
                    }
                }
            }
        }
    }
}

// .text:0x000AD2A0 size:0x11C mapped:0x806EC334
void PauseMenuApplyLineupChanges(void) {
    int pitcher;
    int i;
    int j;

    pitcher = g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0];
    for (i = 0; i < 9; i++) {
        for (j = 1; j < 10; j++) {
            if (i == g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][j][0]) {
                if (g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][j][1] !=
                    g_PracticePauseMenu._242[i])
                {
                    g_PracticePauseMenu._260 = 1;
                }
                g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][j][1] =
                    g_PracticePauseMenu._242[i];
                if (g_PracticePauseMenu._242[i] == 0) {
                    g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0] = i;
                    if (pitcher != g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]) {
                        g_GameLogic.playOverInd = 1;
                    }
                }
            }
        }
    }
    FieldersApplyLineupConstants();
    setInMemPitcherConstants(g_GameLogic.battingOrderAndPositionMapping[g_GameLogic.awayTeamBattingInd_battingTeam][0][0]);
}

// .text:0x000AD164 size:0x13C mapped:0x806EC1F8
void fn_3_AD164(int arg0) {
    switch (g_PracticePauseMenu._1D2) {
    case 0:
        g_PracticePauseMenu._23F[g_PracticePauseMenu._000] = 0;
        if (g_GameLogic._13E[g_PracticePauseMenu._000 ^ 1] == 0) {
            g_PracticePauseMenu._23F[g_PracticePauseMenu._000 ^ 1] = 1;
        } else {
            g_PracticePauseMenu._23F[g_PracticePauseMenu._000 ^ 1] = 0xFF;
        }
        g_PracticePauseMenu._1D2 = 1;
        break;
    case 1:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 2;
        break;
    case 2:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 3;
        }
        break;
    case 3:
        fn_3_ACD38();
        break;
    case 4:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 5;
        break;
    case 5:
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 6;
        }
        break;
    case 6:
        if (arg0 == 0) {
            PauseMenuSetState(2);
        } else {
            PauseMenuSetState(9);
        }
        break;
    }
}

// .text:0x000ACD38 size:0x42C mapped:0x806EBDCC
void fn_3_ACD38(void) {
    int i;
    InputStruct* input;

    for (i = 0; i < 2; i++) {
        input = &g_Controls[g_GameLogic.teams[i]];
        if (g_GameLogic._13E[i] != 0) {
            continue;
        }
        if (input->newButtonInput & PAD_BUTTON_A) {
            if (g_PracticePauseMenu._23F[i] == 0) {
                sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
                g_PracticePauseMenu._1D2 = 4;
            }
        } else if (input->repeatButtonInput & PAD_BUTTON_UP) {
            if (g_PracticePauseMenu._23F[i] == 0) {
                g_PracticePauseMenu._23F[i] = 4;
            } else if (g_PracticePauseMenu._23F[i] == 1) {
                if (i == g_PracticePauseMenu._000) {
                    g_PracticePauseMenu._23F[i] = 0;
                } else {
                    g_PracticePauseMenu._23F[i] = 4;
                }
            } else {
                g_PracticePauseMenu._23F[i]--;
            }
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        } else if (input->repeatButtonInput & PAD_BUTTON_DOWN) {
            if (g_PracticePauseMenu._23F[i] == 4) {
                if (i == g_PracticePauseMenu._000) {
                    g_PracticePauseMenu._23F[i] = 0;
                } else {
                    g_PracticePauseMenu._23F[i] = 1;
                }
            } else {
                g_PracticePauseMenu._23F[i]++;
            }
            sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        } else if (input->repeatButtonInput & PAD_BUTTON_RIGHT) {
            if (g_PracticePauseMenu._23F[i] == 0) {
                continue;
            }
            switch (g_PracticePauseMenu._23F[i]) {
            case 1:
                if (!gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting = TRUE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            case 2:
                if (!gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding = TRUE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            case 3:
                if (!gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning = TRUE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            case 4:
                if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot == TRUE) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot = FALSE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            }
        } else if (input->repeatButtonInput & PAD_BUTTON_LEFT) {
            if (g_PracticePauseMenu._23F[i] == 0) {
                continue;
            }
            switch (g_PracticePauseMenu._23F[i]) {
            case 1:
                if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].easyBatting = FALSE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            case 2:
                if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoFielding = FALSE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            case 3:
                if (gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].autoRunning = FALSE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            case 4:
                if (!gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot) {
                    gameInitOptions.controlOptions[g_GameLogic.teams[i]].dropSpot = TRUE;
                    sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
                }
                break;
            }
        }
    }
}

// .text:0x000ACAF8 size:0x240 mapped:0x806EBB8C
void fn_3_ACAF8(void) {
    switch (g_PracticePauseMenu._1D2) {
    case 0:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._221 = 1;
        g_PracticePauseMenu._222 = 3;
        g_PracticePauseMenu._1D2 = 2;
        break;
    case 1:
        break;
    case 2:
        g_PracticePauseMenu._012 = 0;
        g_PracticePauseMenu._1D2 = 3;
        break;
    case 3:
        changeScene(1, 6);
        if (g_PracticePauseMenu._012 > 20) {
            g_PracticePauseMenu._1D2 = 4;
        }
        break;
    case 4:
        fn_3_AC9F8();
        g_PracticePauseMenu._012 = 0;
        break;
    case 5:
        if (g_PracticePauseMenu._012 > 20 && gGameScene._C3 == 0) {
            g_PracticePauseMenu._1D2 = 6;
        }
        break;
    case 6:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            g_PracticePauseMenu._1D2 = 0;
            SetGameStatus(11);
        } else if (g_PracticePauseMenu._1D8 == 0) {
            PauseMenuSetState(2);
        } else {
            PauseMenuSetState(9);
        }
        break;
    }
}

// .text:0x000AC9F8 size:0x100 mapped:0x806EBA8C
void fn_3_AC9F8(void) {
    if (gGameScene._C3 == 0) {
        if (g_PracticePauseMenu._006 & 0x200) {
            g_PracticePauseMenu._1D2 = 5;
            sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        } else if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            if ((g_PracticePauseMenu._008 & 1) && g_PracticePauseMenu._221 != 0) {
                g_PracticePauseMenu._221--;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            } else if ((g_PracticePauseMenu._008 & 2) &&
                       g_PracticePauseMenu._221 < g_PracticePauseMenu._222 - 1)
            {
                g_PracticePauseMenu._221++;
                sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
            }
        }
    }
}
