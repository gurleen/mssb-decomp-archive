#include "static/static_80008E00.h"
#include "static/graphic.h"
#include "static/scene.h"
#include "static/static_8000F150.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "static/spani_default.h"
#include "static/particle.h"
#include "static/static_8003A2EC.h"
#include "static/mb_subfunc.h"
#include "static/uitexture.h"
#include "static/sub.h"
#include "Dolphin/gx.h"
#include "Dolphin/vi.h"
#include "Dolphin/dvd.h"
#include "Dolphin/ai.h"
#include "Dolphin/pad.h"
#include "Dolphin/rand.h"
#include "static/dvd_work.h"

extern u8 lbl_803CBBC0;
extern u8 lbl_803CBBC1;
extern u8 lbl_803CBBC2;

extern void* fn_800B0A5C_insertQueue(void (*func)(void), u16 priority);
extern void ModelSystemUpdate(void);

typedef struct MainSave {
    /* 0x000 */ u8 _000[0x1B9];
    /* 0x1B9 */ u8 _1B9;
} MainSave;

u32 lbl_801181A0[2][16] ATTRIBUTE_ALIGN(32);

// MWCC emits the small uninitialized globals in reverse declaration order.
MainSave* lbl_803CBBBC;
void (*lbl_803CBBB8)(s32);
u8 lbl_803CBBB4;
u32 lbl_803CBBB0;
s32 lbl_803CBBAC;
s32 lbl_803CBBA8;
u8 lbl_803CBBA4;
s32 lbl_803CBBA0;

extern void ShadowInitBuffers(s32 arg0);
extern void fn_800A7AD8(void);
extern void DvdSysInit(void);
extern void fn_800A6870(s32 arg0, s32 arg1);
extern void f_initSound(void);
extern void InitControllers(void);
extern void resetAllDrawingStructs_tonop(void);
extern void InitMemoryCard(void);
extern void DrawShadows(s32 arg0);
extern void EffectsReset(void);
extern void CharSelectGridReset(void);
extern void ModelRenderEnabledSlots(void);
extern void ModelRenderShadowMap(void);
extern s32 OSWaitSemaphore(OSSemaphore* sema);
extern OSThread* GXSetCurrentGXThread(void);
extern void ModelDrawAllViews(void);
extern void PadRead(void);
extern s32 UnmuteSound(BOOL (*func)(void));
extern s32 MuteSound(BOOL (*func)(void));
extern u32 MovieGetState(MainSave* save);
extern void MoviePause(MainSave* save);
extern void MoviePlay(MainSave* save, u8 arg1);
extern void RunDrawScripts_with_stack_variables(void);
extern void SprtFlushFrame(void);
extern u8 GetDrawShadows(void);
extern void soundQuit(void);
extern void PadRecalibrateConnected(void);

static inline void updateSave(BOOL active) {
    u32 state;

    if (lbl_803CBBBC != NULL) {
        state = MovieGetState(lbl_803CBBBC);
        if (active && (state == 1 || (state & 0x80000000))) {
            MoviePause(lbl_803CBBBC);
        } else if (!active && MovieGetState(lbl_803CBBBC) == 2) {
            MoviePlay(lbl_803CBBBC, lbl_803CBBBC->_1B9);
        }
    }
}

