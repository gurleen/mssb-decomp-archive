#include "game/pitch_charge_fx.h"
#include "static/scene.h"
#include "game/star_swing_fx.h"
#include "game/pitch_fx.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_2308
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "static/graphic.h"
#include "static/anim.h"
#include "static/cameras.h"
#include "static/sound_system.h"
#include "game/hud.h"
#include "game/effects_state.h"
#include "static/model_work.h"
#include "C3/actor.h"
#include "C3/actorAnim.h"
#include "C3/actor/actorObject.h"

typedef struct ChargePitchFxDrawNode {
    /* 0x00 */ s32 _00;
    /* 0x04 */ void (*_04)(struct ChargePitchFxDrawNode*);
    /* 0x08 */ Vec _08;
    /* 0x14 */ Quaternion _14;
    /* 0x24 */ u32 _24;
} ChargePitchFxDrawNode; // size: 0x28

typedef struct {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ Vec _14;
    /* 0x20 */ Quaternion _20;
    /* 0x30 */ u16 _30;
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 _34;
} ChargePitchFxWork;

extern u8 gFrameBufferIndex;

s32 lbl_3_data_17D08[2] = { 23000, 8 };
ChargePitchFxWork* lbl_3_data_17D10[2] = { NULL, NULL };
ChargePitchFxDrawNode lbl_3_data_17D18[2][2] = {
    { { 0, ChargePitchFxDraw }, { 0, ChargePitchFxDraw } },
    { { 0, ChargePitchFxDraw }, { 0, ChargePitchFxDraw } },
};
s32 lbl_3_data_17DB8[2] = { 3, 0 };

// .text:0x000CB344 size:0x68 mapped:0x8070A3D8
void StadiumFxStarSwingClaimGuarded(s32 idx, u8 starPitchType) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES ||
        (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY &&
         g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        StadiumFxStarSwingClaimSlot(idx);
    }
    *(s8*)gStadiumFx._467 = starPitchType;
}

// .text:0x000CB284 size:0xC0 mapped:0x8070A318
void StadiumFxStarSwingUpdateGuarded(s32 idx, s32 windup, f32 proportion) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES ||
        (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY &&
         g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        if (*(s8*)gStadiumFx._467 && windup == 35) {
            gStadiumFx._428[0].x = gModelSystem.actors[idx]->pos.x;
            gStadiumFx._428[0].y = -gModelSystem.actors[idx]->pos.y;
            gStadiumFx._428[0].z = gModelSystem.actors[idx]->pos.z;
            gStadiumFx._3AC |= 0x10;
        }
        StadiumFxStarSwingUpdate(idx, 100.0f * proportion, 100.0f, windup == 30);
    }
}

// .text:0x000CB234 size:0x50 mapped:0x8070A2C8
void StadiumFxStarSwingStopGuarded(s32 idx, s32 arg1) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES ||
        (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY &&
         g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) {
        StadiumFxStarSwingStop(idx, arg1);
    }
}

// .text:0x000CB1B0 size:0x84 mapped:0x8070A244
void StadiumFxStarPitchFlashGuarded(s32 idx, u8 starPitchType, s32 windup) {
    if ((g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES ||
         (g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BOBOMB_DERBY &&
          g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER)) &&
        windup == 35) {
        *(s8*)gStadiumFx._467 = starPitchType;
        gStadiumFx._428[0].x = gModelSystem.actors[idx]->pos.x;
        gStadiumFx._428[0].y = -gModelSystem.actors[idx]->pos.y;
        gStadiumFx._428[0].z = gModelSystem.actors[idx]->pos.z;
        gStadiumFx._3AC |= 0x10;
    }
}

