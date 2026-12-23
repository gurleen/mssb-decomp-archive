#include "game/rep_3520.h"
#include "game/roster_state.h"
#include "game/rep_D68.h"
#include "static/scene.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_10E8.h"
#define REP_HEADER_DATA repHeaderData_3_3520
#include "header_rep_data.h"
#include "game/rep_1838.h"
#include "game/rep_28A8.h"
#include "game/rep_540.h"
#include "game/m_sound.h"
#include "game/rep_D0.h"
#include "game/rep_140.h"
#include "game/kinoko.h"
#include "game/rep_1188.h"
#include "game/rep_1FD8.h"
#include "game/rep_31A0.h"
#include "game/rep_3880.h"
#include "game/rep_AC8.h"
#include "game/rep_CC8.h"
#include "game/rep_D18.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "math.h"
#include "stdlib.h"
#include "string.h"
#include "Dolphin/rand.h"
#include "musyx/musyx.h"
#include "game/rep_3D50.h"
#include "static/objinit.h"
#include "static/static_8001FE00.h"
#include "static/sub.h"
#include "static/static_80021188.h"

// A wall the bounce reflects off
typedef struct Unk3520Line {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec dir;
} Unk3520Line;

// g_Minigame as this minigame lays it out (UnknownHomes_Game.h)
#define MG g_Minigame.starDash

// Another player as a target, sorted by CompareFloat (distance) or StarDashAiCompareDist (points)
typedef struct Unk3520Target {
    /* 0x0 */ f32 dist;
    /* 0x4 */ s16 points;
    /* 0x6 */ u8 player;
} Unk3520Target; // size: 0x8

// A coin a CPU player could go for, scored by StarDashAiRankStars and sorted by StarDashAiCompareStars
typedef struct Unk3520Coin {
    /* 0x00 */ f32 score;
    /* 0x04 */ s32 coin;
    /* 0x08 */ f32 x;
    /* 0x0C */ f32 z;
    /* 0x10 */ u8 quadrant;
    /* 0x11 */ u8 valid;
} Unk3520Coin; // size: 0x14

typedef struct Unk3520Fielder {
    /* 0x000 */ Vec pos;
    /* 0x00C */ f32 _00C;
    /* 0x010 */ u8 _010[0x30 - 0x10];
    /* 0x030 */ f32 _030;
    /* 0x034 */ f32 _034;
    /* 0x038 */ f32 _038;
    /* 0x03C */ f32 _03C;
    /* 0x040 */ u8 _040[0x48 - 0x40];
    /* 0x048 */ f32 _048;
    /* 0x04C */ u8 _04C[0x50 - 0x4C];
    /* 0x050 */ f32 _050;
    /* 0x054 */ u8 _054[0x15C - 0x54];
    /* 0x15C */ f32 _15C;
    /* 0x160 */ u8 _160[0x16C - 0x160];
    /* 0x16C */ f32 _16C;
    /* 0x170 */ u8 _170[0x17A - 0x170];
    /* 0x17A */ s16 _17A;
    /* 0x17C */ u8 _17C[0x1C9 - 0x17C];
    /* 0x1C9 */ u8 _1C9;
    /* 0x1CA */ u8 _1CA[0x1D2 - 0x1CA];
    /* 0x1D2 */ u8 _1D2;
    /* 0x1D3 */ u8 _1D3[0x203 - 0x1D3];
    /* 0x203 */ u8 _203;
    /* 0x204 */ u8 _204;
    /* 0x205 */ u8 _205[0x20D - 0x205];
    /* 0x20D */ u8 _20D;
    /* 0x20E */ u8 _20E;
    /* 0x20F */ u8 _20F;
    /* 0x210 */ u8 _210[0x268 - 0x210];
} Unk3520Fielder; // size: 0x268

extern Unk3520Fielder g_Fielders[9];

extern void ModelSlotSetTevHook(s8, void*);
extern void minigamesSetSomePointers(void);
extern void minigamesGXStuff(void);
extern void minigamesSetSomePointers2(void);
extern void ClearCameraSetupHook(void);
extern void ModelSlotClearTevHook(s8);
extern void ModelClearAllTevHooks(void);
extern u8 lbl_803CBBC0;
extern u16 lbl_3_data_81FC[0x39];

extern u8 lbl_800EFBA4[0x10];
extern u8 lbl_3_data_21278[2];
extern u8 lbl_3_data_2127C[8][5];
extern u8 lbl_3_data_21984[8];
extern u8 lbl_3_data_88DC[2];
extern f32 lbl_3_data_2198C[4][2];
extern Vec lbl_3_data_219AC;
extern f32 lbl_3_data_219B8[19];
extern f32 lbl_3_data_21A14[7];
extern s16 lbl_3_data_21A30[6];
extern s16 lbl_3_data_21A04[8];
extern s16 lbl_3_data_21A3C[2][2];
extern s16 lbl_3_data_21A44;
extern Vec lbl_3_data_21A48;
extern f32 lbl_3_data_21A54[3];
extern struct {
    /* 0x0 */ s16 _0;
    /* 0x2 */ s16 _2;
} lbl_3_data_21A60;
extern f32 lbl_3_data_21A64[9];
extern s16 lbl_3_data_21A90[4][4][2];
extern s16 lbl_3_data_21A88[4];
extern s16 lbl_3_data_21AD0[4][4];
extern s16 lbl_3_data_21AF0[1];
extern f32 lbl_3_data_21AF4;
extern f32 lbl_3_data_21AF8[6];
extern s16 lbl_3_data_21B10[3];
extern f32 lbl_3_data_21B18[2];
extern f32 lbl_3_data_21B28[4];
extern f32 lbl_3_data_21B38[4];
extern f32 lbl_3_data_21B48[4];
extern f32 lbl_3_data_21B58[4];
extern f32 lbl_3_data_21B68[4];
extern f32 lbl_3_data_21B78[4];
extern u8 lbl_3_data_21B16;
extern s16 lbl_3_data_21B20[4];
extern s8 lbl_3_data_21B88[4];
extern s16 lbl_3_data_21B8C[4];

s8 lbl_3_data_26580 = -1;

// .bss statics, declared in reverse address order (MWCC lays them out last to first)
static u8 unusedStarDashStorage[0xC]; // Unreferenced space before rep_36D8 at 0xB790.
static u8 lbl_3_bss_B781;
static u8 lbl_3_bss_B780;
static u8 lbl_3_bss_B740[0x40] ATTRIBUTE_ALIGN(32);
static GXTexObj lbl_3_bss_B708;
static s32 lbl_3_bss_B704;
static s16 lbl_3_bss_B702;
static u8 lbl_3_bss_B700;

// Waits a random time from the difficulty's range for the elapsed minutes
static inline void Unk3520Obj_SetDelay(Unk3520Obj* obj, u32 t) {
    s16 lo;
    int r;

    obj->_3D = 0;
    obj->_3A = 0;
    lo = lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][t][0];
    r = random_fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][t][1] - lo) * 60);
    obj->_38 = r + lo * 60;
}

// .text:0x0013C468 size:0x328 mapped:0x8077B4FC
void StarDashTick(void) {
    switch (g_GameLogic.gameStatus) {
    case GAME_STATUS_LOAD_GAME:
        StarDashLoad();
        break;
    case GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING:
        StarDashStartBannerStep();
        break;
    case GAME_STATUS_DEFAULT:
        StarDashPlayInit();
        break;
    case GAME_STATUS_LIVE_BALL:
        StarDashUpdate();
        break;
    case GAME_STATUS_TRANSITION_MINIGAME_POSTGAME:
        fn_3_13B9C4();
        break;
    }
    if (lbl_3_common_bss_34C58._30 != 0) {
        lbl_3_common_bss_34C58._30--;
    }
}

// .text:0x0013C464 size:0x4 mapped:0x8077B4F8
void fn_3_13C464(void) {
    return;
}

// .text:0x0013BCB8 size:0x7AC mapped:0x8077AD4C
void StarDashLoad(void) {
    s32 i;
    Unk3520Fielder* fielder;
    int n;
    u8 strength;

    if (g_GameLogic._125 == 0) {
        ResetPlayCallQueue();
        g_GameLogic.secondaryGameMode = 8;
        g_Minigame._17C0 = 0;
        g_Minigame.turnOverStatus = 0;
        g_Minigame._1A37 = 0;
        for (i = 0; i < 4; i++) {
            g_Minigame.miniGameCurrentPoints[i] = 0;
            g_Minigame.miniGameLatestPoints[i] = 0;
            g_Minigame.minigamePoints_current_Latest[i][0] = 0;
            g_Minigame.minigamePoints_current_Latest[i][1] = 0;
            g_Minigame.minigameControlStruct._28[i] = -1;
            g_Minigame.minigameFielderIndex[i] = -1;
            g_Minigame._18FC[i] = -1;
            g_Minigame._1900[i] = -1;
            g_Minigame.minigameControlStruct._24[i] = 0;
        }
        g_Minigame.pointsReqToWin_challenge = 0;
        g_Minigame.minigamePlayerSelectedOrder = -1;
        g_Minigame.rosterID = -1;
        lbl_3_common_bss_34C58._30 = 0;
        if (!g_Minigame.multiPlayerInd) {
            g_Minigame._17C4 = lbl_3_data_21984[g_Minigame.soloMinigameDifficulty] * 60;
            strength = lbl_3_data_2127C[g_Minigame.GameMode_MiniGame][g_Minigame.soloMinigameDifficulty];
            for (i = 0; i < 4; i++) {
                g_Minigame.minigameControlStruct.aIStrength[i] = strength;
            }
        } else {
            if (g_Minigame._1A3C) {
                for (i = 0; i < 4; i++) {
                    g_Minigame.minigameControlStruct.aIStrength[i] = lbl_3_data_2127C[7][0];
                }
            }
            g_Minigame._17C4 = lbl_3_data_21984[4] * 60;
        }
        FieldingResetState();
        for (i = 0, n = 0; i < 4; i++) {
            if (g_Minigame.minigameControlStruct.characterIndex[i] >= 0) {
                g_Minigame.minigameControlStruct._28[n] = i;
                g_Minigame.minigameFielderIndex[g_Minigame.minigameControlStruct._28[n]] = n + 2;
                setInMemFielderConstants(i, g_Minigame.minigameFielderIndex[g_Minigame.minigameControlStruct._28[n]]);
                fielder = &g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame.minigameControlStruct._28[n]]];
                g_Minigame.starDashStunType[i] = 0;
                fielder->_20D = i;
                fielder->pos.x = lbl_3_data_2198C[n][0];
                fielder->pos.z = lbl_3_data_2198C[n][1];
                fielder->pos.y = 0.0f;
                fielder->_00C = 0.0f;
                fielder->_1D2 = 0;
                fielder->_048 = -1.5707964f;
                n++;
            }
        }
        for (i = 0; i < 100; i++) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 0;
        }
        g_Minigame._1D50 = 30;
        g_Minigame._1D6C = 0;
        g_Minigame._1D54 = 0;
        MG.bag.active = 0;
        g_Minigame._72A = 0;
        g_Minigame._1D52 = 600;
        g_Minigame._1D6D = -1;
        g_Minigame._1D72 = 0;
        g_Minigame._1D73 = 0;
        for (i = 0; i < 4; i++) {
            MG.spokes[i].start.y = lbl_3_data_21A48.y;
            MG.spokes[i].end.y = lbl_3_data_21A48.y;
            g_Minigame._1D64[i] = i * 0x400;
        }
        for (i = 0; i < 40; i++) {
            MG.pieces[i]._26 = 0;
            MG.pieces[i].pos.y = lbl_3_data_21A48.y;
            MG.pieces[i]._22 = 0;
        }
        if (!g_Minigame.multiPlayerInd && !g_Minigame._1A3C) {
            lbl_3_bss_B781 = g_Minigame.soloMinigameDifficulty;
            lbl_3_bss_B780 = lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty];
        } else {
            lbl_3_bss_B781 = 3;
            lbl_3_bss_B780 = 4;
        }
        for (i = 0; i < 4; i++) {
            memset(&g_Minigame.starDashObjs[i]._0, 0, sizeof(Vec));
            memset(&g_Minigame.starDashObjs[i]._C, 0, sizeof(Vec));
            memset(&g_Minigame.starDashObjs[i]._18, 0, sizeof(Vec));
            memset(&g_Minigame.starDashObjs[i]._24, 0, sizeof(Vec));
            g_Minigame.starDashObjs[i]._3D = 0;
        }
        for (i = 0; i < lbl_3_bss_B780; i++) {
            g_Minigame.starDashObjs[i]._38 = lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][0] * 60 + random_fn_3_9EE24((lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][1] - lbl_3_data_21A90[g_Minigame.soloMinigameDifficulty][0][0]) * 60);
            g_Minigame.starDashObjs[i]._30 = 360 / lbl_3_bss_B780 * i;
            g_Minigame.starDashObjs[i]._34 = g_Minigame.starDashObjs[i]._30 + 360 / lbl_3_data_21A88[lbl_3_bss_B781];
        }
        g_Minigame._1D78[0] = 0;
        g_Minigame._1D78[1] = 0;
        g_Minigame._1D78[2] = 0;
        g_Minigame._1D78[3] = 0;
        g_Minigame._1D76 = 0;
        MG.box._1C = lbl_3_data_21B10[0];
        MG.box._1E = 0;
        g_Minigame.playerIDWithPowerup[0] = -1;
        StarDashHazardTexInit();
        KinokoBuildTextures();
        minigamesSetSomePointers();
        minigamesGXStuff();
        minigamesSetSomePointers2();
        SpawnSmokeEmitters();
        g_GameLogic._125++;
    } else {
        SetGameStatus(GAME_STATUS_GAME_START_MOVIE);
    }
}

