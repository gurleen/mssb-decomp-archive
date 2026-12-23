#include "game/minigame_models.h"
#include "game/pause_state.h"
#include "game/scoreboard.h"
#include "game/game_scene.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation_state.h"
#include "static/UnknownHomes_Static.h"
#include "game/game_effects.h"
#include "game/fielder_models.h"
#include "game/game_math.h"
#include "Dolphin/rand.h"
#include "game/minigame_prop_models.h"
#include "game/ball_effects.h"
#include "game/toy_field_hud.h"
#include "game/minigame_hud.h"
#include "game/minigame_fx.h"
#include "game/winner_spotlight.h"
#include "static/character_effects.h"
#include "game/play_state.h"
#include "static/model_work.h"

typedef struct ToyFieldProp2940 {
    /* 0x00 */ void (*_00)(s32);
    /* 0x04 */ VecXYZ _04;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ u8 _18[0x26 - 0x18];
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} ToyFieldProp2940; // size: 0x28

f32 lbl_3_data_18D98[14] = {
    1.0f, 1.2f, 18.8f, 0.15f, 19.5f, 0.7f, 0.0f, 0.15f, 38.8f, 0.0f, -18.8f, 0.15f, 19.5f, -0.7f,
};
f32 lbl_3_data_18DD0 = 0.2f;
VecXYZ lbl_3_data_18DD4[4] = {
    { -225.0f, -30.0f, 0.0f },
    { -75.0f, -30.0f, 0.0f },
    { 75.0f, -30.0f, 0.0f },
    { 225.0f, -30.0f, 0.0f },
};
VecXYZ lbl_3_data_18E04[4][4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -1.2f, 0.0f, 0.0f }, { 1.2f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -2.4f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 2.4f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -3.6f, 0.0f, 0.0f }, { -1.2f, 0.0f, 0.0f }, { 1.2f, 0.0f, 0.0f }, { 3.6f, 0.0f, 0.0f } },
};
f32 lbl_3_data_18EC4[3] = { -1.5f, 0.0f, 1.5f };

extern s16 lbl_3_data_18BB0[2][2];
extern u8 lbl_3_data_18910[8];

typedef struct ResultStandPlacement {
    /* 0x00 */ f32 _0;
    /* 0x04 */ f32 _4;
    /* 0x08 */ f32 _8;
    /* 0x0C */ f32 _C;
} ResultStandPlacement;
extern ResultStandPlacement lbl_3_data_2130C[];
extern s16 lbl_3_data_2137C;

extern VecXZ lbl_3_data_217D8[4];


// .text:0x000E19E8 size:0x278 mapped:0x80720A7C
void MinigameSceneUpdate(void) {
    gModelSystem._3087 = 1;
    if (g_GameLogic.gameStatus == GAME_STATUS_GAME_START_MOVIE && g_GameLogic._125 == 5) {
        MinigamePropModelsCreate();
    }
    if (g_GameLogic.gameStatus == 0x1B) {
        return;
    }
    if (gModelSystem._307A == 0) {
        MinigameModelsHide();
    } else if ((u8)(g_GameLogic.gameStatus - 0x1C) <= 2 || g_GameLogic.gameStatus == 0x1F) {
        if (g_GameLogic.gameStatus == 0x1E) {
            MinigameCharSelectModelsUpdate();
        }
    } else if (g_GameLogic.gameStatus == 0x0E || g_GameLogic.gameStatus == 0x22 || g_GameLogic.gameStatus == 0x24 ||
               g_GameLogic.gameStatus == 0x26 || g_GameLogic.gameStatus == 0x27) {
        gModelSystem._3087 = g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD;
        ResultScreenModelsUpdate();
        MinigamePropModelsResultUpdate();
    } else if (g_GameLogic.gameStatus == GAME_STATUS_LOAD_GAME) {
        return;
    } else if (g_GameLogic.gameStatus != GAME_STATUS_GAME_START_MOVIE) {
        SceneUpdateLights();
        BallTrailAutoUpdate();
        MinigamePlayerModelsUpdate();
        ModelsUpdateShadowModes();
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            ToyFieldPelletModelsUpdate();
        } else {
            MinigamePropModelsUpdate();
        }
        GameFxUpdate();
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        ToyFieldHudUpdate();
    } else {
        MinigameHudUpdate();
    }
}

// .text:0x000E1964 size:0x84 mapped:0x807209F8
void ToyFieldSceneModelsInit(void) {
    ToyFieldPelletModelsInit();
}

