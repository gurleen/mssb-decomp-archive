#ifndef __GAME_PLAY_MOTION_H_
#define __GAME_PLAY_MOTION_H_

#include "mssbTypes.h"

struct ActorE08;

void ResetPlayerModelSlotAnims(void);
void FielderSetRootMotion(s32 i, BOOL mode);
void PlayMotionStopAtWall(s32 i, struct ActorE08* actor);
BOOL PlayMotionPiranhaPanicThrow(s32 i);
BOOL PlayMotionUpdateBallHolderAction(s32 i);
BOOL PlayMotionFinishThrow(s32 i);
BOOL PlayMotionUpdateThrow(s32 i);
BOOL PlayMotionUpdateFieldingAction(s32 i);
void PlayMotionFielderStep(s32 i);
void PlayMotionSetupThrow(void);
void SetupPickoffThrow(void);
void PlayMotionLatchFieldingAction(s32 i);
void PlayMotionSetFielderWaitPose(s32 i);
void fn_3_62E04(s32 i);
void PlayMotionCatcherStance(void);
void PlayMotionUpdateFielders(void);
void PlayMotionRunnerStep(s32 i);
void PlayMotionSelectRunnerState(s32 i);
void PlayMotionUpdateRunners(void);
void AnimateBatter(void);
void PickCrowdVoiceCue(void);
void PlayMotionUpdateBatter(void);
void PlayMotionUpdateCharSelect(void);
void PlayMotionUpdateMinigame(void);
void PlayMotionUpdate(void);
void SyncGameStateFromModelAnims(void);
void ResetBatterMotionState(void);
void ResetPlayMotionState(BOOL arg0);
void InitPlayMotionFlags(void);

#endif // !__GAME_PLAY_MOTION_H_
