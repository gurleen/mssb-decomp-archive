#include "game/hud_live_ball.h"
#include "game/hud_state.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/hud_outs.h"
#include "game/hud_elements.h"
#include "game/toy_field_hud.h"
#include "static/UnknownHomes_Static.h"
#include "static/sound_system.h"

// .text:0x0009143C size:0xE4 mapped:0x806D04D0
void HudSpawnLiveBallElements(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && gGameScene._97 == 0) {
        gGameScene._97 = 1;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            InsertQueue(HudOutsCreate, 2);
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            InsertQueue(MinigameHudEdgeMarkersCreate, 2);
        }
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE && gGameScene._99 != 0) {
        if (gGameScene._98 == 0) {
            InsertQueue(HudScorePopupCreate, 2);
        } else {
            gGameScene._98 = 2;
        }
    }
}