// .text:0x0013BBF4 size:0xC4 mapped:0x8077AC88
void StarDashStartBannerStep(void) {
    switch (g_GameLogic._125) {
    case 0:
        MinigameQueueBanner(2, lbl_3_data_21278[0]);
        changeScene(1, 6);
        g_GameLogic.FrameCountOfCurrentAtBat_Copy = 0;
        g_GameLogic._125 = 1;
        break;
    case 1:
        if (g_GameLogic.FrameCountOfCurrentAtBat_Copy > lbl_3_data_21278[0] + lbl_3_data_21278[1]) {
            g_GameLogic._125 = 2;
        }
        break;
    case 2:
        SetGameStatus(GAME_STATUS_DEFAULT);
        break;
    }
}

// .text:0x0013BB30 size:0xC4 mapped:0x8077ABC4
void StarDashPlayInit(void) {
    BallInit();
    StarDashInitAi();
    changeScene(1, 6);
    SetGameStatus(GAME_STATUS_LIVE_BALL);
}

// .text:0x0013B9C4 size:0x16C mapped:0x8077AA58
void fn_3_13B9C4(void) {
    u32 i;

    MinigameLineFxStop();
    MinigameRankPlayers();
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
    ModelClearAllTevHooks();
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
    }
    g_Minigame._1D50 = 30;
    g_Minigame._1D6C = 0;
    for (i = 0; i < 4; i++) {
        MG.objs[i]._3D = 0;
    }
    g_Minigame._CCE[0] = 0;
}

// .text:0x0013B284 size:0x740 mapped:0x8077A318
void StarDashUpdate(void) {
    if (MinigameCheckPause() == 0) {
        if (g_Minigame.turnOverStatus == 0) {
            g_Minigame._17C0++;
        }
        if (g_Minigame._17C4 != 0) {
            g_Minigame._17C4--;
            if (g_Minigame._17C4 < 600 && g_Minigame._17C4 != 0 && g_Minigame._17C4 % 60 == 0) {
                PlayMinigameSE(lbl_3_data_81FC[40]);
            }
        }
        StarDashAiUpdate();
        FieldersUpdateMinigameSlots();
        StarDashAiClearFlags();
        StarDashPlayerCollide();
        StarDashStarsTick();
        StarDashBigObjTick();
        StarDashHazardTick();
        StarDashRaysRotate();
        StarDashBlockStatesUpdate();
        SharedRollStep();
        StarDashClearCentreStars();
        StarDashTimeUpStep();
    }
}

// .text:0x0013AFE4 size:0x2A0 mapped:0x8077A078
void StarDashTimeUpStep(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (g_Minigame._17C4 == 0) {
            g_Minigame.turnOverStatus = 1;
            MinigameQueueBanner(3, 0);
            sndFXStart(0x1BE, lbl_800EFBA4[7], 0x3F);
        }
    } else {
        if (g_Minigame.turnOverStatus == 1) {
            g_Minigame.turnOverStatus = 2;
            g_GameLogic.CountdownUntilFade = lbl_3_data_21B20[0];
            StarDashFxFreeAll();
        }
        if (--g_GameLogic.CountdownUntilFade == 7) {
            changeScene(3, 6);
        }
        if (g_GameLogic.CountdownUntilFade <= 0) {
            StarDashEndRound();
        }
    }
}

// .text:0x0013AE1C size:0x1C8 mapped:0x80779EB0
void StarDashEndRound(void) {
    u32 i;

    MinigameRankPlayers();
    if (g_Minigame.soloMinigameDifficulty <= MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD && g_Minigame.multiPlayerInd == 0) {
        if (g_Minigame.minigameControlStruct._1C[g_Minigame._1908] == 1 &&
            g_Minigame.challenge_minigame_haven_tWonYetIndicator == 0) {
            g_Minigame._1A37 = 1;
        } else {
            g_Minigame._1A37 = 2;
        }
    }
    SetGameStatus(GAME_STATUS_MVP_END_GAME);
    ModelClearAllTevHooks();
    for (i = 0; i < 100; i++) {
        g_Minigame.wallBall_coinsVisibleInd[i] = 0;
    }
    g_Minigame._1D50 = 30;
    g_Minigame._1D6C = 0;
    for (i = 0; i < 4; i++) {
        MG.objs[i]._3D = 0;
    }
    g_Minigame._CCE[0] = 0;
}

// .text:0x0013ADC0 size:0x5C mapped:0x80779E54
void VecReflect(Vec* out, Vec* v, Vec* n) {
    f32 d = v->x * n->x + v->y * n->y + v->z * n->z;

    d *= 2.0f;
    out->x = v->x - d * n->x;
    out->y = v->y - d * n->y;
    out->z = v->z - d * n->z;
}

// .text:0x0013ACB4 size:0x10C mapped:0x80779D48
void StarDashHazardReflect(Unk3520Line* line) {
    Vec n;
    Vec d;
    Vec r;

    n.x = -line->dir.z;
    n.y = 0.0f;
    n.z = line->dir.x;
    d.x = line->pos.x - g_Minigame._6F4;
    d.y = 0.0f;
    d.z = line->pos.z - g_Minigame._6FC;
    if (d.x * n.x + d.z * n.z > 0.0f) {
        n.x *= -1.0f;
        n.z *= -1.0f;
    }
    VecReflect(&r, &d, &n);
    g_Minigame._6F4 = line->pos.x + r.x;
    g_Minigame._6FC = line->pos.z + r.z;
    d.x = line->pos.x - g_Minigame._70C;
    d.z = line->pos.z - g_Minigame._714;
    n.x *= -1.0f;
    n.z *= -1.0f;
    VecReflect(&r, &d, &n);
    g_Minigame._70C = line->pos.x + r.x;
    g_Minigame._714 = line->pos.z + r.z;
    g_Minigame._700 = 0.5f * (g_Minigame._70C + g_Minigame._6F4);
    g_Minigame._708 = 0.5f * (g_Minigame._714 + g_Minigame._6FC);
}

// .text:0x0013AA78 size:0x23C mapped:0x80779B0C
void StarDashHazardTick(void) {
    if (g_Minigame._72A != 0) {
        StarDashHazardUpdate();
    } else {
        StarDashHazardTrySpawn();
    }
    if (g_Minigame._1D6D >= 0) {
        if (--g_Minigame._1D56 < 0 || g_Minigame.turnOverStatus != 0) {
            StarDashFxStop(g_Minigame._1D6D);
            ModelSlotClearTevHook(g_Minigame._1D6D);
            g_Minigame._1D6D = -1;
        }
    }
}

// .text:0x0013A89C size:0x1DC mapped:0x80779930
void StarDashHazardTrySpawn(void) {
    if (g_Minigame.turnOverStatus == 0) {
        if (--g_Minigame._1D52 <= 0) {
            g_Minigame._6E8 = lbl_3_data_219AC.x;
            g_Minigame._6EC = lbl_3_data_219AC.y;
            g_Minigame._6F0 = lbl_3_data_219AC.z;
            g_Minigame._72B = 0;
            fn_3_13A724();
            g_Minigame._72A = 1;
            g_Minigame._724 = 0;
            g_Minigame._1D52 = lbl_3_data_21A30[2];
            StarDashFxStart(4);
            PlayMinigameSE_30B();
        }
    }
}

// .text:0x0013A724 size:0x178 mapped:0x807797B8
void fn_3_13A724(void) {
    f32 speed;
    Vec d;
    f32 dist;

    g_Minigame._6F4 = g_Minigame._6E8;
    g_Minigame._6F8 = g_Minigame._6EC;
    g_Minigame._6FC = g_Minigame._6F0;
    g_Minigame._728 = RandomInt_Game_Range(lbl_3_data_21A30[3], lbl_3_data_21A30[4]);
    speed = RandomF32_Game_Range(lbl_3_data_21A14[0], lbl_3_data_21A14[1]);
    d.x = lbl_3_data_219AC.x - g_Minigame._6E8;
    d.y = lbl_3_data_219AC.y - g_Minigame._6EC;
    d.z = lbl_3_data_219AC.z - g_Minigame._6F0;
    dist = dolsqrtf2(d.x * d.x + d.z * d.z);
    getComponentsFromSAng(random_fn_3_9EE24(0x1000), &d.x, &d.z);
    g_Minigame._70C = d.x * speed + g_Minigame._6F4;
    g_Minigame._714 = d.z * speed + g_Minigame._6FC;
    g_Minigame._710 = lbl_3_data_21A14[4];
    g_Minigame._700 = 0.5f * (g_Minigame._6F4 + g_Minigame._70C);
    g_Minigame._708 = 0.5f * (g_Minigame._6FC + g_Minigame._714);
    g_Minigame._704 = g_Minigame._6F8 + RandomF32_Game_Range(lbl_3_data_21A14[2], lbl_3_data_21A14[3]);
    g_Minigame._726 = 0;
}

// .text:0x0013A0AC size:0x678 mapped:0x80779140
void StarDashHazardUpdate(void) {
    VecSrcDst seg;
    union {
        CollisionStruct hit;
        Unk3520Line line;
    } col;
    f32 t;
    f32 best;
    f32 dx;
    f32 dz;
    f32 xx;
    f32 zz;
    f32 dist;
    u32 type;
    int i;
    int who;
    Unk3520Fielder* fielder;

    g_Minigame._724++;
    g_Minigame._726++;
    if (g_Minigame.turnOverStatus != 0) {
        g_Minigame._72A = 0;
        return;
    }
    if (g_Minigame._724 > lbl_3_data_21A30[0]) {
        g_Minigame._72A = 0;
        StarDashFxStop(4);
        return;
    }
    t = (f32)g_Minigame._726 / (f32)g_Minigame._728;
    seg.src.x = g_Minigame._6E8;
    seg.src.y = -(lbl_3_data_21A14[2] / 2);
    seg.src.z = g_Minigame._6F0;
    fn_3_28E4((Vec*)&g_Minigame._6E8, (Vec*)&g_Minigame._6F4, 3, t);
    seg.dst.x = g_Minigame._6E8;
    seg.dst.y = -(lbl_3_data_21A14[2] / 2);
    seg.dst.z = g_Minigame._6F0;
    type = checkCollision(&seg, &col.hit, 0, FALSE);
    if (type == 5) {
        StarDashHazardReflect(&col.line);
        g_Minigame._6E8 = col.line.pos.x;
#ifdef __MWERKS__
        // The GameCube stack places seg immediately after col. Accessing
        // src.z relative to col keeps this load after the reflection.
        g_Minigame._6F0 = ((VecSrcDst*)((u32)&col + sizeof(col)))->src.z;
#else
        g_Minigame._6F0 = seg.src.z;
#endif
    }
    if (g_Minigame._6EC <= lbl_3_data_21A14[4]) {
        g_Minigame._6EC = lbl_3_data_21A14[4];
        g_Minigame._72B++;
        fn_3_13A724();
    }
    best = 999.9f;
    for (i = 0, who = -1; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->_16C + fielder->_00C < g_Minigame._6EC - lbl_3_data_21A14[5]) {
            continue;
        }
        dx = g_Minigame._6E8 - fielder->pos.x;
        dz = g_Minigame._6F0 - fielder->pos.z;
        xx = dx * dx;
        zz = dz * dz;
        dist = dolsqrtf2(xx + zz);
        if (dist < lbl_3_data_21A14[5] + lbl_3_data_47BC[fielder->_1C9] && dist < best) {
            best = dist;
            who = i;
        }
    }
    if (who >= 0) {
        g_Minigame.miniGameCurrentPoints[who] += lbl_3_data_21A30[5];
        g_Minigame._72A = 0;
        g_Minigame._1D6D = who;
        g_Minigame._1D56 = lbl_3_data_21A30[1];
        StarDashFxStop(4);
        if (g_Minigame.playerIDWithPowerup[0] == who) {
            ModelSlotClearTevHook(who);
            if (g_Minigame.starDashRelated_0_5Or1_5 == &lbl_3_data_21AF8[5]) {
                g_Minigame.playerIDWithPowerup[0] = -1;
            }
        }
        StarDashFxStart(who);
        ModelSlotSetTevHook(who, StarDashHazardTevHook);
        if (!g_d_GameSettings.exhibitionMatchInd && who == lbl_3_common_bss_37400._40) {
            StarMissionCheckEvent(3, 0, 0);
        }
    }
}

// .text:0x0013A048 size:0x64 mapped:0x807790DC
void StarDashStealStars(s32 to, s32 from) {
    s16* points = g_Minigame.miniGameCurrentPoints;

    if (points[from] < lbl_3_data_21A04[7]) {
        points[to] += points[from];
        points[from] = 0;
    } else {
        points[to] += lbl_3_data_21A04[7];
        points[from] -= lbl_3_data_21A04[7];
    }
}

// .text:0x00139F84 size:0xC4 mapped:0x80779018
void StarDashStarsTick(void) {
    StarDashSpawnStars();
    StarDashStarsUpdate();
    StarDashDroppedStarsUpdate();
}

