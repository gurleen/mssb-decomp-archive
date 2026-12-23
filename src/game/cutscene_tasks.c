#include "game/cutscene_tasks.h"
#include "header_rep_data.h"
#include "game/replay_scene.h"
#include "game/UnknownHomes_Game.h"
#include "static/UnknownHomes_Static.h"
#include "game/game_camera.h"
#include "static/model_work.h"
#include "game/play_state.h"

typedef struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
} ParentTask9B0;

typedef struct {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ ParentTask9B0* _0C;
    /* 0x10 */ u8 _10[0x18 - 0x10];
    /* 0x18 */ s16 _18;
    /* 0x1A */ u8 _1A[0x22 - 0x1A];
    /* 0x22 */ s16 _22;
} Task9B0;

extern Task9B0* gCurrentTask;

#ifdef __MWERKS__
extern void RemoveQueue(ParentTask9B0* queue); // passes an argument the function ignores
#else
extern void RemoveQueue(void);
#define RemoveQueue(queue) RemoveQueue()
#endif

// .text:0x00021C7C size:0x14 mapped:0x80660D10
void CutsceneSetActorFlag(s32 arg0, s32 arg1) {
    lbl_3_common_bss_1323C->_261[arg0] = arg1;
}

// .text:0x00021BDC size:0xA0 mapped:0x80660C70
void CutsceneDelayedSignalTask(void) {
    Task9B0* task = gCurrentTask;
    ParentTask9B0* queue;

    switch (task->_22) {
    case 0:
        task->_22 = 1;
        task->_18 = 90;
        break;
    case 1:
        if (task->_18-- == 0) {
            task->_22 = 2;
        }
        break;
    case 2:
        queue = task->_0C;
        queue->_10 = 1;
        RemoveQueue(queue);
        task->_22 = 0;
        break;
    }
}

// .text:0x00021AA8 size:0x134 mapped:0x80660B3C
void CutsceneFootstepShakeTask(void) {
    Task9B0* task = gCurrentTask;
    InMemRunnerType* runner = g_Runners;
    ModelActor* model = gModelSystem.actors[9];
    ParentTask9B0* queue;

    switch (task->_22) {
    case 0:
        if (runner->charID == CHAR_ID_DK || runner->charID == CHAR_ID_BOWSER) {
            task->_22 = 1;
        } else {
            task->_22 = 3;
        }
        break;
    case 1:
        if (task->_18-- == 0) {
            task->_22 = 2;
        }
        break;
    case 2:
        if ((model->_279 & 2) || (model->_279 & 1)) {
            CameraShakeStart();
        }
        if (lbl_3_common_bss_1323C->_27E == 0) {
            task->_22 = 3;
        }
        break;
    case 3:
        CameraShakeStop();
        lbl_3_common_bss_1323C->_27E = 0;
        queue = gCurrentTask->_0C;
        queue->_10 = 1;
        RemoveQueue(queue);
        task->_22 = 0;
        break;
    }
}

// .text:0x000219CC size:0xDC mapped:0x80660A60
void CutsceneAssignFielderSlots(void) {
    int i;
    int next = 0;
    const GameControlsStruct* logic = &g_GameLogic;
    const GameInitVariables* settings = &g_d_GameSettings;

    for (i = 0; i < 9; i++) {
        ModelActor* model = gModelSystem.actors[i];
        InMemFielderType* f = &g_Fielders[i];

        if (logic->Team_CaptainRosterLoc[settings->humanTeamNumber] == model->_257) {
            f->_218 = 0;
        } else {
            f->_218 = ++next;
        }
    }
}
