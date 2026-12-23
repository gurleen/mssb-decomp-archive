#ifndef __MENUS_rep_10C0_H_
#define __MENUS_rep_10C0_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct MenuZoomView;

Vec fn_2_9267C(Vec a, Vec b, Vec c, f32 scale, f32 p2, f32 p3, f32 p4);
void MenuCamSpringToTarget(Vec* arg0, Vec* pos);
void MenuCamSpringStepAngles(Vec* arg0, Vec* pos);
void MenuCamSpringStepPos(void);
void MenuPadCamFree(struct MenuZoomView* camera);
void MenuPadCamPreset(struct MenuZoomView* camera);
void MenuPadCamUpdate(struct MenuZoomView* camera);
void MenuCamUpdate(void);
void MenuCamSetFollowMode(s32 arg0);
void MenuCamSetFollowTarget(s32 arg0);
void MenuCamLoadPreset(s32 index);
void MenuCamLoadSpringPreset(s32 index);
void MenuCamSetEyePreset(s32 arg0);

#endif // !__MENUS_rep_10C0_H_