// .text:0x00139CA0 size:0x2E4 mapped:0x80778D34
void StarDashSpawnStars(void) {
    Unk3520Bag* bag = NULL;
    int i;
    u8 filling = FALSE;
    int count;
    int left;
    int angle;
    f32 speed;
    f32 scale;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    if (--g_Minigame._1D50 > 0) {
        return;
    }
    count = lbl_3_data_21A04[2];
    if (g_Minigame._1D54 % lbl_3_data_21A04[6] == 0 && 100 - g_Minigame._1D6C >= 10 && MG.bag.active == 0) {
        bag = &MG.bag;
        bag->active = TRUE;
        count = 10;
        filling = TRUE;
    }
    angle = random_fn_3_9EE24(0x1000);
    speed = RandomF32_Game_Range(lbl_3_data_219B8[2], lbl_3_data_219B8[3]);
    for (i = 0; i < 100; i++) {
        if (filling) {
            if (count != 0) {
                if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
                    g_Minigame.wallBall_coinsVisibleInd[i] = 2;
                    g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
                    g_Minigame._1D6C++;
                    bag->coins[count - 1] = i;
                    count--;
                }
            } else {
                bag->pos.x = lbl_3_data_219AC.x;
                bag->pos.y = lbl_3_data_219AC.y;
                bag->pos.z = lbl_3_data_219AC.z;
                getComponentsFromSAng(angle + (random_fn_3_9EE24(lbl_3_data_21A04[4] * 2) - lbl_3_data_21A04[4]), &bag->vel.x,
                                      &bag->vel.z);
                scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8[4], lbl_3_data_219B8[4]);
                bag->vel.x *= scale;
                bag->vel.z *= scale;
                bag->vel.y = RandomF32_Game_Range(lbl_3_data_219B8[5], lbl_3_data_219B8[6]);
                break;
            }
        } else if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
            g_Minigame.wallBall_coinCoordinates[i].x = lbl_3_data_219AC.x;
            g_Minigame.wallBall_coinCoordinates[i].y = lbl_3_data_219AC.y;
            g_Minigame.wallBall_coinCoordinates[i].z = lbl_3_data_219AC.z;
            getComponentsFromSAng(angle + (random_fn_3_9EE24(lbl_3_data_21A04[4] * 2) - lbl_3_data_21A04[4]),
                                  &g_Minigame.wallBall_coinVelocity[i].x, &g_Minigame.wallBall_coinVelocity[i].z);
            scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8[4], lbl_3_data_219B8[4]);
            g_Minigame.wallBall_coinVelocity[i].x *= scale;
            g_Minigame.wallBall_coinVelocity[i].z *= scale;
            g_Minigame.wallBall_coinVelocity[i].y = RandomF32_Game_Range(lbl_3_data_219B8[0], lbl_3_data_219B8[1]);
            g_Minigame.wallBall_coinsVisibleInd[i] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
            g_Minigame._1D6C++;
            g_Minigame._1D54++;
            left = --count;
            if (left <= 0) {
                PlayMinigameSE(0x2E8);
                break;
            }
        }
    }
    g_Minigame._1D50 = RandomInt_Game_Range(lbl_3_data_21A04[0], lbl_3_data_21A04[1]);
}

// .text:0x00139808 size:0x498 mapped:0x8077889C
void StarDashStarsUpdate(void) {
    int i;
    int j;
    int who;
    VecSrcDst seg;
    CollisionStruct col;
    u32 type;
    f32 best;
    f32 reach;
    f32 dx;
    f32 dz;
    f32 dist;
    Unk3520Fielder* fielder;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] != 1) {
            continue;
        }
        g_Minigame.wallBall_coinsVisibleFrameCounter[i]++;
        if (g_Minigame.wallBall_coinsVisibleFrameCounter[i] > lbl_3_data_21A04[3]) {
            g_Minigame.wallBall_coinsVisibleInd[i] = 0;
            g_Minigame._1D6C--;
            continue;
        }
        seg.src.x = g_Minigame.wallBall_coinCoordinates[i].x;
        seg.src.y = -g_Minigame.wallBall_coinCoordinates[i].y;
        seg.src.z = g_Minigame.wallBall_coinCoordinates[i].z;
        g_Minigame.wallBall_coinVelocity[i].y += lbl_3_data_219B8[11];
        g_Minigame.wallBall_coinCoordinates[i].x += g_Minigame.wallBall_coinVelocity[i].x;
        g_Minigame.wallBall_coinCoordinates[i].y += g_Minigame.wallBall_coinVelocity[i].y;
        g_Minigame.wallBall_coinCoordinates[i].z += g_Minigame.wallBall_coinVelocity[i].z;
        if (g_Minigame.wallBall_coinCoordinates[i].y < lbl_3_data_219B8[14]) {
            g_Minigame.wallBall_coinCoordinates[i].y = lbl_3_data_219B8[14];
            g_Minigame.wallBall_coinVelocity[i].y *= -lbl_3_data_219B8[12];
            g_Minigame.wallBall_coinVelocity[i].x *= lbl_3_data_219B8[13];
            g_Minigame.wallBall_coinVelocity[i].z *= lbl_3_data_219B8[13];
        }
        seg.dst.x = g_Minigame.wallBall_coinCoordinates[i].x;
        seg.dst.y = -g_Minigame.wallBall_coinCoordinates[i].y;
        seg.dst.z = g_Minigame.wallBall_coinCoordinates[i].z;
        type = checkCollision(&seg, &col, 0, FALSE);
        if (type == 5) {
            col.normal.y *= -1.0f;
            VecReflect(&MG.coinVel[i], &MG.coinVel[i], &col.normal);
            g_Minigame.wallBall_coinCoordinates[i].x = col.position.x;
            g_Minigame.wallBall_coinCoordinates[i].y = -col.position.y;
            g_Minigame.wallBall_coinCoordinates[i].z = col.position.z;
        }
        seg.dst.x = g_Minigame.wallBall_coinCoordinates[i].x;
        seg.dst.y = -g_Minigame.wallBall_coinCoordinates[i].y;
        seg.dst.z = g_Minigame.wallBall_coinCoordinates[i].z;
        if (StarDashSegmentVsBlocks(&seg, &MG.coinVel[i], (VecSrcDst*)&col, lbl_3_data_219B8[15])) {
            g_Minigame.wallBall_coinCoordinates[i].x = col.position.x;
            g_Minigame.wallBall_coinCoordinates[i].y = col.position.y;
            g_Minigame.wallBall_coinCoordinates[i].z = col.position.z;
            memcpy(&g_Minigame.wallBall_coinVelocity[i], &col.normal, sizeof(Vec));
            seg.dst.x = g_Minigame.wallBall_coinCoordinates[i].x;
            seg.dst.y = -g_Minigame.wallBall_coinCoordinates[i].y;
            seg.dst.z = g_Minigame.wallBall_coinCoordinates[i].z;
            type = checkCollision(&seg, &col, 0, FALSE);
            if (type == 5) {
                col.normal.y *= -1.0f;
                VecReflect(&MG.coinVel[i], &MG.coinVel[i], &col.normal);
                g_Minigame.wallBall_coinCoordinates[i].x = col.position.x;
                g_Minigame.wallBall_coinCoordinates[i].y = -col.position.y;
                g_Minigame.wallBall_coinCoordinates[i].z = col.position.z;
            }
        }
        if (g_Minigame.turnOverStatus != 0) {
            continue;
        }
        best = 99999.9f;
        for (j = 0, who = -1; j < 4; j++) {
            if (g_Minigame.minigameFielderIndex[j] < 0) {
                continue;
            }
            if (g_Minigame.starDashStunType[j] != 0 && g_Minigame.starDashStunType[j] != 3) {
                continue;
            }
            fielder = &g_Fielders[g_Minigame.minigameFielderIndex[j]];
            if (fielder->_203 != 0 && fielder->_204 > 3) {
                continue;
            }
            if (fielder->_16C + fielder->_00C < g_Minigame.wallBall_coinCoordinates[i].y) {
                continue;
            }
            reach = lbl_3_data_219B8[15] + lbl_3_data_47BC[fielder->_1C9];
            dx = fielder->pos.x - g_Minigame.wallBall_coinCoordinates[i].x;
            dz = fielder->pos.z - g_Minigame.wallBall_coinCoordinates[i].z;
            reach *= reach;
            dist = dx * dx + dz * dz;
            if (dist < reach && dist < best) {
                best = dist;
                who = j;
            }
        }
        if (who >= 0) {
            g_Minigame.miniGameCurrentPoints[who] += lbl_3_data_21A04[5];
            g_Minigame.wallBall_coinsVisibleInd[i] = 3;
            g_Minigame.wallBall_coinVelocity[i].z = 0.0f;
            g_Minigame.wallBall_coinVelocity[i].x = 0.0f;
            g_Minigame.wallBall_coinVelocity[i].y = RandomF32_Game_Range(lbl_3_data_219B8[0], lbl_3_data_219B8[1]);
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
            if (lbl_3_common_bss_34C58._30 == 0) {
                PlayMinigameSE(0x2E9);
                lbl_3_common_bss_34C58._30 = lbl_3_data_88DC[1];
            }
        }
    }
}

// .text:0x0013974C size:0xBC mapped:0x807787E0
void StarDashDroppedStarsUpdate(void) {
    u32 i;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 3) {
            g_Minigame.wallBall_coinsVisibleFrameCounter[i]++;
            PSVECAdd((Vec*)&g_Minigame.wallBall_coinCoordinates[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i],
                     (Vec*)&g_Minigame.wallBall_coinCoordinates[i]);
            g_Minigame.wallBall_coinVelocity[i].y += lbl_3_data_219B8[11];
            if (g_Minigame.wallBall_coinVelocity[i].y < 0.0f) {
                g_Minigame.wallBall_coinsVisibleInd[i] = 0;
                g_Minigame._1D6C--;
            }
        }
    }
}

// .text:0x00139700 size:0x4C mapped:0x80778794
void StarDashBigObjTick(void) {
    if (MG.bag.active != 0) {
        if (g_Minigame.turnOverStatus != 0) {
            MG.bag.active = 0;
        } else {
            StarDashBigObjUpdate();
        }
    }
}

// .text:0x001391C0 size:0x540 mapped:0x80778254
void StarDashBigObjUpdate(void) {
    Unk3520Bag* bag = &MG.bag;
    VecSrcDst seg;
    CollisionStruct col;
    u32 type;
    int i;
    int who;
    int spread;
    int angle;
    s32 coin;
    f32 reach;
    f32 dx;
    f32 best;
    f32 dz;
    f32 dist;
    f32 speed;
    f32 scale;
    Unk3520Fielder* fielder;

    seg.src.x = bag->pos.x;
    seg.src.y = -bag->pos.y;
    seg.src.z = bag->pos.z;
    bag->vel.y += lbl_3_data_219B8[11];
    bag->pos.x = bag->vel.x + bag->pos.x;
    bag->pos.y = bag->vel.y + bag->pos.y;
    bag->pos.z = bag->vel.z + bag->pos.z;
    seg.dst.x = bag->pos.x;
    seg.dst.y = -bag->pos.y;
    seg.dst.z = bag->pos.z;
    type = checkCollision(&seg, &col, 0, FALSE);
    if (type == 5) {
        col.normal.y *= -1.0f;
        VecReflect(&bag->vel, &bag->vel, &col.normal);
        bag->pos.x = col.position.x;
        bag->pos.y = -col.position.y;
        bag->pos.z = col.position.z;
    }
    seg.dst.x = bag->pos.x;
    seg.dst.y = -bag->pos.y;
    seg.dst.z = bag->pos.z;
    if (StarDashSegmentVsBlocks(&seg, &bag->vel, (VecSrcDst*)&col, lbl_3_data_219B8[15])) {
        bag->pos.x = col.position.x;
        bag->pos.y = col.position.y;
        bag->pos.z = col.position.z;
        memcpy(&bag->vel, &col.normal, sizeof(Vec));
        seg.dst.x = bag->pos.x;
        seg.dst.y = -bag->pos.y;
        seg.dst.z = bag->pos.z;
        type = checkCollision(&seg, &col, 0, FALSE);
        if (type == 5) {
            col.normal.y *= -1.0f;
            VecReflect(&bag->vel, &bag->vel, &col.normal);
            bag->pos.x = col.position.x;
            bag->pos.y = -col.position.y;
            bag->pos.z = col.position.z;
        }
    }
    if (bag->pos.y < lbl_3_data_219B8[14]) {
        for (i = 0; i < 10; i++) {
            coin = bag->coins[i];
            g_Minigame.wallBall_coinCoordinates[coin].x = bag->pos.x;
            g_Minigame.wallBall_coinCoordinates[coin].y = bag->pos.y;
            g_Minigame.wallBall_coinCoordinates[coin].z = bag->pos.z;
            angle = random_fn_3_9EE24(0x1000);
            spread = random_fn_3_9EE24(lbl_3_data_21A04[4] * 2) - lbl_3_data_21A04[4];
            getComponentsFromSAng(angle + spread, &g_Minigame.wallBall_coinVelocity[coin].x, &g_Minigame.wallBall_coinVelocity[coin].z);
            scale = RandomF32_Game_Range(-lbl_3_data_219B8[9], lbl_3_data_219B8[10]);
            g_Minigame.wallBall_coinVelocity[coin].x *= scale;
            g_Minigame.wallBall_coinVelocity[coin].z *= scale;
            g_Minigame.wallBall_coinVelocity[coin].y = RandomF32_Game_Range(lbl_3_data_219B8[7], lbl_3_data_219B8[8]);
            g_Minigame.wallBall_coinsVisibleInd[coin] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[coin] = 0;
        }
        bag->active = FALSE;
        return;
    }
    best = 99999.9f;
    for (i = 0, who = -1; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->_203 != 0 && fielder->_204 > 3) {
            continue;
        }
        if (fielder->_16C + fielder->_00C < bag->pos.y) {
            continue;
        }
        reach = lbl_3_data_219B8[15] + lbl_3_data_47BC[fielder->_1C9];
        dz = fielder->pos.z - bag->pos.z;
        dx = fielder->pos.x - bag->pos.x;
        reach *= reach;
        dist = dx * dx + dz * dz;
        if (dist < reach && dist < best) {
            best = dist;
            who = i;
        }
    }
    if (who >= 0) {
        g_Minigame.miniGameCurrentPoints[who] += lbl_3_data_21A04[5] * 10;
        for (i = 0; i < 10; i++) {
            coin = bag->coins[i];
            g_Minigame.wallBall_coinCoordinates[coin].x = bag->pos.x;
            g_Minigame.wallBall_coinCoordinates[coin].y = bag->pos.y;
            g_Minigame.wallBall_coinCoordinates[coin].z = bag->pos.z;
            angle = random_fn_3_9EE24(0x1000);
            speed = RandomF32_Game_Range(lbl_3_data_219B8[2], lbl_3_data_219B8[3]);
            g_Minigame.wallBall_coinsVisibleInd[coin] = 3;
            getComponentsFromSAng(angle, &g_Minigame.wallBall_coinVelocity[coin].x, &g_Minigame.wallBall_coinVelocity[coin].z);
            scale = speed + RandomF32_Game_Range(-lbl_3_data_219B8[4], lbl_3_data_219B8[4]);
            g_Minigame.wallBall_coinVelocity[coin].x *= scale;
            g_Minigame.wallBall_coinVelocity[coin].z *= scale;
            g_Minigame.wallBall_coinVelocity[coin].y = RandomF32_Game_Range(lbl_3_data_219B8[0], lbl_3_data_219B8[1]);
            g_Minigame.wallBall_coinsVisibleFrameCounter[coin] = 0;
        }
        PlayMinigameSE(0x30A);
        lbl_3_common_bss_34C58._30 = lbl_3_data_88DC[1];
        bag->active = FALSE;
    }
}

