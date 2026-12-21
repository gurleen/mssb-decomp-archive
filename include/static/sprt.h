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

BOOL fn_80036C88(u32* sizes, u32* out);
void fn_800B0D28(u32* value);
void fn_800B0D38(s32 index, s32 mode);
s32 AllocateSprite(s32 index, s32 size);
void fn_800B117C(u8 value);
void fn_800B1188(void);
void DrawNullSprite(struct SprtVtx* verts, s32 count);
void fn_800B12DC(struct SprtVtx* verts, s32 count);
void fn_800B1314(struct SprtVtx* verts, TextureDesc* tex, u32 width, u32 height);
void DrawSprite_TexObj(struct SprtVtx* verts, TextureDesc* tex);
void fn_800B1388(struct SprtVtx* verts);
void fn_800B13C0(Vec* pos, u32* colors, s32 count);
void fn_800B1468(Vec* pos, u32 color, TextureDesc* tex);
// Supply at least four readable positions even for a three-vertex fan.
// The drawing code probes verts[3].pos.x independently of count.
void DrawSprite(s32 prim, struct SprtVtx* verts, s32 count, TextureDesc* tex, u32 width, u32 height);
s32 fn_800B1EBC(TextureDesc* tex, s32 id, u32 width, u32 height);
void fn_800B2160(u8 value);
s32 fn_800B216C(u8 enable, s32 func, u8 update);
void fn_800B21A8(s32 mode);
void fn_800B2240(struct SprtLayer* layer);
void fn_800B24D4(s32 index);
void fn_800B251C(void);
void fn_800B27A4(s32 shift);
void fn_800B27DC(Mtx44 m, GXProjectionType type);
void fn_800B2854(u8* buf, s32 size, Mtx44 proj, s32 projType, s32 count, u32* handles, u32* sizes);

#endif // !__STATIC_SPRT_H_
