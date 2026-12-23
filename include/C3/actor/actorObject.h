#ifndef __C3_ACTOR_ACTOROBJECT_H_
#define __C3_ACTOR_ACTOROBJECT_H_

#include "C3/charPipeline.h"

typedef struct ActorLayoutBones {
    /* 0x00 */ ActorLayout layout;
    /* 0x20 */ ActorBone bones[1];
} ActorLayoutBones;

typedef struct ActorSlot {
    /* 0x00 */ Actor* actor;
    /* 0x04 */ ANIMBank* bank;
    /* 0x08 */ void (*_08)(struct ActorSlot* slot);
    /* 0x0C */ s16 _0C;
    /* 0x0E */ u16 _0E;
    /* 0x10 */ Control control;
    /* 0x54 */ f32 _54;
    /* 0x58 */ u8 _58;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 _5A;
    /* 0x5B */ u8 _5B;
    /* 0x5C */ f32 _5C;
    /* 0x60 */ f32 _60;
    /* 0x64 */ u16 _64;
    /* 0x66 */ u16 _66;
    /* 0x68 */ u16* _68;
    /* 0x6C */ u8 _6C;
    /* 0x6D */ u8 _6D;
    /* 0x70 */ s32 _70[8];
} ActorSlot; // size: 0x90

typedef struct ActorGroup {
    /* 0x00 */ u16 count;
    /* 0x02 */ u8 _02[2];
    /* 0x04 */ Mtx mtx;
    /* 0x34 */ ActorSlot slots[1];
} ActorGroup;

void ActorObjectSetShadowTexture(Actor** actor, ActorLayoutBones* layout);
void ActorObjectSetDrawArgs(ActorSlot* slot, u8 count, ...);
void ActorObjectDrawAll(ActorGroup* group, MtxPtr camera);
void ActorObjectUpdateAll(ActorGroup* group, MtxPtr camera);
void ActorObjectUpdateBones(ActorSlot* slot);
void ActorObjectDraw(ActorSlot* slot, MtxPtr camera);
void ActorObjectCreate(ActorGroup* group, u16 index, s16 arg2, ActorLayout* layout, ANIMBank* bank, sHdr* skin);
ActorGroup* ActorObjectInitTable(u16 count);

#endif // __C3_ACTOR_ACTOROBJECT_H_