// .text:0x00138AA4 size:0x71C mapped:0x80777B38
void StarDashBlockStatesUpdate(void) {
    u32 i;

    if (g_Minigame.turnOverStatus != 0) {
        return;
    }
    for (i = 0; i < lbl_3_bss_B780; i++) {
        if (i >= 4) {
            break;
        }
        switch (g_Minigame.starDashObjs[i]._3D) {
        case 0:
            StarDashBlockWaitStep(&g_Minigame.starDashObjs[i]);
            break;
        case 1:
            fn_3_1382E0(&g_Minigame.starDashObjs[i]);
            break;
        case 2:
            StarDashBlockDropStep(&g_Minigame.starDashObjs[i]);
            break;
        case 3:
            fn_3_137F14(&g_Minigame.starDashObjs[i]);
            break;
        case 4:
            fn_3_137DE4(&g_Minigame.starDashObjs[i]);
            break;
        case 5:
            fn_3_137CF8(&g_Minigame.starDashObjs[i]);
            break;
        }
    }
}

// .text:0x001384B4 size:0x5F0 mapped:0x80777548
void StarDashBlockAimAtStars(Unk3520Obj* obj) {
    s32 coins[100];
    Vec center = { 0.0f, 0.0f, 20.0f };
    Vec d;
    Vec dn;
    Vec v;
    Vec forward = { 1.0f, 0.0f, 0.0f };
    VecXZ proj;
    VecXZ dir;
    u32 n;
    u32 i;
    f32 sumX;
    f32 sumZ;
    f32 avgX;
    f32 avgZ;
    f32 sdX;
    f32 sdZ;
    f32 angle;
    f32 len;
    f32 dot;
    f32 ex;
    f32 ez;
    f32 fx;
    f32 fz;

    sumX = sumZ = 0.0f;
    n = 0;
    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1) {
            d.x = g_Minigame.wallBall_coinCoordinates[i].x - center.x;
            d.y = 0.0f;
            d.z = g_Minigame.wallBall_coinCoordinates[i].z - center.z;
            PSVECNormalize(&d, &dn);
            angle = 57.29578f * (f32)acos(PSVECDotProduct(&forward, &dn));
            if (dn.z < 0.0f) {
                angle = 360.0f - angle;
            }
            if (angle >= obj->_30 && angle <= obj->_34) {
                coins[n] = i;
                n++;
                sumX += d.x;
                sumZ += d.z;
            }
        }
    }
    if (n != 0) {
        avgX = sumX / n;
        avgZ = sumZ / n;
        sumX = sumZ = 0.0f;
        for (i = 0; i < n; i++) {
            d.x = g_Minigame.wallBall_coinCoordinates[coins[i]].x - center.x;
            d.z = g_Minigame.wallBall_coinCoordinates[coins[i]].z - center.z;
            sumX += pow(d.x - avgX, 2.0);
            sumZ += pow(d.z - avgZ, 2.0);
        }
        sdX = sqrt(sumX / n);
        sdZ = sqrt(sumZ / n);
        v.x = v.y = v.z = 0.0f;
        if (sdX > 7.0f) {
            v.x = avgX + sdX * (fabs(avgX) / avgX);
        } else {
            v.x = avgX;
        }
        if (sdZ > 6.25f) {
            v.z = avgZ + sdZ * (fabs(avgZ) / avgZ);
        } else {
            v.z = avgZ;
        }
        len = sqrt(pow(v.x, 2.0) + pow(v.z, 2.0));
        if (len < 5.0f) {
            PSVECNormalize(&v, &v);
            v.x *= 5.0f;
            v.z *= 5.0f;
        } else if (len > 15.0f) {
            PSVECNormalize(&v, &v);
            v.x *= 15.0f;
            v.z *= 15.0f;
        }
    } else {
        angle = 0.017453292f * (obj->_30 + (obj->_34 - obj->_30) * (rand() / 32767.0f));
        v.x = cos(angle);
        v.z = sin(angle);
        v.y = 0.0f;
        PSVECNormalize(&v, &v);
        PSVECScale(&v, 10.0f * (rand() / 32767.0f) + 5.0f, &v);
    }
    dir.x = cos(0.017453292f * obj->_34);
    dir.z = sin(0.017453292f * obj->_34);
    dot = v.x * dir.x + v.z * dir.z;
    proj.x = dir.x * dot;
    proj.z = dir.z * dot;
    ex = v.x - proj.x;
    ez = v.z - proj.z;
    fx = 3.5 * (fabs(ex) / ex);
    fz = 3.125 * (fabs(ez) / ez);
    if (fabs(ex) < fabs(fx)) {
        v.x = proj.x + fx;
    }
    if (fabs(ez) < fabs(fz)) {
        v.z = proj.z + fz;
    }
    obj->_0.x = v.x + center.x;
    obj->_0.y = lbl_3_data_21A64[0];
    obj->_0.z = v.z + center.z;
    memset(&obj->_18, 0, sizeof(Vec));
    memset(&obj->_24, 0, sizeof(Vec));
    obj->_3A = 0;
    obj->_3D = 1;
}

// .text:0x00138448 size:0x6C mapped:0x807774DC
void StarDashBlockWaitStep(Unk3520Obj* obj) {
    if (g_Minigame._72A == 0) {
        if (obj->_3A < 0x7FFE) {
            obj->_3A++;
        } else {
            obj->_3A = 0x7FFF;
        }
        if (obj->_3A >= obj->_38) {
            obj->_3E = 0;
            StarDashBlockAimAtStars(obj);
        }
    }
}

// .text:0x001382E0 size:0x168 mapped:0x80777374
void fn_3_1382E0(Unk3520Obj* obj) {
    u32 t;
    u32 minutes;

    t = minutes = g_Minigame._17C0 / 60 / 20;

    if (g_Minigame._72A != 0) {
        Unk3520Obj_SetDelay(obj, minutes);
    } else {
        if (obj->_3A < 0x7FFE) {
            obj->_3A++;
        } else {
            obj->_3A = 0x7FFF;
        }
        if (t > 3) {
            t = 3;
        }
        if (obj->_3A / 60 >= lbl_3_data_21AD0[lbl_3_bss_B781][t]) {
            obj->_C.x = obj->_C.z = 0.0f;
            obj->_C.y = -lbl_3_data_21A64[1];
            obj->_3D = 2;
            obj->_3A = 0;
        }
    }
}

// .text:0x0013802C size:0x2B4 mapped:0x807770C0
void StarDashBlockDropStep(Unk3520Obj* obj) {
    if (g_Minigame._72A != 0) {
        obj->_C.y = lbl_3_data_21A64[5];
        obj->_3D = 5;
        obj->_3A = 0;
        return;
    }
    PSVECAdd(&obj->_0, &obj->_C, &obj->_0);
    if (StarDashBlockHitPlayers(obj)) {
        g_Minigame._1D78[obj->_3C] = 0;
        PlayMinigameSE(0x30D);
    } else if (obj->_0.y <= 0.0f) {
        obj->_0.y = 0.0f;
        memset(&obj->_C, 0, sizeof(Vec));
        obj->_3A = 0;
        obj->_3D = 3;
        StarDashCameraShakeStart();
        StarDashBlockPushStars(&obj->_0);
        g_Minigame._1D78[obj->_3C] = 0;
        PlayMinigameSE(0x2F7);
    }
}

// .text:0x00137F14 size:0x118 mapped:0x80776FA8
void fn_3_137F14(Unk3520Obj* obj) {
    if (g_Minigame._72A != 0) {
        obj->_C.y = lbl_3_data_21A64[5];
        obj->_3D = 5;
        obj->_3A = 0;
    } else {
        if (obj->_3E != 0) {
            obj->_3F++;
            if (obj->_3F >= 10) {
                PlayMinigameSE(0x303);
                obj->_3E = 0;
            }
        }
        if (obj->_3A < 0x7FFE) {
            obj->_3A++;
        } else {
            obj->_3A = 0x7FFF;
        }
        if (!StarDashBlockHitPlayers(obj) && obj->_3A >= lbl_3_data_21A64[6]) {
            obj->_C.y = lbl_3_data_21A64[5];
            obj->_3D = 5;
            obj->_3A = 0;
        }
    }
}

// .text:0x00137DE4 size:0x130 mapped:0x80776E78
void fn_3_137DE4(Unk3520Obj* obj) {
    u32 t;

    PSVECAdd(&obj->_0, &obj->_C, &obj->_0);
    PSVECAdd(&obj->_18, &obj->_24, &obj->_18);
    if (obj->_3A < 0x7FFE) {
        obj->_3A++;
    } else {
        obj->_3A = 0x7FFF;
    }
    if (obj->_3A >= lbl_3_data_21A64[7]) {
        t = g_Minigame._17C0 / 60 / 20;
        if (t > 3) {
            t = 3;
        }
        Unk3520Obj_SetDelay(obj, t);
    }
}

// .text:0x00137CF8 size:0xEC mapped:0x80776D8C
void fn_3_137CF8(Unk3520Obj* obj) {
    u32 t;

    PSVECAdd(&obj->_0, &obj->_C, &obj->_0);
    if (!StarDashBlockHitPlayers(obj) && obj->_0.y >= lbl_3_data_21A64[0]) {
        t = g_Minigame._17C0 / 60 / 20;
        if (t > 3) {
            t = 3;
        }
        Unk3520Obj_SetDelay(obj, t);
    }
}

// .text:0x00137B10 size:0x1E8 mapped:0x80776BA4
u8 StarDashBlockHitPlayers(Unk3520Obj* obj) {
    int i;
    u8 hit = FALSE;
    Unk3520Fielder* fielder;
    f32 top;
    f32 range;
    f32 dx;
    f32 dz;
    f64 ax;
    f64 az;
    Vec v;

    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        if (obj->_3D != 2 && i != g_Minigame._1D6D) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        top = fielder->_15C + (fielder->_00C + fielder->pos.y);
        range = top < obj->_0.y ? fielder->_16C : 12.0f;
        if (range < fabs(top - obj->_0.y)) {
            continue;
        }
        ax = fabs(obj->_0.x - fielder->pos.x);
        az = fabs(obj->_0.z - fielder->pos.z);
        dx = ax;
        dz = az;
        if (dx <= 3.5f && dz <= 3.125f) {
            if (i == g_Minigame._1D6D) {
                if (!hit) {
                    v.x = fielder->_038;
                    v.z = fielder->_03C;
                    v.y = 0.0f;
                    hit = TRUE;
                    PSVECScale(&v, lbl_3_data_21A64[2], &v);
                    v.y = lbl_3_data_21A64[3];
                    memcpy(&obj->_C, &v, sizeof(Vec));
                    obj->_24.x = lbl_3_data_21A64[4];
                    obj->_3A = 0;
                    obj->_3D = 4;
                }
            } else {
                g_Minigame.starDashStunType[i] = 1;
                g_Minigame._1CB8[i].x = fielder->pos.x - obj->_0.x;
                g_Minigame._1CB8[i].z = fielder->pos.z - obj->_0.z;
                obj->_3E = 1;
                obj->_3F = 0;
            }
        }
    }
    return hit;
}