// .text:0x000E1478 size:0x4EC mapped:0x8072050C
void MinigamePlayerModelsUpdate(void) {
    int i;
    int runner;
    s8 character;
    s8 fielderIdx;
    u8 status;
    ModelActor* actor;
    ModelActor* player;
    FielderAnimationState* anim;
    InMemFielderType* fielder;
    InMemRunnerType* runnerData;
    int f;
    f32 angle;

    if (g_GameLogic.gameStatus != GAME_STATUS_DEFAULT && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
        g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_TRANSITION &&
        g_GameLogic.gameStatus != GAME_STATUS_INNING_TRANSITION && g_GameLogic.gameStatus != GAME_STATUS_PAUSED &&
        g_GameLogic.gameStatus != GAME_STATUS_HOW_TO_PLAY_SCREEN &&
        g_GameLogic.gameStatus != GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING &&
        (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_WALLBALL ||
         g_GameLogic.gameStatus != GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY)) {
        MinigameModelsHide();
        return;
    }

    for (i = 0; i < 4; i++) {
        if (gModelSystem.actors[i] != NULL) {
            gModelSystem.actors[i]->_25D = 0;
        }
    }

    for (i = 0; i < 4; i++) {
        character = g_Minigame.minigameControlStruct.characterIndex[i];
        if (character < 0) {
            continue;
        }
        status = g_GameLogic.gameStatus;
        if (status == GAME_STATUS_INNING_TRANSITION) {
            if (gModelSystem.actors[character] != NULL) {
                gModelSystem.actors[character]->_25D = 0;
            }
            continue;
        }
        if (g_Minigame.minigameControlStruct._24[i] == 0) {
            fielderIdx = g_Minigame.minigameFielderIndex[i];
            if (fielderIdx < 0) {
                return;
            }
            f = fielderIdx;
            actor = gModelSystem.actors[character];
            if (actor == NULL) {
                continue;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                switch (status) {
                    case GAME_STATUS_DEFAULT:
                    case GAME_STATUS_AT_BAT:
                    case GAME_STATUS_LIVE_BALL:
                    case GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY:
                        actor = ModelSwitchToyFieldActor(actor, 1);
                        break;
                    case GAME_STATUS_PAUSED:
                    case GAME_STATUS_0xC:
                    case GAME_STATUS_HOW_TO_PLAY_SCREEN:
                        break;
                    default:
                        actor = ModelSwitchToyFieldActor(actor, 0);
                        break;
                }
            }
            actor->_25D = 1;
            actor->_278 = 0;
            anim = &g_UnkAnimation_31EAC[f];
            fielder = &g_Fielders[f];
            if (anim->_42 == 0) {
                actor->pos.x = fielder->_000;
                actor->pos.y = -fielder->_004 - fielder->_00C;
                actor->pos.z = fielder->_008;
            }
            angle = FielderModelTurnTowardFacing(f);
            actor->_40.y = angle;
            actor->_40.x = 0.0f;
            actor->_40.z = 0.0f;
            anim->angle = angle;
            actor->_275 = fielder->_1E6;
            if (g_Fielders[i]._263 != 0) {
                actor->_25D = 2;
            }
            if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH && fielder->_20F == 0 &&
                g_Minigame.starDashStunType[i] == 3 && (g_d_GameSettings.FrameCountWhileNotAtMainMenu & 1)) {
                actor->_25D = 2;
            }
        } else {
            if (g_Minigame.rosterID == i) {
                runner = 0;
            } else {
                runner = i;
                if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY ||
                    g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
                    continue;
                }
            }
            if (gModelSystem.actors[character] == NULL) {
                continue;
            }
            player = ModelSwitchToyFieldActor(gModelSystem.actors[character], 0);
            if (g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY &&
                (g_d_GameSettings._33 == 0 || g_d_GameSettings._33 == 1 || g_d_GameSettings._33 == 2)) {
                continue;
            }
            if (g_Minigame.rosterID == i) {
                player->_278 = 1;
            }
            player->_25D = 1;
            runnerData = &g_Runners[runner];
            player->pos.x = runnerData->position.x;
            player->pos.y = runnerData->position.y;
            player->pos.z = runnerData->position.z;
            player->_40.x = 0.0f;
            player->_40.y = runnerData->runningAngle;
            player->_40.z = 0.0f;
            if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT) {
                player->pos.x += lbl_3_data_217D8[i].x;
                player->pos.z += lbl_3_data_217D8[i].z;
                if (g_Minigame._1B15[i] == 3 && (g_d_GameSettings.FrameCountWhileNotAtMainMenu & 1)) {
                    player->_25D = 2;
                }
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && runner == 0 &&
                g_Pitcher.strikeOutOrWalk == 3) {
                if (player->_252 == 0x30 || player->_252 == 0x31 || player->_252 == 0x32 || player->_252 == 0x33) {
                    player->_25D = 2;
                    if (TakeDryBonesEffectFlag(1)) {
                        DryBonesFxStart(player->_252);
                    }
                }
            }
            player->_275 = runnerData->someCollisionCheck;
        }
    }
}

