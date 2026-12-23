#include "game/play_call_queue.h"
#include "game/hud_state.h"
#include "game/game_effects.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "static/model.h"
#include "static/model_work.h"
#include "static/load_queue.h"
#include "game/play_state.h"
#include "game/game_enums.h"

typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
} TaskCC8;

extern TaskCC8* gCurrentTask;

extern u8 lbl_800F1D78[][16];

// .text:0x00059BCC size:0x60 mapped:0x80698C60
BOOL GameWaitForModelLoad(s32 arg0) {
    TaskCC8* task = gCurrentTask;

    if (arg0 < 1) {
        return FALSE;
    }
    if (arg0 == 1) {
        ModelStartSceneLoadTask();
    }
    if (task->_10 != 0) {
        GameSceneClearPitchEffects();
        return TRUE;
    }
    return FALSE;
}

// .text:0x00059B20 size:0xAC mapped:0x80698BB4
void ToyFieldQueueCharLoads(void) {
    int i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        for (i = 0; i < 4; i++) {
            ModelActor* player = &gModelSystem.actorData[i];
            LoadQueuePush(lbl_800F1D78[player->_252 * 19 + 1], player->_0C, 0, 0, ToyFieldCharLoadCallback, player);
        }
    }
}

// .text:0x00059AE4 size:0x3C mapped:0x80698B78
BOOL ToyFieldLoadQueuePump(void) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        return LoadQueuePump();
    }
    return TRUE;
}

// .text:0x00059AC0 size:0x24 mapped:0x80698B54
void ToyFieldCharLoadCallback(void* file, void* dst, void* user) {
    ModelSetupToyFieldAltActor(user);
}

// .text:0x00059A90 size:0x30 mapped:0x80698B24
void ResetPlayCallQueue(void) {
    g_PlayCallQueue.queue[0] = 0;
    g_PlayCallQueue.queue[1] = 0;
    g_PlayCallQueue.queue[2] = 0;
    g_PlayCallQueue.queue[3] = 0;
    g_PlayCallQueue.queue[4] = 0;
    g_PlayCallQueue._00 = 0;
    g_PlayCallQueue._07 = 0;
    g_PlayCallQueue._08 = 0;
}

// .text:0x00059918 size:0x178 mapped:0x806989AC
void QueuePlayCall(int arg0, int arg1) {
    int i;

    if (g_Stats.replayInd != 0) {
        return;
    }
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY && g_Ball.deadBallReason != DEAD_BALL_REASON_FOUL) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE &&
        (g_Practice.practiceLevel == 7 || g_Practice.practiceLevel == 6)) {
        if (arg0 == 5) {
            return;
        }
    } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice._186 != 0) {
        return;
    }
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD && arg0 == 5) {
        if (gGameScene._D3 != 0) {
            return;
        }
        gGameScene._D3 = 1;
    }
    if (g_GameLogic.playOver != 0) {
        return;
    }
    if (g_Scores._C5 != 0) {
        return;
    }
    if (arg0 == 4) {
        if (g_Scores._C4 != 0) {
            return;
        }
        g_Scores._C4 = 1;
    }
    if (arg0 == 13 || arg0 == 17) {
        if (g_Scores._C5 != 0) {
            return;
        }
        g_Scores._C5 = 1;
        g_GameLogic.gameOverInd = 1;
    }
    for (i = 0; i < 5; i++) {
        if (g_PlayCallQueue.queue[i] == 0) {
            g_PlayCallQueue.queue[i] = arg0;
            return;
        }
    }
}
