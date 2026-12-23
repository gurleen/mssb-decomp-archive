#include "menus/menu_sound.h"
#include "menus/sequence_state.h"
#include "header_rep_data.h"
#include "static/sound_bank.h"
#include "static/sound_system.h"
#include "musyx/seq.h"

typedef struct {
    /* 0x0 */ u16 _0; // sound group
    /* 0x2 */ u16 _2; // song
    /* 0x4 */ u16 _4; // index into lbl_2_bss_D984
} MenuSeqDesc; // size: 0x6

typedef struct {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ f32 _14;
} MenuSfxFadeTaskData;

MenuSeqDesc lbl_2_data_128[2] = {
    { 0x1F, 0x13, 0 },
    { 0x1F, 0x14, 1 },
};
SND_VOICEID lbl_2_data_134 = SND_ID_ERROR;

u8 lbl_2_bss_1C;
f32 lbl_2_bss_18;

extern void* gCurrentTask;

extern bool32 sndSeqGetValid(s32 seqID);

// .text:0x000010FC size:0x34
BOOL MenusPushSoundGroup(u8* arg) {
    PushSoundGroup(0x1F, gSoundSystem.groups[2]);
    return 0;
}

// .text:0x000010AC size:0x50
void MenuSeqInitTable(void** files) {
    s32 i;

    files[0] = (u8*)files[0] + (u32)files;
    files[1] = (u8*)files[1] + (u32)files;
    for (i = 0; i < 4; i++) {
        lbl_2_bss_D974[i] = SND_ID_ERROR;
        lbl_2_bss_D958[i] = -1;
    }
    lbl_2_bss_D984 = files;
}

// .text:0x00001018 size:0x94
void MenuSeqStop(u16 index) {
    if (lbl_2_bss_D974[index] != SND_ID_ERROR) {
        if (sndSeqGetValid(lbl_2_bss_D974[index])) {
            sndSeqVolume(0, 0, lbl_2_bss_D974[index], 1);
            sndSeqStop(lbl_2_bss_D974[index]);
        }
        lbl_2_bss_D974[index] = SND_ID_ERROR;
        lbl_2_bss_D958[index] = -1;
    }
}

// .text:0x00000F64 size:0xB4
void MenuSeqStopAll(void) {
    u16 i;

    for (i = 0; i < 4; i++) {
        MenuSeqStop(i);
    }
}

// .text:0x00000E84 size:0xE0
void MenuSeqRestart(u16 index, s16 song) {
    MenuSeqDesc* seq = &lbl_2_data_128[song];

    MenuSeqStop(index);
    lbl_2_bss_D974[index] = sndSeqPlayEx(seq->_0, seq->_2, lbl_2_bss_D984[seq->_4], NULL, 0);
    lbl_2_bss_D958[index] = song;
}

// .text:0x00000D88 size:0xFC
void MenuSeqPlayIfChanged(u16 index, s16 song) {
    if (song != lbl_2_bss_D958[index] || !sndSeqGetValid(lbl_2_bss_D974[index])) {
        MenuSeqRestart(index, song);
    }
}

// .text:0x00000D08 size:0x80
void MenuSeqSetVolume(u16 index, u16 time, u8 mode) {
    if (lbl_2_bss_D974[index] != SND_ID_ERROR && sndSeqGetValid(lbl_2_bss_D974[index])) {
        sndSeqVolume(0, time, lbl_2_bss_D974[index], mode);
    }
}

// .text:0x00000C74 size:0x94
void MenuSfxSetVolume(u8 volume) {
    if (lbl_2_data_134 != SND_ID_ERROR && lbl_2_data_134 == sndFXCheck(lbl_2_data_134)) {
        sndFXCtrl(lbl_2_data_134, SND_MIDICTRL_VOLUME, volume);
    } else {
        lbl_2_bss_18 = volume;
    }
}

// .text:0x00000C18 size:0x5C
void MenuSfxKeyOff(void) {
    if (lbl_2_data_134 != SND_ID_ERROR && lbl_2_data_134 == sndFXCheck(lbl_2_data_134)) {
        sndFXKeyOff(lbl_2_data_134);
        lbl_2_data_134 = SND_ID_ERROR;
    }
}

// .text:0x00000B38 size:0xE0
void MenuSfxFadeTask(void) {
    lbl_2_bss_18 += ((MenuSfxFadeTaskData*)gCurrentTask)->_14;
    if (lbl_2_bss_18 < 0.0f) {
        lbl_2_bss_18 = 0.0f;
    }
    sndFXCtrl(lbl_2_data_134, SND_MIDICTRL_VOLUME, lbl_2_bss_18);
    if (lbl_2_bss_18 == 0.0f) {
        lbl_2_bss_1C = 0;
        MenuSfxKeyOff();
        RemoveQueue();
    }
}

// .text:0x00000A70 size:0xC8
void MenuSfxFadeOutStart(u16 frames) {
    MenuSfxFadeTaskData* task;

    if (!lbl_2_bss_1C && lbl_2_data_134 != SND_ID_ERROR && lbl_2_data_134 == sndFXCheck(lbl_2_data_134)) {
        task = InsertQueue(MenuSfxFadeTask, 0x8000);
        if (frames == 0) {
            frames = 1;
        }
        task->_14 = -lbl_2_bss_18 / frames;
        lbl_2_bss_1C = 1;
    }
}