// .text:0x001379A0 size:0x170 mapped:0x80776A34
u8 StarDashFielderBlockedByObject(int fielderIdx) {
    Unk3520Fielder* fielder = &g_Fielders[fielderIdx];
    u32 player;
    u32 i;
    Unk3520Obj* obj;
    f32 top;
    f32 range;
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;

    for (player = 0; player < 4; player++) {
        if (g_Minigame.minigameFielderIndex[player] == fielderIdx) {
            break;
        }
    }
    if (player == g_Minigame._1D6D) {
        return FALSE;
    }
    for (i = 0; i < lbl_3_bss_B780; i++) {
        obj = &g_Minigame.starDashObjs[i];
        if (obj->_3D != 3 && obj->_3D != 5) {
            continue;
        }
        top = fielder->_15C + (fielder->_00C + fielder->pos.y);
        if (top < obj->_0.y) {
            range = fielder->_16C;
        } else {
            range = 12.0f;
        }
        if (range < fabs(top - obj->_0.y)) {
            continue;
        }
        px = fielder->pos.x + fielder->_030;
        pz = fielder->pos.z + fielder->_034;
        dx = fabs(obj->_0.x - px);
        dz = fabs(obj->_0.z - pz);
        if (dx < 3.5f && dz < 3.125f) {
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x001373E0 size:0x5C0 mapped:0x80776474
u8 StarDashSegmentVsBlocks(VecSrcDst* seg, Vec* vel, VecSrcDst* out, f32 radius) {
    f32 planes[4][3] = { { -1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, -1.0f, 0.0f } };
    Vec d1;
    Vec d3;
    Vec n1;
    Vec hit;
    Vec d2;
    f32 height;
    f32 halfX;
    f32 halfZ;
    f32* plane;
    f32 limit;
    f32 t;
    f32 ratio;
    VecXZ n;
    Unk3520Obj* obj;
    u32 i;
    u8 outside;

    for (i = 0; i < lbl_3_bss_B780; i++) {
        obj = &MG.objs[i];
        height = 2.0f * radius;
        halfX = 3.5f + radius;
        halfZ = 3.125f + radius;
        outside = TRUE;
        if (!(obj->_3D > 1 || obj->_3D == 4)) {
            continue;
        }
        if (obj->_0.y > -seg->dst.y) {
            limit = height;
        } else {
            limit = 12.0f;
        }
        if (limit < fabs(obj->_0.y + seg->dst.y)) {
            continue;
        }
        PSVECSubtract(&seg->dst, &obj->_0, &d1);
        if (fabs(d1.x) > halfX) {
            continue;
        }
        if (fabs(d1.z) > halfZ) {
            continue;
        }
        if (PSVECMag(&d1)) {
            PSVECNormalize(&d1, &n1);
        } else {
            memset(&n1, 0, sizeof(Vec));
        }
        PSVECSubtract(&seg->dst, &seg->src, &d2);
        if (PSVECMag(&d2)) {
            PSVECNormalize(&d2, &d2);
        } else {
            memset(&d2, 0, sizeof(Vec));
        }
        d2.y = 0.0f;
        n1.y = 0.0f;
        if (PSVECDotProduct(&n1, &d2) > 0.0f) {
            continue;
        }
        PSVECSubtract(&seg->src, &obj->_0, &d3);
        if (fabs(d3.x) <= halfX && fabs(d3.z) <= halfZ) {
            PSVECSubtract(&seg->src, &seg->dst, &d2);
            d2.y = 0.0f;
            if (PSVECMag(&d2)) {
                PSVECNormalize(&d2, &d2);
                outside = FALSE;
                seg->dst.x = seg->src.x;
                seg->dst.z = seg->src.z;
                seg->src.x = 7.0f * d2.x + seg->src.x;
                seg->src.z = 6.25f * d2.z + seg->src.z;
            } else {
                n.z = n1.z;
                ratio = n1.z / n1.x;
                n.x = n1.x;
                if (0.8928571343421936 < fabs(ratio)) {
                    n.z = fabs(n.z) / n.z;
                } else if (0.8928571343421936 > fabs(ratio)) {
                    n.x = fabs(n.x) / n.x;
                } else {
                    n.z = fabs(n.z) / n.z;
                    n.x = fabs(n.x) / n.x;
                }
                out->src.x = n.x * halfX + obj->_0.x;
                out->src.y = -seg->src.y;
                out->src.z = n.z * halfZ + obj->_0.z;
                out->dst.x = -1.0f * vel->x;
                out->dst.y = vel->y;
                out->dst.z = -1.0f * vel->z;
                return TRUE;
            }
        }
        PSVECSubtract(&seg->dst, &seg->src, &d2);
        plane = d2.x > 0.0f ? planes[0] : planes[1];
        plane[2] = plane[0] * (halfX * (fabs(plane[0]) / plane[0]) + obj->_0.x);
        t = -((seg->src.x * plane[0] + seg->src.z * plane[1]) - plane[2]) / (d2.x * plane[0] + d2.z * plane[1]);
        hit.x = d2.x * t + seg->src.x;
        hit.y = -seg->src.y;
        hit.z = d2.z * t + seg->src.z;
        if (fabs(hit.z - obj->_0.z) <= halfZ && t >= 0.0f) {
            memcpy(&out->dst, vel, sizeof(Vec));
            out->dst.x *= -1.0f;
        } else {
            plane = d2.z > 0.0f ? planes[3] : planes[2];
            plane[2] = plane[1] * (obj->_0.z + halfZ * fabs(plane[1]) / plane[1]);
            t = -((seg->src.x * plane[0] + seg->src.z * plane[1]) - plane[2]) / (d2.x * plane[0] + d2.z * plane[1]);
            hit.x = d2.x * t + seg->src.x;
            hit.y = -seg->src.y;
            hit.z = d2.z * t + seg->src.z;
            memcpy(&out->dst, vel, sizeof(Vec));
            out->dst.z *= -1.0f;
        }
        if (outside) {
            memcpy(&out->src, &hit, sizeof(Vec));
        } else {
            seg->dst.y *= -1.0f;
            memcpy(&out->src, &seg->dst, sizeof(Vec));
        }
        return TRUE;
    }
    return FALSE;
}

// .text:0x00137224 size:0x1BC mapped:0x807762B8
void StarDashBlockPushStars(Vec* center) {
    u32 i;
    Vec pos;
    Vec d;
    Vec v;
    f32 scale;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] != 1) {
            continue;
        }
        if (g_Minigame.wallBall_coinCoordinates[i].y > lbl_3_data_219B8[14]) {
            continue;
        }
        if (g_Minigame.wallBall_coinVelocity[i].y > 0.05) {
            continue;
        }
        pos.x = g_Minigame.wallBall_coinCoordinates[i].x;
        pos.y = g_Minigame.wallBall_coinCoordinates[i].y;
        pos.z = g_Minigame.wallBall_coinCoordinates[i].z;
        PSVECSubtract(&pos, center, &d);
        scale = (36.0f - PSVECMag(&d)) / 36.0f;
        d.y = 0.0f;
        if (!PSVECMag(&d)) {
            d.z = -1.0f;
        }
        PSVECNormalize(&d, &d);
        v.x = 0.0f;
        v.z = 0.0f;
        v.y = 0.05f * (2.0 * (rand() / 32767.0f - 0.5)) + 0.3f;
        PSVECScale(&v, scale, &v);
        PSVECAdd(&v, (Vec*)&g_Minigame.wallBall_coinVelocity[i], (Vec*)&g_Minigame.wallBall_coinVelocity[i]);
    }
}

// .text:0x001371E8 size:0x3C mapped:0x8077627C
void StarDashCameraShakeStart(void) {
    lbl_3_bss_B702 = lbl_3_data_21AF0[0];
    SetCameraSetupHook(StarDashCameraShakeHook);
}

// .text:0x001370A0 size:0x148 mapped:0x80776134
void StarDashCameraShakeHook(camera_803c639c_s* camera) {
    Vec shake;
    Mtx inv;

    memset(&shake, 0, sizeof(Vec));
    shake.y = lbl_3_data_21AF4 * (2.0 * (rand() / 32767.0f - 0.5));
    PSMTXInverse(camera->view, inv);
    PSMTXMultVecSR(inv, &shake, &shake);
    camera->eye.x += shake.x;
    camera->eye.y += shake.y;
    camera->eye.z += shake.z;
    camera->target.x += shake.x;
    camera->target.y += shake.y;
    camera->target.z += shake.z;
    if (--lbl_3_bss_B702 <= 0) {
        lbl_3_bss_B702 = 0;
        ClearCameraSetupHook();
    }
}

// .text:0x00136EA4 size:0x1FC mapped:0x80775F38
void SharedRollStep(void) {
    if (g_Minigame.turnOverStatus != 0) {
        g_Minigame.playerIDWithPowerup[0] = -1;
        MG.box._1E = 0;
    } else if (MG.box._1E != 0) {
        StarDashRollObjHitCheck(&MG.box);
    } else {
        ObjRollTimerStep(&MG.box);
    }
}

// .text:0x00136CF4 size:0x1B0 mapped:0x80775D88
void ObjRollTimerStep(Unk3520Box* box) {
    s8 chance;
    f32 degrees;
    f32 angle;

    if (g_Minigame.playerIDWithPowerup[0] != -1) {
        if (--g_Minigame._1D58 <= 0) {
            if (g_Minigame._1D6D != g_Minigame.playerIDWithPowerup[0]) {
                ModelSlotClearTevHook(g_Minigame.playerIDWithPowerup[0]);
            }
            g_Minigame.playerIDWithPowerup[0] = -1;
        }
    } else {
        box->_1C--;
        if (box->_1C <= 0) {
            chance = rand() % 100 - lbl_3_data_21B16;
            if (chance < 0) {
                box->_1E = 1;
            } else {
                box->_1E = 2;
            }
            box->pos.x = lbl_3_data_219AC.x;
            box->pos.y = lbl_3_data_219AC.y;
            box->pos.z = lbl_3_data_219AC.z;
            box->vel.y = lbl_3_data_21AF8[0];
            degrees = 360.0f * (rand() / 32767.0f);
            angle = 0.017453292f * degrees;
            box->vel.x = lbl_3_data_21AF8[1] * cosf_kludge(angle);
            box->vel.z = lbl_3_data_21AF8[1] * sinf_kludge(angle);
            box->_1C = lbl_3_data_21B10[1];
        }
    }
}

// .text:0x0013688C size:0x468 mapped:0x80775920
void StarDashRollObjHitCheck(Unk3520Box* box) {
    VecSrcDst seg;
    CollisionStruct col;
    u32 type;
    f32 radius;
    f32 best;
    f32 dx;
    f32 dz;
    f32 dist;
    f32 reach;
    int i;
    int who;
    Unk3520Fielder* fielder;

    seg.src.x = box->pos.x;
    seg.src.y = -box->pos.y;
    seg.src.z = box->pos.z;
    box->vel.y += lbl_3_data_21AF8[2];
    box->pos.x = box->vel.x + box->pos.x;
    box->pos.y = box->vel.y + box->pos.y;
    box->pos.z = box->vel.z + box->pos.z;
    if (box->pos.y < 0.0f) {
        box->pos.y = 0.0f;
        box->vel.y = 0.0f;
    }
    seg.dst.x = box->pos.x;
    seg.dst.y = -box->pos.y;
    seg.dst.z = box->pos.z;
    type = checkCollision(&seg, &col, 0, FALSE);
    if (type == 5) {
        col.normal.y *= -1.0f;
        VecReflect(&box->vel, &box->vel, &col.normal);
        box->pos.x = col.position.x;
        box->pos.y = -col.position.y;
        box->pos.z = col.position.z;
    }
    seg.dst.x = box->pos.x;
    seg.dst.y = -box->pos.y;
    seg.dst.z = box->pos.z;
    if (StarDashSegmentVsBlocks(&seg, &box->vel, (VecSrcDst*)&col, lbl_3_data_21AF8[3])) {
        box->pos.x = col.position.x;
        box->pos.y = col.position.y;
        box->pos.z = col.position.z;
        memcpy(&box->vel, &col.normal, sizeof(Vec));
        seg.dst.x = box->pos.x;
        seg.dst.y = -box->pos.y;
        seg.dst.z = box->pos.z;
        type = checkCollision(&seg, &col, 0, FALSE);
        if (type == 5) {
            col.normal.y *= -1.0f;
            VecReflect(&box->vel, &box->vel, &col.normal);
            box->pos.x = col.position.x;
            box->pos.y = -col.position.y;
            box->pos.z = col.position.z;
        }
    }
    best = 99999.9f;
    radius = lbl_3_data_21AF8[3];
    for (i = 0, who = -1; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        if (g_Minigame.starDashStunType[i] != 0 && g_Minigame.starDashStunType[i] != 3) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->_203 != 0 && fielder->_204 > 3) {
            continue;
        }
        if (fielder->_16C + fielder->_00C < box->pos.y) {
            continue;
        }
        reach = radius + lbl_3_data_47BC[fielder->_1C9];
        dz = fielder->pos.z - box->pos.z;
        dx = fielder->pos.x - box->pos.x;
        reach *= reach;
        dist = dx * dx + dz * dz;
        if (dist < reach && dist < best) {
            best = dist;
            who = i;
        }
    }
    if (who >= 0) {
        g_Minigame.playerIDWithPowerup[0] = who;
        g_Minigame._1D58 = lbl_3_data_21B10[2];
        if (MG.box._1E == 2) {
            if (g_Minigame._1D6D == who) {
                StarDashFxStop(g_Minigame._1D6D);
                ModelSlotClearTevHook(who);
                g_Minigame._1D6D = -1;
            }
            g_Minigame.starDashRelated_0_5Or1_5 = &lbl_3_data_21AF8[5];
            PlayMinigameSE(0x2F5);
            KinokoApplyTevHook(who, 0);
        } else {
            g_Minigame.starDashRelated_0_5Or1_5 = &lbl_3_data_21AF8[4];
            PlayMinigameSE(0x2F6);
            KinokoRibbonsStart(who);
        }
        box->_1E = 0;
        box->_1C = lbl_3_data_21B10[0];
    } else {
        box->_1C--;
        if (box->_1C <= 0) {
            box->_1E = 0;
            box->_1C = lbl_3_data_21B10[0];
        }
    }
}

