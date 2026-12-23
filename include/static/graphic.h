#ifndef __STATIC_GRAPHIC_H_
#define __STATIC_GRAPHIC_H_

#include "mssbTypes.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"

typedef struct Graphic {
    /* 0x000 */ void* xfb;
    /* 0x004 */ void* fifoBase;
    /* 0x008 */ GXFifoObj* fifo;
    /* 0x00C */ GXRenderModeObj* rmode;
    /* 0x010 */ GXRenderModeObj rmodeObj;
    /* 0x04C */ u32* drawList;
    /* 0x050 */ void* heapLo;
    /* 0x054 */ void* heapHi;
    /* 0x058 */ u32 heapSize;
    /* 0x05C */ OSThreadQueue retraceQueue;
    /* 0x064 */ u8 _064[0x68 - 0x64];
    /* 0x068 */ OSThread drawThread;
    /* 0x380 */ OSThreadQueue drawQueue;
    /* 0x388 */ OSSemaphore drawSem;
    /* 0x394 */ u8 retraceInterval;
    /* 0x395 */ s8 retraceCount;
    /* 0x396 */ volatile u8 drawing;
    /* 0x397 */ u8 field;
} Graphic;

extern Graphic lbl_803C7420;

void GraphicStartDraw(u8 arg0);
void GraphicDrawThread(void);
void GraphicAddToDrawList(s32 index, void* entry);
void GraphicInitDrawList(u32* list, s32 count);
void GraphicCopyDisp(void);
void GraphicSetNtscOverscan(void);
void GraphicApplyRenderMode(s32 arg0);
void initRenderMode(GXRenderModeObj* rmode, u32 fifoSize, s32 overscan);
void GraphicRetraceCallback(u32 retraceCount);

#endif // !__STATIC_GRAPHIC_H_
