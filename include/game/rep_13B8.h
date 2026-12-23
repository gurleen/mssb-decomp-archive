#ifndef __GAME_rep_13B8_H_
#define __GAME_rep_13B8_H_

#include "mssbTypes.h"
#include "game/UnknownHomes_Game.h"

void fn_3_7D79C(int player);
void fn_3_7D920(int player);
void fn_3_7D9DC(int player);
void RunnerMinigameReadInput(int player);
void fn_3_7DD24(int player);
void RunnersUpdateMinigame(void);
void fn_3_7E2BC(void);
void fn_3_7EA68(void);
void fn_3_7EBD4(int runner);
int fn_3_7ECFC(int runner);
int fn_3_7F2D8(void);
int RunnerCheckBodyCheck(int runner);
void fn_3_7F9C4(int runner);
int RunnerForcedRunCommand(int runner);
void fn_3_7FD90(int runner);
void fn_3_7FEA8(int runner, int direction);
void RunnerGetPathPoint(VecXYZ* out, f32 pos, f32 t);
void fn_3_7FFD0(VecXYZ* out, int from, int to, f32 t);
void RunnerUpdatePathPosition(int runner);
void RunnerSetBase(int runner, int base);
void RunnerCheckReachedBase(int runner);
void RunnerStopOnBase(int runner);
void fn_3_81AEC(int runner);
int fn_3_81BC8(int runner);
int fn_3_81EAC(int runner);
void fn_3_823B4(int runner);
void RunnerUpdateSpeed(int runner);
void fn_3_82F80(int runner, s16* framesBack, s16* framesForward);
void fn_3_8307C(int runner);
void RunnerUpdateStep(int runner);
void fn_3_835B0(void);
void fn_3_83714(void);
int fn_3_841C0(int runner, int frame);
int fn_3_842E4(int runner);
int fn_3_846C8(int runner);
int fn_3_84AD0(int runner, int frame);
int fn_3_85074(int runner, int risk);
void fn_3_85744(int runner);
int fn_3_85840(int runner, int count, int* decisions);
int fn_3_85A70(int runner);
void fn_3_85C44(int runner, s32 direction);
void fn_3_85CB0(void);
void fn_3_85EF4(int runner, int direction);
int fn_3_8604C(int* fielderOut);
int fn_3_86118(void);
void fn_3_8679C(void);
void fn_3_86DFC(void);
void fn_3_86EF8(void);
void fn_3_870AC(void);
void fn_3_871BC(void);
void fn_3_872CC(void);
void FielderCatchUpdate(void);
void RunnersUpdateBaseFlags(void);
void fn_3_87AE8(void);
void RunnersUpdateHeadings(void);
void RunnersUpdateFacing(void);
void fn_3_88228(void);
void RunnersCheckOuts(void);
void fn_3_889FC(void);
void fn_3_88B18(void);
void fn_3_88C24(void);
void RunnerCallOut(int runner);
void RunnersStartOnHit(void);
void fn_3_89028(void);
void RunnersClearLeadOff(void);
void RunnersResetState(void);
void RunnerAdvanceBases(int runner, int bases);
void fn_3_898BC(int runner, int rosterID);
void fn_3_89914(int from, int to);
void RunnersSettleOnBases(void);
void RunnersInit(void);
void ResetRunnersToBases(void);
void RunnerPlaceBatterAtPlate(void);
void RunnersPlaceOnBases(void);
void RunnersInitConstants(void);
void fn_3_8A618(void);
void fn_3_8A7B4(void);
void RunnersUpdate(void);

#endif // !__GAME_rep_13B8_H_
