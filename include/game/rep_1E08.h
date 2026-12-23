#ifndef __GAME_rep_1E08_H_
#define __GAME_rep_1E08_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct UnkKey21F8;
struct UnkPlayer1E08;
struct UnkPanel1E08;
struct UnkSpark1E08;
struct UnkPanelList1E08;
struct UnkAnim21F8;
struct UnkEffect21F8;

void ConfettiStop(void);
int SortEntryCompare(const void* a, const void* b);
struct UnkPanel1E08* SortListByKey(struct UnkPanel1E08* panel, s32 count);
void fn_3_BA268(void);
void fn_3_BA3EC(void);
void ParticleDrawOrthoQuad(struct UnkPanel1E08* panel);
BOOL ConfettiDraw(void* arg);
void ConfettiSetVelocity(struct UnkPanel1E08* obj, f32 angle);
void ConfettiParticleRespawn(struct UnkPanel1E08* panel);
void ConfettiSeed(struct UnkPanelList1E08* list);
void CreateSeededEmitterB(void);
void ConfettiStart(void);
void StadiumEffectsTick(void);
void StadiumFxReleaseTask(void);
void fn_3_BC25C(void);
BOOL fn_3_BC274(struct UnkPlayer1E08* player, struct _VecXYZ* a, struct _VecXYZ* b);
void fn_3_BC2DC(void);
void StadiumSpawnStreakBurst(Vec* pos, Vec* eye, int type, BOOL flag);
void StadiumSetDecalSizeByKind(void* arg0, s32 index);
void StadiumAddPlayerDecals(void);
void StadiumDrawLensFlares(void);
void fn_3_BD1D4(void);
void StadiumSunUpdate(Mtx view);
void StadiumSunSetup(s32 stadium, s32 mode);
void StadiumSunDisable(void);
void PitchFxUpdateAt(f32 x, f32 y, f32 z, BOOL arg3);
void PitchFxStartAt(s32 arg0, f32 x, f32 y, f32 z);
void fn_3_BD758(void);
BOOL fn_3_BD7D0(void);
void fn_3_BD7D8(void);
void StadiumFxPropDraw(MtxPtr mtx);
void StadiumFxPropUpdate(s32 arg0);
void StadiumFxPropInstallHooks(void);
void StadiumFxTrailElemDraw(struct UnkSpark1E08* spark);
void StadiumFxTrailTask(void);
void StadiumFxTrailSpawnRing(void);
void StadiumFxTrailStartTask(void);
void StadiumFxTrailStart(void);
void StadiumFxSetMode(s32 type, f32 x, f32 y, f32 z);
void fn_3_BE1D4(void);
void fn_3_BEFF8(void);
void StadiumFxInitDecals(void);
void SpawnStadiumEffects(void);
void ResetStadiumEffects(void);
void fn_3_BF20C(void);
void fn_3_BF238(void);
void StadiumDecalsLoad(void);
BOOL StadiumFxLoadResources(void);
void StadiumFxDrawSprite(struct UnkEffect21F8* effect, Mtx m, Vec* pos,
                 f32 (*callback)(struct UnkAnim21F8*, int, Mtx, f32));
f32 StadiumFxSpriteChannelMatrix(struct UnkAnim21F8* anim, int frame, Mtx m, f32 t);
f32 EvalKeyframeChannel(struct UnkKey21F8* keys, int count, int frame, u8 current, u8* currentOut, f32 t);
BOOL BatTrailEffect(void* arg);
void BatTrailStop(void);
void BatTrailQueueStart(void);
void BatTrailStart(void);
void StadiumFxResume(void);
void fn_3_C0824(void);

#endif // !__GAME_rep_1E08_H_
