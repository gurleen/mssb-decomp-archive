#ifndef __STATIC_PARTICLE_H_
#define __STATIC_PARTICLE_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"
#include "static/spark_line.h"

struct Emitter;
struct Particle;
struct TexFile;
struct EffectParams;
struct SparkParticle;
struct GlowParticle;
struct FlareParams;
struct SparkParams;
struct SmokeParams;
struct PuffParams;
struct StreakParams;

// What SpawnOrbit's callers pass
typedef struct ArcParams {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 tex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 delay;
    /* 0x10 */ s32 frames;
    /* 0x14 */ s32 rise[2];
    /* 0x1C */ s32 split[2];
    /* 0x24 */ s32 hold[2];
    /* 0x2C */ s32 fade[2];
    /* 0x34 */ s32 size[2];
    /* 0x3C */ s32 yaw[2];
    /* 0x44 */ s32 pitch[2];
    /* 0x4C */ s32 vel[2];
    /* 0x54 */ s32 angle[2];
    /* 0x5C */ s32 spin[2];
    /* 0x64 */ s32 velScale[2];
    /* 0x6C */ s32 velScaleEnd[2];
    /* 0x74 */ s32 posScale[2];
    /* 0x7C */ s32 dist[2];
} ArcParams; // size: 0x84

// What SpawnStreak's callers pass
typedef struct RibbonParams {
    /* 0x00 */ void* file;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ s32 _10;
    /* 0x14 */ s32 _14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 len;
    /* 0x28 */ s32 _28;
    /* 0x2C */ s32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34;
    /* 0x38 */ s32 _38;
    /* 0x3C */ s32 _3C;
    /* 0x40 */ s32 _40;
    /* 0x44 */ s32 _44;
} RibbonParams; // size: 0x48

typedef struct RibbonPoint {
    /* 0x0 */ u16 color;
    /* 0x2 */ u16 x;
    /* 0x4 */ u16 y;
    /* 0x6 */ u16 z;
} RibbonPoint;

typedef struct RibbonShape {
    /* 0x0 */ u16 is3D : 1;
    /* 0x0 */ u16 count : 15;
    /* 0x2 */ u16 w;
    /* 0x4 */ u16 h;
    /* 0x6 */ u16 d;
    /* 0x8 */ RibbonPoint pts[1];
} RibbonShape;

// What SpawnSpark's callers pass
typedef struct DriftParams {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 tex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 life;
    /* 0x10 */ s32 size[2];
    /* 0x18 */ s32 speed;
    /* 0x1C */ s32 delay;
    /* 0x20 */ s32 lifeVar;
    /* 0x24 */ s32 yaw[2];
    /* 0x2C */ s32 pitch[2];
    /* 0x34 */ s32 fadeAge;
    /* 0x38 */ s32 _38[2];
    /* 0x40 */ s32 angle[2];
} DriftParams; // size: 0x48

