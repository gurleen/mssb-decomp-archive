#ifndef __GAME_BALL_EFFECTS_H_
#define __GAME_BALL_EFFECTS_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct EffectTexFileEA0;
void InitBallTrailStyles(struct EffectTexFileEA0* file);
void FadeBallTrail(u16 frames);
void StartBallTrail(s32 type, u16 frames);
void BuildTrailDisplayList(void);
void BallTrailTask(void);
void DrawTrailDisplayList(void* arg);
struct TrailRing;
s32 BuildTrailSegments(struct TrailRing* ring, s32 count, Vec* pos, u32* colors, u32 color, Vec* pos2, u32* colors2, Vec* dir,
               f32 width);
void BallTrailAutoUpdate(void);
void BallUpdateSpinAngles(void);
void HideBallMarkerModels(void);
void ResetBallEffectState(void);
void BattingGuideUpdate(void);
void BallDropSpotUpdate(void);
void BallShadowUpdate(BOOL show);
void SceneUpdateLights(void);

#endif // !__GAME_BALL_EFFECTS_H_
