#ifndef __CHALLENGE_STAGE_TEST_COLLISION_H_
#define __CHALLENGE_STAGE_TEST_COLLISION_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct Box00B0;
struct Ray00B0;

void StageTestAddCollisionDraw(void);
void StageTestDrawCollision(void);
void DLWriteBoxFaces(struct Box00B0* boxes, s32 idx);
void DLWriteQuad(s32 a, s32 b, s32 c, s32 d, s32 color);
void DLWriteClipMesh(void* mesh);
void DLWritePositionIndexed(Vec* pos, u32 material);
void WritePositionIndexed(Vec* pos);
void DLWriteBoxDiagonal(Vec* line);
u32 ClipPickBox(Vec* line, Vec* out);
void ClipRayTestMesh(struct Ray00B0* ray, void* mesh);
void RelocateHeaderTable(u16* data);

#endif // !__CHALLENGE_STAGE_TEST_COLLISION_H_
