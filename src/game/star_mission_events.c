#include "game/star_mission_events.h"
#include "static/mission_tables.h"
#include "static/scene.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "game/effects_state.h"
#include "static/sound_system.h"

typedef struct {
    /* 0x00 */ u8 _00[0x12];
    /* 0x12 */ u16 _12;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
} GarlicTrailTask;

typedef struct {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04[15];
} GarlicTrailParams; // size: 0x40

extern GarlicTrailTask* gCurrentTask;

// The status of the character's mission i in the current game: counts up, -1 once completed
#define MISSION_STATUS(id, i) starMissionCompletionTracker.characters[id].inGameMissionTracker[i].starMissionStatus

GarlicTrailParams lbl_3_data_281F0[8] = {
    { 0, { 4, 3, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFF0000, 0, 50000, 20000 } },
    { 0, { 4, 3, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFF0000, 0, 50000, 20000 } },
    { 0, { 4, 12, 200000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFF0000, 0, 50000, 20000 } },
    { 0, { 4, 1, 90000, 111000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFF0000, 0, 50000, 20000 } },
    { 0, { 4, 3, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xB559FF00, 0, 50000, 20000 } },
    { 0, { 4, 3, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xB559FF00, 0, 50000, 20000 } },
    { 0, { 4, 12, 200000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xB559FF00, 0, 50000, 20000 } },
    { 0, { 4, 1, 70000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xB559FF00, 0, 50000, 20000 } },
};

s32 lbl_3_data_283F0[2][4] = {
    { 10, 10, 10, 10 },
    { 10, 10, 10, 1 },
};

s32 lbl_3_data_28410[2] = { 40, 40 };

// Unreferenced: the target's .bss runs to 0xB9E0, past what MWCC's 8-byte section alignment pads.
static u8 lbl_3_bss_B9BC[0x24];
static GarlicTrailTask* lbl_3_bss_B9B8;

extern void ParticleSpawnKind5Directed(Vec* pos, Vec* dir, GarlicTrailParams* effect);

// .text:0x00161078 size:0x510 mapped:0x807A010C
void StarMissionCheckMinigameResult(void) {
    s32 i;
    s32 n;
    s32 k;
    s32 j;
    s32 matched;
    s32 target;
    s32 player;
    u8 id;
    u8 set;
    MissionGoal* def;

    player = g_d_GameSettings._35;
    id = gCharInfoTable[g_Minigame.minigameControlStruct._4[player]].baseId;
    set = gCharInfoTable[g_Minigame.minigameControlStruct._4[player]].set;
    for (i = 0; i < 10; i++) {
        def = &gStarMissionDefs[set][i];
        if (MISSION_STATUS(id, i) == -2) {
            continue;
        }
        if (MISSION_STATUS(id, i) == -1) {
            if (def->flags & 2) {
                if (g_d_GameSettings.challengeDifficulty < 1) {
                    MISSION_STATUS(id, i) = 0;
                }
            } else if (def->flags & 4) {
                if (g_d_GameSettings.challengeDifficulty < 2) {
                    MISSION_STATUS(id, i) = 0;
                }
            } else if (def->flags & 8) {
                if (g_d_GameSettings.challengeDifficulty < 3) {
                    MISSION_STATUS(id, i) = 0;
                }
            }
            if ((def->flags & 1) && g_Minigame.minigameControlStruct._1C[player] != 1) {
                MISSION_STATUS(id, i) = 0;
            }
            continue;
        }
        if (def->flags & 2) {
            if (g_d_GameSettings.challengeDifficulty < 1) {
                continue;
            }
        } else if (def->flags & 4) {
            if (g_d_GameSettings.challengeDifficulty < 2) {
                continue;
            }
        } else if (def->flags & 8) {
            if (g_d_GameSettings.challengeDifficulty < 3) {
                continue;
            }
        }
        if ((def->flags & 1) && g_Minigame.minigameControlStruct._1C[player] != 1) {
            continue;
        }
        // j records whether any mode is required until the player scan below.
        j = FALSE;
        matched = FALSE;
        for (k = 0; k < 7; k++) {
            if (def->flags & (0x10 << k)) {
                j = TRUE;
                if (g_Minigame.GameMode_MiniGame == k) {
                    matched = TRUE;
                }
            }
        }
        if (j && !matched) {
            continue;
        }
        switch (def->type) {
            case 47:
                if (g_Minigame.minigameControlStruct._1C[player] <= def->target) {
                    MISSION_STATUS(id, i) = -1;
                }
                break;
            case 48:
                target = def->target;
                if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER) {
                    target *= 100;
                } else if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_NONE || g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL) {
                    target *= 10;
                }
                if (g_Minigame.miniGameCurrentPoints[player] >= target) {
                    MISSION_STATUS(id, i) = -1;
                }
                break;
            case 49:
                // Beat every opponent in the required character set and finish first.
                matched = 0;
                target = 0;
                for (j = 0; j < 4; j++) {
                    if (g_Minigame.minigameControlStruct.characterIndex[j] >= 0 && j != player &&
                        def->target == gCharInfoTable[g_Minigame.minigameControlStruct._4[j]].set) {
                        target++;
                        if (g_Minigame.minigameControlStruct._1C[player] <
                            g_Minigame.minigameControlStruct._1C[j]) {
                            matched++;
                        }
                    }
                }
                if (target != 0 && matched == target && g_Minigame.minigameControlStruct._1C[player] == 1) {
                    MISSION_STATUS(id, i) = -1;
                }
                break;
            case 54:
                if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC && g_Minigame._1CB1[player] <= def->target) {
                    MISSION_STATUS(id, i) = -1;
                }
                break;
        }
    }

    for (n = 0; n < 54; n++) {
        for (i = 0; i < 10; i++) {
            if (MISSION_STATUS(n, i) <= -1) {
                MISSION_STATUS(n, i) = -2;
            } else {
                MISSION_STATUS(n, i) = 0;
            }
        }
    }
}

