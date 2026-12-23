#include "static/static_80069A68.h"
#include "static/aram_queue.h"
#include "static/static_80021188.h"
#include "static/sound_bank.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
#include "static/spani_default.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "static/sub.h"
#include "Dolphin/vi.h"
#include "musyx/musyx.h"
#include "static/graphic.h"
#include "static/dvd_work.h"

typedef struct TexBank {
    /* 0x00 */ u32 _00;
    /* 0x04 */ TextureDesc tex[1];
} TexBank;

typedef struct FadeParams {
    /* 0x00 */ s32 _00;
    /* 0x04 */ void (*draw)(struct FadeParams* params);
    /* 0x08 */ s32 mode;
    /* 0x0C */ TexBank* bank;
    /* 0x10 */ s32 index;
    /* 0x14 */ s32 index2;
    /* 0x18 */ f32 alpha;
    /* 0x1C */ f32 alpha2;
} FadeParams;

typedef struct SceneTask {
    union {
        SoundTaskState sound;
        struct {
            /* 0x00 */ void (*func)(void);
            /* 0x04 */ u8 _04[0xC - 0x4];
            /* 0x0C */ struct SceneTask* parent;
            /* 0x10 */ s16 _10;
            /* 0x12 */ u16 priority;
        };
    };
    union {
        /* 0x14 */ u16 _14;
        /* 0x14 */ u32* texFile;
    };
    /* 0x18 */ struct FadeParams* fades;
    /* 0x1C */ void* _1C;
    /* 0x20 */ void* _20;
    /* 0x24 */ void* _24;
    /* 0x28 */ u32* sabFile;
    /* 0x2C */ u8 _2C[0x30 - 0x2C];
    /* 0x30 */ SND_VOICEID voice;
    /* 0x34 */ s16 state;
    /* 0x36 */ u16 _36;
    /* 0x38 */ u8 _38;
    /* 0x39 */ u8 _39;
    /* 0x3A */ u8 _3A;
    /* 0x3B */ u8 _3B;
    /* 0x3C */ s8 _3C;
} SceneTask;

typedef struct SceneObj {
    /* 0x00 */ u8 _00[0x54];
    /* 0x54 */ u32 flags;
    /* 0x58 */ u8 _58[0x5C - 0x58];
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x68 - 0x60];
    /* 0x68 */ u8 _68;
} SceneObj;

typedef struct SceneObjSlot {
    /* 0x0 */ SceneObj* obj;
    /* 0x4 */ u32 _4;
} SceneObjSlot;

extern SceneTask* gCurrentTask;
extern SceneObjSlot gSlotTable[];
extern u8 gFrameBufferIndex;
extern u8 gSfxVolumes[];

s32 lbl_803CB8D8 = 1;
GXColor lbl_803CB8DC = { 0, 0, 0, 0 };
GXRenderModeObj* lbl_803CBD34;
void* lbl_803CBD30;

