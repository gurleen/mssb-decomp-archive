#include "game/fielder_models.h"
#include "game/field_sprites.h"
#include "header_rep_data.h"
#include "game/replay_scene.h"
#include "game/UnknownHomes_Game.h"
#include "game/animation_state.h"
#include "static/UnknownHomes_Static.h"
#include "game/game_math.h"
#include "static/model_work.h"
#include "game/play_state.h"

// .text:0x0006B144 size:0x384 mapped:0x806AA1D8
void FielderModelsUpdate(void) {
    int i;
    ModelActor* actor;
    f32 angle;

    if (g_GameLogic.gameStatus != GAME_STATUS_DEFAULT && g_GameLogic.gameStatus != GAME_STATUS_AT_BAT &&
        g_GameLogic.gameStatus != GAME_STATUS_LIVE_BALL && g_GameLogic.gameStatus != GAME_STATUS_TRANSITION &&
        g_GameLogic.gameStatus != GAME_STATUS_INNING_TRANSITION &&
        g_GameLogic.gameStatus != GAME_STATUS_STAR_CHANCE_VS &&
        g_GameLogic.gameStatus != GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING &&
        (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD || g_GameLogic.gameStatus != GAME_STATUS_PAUSED)) {
        FielderModelsHide();
        return;
    }

    for (i = 0; i < 9; i++) {
        if (gModelSystem.actors[i] == NULL) {
            continue;
        }
        actor = gModelSystem.actors[i];
        actor->_25D = 0;
        actor->_275 = g_Fielders[i]._1E6;
        if (g_GameLogic.gameStatus == GAME_STATUS_INNING_TRANSITION) {
            continue;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BASERUNNING) {
                continue;
            }
            if (g_Practice.practiceLevel == 4) {
                continue;
            }
            if ((g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_PITCHING ||
                 g_GameLogic.secondaryGameMode == SECONDARY_GAME_MODE_PRACTICE_BATTING) &&
                i > 0) {
                continue;
            }
        }
        actor->_25D = 1;
        if (g_UnkAnimation_31EAC[i]._42 == 0) {
            actor->pos.x = g_Fielders[i]._000;
            actor->pos.y = -g_Fielders[i]._004 - g_Fielders[i]._00C;
            actor->pos.z = g_Fielders[i]._008;
        }
        angle = FielderModelTurnTowardFacing(i);
        if (g_Fielders[i]._20A != 0) {
            angle = g_UnkAnimation_31EAC[i].angle;
        }
        actor->_40.y = angle;
        actor->_40.x = 0.0f;
        actor->_40.z = 0.0f;
        g_UnkAnimation_31EAC[i].angle = angle;
        if (g_Fielders[i]._263 != 0) {
            actor->_25D = 2;
        }
        if (g_Stats.replayInd != 0) {
            actor->_25D = lbl_3_common_bss_1323C->_261[i];
        } else if (i == 1) {
            if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT ||
                g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY ||
                g_GameLogic.gameStatus == GAME_STATUS_STAR_CHANCE_VS || g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
                actor->_25D = 2;
            }
            if (g_GameLogic.sceneID == SCENE_ID_REPLAY_AT_BAT) {
                actor->_25D = 1;
            }
        } else if (lbl_3_data_69C0[i] != 0) {
            if (g_GameLogic.gameStatus == GAME_STATUS_AT_BAT || g_GameLogic.gameStatus == GAME_STATUS_DEFAULT ||
                g_GameLogic.gameStatus == GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY ||
                g_GameLogic.gameStatus == GAME_STATUS_STAR_CHANCE_VS || g_GameLogic.sceneID == SCENE_ID_AT_BAT) {
                actor->_25D = 2;
            }
            if (g_GameLogic.sceneID == SCENE_ID_REPLAY_AT_BAT) {
                actor->_25D = 1;
            }
        }
        if (g_Fielders[i]._205 == 1 || g_Fielders[i]._205 == 2 || g_Fielders[i]._205 == 3 ||
            g_Fielders[i]._205 == 4 || g_Fielders[i]._205 == 5 || g_Fielders[i]._205 == 6) {
            actor->_25D = 3;
        }
    }
}

// .text:0x0006AF9C size:0x1A8 mapped:0x806AA030
f32 FielderModelTurnTowardFacing(int idx) {
    InMemFielderType* fielder = &g_Fielders[idx];
    FielderAnimationState* anim = &g_UnkAnimation_31EAC[idx];
    f32 angle = NormalizeAngleRad(-fielder->_048 - HALF_PI);
    int target;
    int cur;
    int diff;

    if (fielder->_1FC != 0) {
        return angle;
    }
    target = radToShortAngle(angle);
    cur = radToShortAngle(anim->angle);
    diff = AngleDiffSigned(cur, target);
    if (diff > 0x800) {
        diff -= 0x1000;
    } else if (diff <= -0x800) {
        diff += 0x1000;
    }
    if (diff > 0x600) {
        if (fielder->_1C7 == 0) {
            cur -= 0x280;
        } else {
            cur += 0x280;
        }
    } else if (diff < -0x600) {
        if (fielder->_1C7 == 0) {
            cur -= 0x280;
        } else {
            cur += 0x280;
        }
    } else if (diff > 0x200) {
        cur -= 0x180;
    } else if (diff < -0x200) {
        cur += 0x180;
    } else if (diff > 0x180) {
        cur -= 0x100;
    } else if (diff < -0x180) {
        cur += 0x100;
    } else if (diff > 0xC0) {
        cur -= 0x80;
    } else if (diff < -0xC0) {
        cur += 0x80;
    } else if (diff > 0x60) {
        cur -= 0x40;
    } else if (diff < -0x60) {
        cur += 0x40;
    } else {
        return angle;
    }
    return shortAngleToRad(cur);
}

// .text:0x0006AEE0 size:0xBC mapped:0x806A9F74
void FielderModelsHide(void) {
    int i;

    for (i = 0; i < 9; i++) {
        if (gModelSystem.actors[i] != NULL) {
            gModelSystem.actors[i]->_25D = 0;
        }
    }
}
