#ifndef __GAME_STADIUM_EFFECTS_H_
#define __GAME_STADIUM_EFFECTS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct _VecXYZ;

struct SpriteKeyframe;
struct Player1E08;
struct ConfettiParticle;
struct StadiumFxTrailElem;
struct ConfettiGroup;
struct KeyframeSprite;
struct KeyframeSpriteSet;

void ConfettiStop(void);
int SortEntryCompare(const void* a, const void* b);
struct ConfettiParticle* SortListByKey(struct ConfettiParticle* panel, s32 count);
void ConfettiRestoreTexturedGX(void);
void ConfettiSetupGX(void);
void ParticleDrawOrthoQuad(struct ConfettiParticle* panel);
BOOL ConfettiDraw(void* arg);
void ConfettiSetVelocity(struct ConfettiParticle* obj, f32 angle);
void ConfettiParticleRespawn(struct ConfettiParticle* panel);
void ConfettiSeed(struct ConfettiGroup* list);
void ConfettiStartB(void);
void ConfettiStart(void);
void StadiumEffectsTick(void);
void StadiumFxReleaseTask(void);
void StadiumFxRequestCenterSprites(void);
BOOL IsFootJointNearGround(struct Player1E08* player, struct _VecXYZ* a, struct _VecXYZ* b);
void StadiumUpdateFootContactFlags(void);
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
void StadiumFxFinishFileLoadTask(void);
BOOL fn_3_BD7D0(void);
void fn_3_BD7D8(void);
void StadiumFxPropDraw(MtxPtr mtx);
void StadiumFxPropUpdate(s32 arg0);
void StadiumFxPropInstallHooks(void);
void StadiumFxTrailElemDraw(struct StadiumFxTrailElem* spark);
void StadiumFxTrailTask(void);
void StadiumFxTrailSpawnRing(void);
void StadiumFxTrailStartTask(void);
void StadiumFxTrailStart(void);
void StadiumFxRequestHitEffect(s32 type, f32 x, f32 y, f32 z);
void StadiumFxSpritesTask(void);
void StadiumFxSpritesInit(void);
void StadiumFxInitDecals(void);
void SpawnStadiumEffects(void);
void ResetStadiumEffects(void);
void StadiumFxClearStatCallbacks(void);
void StadiumFxActorsLoad(void);
void StadiumDecalsLoad(void);
BOOL StadiumFxLoadResources(void);
void StadiumFxDrawSprite(struct KeyframeSpriteSet* effect, Mtx m, Vec* pos,
                 f32 (*callback)(struct KeyframeSprite*, int, Mtx, f32));
f32 StadiumFxSpriteChannelMatrix(struct KeyframeSprite* anim, int frame, Mtx m, f32 t);
f32 EvalKeyframeChannel(struct SpriteKeyframe* keys, int count, int frame, u8 current, u8* currentOut, f32 t);
BOOL BatTrailEffect(void* arg);
void BatTrailStop(void);
void BatTrailQueueStart(void);
void BatTrailStart(void);
void StadiumFxResume(void);
void StadiumFxStartResumeTask(void);

#endif // !__GAME_STADIUM_EFFECTS_H_
