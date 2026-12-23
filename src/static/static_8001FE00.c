#include "static/static_8001FE00.h"
#include "static/static_8000F150.h"
#include "static/scene.h"
#include "static/sprt.h"
#include "static/static_800ACF14.h"
#include "static/spani_default.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/mtx.h"
#include "Dolphin/os.h"
#include "Dolphin/rand.h"
#include "static/static_80021AC8.h"
#include "static/dvd_work.h"

typedef struct SceneSprite {
    /* 0x00 */ u8 _00[0x54];
    /* 0x54 */ u32 flags;
    /* 0x58 */ u32 color;
    /* 0x5C */ u32 _5C;
    /* 0x60 */ u8 _60[0x64 - 0x60];
    /* 0x64 */ u16 _64;
    /* 0x66 */ u8 _66[0x68 - 0x66];
    /* 0x68 */ u8 _68;
    /* 0x69 */ u8 _69;
} SceneSprite;

typedef struct SceneSlot {
    /* 0x00 */ SceneSprite* sprite;
    /* 0x04 */ u32 _04;
} SceneSlot;

typedef struct SceneTask {
    union {
        /* 0x00 */ TextModelSet text;
        struct {
            /* 0x00 */ void (*func)(void);
            /* 0x04 */ u8 _04[0x14 - 0x04];
            /* 0x14 */ u16 slot;
            /* 0x16 */ u16 count;
        };
    };
    /* 0x18 */ u16 _18;
    /* 0x1A */ s16 _1A;
    /* 0x1C */ u16 _1C;
    /* 0x1E */ s16 _1E;
} SceneTask;

extern SceneSlot gSlotTable[];
extern SceneTask* gCurrentTask;
void SlotObjPatchLayerCell(struct SpaniTask* task, s32 id, s32 part, s32 kind, s32 value);
void SlotTaskRelease(struct SpaniTask* task);
void SlotTaskCreate(struct SpaniTask* task, struct SpaniDesc* desc);
void* fn_800B0A5C_insertQueue(void (*callback)(void), u16 priority);
void fn_800B0A14_removeQueue(void);
void convertTextureHeader(void* tex);
extern f32 lbl_803CBBDC;
extern f32 lbl_803CBBE0;

// Scene sprite descriptors and the scene texture files
SoundFile lbl_800EEFD0[0x3E] = {
    { 0x0000040B, 0x4013764C, 0x1A635000, 0x0007DB48 },
    { 0x0000040B, 0x4003E3DC, 0x1A6B3000, 0x00021420 },
    { 0x0000040B, 0x4002EC10, 0x1A6D4800, 0x00013108 },
    { 0x0000040B, 0x400E72C0, 0x1A6E8000, 0x00060768 },
    { 0x0000040B, 0x40049404, 0x1A748800, 0x00020E34 },
    { 0x0000040B, 0x40076AE0, 0x18ED7000, 0x00036BC8 },
    { 0x0000040B, 0x4010FD70, 0x1A769800, 0x0005E284 },
    { 0x0000040B, 0x400DB738, 0x1A7C8000, 0x00049AB4 },
    { 0x0000040B, 0x400E9864, 0x1A812000, 0x00059DC0 },
    { 0x0000040B, 0x400B7718, 0x1A86C000, 0x00050288 },
    { 0x0000040B, 0x400D87FC, 0x1A8BC800, 0x00047BC4 },
    { 0x0000040B, 0x400D643C, 0x1A904800, 0x0004E3AC },
    { 0x0000040B, 0x400D5C7C, 0x1A953000, 0x00048D9C },
    { 0x0000040B, 0x400B767C, 0x1A99C000, 0x00047518 },
    { 0x0000040B, 0x400441F8, 0x1A9E3800, 0x0001AA84 },
    { 0x0000040B, 0x40106568, 0x1A9FE800, 0x00068C10 },
    { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC },
    { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 },
    { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 },
    { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 },
    { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C },
    { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 },
    { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC },
    { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 },
    { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC },
    { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C },
    { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC },
    { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 },
    { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 },
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
    { 0x0000040B, 0x4000A820, 0x18ED3800, 0x00003758 },
    { 0x0000040B, 0x4011EC24, 0x18F0E000, 0x000D8818 },
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
    { 0x0000040B, 0x4006C850, 0x06C96000, 0x0002C884 },
    { 0x0000040B, 0x4005B178, 0x06CC3000, 0x0003555C },
    { 0x0000040B, 0x401EB174, 0x18D43800, 0x000FB220 },
    { 0x0000040B, 0x4001ED60, 0x1AA67800, 0x0000CFF0 },
    { 0x0000040B, 0x4000BF30, 0x1AA74800, 0x000026E0 },
    { 0x0000040B, 0x40003498, 0x1AA77000, 0x00000E28 },
    { 0x0000040B, 0x4000BDE0, 0x1AA78000, 0x000024F4 },
    { 0x0000040B, 0x40006088, 0x1AA7A800, 0x00001290 },
    { 0x0000040B, 0x400049F0, 0x1AA7C000, 0x000018F4 },
    { 0x0000040B, 0x40005ECC, 0x1AA7E000, 0x00001D38 },
    { 0x0000040B, 0x40002670, 0x1AA80000, 0x00000BE8 },
    { 0x00000000, 0x00028240, 0x1AA81000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AAA9800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AAD2000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AAFA800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB23000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB4B800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB74000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AB9C800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ABC5000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ABED800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC16000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC3E800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC67000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AC8F800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ACB8000, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1ACE0800, 0x00028240 },
    { 0x00000000, 0x00028240, 0x1AD09000, 0x00028240 },
};

