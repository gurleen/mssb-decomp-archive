#ifndef __STATIC_MB_SUBFUNC_H_
#define __STATIC_MB_SUBFUNC_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void ResetRankingTables(void);
s8 translateStarPitchHitIndex(u8 index);
s32 translateStarPitch(s32 index);
s32 translateStarSwing(s32 index);
s32 GetCharacterCardIconFrame(s16 id);
void GameSetPlayerPorts(void);
void GamePickHomeAway(void);
void unsure_FillRosterPositions(u8 team);
void characterSelectScreen(u8 team);
void BuildRosterChemistryPartners(u8 team);
void RateTeamChemistry(u8 team);
void PickRandomStadium(void);
u8 TeamClassMajority(s32 team, s32 captain);
u8 FindCaptainLogoGroup(s32 team, s32 captain);
void TeamComputeNameIndex(s32 team);
s16 GetCharVariant(s16 id, s8 slot);
u8 MarkCharVariantGroup(s32 arg0, u8 id, u8 value);
void RankCharactersByCaptainChemistry(u8 team);
void TeamFillCpuRoster(u8 team);
void PickRandomCaptains(void);
s32 StreamFadeInStep(u32 frames, u8 target);
s32 StreamFadeOutStep(u32 frames, u8 target);
void StreamSlotRemove(u8 index);
void PlayStreamTrack(u8 index);
void ChallengeBuildRosters(void);
s32 TextLoadMenuTableStep(void);
void TeamLocateCaptains(void);
s32 CharSoundGroupIndex(s32 charId);

#endif // !__STATIC_MB_SUBFUNC_H_
