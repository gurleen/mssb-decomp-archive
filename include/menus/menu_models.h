#ifndef __MENUS_MENU_MODELS_H_
#define __MENUS_MENU_MODELS_H_

#include "mssbTypes.h"

struct Obj0F60;

void MenuModelSetVisible(s32 index, u8 value);
void fn_2_8ACB0(s32 index, s32 value);
void MenuModelsAramLoadCallback(void);
void MenuModelsApplyTransforms(void);
void MenuModelsAnimateFrame(void);
void MenuModelsSetDrawEnabled(f32 x);
void MenuModelsInitTable4(void);
void MenuModelsLoadAll(void);
void MenuModelsInitTable29(void);
void MenuModelsClearStates(void);
void MenuModelsCreateActors(s32 file, s32 first, s32 count, void* anim, s32 arg4);
void MenuModelLoadLayouts(void);
s32 MenuModelIsMotionFinished(s32 idx);
void MenuModelSetEnabledRaw(s32 idx, s32 arg1);
void MenuModelStartMotion(s32 idx, s32 arg1, s32 arg2, u8 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void MenuModelSetMotion(s32 idx, s32 anim, u8 arg2, s32 arg3, s16 arg4, s32 arg5, u8 arg6);
void MenuModelsUpdateMotions(void);
void MenuModelSetLight(struct Obj0F60* obj);
void MenuModelBuildChar(u8 idx);
void MenuModelsBuildAll(s32 mode);
void MenuModelAllocBuf8Pool(void);
void MenuModelAllocBuf0Pool(void);
void MenuModelAllocBuffers(void);
void RecordTrophyModelsLoadTask(void);
void MapModelsLoadTaskStep(void);
void RecordCharModelLoadTask(void);
void CatalogModelLoadTask(void);
void MapModelsLoadTask(void);

#endif // !__MENUS_MENU_MODELS_H_
