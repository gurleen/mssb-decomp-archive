#ifndef __GAME_rep_EA0_H_
#define __GAME_rep_EA0_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct UnkTexFileEA0;
void fn_3_6750C(struct UnkTexFileEA0* file);
void SetScreenWipeFade(u16 frames);
void StartScreenWipe(s32 type, u16 frames);
void BuildTrailDisplayList(void);
void BallTrailTask(void);
void DrawTrailDisplayList(void* arg);
struct UnkRingEA0;
s32 BuildTrailSegments(struct UnkRingEA0* ring, s32 count, Vec* pos, u32* colors, u32 color, Vec* pos2, u32* colors2, Vec* dir,
               f32 width);
void ScreenWipeAutoUpdate(void);
void BallUpdateSpinAngles(void);
void fn_3_690FC(void);
void fn_3_6916C(void);
void fn_3_69184(void);
void fn_3_692E0(void);
void fn_3_695F8(BOOL show);
void SceneUpdateLights(void);

#endif // !__GAME_rep_EA0_H_