// .text:0x000E1370 size:0x108 mapped:0x80720404
void MinigameApplyModelHandedness(int arg0) {
    ModelActor* actor;
    int i;

    for (i = 0; i < 4; i++) {
        if (arg0 == 3) {
            actor = gModelSystem.actors[i];
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                actor = gModelSystem.actors[9];
                if (i >= 1) {
                    return;
                }
            }
            if (actor != NULL) {
                actor->_25A = g_Minigame._19E8[i]._4 / 2;
                actor->_25B = g_Minigame._19E8[i]._4 % 2;
            }
        }
    }
}

// .text:0x000E12F8 size:0x78 mapped:0x8072038C
void MinigameModelsHide(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (gModelSystem.actors[i] != NULL) {
            gModelSystem.actors[i]->_25D = 0;
        }
    }
    DryBonesFxStopAll();
    fn_3_6A250();
}

// .text:0x000E11E0 size:0x118 mapped:0x80720274
void MinigameCharSelectModelsUpdate(void) {
    int i;
    ModelActor* actor;
    VecXYZ* pos;

    gModelSystem._2D68 = -1;
    for (i = 0; i < 4; i++) {
        actor = gModelSystem.actors[i];
        if (actor == NULL) {
            continue;
        }
        actor->_25D = 0;
        if (g_Minigame._1A13[i] != 0) {
            continue;
        }
        if (g_Minigame._19E8[i]._2 < 0) {
            continue;
        }
        if (g_Minigame._19E8[i]._7 == 0) {
            continue;
        }
        if (g_Minigame._19DA[i] < 0) {
            continue;
        }
        if (!g_d_GameSettings.exhibitionMatchInd) {
            if (g_Minigame._19DA[i] >= 1) {
                continue;
            }
        } else if (g_Minigame._19E6 == 1 && g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD &&
                   g_Minigame._1A3C == 0 && g_Minigame._19DA[i] >= 1) {
            continue;
        }
        pos = &lbl_3_data_18DD4[i];
        actor->_25D = 1;
        actor->pos.x = pos->x;
        actor->pos.y = -pos->y;
        actor->pos.z = pos->z;
        actor->_40.x = 0.0f;
        actor->_40.y = 0.0f;
        actor->_40.z = 0.0f;
    }
}