// .text:0x00136220 size:0x66C mapped:0x807752B4
void StarDashPlayerCollide(void) {
    Unk3520Fielder* fielder;
    int i;
    VecSrcDst seg;
    CollisionStruct col;
    f32 xx;
    f32 zz;
    f32 len;
    f32 dx;
    f32 dz;
    f32 dist;
    u32 type;

    for (i = 0; i < 4; i++) {
        if (g_Minigame.minigameFielderIndex[i] < 0) {
            continue;
        }
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        if (fielder->_20F == 0) {
            if (g_Minigame.starDashStunType[i] == 1) {
                xx = g_Minigame._1CB8[i].x * g_Minigame._1CB8[i].x;
                zz = g_Minigame._1CB8[i].z * g_Minigame._1CB8[i].z;
                len = dolsqrtf2(xx + zz);
                g_Minigame._1CB8[i].x *= lbl_3_data_21B18[0] / len;
                g_Minigame._1CB8[i].z *= lbl_3_data_21B18[0] / len;
                g_Minigame._1CB8[i].y = 0.0f;
                g_Minigame._1D5A[i] = 0;
                g_Minigame.starDashStunType[i] = 2;
                if (g_Minigame.playerIDWithPowerup[0] == i) {
                    ModelSlotClearTevHook(g_Minigame.playerIDWithPowerup[0]);
                    g_Minigame.playerIDWithPowerup[0] = -1;
                }
                StarDashDropStars(i);
                PlayMinigameSE(0x2E7);
                PlayCharVoice(fielder->_17A, 10);
                RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[i], 2);
            } else if (g_Minigame.starDashStunType[i] == 2) {
                g_Minigame._1D5A[i]++;
                len = dolsqrtf2(g_Minigame._1CB8[i].x * g_Minigame._1CB8[i].x + g_Minigame._1CB8[i].z * g_Minigame._1CB8[i].z);
                if (len > 0.0f) {
                    seg.src.x = fielder->pos.x;
                    seg.src.y = -1.0f;
                    seg.src.z = fielder->pos.z;
                    seg.dst.x = 2.0f * g_Minigame._1CB8[i].x + fielder->pos.x;
                    seg.dst.y = -1.0f;
                    seg.dst.z = 2.0f * g_Minigame._1CB8[i].z + fielder->pos.z;
                    type = checkCollision(&seg, &col, 0, FALSE);
                    if (type != 0) {
                        g_Minigame._1CB8[i].x = 0.0f;
                        g_Minigame._1CB8[i].z = 0.0f;
                    }
                    fielder->pos.x += g_Minigame._1CB8[i].x;
                    fielder->pos.y += g_Minigame._1CB8[i].y;
                    fielder->pos.z += g_Minigame._1CB8[i].z;
                    g_Minigame._1CB8[i].x *= lbl_3_data_21B18[1];
                    g_Minigame._1CB8[i].z *= lbl_3_data_21B18[1];
                }
                if (g_Minigame._1D5A[i] > lbl_3_data_21B20[1]) {
                    g_Minigame.starDashStunType[i] = 3;
                    fielder->_030 = 0.0f;
                    fielder->_034 = 0.0f;
                    g_Minigame._1D5A[i] = 0;
                    fielder->_050 = 0.0f;
                }
            } else if (g_Minigame.starDashStunType[i] == 3) {
                g_Minigame._1D5A[i]++;
                if (g_Minigame._1D5A[i] > lbl_3_data_21B20[2]) {
                    g_Minigame.starDashStunType[i] = 0;
                }
            }
        }
        seg.src.x = fielder->pos.x;
        seg.src.y = -1.0f;
        seg.src.z = fielder->pos.z;
        seg.dst.x = fielder->pos.x;
        seg.dst.y = 1.0f;
        seg.dst.z = fielder->pos.z;
        if ((type = checkCollision(&seg, &col, 0, FALSE) & 0x7F) == 2 || type == 3 || type == 7 || type == 8 || type == 5) {
            dx = lbl_3_data_4444[4].x - fielder->pos.x;
            dz = lbl_3_data_4444[4].x - fielder->pos.z;
            dist = dolsqrtf2(dx * dx + dz * dz);
            if (0.0f == dist) {
                fielder->pos.x = lbl_3_data_2198C[i][0];
                fielder->pos.z = lbl_3_data_2198C[i][1];
            } else {
                dx /= dist;
                dz /= dist;
                if (dist < 7.0f) {
                    fielder->pos.x -= 0.2f * dx;
                    fielder->pos.z -= 0.2f * dz;
                } else {
                    fielder->pos.x += 0.2f * dx;
                    fielder->pos.z += 0.2f * dz;
                }
            }
        }
    }
}

// .text:0x001360BC size:0x164 mapped:0x80775150
void StarDashDropStars(int player) {
    Unk3520Fielder* fielder;
    int count;
    int i;
    int n;
    f32 speed;
    s16 angle;

    fielder = &g_Fielders[g_Minigame.minigameFielderIndex[player]];
    g_Minigame._1DF4_u8[player] = 1;
    count = lbl_3_data_21B20[3];
    if (g_Minigame.miniGameCurrentPoints[player] < count) {
        count = g_Minigame.miniGameCurrentPoints[player];
    }
    if (count == 0) {
        return;
    }
    for (i = 0, n = 0; i < 50; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
            g_Minigame.wallBall_coinCoordinates[i].x = fielder->pos.x;
            g_Minigame.wallBall_coinCoordinates[i].y = fielder->pos.y;
            g_Minigame.wallBall_coinCoordinates[i].z = fielder->pos.z;
            g_Minigame.wallBall_coinCoordinates[i].y = fielder->_16C;
            g_Minigame.wallBall_coinVelocity[i].y = lbl_3_data_219B8[18];
            angle = random_fn_3_9EE24(0x1000);
            getComponentsFromSAng(angle, &g_Minigame.wallBall_coinVelocity[i].x, &g_Minigame.wallBall_coinVelocity[i].z);
            speed = RandomF32_Game_Range(lbl_3_data_219B8[16], lbl_3_data_219B8[17]);
            g_Minigame.wallBall_coinVelocity[i].x *= speed;
            g_Minigame.wallBall_coinVelocity[i].z *= speed;
            g_Minigame.wallBall_coinsVisibleInd[i] = 1;
            g_Minigame.wallBall_coinsVisibleFrameCounter[i] = 0;
            g_Minigame._1D6C++;
            n++;
            if (n >= count) {
                break;
            }
        }
    }
    PlayMinigameSE(0x2E8);
    g_Minigame.miniGameCurrentPoints[player] -= count;
}

// .text:0x00136048 size:0x74 mapped:0x807750DC
void StarDashRaysRotate(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        g_Minigame._1D64[i] += lbl_3_data_21A44;
        g_Minigame._1D64[i] = fn_3_9FE6C_normalizeAngle(g_Minigame._1D64[i]);
    }
}

// .text:0x00135FF4 size:0x54 mapped:0x80775088
void StarDashRaysIdleStep(void) {
    u32 frame = lbl_3_data_21A3C[g_Minigame._1D73][0] * 60;

    if (frame == g_Minigame._17C0) {
        g_Minigame._1D72 = 1;
        g_Minigame._1D62 = 0;
        g_Minigame._1D48 = 0.0f;
        g_Minigame._1D73++;
    }
}

// .text:0x00135F4C size:0xA8 mapped:0x80774FE0
void StarDashRaysGrowStep(void) {
    g_Minigame._1D62++;
    g_Minigame._1D48 = (f32)g_Minigame._1D62 / (f32)lbl_3_data_21A60._0;
    StarDashRaysUpdate();
    if (g_Minigame._1D62 >= lbl_3_data_21A60._0) {
        g_Minigame._1D72 = 2;
    }
}

// .text:0x00135E98 size:0xB4 mapped:0x80774F2C
void StarDashRaysShrinkStep(void) {
    g_Minigame._1D62++;
    g_Minigame._1D48 = 1.0f - (f32)g_Minigame._1D62 / (f32)lbl_3_data_21A60._0;
    StarDashRaysUpdate();
    if (g_Minigame._1D62 >= lbl_3_data_21A60._0) {
        g_Minigame._1D72 = 0;
    }
}

// .text:0x00135E38 size:0x60 mapped:0x80774ECC
void StarDashRaysHoldStep(void) {
    u32 frame;

    StarDashRaysUpdate();
    frame = lbl_3_data_21A3C[g_Minigame._1D73 - 1][1] * 60;
    if (frame == g_Minigame._17C0) {
        g_Minigame._1D72 = 3;
        g_Minigame._1D62 = 0;
    }
}

// .text:0x00135C18 size:0x220 mapped:0x80774CAC
void StarDashRaysUpdate(void) {
    f32 inner;
    f32 outer;
    f32 step;
    f32 t;
    f32 x;
    f32 z;
    int i;
    int j;
    int k;

    inner = g_Minigame._1D48 * lbl_3_data_21A54[1] - lbl_3_data_21A54[0];
    step = (lbl_3_data_21A54[1] - lbl_3_data_21A54[0]) / lbl_3_data_21A60._2;
    outer = inner + lbl_3_data_21A54[0];
    for (i = 0, k = 0; i < 4; i++) {
        getComponentsFromSAng(g_Minigame._1D64[i], &x, &z);
        t = inner;
        MG.spokes[i].start.x = x * lbl_3_data_21A54[0] + lbl_3_data_21A48.x;
        MG.spokes[i].start.z = z * lbl_3_data_21A54[0] + lbl_3_data_21A48.z;
        MG.spokes[i].end.x = x * outer + lbl_3_data_21A48.x;
        MG.spokes[i].end.z = z * outer + lbl_3_data_21A48.z;
        x = (MG.spokes[i].end.x - MG.spokes[i].start.x) / inner;
        z = (MG.spokes[i].end.z - MG.spokes[i].start.z) / inner;
        for (j = 0; j < lbl_3_data_21A60._2; j++, k++) {
            MG.pieces[k].pos.x = x * t + MG.spokes[i].start.x;
            MG.pieces[k].pos.z = z * t + MG.spokes[i].start.z;
            if (t < 0.0f) {
                MG.pieces[k]._26 = 0;
            } else {
                t -= step;
                if (MG.pieces[k]._26 != 0) {
                    fn_3_156548(k, MG.pieces[k].pos.x, -MG.pieces[k].pos.y, MG.pieces[k].pos.z);
                } else {
                    MinigameLineFxSetPoint(k, MG.pieces[k].pos.x, -MG.pieces[k].pos.y, MG.pieces[k].pos.z);
                    MG.pieces[k]._26 = 1;
                }
            }
        }
    }
}

// .text:0x00135A64 size:0x1B4 mapped:0x80774AF8
void StarDashSweepHit(void) {
    Unk3520Fielder* fielder;
    int i;
    int j;
    int angle;
    int diff;
    f32 dist;

    if (g_Minigame.turnOverStatus == 0 && !(g_Minigame._1D48 < 0.3f)) {
        for (i = 0; i < 4; i++) {
            if (g_Minigame.minigameFielderIndex[i] < 0) {
                continue;
            }
            if (i == g_Minigame._1D6D) {
                continue;
            }
            if (g_Minigame.starDashStunType[i] != 0) {
                continue;
            }
            fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
            if (fielder->_203 != 0 && fielder->_204 > 3) {
                continue;
            }
            angle = Atan2Angle(fielder->pos.x - lbl_3_data_219AC.x, fielder->pos.z - lbl_3_data_219AC.z);
            for (j = 0; j < 4; j++) {
                diff = AngleDiff(angle, g_Minigame._1D64[j]);
                if (diff > 0x200) {
                    continue;
                }
                dist = DistPointToSegment(&g_Minigame.starDashSpokes[j][0], &g_Minigame.starDashSpokes[j][1], (VecXYZ*)&fielder->pos, NULL);
                if (dist < lbl_3_data_21A54[2] + lbl_3_data_47BC[fielder->_1C9] && dist >= 0.0f) {
                    StarDashDropStars(i);
                    g_Minigame.starDashStunType[i] = 3;
                    g_Minigame._1D5A[i] = 0;
                    FielderStartBobbleSpin(g_Minigame.minigameFielderIndex[i], 2);
                    RumblePlayer(g_Minigame.minigameControlStruct.characterIndex[i], 2);
                    break;
                }
            }
        }
    }
}

// .text:0x00135924 size:0x140 mapped:0x807749B8
void StarDashClearCentreStars(void) {
    u32 i;

    for (i = 0; i < 100; i++) {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1 && g_Minigame.wallBall_coinCoordinates[i].y < 3.0f) {
            StarDashPushOutOfCentre((Vec*)&g_Minigame.wallBall_coinCoordinates[i]);
        }
    }
}

// .text:0x0013583C size:0xE8 mapped:0x807748D0
void StarDashPushOutOfCentre(Vec* pos) {
    Vec center = { 0.0f, 0.0f, 20.0f };
    Vec d;

    if (pos != NULL) {
        PSVECSubtract(pos, &center, &d);
        d.y = 0.0f;
        if (PSVECMag(&d) <= 3.5f) {
            StarDashCentreEdgePoint(pos, &d);
        }
    }
}

// .text:0x001357A4 size:0x98 mapped:0x80774838
void StarDashCentreEdgePoint(Vec* pos, Vec* dir) {
    Vec base = { 0.0f, 0.0f, 20.0f };
    Vec n;

    if (!pos || !dir) {
        return;
    }
    PSVECNormalize(dir, &n);
    PSVECScale(&n, 3.5f, &n);
    pos->x = base.x + n.x;
    pos->z = base.z + n.z;
}

// .text:0x001356F8 size:0xAC mapped:0x8077478C
// The cursor keeps the CPU pointer in r27 here and r25 in the inlined copy in StarDashPlayInit.
void StarDashInitAi(void) {
    struct {
        Unk3520Cpu* cpu;
    } cursor;
    u8 strength;
    u32 i;

    cursor.cpu = MG.ai.cpu;
    memset(g_Minigame._1D7C, 0, 0x78);
    for (i = 0; i < 4; cursor.cpu++, i++) {
        strength = g_Minigame.minigameControlStruct.aIStrength[i];
        cursor.cpu->_4 = -1;
        cursor.cpu->_0 = RandomInt_Game(100) < lbl_3_data_21B88[strength] ? 3.0f : 1.5f;
    }
}

// .text:0x00135698 size:0x60 mapped:0x8077472C
int StarDashAiCompareStars(const void* a, const void* b) {
    if (((Unk3520Coin*)a)->valid != 0 && ((Unk3520Coin*)b)->valid == 0) {
        return -1;
    }
    if (((Unk3520Coin*)a)->valid == 0 && ((Unk3520Coin*)b)->valid != 0) {
        return 1;
    }
    if (((Unk3520Coin*)a)->score < ((Unk3520Coin*)b)->score) {
        return -1;
    }
    return ((Unk3520Coin*)a)->score > ((Unk3520Coin*)b)->score;
}

