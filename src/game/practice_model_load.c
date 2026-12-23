#include "game/practice_model_load.h"
#include "game/hud_state.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/minigame_prop_models.h"
#include "string.h"
#include "static/sound_system.h"
#include "static/dvd_work.h"
#include "static/dvdsys.h"
#include "static/model_work.h"
#include "static/anim.h"
#include "static/objinit.h"

// The model loader selects the second of these two disc entries.
AssetLoadInstructions lbl_3_data_284E8[2] = {
    { 0, 0, 0, 0x3C98, 0x08F21000, 0x3C98 },
    { 0x40B, 1, 0, 0xEBBC, 0x08F25000, 0x9570 },
};

extern void LoadActorLayout(void* layout);
extern void haveActLayoutPointToGeoHeader(void* layout, void* geo);
extern void convertGeometryAndSknHeader(void* geo, void*);
extern void convertTextureHeader(void* tex);
extern void GEOSetTexPalette(void* geo, void* tex);

// .text:0x001665E4 size:0xCC mapped:0x807A5678
BOOL PracticeLoadModelArchive(void) {
    switch (gGameScene._D8) {
        case 0:
            gModelSystem._2D9C = ARAMTransfer(&lbl_3_data_284E8[1], NULL, 0, 0);
            gGameScene._D8++;
            break;
        case 1:
            if (gDvdSys.transfer.idle == 1) {
                gGameScene._D8++;
            }
            break;
        case 2:
            PracticeBindModelArchive();
            gGameScene._D8++;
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

    file = (u32*)gModelSystem._2D9C;
    i = 0;
    for (j = 0; j < 1; j++) {
        for (k = 0; k < 3; k++) {
            ((void*(*)[3])gModelSystem._2DA0)[j][k] = (u8*)file + file[i++];
        }
    }
    for (j = 0; j < 1; j++) {
        entry = &file[i];
        gGameScene.files[j] = (u8*)file + entry[0];
        gGameScene.states[j].hdr = (AnimHdr*)((u8*)file + entry[1]);
        i += 2;
    }

    for (i = 0; i < 1; i++) {
        layout = ((void*(*)[3])gModelSystem._2DA0)[i][0];
        geo = ((void*(*)[3])gModelSystem._2DA0)[i][1];
        tex = ((void*(*)[3])gModelSystem._2DA0)[i][2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        GEOSetTexPalette(geo, tex);
    }

    for (i = 0; i < 1; i++) {
        AnimHdr_Relocate((struct AnimFile*)gGameScene.files[i]);
        AnimInst_Init(gGameScene.files[i], &gGameScene.states[i]);
        AnimInst_SetClip(&gGameScene.states[i], 0, 0);
        if (i == 0) {
            gGameScene.states[i].sub.loops = 1;
        }
    }

    gModelSystem._3078 = 1;
    gModelSystem._2D94 = _OSAllocFromHeap(0x20, gModelSystem._3078 * 0x28);
    memset(gModelSystem._2D94, 0, gModelSystem._3078 * 0x28);
    gModelSystem._0068 = (ModelTable*)ActorObjectInitTable(gModelSystem._3078);
    GameSceneCreateActorRange(0, 0, 1, 0, 0);
    gGameScene.states[0].sub.speed = 0.5f;
    AnimHdr_Bind((struct AnimFile*)gGameScene.files[0], (struct Model*)gModelSystem._0068->slots);
}
