#ifndef __STATIC_CHALLENGE_MISSIONS_H_
#define __STATIC_CHALLENGE_MISSIONS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void ChallengeUpdateShownMissions(void);
BOOL ChallengeCountActive(void);
s32 ChallengeCountOwned(void);
BOOL ChallengeCharOwned(s32 index);
void starMissionRelated2(void);
void ChallengeAwardRecruits(void);
f32 ChallengeOpponentStatBonus(void);
f32 ChallengeCharStatBonus(s32 index);
s32 ChallengeCharPendingStarLevel(int index);
s32 ChallengeCharStarLevel(s32 index);
s32 StarMissionCountDone(s32 index);
void ChallengeOrderOverlayTask(void* frameArgs);
void ChallengeOrderOverlayInitTask(void);

#endif // !__STATIC_CHALLENGE_MISSIONS_H_