static GXRenderModeObj lbl_80109250 = {
    VI_TVMODE_NTSC_INT, 608, 448, 448, 27, 16, 666, 448, VI_XFBMODE_DF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 8, 8, 10, 12, 10, 8, 8 },
};
static GXRenderModeObj lbl_8010928C = {
    2, 608, 448, 448, 27, 16, 666, 448, VI_XFBMODE_SF, GX_FALSE, GX_FALSE,
    { { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 }, { 6, 6 } },
    { 0, 0, 21, 22, 21, 0, 0 },
};
static u32 lbl_801092C8[4] = { 0x0, 0x5233458, 0x12000, 0x5233458 };
static u32 lbl_801092D8[4] = { 0x40B, 0x40078660, 0x6C7B000, 0x1AF54 };
static u32 lbl_801092E8[4] = { 0x40B, 0x4006C850, 0x6C96000, 0x2C884 };
static u32 lbl_801092F8[32] = { 0x1, 0x0, 0x0, 0xFFFFFFFF, 0x21400FF, 0x16000000, 0x0, 0x10000, 0x0, 0x0, 0x0, 0xFFFFFFFF, 0x3140000, 0x16000000, 0x0, 0x10001, 0x2, 0x0, 0x0, 0xFFFFFFFF, 0x3020000, 0x16000000, 0x0, 0x10001, 0x30000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
static u32 lbl_80109378[16] = { 0x3, 0x0, 0x0, 0xFFFFFFFF, 0x30100FF, 0x16000000, 0x0, 0x0, 0x30000, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };
static SoundBankLoad lbl_801093B8 = { 0x2F, fn_80069A68, NULL };

extern void SetBlackoutCallback(void (*func)(s32));
extern void EnableResetCombo(void);
extern void GraphicApplyRenderMode(s32 arg0);
extern void SetActiveMovie(void* arg0);
extern void MovieUpdateFrameTask(void);
extern void MovieSetBuffer(void* arg0, void* arg1);
extern u32 MovieGetBufferSize(void* arg0);
extern s32 MovieIsStopped(void* arg0);
extern void MovieStop(void* arg0);
extern void MoviePlay(void* arg0, s32 arg1);
extern void MovieClose(void* arg0);
extern s32 MovieIsOpen(void);
extern s32 MovieOpen(void* arg0, void* arg1, s32 arg2, s32 arg3);
extern void MovieQuit(void);
extern void MovieInit(void* arg0, u32 arg1);
extern s32 ARAMTransfer(void* src, void* dst, s32 arg2, s32 arg3);
extern void convertTextureHeader(void* tex);
extern BOOL LoadQueuePump(void);
extern void changeScene(u8 scene, s16 arg1);
extern void fn_800B0A14_removeQueue(void);
extern void* fn_800B0A5C_insertQueue(void (*func)(void), u16 priority);

// .text:0x8006C0D0 size:0x30
void BootScreensStart(void) {
    fn_800B0A5C_insertQueue(BootScreensLoadTask, gCurrentTask->priority);
}

// .text:0x8006C088 size:0x48
void SwitchRenderMode(s32 alt) {
    GXRenderModeObj* mode;

    if (alt != 0) {
        mode = &lbl_8010928C;
    } else {
        mode = &lbl_80109250;
    }
    lbl_803CBD34 = mode;
    VIConfigure(mode);
    VIFlush();
    VIWaitForRetrace();
    VIWaitForRetrace();
}

// .text:0x8006BE00 size:0x288
void BootScreensLoadTask(void) {
    SceneTask* task = gCurrentTask;

    switch (task->state) {
    case 0:
        if ((task->_3A = gScreenFade._13) != 0) {
            changeScene(1, 6);
        }
        GXSetCopyClear(lbl_803CB8DC, 0xFFFFFF);
        task->_36 = 0;
        task->fades = HeapAllocHigh(0x20, 0x40);
        task->sabFile = HeapAllocHigh(0x20, lbl_801092E8[1] & 0x0FFFFFFF);
        ARAMTransfer(lbl_801092E8, task->sabFile, 0, 0);
        task->state++;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            task->sabFile[0] += (u32)task->sabFile;
            task->sabFile[1] += (u32)task->sabFile;
            SpaniRegister((void*)task->sabFile[1], (void*)task->sabFile[0], 0x16);
            task->texFile = HeapAllocHigh(0x20, lbl_801092D8[1] & 0x0FFFFFFF);
            ARAMTransfer(lbl_801092D8, task->texFile, 0, 0);
            task->state++;
        }
        break;
    case 2:
        if (task->_36 != 0) {
            task->_36--;
        } else if ((task->_3A == 0 || gScreenFade._12 != 0) && gDvdSys.transfer.idle == 1) {
            if (gSystem._29 == 0 || gSystem._29 == 1) {
                SetBlackoutCallback(SwitchRenderMode);
            }
            lbl_801093B8.owner = &gCurrentTask->sound;
            LoadSoundFile(&lbl_801093B8);
            task->texFile[0] += (u32)task->texFile;
            convertTextureHeader((void*)task->texFile[0]);
            task->state = 0;
            task->_38 = 0;
            task->_39 = 0;
            switch (gSystem._29) {
            case 0:
                gCurrentTask->func = BootWaitScreenTask;
                break;
            case 1:
                gCurrentTask->func = BootLogoScreensTask;
                break;
            case 2:
                gCurrentTask->func = BootFlowTask;
                break;
            }
        }
        break;
    }
}

