#ifndef __STATIC_SPRT_H_
#define __STATIC_SPRT_H_

#include "mssbTypes.h"
#include "static/texture_desc.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXEnum.h"

typedef struct SprtVtx {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u32 color;
    /* 0x10 */ s16 st[2];
} SprtVtx; // size: 0x14

// 0x27D8 bytes before the frusta, enough for 510 vertices.
extern SprtVtx lbl_803C8A24[510];

struct SprtLayer;

enum { SPRT_LAYER_COUNT = 23 };

BOOL SprtFitLayerSizes(u32* sizes, u32* out);
void SprtSetLayerSizes(u32* value);
void SprtSetLayerMode(s32 index, s32 mode);
s32 AllocateSprite(s32 index, s32 size);
void SprtSetForceDepthTest(u8 value);
void SprtDrawFarPlaneQuad(void);
void DrawNullSprite(struct SprtVtx* verts, s32 count);
void DrawNullSpriteFan(struct SprtVtx* verts, s32 count);
void DrawSpriteGlyph(struct SprtVtx* verts, TextureDesc* tex, u32 width, u32 height);
void DrawSprite_TexObj(struct SprtVtx* verts, TextureDesc* tex);
void DrawSpriteQuad(struct SprtVtx* verts);
void DrawSpriteVerts(Vec* pos, u32* colors, s32 count);
void DrawSpriteQuadVerts(Vec* pos, u32 color, TextureDesc* tex);
// Supply at least four readable positions even for a three-vertex fan.
// The drawing code probes verts[3].pos.x independently of count.
void DrawSprite(s32 prim, struct SprtVtx* verts, s32 count, TextureDesc* tex, u32 width, u32 height);
s32 SprtLoadTexture(TextureDesc* tex, s32 id, u32 width, u32 height);
void SprtSetBlendMode(u8 value);
s32 SprtSetZMode(u8 enable, s32 func, u8 update);
void SprtOverrideZMode(s32 mode);
void SprtDrawQueue(struct SprtLayer* layer);
void SprtSetLayer(s32 index);
void SprtFlushFrame(void);
void SprtSetTexCoordShift(s32 shift);
void SprtSetProjection(Mtx44 m, GXProjectionType type);
void SprtInitLayers(u8* buf, s32 size, Mtx44 proj, s32 projType, s32 count, u32* handles, u32* sizes);

#endif // !__STATIC_SPRT_H_