BOOL FlowGroupDraw(void* e);
void SpawnFlowParticles(struct SmokeParams* params);
BOOL SprayGroupDraw(void* e);
void ParticleGroupSpreadGrid(struct Emitter* e, Vec* pos, Vec* dir, struct EffectParams* params, f32 scale);
void SpawnSpray(Vec* pos, Vec* dir, struct EffectParams* params, f32 scale, u8 id);
void ParticleSetRibbonBoxMinY(u8 id, f32 v);
BOOL StreakParticlesUpdate(void* e);
void LightFlashTaskUpdate(void);
void SpawnStreak(Vec* start, Vec* end, RibbonParams* params, RibbonShape* shape, u32* colors, void* arg5, BOOL flash);
BOOL SpinParticlesUpdate(void* e);
void ParticleSpawnSpin(Vec* pos, Vec* dir, struct PuffParams* params);
void SpinParticlesInit(struct Emitter* e, Vec* pos, Vec* dir, struct PuffParams* params);
BOOL BeamSystemDraw(void* e);
void ParticleGroupShoot(struct Emitter* e, Vec* pos, Vec* dir, struct EffectParams* params);
void SpawnBeam(Vec* pos, struct StreakParams* params);
u8 DrawStretchParticle(struct Emitter* e, struct GlowParticle* p);
u8 DrawGrowParticle(struct Emitter* e, struct SparkParticle* p);
BOOL ParticleSystemDraw(struct Emitter* e);
void RingSystemInit(struct Emitter* e, struct SparkParams* params, Vec* pos);
void SpawnRing(Vec* pos, struct SparkParams* params, u8 glow);
void ParticleSpawnKind5Directed(Vec* pos, Vec* dir, struct EffectParams* params);
BOOL OrbitListDraw(void* e);
void SpawnOrbit(Vec* start, Vec* end, ArcParams* params);
void OrbitGroupSetTarget(Vec* pos);
BOOL SparkListDraw(void* e);
void SparkGroupSetTarget(Vec* pos);
void SpawnSpark(Vec* start, Vec* end, DriftParams* params);
BOOL SpawnTrailPoint(Vec* pos, s32 key);
BOOL TrailListDraw(void* e);
void SpawnTrail(Vec* pos, s32 id, struct FlareParams* params);
BOOL LineParticlesUpdate(void* e);
void ParticleGroupFanConeScaled(struct Emitter* e, Vec* pos, Vec* dir, Vec* back, struct EffectParams* params);
void ParticleSpawnSwirl(Vec* pos, Vec* dir, Vec* back, struct EffectParams* params, s32 id);
void ParticleGroupFanCone(struct Emitter* e, Vec* pos, Vec* dir, struct EffectParams* params);
void ParticleSpawnIntoKind(Vec* pos, Vec* dir, void* effect, s32 id);
BOOL SparkParticlesUpdate(void* e);
BOOL BeamParticlesUpdate(void* e);
BOOL SwirlParticlesUpdate(void* e);
void SwirlParticlesSpawn(struct Emitter* e, Vec* pos, struct EffectParams* params);
void ParticleSpawnKind5(Vec* pos, struct EffectParams* params);
struct Particle* ZSortList(struct Particle* list, s32 n);
s32 CompareVecY(const void* a, const void* b);
void ParticleSpawnBeamAt(Vec* pos, struct StreakParams* dir);
void ParticleSpawnSparkAt(Vec* pos);
void ParticleSpawnJointBeam(u16 joint, s32 player, s32 other, struct StreakParams* dir);
BOOL SprayParticlesUpdate(void* e);
void ParticleSpawnSpray(s32 n, u32 arg1, Vec* start, Vec* end, f32 arg4, s32 arg5, s32 arg6, f32 arg7);
void ParticleRandomDirection(Vec* dirIn, Vec* out, f32 yawMin, f32 yawMax, f32 pitchMin, f32 pitchMax);
f32 FastCos(s32 angle);
f32 FastSin(s32 angle);
void ParticleListSortDepth(struct Emitter* e);
void ParticleNodesFree(struct Particle* list);
struct Emitter* ParticleNodesAlloc(struct Emitter* e, s32 n, BOOL all);
void ParticleGroupFreeKind(u8 id);
BOOL ParticleGroupKindActive(u8 id);
void ParticleGroupFree(struct Emitter* e);
struct Emitter* ParticleGroupFindKind(struct Emitter* e, u8 id);
struct Emitter* ParticleGroupCreate(BOOL (*update)(void*), u8 priority, s32 kind, s32 n, BOOL all, u8 id);
void ParticleSetTexture(struct TexFile* file, s32 index, GXTexWrapMode wrapS, GXTexWrapMode wrapT);
void ParticleDrawQuad(struct Particle* p, struct TexFile* file);
void ParticleSetQuadSizeRot(f32 w, f32 h, f32 angle);
void ParticleSetQuadSize(f32 w, f32 h);
void ParticleGetBillboard(Mtx m);
void ParticleGetView(Mtx m);
void ParticleSetView(Mtx m);
void minigamesSetSomePointers(void);
void minigamesSetSomePointers2(void);

#endif // !__STATIC_PARTICLE_H_
