#ifndef __MENUS_TEAM_SELECT_MODELS_H_
#define __MENUS_TEAM_SELECT_MODELS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct ModelList0568;
struct Task0568;
struct Obj0568;

void TeamSelectModelsFrameUpdate(void);
u8 TeamSelectModelGetShowOnLoad(s32 index);
void TeamSelectModelSetShowOnLoad(s32 index, u8 value);
u8 MenuModelGetEnabled(s32 index);
void MenuModelSetEnabled(s32 index, s32 flag);
void TeamSelectModelSetMotion(s32 index, s32 anim, u8 loop, s8 arg3, s16 frame, s32 arg5, u8 frames);
void TeamSelectModelsCheckIntroDone(void);
void TeamSelectModelsClearBuffers(void);
void TeamSelectModelsInitSlots(void);
void TeamSelectModelLinkCharEntry(u8 index);
void TeamSelectBuildCharModel(u8 index);
void TeamSelectModelsAllocCharBuffers(void);
void TeamSelectModelsAllocEntryBuffers(void);
void TeamSelectModelsAllocSlotBuffers(void);
void TeamSelectModelsAllocBuffers(void);
void TeamSelectModelLoadStep(struct Task0568* task);
void TeamSelectModelQueueTask(void);
s32 TeamSelectModelEnqueue(s32 index);
void TeamSelectModelLoadTask(void);
void TeamSelectModelsTask(void);
void TeamSelectModelsStartLoadTask(void);
void TeamSelectModelSetLight(struct Obj0568* obj);
void TeamSelectModelsAnimate(struct ModelList0568* list, Mtx view);
void TeamSelectModelsUpdate(struct ModelList0568* list);
void TeamSelectModelsDraw(struct ModelList0568* list, Mtx view);
void MenuObjApplyLight(struct Obj0568* obj);
void OptionsStoreSettings(void);
void OptionsInitSettings(void);
s8 OptionsSettingsChanged(void);
void fn_2_195D8(void);
void OptionsApplySelection(void);
void OptionsReadSettings(void);
void OptionsMenuInput(u8 index);
void OptionsMenuStep(void);
void MenuResetModelSystem(void);

#endif // !__MENUS_TEAM_SELECT_MODELS_H_