// .text:0x001608F0 size:0x788 mapped:0x8079F984
void StarMissionCheckEvent(int event, int value, int flag) {
    s32 i;
    s32 found = FALSE;
    u8 set;
    u8 id;

    id = gCharInfoTable[g_Minigame.minigameControlStruct._4[g_d_GameSettings._35]].baseId;
    set = gCharInfoTable[g_Minigame.minigameControlStruct._4[g_d_GameSettings._35]].set;
    switch (event) {
        case 0:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 50:
                            if (value >= gStarMissionDefs[set][i].target) {
                                found = TRUE;
                                goto done;
                            }
                            break;
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 51:
                            if (flag) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    found = TRUE;
                                    goto done;
                                }
                            } else {
                                MISSION_STATUS(id, i) = 0;
                            }
                            break;
                    }
                }
            }
            break;
        case 2:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 52:
                            if (flag >= 15) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    found = TRUE;
                                    goto done;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 3:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 53:
                            if (value == 2) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    found = TRUE;
                                    goto done;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 5:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 55:
                            if (value == 4) {
                                MISSION_STATUS(id, i)++;
                                if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                    found = TRUE;
                                    goto done;
                                }
                            }
                            break;
                    }
                }
            }
            break;
        case 6:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 56:
                            MISSION_STATUS(id, i)++;
                            if (MISSION_STATUS(id, i) >= gStarMissionDefs[set][i].target) {
                                found = TRUE;
                                goto done;
                            }
                            break;
                    }
                }
            }
            break;
        case 7:
            for (i = 0; i < 10; i++) {
                if (MISSION_STATUS(id, i) >= 0) {
                    switch (gStarMissionDefs[set][i].type) {
                        case 57:
                            if (value == gStarMissionDefs[set][i].target) {
                                found = TRUE;
                                goto done;
                            }
                            break;
                    }
                }
            }
            break;
    }
done:
    if (found) {
        MISSION_STATUS(id, i) = -1;
    }
}

// .text:0x00160814 size:0xDC mapped:0x8079F8A8
void GarlicTrailFxStart(s32 type) {
    s32* times;

    if (gStadiumFx._464 == 0) {
        lbl_3_bss_B9B8 = InsertQueue(GarlicTrailFxTask, gCurrentTask->_12 + 1);
        lbl_3_bss_B9B8->_14 = type == 4;
        times = lbl_3_data_283F0[lbl_3_bss_B9B8->_14];
        lbl_3_bss_B9B8->_15 = 0;
        lbl_3_bss_B9B8->_16 = times[0];
        lbl_3_bss_B9B8->_17 = 0;
        gStadiumFx._47A[lbl_3_bss_B9B8->_14 != 0] = lbl_3_data_28410[lbl_3_bss_B9B8->_14];
    }
}

// .text:0x00160578 size:0x29C mapped:0x8079F60C
void GarlicTrailFxTask(void) {
    Vec pos;
    Vec diff;
    GarlicTrailTask* task = gCurrentTask;
    s32 idx;

    if (g_d_GameSettings._55 || gStadiumFx._479) {
        RemoveQueue();
        return;
    }
    if (gStadiumFx._466 == 0) {
        lbl_3_bss_B9B8 = NULL;
        RemoveQueue();
        return;
    }
    if (gSystem._28 != 0) {
        return;
    }
    if (task->_15 == 0 && g_Ball.warioWaluGarlicIsActive) {
        task->_15 = 1;
        task->_17 = 0;
    }
    if (task->_17 != 0) {
        task->_17--;
        return;
    }
    if (task->_15 == 0) {
        idx = g_GameLogic.bOD_framesInLiveBallScene >= 0;
    } else if (task->_15 == 1) {
        task->_15 = 2;
        idx = 2;
    } else {
        idx = 3;
    }
    if (task->_14) {
        idx += 4;
    }
    PSVECSubtract(&gStadiumFx._44C, &gStadiumFx._440, &diff);
    if (PSVECMag(&diff)) {
        lbl_3_data_281F0[idx]._00 = (s32)gStadiumFx._004;
        ParticleSpawnKind5Directed(&gStadiumFx._440, &diff, &lbl_3_data_281F0[idx]);
    }
    pos.x = g_Ball.warioStarHitCoords[2].x;
    pos.y = -g_Ball.warioStarHitCoords[2].y;
    pos.z = g_Ball.warioStarHitCoords[2].z;
    if (idx % 4 == 3) {
        PSVECSubtract(&gStadiumFx._458, &pos, &diff);
        if (PSVECMag(&diff)) {
            if (g_Ball.framesUntilBallHitsGround == gStadiumFx._47A[task->_14 != 0]) {
                idx--;
            }
            ParticleSpawnKind5Directed(&pos, &diff, &lbl_3_data_281F0[idx]);
        }
    }
    if (task->_15 == 2) {
        memcpy(&gStadiumFx._458, &pos, sizeof(Vec));
    }
    task->_17 = task->_16;
    if (task->_16 != 0) {
        task->_16--;
    }
}
