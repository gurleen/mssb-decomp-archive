#ifndef __GAME_REPLAY_STATE_H_
#define __GAME_REPLAY_STATE_H_

#include "game/play_state.h"

#define REPLAY_FRAMES 1200

typedef struct {
    /* 0x0 */ s16 controlStickAngle;
    /* 0x2 */ u16 buttonInput;
    /* 0x4 */ u16 newButtonInput;
    /* 0x6 */ s8 right_left;
    /* 0x7 */ s8 up_down;
} ReplayInput; // size: 0x8

extern ReplayState g_ReplayCopies;
extern ReplayInput g_ReplayLogic[REPLAY_FRAMES][TEAMS_PER_GAME];

#endif // !__GAME_REPLAY_STATE_H_