// .text:0x8006BB60 size:0x2A0
void BootWaitScreenTask(void) {
    SceneTask* task = gCurrentTask;

    LoadQueuePump();
    switch (task->state) {
    case 0:
        if (++task->_38 == 30) {
            task->_36 = 90;
            task->state++;
        }
        break;
    case 1:
        if (task->_36-- == 0) {
            EnableResetCombo();
            gSystem._20 = 1;
            task->_36 = 3480;
            task->state++;
        }
        break;
    case 2:
    case 3:
        if (task->state == 2 && ++task->_39 == 30) {
            task->state = 3;
        } else if (task->state == 3 && --task->_39 == 0) {
            task->state = 2;
        }
        if (--task->_36 == 0 || gPadStates[0].held != 0) {
            task->state = 4;
        }
        break;
    case 4:
        if (--task->_38 == 0) {
            task->state = 0;
            gCurrentTask->func = BootLogoScreensTask;
        }
        break;
    }
    task->fades[gFrameBufferIndex].mode = 0;
    task->fades[gFrameBufferIndex].bank = (TexBank*)task->texFile[0];
    task->fades[gFrameBufferIndex].index = 6;
    task->fades[gFrameBufferIndex].alpha = task->_38 / 30.0f;
    task->fades[gFrameBufferIndex].index2 = 7;
    task->fades[gFrameBufferIndex].alpha2 = task->_39 / 30.0f * task->_38 / 30.0f;
    task->fades[gFrameBufferIndex]._00 = 0;
    task->fades[gFrameBufferIndex].draw = BootFadeDraw;
    GraphicAddToDrawList(0, &task->fades[gFrameBufferIndex]);
}

// .text:0x8006B78C size:0x3D4
void BootLogoScreensTask(void) {
    s32 busy = 1;
    SceneTask* task = gCurrentTask;
    s16 state = task->state;

    switch (state) {
    case 0:
        EnableResetCombo();
        gSystem._20 = 1;
    case 3:
    case 6:
        if (++task->_38 == 30) {
            task->_36 = 60;
            task->state++;
        }
        break;
    case 1:
    case 4:
    case 7:
        if (task->_36 != 0) {
            task->_36--;
        } else {
            task->state++;
        }
        break;
    case 8:
        busy = 0;
    case 2:
    case 5:
        if (task->_38 != 0) {
            busy = 1;
            task->_38--;
        } else if (state != 8 || gDvdSys.transfer.idle == 1) {
            task->state++;
        }
        break;
    }
    if (busy != 0) {
        LoadQueuePump();
    }
    if (task->state == 9) {
        task->_36 = 0;
        task->state = 0;
        SetBlackoutCallback(GraphicApplyRenderMode);
        gCurrentTask->func = OpeningMovieTask;
        return;
    }
    switch (task->state) {
    case 6:
    case 7:
    case 8:
        task->fades[gFrameBufferIndex].mode = 3;
        task->fades[gFrameBufferIndex].bank = (TexBank*)task->texFile[0];
        task->fades[gFrameBufferIndex].index = 0;
        task->fades[gFrameBufferIndex].alpha = task->_38 / 30.0f;
        task->fades[gFrameBufferIndex]._00 = 0;
        task->fades[gFrameBufferIndex].draw = BootFadeDraw;
        GraphicAddToDrawList(0, &task->fades[gFrameBufferIndex]);
        break;
    case 3:
    case 4:
    case 5:
        task->fades[gFrameBufferIndex].mode = 2;
        task->fades[gFrameBufferIndex].bank = (TexBank*)task->texFile[0];
        task->fades[gFrameBufferIndex].index = 2;
        task->fades[gFrameBufferIndex].alpha = task->_38 / 30.0f;
        task->fades[gFrameBufferIndex]._00 = 0;
        task->fades[gFrameBufferIndex].draw = BootFadeDraw;
        GraphicAddToDrawList(0, &task->fades[gFrameBufferIndex]);
        break;
    case 0:
    case 1:
    case 2:
        task->fades[gFrameBufferIndex].mode = 1;
        task->fades[gFrameBufferIndex].bank = (TexBank*)task->texFile[0];
        task->fades[gFrameBufferIndex].index = 1;
        task->fades[gFrameBufferIndex].alpha = task->_38 / 30.0f;
        task->fades[gFrameBufferIndex]._00 = 0;
        task->fades[gFrameBufferIndex].draw = BootFadeDraw;
        GraphicAddToDrawList(0, &task->fades[gFrameBufferIndex]);
        break;
    }
}

