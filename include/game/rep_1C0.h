#ifndef __GAME_rep_1C0_H_
#define __GAME_rep_1C0_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXTypes.h"
#include "game/rep_D0.h"

struct DrawTask1C0;
struct DrawTaskArg1C0;
struct DrawTaskTiles1C0;
struct StadiumFile;
struct StadiumTex;

void (*setFanObjPtr(void))(void);
void StadiumSetDrawCallback(void (*callback)(void));
void SetStadiumClearColor(void);
void RenderActorScene(StadiumDrawTask* task);
void StadiumRunFrameDraw(struct DrawTask1C0* task);
void StadiumQueueFrameDraw(void (*draw)(MtxPtr view, s32, u32));
void fn_3_3904(s16 x, s16 y, s32 id, GXColor c1, GXColor c2, u8 flag);
void DrawTexImageRect(struct StadiumTex* tex, s16 x0, s16 y0, s16 x1, s16 y1, s16 u, s16 v, s16 w, s16 h);
void DrawTexRect(struct StadiumTex* tex, s16 x0, s16 y0, s16 x1, s16 y1, s16 u, s16 v, s16 w, s16 h);
void DrawTintedFramedQuad(GXTexObj* obj, s16 x0, s16 y0, s16 x1, s16 y1, s16 u, s16 v, s16 w, s16 h, GXColor c1,
                GXColor c2, u8 flag);
void SetupOrtho2D(void);
void DrawLineScore(u8 stadium);
void DrawBoxedNumber(GXTexObj* obj, s16 x, s16 y, s16 value, u8 digits, GXColor c1, GXColor c2, u8 flag);
void fn_3_53E0(u16* text, s16* u, s16* v, s16* w, s16* h, s16* page);
void CopyEfbToTextures(void);
void DrawStadiumSky(void);
void DrawStadiumSkyTask(void);
void StadiumDrawSetCamera(struct DrawTaskArg1C0* task);
void StadiumDrawSetFog(struct DrawTask1C0* task);
void TileAnimSetUpdate(struct DrawTaskTiles1C0* task);
void StadiumFileFree(void);
void StadiumFileLoad(struct StadiumFile* file);
s16 RebaseOffsetTable(u8* data, CollisionBox** out);
void StadiumAramTransfer(void);

#endif // !__GAME_rep_1C0_H_