static inline BOOL checkReset(u8 ready) {
    u16 buttons = lbl_803C77B8[0].held;

    if (lbl_803CBBAC != 0) {
        if ((buttons & 0x1600) != 0x1600) {
            if ((lbl_80366158._20 == 0 || lbl_80366158._23 == 0) && lbl_803CBBB4 >= 5) {
                lbl_80366158._23 = 1;
            }
            lbl_803CBBB0 = 0;
            lbl_803CBBB4++;
        } else if (lbl_80366158._20 != 0 && lbl_80366158._23 != 0) {
            lbl_803CBBB4 = 0;
            lbl_803CBBB0++;
        }
        if (lbl_803CBBB0 >= 30) {
            lbl_803CBBC1 = 1;
        }
    }
    if (lbl_80366158._21 != 0) {
        return TRUE;
    }
    if ((lbl_803CBBC2 != 0 || lbl_803CBBC1 != 0) && OSGetResetButtonState() == 0 &&
        (ready == 0 || lbl_803C6CF8.driveStatus != -1) && lbl_80366158._20 != 0) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x80009180 size:0x55C
void main(void) {
    OSSemaphore* sema;
    u32 prev = 0;
    u8 cur;
    s32 failed;
    u16 token;
    BOOL reset;
    BOOL menu;

    initRenderMode(NULL, 0x40000, 0x10);
    ShadowInitBuffers(1);
    somethingSetTexturePointer();
    fn_800A7AD8();
    DvdSysInit();
    fn_800A6870(1, 0x438);
    StartThreadForReadingFromDisk();
    f_initSound();
    InitControllers();
    resetAllDrawingStructs_tonop();
    GraphicInitDrawList(lbl_801181A0[lbl_803CBBC0], 0x10);
    InitMemoryCard();
    DrawShadows(0);
    SpaniInit();
    SlotTableInit();
    lbl_803CBBC2 = 0;
    lbl_803CBBC1 = 0;
    VISetPostRetraceCallback(PostRetraceCallback);
    lbl_80366158._20 = 0;
    lbl_80366158._23 = 0;
    lbl_80366158._21 = 0;
    lbl_80366158.resetCode = OSGetResetCode();
    minigamesSetSomePointers2();
    ScreenCaptureReset();
    EffectsReset();
    lbl_80366158._28 = 0;
    CharSelectGridReset();
    ResetRankingTables();
    sema = &lbl_803C7420.drawSem;
    do {
        if (prev == 0) {
            ModelRenderEnabledSlots();
            ModelRenderShadowMap();
        }
        GraphicStartDraw(1);
        OSWaitSemaphore(sema);
        GXSetCurrentGXThread();
        if (prev == 0) {
            ModelDrawAllViews();
        }
        GraphicStartDraw(0);
        lbl_803CBBC0 ^= 1;
        PadRead();
        GraphicInitDrawList(lbl_801181A0[lbl_803CBBC0], 0x10);
        cur = CheckDvdError();
        if (prev != cur) {
            if (cur == 0) {
                failed = UnmuteSound(ShouldReset);
                lbl_803CBBA8 = 0;
            } else {
                failed = MuteSound(ShouldReset);
                lbl_803CBBA8 = 1;
            }
            if (failed != 0) {
                break;
            }
        }
        prev = cur;
        updateSave(cur);
        if (cur != 0) {
            DrawDvdErrorScreen(lbl_803CBBA0);
        } else {
            RunDrawScripts_with_stack_variables();
            SprtFlushFrame();
        }
        OSWaitSemaphore(sema);
        GXSetCurrentGXThread();
        ScreenCaptureCopyFrame();
        while (lbl_803C7420.drawing != 0) {
        }
        GXSetCurrentGXThread();
        GXFlush();
        if (GetDrawShadows()) {
            GXColor clear = { 0, 0, 0, 0 };
            GXSetCopyClear(clear, 0xFFFFFF);
        }
        GraphicCopyDisp();
        if (lbl_803CBBB8 != NULL) {
            VISetBlack(TRUE);
            VIFlush();
            VIWaitForRetrace();
            lbl_803CBBB8(GetProgressiveScan());
            VISetBlack(FALSE);
            VIFlush();
            VIWaitForRetrace();
        }
        lbl_803CBBB8 = NULL;
    } while (!checkReset(cur));
    DVDDumpWaitingQueue();
    GXSetCurrentGXThread();
    token = rand();
    GXSetDrawSync(token);
    GXFlush();
    while (token != GXReadDrawSync()) {
    }
    AIRegisterStreamCallback(NULL);
    AIResetStreamSampleCount();
    AISetStreamPlayState(0);
    soundQuit();
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    PadRecalibrateConnected();
    if (lbl_80366158._21 != 0) {
        PADStopMotorHard(0);
        PADStopMotorHard(1);
        PADStopMotorHard(2);
        PADStopMotorHard(3);
        OSResetSystem(TRUE, 0, TRUE);
        return;
    }
    reset = FALSE;
    if (DVDCheckDisk() && lbl_803CBBA8 == 0) {
        reset = TRUE;
    }
    menu = reset == FALSE;
    PADStopMotorHard(0);
    PADStopMotorHard(1);
    PADStopMotorHard(2);
    PADStopMotorHard(3);
    OSResetSystem(menu, (GetProgressiveScan() ? 2 : 0) | 1, FALSE);
}

// .text:0x80009144 size:0x3C
void StartRootTasks(void) {
    fn_800B0A5C_insertQueue(CheckDvdErrorTask, 0x6000);
    fn_800B0A5C_insertQueue(SpaniDrawTask, 0x7000);
}

// .text:0x800090B4 size:0x90
void CheckDvdErrorTask(void) {
    if (CheckDvdError() != 1) {
        ModelSystemUpdate();
    }
}

// .text:0x80009094 size:0x20
void SpaniDrawTask(void) {
    SpaniDrawAll();
}

// .text:0x80009028 size:0x6C
u8 CheckDvdError(void) {
    switch (lbl_803C6CF8.driveStatus) {
    case 0:
        lbl_803CBBA4 = 0;
        break;
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        lbl_803CBBA0 = lbl_803C6CF8.driveStatus;
        lbl_803CBBA4 = 1;
        break;
    }
    return lbl_803CBBA4;
}

// .text:0x80009018 size:0x10
struct MainSave* SetActiveMovie(struct MainSave* save) {
    struct MainSave* old = lbl_803CBBBC;
    lbl_803CBBBC = save;
    return old;
}

// .text:0x8000900C size:0xC
void EnableResetCombo(void) {
    lbl_803CBBAC = 1;
}

// .text:0x80008FD0 size:0x3C
void PostRetraceCallback(u32 retraceCount) {
    if (OSGetResetButtonState() != 0 && lbl_803CBBAC != 0) {
        lbl_803CBBC2 = 1;
    }
}

// .text:0x80008E08 size:0x1C8
BOOL ShouldReset(void) {
    return checkReset(CheckDvdError());
}

// .text:0x80008E00 size:0x8
void SetBlackoutCallback(void (*func)(s32)) {
    lbl_803CBBB8 = func;
}