// .text:0x8006B668 size:0x124
void BootFlowTask(void) {
    SceneTask* task = gCurrentTask;

    if (gLoadQueue._1E9 == 0 && task->state != 6) {
        LoadQueuePump();
    }
    switch (task->state) {
    case 0:
        if (task->_10 != 0) {
            SlotTaskCreate(fn_800B0A5C_insertQueue(BootScreenSpriteTask, gCurrentTask->priority), (struct SpaniDesc*)lbl_801092F8);
            changeScene(3, 0);
            task->_38 = 0;
            task->_36 = 1;
            task->state++;
        }
        break;
    case 5:
        if (gCurrentTask->_3B != 0) {
            task->state = 0;
            gCurrentTask->func = OpeningMovieTask;
        }
        break;
    case 4:
    case 6:
        if (gCurrentTask->_3B != 0) {
            task->state = 0;
            gCurrentTask->func = fn_8006AF6C;
        }
        break;
    }
}

// .text:0x8006B230 size:0x438
void BootScreenSpriteTask(void) {
    SceneTask* task = gCurrentTask;
    SceneTask* parent = task->parent;
    s32 i;

    switch (parent->state) {
    case 1:
        if (parent->_36 != 0) {
            parent->_36 = 0;
            changeScene(1, 6);
            gSlotTable[task->_14].obj->flags |= 2;
            gSlotTable[task->_14 + 1].obj->_5C = 0;
            gSlotTable[task->_14 + 2].obj->_5C = 0;
            gSlotTable[task->_14 + 1].obj->flags |= 2;
            gSlotTable[task->_14 + 2].obj->flags |= 2;
            gSlotTable[task->_14 + 1].obj->_68 = 0;
            gSlotTable[task->_14 + 2].obj->_68 = 0;
        } else if (gScreenFade._12 != 0) {
            gSlotTable[task->_14 + 1].obj->_68 = 1;
            gSlotTable[task->_14 + 2].obj->_68 = 1;
            parent->_3C = 8;
            parent->voice = sndFXStartEx(0x318, 110, 0xFF, 0);
            parent->_36 = 300;
            parent->state++;
        }
        break;
    case 2:
        if ((gSlotTable[task->_14 + 2].obj->_5C >> 16) == 100) {
            parent->state++;
        }
        break;
    case 3:
        if (gPadStates[0].pressed & 0x1100) {
            for (i = 0; i < 4; i++) {
                if (gPadStates[i].pressed & 0x1100) {
                    gSystem._27 = i;
                    break;
                }
            }
            parent->state = 4;
            sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        } else if (sndFXCheck(parent->voice) == SND_ID_ERROR) {
            if (lbl_803CB8D8 != 0) {
                parent->state = 6;
            } else {
                parent->state = 5;
            }
            lbl_803CB8D8 ^= 1;
        }
        if (parent->state != 3) {
            gSlotTable[task->_14 + 1].obj->_68 = 0;
            gSlotTable[task->_14 + 2].obj->_68 = 0;
            gSlotTable[task->_14].obj->_5C = 0;
            gSlotTable[task->_14].obj->_68 = 1;
        }
        break;
    case 4:
    case 5:
    case 6:
        if (sndFXCheck(parent->voice) != SND_ID_ERROR) {
            if (parent->_3C > 0 && sndFXCtrl(parent->voice, 7, --parent->_3C * 110 / 8) != 0) {
                break;
            }
            if (parent->_3C >= 0) {
                parent->_3C = -1;
                sndFXKeyOff(parent->voice);
            }
        }
        if ((gSlotTable[task->_14].obj->_5C >> 16) == 20) {
            SlotTaskRelease((struct SpaniTask*)task);
            switch (parent->state) {
            case 4:
                PopSoundGroup();
                FreeSoundFile(0x2F);
                HeapFreeHigh(parent->texFile);
                SpaniUnregister(0x16);
                HeapFreeHigh(parent->sabFile);
                HeapFreeHigh(parent->fades);
                parent->_3B = 2;
                break;
            case 5:
                parent->_3B = 1;
                break;
            case 6:
                PopSoundGroup();
                FreeSoundFile(0x2F);
                PopSoundGroup();
                FreeSoundFile(0x25);
                HeapFreeHigh(parent->texFile);
                SpaniUnregister(0x16);
                HeapFreeHigh(parent->sabFile);
                HeapFreeHigh(parent->fades);
                parent->_3B = 3;
                break;
            }
            fn_800B0A14_removeQueue();
        }
        break;
    }
}

