#include "game/rep_3E00.h"
#include "game/hud_state.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_3310.h"
#include "string.h"
#include "static/static_80021188.h"
#include "static/dvd_work.h"
#include "static/dvdsys.h"

typedef struct {
    /* 0x00 */ u8 _00[0x34];
    /* 0x34 */ u8 _34[0x90 - 0x34];
} UnkActor3E00; // size: 0x90

extern struct {
    /* 0x0000 */ u8 _0000[0x68];
    /* 0x0068 */ UnkActor3E00* _0068;
    /* 0x006C */ u8 _006C[0x2D94 - 0x6C];
    /* 0x2D94 */ void* _2D94;
    /* 0x2D98 */ u8 _2D98[0x2D9C - 0x2D98];
    /* 0x2D9C */ u32* _2D9C;
    /* 0x2DA0 */ void* _2DA0[1][3]; // layout, geometry and texture of each model
    /* 0x2DAC */ u8 _2DAC[0x3078 - 0x2DAC];
    /* 0x3078 */ u16 _3078;
} lbl_8036E548;

// The model loader selects the second of these two disc entries.
AssetLoadInstructions lbl_3_data_284E8[2] = {
    { 0, 0, 0, 0x3C98, 0x08F21000, 0x3C98 },
    { 0x40B, 1, 0, 0xEBBC, 0x08F25000, 0x9570 },
};

extern void LoadActorLayout(void* layout);
extern void convertGeometryAndSknHeader(void* geo, void*);
extern void haveActLayoutPointToGeoHeader(void* layout, void* geo);
extern void convertTextureHeader(void* tex);
extern void GEOSetTexPalette(void* geo, void* tex);
extern UnkActor3E00* ActorObjectInitTable(u16 count);
extern void AnimHdr_Bind(void* anim, void*);
extern void AnimHdr_Relocate(void* anim);
extern void AnimInst_Init(void* anim, AnimState* state);
extern void AnimInst_SetClip(AnimState* state, s32, s32);

// .text:0x001665E4 size:0xCC mapped:0x807A5678
BOOL PracticeLoadModelArchive(void) {
    switch (lbl_3_common_bss_32724._D8) {
        case 0:
            lbl_8036E548._2D9C = ARAMTransfer(&lbl_3_data_284E8[1], NULL, 0, 0);
            lbl_3_common_bss_32724._D8++;
            break;
        case 1:
            if (lbl_803C6CF8.transfer.idle == 1) {
                lbl_3_common_bss_32724._D8++;
            }
            break;
        case 2:
            PracticeBindModelArchive();
            lbl_3_common_bss_32724._D8++;
            break;
        default:
            return TRUE;
    }
    return FALSE;
}

// .text:0x00166448 size:0x19C mapped:0x807A54DC
void PracticeBindModelArchive(void) {
    u32* entry;
    u32* file;
    void* layout;
    void* geo;
    void* tex;
    s32 i;
    s32 j;
    s32 k;

    file = lbl_8036E548._2D9C;
    i = 0;
    for (j = 0; j < 1; j++) {
        for (k = 0; k < 3; k++) {
            lbl_8036E548._2DA0[j][k] = (u8*)file + file[i++];
        }
    }
    for (j = 0; j < 1; j++) {
        entry = &file[i];
        lbl_3_common_bss_32724.files[j] = (u8*)file + entry[0];
        lbl_3_common_bss_32724.states[j].hdr = (AnimHdr*)((u8*)file + entry[1]);
        i += 2;
    }

    for (i = 0; i < 1; i++) {
        layout = lbl_8036E548._2DA0[i][0];
        geo = lbl_8036E548._2DA0[i][1];
        tex = lbl_8036E548._2DA0[i][2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        GEOSetTexPalette(geo, tex);
    }

    for (i = 0; i < 1; i++) {
        AnimHdr_Relocate(lbl_3_common_bss_32724.files[i]);
        AnimInst_Init(lbl_3_common_bss_32724.files[i], &lbl_3_common_bss_32724.states[i]);
        AnimInst_SetClip(&lbl_3_common_bss_32724.states[i], 0, 0);
        if (i == 0) {
            lbl_3_common_bss_32724.states[i].sub.loops = 1;
        }
    }

    lbl_8036E548._3078 = 1;
    lbl_8036E548._2D94 = _OSAllocFromHeap(0x20, lbl_8036E548._3078 * 0x28);
    memset(lbl_8036E548._2D94, 0, lbl_8036E548._3078 * 0x28);
    lbl_8036E548._0068 = ActorObjectInitTable(lbl_8036E548._3078);
    GameSceneCreateActorRange(0, 0, 1, 0, 0);
    lbl_3_common_bss_32724.states[0].sub.speed = 0.5f;
    AnimHdr_Bind(lbl_3_common_bss_32724.files[0], lbl_8036E548._0068->_34);
}