// .text:0x0013564C size:0x4C mapped:0x807746E0
int StarDashAiQuadrant(f32 x, f32 z) {
    if (x >= 0.0f) {
        if (z >= 0.0f) {
            return 0;
        }
        return 3;
    }
    if (z >= 0.0f) {
        return 1;
    }
    return 2;
}

// .text:0x00135600 size:0x4C mapped:0x80774694
void StarDashAiToLocal(f32* outX, f32* outZ, f32 x, f32 z) {
    Unk3520Ai* ai = &MG.ai;

    x -= lbl_3_data_21A48.x;
    z -= lbl_3_data_21A48.z;
    *outX = x * ai->cos - z * ai->sin;
    *outZ = x * ai->sin + z * ai->cos;
}

// .text:0x00135520 size:0xE0 mapped:0x807745B4
// Written with the else-ifs and gotos, it is long enough by MWCC's measure to stay a
// call in StarDashAiRankStars and StarDashAiUpdate, as in the target.
u32 fn_3_135520(f32 x, f32 z, f32 r) {
    if (x >= 0.0f) {
        if (z >= 0.0f) {
            if (z <= r) {
                return 1;
            } else if (x <= r) {
                return 2;
            }
            goto out;
        } else {
            if (x <= r) {
                return 1;
            } else if (z >= -r) {
                return 2;
            }
            goto out;
        }
    } else {
        if (z >= 0.0f) {
            if (x >= -r) {
                return 1;
            } else if (z <= r) {
                return 2;
            }
            goto out;
        } else {
            if (z >= -r) {
                return 1;
            } else if (x >= -r) {
                return 2;
            }
            goto out;
        }
    }
out:
    return 0;
}

// .text:0x001354BC size:0x64 mapped:0x80774550
BOOL StarDashAiNearBlock(u32 i, f32 x, f32 z) {
    BOOL ret = FALSE;
    f64 az;
    f64 ax;
    f32 dx;
    f32 dz;

    ax = fabs(g_Minigame.starDashObjs[i]._0.x - x);
    az = fabs(g_Minigame.starDashObjs[i]._0.z - z);
    dx = ax;
    dz = az;

    if (dx <= 4.7f && dz <= 4.325f) {
        ret = TRUE;
    }
    return ret;
}

// .text:0x001350BC size:0x400 mapped:0x80774150
Unk3520Coin* StarDashAiRankStars(u32 player, u32 quadrant, u32 count, Unk3520Coin* coins) {
    u32 strength = g_Minigame.minigameControlStruct.aIStrength[player];
    u32 k;
    u32 j;
    u32 i;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    f32 dist;
    Unk3520Fielder* fielder;

    if (count != 0) {
        i = 0;
        do {
            coins[i].valid = TRUE;
            z = g_Minigame.wallBall_coinCoordinates[coins[i].coin].z;
            x = g_Minigame.wallBall_coinCoordinates[coins[i].coin].x;
            dx = x - lbl_3_data_21A48.x;
            dz = z - lbl_3_data_21A48.z;
            if (dx * dx + dz * dz < 20.25f) {
                coins[i].valid = FALSE;
            } else if (player != g_Minigame._1D6D) {
                if (g_Minigame._1D6D >= 0) {
                    fielder = &g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame._1D6D]];
                    dx = x - fielder->pos.x;
                    dz = z - fielder->pos.z;
                    if (dx * dx + dz * dz <= lbl_3_data_21B38[strength] * lbl_3_data_21B38[strength]) {
                        coins[i].valid = FALSE;
                    }
                }
                if (coins[i].valid) {
                    j = 0;
                    do {
                        if (g_Minigame.starDashObjs[j]._3D >= 1 && g_Minigame.starDashObjs[j]._3D <= 3 && StarDashAiNearBlock(j, x, z)) {
                            coins[i].valid = FALSE;
                            break;
                        }
                    } while (++j < lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty]);
                }
                if (coins[i].valid && MG.box._1E == 2) {
                    dx = x - MG.box.pos.x;
                    dz = z - MG.box.pos.z;
                    if (dx * dx + dz * dz <= lbl_3_data_21B58[strength] * lbl_3_data_21B58[strength]) {
                        coins[i].valid = FALSE;
                    }
                }
            }
            dx = g_Minigame.wallBall_coinCoordinates[coins[i].coin].x - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.x;
            dz = g_Minigame.wallBall_coinCoordinates[coins[i].coin].z - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.z;
            coins[i].score = dx * dx + dz * dz;
            for (k = 0; k < g_Minigame.miniGameNumberOfParticipants; k++) {
                if (k == player) {
                    continue;
                }
                dx = g_Minigame.wallBall_coinCoordinates[coins[i].coin].x - g_Fielders[g_Minigame.minigameFielderIndex[k]].pos.x;
                dz = g_Minigame.wallBall_coinCoordinates[coins[i].coin].z - g_Fielders[g_Minigame.minigameFielderIndex[k]].pos.z;
                dist = dx * dx + dz * dz;
                if (dist < 36.0f && dist < coins[i].score) {
                    coins[i].score += 100.0f;
                }
            }
            if (g_Minigame._1D72 != 0 && player != g_Minigame._1D6D) {
                if (coins[i].quadrant == ((quadrant + 1) & 3)) {
                    coins[i].score += 10000.0f;
                } else if (coins[i].quadrant == ((quadrant + 2) & 3)) {
                    coins[i].score += 400.0f;
                }
                if (fn_3_135520(coins[i].x, coins[i].z, 2.0f * lbl_3_data_21A54[2])) {
                    coins[i].valid = FALSE;
                }
            }
        } while (++i < count);
        InsertionSort(StarDashAiCompareStars, coins, coins, sizeof(Unk3520Coin), count);
        return coins;
    }
    return NULL;
}

// .text:0x00134D4C size:0x370 mapped:0x80773DE0
u32 CircleRayIntersect(f32 cx, f32 cz, f32 radius, f32 px, f32 pz, f32 qx, f32 qz) {
    VecXZ d;
    VecXZ u;
    VecXZ n;
    f32 dist;
    f32 len;
    f32 t;
    f32 h;
    f32 dx2;
    f32 dz2;
    f32 ux2;
    f32 uz2;

    d.x = cx - px;
    d.z = cz - pz;
    dx2 = SQ(cx - px);
    dz2 = SQ(d.z);
    dist = dolsqrtf2(dx2 + dz2);
    u.z = qz - pz;
    u.x = qx - px;
    ux2 = SQ(u.x);
    uz2 = SQ(u.z);
    len = dolsqrtf2(ux2 + uz2);
    n.x = u.x / len;
    n.z = u.z / len;
    t = d.x * n.x + d.z * n.z;
    if (dist < radius) {
        return 1;
    }
    if (dist == radius && t > 0.0f) {
        return 2;
    }
    if (t > 0.0f) {
        h = t * t + (radius * radius - dist * dist);
        if (h >= 0.0f && t - dolsqrtf2(h) <= len) {
            return 3;
        }
    }
    return 0;
}

// .text:0x00134C80 size:0xCC mapped:0x80773D14
u32 StarDashAiRayBlocked(u32 player, u32 quadrant, u32 target, f32 x, f32 z) {
    if (g_Minigame._1D72 != 0 && player != g_Minigame._1D6D) {
        if (target == ((quadrant + 1) & 3) || target == ((quadrant + 2) & 3)) {
            return TRUE;
        }
    }
    return !!CircleRayIntersect(lbl_3_data_21A48.x, lbl_3_data_21A48.z, 4.5f, g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.x,
                       g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.z, x, z);
}

// .text:0x0013493C size:0x344 mapped:0x807739D0
int fn_3_13493C(u32 player, f32* x, f32* z, u32 depth) {
    f32 angle;
    f32 x1;
    f32 z1;
    f32 x2;
    f32 z2;
    f32 d1;
    f32 d2;
    f32 dx;
    f32 dz;
    f32 rx;
    f32 rz;

    dx = *x - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.x;
    dz = *z - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.z;
    angle = atan2(dz, dx);
    if (g_Minigame._1D72 != 0 && player != g_Minigame._1D6D) {
        angle += 1.5707964f;
        angle = NormalizeAngleRad(angle);
        *x = 8.0f * cosf_kludge(angle) + lbl_3_data_21A48.x;
        *z = 8.0f * sinf_kludge(angle) + lbl_3_data_21A48.z;
    } else {
        angle -= 1.5707964f;
        angle = NormalizeAngleRad(angle);
        x1 = 8.0f * cosf_kludge(angle) + lbl_3_data_21A48.x;
        z1 = 8.0f * sinf_kludge(angle) + lbl_3_data_21A48.z;
        dx = x1 - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.x;
        dz = z1 - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.z;
        d1 = dz + (dx * dx + dz);
        angle += 3.1415927f;
        angle = NormalizeAngleRad(angle);
        x2 = 8.0f * cosf_kludge(angle) + lbl_3_data_21A48.x;
        z2 = 8.0f * sinf_kludge(angle) + lbl_3_data_21A48.z;
        dx = x2 - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.x;
        dz = z2 - g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.z;
        d2 = dz + (dx * dx + dz);
        if (d1 < d2) {
            *x = x1;
            *z = z1;
        } else {
            *x = x2;
            *z = z2;
        }
    }
    if (depth != 0 && CircleRayIntersect(lbl_3_data_21A48.x, lbl_3_data_21A48.z, 4.5f, g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.x,
                                  g_Fielders[g_Minigame.minigameFielderIndex[player]].pos.z, *x, *z)) {
        fn_3_13493C(player, x, z, depth - 1);
    }
    StarDashAiToLocal(&rx, &rz, *x, *z);
    return StarDashAiQuadrant(rx, rz);
}

// .text:0x00134918 size:0x24 mapped:0x807739AC
int CompareFloat(const void* a, const void* b) {
    if (((Unk3520Target*)a)->dist < ((Unk3520Target*)b)->dist) {
        return -1;
    }
    return ((Unk3520Target*)a)->dist > ((Unk3520Target*)b)->dist;
}

// .text:0x00134908 size:0x10 mapped:0x8077399C
int StarDashAiCompareDist(const void* a, const void* b) {
    return ((Unk3520Target*)b)->points - ((Unk3520Target*)a)->points;
}

// .text:0x00134658 size:0x2B0 mapped:0x807736EC
void StarDashAiNearestPlayers(u32 self, f32* x, f32* z, u32* quadrant) {
    Unk3520Target targets[4];
    Unk3520Target* best = targets;
    u32 i;
    u32 n = 0;
    f32 dx;
    f32 dz;

    i = 0;
    do {
        if (i != self && g_Minigame.starDashStunType[i] == 0 && g_Fielders[g_Minigame.minigameFielderIndex[i]]._20F == 0) {
            dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - g_Fielders[g_Minigame.minigameFielderIndex[self]].pos.x;
            dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - g_Fielders[g_Minigame.minigameFielderIndex[self]].pos.z;
            targets[n].dist = dx * dx + dz * dz;
            targets[n].points = g_Minigame.miniGameCurrentPoints[i];
            targets[n].player = i;
            n++;
        }
    } while (++i < 4);
    if (n == 0) {
        return;
    }
    InsertionSort(CompareFloat, targets, targets, sizeof(Unk3520Target), n);
    i = 0;
    do {
        if (best->dist <= 4.0f && best->points > 0) {
            *x = g_Fielders[g_Minigame.minigameFielderIndex[targets[i].player]].pos.x;
            *z = g_Fielders[g_Minigame.minigameFielderIndex[targets[i].player]].pos.z;
            *quadrant = StarDashAiQuadrant(*x, *z);
            return;
        }
        best++;
    } while (++i < n);
    InsertionSort(StarDashAiCompareDist, targets, targets, sizeof(Unk3520Target), n);
    if (targets[0].points > 0) {
        *x = g_Fielders[g_Minigame.minigameFielderIndex[targets[0].player]].pos.x;
        *z = g_Fielders[g_Minigame.minigameFielderIndex[targets[0].player]].pos.z;
        *quadrant = StarDashAiQuadrant(*x, *z);
    }
}

// .text:0x001345AC size:0xAC mapped:0x80773640
s16 StarDashAiSmoothAngle(s16 angle, s16 target, int speed) {
    s16 step;

    if (angle < 0 || target < 0) {
        return target;
    }
    step = AngleDiffSigned(target, angle) / lbl_3_data_21B8C[speed];
    if (step == 0 || __abs(step) > 1500) {
        return target;
    }
    return fn_3_9FE6C_normalizeAngle(angle + step);
}

// .text:0x001344BC size:0xF0 mapped:0x80773550
BOOL StarDashAiAngleBetween(u32 a, u32 b) {
    f32 ax = g_Fielders[g_Minigame.minigameFielderIndex[a]].pos.x - lbl_3_data_21A48.x;
    f32 az = g_Fielders[g_Minigame.minigameFielderIndex[a]].pos.z - lbl_3_data_21A48.z;
    f32 bx = g_Fielders[g_Minigame.minigameFielderIndex[b]].pos.x - lbl_3_data_21A48.x;
    f32 bz = g_Fielders[g_Minigame.minigameFielderIndex[b]].pos.z - lbl_3_data_21A48.z;
    f32 angA = atan2(az, ax);
    f32 angB = atan2(bz, bx);

    return AngleDiffSigned(radToShortAngle(angA), radToShortAngle(angB)) >= 0;
}

