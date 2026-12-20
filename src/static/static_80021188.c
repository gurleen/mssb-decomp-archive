#include "static/static_80021188.h"
#include "static/static_80021AC8.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "Unknown/File_0x800a64e0.h"
#include "string.h"
#include "static/sound_bank.h"
#include "static/sound.h"

typedef struct SoundTask {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ SoundTaskState* owner;
    /* 0x10 */ s16 state;
    /* 0x12 */ u8 _12[2];
    /* 0x14 */ SoundGroupCallback callback;
    /* 0x18 */ u8 step;
    /* 0x19 */ u8 group;
    /* 0x1A */ u8 arg;
} SoundTask;

extern struct {
    /* 0x00 */ u8 _00[0x23];
    /* 0x23 */ u8 _23;
    /* 0x24 */ u8 _24;
} gameInitOptions;

extern SoundTaskState* lbl_803CC1B8;
extern struct {
    /* 0x000 */ u8 _000[0x715];
    /* 0x715 */ s8 _715;
} lbl_803C6CF8;

SoundFile lbl_800EF508[0x30] = {
    { 0, 0x0002B060, 0x07742000, 0x0002B060 },
    { 0, 0x00415EA0, 0x0776D800, 0x00415EA0 },
    { 0, 0x00103340, 0x07B83800, 0x00103340 },
    { 0, 0x0029D520, 0x07C87000, 0x0029D520 },
    { 0, 0x001364E0, 0x07F24800, 0x001364E0 },
    { 0, 0x0002BB40, 0x0805B000, 0x0002BB40 },
    { 0, 0x00028800, 0x08087000, 0x00028800 },
    { 0, 0x0003DC00, 0x080AF800, 0x0003DC00 },
    { 0, 0x00039DC0, 0x080ED800, 0x00039DC0 },
    { 0, 0x00022260, 0x08127800, 0x00022260 },
    { 0, 0x0001B180, 0x0814A000, 0x0001B180 },
    { 0, 0x00021140, 0x08165800, 0x00021140 },
    { 0, 0x0002E080, 0x08187000, 0x0002E080 },
    { 0, 0x00029500, 0x081B5800, 0x00029500 },
    { 0, 0x0002FEA0, 0x081DF000, 0x0002FEA0 },
    { 0, 0x0002D360, 0x0820F000, 0x0002D360 },
    { 0, 0x00039DC0, 0x0823C800, 0x00039DC0 },
    { 0, 0x0000F760, 0x08276800, 0x0000F760 },
    { 0, 0x00023EA0, 0x08286000, 0x00023EA0 },
    { 0, 0x00026600, 0x082AA000, 0x00026600 },
    { 0, 0x0001D8C0, 0x082D0800, 0x0001D8C0 },
    { 0, 0x00021DE0, 0x082EE800, 0x00021DE0 },
    { 0, 0x00035100, 0x08310800, 0x00035100 },
    { 0, 0x00016F40, 0x08346000, 0x00016F40 },
    { 0, 0x000246A0, 0x0835D000, 0x000246A0 },
    { 0, 0x00013240, 0x08381800, 0x00013240 },
    { 0, 0x0002CB20, 0x08395000, 0x0002CB20 },
    { 0, 0x00020BE0, 0x083C2000, 0x00020BE0 },
    { 0, 0x0001D020, 0x083E3000, 0x0001D020 },
    { 0, 0x000190E0, 0x08400800, 0x000190E0 },
    { 0, 0x00026280, 0x0841A000, 0x00026280 },
    { 0, 0x000217A0, 0x08440800, 0x000217A0 },
    { 0, 0x0001A000, 0x08462000, 0x0001A000 },
    { 0, 0x000291C0, 0x0847C000, 0x000291C0 },
    { 0, 0x00016BA0, 0x084A5800, 0x00016BA0 },
    { 0, 0x0001A500, 0x084BC800, 0x0001A500 },
    { 0, 0x0001A060, 0x084D7000, 0x0001A060 },
    { 0, 0x00334600, 0x084F1800, 0x00334600 },
    { 0, 0x001B65E0, 0x08826000, 0x001B65E0 },
    { 0, 0x00047F20, 0x089DC800, 0x00047F20 },
    { 0, 0x000353E0, 0x08A24800, 0x000353E0 },
    { 0, 0x00020FA0, 0x08A5A000, 0x00020FA0 },
    { 0, 0x000444E0, 0x08A7B000, 0x000444E0 },
    { 0, 0x000145C0, 0x08ABF800, 0x000145C0 },
    { 0, 0x00044CA0, 0x08AD4000, 0x00044CA0 },
    { 0, 0x0010F6A0, 0x08B19000, 0x0010F6A0 },
    { 0, 0x001622E0, 0x08C28800, 0x001622E0 },
    { 0, 0x000EBF80, 0x08D8B000, 0x000EBF80 },
};