// .text:0x8006AF9C size:0x294
void OpeningMovieTask(void) {
    SceneTask* task = gCurrentTask;

    switch (task->state) {
    case 0:
        task->_38 = 0;
        task->_36 = 0;
        task->_1C = _OSAllocFromHeap(0x20, 0x1C0);
        memset(task->_1C, 0, 0x1C0);
        task->_20 = _OSAllocFromHeap(0x20, 0x400000);
        MovieInit(task->_20, 0x400000);
        task->state++;
        break;
    case 1:
        if (MovieOpen(lbl_801092C8, task->_1C, 0, 0) != 0) {
            SetActiveMovie(task->_1C);
            task->state++;
        }
        break;
    case 2:
        if (MovieIsOpen() != 0) {
            u32 size = MovieGetBufferSize(task->_1C);

            task->_24 = _OSAllocFromHeap(0x20, size);
            MovieSetBuffer(task->_1C, task->_24);
            MoviePlay(task->_1C, 1);
            task->state++;
        }
        break;
    case 3:
        if (gPadStates[0].repeat & 0x1000) {
            task->state = 5;
            break;
        }
    case 4:
        if (MovieIsStopped(task->_1C) != 0) {
            SetActiveMovie(NULL);
            MovieClose(task->_1C);
            MovieQuit();
            HeapFreeLow(task->_24);
            HeapFreeLow(task->_20);
            HeapFreeLow(task->_1C);
            task->state = 0;
            gCurrentTask->_3B = 0;
            gCurrentTask->func = BootFlowTask;
            return;
        }
        break;
    case 5:
        if (++task->_38 == 30) {
            MovieStop(task->_1C);
            task->state = 4;
        }
        break;
    }
    if (task->state >= 3) {
        MovieUpdateFrameTask();
    }
    if (task->_38 != 0) {
        task->fades[gFrameBufferIndex].mode = 4;
        task->fades[gFrameBufferIndex].alpha = task->_38;
        task->fades[gFrameBufferIndex]._00 = 0;
        task->fades[gFrameBufferIndex].draw = BootFadeDraw;
        GraphicAddToDrawList(14, &task->fades[gFrameBufferIndex]);
    }
}

// .text:0x8006AF6C size:0x30
void fn_8006AF6C(void) {
    if (gCurrentTask->_3B == 0) {
        fn_800B0A14_removeQueue();
    }
}

