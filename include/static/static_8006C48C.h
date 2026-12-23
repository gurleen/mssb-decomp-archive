#ifndef __STATIC_STATIC_8006C48C_H_
#define __STATIC_STATIC_8006C48C_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void challengeDrawStarsOnMissionMenu(void);
BOOL ChallengeCountActive(void);
s32 ChallengeCountOwned(void);
BOOL ChallengeCharOwned(s32 index);
void starMissionRelated2(void);
void ChallengeAwardRecruits(void);
f32 fn_8006CA9C(void);
f32 starMissionMenu(s32 index);
s32 challengeRelated(int index);
s32 determineIfMissionDescriptionIsShown(s32 index);
s32 StarMissionCountDone(s32 index);
void fn_8006CEBC(void* frameArgs);
void fn_8006CF6C(void);

#endif // !__STATIC_STATIC_8006C48C_H_
