#ifndef __GAME_GAME_CAMERA_H_
#define __GAME_GAME_CAMERA_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

void CameraShakeHook(CameraView*);
void CameraShakeStop(void);
void CameraShakeStart(void);
void CamRecordCatchFrame(void);
void CamRecordOutsAtStart(void);
void CamRecordContactAngle(void);
void CamRecordStrikeout(void);
void CamRecordCatchType(void);
void CamRecordThirdTagUp(void);
void CamRecordRunnerScored(void);
void CamRecordRunnerOnThird(void);
void CamRecordRunnerPassedBase(int arg);
void CamRecordBodyCheck(int arg);
void CamRecordBallHeld(int arg);
void CamRecordDeadBall(int arg);
void CamRecordHitAirtime(int arg);
void CamRecordSwingContact(int arg);
void CamRecordSwingStart(int arg);
void CamRecordPitchRelease(int arg);
void CamRecordReplayEvents(void);
void CamDetectReplayEvents(void);
void ReplayCameraUpdate(void);
void CamRequestResultScript(void);
void CamSetScriptRestartFlag(u8 b);
void CamResetReplayEvents(void);
void fn_3_15F18(void);
void CamUpdateReplayScripts(void);
void fn_3_15F74(void);
void CamStartStadiumScript(void);
void fn_3_15FD0(void);
void CamStartSoloMinigameEndScript(void);
void CamUpdateDuringReplayScene(void);
void CamStartGameEndScript(void);
void CamUpdateEndOfGame(void);
void CamUpdateInningTransition(void);
void CamUpdateGameStartIntro(void);
int GetMinigameCameraScriptOffset(void);
BOOL ProjectWorldToScreen(int* outX, int* outY, BOOL r5, f32 pX, f32 pY, f32 pZ);
void CamApplyMenuPreset(void);
void CamUpdatePostGame(void);
void CamUpdateDerbyEye(void);
void CamUpdateDerbyTarget(void);
void CamUpdateDerbyLiveBall(void);
void CamApplyBaserunningPracticePreset(void);
void CamBlendToPreset(void);
void CamApplyBlendRequest(void);
void CamClearPose(void);
void CamApplyMinigamePreset(void);
void CamUpdateLiveBall(void);
void CamApplyAtBatPreset(void);
void CameraSceneUpdateMode(void);
void CameraSceneDispatch(void);
void CamSelectReplayViewpoint(void);
void CamUpdateReplayZoom(void);
void CamTrackReplayBallTarget(void);
void CamResetReplayViewpoint(void);
void CamUpdateReplayBall(void);
void CamGetPathAngleKeys(int arg, f32* arg2);
void CamStartPresetPath(s16 arg);
void CamUpdatePresetPath(void);
void CameraRequestPunchIn(u8 arg4, s32 arg5, f32 arg1, f32 arg2, f32 arg3);
void CameraUpdatePunchIn(void);
void CamUpdateDistanceScale(void);
void CamUpdateBallFocus(void);
void CamUpdateBallHistory(void);
void CamReinitBallFollow(void);
void CamResetBallFollow(void);
void CamUpdateBallFollow(void);
void CamApplyCurrentPreset(void);
u8 GetSceneID(void);
void fn_3_1C8A8(void);
void CamAimFromAngles(BOOL b);
void CameraSyncRenderPose(void);
void CameraEnterAtBatScene(void);
void CameraInitForMatch(void);
void CameraFrameUpdate(void);

#endif // !__GAME_GAME_CAMERA_H_