// .text:0x8006AC24 size:0x348
void BootFadeDraw(FadeParams* params) {
    switch (params->mode) {
    case 0: {
        Mtx mv;
        Mtx44 proj;

        PSMTXIdentity(mv);
        C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(mv, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_80069BDC(params->bank, params->index, params->alpha, params->index2, params->alpha2);
        break;
    }
    case 1: {
        Mtx mv;
        Mtx44 proj;

        PSMTXIdentity(mv);
        C_MTXOrtho(proj, -23.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(mv, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_8006A824(params->bank, params->index, params->alpha);
        break;
    }
    case 2: {
        Mtx mv;
        Mtx44 proj;

        PSMTXIdentity(mv);
        C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(mv, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_8006A500(params->bank, params->index, params->alpha);
        break;
    }
    case 3: {
        Mtx mv;
        Mtx44 proj;

        PSMTXIdentity(mv);
        C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 608.0f, -100.0f, 100.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(mv, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        fn_8006A194(params->bank, params->index, params->alpha);
        break;
    }
    case 4: {
        Mtx mv;
        Mtx44 proj;

        PSMTXIdentity(mv);
        C_MTXOrtho(proj, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 1.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        GXLoadPosMtxImm(mv, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        gOz_GXSetTexture(GX_PASSCLR, 0, 0);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(0.0f, 0.0f, -0.5f);
        GXColor4u8(0, 0, 0, 255.0f * params->alpha / 30.0f);
        GXPosition3f32(640.0f, 0.0f, -0.5f);
        GXColor4u8(0, 0, 0, 255.0f * params->alpha / 30.0f);
        GXPosition3f32(640.0f, 448.0f, -0.5f);
        GXColor4u8(0, 0, 0, 255.0f * params->alpha / 30.0f);
        GXPosition3f32(0.0f, 448.0f, -0.5f);
        GXColor4u8(0, 0, 0, 255.0f * params->alpha / 30.0f);
        break;
    }
    }
}

// .text:0x8006A824 size:0x400
void fn_8006A824(TexBank* bank, s32 index, f32 alpha) {
    f32 c;

    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale((f32)lbl_80109250.xfbHeight / (f32)lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 608, 448);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&bank->tex[index], GX_TEXMAP0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR1A1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_C0, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTevStages(2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    c = 220.0f * alpha;
    GXPosition3s16(117, 154, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(493, 154, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(493, 258, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(117, 257, 0);
    GXColor1u32(0);
    GXColor4u8(c, 0, 0, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x8006A500 size:0x324
void fn_8006A500(TexBank* bank, s32 index, f32 alpha) {
    u32 halfW;
    u32 halfH;
    f32 c;

    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale((f32)lbl_80109250.xfbHeight / (f32)lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 608, 448);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&bank->tex[index], GX_TEXMAP0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTevStages(1);
    halfW = bank->tex[index].width / 2u;
    halfH = bank->tex[index].height / 2u;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    c = 255.0f * alpha;
    GXPosition3s16(304 - halfW, 224 - halfH, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(halfW + 304, 224 - halfH, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(halfW + 304, halfH + 224, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(304 - halfW, halfH + 224, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x8006A194 size:0x36C
void fn_8006A194(TexBank* bank, s32 index, f32 alpha) {
    f32 c;

    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale((f32)lbl_80109250.xfbHeight / (f32)lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 608, 448);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&bank->tex[index], GX_TEXMAP0, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_RASC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTevStages(1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    c = 255.0f * alpha;
    GXPosition3s16(189, 150, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(421, 150, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(421, 262, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(189, 262, 0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x80069BDC size:0x5B8
void fn_80069BDC(TexBank* bank, s32 index, f32 alpha, s32 index2, f32 alpha2) {
    f32 c;

    GXSetDispCopySrc(0, 0, lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyDst(lbl_80109250.fbWidth, lbl_80109250.efbHeight);
    GXSetDispCopyYScale((f32)lbl_80109250.xfbHeight / (f32)lbl_80109250.efbHeight);
    GXSetScissor(0, 0, 608, 448);
    GXSetViewport(0.0f, 0.0f, 608.0f, 448.0f, -1.0f, 1.0f);
    SetDisplayStateTexture(&bank->tex[index], GX_TEXMAP0, 0);
    SetDisplayStateTexture(&bank->tex[index2], GX_TEXMAP1, 1);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_U16, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_CLR1, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(2);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR1A1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_C0, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_TEXA, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTevStages(2);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    c = 255.0f * alpha;
    GXPosition3s16(0, 0, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(608, 0, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(608, 448, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(0, 448, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 1);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR1A1);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    c = 255.0f * alpha2;
    GXPosition3s16(0, 359, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 0);
    GXPosition3s16(608, 359, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 0);
    GXPosition3s16(608, 407, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(1, 1);
    GXPosition3s16(0, 407, 0);
    GXColor1u32(0);
    GXColor4u8(c, c, c, 255);
    GXTexCoord2u8(0, 1);
}

// .text:0x80069B68 size:0x74
s32 LoadingSpriteStart(void) {
    if (SpaniLoad(lbl_801092E8, 0x16) != 0) {
        lbl_803CBD30 = fn_800B0A5C_insertQueue(LoadingSpriteTask, gCurrentTask->priority);
        SlotTaskCreate(lbl_803CBD30, (struct SpaniDesc*)lbl_80109378);
        gSystem._2A = 0;
        return 1;
    }
    return 0;
}

// .text:0x80069B08 size:0x60
void LoadingSpriteTask(void) {
    SceneTask* task = gCurrentTask;

    if (gSystem._2A != 0) {
        gSlotTable[task->_14].obj->_5C = 0;
        gSlotTable[task->_14].obj->flags |= 2;
        gCurrentTask->func = LoadingSpriteWaitEnd;
    }
}

// .text:0x80069AD4 size:0x34
void LoadingSpriteWaitEnd(void) {
    if (gSystem._2A == 2) {
        fn_800B0A14_removeQueue();
    }
}

// .text:0x80069A98 size:0x3C
void LoadingSpriteRelease(void) {
    SlotTaskRelease(lbl_803CBD30);
    lbl_803CBD30 = NULL;
    gSystem._2A = 2;
}

// .text:0x80069A68 size:0x30
void fn_80069A68(SoundBankLoad* load, SoundGroupData* data) {
    PushSoundGroup(0x35, gSoundSystem.groups[0x2F]);
}
