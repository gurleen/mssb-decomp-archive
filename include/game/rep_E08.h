#ifndef __GAME_rep_E08_H_
#define __GAME_rep_E08_H_

#include "mssbTypes.h"

void fn_3_60768(void);
void FielderSetRootMotion(s32 i, BOOL mode);
void fn_3_60A98(s32 i, struct UnkE08Actor* actor);
BOOL fn_3_60D80(s32 i);
BOOL fn_3_60E90(s32 i);
BOOL fn_3_61148(s32 i);
BOOL fn_3_61228(s32 i);
BOOL fn_3_61544(s32 i);
void PlayMotionFielderStep(s32 i);
void PlayMotionSetupThrow(void);
void SetupPickoffThrow(void);
void fn_3_62CA8(s32 i);
void fn_3_62D44(s32 i);
void fn_3_62E04(s32 i);
void fn_3_62E28(void);
void PlayMotionUpdateFielders(void);
void PlayMotionRunnerStep(s32 i);
void fn_3_63874(s32 i);
void fn_3_63A38(void);
void AnimateBatter(void);
void PickCrowdVoiceCue(void);
void PlayMotionUpdateBatter(void);
void fn_3_65FE0(void);
void PlayMotionUpdateMinigame(void);
void PlayMotionUpdate(void);
void fn_3_668BC(void);
void fn_3_67130(void);
void ResetPlayMotionState(BOOL arg0);
void fn_3_674E0(void);

#endif // !__GAME_rep_E08_H_
