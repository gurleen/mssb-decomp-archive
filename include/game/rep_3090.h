#ifndef __GAME_rep_3090_H_
#define __GAME_rep_3090_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct Unk3090Track;
struct Unk3090View;
struct Unk3090Pose;

void CameraScriptClearFov(void);
void CameraScriptStop(void);
void CameraScriptStart(int id);
void CameraPlayResultScript(void);
Vec fn_3_FC2FC(Vec pos, Vec anchor, Vec target, f32 scale, f32 stiffness, f32 damping, f32 length);
void CameraLoadScriptTable(void);
void CameraScriptLoadEntry(void);
int CameraFindKeyFrom(int i, f32 time);
int CameraFindKey(f32 time);
struct lbl_3_common_bss_DE94_s2* CameraBuildSpline(void);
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
void fn_3_103C30(Vec* pos);
void fn_3_103E7C(f32* angles);
void fn_3_1040D8(void);
void fn_3_104338(void);
void CameraComputeOrbitEye(void);
void fn_3_104740(void);
void fn_3_1048E0(struct Unk3090Track* track, u32 time, s16 channel, u8 depth, struct Unk3090Pose* pose);
void fn_3_104A3C(Vec dir, Mtx44 mtx);
void fn_3_104A88(Vec dir, Mtx44 mtx);
void fn_3_104AD4(Vec* out, Mtx44 mtx);
void CameraMtx44GetTranslation(Vec* __restrict out, Mtx44 mtx);
void TrackSetEvaluate(struct Unk3090Track* track, u32 time, s16 channel, u8 depth, struct Unk3090View* view);
void fn_3_1054CC(void);
void TrackSetEvalTrack(struct Unk3090Track* track, u32 time, s16 channel);
void CameraLerpVec3(Vec* out, Vec* from, Vec* to, f32 t);
void QuatToMtx44(Quaternion* q, Mtx out);
void fn_3_105BD8(struct Unk3090View* view);
u32 fn_3_105C28(struct Unk3090Track* track, u32 time);
void fn_3_105C84(struct Unk3090Track* track);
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

#endif // !__GAME_rep_3090_H_
