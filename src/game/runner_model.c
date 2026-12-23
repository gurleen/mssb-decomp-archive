#include "game/runner_model.h"
#include "game/hud_state.h"
#include "header_rep_data.h"
#include "game/replay_scene.h"
#include "game/UnknownHomes_Game.h"
#include "game/game_effects.h"
#include "game/minigame_models.h"
#include "static/model_work.h"
#include "static/character_effects.h"

u8 lbl_3_data_6EF0[4] = { 0, 1, 0, 1 };

// .text:0x0006C4D0 size:0x384 mapped:0x806AB564
void UpdateRunnerModels(void) {
    ModelActor* actor;
    int i;
    s8 id;

    if (gModelSystem._2D77) {
        HideRunnerModels();
        return;
    }
    if (g_GameLogic.gameStatus != GAME_STATUS_DEFAULT && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
        g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_TRANSITION &&
        g_GameLogic.gameStatus != GAME_STATUS_STAR_CHANCE_VS) {
        HideRunnerModels();
        if (g_GameLogic.gameStatus == GAME_STATUS_MVP_END_GAME) {
            ResultScreenModelsUpdate();
        }
        return;
    }
    if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_PITCHING) {
        HideRunnerModels();
        return;
    }
    for (i = 0; i < 4; i++) {
        actor = gModelSystem.actors[i + 9];
        if (actor == NULL) {
            continue;
        }
        actor->_275 = g_Runners[i].someCollisionCheck;
        if (i == 0) {
            actor->_278 = 1;
        }
        if (g_Runners[i].runningToDugoutStage == 3) {
            actor->_25D = 0;
            continue;
        }
        if (i == 0 && g_Pitcher.strikeOutOrWalk == 3) {
            id = actor->_252;
            if (id == CHAR_ID_PETEY) {
                if (TakePeteyEffectFlag(1)) {
                    PeteyFxStartStub();
                }
            } else if (id == CHAR_ID_DRYBONES_GRAY || id == CHAR_ID_DRYBONES_GREEN || id == CHAR_ID_DRYBONES_RED ||
                       id == CHAR_ID_DRYBONES_BLUE) {
                actor->_25D = 2;
                if (TakeDryBonesEffectFlag(1)) {
                    DryBonesFxStart(actor->_252);
                }
                continue;
            }
        }
        if (g_Runners[i].runnerOnFieldOrOutOrScored == RUNNER_STATUS_NONE || g_Runners[i].rosterID < 0) {
            actor->_25D = 0;
        } else if (g_Runners[i].runningToDugoutStage == 3) {
            actor->_25D = 0;
        } else {
            actor->_25D = 1;
            actor->pos.x = g_Runners[i].position.x;
            actor->pos.y = g_Runners[i].position.y;
            actor->pos.z = g_Runners[i].position.z;
            actor->_40.x = 0.0f;
            actor->_40.y = g_Runners[i].runningAngle;
            actor->_40.z = 0.0f;
        }
        if (g_Stats.replayInd) {
            actor->_25D = lbl_3_common_bss_1323C->_261[i];
        } else if (lbl_3_data_6EF0[i] && g_GameLogic.sceneID != SCENE_ID_REPLAY_AT_BAT &&
                   g_GameLogic.secondaryGameMode != SECONDARY_GAME_MODE_PRACTICE_BASERUNNING &&
                   (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT ||
                    g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY ||
                    g_GameLogic.sceneID == SCENE_ID_AT_BAT)) {
            actor->_25D = 0;
        }
    }
}

// .text:0x0006C4CC size:0x4 mapped:0x806AB560
void fn_3_6C4CC(void) {}

// .text:0x0006C454 size:0x78 mapped:0x806AB4E8
void HideRunnerModels(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (gModelSystem.actors[i + 9] != NULL) {
            gModelSystem.actors[i + 9]->_25D = 0;
        }
    }
    DryBonesFxStopAll();
    fn_3_6A250();
}

// .text:0x0006C42C size:0x28 mapped:0x806AB4C0
void HideSceneEffect4AndClearId(void) {
    gModelSystem._2D90[4]._26 = 0;
    gGameScene._90 = -1;
}

// .text:0x0006C428 size:0x4 mapped:0x806AB4BC
void fn_3_6C428(void) {}

// .text:0x0006C410 size:0x18 mapped:0x806AB4A4
void HideSceneEffect4(void) {
    gModelSystem._2D90[4]._26 = 0;
}
