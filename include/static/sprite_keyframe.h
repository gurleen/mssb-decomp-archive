#ifndef __STATIC_SPRITE_KEYFRAME_H_
#define __STATIC_SPRITE_KEYFRAME_H_

#include "mssbTypes.h"
#include "static/bezier.h"
#include "Dolphin/mtx.h"

struct RelocHeader;
struct SpriteDesc;
struct SpriteKey;
struct SpritePalette;
struct SpriteVerts;

void InterpolateBezierKeys(InterpPoint* out, BezierKey* a, BezierKey* b, f32 t);
void interpolatePointsBezier_Vec2s(InterpPoint* out, BezierVec2s* p0, BezierVec2s* p1, BezierVec2s* p2, BezierVec2s* p3, u32 mode, f32 t);
s32 BlendSpriteKey2(Mtx out, struct SpriteVerts* verts, struct SpriteKey* key, struct SpriteKey* next, InterpPoint* pt, f32 t, f32 z);
s32 BlendSpriteKey(Mtx out, struct SpriteVerts* verts, struct SpriteDesc* key, struct SpriteDesc* next, struct SpritePalette* pal, InterpPoint* pt, f32 t);
void FixupFileOffsets(struct RelocHeader* hdr);

#endif // !__STATIC_SPRITE_KEYFRAME_H_