SoundBank lbl_800EF808 = {
    0,
    { 0 },    // groups and reverb
    { 0 },    // chorus
    { 0 },    // groupIds
    0,        // groupCount
    127,      // musicVolume
    127,      // fxVolume
    { 127, 127, 127 },
    1,        // outputMode
    1,        // channelMode
    1, 0, 0, 0,
};

u8 lbl_800EFBA4[16] = { 70, 110, 110, 110, 127, 127, 100, 100, 90, 80, 100, 110, 80 };

SoundConfig lbl_800EFBB4 = { 64, 48, 16, 1, 1, 0x800000 };

u32 lbl_800EFBC0[10] = { 200000, 10000, 50000, 100000, 0, 80000, 127, 0, 120, 0 };

// MWCC allocates these buffers in reverse order.
u8 lbl_8015C740[0x21BE0] ATTRIBUTE_ALIGN(32);
union {
    u32 word;
    u8 bytes[0x4000];
} lbl_80158740 ATTRIBUTE_ALIGN(32);
u8 lbl_80118740[0x40000] ATTRIBUTE_ALIGN(32);

u8* lbl_803CBC40;

SND_HOOKS lbl_803CB7D8 = { fn_800213F8, fn_800213F4 };

// .text:0x80021AC4 size:0x4
void fn_80021AC4(void) {
}

// .text:0x80021AC0 size:0x4
void fn_80021AC0(void) {
}

// .text:0x80021AA0 size:0x20
void fn_80021AA0(void) {
    fn_800ACD44();
}

// .text:0x800219B4 size:0xEC
void f_initSound(void) {
    lbl_80158740.word = 0xABF16D9C;
    lbl_80158740.bytes[0] = 'S';
    lbl_80158740.bytes[1] = 'N';
    lbl_80158740.bytes[2] = 'D';
    lbl_80158740.bytes[3] = '@';
    initSound(&lbl_800EFBB4, NULL, lbl_8015C740, sizeof(lbl_8015C740));
    fn_800A8F68();
    fn_800A648C();
    fn_80021228(OSGetSoundMode());
    sndVolume(lbl_800EF808.musicVolume, 0, SND_MUSIC_VOLGROUPS);
    sndVolume(lbl_800EF808.fxVolume, 0, SND_FX_VOLGROUPS);
}

// .text:0x80021980 size:0x34
void fn_80021980(SoundGroupData* data) {
    data->proj = (u8*)data->proj + (u32)data;
    data->sdir = (u8*)data->sdir + (u32)data;
    data->pool = (u8*)data->pool + (u32)data;
    data->samples = (u8*)data->samples + (u32)data;
}

// .text:0x80021954 size:0x2C
void fn_80021954(SoundGroupData** group) {
    fn_800ACF78(*group, (u8*)(*group)->samples - (u8*)*group);
}

// .text:0x80021758 size:0x1FC
void fn_80021758(void) {
    SoundTask* task = (SoundTask*)lbl_803CC1B8;

    switch (task->step) {
    case 0:
        if (task->group == 1) {
            if (lbl_800EF808._399 != 0) {
                lbl_800EF808.groups[task->group] = ARAMTransfer(&lbl_800EF508[task->group], NULL, 3, 0xB44000);
            } else {
                lbl_800EF808.groups[task->group] = ARAMTransfer(&lbl_800EF508[task->group], NULL, 1, 0);
            }
        } else {
            lbl_800EF808.groups[task->group] = ARAMTransfer(&lbl_800EF508[task->group], NULL, 1, 0);
        }
        task->step = 1;
        break;
    case 1:
        if (lbl_803C6CF8._715 != 1 || gDataDecompressorValues.ShouldWriteDataFlag != 0) {
            break;
        }
        fn_80021980(lbl_800EF808.groups[task->group]);
        task->step = 2;
        task->arg = 0;
    case 2:
        if (task->callback(&task->arg) == 0) {
            fn_80021954(&lbl_800EF808.groups[task->group]);
            task->owner->state = 1;
            fn_800B0A14_removeQueue();
        }
        break;
    }
}

// .text:0x800216F8 size:0x60
void fn_800216F8(u8 group, SoundGroupCallback callback) {
    SoundTask* task = fn_800B0A5C_insertQueue(fn_80021758, 1);

    task->step = 0;
    task->group = group;
    task->callback = callback;
    lbl_803CC1B8->state = 0;
}