// .text:0x000E07DC size:0xA04 mapped:0x8071F870
void ResultScreenModelsUpdate(void) {
    ModelActor* actor;
    VecXYZ pos;
    s32 ids[4];
    BOOL start;
    BOOL show = TRUE;
    BOOL won;
    int i;
    int count;
    s32* p;
    int best;
    int j;
    int stadium;
    int slot;
    int n;

    start = FALSE;
    won = g_Minigame.challenge_minigame_haven_tWonYetIndicator;
    if (g_d_GameSettings.minigamesEnabled) {
        if (g_GameLogic.gameStatus == 0xE && g_GameLogic._125 == 0) {
            start = TRUE;
        }
    } else if (g_GameLogic.gameStatus == 0xE &&
               (g_GameLogic._125 < 4 || (g_GameLogic._125 == 4 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 0))) {
        start = TRUE;
    }
    if (g_GameLogic.gameStatus == 0xF || start) {
        for (i = 0; i < 4; i++) {
            if (gModelSystem.actors[i] != NULL) {
                gModelSystem.actors[i]->_25D = 0;
            }
        }
        return;
    }
    if (g_GameLogic.gameStatus == 0x27) {
        won = TRUE;
        if (g_Minigame._1A3D == 1) {
            won = FALSE;
            if (g_Minigame._1E22[0] == g_Minigame._1E22[1] && g_Minigame._1E22[0] == g_Minigame._1E22[2] &&
                g_Minigame._1E22[0] == g_Minigame._1E22[3]) {
                won = TRUE;
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (g_Minigame.minigameControlStruct._1C[i] != 1) {
                    won = FALSE;
                    break;
                }
            }
        }
    }
    start = FALSE;
    if (g_d_GameSettings.minigamesEnabled) {
        if ((g_GameLogic.gameStatus == 0xE && g_GameLogic.FrameCountOfCurrentPitch == 1) ||
            (g_GameLogic.gameStatus == 0x27 && g_GameLogic.FrameCountOfCurrentPitch == 1)) {
            start = TRUE;
        }
    } else if (g_GameLogic.gameStatus == 0xE && g_GameLogic._125 == 4 && g_GameLogic.FrameCountOfCurrentAtBat_Copy == 1) {
        start = TRUE;
    }
    if (start) {
        count = 0;
        if (g_GameLogic.gameStatus == 0x27 || g_Minigame._1A3E) {
            best = -1;
            for (i = 0; i < 4; i++) {
                if (g_Minigame._1E22[i] > best) {
                    best = g_Minigame._1E22[i];
                }
            }
            if (g_Minigame._1A3D == 1) {
                for (i = 0; i < 4; i++) {
                    if (g_Minigame._1E08[i][0] == g_Minigame._1908 && g_Minigame._1E08[i][1] == 0) {
                        ids[0] = g_Minigame._1908;
                        count = 1;
                        break;
                    }
                }
            } else {
                p = ids;
                for (j = 0; j < 4; j++) {
                    if (g_Minigame._1E22[j] == best) {
                        *p++ = j;
                        count++;
                    }
                }
            }
        } else if (!g_d_GameSettings.minigamesEnabled) {
            ids[0] = 9;
            count = 1;
            if (lbl_80353A90._104 >= 2) {
                show = FALSE;
            }
        } else if (g_Minigame.miniGameNumberOfParticipants > 1) {
            p = ids;
            for (i = 0; i < g_Minigame.miniGameNumberOfParticipants; i++) {
                if (g_Minigame.minigameControlStruct._1C[i] == 1) {
                    count++;
                    *p++ = g_Minigame.minigameControlStruct.characterIndex[i];
                }
            }
            lbl_80353A90._104 = 0;
        } else if (g_Minigame.soloMinigameDifficulty == 3) {
            if (g_Minigame._1A43 == 1 || g_Minigame._19AA) {
                count = 1;
                ids[0] = g_Minigame.minigameControlStruct.characterIndex[0];
            }
        } else {
            ids[0] = g_Minigame.minigameControlStruct.characterIndex[0];
            if (g_Minigame._1A37 == 1) {
                count = 1;
                lbl_80353A90._104 = 0;
            }
        }
        if (!won || count == 1) {
            ConfettiFxSetPlayers(ids, count);
            if (show && g_d_GameSettings.minigamesEnabled) {
                if (count == 1) {
                    count = 2;
                    ids[1] = ids[0];
                } else if (count == 2) {
                    count = 4;
                    ids[2] = ids[0];
                    ids[3] = ids[1];
                }
                WinnerSpotlightStart(count, ids);
            }
        }
    }
    if (!won && ((g_GameLogic.gameStatus == 0xE && g_GameLogic.FrameCountOfCurrentPitch == lbl_3_data_2137C &&
                  lbl_80353A90._104 <= 1) ||
                 (g_GameLogic.gameStatus == 0x27 && g_GameLogic.FrameCountOfCurrentPitch == lbl_3_data_2137C))) {
        start = TRUE;
        if (g_GameLogic.gameStatus == 0x27 && g_Minigame._1A3D == 1) {
            start = FALSE;
            for (i = 0; i < 4; i++) {
                if (g_Minigame._1E08[i][0] == g_Minigame._1908 && g_Minigame._1E08[i][1] == 0) {
                    start = TRUE;
                    break;
                }
            }
        }
        if (start) {
            if (g_d_GameSettings.minigamesEnabled) {
                WinnerSpotlightShowBeams();
            }
            ConfettiFxSpawnForPlayers();
        }
    }
    if (!g_d_GameSettings.minigamesEnabled) {
        actor = &gModelSystem.actorData[9];
        for (stadium = 0; stadium < 6; stadium++) {
            if (g_d_GameSettings.StadiumID == lbl_3_data_18910[stadium]) {
                break;
            }
        }
        actor->_25D = 1;
        Rotate2D(lbl_3_data_2130C[stadium]._C, lbl_3_data_2130C[stadium]._0, lbl_3_data_2130C[stadium]._8, &pos.x, &pos.z);
        pos.y = lbl_3_data_2130C[stadium]._4;
        actor->pos.x = pos.x + lbl_3_data_18E04[0][0].x;
        actor->pos.y = pos.y + lbl_3_data_18E04[0][0].y;
        actor->pos.z = pos.z + lbl_3_data_18E04[0][0].z;
        actor->pos.y = -actor->pos.y;
        actor->_40.y = lbl_3_data_2130C[stadium]._C;
        return;
    }
    slot = 0;
    n = g_Minigame.miniGameNumberOfParticipants;
    for (i = 0; i < 4; i++) {
        actor = gModelSystem.actors[i];
        if (actor == NULL) {
            continue;
        }
        actor->_25D = 0;
        if (g_GameLogic.gameStatus == 0x22 && (g_GamePauseState._1D2 == 7 || g_GameLogic.framesOfExitingToMenu)) {
            continue;
        }
        if (g_Minigame.minigameControlStruct.characterIndex[slot] != i) {
            continue;
        }
        if (g_Minigame._1A3D == 1) {
            if (g_Minigame.minigameControlStruct.characterIndex[i] != g_Minigame._1908) {
                continue;
            }
            n = 1;
        }
        actor->_25D = 1;
        Rotate2D(lbl_3_data_2130C[g_Minigame.GameMode_MiniGame]._C, lbl_3_data_2130C[g_Minigame.GameMode_MiniGame]._0,
                   lbl_3_data_2130C[g_Minigame.GameMode_MiniGame]._8, &pos.x, &pos.z);
        pos.y = lbl_3_data_2130C[g_Minigame.GameMode_MiniGame]._4;
        actor->pos.x = pos.x + lbl_3_data_18E04[n - 1][slot].x;
        actor->pos.y = pos.y + lbl_3_data_18E04[n - 1][slot].y;
        actor->pos.z = pos.z + lbl_3_data_18E04[n - 1][slot].z;
        actor->pos.y = -actor->pos.y;
        actor->_40.y = lbl_3_data_2130C[g_Minigame.GameMode_MiniGame]._C;
        if (g_GameLogic.gameStatus == 0x27 || g_Minigame._1A3E) {
            if (g_Minigame._1A3D > 1) {
                if (g_Minigame.minigameControlStruct._1C[i] == 1) {
                    actor->pos.z += lbl_3_data_18EC4[0];
                } else {
                    actor->pos.z += lbl_3_data_18EC4[2];
                }
            }
        } else if (won) {
            if (g_Minigame.minigameControlStruct._4[i] == 0x26) {
                actor->pos.z += lbl_3_data_18EC4[1];
            } else {
                actor->pos.z += lbl_3_data_18EC4[0];
            }
        } else if (g_Minigame.minigameControlStruct._20[i] == 1) {
            actor->pos.z += lbl_3_data_18EC4[0];
        } else {
            actor->pos.z += lbl_3_data_18EC4[2];
        }
        slot++;
    }
}