u32 lbl_800EF3B0[0x30] = {
    0x00000014, 0x00000000, 0x00000000, 0x00000000,
    0x000100FF, 0x00000000, 0x00000000, 0x00010000,
    0x00000015, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x010100FF, 0x00000000, 0x00000000, 0x00010000,
    0x00000010, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x010100FF, 0x00000000, 0x00000000, 0x00010000,
    0x0000000D, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x010100FF, 0x00000000, 0x00000000, 0x00010000,
    0x0001000E, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x000100FF, 0x00000000, 0x00000000, 0x00010000,
    0x00030000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

u32 lbl_800EF470[0x10] = {
    0x00000001, 0x00000000, 0x00000000, 0xFFFFFFFF,
    0x000100FF, 0x0D000000, 0x00000000, 0x00010000,
    0x00030000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
};

s32 lbl_800EF4B0[6] = { 0, 1, 2, 3, 4, 5 };

u16 lbl_803CB7C8[2] = { 0x15, 0x9 };
u8 lbl_803CB7CC[7] = { 0, 1, 2, 3, 4, 5, 6 };

static inline SoundFile* SceneFileAt(s32 id) {
    return &lbl_800EEFD0[id];
}

// .text:0x80021064 size:0x124
void ResetFadeTask(void) {
    SceneTask* task = gCurrentTask;

    SlotTaskCreate((struct SpaniTask*)task, (struct SpaniDesc*)lbl_800EF3B0);
    gSlotTable[task->slot].sprite->flags &= ~2;
    gSlotTable[task->slot + 1].sprite->flags &= ~2;
    gSlotTable[task->slot + 2].sprite->flags &= ~2;
    gSlotTable[task->slot + 3].sprite->flags &= ~2;
    gSlotTable[task->slot + 4].sprite->flags &= ~2;
    gScreenFade._0E = 0;
    gScreenFade.scene = 0;
    gScreenFade.next = 0;
    gScreenFade._13 = 0;
    gScreenFade._12 = 0;
    gScreenFade._16 = 0;
    gScreenFade._17 = 0;
    gScreenFade.tex = NULL;
    gScreenFade.step = 0;
    gScreenFade._1A = 0;
    gScreenFade._1B = 0xFF;
    task->_1C = 0;
    task->_1E = 0;
    task->_18 = 0;
    task->_1A = 0;
    gCurrentTask->func = ScreenFadeTask;
}

// .text:0x800206FC size:0x968
void ScreenFadeTask(void) {
    SceneTask* task;
    u8 prev;
    s32 i;

    prev = gScreenFade.scene;
    task = gCurrentTask;
    gScreenFade._13 = 0;
    if (prev == 0) {
        if (gScreenFade.next == 3) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 2;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 3;
                task->_18 = 0;
            }
        } else if (gScreenFade.next == 4) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 5;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 4;
                task->_18 = 0;
                gSlotTable[task->slot + 1].sprite->_64 = lbl_803CB7C8[rand() % 2];
                gSlotTable[task->slot + 1].sprite->_5C = 0;
            }
        } else if (gScreenFade.next == 7) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 8;
            } else {
                gScreenFade.scene = 7;
                gScreenFade.duration = gScreenFade._0C;
                task->_18 = 0;
                fn_800B0A5C_insertQueue(ScreenFadeCreateSprite, 2);
            }
        } else if (gScreenFade.next == 9) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 8;
            } else {
                gScreenFade.scene = 9;
                fn_800B0A5C_insertQueue(ScreenFadeCreateSprite, 2);
            }
        } else if (gScreenFade.next == 10) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 11;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 10;
                task->_18 = 0;
            }
        } else if (gScreenFade.next == 12) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 11;
            } else {
                gScreenFade.scene = 12;
                gSlotTable[task->slot + 2].sprite->_5C = 0;
            }
        } else if (gScreenFade.next == 13) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 14;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 13;
                task->_18 = 0;
            }
        } else if (gScreenFade.next == 15) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 14;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 15;
            }
            task->_1C = TextCreateForObject(&task->text, 4, 0, 0, 0x92, 0);
            gSlotTable[task->slot + 4].sprite->flags |= 2;
            gSlotTable[task->slot + 4].sprite->color &= 0xFFFFFF00;
            gText.boxes[task->_1C].alignX = 1;
            gText.boxes[task->_1C].alignY = 1;
        }
    }
    switch (gScreenFade.scene) {
    case 3:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade.scene = 2;
            gScreenFade._0E = 0xFF;
        } else {
            gScreenFade._0E = (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    case 2:
        gScreenFade._0E = 0xFF;
        if (gScreenFade.next == 1) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 0;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 1;
                task->_18 = 0;
            }
        }
        gScreenFade._13 = 1;
        break;
    case 1:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade._12 = 1;
            gScreenFade.scene = 0;
        } else {
            gScreenFade._0E = 0xFF - (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    case 4:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade.scene = 5;
        } else {
            gScreenFade._0E = (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    case 5:
        gScreenFade._0E = 0xFF;
        if (gScreenFade.next == 6) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 0;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 6;
                task->_18 = 0;
            }
        }
        gScreenFade._13 = 1;
        break;
    case 6:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade._12 = 1;
            gScreenFade.scene = 0;
        } else {
            gScreenFade._0E = 0xFF - (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    case 12:
        gSlotTable[task->slot + 2].sprite->_68 = 1;
        gScreenFade.scene = 11;
        break;
    case 11:
        gScreenFade._0E = 0xFF;
        if (gScreenFade.next == 10) {
            gScreenFade.scene = 10;
            gScreenFade.duration = 6;
            task->_18 = 0;
        }
        if ((gSlotTable[task->slot + 2].sprite->_5C >> 16) >= 10) {
            gScreenFade._13 = 1;
        }
        break;
    case 10:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade._12 = 1;
            gScreenFade.scene = 0;
        } else {
            gScreenFade._0E = 0xFF - (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    case 15:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade.scene = 14;
        } else {
            gScreenFade._0E = (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    case 14:
        gScreenFade._0E = 0xFF;
        if (gScreenFade.next == 13) {
            if (gScreenFade._0C == 0) {
                gScreenFade.scene = 0;
            } else {
                gScreenFade.duration = gScreenFade._0C;
                gScreenFade.scene = 13;
                task->_18 = 0;
            }
        }
        gScreenFade._13 = 1;
        break;
    case 13:
        task->_18++;
        if (gScreenFade.duration <= task->_18) {
            gScreenFade._12 = 1;
            gScreenFade.scene = 0;
            gScreenFade.step = 0;
            TextClearSlot(task->_1C);
            TextReleaseTaskRefs(&task->text);
        } else {
            gScreenFade._0E = 0xFF - (task->_18 * 0xFF) / gScreenFade.duration;
        }
        break;
    }
    if (gScreenFade.scene >= 1 && gScreenFade.scene <= 3) {
        gScreenFade._12 = 0;
        gSlotTable[task->slot].sprite->flags |= 2;
        gSlotTable[task->slot].sprite->color = (gSlotTable[task->slot].sprite->color & 0xFFFFFF00) | gScreenFade._0E;
    } else {
        gSlotTable[task->slot].sprite->flags &= ~2;
    }
    if (gScreenFade.scene >= 4 && gScreenFade.scene <= 6) {
        gScreenFade._12 = 0;
        gSlotTable[task->slot + 1].sprite->flags |= 2;
        gSlotTable[task->slot + 1].sprite->color = (gSlotTable[task->slot + 1].sprite->color & 0xFFFFFF00) | gScreenFade._0E;
    } else {
        gSlotTable[task->slot + 1].sprite->flags &= ~2;
    }
    if (gScreenFade.scene >= 10 && gScreenFade.scene <= 12) {
        gScreenFade._12 = 0;
        gSlotTable[task->slot + 2].sprite->flags |= 2;
        for (i = 2; i <= 13; i++) {
            SlotObjPatchLayerCell((struct SpaniTask*)task, 2, i, 0x13, lbl_800EF4B0[gScreenFade._14]);
        }
    } else {
        gSlotTable[task->slot + 2].sprite->flags &= ~2;
    }
    if (gScreenFade.scene >= 13 && gScreenFade.scene <= 15) {
        gScreenFade._12 = 0;
        gSlotTable[task->slot + 3].sprite->flags |= 2;
        gSlotTable[task->slot + 3].sprite->color = (gSlotTable[task->slot + 3].sprite->color & 0xFFFFFF00) | gScreenFade._0E;
        ScreenFadeDraw(task);
    } else {
        gSlotTable[task->slot + 3].sprite->flags &= ~2;
        gSlotTable[task->slot + 4].sprite->flags &= ~2;
    }
    if (gScreenFade.next == 1) {
        if (gScreenFade.scene != 3 && prev != 3) {
            goto clear;
        }
        return;
    }
    if (gScreenFade.next == 3) {
        if (gScreenFade.scene != 1 && prev != 1) {
            goto clear;
        }
        return;
    }
clear:
    gScreenFade.next = 0;
}

// .text:0x80020624 size:0xD8
void ScreenFadeCreateSprite(void) {
    SceneTask* task = gCurrentTask;

    if (gScreenFade._16 != 0) {
        fn_800B0A14_removeQueue();
        return;
    }
    SlotTaskCreate((struct SpaniTask*)task, (struct SpaniDesc*)lbl_800EF470);
    if (gScreenFade.scene == 7) {
        gSlotTable[task->slot].sprite->_68 = 1;
        gSlotTable[task->slot].sprite->_5C = 0;
    }
    gSlotTable[task->slot].sprite->flags |= 2;
    gScreenFade._16 = 1;
    gCurrentTask->func = ScreenFadeEnd;
}

// .text:0x8002059C size:0x88
void ScreenFadeEnd(void) {
    SceneTask* task = gCurrentTask;

    if (gScreenFade.scene == 7 && gSlotTable[task->slot].sprite->_69 == 2) {
        gScreenFade._12 = 1;
        gScreenFade.scene = 0;
    } else {
        gScreenFade._12 = 0;
        return;
    }
    gScreenFade._16 = 0;
    SlotTaskRelease((struct SpaniTask*)task);
    fn_800B0A14_removeQueue();
}

// .text:0x800204CC size:0xD0
void changeScene(u8 scene, s16 arg1) {
    if (scene == 7) {
        gScreenFade._0C = arg1;
        gScreenFade.scene = 7;
        fn_800B0A5C_insertQueue(ScreenFadeCreateSprite, 2);
        return;
    }
    if (scene == 1 || scene == 6 || scene == 13) {
        if (gScreenFade.scene >= 4 && gScreenFade.scene <= 6) {
            scene = 6;
        } else if (gScreenFade.scene >= 10 && gScreenFade.scene <= 12) {
            scene = 10;
        } else if (gScreenFade.scene >= 13 && gScreenFade.scene <= 15) {
            scene = 13;
        } else {
            scene = 1;
        }
    }
    gScreenFade.next = scene;
    gScreenFade._0C = arg1;
}

// .text:0x800203E0 size:0xEC
void changeSceneQuick(u8 scene, s8 arg1) {
    if (arg1 >= 0) {
        gScreenFade._14 = arg1;
    }
    if (scene == 7) {
        gScreenFade.scene = 7;
        gScreenFade._0C = 1;
        fn_800B0A5C_insertQueue(ScreenFadeCreateSprite, 2);
        return;
    }
    if (scene == 1 || scene == 6 || scene == 13) {
        if (gScreenFade.scene >= 4 && gScreenFade.scene <= 6) {
            scene = 6;
        } else if (gScreenFade.scene >= 10 && gScreenFade.scene <= 12) {
            scene = 10;
        } else if (gScreenFade.scene >= 13 && gScreenFade.scene <= 15) {
            scene = 13;
        } else {
            scene = 1;
        }
    }
    gScreenFade.next = scene;
    gScreenFade._0C = 1;
}

// .text:0x80020388 size:0x58
BOOL ScreenFadeLoadStadiumSprite(void) {
    return SpaniLoad(&lbl_800EEFD0[lbl_803CB7CC[g_d_GameSettings.StadiumID] + 38], 13) != 0;
}

// .text:0x80020278 size:0x110
BOOL ScreenFadeLoadTexture(s32 id) {
    SoundFile* file;

    if (gScreenFade.step == 0) {
        file = SceneFileAt(id + 45);
        gScreenFade.tex = HeapAllocHigh(0x20, file->size & 0x0FFFFFFF);
        ARAMTransfer(file, gScreenFade.tex, 1, 0);
        gScreenFade._18 = id;
        gScreenFade._1A = 0;
        gScreenFade.step++;
    } else if (gScreenFade.step == 1) {
        if (gDvdSys.transfer.idle != 1) {
            return FALSE;
        }
        convertTextureHeader(gScreenFade.tex);
        gScreenFade.image = (u8*)gScreenFade.tex + (*(u16*)((u8*)gScreenFade.tex + 0x20) << 5) + 4;
        gScreenFade.step = 2;
        return TRUE;
    }
    return FALSE;
}

// .text:0x8002024C size:0x2C
void ScreenFadeFreeTexture(void) {
    HeapFreeHigh(gScreenFade.tex);
}

// .text:0x80020218 size:0x34
BOOL fn_80020218(void) {
    if (gScreenFade.scene == 13 || gScreenFade.scene == 14 || gScreenFade.scene == 15) {
        return TRUE;
    }
    return FALSE;
}

// .text:0x80020048 size:0x1D0
s16 calledWhenStartingMatch(void) {
    struct {
        s16 weight;
        s16 id;
    } list[10];
    s32 i;
    s32 n;
    s32 total;
    s32 r;

    if (g_d_GameSettings._00 == 0) {
        g_d_GameSettings._00 |= 1;
        return 0;
    }
    for (i = 0; i < 10; i++) {
        list[i].weight = 0;
        list[i].id = -1;
    }
    i = 0;
    n = 0;
    total = 0;
    for (; i < 17; i++) {
        if ((lbl_800E86BC[i].stadium < 0 || g_d_GameSettings.StadiumID == lbl_800E86BC[i].stadium) && gScreenFade._1B != i) {
            if (g_d_GameSettings._00 & (1 << i)) {
                list[n].weight = lbl_800E86BC[i].weightSeen;
            } else {
                list[n].weight = lbl_800E86BC[i].weight;
            }
            total += list[n].weight;
            list[n].id = i;
            n++;
        }
    }
    r = rand() % total;
    for (i = 0; i < n; i++) {
        r -= list[i].weight;
        if (r < 0) {
            g_d_GameSettings._00 |= 1 << list[i].id;
            return list[i].id;
        }
    }
    return 0;
}

// .text:0x8001FE00 size:0x248
void ScreenFadeDraw(SceneTask* task) {
    SprtVtx vtx[4];
    struct {
        Vec pos;
        f32 w;
    } quad[4];
    Mtx trans;
    Mtx m;
    f32 scale;
    f32 z;
    s32 alpha;
    u32 color;
    SceneSprite* sprite;

    if (gScreenFade.step < 2) {
        return;
    }
    if (gScreenFade.scene == 13) {
        gScreenFade._1A = gScreenFade._0E;
    } else {
        alpha = gScreenFade._1A + 16;
        if (alpha > 255) {
            alpha = 255;
        }
        gScreenFade._1A = alpha;
    }
    sprite = gSlotTable[task->slot + 4].sprite;
    sprite->color = gScreenFade._1A | (sprite->color & 0xFFFFFF00);
    TextSetString(task->_1C, 0, gScreenFade._18 + 0x92);
    SprtSetBlendMode(1);
    PSMTXTrans(trans, -320.0f, -224.0f, 0.0f);
    scale = lbl_803CBBE0 / lbl_803CBBDC;
    quad[0].pos.x = 0.0f;
    quad[0].pos.y = 0.0f;
    quad[1].pos.x = quad[0].pos.x + 640.0f;
    quad[1].pos.y = 0.0f;
    quad[2].pos.x = 0.0f;
    quad[2].pos.y = quad[0].pos.y + 256.0f;
    quad[3].pos.x = quad[0].pos.x + 640.0f;
    quad[3].pos.y = quad[0].pos.y + 256.0f;
    quad[0].pos.z = quad[1].pos.z = quad[2].pos.z = quad[3].pos.z = 0.0f;
    PSMTXScale(m, scale, scale, 1.0f);
    PSMTXConcat(m, trans, m);
    PSMTXMultVec(m, &quad[0].pos, &quad[0].pos);
    PSMTXMultVec(m, &quad[1].pos, &quad[1].pos);
    PSMTXMultVec(m, &quad[2].pos, &quad[2].pos);
    PSMTXMultVec(m, &quad[3].pos, &quad[3].pos);
    z = -lbl_803CBBE0;
    color = gScreenFade._1A - 0x100;
    vtx[0].pos.x = quad[0].pos.x;
    vtx[0].pos.y = quad[0].pos.y;
    vtx[1].pos.x = quad[2].pos.x;
    vtx[1].pos.y = quad[2].pos.y;
    vtx[2].pos.x = quad[3].pos.x;
    vtx[2].pos.y = quad[3].pos.y;
    vtx[3].pos.x = quad[1].pos.x;
    vtx[3].pos.y = quad[1].pos.y;
    vtx[0].pos.z = vtx[1].pos.z = vtx[2].pos.z = vtx[3].pos.z = z;
    vtx[0].color = vtx[1].color = vtx[2].color = vtx[3].color = color;
    vtx[0].st[0] = vtx[1].st[0] = 0;
    vtx[2].st[0] = vtx[3].st[0] = 0x400;
    vtx[0].st[1] = vtx[3].st[1] = 0;
    vtx[1].st[1] = vtx[2].st[1] = 0x400;
    DrawSprite_TexObj(vtx, gScreenFade.image);
}