// The angle around the center from player i's fielder, turned by offset
static inline s16 Unk3520_CircleAngle(s32 i, int offset) {
    s16 tangent = radToShortAngle(
        atan2(-(g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - lbl_3_data_21A48.x),
              g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - lbl_3_data_21A48.z));

    return fn_3_9FE6C_normalizeAngle(tangent + offset);
}

// .text:0x0013334C size:0x1170 mapped:0x807723E0
void StarDashAiUpdate(void) {
    Unk3520Ai* ai = &MG.ai;
    Unk3520Coin* coins;
    Unk3520Coin* coin;
    Unk3520Fielder* fielder;
    InputStruct* input;
    sAng* angle;
    u32 count;
    int starQuadrant;
    int bagQuadrant;
    int boxQuadrant;
    int quadrant;
    f32 cosAngle;
    f32 sinAngle;
    VecXZ star;
    Unk3520Ai* rotation;
    f32 tx;
    f32 tz;
    u32 target;
    f32 px;
    f32 pz;
    f32 x;
    f32 z;
    f32 dx;
    f32 dz;
    s16 away;
    s16 tangent;
    int offset;
    u8 strength;
    s8 character;
    s8 i;
    s8 j;

    coins = _OSAllocFromHeap(4, 50 * sizeof(Unk3520Coin));
    i = 0;
    do {
        g_Minigame.fieldingCpuInput[i] = 0;
    } while (++i < 4);

    rotation = &MG.ai;
    ai->sin = sin(-Angle4096ToRad(g_Minigame._1D64[0]));
    cosAngle = cos(-Angle4096ToRad(g_Minigame._1D64[0]));
    ai->cos = cosAngle;
    if (g_Minigame._72A != 0) {
        star.x = g_Minigame._6E8;
        star.z = g_Minigame._6F0;
        star.x -= lbl_3_data_21A48.x;
        star.z -= lbl_3_data_21A48.z;
        sinAngle = rotation->sin;
        x = star.x * cosAngle - star.z * sinAngle;
        star.z = star.x * sinAngle + star.z * cosAngle;
        starQuadrant = StarDashAiQuadrant(x, star.z);
    } else {
        starQuadrant = 4;
    }
    if (MG.bag.active != 0) {
        StarDashAiToLocal(&x, &z, MG.bag.pos.x, MG.bag.pos.z);
        bagQuadrant = StarDashAiQuadrant(x, z);
    } else {
        bagQuadrant = 4;
    }
    if (MG.box._1E == 1) {
        StarDashAiToLocal(&x, &z, MG.box.pos.x, MG.box.pos.z);
        boxQuadrant = StarDashAiQuadrant(x, z);
    } else {
        boxQuadrant = 4;
    }

    count = 0;
    i = 0;
    do {
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 1) {
            coins[count].coin = i;
            StarDashAiToLocal(&coins[count].x, &coins[count].z, g_Minigame.wallBall_coinCoordinates[i].x,
                        g_Minigame.wallBall_coinCoordinates[i].z);
            coins[count].quadrant = StarDashAiQuadrant(coins[count].x, coins[count].z);
            count++;
        }
    } while (++i < 100);

    i = 0;
    do {
        character = g_Minigame.minigameControlStruct.characterIndex[i];
        if (character < 0 || character >= 4 || g_Minigame.minigameControlStruct.cpuControlled[i] == 0) {
            continue;
        }
        g_Minigame.fieldingCpuInput[character] = 1;
        // Addressing the input from its button field keeps the stick-angle
        // pointer separate from the temporary passed to memset on MWCC.
        memset((u8*)&g_Minigame._1D7C[character].buttonInput - OFFSET_OF(InputStruct, buttonInput),
               0, sizeof(InputStruct));
        input = &g_Minigame._1D7C[character];
        input->controlStickAngle = -1;
        angle = &g_Minigame._1D7C[character].controlStickAngle;
        strength = g_Minigame.minigameControlStruct.aIStrength[i];
        fielder = &g_Fielders[g_Minigame.minigameFielderIndex[i]];
        StarDashAiToLocal(&px, &pz, fielder->pos.x, fielder->pos.z);
        quadrant = StarDashAiQuadrant(px, pz);
        switch (ai->cpu[i]._6) {
        case 0:
            if (lbl_803CBBC0 != 0 && g_FieldingLogic._000[i]._08 <= lbl_3_data_21B28[strength] &&
                (g_Minigame._1D72 == 0 || i == g_Minigame._1D6D || fn_3_135520(px, pz, 5.0f) == 0)) {
                g_Minigame._1D7C[character].buttonInput = g_Minigame._1D7C[character].newButtonInput |= 0x200;
            }
            target = 4;
            if (i == g_Minigame._1D6D) {
                StarDashAiNearestPlayers(i, &tx, &tz, &target);
            }
            if (target == 4 && g_Minigame._72A != 0) {
                tx = g_Minigame._6E8;
                tz = g_Minigame._6F0;
                target = starQuadrant;
            }
            if (target == 4 && MG.bag.active != 0) {
                dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - MG.bag.pos.x;
                dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - MG.bag.pos.z;
                if (dx * dx + dz * dz <= lbl_3_data_21B78[strength] * lbl_3_data_21B78[strength]) {
                    j = 0;
                    do {
                        if (g_Minigame.starDashObjs[j]._3D >= 1 && g_Minigame.starDashObjs[j]._3D <= 3 && StarDashAiNearBlock(j, MG.bag.pos.x, MG.bag.pos.z)) {
                            break;
                        }
                    } while (++j < lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty]);
                    if (j >= lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty]) {
                        tx = MG.bag.pos.x;
                        tz = MG.bag.pos.z;
                        target = bagQuadrant;
                    }
                }
            }
            if (target == 4 && MG.box._1E == 1) {
                dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - MG.box.pos.x;
                dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - MG.box.pos.z;
                if (dx * dx + dz * dz <= lbl_3_data_21B68[strength] * lbl_3_data_21B68[strength]) {
                    j = 0;
                    do {
                        if (g_Minigame.starDashObjs[j]._3D >= 1 && g_Minigame.starDashObjs[j]._3D <= 3 && StarDashAiNearBlock(j, MG.box.pos.x, MG.box.pos.z)) {
                            break;
                        }
                    } while (++j < lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty]);
                    if (j >= lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty]) {
                        tx = MG.box.pos.x;
                        tz = MG.box.pos.z;
                        target = boxQuadrant;
                    }
                }
            }
            if (target == 4 && g_Minigame._17C4 != 0) {
                coin = StarDashAiRankStars(i, quadrant, count, coins);
                if (coin != NULL && coin->valid) {
                    tx = g_Minigame.wallBall_coinCoordinates[coin->coin].x;
                    tz = g_Minigame.wallBall_coinCoordinates[coin->coin].z;
                    target = coin->quadrant;
                }
            }
            if (target != 4) {
                if (StarDashAiRayBlocked(i, quadrant, target, tx, tz)) {
                    target = fn_3_13493C(i, &tx, &tz, 2);
                }
                *angle = StarDashAiSmoothAngle(ai->cpu[i]._4,
                    radToShortAngle(atan2(tz - g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z,
                                          tx - g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x)),
                    strength);
            }
            if (g_Minigame._1D6D >= 0 && i != g_Minigame._1D6D) {
                dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame._1D6D]].pos.x;
                dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - g_Fielders[g_Minigame.minigameFielderIndex[g_Minigame._1D6D]].pos.z;
                if (dx * dx + dz * dz <= lbl_3_data_21B38[strength] * lbl_3_data_21B38[strength]) {
                    offset = StarDashAiAngleBetween(g_Minigame._1D6D, i) ? 0 : 0x800;
                    away = radToShortAngle(atan2(dz, dx));
                    tangent = Unk3520_CircleAngle(i, offset);
                    *angle = fn_3_9FE6C_normalizeAngle(radToShortAngle(atan2(dz, dx)) + AngleDiffSigned(tangent, away) / 2);
                }
            }
            if (i != g_Minigame._1D6D) {
                j = 0;
                do {
                    if (g_Minigame.starDashObjs[j]._3D >= 1 && g_Minigame.starDashObjs[j]._3D <= 3) {
                        dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - g_Minigame.starDashObjs[j]._0.x;
                        dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - g_Minigame.starDashObjs[j]._0.z;
                        if (dx * dx + dz * dz <= lbl_3_data_21B48[strength] * lbl_3_data_21B48[strength]) {
                            away = radToShortAngle(atan2(dz, dx));
                            *angle = StarDashAiSmoothAngle(*angle,
                                fn_3_9FE6C_normalizeAngle(*angle + AngleDiffSigned(away, *angle) / 2),
                                strength);
                        }
                    }
                } while (++j < lbl_3_data_21A88[g_Minigame.soloMinigameDifficulty]);
            }
            if (MG.box._1E == 2) {
                dx = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.x - MG.box.pos.x;
                dz = g_Fielders[g_Minigame.minigameFielderIndex[i]].pos.z - MG.box.pos.z;
                if (dx * dx + dz * dz <= lbl_3_data_21B58[strength] * lbl_3_data_21B58[strength]) {
                    away = radToShortAngle(atan2(dz, dx));
                    *angle = StarDashAiSmoothAngle(*angle,
                        fn_3_9FE6C_normalizeAngle(*angle + AngleDiffSigned(away, *angle) / 2),
                        (u32)strength);
                }
            }
            if (g_Minigame._1D72 != 0 && i != g_Minigame._1D6D) {
                if (fn_3_135520(px, pz, 0.20943952f * dolsqrtf2(px * px + pz * pz) + ai->cpu[i]._0) == 1) {
                    ai->cpu[i]._0 = RandomInt_Game(100) < lbl_3_data_21B88[strength] ? 3.0f : 1.5f;
                    *angle = Unk3520_CircleAngle(i, 0);
                    ai->cpu[i]._6 = 1;
                }
            }
            break;
        case 1:
            ai->cpu[i]._7 = 1;
            ai->cpu[i]._6 = 2;
        case 2:
            *angle = Unk3520_CircleAngle(i, 0);
            if (ai->cpu[i]._7-- <= 0) {
                g_Minigame._1D7C[character].buttonInput |= 0x100;
                g_Minigame._1D7C[character].newButtonInput |= 0x100;
                ai->cpu[i]._6 = 3;
            }
            break;
        case 3:
            if (fielder->_203 == 0) {
                ai->cpu[i]._6 = 0;
            }
            break;
        }
        ai->cpu[i]._4 = *angle;
    } while (++i < 4);
    HeapFreeLow(coins);
}

// .text:0x00133320 size:0x2C mapped:0x807723B4
void StarDashAiClearFlags(void) {
    s8 i;

    i = 0;
    do {
        g_Minigame.fieldingCpuInput[i] = 0;
    } while (++i < 4);
}

// .text:0x00133200 size:0x120 mapped:0x80772294
void StarDashHazardTexInit(void) {
    u32 y;
    u32 x;
    u32 offset;

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            offset = TexelOffset4x4(x, y, 4, 4);
            if (offset < 32) {
                lbl_3_bss_B740[offset + 0] = lbl_3_bss_B740[offset + 2] = 255;
                lbl_3_bss_B740[offset + 1] = lbl_3_bss_B740[offset + 3] = 150;
            } else {
                lbl_3_bss_B740[offset + 0] = lbl_3_bss_B740[offset + 2] = 150;
                lbl_3_bss_B740[offset + 1] = lbl_3_bss_B740[offset + 3] = 150;
            }
        }
    }
    GXInitTexObj(&lbl_3_bss_B708, lbl_3_bss_B740, 4, 4, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&lbl_3_bss_B708, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    lbl_3_data_26580 = -1;
    lbl_3_bss_B704 = 0;
}

// .text:0x001330E4 size:0x11C mapped:0x80772178
void StarDashHazardTexAnimate(void) {
    int value;
    int i;

    lbl_3_bss_B704 += (lbl_80366158._28 == 0);
    if ((lbl_3_bss_B704 & 1) == 0) {
        value = lbl_3_bss_B740[TexelOffset4x4(0, 0, 4, 4)];
        value += lbl_3_data_26580 * 2;
        if (value > 255) {
            value = 255;
        } else if (value < 0) {
            value = 0;
        }
        for (i = 0; i < 32; i += 2) {
            lbl_3_bss_B740[i] = value;
        }
        DCFlushRange(lbl_3_bss_B740, 0x40);
        if (value + lbl_3_data_26580 * 2 > 255 || value + lbl_3_data_26580 * 2 < 0) {
            lbl_3_data_26580 *= -1;
        }
    }
}

// .text:0x00132EDC size:0x208 mapped:0x80771F70
void StarDashHazardTevHook(void* arg0, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* arg4, u8* arg5) {
    int value;
    int i;

    lbl_3_bss_B704 += (lbl_80366158._28 == 0);
    if ((lbl_3_bss_B704 & 1) == 0) {
        value = lbl_3_bss_B740[TexelOffset4x4(0, 0, 4, 4)];
        value += lbl_3_data_26580 * 2;
        if (value > 255) {
            value = 255;
        } else if (value < 0) {
            value = 0;
        }
        for (i = 0; i < 32; i += 2) {
            lbl_3_bss_B740[i] = value;
        }
        DCFlushRange(lbl_3_bss_B740, 0x40);
        if (value + lbl_3_data_26580 * 2 > 255 || value + lbl_3_data_26580 * 2 < 0) {
            lbl_3_data_26580 *= -1;
        }
    }
    GXLoadTexObj(&lbl_3_bss_B708, *map);
    GXSetTexCoordGen2(*coord, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(*stage, *coord, *map, GX_COLOR_NULL);
    GXSetTevColorIn(*stage, GX_CC_ZERO, GX_CC_TEXC, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(*stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(*stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    (*stage)++;
    (*coord)++;
    (*map)++;
    (*arg4)++;
    (*arg5)++;
}