// .text:0x000E0758 size:0x84 mapped:0x8071F7EC
void ToyFieldPelletModelsInit(void) {
    ToyFieldProp2940* obj;
    int i;

    for (i = 0; i < 30; i++) {
        obj = (ToyFieldProp2940*)&gModelSystem._2D94[i];
        ModelSetScale(i, lbl_3_data_18D98[0]);
        obj->_14 = shortAngleToRad_Capped(rand() % 4096);
    }
}

// .text:0x000E0668 size:0xF0 mapped:0x8071F6FC
void ToyFieldPelletModelsUpdate(void) {
    ToyFieldProp2940* obj;
    int i;

    for (i = 0; i < 30; i++) {
        obj = (ToyFieldProp2940*)&gModelSystem._2D94[i];
        if (g_Minigame.wallBall_coinsVisibleInd[i] == 0) {
            obj->_26 = 0;
        } else if (g_Minigame.wallBall_coinsVisibleFrameCounter[0] > lbl_3_data_18BB0[g_Minigame._199E][1] &&
                   (g_Minigame.wallBall_coinsVisibleFrameCounter[0] & 1)) {
            obj->_26 = 0;
        } else {
            obj->_26 = 1;
            obj->_04.x = g_Minigame.wallBall_coinCoordinates[i].x;
            obj->_04.y = -g_Minigame.wallBall_coinCoordinates[i].y;
            obj->_04.z = g_Minigame.wallBall_coinCoordinates[i].z;
            obj->_14 = NormalizeAngleRad(obj->_14 + lbl_3_data_18DD0);
        }
    }
}
