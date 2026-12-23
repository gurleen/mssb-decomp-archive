#ifndef __MENUS_MENU_VIEW_H_
#define __MENUS_MENU_VIEW_H_

#include "mssbTypes.h"

struct MenuView;

void MenuCameraViewInitOrbit(struct MenuView* camera);
void MenuCameraViewPadOrbit(struct MenuView* camera);
void MenuCamPadOrbit(struct MenuView* camera);
void UpdateMenuCamera(struct MenuView* camera);
void MenuViewUpdateModelFacing(void);
void MenuViewUpdateFirstModelFacing(void);
void MenuViewClearModelStates(void);
void MenuViewLightsTransform(void);
void MenuViewLightsInit(void);
void MenuViewLoadCameraPreset(void);
void MenuViewDrawModels(void);
void MenuViewFrame(void);
void MenuViewSetDrawEnabled(f32 x);
void fn_2_87114(void);
void MenuViewInitModelTable(void);
void MenuViewInitModelTableClear(void);
void MenuViewCreateModels(void* arg0, s32 start, s32 count, void* anim, s32 arg5);
void MenuViewLoadActorLayouts(void);

#endif // !__MENUS_MENU_VIEW_H_