// .text:0x000CAF9C size:0x214 mapped:0x8070A030
void ChargePitchFxStart(void) {
    Vec pos;
    Vec vel;
    Vec accel;
    ChargePitchFxWork* task;
    s32 n;
    s32 i;

    task = InsertQueue(ChargePitchFxTask, 1);
    task->_30 = 0;
    task->_33 = g_Pitcher.rosterID;
    memcpy(&pos, &g_Pitcher.ballCurrentPosition, sizeof(Vec));
    memcpy(&vel, &g_Pitcher.ballVelocity, sizeof(Vec));
    memcpy(&accel, &g_Pitcher.pitchCurveVeloV1, sizeof(Vec));

    n = lbl_3_data_17D08[1];
    while (n--) {
        PitchPathApplyCurve(&pos, &vel, &accel, 0);
    }

    task->_14.x = pos.x;
    task->_14.y = -pos.y;
    task->_14.z = pos.z;

    pos.x -= g_Pitcher.ballCurrentPosition.x;
    pos.y -= g_Pitcher.ballCurrentPosition.y;
    pos.z -= g_Pitcher.ballCurrentPosition.z;
    pos.y = -pos.y;
    PSVECNormalize(&pos, &pos);

    vel.x = -1.0f;
    vel.y = 0.0f;
    vel.z = 0.0f;
    PSVECCrossProduct(&vel, &pos, (Vec*)&task->_20);
    task->_20.w = acos(PSVECDotProduct(&vel, &pos)) / 2.0f;
    if (PSVECMag((Vec*)&task->_20)) {
        PSVECNormalize((Vec*)&task->_20, (Vec*)&task->_20);
        PSVECScale((Vec*)&task->_20, sin(task->_20.w), (Vec*)&task->_20);
    }
    task->_20.w = cos(task->_20.w);
    task->_34 = i = 0;

    for (; i < 2; i++) {
        if (lbl_3_data_17D10[i] == NULL) {
            lbl_3_data_17D10[i] = task;
            task->_32 = i;
            break;
        }
    }
}

// .text:0x000CAE00 size:0x19C mapped:0x80709E94
void ChargePitchFxTask(void) {
    ChargePitchFxWork* task = gCurrentTask;
    ModelActor* player = gModelSystem.actors[task->_33];

    if (task->_34 == 0 && player != NULL) {
        GraphicAddToDrawList(0, &lbl_3_data_17D18[task->_32][gFrameBufferIndex]);
        lbl_3_data_17D18[task->_32][gFrameBufferIndex]._24 = task->_30;
        lbl_3_data_17D18[task->_32][gFrameBufferIndex]._08.x = task->_14.x;
        lbl_3_data_17D18[task->_32][gFrameBufferIndex]._08.y = task->_14.y;
        lbl_3_data_17D18[task->_32][gFrameBufferIndex]._08.z = task->_14.z;
        lbl_3_data_17D18[task->_32][gFrameBufferIndex]._14 = task->_20;
        if (gSystem._28 == 0) {
            task->_30++;
        }
    } else {
        lbl_3_data_17D10[task->_32] = NULL;
        RemoveQueue();
    }

    if (task->_30 >= gStadiumFx.cursors[2]._18) {
        lbl_3_data_17D10[task->_32] = NULL;
        RemoveQueue();
    }
}

// .text:0x000CABF0 size:0x210 mapped:0x80709C84
void ChargePitchFxDraw(ChargePitchFxDrawNode* draw) {
    u32 ids[3];
    StadiumFxCursor* anims[3];
    Mtx mtx;
    ActorSlot* model;
    f32 scale;
    s32 i;

    scale = lbl_3_data_17D08[0] / 100000.0f;
    model = (ActorSlot*)&gStadiumFx._010->models[1];
    ids[0] = gStadiumFx.cursors[2]._20;
    anims[0] = &gStadiumFx.cursors[2];
    ids[1] = gStadiumFx.cursors[3]._20;
    anims[1] = &gStadiumFx.cursors[3];
    ids[2] = gStadiumFx.cursors[4]._20;
    anims[2] = &gStadiumFx.cursors[4];

    PSMTXQuat(mtx, &draw->_14);
    PSMTXScaleApply(mtx, mtx, scale, scale, scale);
    PSMTXTransApply(mtx, mtx, draw->_08.x, draw->_08.y, draw->_08.z);
    PSMTXConcat(GetCameraSnapshot(GetCurrentCamera())->view, mtx, mtx);

    i = 2;
    do {
        anims[i]->_00 = 0.0f;
        anims[i]->_0C = 0;
        anims[i]->_04 = draw->_24;
        AnimCursor_Advance((struct AnimSub*)anims[i]);
        AnimApplyKeys((struct Model*)model, (struct AnimFile*)ids[i], (struct AnimSub*)anims[i], -1);
    } while (i--);

    model->actor->_99 = 1;
    ACTSetAnimation(model->actor, model->bank, NULL, model->_0E, 0.0f, model->_60);
    ACTSetAnimTime(model->actor, draw->_24);
    ACTSetAnimSpeed(model->actor, 1.0f);
    ActorObjectUpdateBones(model);
    model->actor->_98 = 0xFF;
    ActorObjectDraw(model, mtx);
}

// .text:0x000CABB4 size:0x3C mapped:0x80709C48
void ChargePitchFxStopAll(void) {
    if (lbl_3_data_17D10[0] != NULL) {
        lbl_3_data_17D10[0]->_34 = 1;
    }
    if (lbl_3_data_17D10[1] != NULL) {
        lbl_3_data_17D10[1]->_34 = 1;
    }
}
