#ifndef __GAME_STADIUM_RENDER_H_
#define __GAME_STADIUM_RENDER_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXTypes.h"
#include "game/stadium_collision.h"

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
void DrawFramedString(s16 x, s16 y, s32 id, GXColor c1, GXColor c2, u8 flag);
void DrawTexImageRect(struct StadiumTex* tex, s16 x0, s16 y0, s16 x1, s16 y1, s16 u, s16 v, s16 w, s16 h);
void DrawTexRect(struct StadiumTex* tex, s16 x0, s16 y0, s16 x1, s16 y1, s16 u, s16 v, s16 w, s16 h);
void DrawTintedFramedQuad(GXTexObj* obj, s16 x0, s16 y0, s16 x1, s16 y1, s16 u, s16 v, s16 w, s16 h, GXColor c1,
                GXColor c2, u8 flag);
void SetupOrtho2D(void);
void DrawLineScore(u8 stadium);
void DrawBoxedNumber(GXTexObj* obj, s16 x, s16 y, s16 value, u8 digits, GXColor c1, GXColor c2, u8 flag);
void GetGlyphTexRect(u16* text, s16* u, s16* v, s16* w, s16* h, s16* page);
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

typedef struct TileAnimEntry {
    /* 0x00 */ void* _00;
    /* 0x04 */ void* _04;
    /* 0x08 */ void* _08;
    /* 0x0C */ void* _0C;
    /* 0x10 */ u8* _10;
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ u16 _18;
} TileAnimEntry; // size: 0x1C

#endif // !__GAME_STADIUM_RENDER_H_
