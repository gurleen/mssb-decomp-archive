#ifndef __STATIC_OBJINIT_H_
#define __STATIC_OBJINIT_H_

#include "mssbTypes.h"
#include "static/heap.h"
#include "Dolphin/mtx.h"

struct ObjActor;
struct ObjBone;
struct ObjDisplay;
struct ObjDisplayLayout;
struct ObjGroup;
struct ObjInst;
struct ObjLayout;
struct ObjLayoutBone;

u8* f_InitBone(struct ObjBone* parent, struct ObjLayoutBone* lbone, struct ObjActor* actor, u16* count, u8* bones, u8* mem);
u8* f_InitDisplayObject(struct ObjDisplay* obj, struct ObjDisplayLayout* layout, u8* mem);
struct ObjActor* f_InitActorWithLayout(struct ObjLayout* layout, u8* mem);
void BuildBoneSkinOrientationMatrix(struct ObjBone* bone, MtxPtr parent);
void SmallActorSlotInit(struct ObjGroup* group, u16 slot, s16 id, struct ObjLayout* layout);
void ActorSlotInit(struct ObjInst* inst, u16 slot, s16 id, struct ObjLayout* layout, void* anim, void* skin);
void* AllocSmallActorBuffers(void);
void AllocActorBuffers(s32 count);

// Defined in units not yet split
void* ActorObjectInitTable(u16 count);
void ACTSetSkinFile(struct ObjActor* actor, void* skin);
void DOSetWorldMatrix(struct ObjDisplay* obj, MtxPtr m);

#endif // !__STATIC_OBJINIT_H_
