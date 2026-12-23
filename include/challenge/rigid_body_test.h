#ifndef __CHALLENGE_RIGID_BODY_TEST_H_
#define __CHALLENGE_RIGID_BODY_TEST_H_

#include "mssbTypes.h"

struct Camera7978;
struct Menu7BF0;
struct RigidBody;
struct Task7BF0;

void DebugFreeCamera(struct Camera7978* cam, u16 held, u16 pressed, u16 repeat, s8* stick);
void DebugFreeCameraInit(struct Camera7978* cam);
s32 DebugScreenSimControl(struct Menu7BF0* menu, u16 pressed);
s32 DebugSubmenuEnter(struct Menu7BF0* menu, u16 pressed);
void DebugMenuOpenPage(struct Menu7BF0* menu, s32 index, char* title);
void DrawBodyAxes(struct Task7BF0* task);
void DebugScreenStepBody(void);
void DebugScreenInitBody(struct RigidBody* sim);
void DebugScreenDraw(struct Task7BF0* task);
void DebugScreenInput(struct Task7BF0* task);
void DebugScreenFrame(void);
void DebugScreenExit(void);
void DebugScreenSetup(void);

#endif // !__CHALLENGE_RIGID_BODY_TEST_H_
