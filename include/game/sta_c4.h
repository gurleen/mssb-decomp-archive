#ifndef __GAME_sta_c4_H_
#define __GAME_sta_c4_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct StaC4Particle;
struct StaC4Emitter;
struct StaC4Draw;
struct StaC4Hit;
struct StaC4Tex;
struct StaC4View;

void StaC4OnFree(void);
void StaC4AmbientSoundUpdate(void);
void StaC4AmbientParticleRespawn(struct StaC4Particle* p);
BOOL StaC4AmbientParticlesDraw(struct StaC4Emitter* emitter);
void StaC4AmbientParticlesInit(struct StaC4Emitter* emitter);
void StaC4SpawnAmbientParticles(void);
void StaC4SetZModeNoWrite(void);
void fn_3_F8B30(void);
void StaC4WaterTevSetup(void);
void StaC4WaterTextureUpdate(struct StaC4Draw* draw);
void StaC4BuildWarpTexture(void);
void StaC4ScreenMarkersTask(void);
void StaC4MarkerSetScreenPos(Vec* pos, s32 i);
void StaC4ObjPlaySound(struct StaC4Draw* draw);
void StaC4PropDelayTask(void);
void StaC4PropSpringTask(void);
void StaC4PropStartSpring(s32 idx, struct StaC4Hit* hit);
void StaC4PropHitSpring(s32 idx, void* arg1, struct StaC4Hit* hit);
void StaC4PropPlaySound(s32 idx, void* arg1, struct StaC4Hit* hit);
void StaC4PropDispatchHit(s32 idx, void* arg1, struct StaC4Hit* hit);
void StaC4PropAnimStep(struct StaC4Draw* draw);
void StaC4PropBallHit(s32 idx, void* arg1, struct StaC4Hit* hit);
void StaC4ObjsBuildBounds(void);
void StaC4Setup(void** files);
void StaC4RefractionDraw(struct StaC4View* view);
void StaC4LoadTexture(struct StaC4Tex* tex);
void StaC4QueueRefraction(void);

#endif // !__GAME_sta_c4_H_
