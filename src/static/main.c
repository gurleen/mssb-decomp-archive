#include "static/main.h"
#include "static/graphic.h"
#include "static/scene.h"
#include "static/text.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "static/spani_default.h"
#include "static/particle.h"
#include "static/mcard_tasks.h"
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
#include "static/model.h"
#include "C3/shadow_state.h"
#include "C3/shadow.h"
#include "static/bitmap_font.h"
#include "static/dvdsys.h"
#include "static/pad_read.h"
#include "static/character_effects.h"
#include "static/char_select.h"
#include "static/movie.h"
#include "static/sprt.h"
#include "static/sound.h"
#include "static/task.h"
#include "static/task_queue.h"

extern u8 gFrameBufferIndex;
extern u8 lbl_803CBBC1;
extern u8 lbl_803CBBC2;


typedef struct MainSave {
    /* 0x000 */ u8 _000[0x1B9];
    /* 0x1B9 */ u8 _1B9;
} MainSave;

u32 lbl_801181A0[2][16] ATTRIBUTE_ALIGN(32);

// MWCC emits the small uninitialized globals in reverse declaration order.
MainSave* gActiveMovie;
void (*gBlackoutCallback)(s32);
u8 lbl_803CBBB4;
u32 lbl_803CBBB0;
s32 gResetComboEnabled;
s32 lbl_803CBBA8;
u8 gDvdErrorActive;
s32 gDvdErrorCode;

extern void f_initSound(void);
extern void InitMemoryCard(void);
#ifdef __MWERKS__
extern s32 UnmuteSound(BOOL (*func)(void)); // passes an argument the function ignores
#else
extern s32 UnmuteSound(void);
#define UnmuteSound(func) UnmuteSound()
#endif
#ifdef __MWERKS__
extern s32 MuteSound(BOOL (*func)(void)); // passes an argument the function ignores
#else
extern s32 MuteSound(void);
#define MuteSound(func) MuteSound()
#endif

static inline void updateSave(BOOL active) {
    u32 state;

    if (gActiveMovie != NULL) {
        state = MovieGetState((struct MoviePlayer*)gActiveMovie);
        if (active && (state == 1 || (state & 0x80000000))) {
            MoviePause((struct MoviePlayer*)gActiveMovie);
        } else if (!active && MovieGetState((struct MoviePlayer*)gActiveMovie) == 2) {
            MoviePlay((struct MoviePlayer*)gActiveMovie, gActiveMovie->_1B9);
        }
    }
}

static inline BOOL checkReset(u8 ready) {
    u16 buttons = gPadStates[0].held;

    if (gResetComboEnabled != 0) {
        if ((buttons & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) !=
            (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
            if ((gSystem._20 == 0 || gSystem._23 == 0) && lbl_803CBBB4 >= 5) {
                gSystem._23 = 1;
            }
            lbl_803CBBB0 = 0;
            lbl_803CBBB4++;
        } else if (gSystem._20 != 0 && gSystem._23 != 0) {
            lbl_803CBBB4 = 0;
            lbl_803CBBB0++;
        }
        if (lbl_803CBBB0 >= 30) {
            lbl_803CBBC1 = 1;
        }
    }
    if (gSystem._21 != 0) {
        return TRUE;
    }
    if ((lbl_803CBBC2 != 0 || lbl_803CBBC1 != 0) && OSGetResetButtonState() == 0 &&
        (ready == 0 || gDvdSys.driveStatus != DVD_STATE_FATAL_ERROR) && gSystem._20 != 0) {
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
    InitBitmapFont();
    DvdSysInit();
    DvdSysSetTimeout(1, 0x438);
    StartThreadForReadingFromDisk();
    f_initSound();
    InitControllers();
    resetAllDrawingStructs_tonop();
    GraphicInitDrawList(lbl_801181A0[gFrameBufferIndex], 0x10);
    InitMemoryCard();
    DrawShadows(0);
    SpaniInit();
    SlotTableInit();
    lbl_803CBBC2 = 0;
    lbl_803CBBC1 = 0;
    VISetPostRetraceCallback(PostRetraceCallback);
    gSystem._20 = 0;
    gSystem._23 = 0;
    gSystem._21 = 0;
    gSystem.resetCode = OSGetResetCode();
    minigamesSetSomePointers2();
    ScreenCaptureReset();
    EffectsReset();
    gSystem._28 = 0;
    CharSelectGridReset();
    ResetRankingTables();
    sema = &gGraphic.drawSem;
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
        gFrameBufferIndex ^= 1;
        PadRead();
        GraphicInitDrawList(lbl_801181A0[gFrameBufferIndex], 0x10);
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
            DrawDvdErrorScreen(gDvdErrorCode);
        } else {
            RunDrawScripts_with_stack_variables();
            SprtFlushFrame();
        }
        OSWaitSemaphore(sema);
        GXSetCurrentGXThread();
        ScreenCaptureCopyFrame();
        while (gGraphic.drawing != 0) {
        }
        GXSetCurrentGXThread();
        GXFlush();
        if (GetDrawShadows()) {
            GXColor clear = { 0, 0, 0, 0 };
            GXSetCopyClear(clear, 0xFFFFFF);
        }
        GraphicCopyDisp();
        if (gBlackoutCallback != NULL) {
            VISetBlack(TRUE);
            VIFlush();
            VIWaitForRetrace();
            gBlackoutCallback(GetProgressiveScan());
            VISetBlack(FALSE);
            VIFlush();
            VIWaitForRetrace();
        }
        gBlackoutCallback = NULL;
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
    if (gSystem._21 != 0) {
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
    InsertQueue(CheckDvdErrorTask, 0x6000);
    InsertQueue(SpaniDrawTask, 0x7000);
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
    switch (gDvdSys.driveStatus) {
    case DVD_STATE_END:
        gDvdErrorActive = 0;
        break;
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_RETRY:
        gDvdErrorCode = gDvdSys.driveStatus;
        gDvdErrorActive = 1;
        break;
    }
    return gDvdErrorActive;
}

// .text:0x80009018 size:0x10
struct MainSave* SetActiveMovie(struct MainSave* save) {
    struct MainSave* old = gActiveMovie;
    gActiveMovie = save;
    return old;
}

// .text:0x8000900C size:0xC
void EnableResetCombo(void) {
    gResetComboEnabled = 1;
}

// .text:0x80008FD0 size:0x3C
void PostRetraceCallback(u32 retraceCount) {
    if (OSGetResetButtonState() != 0 && gResetComboEnabled != 0) {
        lbl_803CBBC2 = 1;
    }
}

// .text:0x80008E08 size:0x1C8
BOOL ShouldReset(void) {
    return checkReset(CheckDvdError());
}

// .text:0x80008E00 size:0x8
void SetBlackoutCallback(void (*func)(s32)) {
    gBlackoutCallback = func;
}
