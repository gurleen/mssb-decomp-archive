#ifndef __STATIC_SPANI_DEFAULT_H_
#define __STATIC_SPANI_DEFAULT_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct SpaniTask;
struct SpaniDesc;
struct SpriteBuffer;
struct SpaniObj;
struct SabFile;
struct SabInfo;

s32 SlotObjAttachChildren(struct SpriteBuffer* hook);
void SlotTaskRelease(struct SpaniTask* task);
void SlotTaskCreate(struct SpaniTask* task, struct SpaniDesc* desc);
struct SpaniObj* SlotObjCreate(struct SpaniDesc* desc);
void SpaniDrawAll(void);

void SpaniRegister(struct SabFile* sab, void* tex, s32 id);
void SlotTableInit(void);
BOOL SpaniLoad(void* entry, u8 id);
void SpaniUnregisterAll(void);
void SpaniFree(s32 id);
void SpaniUnregister(s32 id);
s32 SpaniFindBank(s32 id);
void SlotRecFree(s32 index);
struct SabInfo* SpaniFindKey(s32 id, s32 index, u16 frame, s16 sel);
void SlotRecClampFrame(u32 frame, s32 index);
void SlotObjMoveToKeyPos(struct SpaniTask* task, s32 id, s32 arg2, s32 id2);
s32 SlotObjGetKeyValue(struct SpaniTask* task, s32 id, s32 arg2, s32 arg3);
void SlotObjGetKeyPos(struct SpaniTask* task, s32 id, s32 arg2, s32 arg3, s16* x, s16* y);
void SlotObjClearLayerCells(struct SpaniTask* task, s32 id);
void SlotObjSetLayerCell(struct SpaniTask* task, s32 id, u32 part, s32 kind, s32 value);
void SlotObjPatchLayerCell(struct SpaniTask* task, s32 id, s32 part, s32 kind, s32 value);
void SlotObjPatchLayerKeyValue(struct SpaniTask* task, s32 id, s32 part, s32 kind, s32 value);
void SpaniSetKeyValue(s32 id, s32 index, u16 value, u32 sel);
u16 SpaniKeyAtFrame(s32 id, s32 anim, u16 frame);
void SpaniSetZoom(f32 zoom);
void SpaniInit(void);

#endif // !__STATIC_SPANI_DEFAULT_H_
