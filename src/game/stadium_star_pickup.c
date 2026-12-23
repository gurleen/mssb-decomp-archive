#include "game/stadium_star_pickup.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/stadium_effects.h"
#include "static/UnknownHomes_Static.h"
#include "game/effects_state.h"
#include "static/task_queue.h"

// .text:0x000CB7E8 size:0xC0 mapped:0x8070A87C
void StadiumFxSetPropPosition(f32 x, f32 y, f32 z) {
    gStadiumFx.effects.marker.pos.x = x;
    gStadiumFx.effects.marker.pos.y = y;
    gStadiumFx.effects.marker.pos.z = z;
    gStadiumFx.effects.marker.rot.x = gStadiumFx.effects.marker.rot.y = gStadiumFx.effects.marker.rot.z = 0.0f;
    gStadiumFx.effects.marker._20 = 80;
    gStadiumFx.effects.marker.visible = 1;
    gStadiumFx._3AC |= 4;
    InsertQueue(StadiumFxPropTask, gCurrentTask->priority + 1);
    playSoundEffect(0x19D);
    if (g_GameLogic.TeamStars[g_GameLogic.teamBatting] < 5) {
        g_GameLogic.TeamStars[g_GameLogic.teamBatting]++;
    }
    g_GameLogic.stadiumStarObtained = 1;
}

// .text:0x000CB7D4 size:0x14 mapped:0x8070A868
void StadiumFxPropExpire(void) {
    gStadiumFx.effects.marker._20 = 0;
}

// .text:0x000CB738 size:0x9C mapped:0x8070A7CC
void StadiumFxPropTask(void) {
    StadiumFxState* state = &gStadiumFx;

    if (g_d_GameSettings._55 != 0 || state->_479 != 0 || state->effects.marker._20-- == 0) {
        state->effects.marker.visible = 0;
        RemoveQueue();
    } else {
        StadiumFxPropInstallHooks();
        state->effects.marker.pos.y += -0.03125f;
        state->effects.marker.rot.y += 0.15707964f;
    }
}
