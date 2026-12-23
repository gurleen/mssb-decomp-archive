#ifndef __GAME_CAMERA_H_
#define __GAME_CAMERA_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct TrackSet;
struct TrackSetView;
struct TrackSetPose;

void CameraScriptClearFov(void);
void CameraScriptStop(void);
void CameraScriptStart(int id);
void CameraPlayResultScript(void);
Vec SpringDamperStep(Vec pos, Vec anchor, Vec target, f32 scale, f32 stiffness, f32 damping, f32 length);
void CameraLoadScriptTable(void);
void CameraScriptLoadEntry(void);
int CameraFindKeyFrom(int i, f32 time);
int CameraFindKey(f32 time);
struct CameraSlot* CameraBuildSpline(void);
void CameraGetKey(u32 idx, Vec* pos, f32* angles);
void CameraRebuildSpline(void);
void CameraResetSlot(int idx);
void CameraResetSlots(void);
void CamUpdate(void);
BOOL CameraMovieIsDone(void);
void CutsceneLoadModelTask(void);
BOOL CameraScriptRun(void);
BOOL fn_3_100018(void);
void CameraScriptAdvanceFrame(void);
BOOL CameraScriptHoldsPause(void);
void CameraTrackUpdate(void);
void CameraScriptComputePose(void);
void CameraSpringEyePosition(Vec* pos);
void CameraSpringOrbitAngles(f32* angles);
void CameraSpringTarget(void);
void CameraApplyScriptPose(void);
void CameraComputeOrbitEye(void);
void CameraResetSpringState(void);
void TrackSetEvaluatePose(struct TrackSet* track, u32 time, s16 channel, u8 depth, struct TrackSetPose* pose);
void CameraMtx44GetNegZAxis(Vec dir, Mtx44 mtx);
void CameraMtx44GetPosZAxis(Vec dir, Mtx44 mtx);
void CameraMtx44GetPosYAxis(Vec* out, Mtx44 mtx);
void CameraMtx44GetTranslation(Vec* __restrict out, Mtx44 mtx);
void TrackSetEvaluate(struct TrackSet* track, u32 time, s16 channel, u8 depth, struct TrackSetView* view);
void fn_3_1054CC(void);
void TrackSetEvalTrack(struct TrackSet* track, u32 time, s16 channel);
void CameraLerpVec3(Vec* out, Vec* from, Vec* to, f32 t);
void QuatToMtx44(Quaternion* q, Mtx out);
void TrackSetViewInit(struct TrackSetView* view);
u32 TrackSetFindStepValue(struct TrackSet* track, u32 time);
void TrackSetRelocate(struct TrackSet* track);
void CameraDebugDrawPoints(void);
void DrawOrthoRect(s16 x, s16 y, s16 w, s16 h);
void CameraDebugAddPoint(f32 x, f32 y, f32 z);
void CameraDebugClearPoints(void);
BOOL CameraGetPlayerBonePos(int player, int bone, Vec* out);
void CameraTrackTargetPos(Vec* out);
int CameraCountTableEntries(void** list);
void* GetOffsetTableEntry(void* base, int index);
void CameraScriptReset(void);
void CameraMatchStateInit(void);

#endif // !__GAME_CAMERA_H_
