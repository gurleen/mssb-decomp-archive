#ifndef __GAME_rep_720_H_
#define __GAME_rep_720_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

void CameraShakeHook(camera_803c639c_s*);
void CameraShakeStop(void);
void CameraShakeStart(void);
void fn_3_14E84(void);
void CamRecordOutsAtStart(void);
void CamRecordContactAngle(void);
void fn_3_14F24(void);
void fn_3_14F68(void);
void fn_3_14FC8(void);
void CamRecordRunnerScored(void);
void CamRecordRunnerOnThird(void);
void fn_3_15144(int arg);
void CamRecordBodyCheck(int arg);
void CamRecordBallHeld(int arg);
void CamRecordDeadBall(int arg);
void CamRecordHitAirtime(int arg);
void CamRecordSwingContact(int arg);
void CamRecordSwingStart(int arg);
void CamRecordPitchRelease(int arg);
void RunAllStatHandlers(void);
void fn_3_15A98(void);
void ReplayCameraUpdate(void);
void fn_3_15D64(void);
void fn_3_15D7C(u8 b);
void fn_3_15D90(void);
void fn_3_15F18(void);
void fn_3_15F38(void);
void fn_3_15F74(void);
void CamStartStadiumScript(void);
void fn_3_15FD0(void);
void fn_3_15FF0(void);
void fn_3_16014(void);
void fn_3_16034(void);
void fn_3_16058(void);
void fn_3_161C0(void);
void fn_3_16328(void);
int fn_3_164A8(void);
BOOL ProjectWorldToScreen(int* outX, int* outY, BOOL r5, f32 pX, f32 pY, f32 pZ);
void fn_3_166F4(void);
void fn_3_16900(void);
void fn_3_16BA0(void);
void fn_3_16D6C(void);
void fn_3_16F04(void);
void fn_3_17110(void);
void CamBlendToPreset(void);
void CamApplyBlendRequest(void);
void CamClearPose(void);
void fn_3_1785C(void);
void fn_3_17AF0(void);
void fn_3_17B2C(void);
void CameraSceneUpdateMode(void);
void CameraSceneDispatch(void);
void fn_3_18FF8(void);
void fn_3_193E8(void);
void fn_3_195BC(void);
void fn_3_19770(void);
void fn_3_197E8(void);
void fn_3_19B3C(int arg, f32* arg2);
void fn_3_19CB0(s16 arg);
void fn_3_19FA4(void);
void CameraRequestShake(u8 arg4, s32 arg5, f32 arg1, f32 arg2, f32 arg3);
void CameraUpdateShake(void);
void fn_3_1B17C(void);
void fn_3_1B370(void);
void fn_3_1BA18(void);
void fn_3_1C0B0(void);
void fn_3_1C130(void);
void fn_3_1C1B0(void);
void fn_3_1C684(void);
u8 GetSceneID(void);
void fn_3_1C8A8(void);
void fn_3_1C8AC(BOOL b);
void CameraSyncRenderPose(void);
void CameraEnterAtBatScene(void);
void CameraInitForMatch(void);
void CameraFrameUpdate(void);

#endif // !__GAME_rep_720_H_
