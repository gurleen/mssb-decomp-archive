#ifndef __STATIC_PHYSICS_H_
#define __STATIC_PHYSICS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

typedef struct RigidBody {
    /* 0x000 */ Vec tip;
    /* 0x00C */ Vec pivot;
    /* 0x018 */ Vec arm;
    /* 0x024 */ f32 mass;
    /* 0x028 */ f32 invMass;
    /* 0x02C */ f32 radius;
    /* 0x030 */ Vec inertia;
    /* 0x03C */ Vec invInertia;
    /* 0x048 */ f32 dt;
    /* 0x04C */ s32 steps;
    /* 0x050 */ f32 _50;
    /* 0x054 */ f32 _54;
    /* 0x058 */ Mtx world;
    /* 0x088 */ Mtx rot;
    /* 0x0B8 */ Mtx invRot;
    /* 0x0E8 */ Vec pos;
    /* 0x0F4 */ Quaternion quat;
    /* 0x104 */ Vec worldForce;
    /* 0x110 */ Vec force;
    /* 0x11C */ Vec vel;
    /* 0x128 */ Vec localVel;
    /* 0x134 */ Vec torque;
    /* 0x140 */ Vec angVel;
    /* 0x14C */ u8 _14C;
    /* 0x14D */ u8 _14D;
    /* 0x14E */ u8 axis;
    /* 0x150 */ f32 timeLeft;
} RigidBody; // size: 0x154

typedef struct PhysEnv {
    /* 0x00 */ s32 stiffness;
    /* 0x04 */ s32 damping;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 maxForce;
    /* 0x10 */ s32 minForce;
    /* 0x14 */ s32 restTorque;
    /* 0x18 */ s32 maxDepth;
    /* 0x1C */ s32 maxSpin;
    /* 0x20 */ s32 friction;
} PhysEnv; // size: 0x24

struct PhysActor;
struct PhysModel;
struct PhysState;
struct RopeNode;
struct RopeParams;

s32 fn_80037054(RigidBody* body, PhysEnv* env);
s32 fn_8003731C(RigidBody* body, PhysEnv* env);
void fn_80037768(RigidBody* body, s32 axis, f32 length, f32 center, f32 radius, f32 mass, s32 steps);
void fn_80037964(void);
void fn_80037984(void);
void fn_80037AA0(RigidBody* body, s32 fielder, void (*callback)(s32), u16 bone, void* anim);
void fn_80037B18(RigidBody* body, Vec* force, f32 scale);
s32 fn_80037BAC(RigidBody* body);
void fn_8003819C(RigidBody* body);
MtxPtr fn_800383BC(RigidBody* body);
void fn_80038418(RigidBody* body, Vec* pos, Quaternion* rot, Vec* prevPos, Quaternion* prevRot);
void fn_800385F0(RigidBody* body, f32 length, f32 center, f32 radius, f32 mass);
void fn_800387B0(struct RopeParams* params, struct RopeNode* nodes, s32 count, Vec* force);
void fn_80038B48(struct RopeParams* params, struct RopeNode* nodes, s32 count, Vec* force);
struct RopeNode* fn_80038CD0(s32 count, struct RopeParams* params, struct RopeNode* nodes, f32 height, f32 mass);
void fn_80038E2C(struct RopeParams* params);
void fn_80038EC4(struct PhysActor* actor, struct PhysModel** ref, s32 index);
void fn_80038F08(struct PhysActor* actor, struct PhysModel* model, u8 index);
void fn_80039310(struct PhysState* st, f32 floor, f32 restEnergy);
void fn_80039A4C(void);

#endif // !__STATIC_PHYSICS_H_
