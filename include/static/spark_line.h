#ifndef __STATIC_SPARK_LINE_H_
#define __STATIC_SPARK_LINE_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

// Each point draws the common texture and one entry from textures.
typedef struct SparkLineParams {
    /* 0x00 */ s32 file;
    /* 0x04 */ s32 tex;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 taperCount;
    /* 0x10 */ s32 size;
    /* 0x14 */ s32 endSize;
    /* 0x18 */ s32 length;
    /* 0x1C */ s32 offset;
    /* 0x20 */ s32 intensity;
    /* 0x24 */ s32 textures[8];
} SparkLineParams; // size: 0x44

void SpawnParticleLine(Vec* pos, Vec* dir, void* arg);

#endif