// .text:0x80021650 size:0xA8
void fn_80021650(void* file, void* dst, void* user) {
    SoundBankLoad* task = user;
    SoundGroupData* data;
    int group = task->group;

    lbl_800EF808.groups[group] = dst;
    data = lbl_800EF808.groups[group];
    fn_80021980(data);
    task->onLoad(task, data);
    fn_80021954(&lbl_800EF808.groups[group]);
    task->owner->state = 1;
}

// .text:0x800215F8 size:0x58
void fn_800215F8(SoundBankLoad* task) {
    task->owner->state = 0;
    fn_80022CB4(&lbl_800EF508[task->group], NULL, 1, 0, fn_80021650, task);
}

// .text:0x8002158C size:0x6C
BOOL fn_8002158C(u8* arg) {
    fn_80021518(0x1E, lbl_800EF808.groups[0]);
    return 0;
}

// .text:0x80021518 size:0x74
BOOL fn_80021518(u16 group, SoundGroupData* data) {
    if (sndPushGroup(data->proj, group, data->samples, data->sdir, data->pool) == 0) {
        return FALSE;
    }
    lbl_800EF808.groupIds[lbl_800EF808.groupCount++] = group;
    return TRUE;
}

// .text:0x800214D0 size:0x48
BOOL fn_800214D0(void) {
    if (sndPopGroup() == 0) {
        return FALSE;
    }
    lbl_800EF808.groupCount--;
    return TRUE;
}

// .text:0x8002149C size:0x34
void fn_8002149C(s32 group) {
    fn_800ACFB0(lbl_800EF808.groups[group]);
}

// .text:0x80021410 size:0x8C
BOOL fn_80021410(void) {
    s8 i;

    for (i = (s8)lbl_800EF808.groupCount - 1; i > 0; i--) {
        if (!fn_800214D0()) {
            return FALSE;
        }
    }
    return TRUE;
}

// .text:0x800213F8 size:0x18
void* fn_800213F8(u32 len) {
    void* p = lbl_803CBC40;
    lbl_803CBC40 += (len + 0x1F) & ~0x1F;
    return p;
}

// .text:0x800213F4 size:0x4
void fn_800213F4(void* addr) {
}

// .text:0x80021308 size:0xEC
void fn_80021308(void) {
    SND_AUX_CHORUS* chorus;
    SND_AUX_REVERBHI* reverb;

    lbl_803CBC40 = lbl_80118740;
    sndSetHooks(&lbl_803CB7D8);
    reverb = &lbl_800EF808.reverb;
    lbl_800EF808.reverb.tempDisableFX = 0;
    lbl_800EF808.reverb.time = 2.0f;
    lbl_800EF808.reverb.preDelay = 0.1f;
    lbl_800EF808.reverb.damping = 0.5f;
    lbl_800EF808.reverb.coloration = 1.0f;
    lbl_800EF808.reverb.crosstalk = 0.0f;
    lbl_800EF808.reverb.mix = 0.8f;
    sndAuxCallbackPrepareReverbHI(reverb);
    lbl_800EF808.chorus.baseDelay = 5;
    chorus = &lbl_800EF808.chorus;
    lbl_800EF808.chorus.variation = 0;
    lbl_800EF808.chorus.period = 500;
    sndAuxCallbackPrepareChorus(chorus);
    sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, reverb, 0xFF, 0, sndAuxCallbackChorus, chorus, 0xFF, 0);
}

// .text:0x8002128C size:0x7C
void fn_8002128C(u8 mode) {
    lbl_800EF808.channelMode = mode != 0 ? mode : 1;
    if (OSGetSoundMode() == 0) {
        mode = 0;
    } else if (mode != 2) {
        mode = 1;
    }
    lbl_800EF808.outputMode = mode;
    sndOutputMode(mode);
}

// .text:0x80021228 size:0x64
void fn_80021228(u8 mode) {
    lbl_800EF808.channelMode = mode != 0 ? mode : 1;
    lbl_800EF808.outputMode = mode;
    sndOutputMode(mode);
    OSSetSoundMode(lbl_800EF808.outputMode != 0);
}

// .text:0x80021204 size:0x24
void fn_80021204(void) {
    gameInitOptions._23 = lbl_800EF808._398;
    gameInitOptions._24 = lbl_800EF808.outputMode;
}

// .text:0x800211F0 size:0x14
u8 fn_800211F0(void) {
    return lbl_800EFBC0[6];
}

// .text:0x800211BC size:0x34
s32 fn_800211BC(void) {
    sndMasterVolume(0, 1, 1, 1);
    return 0;
}

// .text:0x80021188 size:0x34
s32 fn_80021188(void) {
    sndMasterVolume(0x7F, 1, 1, 1);
    return 0;
}
