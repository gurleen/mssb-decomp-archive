#include "game/minigame_fx.h"
#include "game/hud_state.h"
#include "static/scene.h"
#include "static/spark_line.h"
#include "game/UnknownHomes_Game.h"
#define REP_HEADER_DATA repHeaderData_3_3880
#include "header_rep_data.h"
#include "game/game_math.h"
#include "game/minigame_hud.h"
#include "game/minigame_prop_models.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/mtxext.h"
#include "C3/control.h"
#include "Dolphin/rand.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "static/cameras.h"
#include "static/model.h"
#include "static/model_work.h"
#include "static/sprt.h"
#include "game/effects_state.h"
#include "game/game_enums.h"

// What WallBallOwnedFxSpawn's caller passes: the model set field of an actor
typedef struct ActorModel3880 {
    /* 0x00 */ ModelNode* set;
    /* 0x04 */ u8 _04[0x6C - 0x4];
    /* 0x6C */ u8 _6C;
} ActorModel3880;

typedef struct Particle3880 {
    /* 0x00 */ struct Particle3880* next;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
    /* 0x1C */ Vec _1C;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ u8 color[4];
    /* 0x44 */ u8 _44;
    /* 0x45 */ u8 _45;
    /* 0x46 */ u8 _46;
    /* 0x47 */ u8 _47;
    /* 0x48 */ s16 _48;
    /* 0x4A */ s16 _4A;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 _4D;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 _4F;
} Particle3880;

// Particles of emitter 0x27
typedef struct Particle27_3880 {
    /* 0x00 */ struct Particle27_3880* next;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec* origin;
    /* 0x14 */ Vec* rotation;
    /* 0x18 */ s16 id;
    /* 0x1A */ u8 _1A[0x38 - 0x1A];
    /* 0x38 */ f32 _38;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ u8 color[4];
    /* 0x44 */ u8 _44[0x48 - 0x44];
    /* 0x48 */ s16 _48;
    /* 0x4A */ s16 _4A;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 _4D;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 _4F;
} Particle27_3880;

// Particles of the trail emitter in lbl_3_bss_B850
typedef struct TrailNode3880 {
    /* 0x00 */ struct TrailNode3880* next;
    /* 0x04 */ Vec points[7];
} TrailNode3880;

typedef struct Emitter3880 {
    /* 0x00 */ struct Emitter3880* prev;
    /* 0x04 */ struct Emitter3880* next;
    /* 0x08 */ BOOL (*update)(struct Emitter3880*);
    /* 0x0C */ Particle3880* particles;
    /* 0x10 */ void* _10;
    /* 0x14 */ u16 _14 : 4;
    /* 0x14 */ u16 count : 12;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
} Emitter3880; // size: 0x18, followed by each effect's own fields

typedef struct TexInfo3880 {
    /* 0x00 */ void* image;
    /* 0x04 */ void* tlut;
    /* 0x08 */ u16 height;
    /* 0x0A */ u16 width;
    /* 0x0C */ u8 _0C[0x10 - 0xC];
    /* 0x10 */ f32 lodBias;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 minLod;
    /* 0x16 */ u8 maxLod;
    /* 0x17 */ u8 format;
    /* 0x18 */ u16 tlutCount;
    /* 0x1A */ u8 tlutFormat;
    /* 0x1C */ u16 _1C;
} TexInfo3880; // size: 0x20

typedef struct TexSet3880 {
    /* 0x00 */ u32 _00;
    /* 0x04 */ TexInfo3880 tex[1];
} TexSet3880;

typedef struct {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u32 color;
    /* 0x10 */ u16 uv[2];
} TexVertex3880; // size: 0x14

// A whole emitter slot, for a list built on the stack
typedef struct {
    /* 0x00 */ Emitter3880 base;
    /* 0x18 */ u8 _18[0x60 - 0x18];
} EmitterSlot3880;

typedef struct TrailEmitter3880 {
    /* 0x00 */ Emitter3880 base;
    /* 0x18 */ u8 _18;
} TrailEmitter3880;

typedef struct PlayerEmitter3880 {
    /* 0x00 */ Emitter3880 base;
    /* 0x18 */ s8 player;
} PlayerEmitter3880;

typedef struct ModelEmitter3880 {
    /* 0x00 */ Emitter3880 base;
    /* 0x18 */ ActorModel3880* models;
    /* 0x1C */ Vec pos;
} ModelEmitter3880;

typedef struct PathEmitter3880 {
    /* 0x00 */ Emitter3880 base;
    /* 0x18 */ Vec _18;
    /* 0x24 */ Vec _24;
    /* 0x30 */ f32 _30;
    /* 0x34 */ s16 _34;
    /* 0x36 */ s16 _36;
} PathEmitter3880;

typedef struct FrameEmitter3880 {
    /* 0x00 */ Emitter3880 base;
    /* 0x18 */ s32 frame;
    /* 0x1C */ s32 end;
} FrameEmitter3880;

typedef struct PlayerModel3880 {
    /* 0x000 */ u8 _000[0x34];
    /* 0x034 */ Vec _34;
    /* 0x040 */ Vec rot;
    /* 0x04C */ u8 _04C[0x252 - 0x4C];
    /* 0x252 */ s8 _252;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 _254;
    /* 0x255 */ s8 _255;
} PlayerModel3880;

typedef struct {
    /* 0x00 */ void* _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08[18];
} BurstParams3880; // size: 0x50

// .data outside this unit's split
extern f32 lbl_3_data_21770[6];

// .data, in address order. The statics are reached from one pool base.
static f32 lbl_3_data_266A8[2] = { 0.45f, -0.4f };
static BurstParams3880 lbl_3_data_266B0[3] = {
    { 0, 21, { 2, 240000, 0, 0, 4, 2, 120000, 90000, 0, 155, 500000, 1000000, -500000, 500000, 0xFFFFFF00, 0, -28000, 1 } },
    { 0, 7, { 4, 78000, 60000, 50000, 12, 6, 109000, 101000, 0, 60, 4500000, 9500000, -1000000, 4500000, 0xFFFFFF00, 0, 0, 0 } },
    { 0, 18, { 0, 90000, 120000, 10000, 20, 10, 103000, 105999, 0, 60, 10000000, 18000000, 1000000, -1000000, 0x3C3C3C00, 0, 0, 0 } },
};
static SparkLineParams lbl_3_data_267A0 = { 0, 20, 8, 0, 250000, 50000, 550000, 0, 0, { 12, 13, 14, 15, 16, 17, 18, 19 } };
static s16 lbl_3_data_267E4[4][2] = { { 11, 10 }, { 15, 14 }, { 17, 16 }, { 13, 12 } };
BurstParams3880 lbl_3_data_267F4 = {
    0, 10, { 3, 100000, 30000, 10000, 12, 8, 110000, 50000, 0, 60, 4500000, 20000000, 0, 2000000, 0xFFFFFF00, 0, 75000, 0 }
};
BurstParams3880 lbl_3_data_26844 = {
    0, 10, { 5, 18000, 20000, 60000, 12, 6, 109000, 101000, 0, 60, 4500000, 9400000, -1000000, 4500000, 0xFFFFFF00, 0, 75000, 0 }
};
BurstParams3880 lbl_3_data_26894 = {
    0, 18, { 1, 60000, 10000, 50000, 30, 8, 104000, 106000, 0, 90, 12800000, 10000000, 1000000, 6000000, 0x3C3C3C00, 0, 75000, 0 }
};
static BurstParams3880* lbl_3_data_268E4[3] = { &lbl_3_data_267F4, &lbl_3_data_26844, &lbl_3_data_26894 };
s32 lbl_3_data_268F0[3] = { 0 }; // unreferenced
static s32 lbl_3_data_268FC[54][3] = { 0 };
static u32 lbl_3_data_26B84[4] = { 0xFF0000FF, 0x0000FFFF, 0xFFFF00FF, 0x00FF00FF };
static f32 lbl_3_data_26B94 = -0.4f;
static f32 lbl_3_data_26B98 = 6.0f;
u16 lbl_3_data_26B9C[4][2] = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
f32 lbl_3_data_26BAC = -0.2f;
f32 lbl_3_data_26BB0 = 3.0f;
Vec lbl_3_data_26BB4 = { 0.087f, -0.757f, 0.001f };
s32 lbl_3_data_26BC0[7] = { 3, 32, 0, 35000, 0, 255, 32 };
static s32 lbl_3_data_26BDC[4] = { 16, 0, 255, 28 };
static s32 lbl_3_data_26BEC[4] = { 0, 150000, 0, 16 };
static s32 lbl_3_data_26BFC[4] = { 0, 15000, 0, 32 };
static s32 lbl_3_data_26C0C[4] = { 100000, 100000, 10000, 64 };
static f32 lbl_3_data_26C1C[4][2] = { { -0.75f, 0.7f }, { 0.75f, 0.7f }, { -0.75f, -0.7f }, { 0.75f, -0.7f } };
s32 lbl_3_data_26C3C[22] = {
    2, 32, 0, 50000, 0, 255, 32, 15, 9, 150, 40000, 70000, 30000, 80000, 4400, 50000, 12000, 15000, 0, 104719, 60, 29,
};
s32 lbl_3_data_26C94[9] = { 2, 90, 200000, 100000, 0, 0, 255, 36, 30 };
u8 lbl_3_data_26CB8[24] = {
    0x04, 0x05, 0x06, 0x07, 0x08, 0x10, 0x11, 0x12, 0x13, 0x14, 0x16, 0x17,
    0x18, 0x19, 0x1A, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x00,
};
s32 lbl_3_data_26CD0[12] = { 2, 6, 40, 100000, 50000, 0, 255, 127, 0, 40000, 440, 31 };
s32 lbl_3_data_26D00[20] = { 6, 5, 645, 5, 0, 600000, 800000, 0, 255, 0, 2, 0, 200000, 300000, 0, 255, 0, 20, 20, 32 };
Vec lbl_3_data_26D50 = { 3.7f, -9.3f, 0.0f };
s32 lbl_3_data_26D5C[11] = { 7, 1, 8, 5, 0, 1000000, 1200000, 0, 255, 0, 33 };
s32 lbl_3_data_26D88[15] = { 8, 5, 30, 5, 0, 250000, 400000, 255, 255, 255, 0, 80, 0, 100000, 34 };
s32 lbl_3_data_26DC4[15] = { 8, 16, 30, 15, 250000, 375000, 500000, 0, 0, 0, 255, 127, 0, 100000, 34 };
Vec lbl_3_data_26E00[3] = { { 2.035f, -5.718f, 1.014f }, { 1.793f, -4.523f, 0.914f }, { 1.29f, -4.119f, 0.815f } };
s32 lbl_3_data_26E24[7] = { 3, 16, 100, 0, 30000, 0, 255 };
s32 lbl_3_data_26E40[15] = { 8, 6, 60, 30000, 5, 0, 100000, 40000, 50000, 0, 220, 0, 30000, 15000, 36 };
s32 lbl_3_data_26E7C[8] = { 100, 5000, 1200000, 15000, 15000, 0, 60, 37 };
s32 lbl_3_data_26E9C[25] = {
    6, 30, 4, 5, 0, 250000, 350000, 0, 255, 0, 5, 20, 7, 2, 0, 250000, 350000, 0, 120, 0, 0, 0x00410045, 0x004D0049, 0x003F0000, 0,
};

extern void ParticleSpawnIntoKind(Vec* pos, Vec* dir, void* effect, s32 id);
extern void ParticleSpawnSwirl(Vec* pos, Vec* dir, Vec* back, BurstParams3880* burst, s32 n);
extern Particle3880* ZSortList(Particle3880* particles, s32 count);
extern void ParticleNodesFree(void* particles);
extern void ParticleSetTexture(void* texture, s32 index, s32, s32);
extern void ParticleGroupFreeKind(u8 id);
extern void ParticleListSortDepth(Emitter3880* emitter);
extern void ParticleDrawQuad(Particle3880* p, void* texture);
extern void ParticleSetQuadSizeRot(f32 width, f32 height, f32 angle);
extern void ParticleSetQuadSize(f32 width, f32 height);
extern Emitter3880* ParticleGroupFindKind(Emitter3880* start, u8 id);
extern Emitter3880* ParticleNodesAlloc(Emitter3880* emitter, s32 count, s32 exact);
extern Emitter3880* ParticleGroupCreate(BOOL (*update)(Emitter3880*), u8, s32, s32, s32, u8);

// minigame_prop_models.h declares these as void(void) placeholders

// .bss, declared in reverse address order: MWCC lays statics out last to first
static u8 lbl_3_bss_B894[0x124];
static u8 lbl_3_bss_B890[4]; // unreferenced
static Vec lbl_3_bss_B860[4];
static s8 lbl_3_bss_B85C[4];
static u8 lbl_3_bss_B858;
static TexInfo3880* lbl_3_bss_B854;
static TrailEmitter3880* lbl_3_bss_B850;

// .text:0x00157DB8 size:0x70 mapped:0x80796E4C
void ChainChompSprintPulseFxCreate(s32 end) {
    FrameEmitter3880* emitter = (FrameEmitter3880*)ParticleGroupCreate(ChainChompSprintPulseFxUpdate, 0x80, 0, 1, 1, PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_PULSE);

    if (emitter != NULL) {
        emitter->frame = 0;
        emitter->end = end;
        emitter->base.particles->_4D = 0;
        *(u32*)emitter->base.particles->color = 0xFFFFFFFF;
    }
}

// .text:0x00157AC4 size:0x2F4 mapped:0x80796B58
BOOL ChainChompSprintPulseFxUpdate(Emitter3880* emitter) {
    FrameEmitter3880* self = (FrameEmitter3880*)emitter;
    Particle3880* p = emitter->particles;
    Vec offset = { 2.775f, -6.975f, 0.0f };
    Mtx m;

    PSMTXRotRad(m, 'Y', shortAngleToRad(g_Minigame._1AF8));
    PSMTXMultVec(m, &offset, &offset);
    p->_38 = p->_3C = ChainChompSprintPulseFxSize(self->frame);
    p->pos.x = g_Minigame._1AE0 + offset.x + p->_38 * lbl_3_data_266A8[0];
    p->pos.y = g_Minigame._1AE4 + offset.y + p->_3C * lbl_3_data_266A8[1];
    p->pos.z = g_Minigame._1AE8 + offset.z;
    ParticleSetQuadSize(p->_38, p->_3C);
    ParticleDrawQuad(emitter->particles, gGameScene.textures[0]);
    if (gSystem._28 == 0) {
        self->frame++;
    }
    if (g_Minigame._1A40 != 0) {
        return TRUE;
    }
    return self->frame == self->end && g_GameLogic.gameStatus != GAME_STATUS_MVP_END_GAME;
}

// .text:0x0015791C size:0x1A8 mapped:0x807969B0
f32 ChainChompSprintPulseFxSize(s32 frame) {
    s32 cycles = (frame + 48) / 120;
    s32 phase = (frame + 48) % 120;
    f32 c;
    f32 scale;

    if (phase >= 48) {
        c = cos(3.1415927f * (1.0f + (phase - 48.0f) / 72.0f));
    } else {
        c = cos(3.1415927f * (phase / 48.0f));
    }
    scale = c / 2;
    scale += 0.5f;
    if (cycles != 0 && g_GameLogic.gameStatus != GAME_STATUS_MVP_END_GAME &&
        g_GameLogic.gameStatus != GAME_STATUS_MINIGAME_POST_MENU && g_GameLogic.gameStatus != GAME_STATUS_0x24 &&
        g_GameLogic.gameStatus != GAME_STATUS_0x26) {
        scale += 0.5f * (frame - 72.0f) / 120.0f;
    }
    return 4.0f * scale;
}

// .text:0x001578F8 size:0x24 mapped:0x8079698C
void ChainChompSprintFreeFx(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_PULSE);
}

// .text:0x0015767C size:0x27C mapped:0x80796710
BOOL PiranhaPanicLineFxUpdate(Emitter3880* emitter) {
    Vec pos;
    Vec dir;
    Vec back;
    PiranhaPanicShot* piranha;
    Vec* point;
    s16* ids;
    u32 i;
    u8 done;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_PIRANHA_PANIC && lbl_3_bss_B850->_18 == 0) {
        for (i = 0; i < 40; i++) {
            piranha = &g_Minigame.piranhaPanic._00A8[i];
            if (piranha->active != 0) {
                pos.x = piranha->pos.x;
                pos.y = -piranha->pos.y;
                pos.z = piranha->pos.z;
                point = MinigameLineFxGetPoint(i);
                PSVECSubtract(point, &pos, &dir);
                if (PSVECMag(&dir)) {
                    lbl_3_data_266B0[0]._00 = lbl_3_data_266B0[1]._00 = lbl_3_data_266B0[2]._00 =
                        gGameScene.textures[2];
                    lbl_3_data_267A0.file = (s32)gStadiumFx._004;
                    if (piranha->_1C <= 3 && piranha->_1C >= 0) {
                        ids = lbl_3_data_267E4[piranha->_1C];
                        lbl_3_data_266B0[0]._04 = ids[0];
                        lbl_3_data_266B0[1]._04 = ids[1];
                        SpawnParticleLine(&pos, &dir, &lbl_3_data_267A0);
                        if (gSystem._28 == 0) {
                            ParticleSpawnIntoKind(&pos, &dir, &lbl_3_data_266B0[1], 41);
                            ParticleSpawnIntoKind(&pos, &dir, &lbl_3_data_266B0[2], 41);
                            PSVECNormalize(&dir, &dir);
                            PSVECSubtract(&pos, point, &back);
                            ParticleSpawnSwirl(&pos, &dir, &back, &lbl_3_data_266B0[0], 41);
                        }
                    }
                }
            }
        }
        lbl_3_bss_B854 = NULL;
    }
    done = lbl_3_bss_B850->_18;
    if (done) {
        lbl_3_bss_B850 = NULL;
    }
    return done;
}

// .text:0x001575F0 size:0x8C mapped:0x80796684
Vec* MinigameLineFxGetPoint(u32 index) {
    TrailNode3880* node;

    if (lbl_3_bss_B850 != NULL) {
        node = (TrailNode3880*)lbl_3_bss_B850->base.particles;
        while (index >= 7) {
            node = node->next;
            index -= 7;
        }
        return &node->points[index];
    }
    return NULL;
}

// .text:0x00157588 size:0x68 mapped:0x8079661C
void PiranhaPanicLineFxCreate(s32 count) {
    lbl_3_bss_B850 = (TrailEmitter3880*)ParticleGroupCreate(PiranhaPanicLineFxUpdate, 0x80, 0, (count + 6) / 7, 1, PARTICLE_GROUP_KIND_PIRANHA_PANIC_LINE);
    lbl_3_bss_B850->_18 = 0;
}

// .text:0x00157570 size:0x18 mapped:0x80796604
void MinigameLineFxStop(void) {
    lbl_3_bss_B850->_18 = 1;
}

// .text:0x001573AC size:0x1C4 mapped:0x80796440
void PiranhaPanicSpawnPlayerFx(PlayerModel3880* player) {
    Vec pos;
    Vec dir;
    Mtx mtx;
    Control control;

    pos.x = lbl_3_data_268FC[player->_252][0] / 100000.0f;
    pos.y = lbl_3_data_268FC[player->_252][1] / 100000.0f;
    pos.z = lbl_3_data_268FC[player->_252][2] / 100000.0f;
    ModelPartTransformPoint(player->_255, 4, &pos);
    control.type = 0;
    CTRLSetRotation(&control, player->rot.x, player->rot.y, player->rot.z);
    CTRLBuildMatrix(&control, mtx);
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 1.0f;
    PSMTXMultVec(mtx, &dir, &dir);
    lbl_3_data_268E4[0]->_00 = lbl_3_data_268E4[1]->_00 = lbl_3_data_268E4[2]->_00 = gGameScene.textures[2];
    lbl_3_data_268E4[0]->_04 = lbl_3_data_268E4[1]->_04 = lbl_3_data_267E4[player->_254][1];
    ParticleSpawnIntoKind(&pos, &dir, lbl_3_data_268E4[0], 41);
    ParticleSpawnIntoKind(&pos, &dir, lbl_3_data_268E4[1], 41);
    ParticleSpawnIntoKind(&pos, &dir, lbl_3_data_268E4[2], 41);
}

// .text:0x0015730C size:0xA0 mapped:0x807963A0
void MinigameLineFxSetPoint(u32 index, f32 x, f32 y, f32 z) {
    Vec* point = MinigameLineFxGetPoint(index);

    if (point != NULL) {
        point->x = x;
        point->y = y;
        point->z = z;
    }
}

// .text:0x00156D04 size:0x608 mapped:0x80795D98
void PiranhaPanicDrawColorTrail(u32 index, f32 x, f32 y, f32 z) {
    Vec quad[4];
    Mtx44 proj;
    Vec a;
    Vec d;
    Vec b;
    Vec c;
    Vec* point;
    f32 angle;
    f32 zoom;
    f32 scale;
    f32 size;
    f32 w;
    f32 half;
    u32* color;
    s32 i;
    s32 n;

    color = &lbl_3_data_26B84[((PiranhaPanicState*)&g_Minigame)->_00A8[index]._1C];
    zoom = GetCamera(0)->zoom;
    scale = 1.0f / zoom;
    SprtSetLayer(13);
    point = MinigameLineFxGetPoint(index);
    if (point != NULL) {
        C_MTXFrustum(proj, -0.175f * scale, 0.175f * scale, 0.25f * scale, -0.25f * scale, 1.0f, 512.0f);
        GXSetProjection(proj, GX_PERSPECTIVE);
        PSMTXMultVec(GetCameraSnapshot(0)->view, point, &a);
        point->x = x;
        point->y = y;
        point->z = z;
        PSMTXMultVec(GetCameraSnapshot(0)->view, point, &b);
        PSVECSubtract(&a, &b, &a);
        c = a;
        angle = 0.017453292f * (f32)((rand() % 15000) / 1000.0);
        angle *= -(rand() % 2 * 2) + 1;
        a.x = c.x * cosf_kludge(angle) + c.y * -sinf_kludge(angle);
        a.y = c.x * sinf_kludge(angle) + c.y * cosf_kludge(angle);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
        size = (rand() % 500 + 1000) / 1000.0;
        i = 7;
        do {
            switch (i) {
            case 0:
            case 4:
            case 7:
                PSVECScale(&a, size * (lbl_3_data_26B94 + i * (lbl_3_data_26B98 - lbl_3_data_26B94) / 7.0f), &d);
                PSVECAdd(&b, &d, &d);
                if (i >= 4) {
                    w = (7 - i) / 4.0f + 1.0f;
                } else {
                    w = 2.0f;
                }
                half = size * (w / 2);
                quad[0].x = d.x - half;
                quad[0].y = d.y - half;
                quad[0].z = d.z;
                quad[1].x = d.x - half;
                quad[1].y = d.y + half;
                quad[1].z = d.z;
                quad[2].x = d.x + half;
                quad[2].y = d.y + half;
                quad[2].z = d.z;
                quad[3].x = d.x + half;
                quad[3].y = d.y - half;
                quad[3].z = d.z;
                GXSetBlendMode(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                if (lbl_3_bss_B858 != 0) {
                    FxDrawTexturedQuad(quad, 0xFFFFFFFF,
                                &gGameScene.textures[1]->tex[gGameScene.textures[1]->tex[0]._1C]);
                }
                if (i >= 4) {
                    w = (7 - i) / 4.0f + 1.0f;
                } else {
                    w = 2.0f;
                }
                half = size * (w / 2);
                quad[0].x = d.x - half;
                quad[0].y = d.y - half;
                quad[1].x = d.x - half;
                quad[1].y = d.y + half;
                quad[2].x = d.x + half;
                quad[2].y = d.y + half;
                quad[3].x = d.x + half;
                quad[3].y = d.y - half;
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
                n = i + 10;
                FxDrawTexturedQuad(quad, *color,
                            &gGameScene.textures[2]->tex[gGameScene.textures[2]->tex[n]._1C]);
                break;
            }
        } while (i-- != 0);
    }
}

// .text:0x00156970 size:0x394 mapped:0x80795A04
void FxDrawTexturedQuad(Vec* corners, u32 color, TexInfo3880* tex) {
    TexVertex3880 verts[4];
    Mtx mv;
    GXTexObj obj;
    GXTlutObj tlut;
    s32 i;

    PSMTXIdentity(mv);
    for (i = 0; i < 4; i++) {
        memcpy(&verts[i].pos, &corners[i], sizeof(Vec));
        verts[i].color = color;
        memcpy(verts[i].uv, lbl_3_data_26B9C[i], sizeof(verts[i].uv));
    }
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    if (lbl_3_bss_B854 != tex) {
        if (tex->tlut != NULL) {
            GXInitTexObjCI(&obj, tex->image, tex->width, tex->height, tex->format, GX_CLAMP, GX_CLAMP, GX_FALSE, 0);
            GXInitTlutObj(&tlut, tex->tlut, tex->tlutFormat, tex->tlutCount);
            GXLoadTlut(&tlut, 0);
        } else {
            GXInitTexObj(&obj, tex->image, tex->width, tex->height, tex->format, GX_CLAMP, GX_CLAMP, GX_FALSE);
        }
        GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, tex->minLod, tex->maxLod, tex->lodBias, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&obj, GX_TEXMAP0);
        lbl_3_bss_B854 = tex;
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(verts[i].pos.x, verts[i].pos.y, verts[i].pos.z);
        GXColor1u32(verts[i].color);
        GXTexCoord2f32(verts[i].uv[0], verts[i].uv[1]);
    }
}

// .text:0x00156548 size:0x428 mapped:0x807955DC
void MinigameLineFxDrawTrail(u32 index, f32 x, f32 y, f32 z) {
    Vec quad[4];
    Mtx44 proj;
    Vec a;
    Vec d;
    Vec b;
    Vec* point;
    f32 scale;
    f32 w;
    f32 half;
    f32 size = 0.5f;
    s32 i;
    s32 n;

    scale = 1.0f / GetCamera(0)->zoom;
    SprtSetLayer(13);
    point = MinigameLineFxGetPoint(index);
    if (point != NULL) {
        C_MTXFrustum(proj, -0.175f * scale, 0.175f * scale, 0.25f * scale, -0.25f * scale, 1.0f, 512.0f);
        SprtSetProjection(proj, GX_PERSPECTIVE);
        PSMTXMultVec(GetCameraSnapshot(0)->view, point, &a);
        point->x = x;
        point->y = y;
        point->z = z;
        PSMTXMultVec(GetCameraSnapshot(0)->view, point, &b);
        PSVECSubtract(&a, &b, &a);
        SprtSetBlendMode(2);
        i = 7;
        do {
            switch (i) {
            case 0:
            case 4:
            case 7:
                PSVECScale(&a, lbl_3_data_26BAC + i * (lbl_3_data_26BB0 - lbl_3_data_26BAC) / 7.0f, &d);
                PSVECAdd(&b, &d, &d);
                if (i >= 4) {
                    w = size * (7 - i) / 4.0f + size;
                } else {
                    w = size * 2.0f;
                }
                half = w / 2;
                quad[0].x = d.x - half;
                quad[0].y = d.y - half;
                quad[1].x = d.x - half;
                quad[1].y = d.y + half;
                quad[2].x = d.x + half;
                quad[2].y = d.y + half;
                quad[3].x = d.x + half;
                quad[3].y = d.y - half;
                quad[0].z = d.z;
                quad[1].z = d.z;
                quad[2].z = d.z;
                quad[3].z = d.z;
                SprtSetBlendMode(3);
                DrawSpriteQuadVerts(quad, 0xFFFFFFFF,
                            (TextureDesc*)&gGameScene.textures[1]->tex[gGameScene.textures[1]->tex[0]._1C]);
                if (i >= 4) {
                    w = size * (7 - i) / 4.0f + size;
                } else {
                    w = size * 2.0f;
                }
                half = w / 2;
                quad[0].x = d.x - half;
                quad[0].y = d.y - half;
                quad[1].x = d.x - half;
                quad[1].y = d.y + half;
                quad[2].x = d.x + half;
                quad[2].y = d.y + half;
                quad[3].x = d.x + half;
                quad[3].y = d.y - half;
                SprtSetBlendMode(2);
                n = i + 1;
                DrawSpriteQuadVerts(quad, 0xFFFFFFFF,
                            (TextureDesc*)&gGameScene.textures[1]->tex[gGameScene.textures[1]->tex[n]._1C]);
                break;
            }
        } while (i-- != 0);
    }
}

// Places a Bob-omb Derby particle at the ball, turned with the ball's spin
static inline void fn_3_SpawnAtBall(Particle3880* p) {
    Control control;
    Mtx mtx;
    Vec v;
    Vec base;
    f64 height;
    f32 rz;
    f32 ry;
    f32 rx;

    rx = 57.29578f * shortAngleToRad(g_Ball.matchFramesAndBallAngle.ballSpinAngle.yaw);
    ry = 57.29578f * shortAngleToRad(g_Ball.matchFramesAndBallAngle.ballSpinAngle.pitch);
    rz = 57.29578f * shortAngleToRad(g_Ball.matchFramesAndBallAngle.ballSpinAngle.roll);
    p->_4A = lbl_3_data_26BC0[6];
    control.type = 0;
    CTRLSetRotation(&control, rx, ry, rz);
    CTRLBuildMatrix(&control, mtx);
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
        base = lbl_3_data_26BB4;
    } else {
        PSVECScale(&lbl_3_data_26BB4, 1.5f, &base);
    }
    v.x = base.x + 1.5 * ((rand() % 40 - 20) / 100.0);
    v.y = base.y;
    v.z = base.z + 1.5 * ((rand() % 40 - 20) / 100.0);
    PSMTXMultVec(mtx, &v, &v);
    v.x += g_Ball.AtBat_Contact_BallPos.x;
    height = fabs(g_Ball.AtBat_Contact_BallPos.y);
    v.y -= height;
    v.z += g_Ball.AtBat_Contact_BallPos.z;
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;
    p->_3C = p->_38 = lbl_3_data_26BC0[2];
    p->color[3] = lbl_3_data_26BC0[4];
}

// .text:0x00156218 size:0x330 mapped:0x807952AC
void ParticleSpawnChargePitch(void) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
        ParticleChargePitchCreate();
    }
}

// .text:0x00155F08 size:0x310 mapped:0x80794F9C
void ParticleChargePitchCreate(void) {
    Emitter3880* emitter = ParticleGroupCreate(ParticleChargePitchDraw, 0x80, 0, lbl_3_data_26BC0[1], 1, PARTICLE_GROUP_KIND_CHARGE_PITCH);

    if (emitter != NULL) {
        ParticleChargePitchInitNodes(emitter);
    }
}

// .text:0x00155C28 size:0x2E0 mapped:0x80794CBC
void ParticleChargePitchInitNodes(Emitter3880* emitter) {
    Particle3880* p;
    u32 i;

    p = emitter->particles;
    emitter->_10 = gGameScene.textures[2];
    i = 0;
    do {
        p->_48 = (u8)i++;
        p->_4D = lbl_3_data_26BC0[0];
        p->_4E = 0;
        if (p->_48 == 0) {
            fn_3_SpawnAtBall(p);
        }
        p = p->next;
    } while (p != NULL);
}

// .text:0x001559E4 size:0x244 mapped:0x80794A78
void PiranhaPanicObjFxInitNode(Particle27_3880* p, Vec* pos, Vec* rot) {
    Control control;
    Mtx mtx;
    Vec v;
    Vec base;
    f64 height;

    p->_4A = lbl_3_data_26BC0[6];
    control.type = 0;
    CTRLSetRotation(&control, rot->x, rot->y, rot->z);
    CTRLBuildMatrix(&control, mtx);
    if (g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BOBOMB_DERBY) {
        base = lbl_3_data_26BB4;
    } else {
        PSVECScale(&lbl_3_data_26BB4, 1.5f, &base);
    }
    v.x = base.x + 1.5 * ((rand() % 40 - 20) / 100.0);
    v.y = base.y;
    v.z = base.z + 1.5 * ((rand() % 40 - 20) / 100.0);
    PSMTXMultVec(mtx, &v, &v);
    v.x += pos->x;
    height = fabs(pos->y);
    v.y -= height;
    v.z += pos->z;
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;
    p->_3C = p->_38 = lbl_3_data_26BC0[2];
    p->color[3] = lbl_3_data_26BC0[4];
}

// .text:0x001552AC size:0x738 mapped:0x80794340
BOOL ParticleChargePitchDraw(Emitter3880* emitter) {
    Particle3880* p;
    s32 alpha;
    s32 grey;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    ParticleListSortDepth(emitter);
    p = emitter->particles;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    do {
        if (p->_48 != 0) {
            p->_48--;
            if (p->_48 == 0) {
                fn_3_SpawnAtBall(p);
            }
        } else if (p->_4A != 0) {
            ParticleSetQuadSize(p->_38, p->_3C);
            ParticleDrawQuad(p, emitter->_10);
            if (lbl_3_data_26BC0[6] / p->_4A < 2) {
                alpha = p->color[3];
                alpha += lbl_3_data_26BC0[5] / (lbl_3_data_26BC0[6] / 2);
                if (alpha > lbl_3_data_26BC0[5]) {
                    alpha = lbl_3_data_26BC0[5];
                }
                p->color[3] = alpha;
                p->_38 += lbl_3_data_26BC0[3] / 100000.0f / (lbl_3_data_26BC0[6] / 2);
                p->_3C = p->_38;
            } else {
                alpha = p->color[3];
                alpha -= lbl_3_data_26BC0[5] / (lbl_3_data_26BC0[6] / 2);
                if (alpha < lbl_3_data_26BC0[4]) {
                    alpha = lbl_3_data_26BC0[4];
                }
                p->color[3] = alpha;
                p->_38 -= lbl_3_data_26BC0[3] / 100000.0f / (lbl_3_data_26BC0[6] / 2);
                p->_3C = p->_38;
            }
            grey = 255.0f * (p->color[3] / 255.0f);
            p->color[0] = p->color[1] = p->color[2] = grey;
            p->_4A--;
        }
        if (p->_4A == 0 && p->_48 <= 0) {
            fn_3_SpawnAtBall(p);
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x00155288 size:0x24 mapped:0x8079431C
void ParticleChargePitchFree(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_CHARGE_PITCH);
}

// .text:0x00155264 size:0x24 mapped:0x807942F8
void ParticleChargePitchFreeUnused(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_CHARGE_PITCH);
}

// .text:0x0015521C size:0x48 mapped:0x807942B0
void PiranhaPanicSpawnObjFx(s16 id, Vec* pos, Vec* rot) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES || pos == NULL || rot == NULL) {
        return;
    }
    PiranhaPanicObjFxCreate(id, pos, rot);
}

// .text:0x00154C7C size:0x5A0 mapped:0x80793D10
void PiranhaPanicObjFxCreate(s16 id, Vec* pos, Vec* rot) {
    EmitterSlot3880 tmp;
    Emitter3880* emitter;
    Emitter3880* added;
    Particle3880* last;

    emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_PIRANHA_PANIC_OBJ);
    if (emitter != NULL) {
        added = ParticleNodesAlloc(&tmp.base, lbl_3_data_26BC0[1], 1);
        if (added == NULL) {
            return;
        }
        PiranhaPanicObjFxFillNodes(added, id, pos, rot);
        last = emitter->particles;
        if (last != NULL) {
            for (; last->next != NULL; last = last->next) {}
            last->next = added->particles;
        } else {
            emitter->particles = added->particles;
        }
        emitter->count += added->count;
    } else {
        emitter = ParticleGroupCreate(PiranhaPanicObjFxUpdate, 0x80, 0, lbl_3_data_26BC0[1], 1, PARTICLE_GROUP_KIND_PIRANHA_PANIC_OBJ);
        if (emitter != NULL) {
            PiranhaPanicObjFxFillNodes(emitter, id, pos, rot);
        }
    }
}

// .text:0x001549F0 size:0x28C mapped:0x80793A84
void PiranhaPanicObjFxFillNodes(Emitter3880* emitter, s16 id, Vec* pos, Vec* rot) {
    Particle27_3880* p;
    u32 i;

    i = 0;
    p = (Particle27_3880*)emitter->particles;
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    emitter->_10 = gGameScene.textures[2];
    do {
        p->id = id;
        p->origin = pos;
        p->rotation = rot;
        p->_48 = (u8)i++;
        p->_4D = lbl_3_data_26BC0[0];
        p->_4E = 0;
        if (p->_48 == 0) {
            PiranhaPanicObjFxInitNode(p, pos, rot);
        }
        p = p->next;
    } while (p != NULL);
}

// .text:0x001542F4 size:0x6FC mapped:0x80793388
BOOL PiranhaPanicObjFxUpdate(Emitter3880* emitter) {
    Particle27_3880* p;
    s32 alpha;
    s32 grey;
    Vec deg;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    if (emitter->particles == NULL) {
        return FALSE;
    }
    p = (Particle27_3880*)(emitter->particles = ZSortList(emitter->particles, emitter->count));
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    do {
        if (p->_48 != 0) {
            p->_48--;
            if (p->_48 == 0) {
                deg.x = 57.29578f * p->rotation->x;
                deg.y = 57.29578f * p->rotation->y;
                deg.z = 57.29578f * p->rotation->z;
                PiranhaPanicObjFxInitNode(p, p->origin, &deg);
            }
        } else if (p->_4A != 0) {
            ParticleSetQuadSize(p->_38, p->_3C);
            ParticleDrawQuad((Particle3880*)p, emitter->_10);
            if (lbl_3_data_26BC0[6] / p->_4A < 2) {
                alpha = p->color[3];
                alpha += lbl_3_data_26BC0[5] / (lbl_3_data_26BC0[6] / 2);
                if (alpha > lbl_3_data_26BC0[5]) {
                    alpha = lbl_3_data_26BC0[5];
                }
                p->color[3] = alpha;
                p->_38 += 3.0f * (lbl_3_data_26BC0[3] / 100000.0f / (lbl_3_data_26BC0[6] / 2));
                p->_3C = p->_38;
            } else {
                alpha = p->color[3];
                alpha -= lbl_3_data_26BC0[5] / (lbl_3_data_26BC0[6] / 2);
                if (alpha < lbl_3_data_26BC0[4]) {
                    alpha = lbl_3_data_26BC0[4];
                }
                p->color[3] = alpha;
                p->_38 -= 3.0f * (lbl_3_data_26BC0[3] / 100000.0f / (lbl_3_data_26BC0[6] / 2));
                p->_3C = p->_38;
            }
            grey = 255.0f * (p->color[3] / 255.0f);
            p->color[0] = p->color[1] = p->color[2] = grey;
            p->_4A--;
        }
        if (p->_4A == 0 && p->_48 <= 0) {
            deg.x = 57.29578f * p->rotation->x;
            deg.y = 57.29578f * p->rotation->y;
            deg.z = 57.29578f * p->rotation->z;
            PiranhaPanicObjFxInitNode(p, p->origin, &deg);
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x00154238 size:0xBC mapped:0x807932CC
void PiranhaPanicObjFxFree(s16 id) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_PIRANHA_PANIC_OBJ);
    Particle27_3880** link;
    Particle27_3880* p;
    Particle27_3880* removed;
    Particle27_3880* last;

    if (emitter != NULL) {
        p = (Particle27_3880*)emitter->particles;
        link = (Particle27_3880**)&emitter->particles;
        last = NULL;
        removed = NULL;
        do {
            if (p->id == id) {
                *link = p->next;
                if (last != NULL) {
                    last->next = p;
                } else {
                    removed = p;
                }
                p->next = NULL;
                last = p;
                emitter->count--;
            } else {
                link = &p->next;
            }
        } while ((p = *link) != NULL);
        if (removed != NULL) {
            ParticleNodesFree(removed);
        }
    }
}

// .text:0x00154214 size:0x24 mapped:0x807932A8
void ParticleFreeKind27(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_PIRANHA_PANIC_OBJ);
}

// .text:0x001541C4 size:0x50 mapped:0x80793258
void ChainChompSprintSpawnItemFx(u8 index, u8 kind, Vec* pos) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_CHAINCHOMP_SPRINT && pos != NULL) {
        ChainChompSprintItemFxCreate(index, kind, pos);
    }
}

// .text:0x001540E4 size:0xE0 mapped:0x80793178
// The dead blocks stand in for code the original compiled to nothing: without them MWCC
// inlines this function into ChainChompSprintSpawnItemFx, which the target calls it from with bl.
void ChainChompSprintItemFxCreate(u8 index, u8 kind, Vec* pos) {
    Emitter3880* emitter;
    Particle3880* p;

    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_ITEM);
    if (emitter != NULL) {
        ChainChompSprintItemFxFillNodes(emitter, index, kind, pos);
        return;
    }
    emitter = ParticleGroupCreate(ChainChompSprintItemFxUpdate, 0x80, 0, lbl_3_data_26BDC[0] * 15, 1, PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_ITEM);
    if (emitter != NULL) {
        p = emitter->particles;
        do {
            p->_4A = 0;
            p->_4C = 0;
            p->_4F = 0xFF;
            p = p->next;
        } while (p != NULL);
        ChainChompSprintItemFxFillNodes(emitter, index, kind, pos);
        memset(lbl_3_bss_B894, 0, 0xF);
    }
}

// .text:0x00153F8C size:0x158 mapped:0x80793020
// The dead blocks stand in for code the original compiled to nothing: without them MWCC
// inlines this function at ChainChompSprintItemFxCreate's two calls, which the target makes with bl.
void ChainChompSprintItemFxFillNodes(Emitter3880* emitter, u8 index, u8 kind, Vec* pos) {
    Particle3880* p = emitter->particles;
    u8 i = 0;
    u8 flag;
    f32 height;

    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    emitter->_10 = gGameScene.textures[2];
    do {
        if (p->_4A == 0) {
            flag = i != 0;
            p->_48 = (i != 0) * lbl_3_data_26BEC[3] + i * lbl_3_data_26BDC[3] / lbl_3_data_26BDC[0];
            p->_4D = kind == 4;
            p->_4E = 0;
            p->_4F = index;
            p->color[2] = 0xFF;
            p->color[1] = 0xFF;
            p->color[0] = 0xFF;
            p->color[3] = lbl_3_data_26BDC[1];
            p->_1C.x = pos->x;
            if (p->_4D) {
                height = GetMinigameMarkerScale(2);
            } else {
                height = GetMinigameMarkerScale(0);
            }
            p->_1C.y = -pos->y - 0.1435f * height;
            p->_1C.z = pos->z;
            p->_45 = 0;
            p->_44 = 0;
            ChainChompSprintItemFxStartStage(p, flag + 1);
            i++;
        }
        p = p->next;
    } while (p != NULL && i < lbl_3_data_26BDC[0]);
}

// .text:0x00153E8C size:0x100 mapped:0x80792F20
void ChainChompSprintItemFxInitNode(Particle3880* p, Vec* pos, u8 arg2, u8 arg3, u8 arg4) {
    p->_48 = (arg4 != 0) * lbl_3_data_26BEC[3] + arg4 * lbl_3_data_26BDC[3] / lbl_3_data_26BDC[0];
    p->_4D = arg3 == 4;
    p->_4E = 0;
    p->_4F = arg2;
    p->color[0] = p->color[1] = p->color[2] = 0xFF;
    p->color[3] = lbl_3_data_26BDC[1];
    p->_1C.x = pos->x;
    p->_1C.y = -pos->y - 0.1435f * (p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0));
    p->_1C.z = pos->z;
    p->_44 = p->_45 = 0;
}

static const Vec lbl_3_rodata_38DC = { 0.0f, 0.0f, -1.0f };

// .text:0x001536A8 size:0x7E4 mapped:0x8079273C
// The cases repeat ChainChompSprintItemFxStartCenter, ChainChompSprintItemFxStartScatter and ChainChompSprintItemFxStartFlyer: calling them inlines the same code
// with each one's stack locals in the opposite order
void ChainChompSprintItemFxStartStage(Particle3880* p, u8 kind) {
    switch (kind) {
    case 1: {
        Mtx rot;
        CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
        f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
        Vec forward = lbl_3_rodata_38DC;
        Vec axis;
        Vec dir;
        Vec offset;
        f32 angle;

        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -0.354f * height;
        PSVECSubtract(&camera->eye, &p->_1C, &dir);
        PSVECNormalize(&dir, &dir);
        angle = acos(PSVECDotProduct(&forward, &dir));
        PSVECCrossProduct(&forward, &dir, &axis);
        if (PSVECMag(&axis) == 0.0f) {
            axis.x = 0.0f;
            axis.y = -1.0f;
            axis.z = 0.0f;
        }
        PSMTXRotAxisRad(rot, &axis, angle);
        PSMTXMultVec(rot, &offset, &offset);
        p->pos.x = p->_1C.x + offset.x;
        p->pos.y = p->_1C.y + offset.y;
        p->pos.z = p->_1C.z + offset.z;
        p->_38 = p->_3C = lbl_3_data_26BEC[0];
        p->_4C = 1;
        p->_4A = lbl_3_data_26BEC[3];
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = lbl_3_data_26BEC[2] / 100000.0f;
        break;
    }
    case 2: {
        Mtx rot;
        CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
        f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
        Vec forward = lbl_3_rodata_38DC;
        Vec axis;
        Vec dir;
        Vec offset;
        f32 angle;

        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -0.354f * height;
        offset.x += height * ((rand() % 50 - 25) / 100.0);
        offset.y += height * ((rand() % 50 - 25) / 100.0);
        offset.z += height * ((rand() % 50 - 25) / 100.0);
        PSVECSubtract(&camera->eye, &p->_1C, &dir);
        PSVECNormalize(&dir, &dir);
        angle = acos(PSVECDotProduct(&forward, &dir));
        PSVECCrossProduct(&forward, &dir, &axis);
        if (PSVECMag(&axis) == 0.0f) {
            axis.x = 0.0f;
            axis.y = -1.0f;
            axis.z = 0.0f;
        }
        PSMTXRotAxisRad(rot, &axis, angle);
        PSMTXMultVec(rot, &offset, &offset);
        p->pos.x = p->_1C.x + offset.x;
        p->pos.y = p->_1C.y + offset.y;
        p->pos.z = p->_1C.z + offset.z;
        p->_38 = p->_3C = lbl_3_data_26BFC[0];
        p->_4C = 2;
        p->_4A = lbl_3_data_26BFC[3];
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = lbl_3_data_26BFC[2] / 100000.0f;
        break;
    }
    case 3: {
        Mtx rot;
        CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
        f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
        Vec forward = lbl_3_rodata_38DC;
        Vec axis;
        Vec dir;
        Vec offset;
        f32 angle;

        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = -0.354f * height;
        offset.x += height * ((rand() % 50 - 25) / 100.0);
        offset.y += height * ((rand() % 50 - 25) / 100.0);
        offset.z += height * ((rand() % 50 - 25) / 100.0);
        PSVECSubtract(&camera->eye, &p->_1C, &dir);
        PSVECNormalize(&dir, &dir);
        angle = acos(PSVECDotProduct(&forward, &dir));
        PSVECCrossProduct(&forward, &dir, &axis);
        if (PSVECMag(&axis) == 0.0f) {
            axis.x = 0.0f;
            axis.y = -1.0f;
            axis.z = 0.0f;
        }
        PSMTXRotAxisRad(rot, &axis, angle);
        PSMTXMultVec(rot, &offset, &offset);
        p->pos.x = p->_1C.x + offset.x;
        p->pos.y = p->_1C.y + offset.y;
        p->pos.z = p->_1C.z + offset.z;
        p->_38 = p->_3C = lbl_3_data_26C0C[0];
        p->_4C = 3;
        p->_4A = lbl_3_data_26C0C[3];
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = -(lbl_3_data_26C0C[2] / 100000.0f);
        break;
    }
    }
}

// .text:0x001534C0 size:0x1E8 mapped:0x80792554
void ChainChompSprintItemFxStartCenter(Particle3880* p) {
    Mtx rot;
    CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
    f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
    Vec forward = lbl_3_rodata_38DC;
    Vec axis;
    Vec dir;
    Vec offset;
    f32 angle;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -0.354f * height;
    PSVECSubtract(&camera->eye, &p->_1C, &dir);
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&forward, &dir));
    PSVECCrossProduct(&forward, &dir, &axis);
    if (PSVECMag(&axis) == 0.0f) {
        axis.x = 0.0f;
        axis.y = -1.0f;
        axis.z = 0.0f;
    }
    PSMTXRotAxisRad(rot, &axis, angle);
    PSMTXMultVec(rot, &offset, &offset);
    p->pos.x = p->_1C.x + offset.x;
    p->pos.y = p->_1C.y + offset.y;
    p->pos.z = p->_1C.z + offset.z;
    p->_38 = p->_3C = lbl_3_data_26BEC[0];
    p->_4C = 1;
    p->_4A = lbl_3_data_26BEC[3];
    p->vel.x = p->vel.z = 0.0f;
    p->vel.y = lbl_3_data_26BEC[2] / 100000.0f;
}

// .text:0x001531A4 size:0x31C mapped:0x80792238
void ChainChompSprintItemFxStartScatter(Particle3880* p) {
    Mtx rot;
    CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
    f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
    Vec forward = lbl_3_rodata_38DC;
    Vec axis;
    Vec dir;
    Vec offset;
    f32 angle;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -0.354f * height;
    offset.x += height * ((rand() % 50 - 25) / 100.0);
    offset.y += height * ((rand() % 50 - 25) / 100.0);
    offset.z += height * ((rand() % 50 - 25) / 100.0);
    PSVECSubtract(&camera->eye, &p->_1C, &dir);
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&forward, &dir));
    PSVECCrossProduct(&forward, &dir, &axis);
    if (PSVECMag(&axis) == 0.0f) {
        axis.x = 0.0f;
        axis.y = -1.0f;
        axis.z = 0.0f;
    }
    PSMTXRotAxisRad(rot, &axis, angle);
    PSMTXMultVec(rot, &offset, &offset);
    p->pos.x = p->_1C.x + offset.x;
    p->pos.y = p->_1C.y + offset.y;
    p->pos.z = p->_1C.z + offset.z;
    p->_38 = p->_3C = lbl_3_data_26BFC[0];
    p->_4C = 2;
    p->_4A = lbl_3_data_26BFC[3];
    p->vel.x = p->vel.z = 0.0f;
    p->vel.y = lbl_3_data_26BFC[2] / 100000.0f;
}

// .text:0x00152AB4 size:0x6F0 mapped:0x80791B48
void ChainChompSprintCollectFx(u8 index, u8 target) {
    Emitter3880* emitter;
    Particle3880* p;
    CameraView* camera;
    Vec w;
    Vec dir;
    Vec screen;
    Vec v;
    f32 angle;
    f32 scale;
    s32 count = 0;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_CHAINCHOMP_SPRINT) {
        emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_ITEM);
        if (emitter != NULL) {
            p = emitter->particles;
            do {
                if (p->_4F == index && p->_4A != 0) {
                    p->_48 = 0;
                    p->_4F = 0xFF;
                    ChainChompSprintItemFxPlaceNode(p, TRUE);
                    camera = GetCameraSnapshot(GetCurrentCamera());
                    v.x = p->pos.x;
                    v.y = p->pos.y;
                    v.z = p->pos.z;
                    PSMTXMultVec(camera->view, &v, &screen);
                    w.x = w.y = w.z = 0.0f;
                    PSVECSubtract(&w, &camera->eye, &w);
                    p->_34 = PSVECMag(&w);
                    PSMTX44MultVec(camera->proj, &screen, &screen);
                    screen.z = -1.0f;
                    p->pos.x = screen.x;
                    p->pos.y = screen.y;
                    p->pos.z = screen.z;
                    p->_38 = p->_3C = lbl_3_data_26C0C[0] / 100000.0f;
                    v.x = v.y = p->_38;
                    v.z = p->_34;
                    PSMTX44MultVec(camera->proj, &v, &screen);
                    p->_38 = screen.x * (p->_4D ? 1.5 : 1.0);
                    p->_3C = screen.y * (p->_4D ? 1.5 : 1.0);
                    p->_4C = 3;
                    p->_4A = lbl_3_data_26C0C[3];
                    angle = 0.017453292f * (f32)(90.0 * (2.0 * (rand() / 32767.0f - 0.5)));
                    dir.x = lbl_3_data_26C1C[target][0] - p->pos.x;
                    dir.y = lbl_3_data_26C1C[target][1] - p->pos.y;
                    dir.z = 0.0f;
                    if (PSVECMag(&dir) >= 1.0) {
                        scale = 1.0f;
                    } else {
                        scale = 1.0f / (PSVECMag(&dir) / 2);
                    }
                    PSVECNormalize(&dir, &dir);
                    dir.x *= -1.0f;
                    dir.y *= -1.0f;
                    w.x = dir.x * cosf_kludge(angle) + -dir.y * sinf_kludge(angle);
                    w.y = dir.x * sinf_kludge(angle) + dir.y * cosf_kludge(angle);
                    w.z = 0.0f;
                    PSVECScale(&w, lbl_3_data_26C0C[2] / 100000.0f * scale, &w);
                    w.z = p->_34;
                    PSMTX44MultVec(camera->proj, &w, &w);
                    w.z = 0.0f;
                    p->vel.x = w.x;
                    p->vel.y = w.y;
                    p->vel.z = w.z;
                    p->color[3] = 0xFF;
                    p->_44 = target;
                    p->_45 = count++ == 0;
                }
                p = p->next;
            } while (p != NULL);
        }
    }
}

// .text:0x00152794 size:0x320 mapped:0x80791828
void ChainChompSprintItemFxStartFlyer(Particle3880* p) {
    Mtx rot;
    CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
    f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
    Vec forward = lbl_3_rodata_38DC;
    Vec axis;
    Vec dir;
    Vec offset;
    f32 angle;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -0.354f * height;
    offset.x += height * ((rand() % 50 - 25) / 100.0);
    offset.y += height * ((rand() % 50 - 25) / 100.0);
    offset.z += height * ((rand() % 50 - 25) / 100.0);
    PSVECSubtract(&camera->eye, &p->_1C, &dir);
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&forward, &dir));
    PSVECCrossProduct(&forward, &dir, &axis);
    if (PSVECMag(&axis) == 0.0f) {
        axis.x = 0.0f;
        axis.y = -1.0f;
        axis.z = 0.0f;
    }
    PSMTXRotAxisRad(rot, &axis, angle);
    PSMTXMultVec(rot, &offset, &offset);
    p->pos.x = p->_1C.x + offset.x;
    p->pos.y = p->_1C.y + offset.y;
    p->pos.z = p->_1C.z + offset.z;
    p->_38 = p->_3C = lbl_3_data_26C0C[0];
    p->_4C = 3;
    p->_4A = lbl_3_data_26C0C[3];
    p->vel.x = p->vel.z = 0.0f;
    p->vel.y = -(lbl_3_data_26C0C[2] / 100000.0f);
}

// .text:0x001524E8 size:0x2AC mapped:0x8079157C
void ChainChompSprintItemFxPlaceNode(Particle3880* p, u8 jitter) {
    Mtx rot;
    Vec offset;
    Vec dir;
    Vec axis;
    CameraView* camera = GetCameraSnapshot(GetCurrentCamera());
    f32 height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
    Vec forward = lbl_3_rodata_38DC;
    f32 angle;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -0.354f * height;
    if (jitter) {
        offset.x += height * ((rand() % 50 - 25) / 100.0);
        offset.y += height * ((rand() % 50 - 25) / 100.0);
        offset.z += height * ((rand() % 50 - 25) / 100.0);
    }
    PSVECSubtract(&camera->eye, &p->_1C, &dir);
    PSVECNormalize(&dir, &dir);
    angle = acos(PSVECDotProduct(&forward, &dir));
    PSVECCrossProduct(&forward, &dir, &axis);
    if (PSVECMag(&axis) == 0.0f) {
        axis.x = 0.0f;
        axis.y = -1.0f;
        axis.z = 0.0f;
    }
    PSMTXRotAxisRad(rot, &axis, angle);
    PSMTXMultVec(rot, &offset, &offset);
    p->pos.x = p->_1C.x + offset.x;
    p->pos.y = p->_1C.y + offset.y;
    p->pos.z = p->_1C.z + offset.z;
}

// .text:0x00151F2C size:0x5BC mapped:0x80790FC0
BOOL ChainChompSprintItemFxUpdate(Emitter3880* emitter) {
    Particle3880* p;
    f32 height;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    ParticleListSortDepth(emitter);
    p = emitter->particles;
    if (p->_4C != 3) {
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    } else {
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    do {
        if (p->_48 <= 0 && p->_4A != 0) {
            height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
            switch (p->_4C) {
            case 1:
                ChainChompSprintItemFxUpdateCenter(emitter, p);
                break;
            case 2:
                ChainChompSprintItemFxUpdateScatter(emitter, p);
                break;
            case 3:
                ChainChompSprintItemFxFlyToTarget(emitter, p);
                break;
            }
        } else if (p->_48 != 0) {
            p->_48--;
        }
        if (p->_4A == 0 && (p->_4C == 1 || p->_4C == 2)) {
            ChainChompSprintItemFxStartStage(p, 2);
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x00151D6C size:0x1C0 mapped:0x80790E00
void ChainChompSprintItemFxUpdateCenter(Emitter3880* emitter, Particle3880* p) {
    f32 height;
    s32 alpha;
    s32 step;
    f32 grow;

    ParticleSetQuadSize(p->_38, p->_3C);
    ParticleDrawQuad(p, emitter->_10);
    height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
    alpha = p->color[3];
    if (lbl_3_data_26BEC[3] / p->_4A < 2) {
        step = lbl_3_data_26BDC[2] / (lbl_3_data_26BEC[3] / 2);
        grow = lbl_3_data_26BEC[1] * height / 100000.0f / (lbl_3_data_26BEC[3] / 2);
    } else {
        step = -lbl_3_data_26BDC[2] / (lbl_3_data_26BEC[3] / 2);
        grow = -(lbl_3_data_26BEC[1] * height / 100000.0f) / (lbl_3_data_26BEC[3] / 2);
    }
    alpha += step;
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha > 255) {
        alpha = 255;
    }
    p->color[3] = alpha;
    p->_38 += grow;
    p->_3C = p->_38;
    PSVECAdd(&p->pos, &p->vel, &p->pos);
    p->_4A--;
}

// .text:0x00151BAC size:0x1C0 mapped:0x80790C40
void ChainChompSprintItemFxUpdateScatter(Emitter3880* emitter, Particle3880* p) {
    f32 height;
    s32 alpha;
    s32 step;
    f32 grow;

    ParticleSetQuadSize(p->_38, p->_3C);
    ParticleDrawQuad(p, emitter->_10);
    height = p->_4D ? GetMinigameMarkerScale(2) : GetMinigameMarkerScale(0);
    alpha = p->color[3];
    if (lbl_3_data_26BFC[3] / p->_4A < 2) {
        step = lbl_3_data_26BDC[2] / (lbl_3_data_26BFC[3] / 2);
        grow = lbl_3_data_26BFC[1] * height / 100000.0f / (lbl_3_data_26BFC[3] / 2);
    } else {
        step = -lbl_3_data_26BDC[2] / (lbl_3_data_26BFC[3] / 2);
        grow = -(lbl_3_data_26BFC[1] * height / 100000.0f) / (lbl_3_data_26BFC[3] / 2);
    }
    alpha += step;
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha > 255) {
        alpha = 255;
    }
    p->color[3] = alpha;
    p->_38 += grow;
    p->_3C = p->_38;
    PSVECAdd(&p->pos, &p->vel, &p->pos);
    p->_4A--;
}

// .text:0x001519F8 size:0x1B4 mapped:0x80790A8C
void ChainChompSprintItemFxFlyToTarget(Emitter3880* emitter, Particle3880* p) {
    Vec pull;
    Vec dir;
    Vec target;
    f32 dist;

    ChainChompSprintItemFxDrawQuad(p, emitter);
    if (gSystem._28 == 0) {
        PSVECAdd(&p->pos, &p->vel, &p->pos);
        memcpy(&pull, &p->pos, sizeof(Vec));
        pull.x = lbl_3_data_26C1C[p->_44][0] - pull.x;
        pull.y = lbl_3_data_26C1C[p->_44][1] - pull.y;
        pull.z = 0.0f;
        PSVECNormalize(&pull, &dir);
        dist = PSVECMag(&pull);
        PSVECScale(&dir, 0.0015f * (1.0f / (dist * dist)), &pull);
        PSVECAdd(&p->vel, &pull, &p->vel);
        target.x = lbl_3_data_26C1C[p->_44][0];
        target.y = lbl_3_data_26C1C[p->_44][1];
        target.z = 0.0f;
        PSVECNormalize(&target, &target);
        if (PSVECDotProduct(&dir, &target) < 0.0f || !dist) {
            p->_4A = 0;
        }
        if (p->_4A == 0 && p->_45 != 0) {
            ChainChompSprintAddShownScore(p->_44, p->_4D == 1);
            p->_45 = 0;
        }
    }
}

// .text:0x001517D0 size:0x228 mapped:0x80790864
void ChainChompSprintItemFxDrawQuad(Particle3880* p, Emitter3880* emitter) {
    f32 halfW = p->_38 / 2;
    f32 halfH = p->_3C / 2;
    Mtx mv;
    Mtx44 proj;
    Vec quad[4];
    f32 uv[4][2] = { { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f } };
    s32 i;

    quad[0].x = -halfW;
    quad[0].y = -halfH;
    quad[1].x = halfW;
    quad[1].y = -halfH;
    quad[2].x = halfW;
    quad[2].y = halfH;
    quad[3].x = -halfW;
    quad[3].y = halfH;
    quad[3].z = 0.0f;
    quad[2].z = 0.0f;
    quad[1].z = 0.0f;
    quad[0].z = 0.0f;
    PSMTXIdentity(mv);
    PSMTX44Identity(proj);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetProjection(proj, GX_PERSPECTIVE);
    ParticleSetTexture(emitter->_10, p->_4D, 0, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(p->pos.x + quad[i].x, p->pos.y + quad[i].y, -1.0f);
        GXColor1u32(*(u32*)p->color);
        GXTexCoord2f32(uv[p->_4E + i][0], uv[p->_4E + i][1]);
    }
    GXLoadPosMtxImm(GetCamera(0)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetProjection(GetCamera(0)->proj, GX_PERSPECTIVE);
}

// .text:0x00151798 size:0x38 mapped:0x8079082C
void ChainChompSprintItemFxFree(void) {
    memset(lbl_3_bss_B894, 0, 0xF);
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_ITEM);
}

// .text:0x00151760 size:0x38 mapped:0x807907F4
void ChainChompSprintItemFxFreeUnused(void) {
    memset(lbl_3_bss_B894, 0, 0xF);
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_ITEM);
}

// .text:0x00151710 size:0x50 mapped:0x807907A4
void WallBallOwnedFxSpawn(ActorModel3880* models, Vec* pos) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL && models != NULL) {
        WallBallOwnedFxCreate(models, pos);
    }
}

// .text:0x00151694 size:0x7C mapped:0x80790728
void WallBallOwnedFxCreate(ActorModel3880* models, Vec* pos) {
    Emitter3880* emitter =
        ParticleGroupCreate(WallBallOwnedFxUpdate, 0x80, 0, lbl_3_data_26C3C[1] + lbl_3_data_26C3C[9], 1, PARTICLE_GROUP_KIND_WALL_BALL_OWNED);

    if (emitter != NULL) {
        WallBallOwnedFxFillNodes((ModelEmitter3880*)emitter, models, pos);
    }
}

// .text:0x00151204 size:0x490 mapped:0x80790298
void WallBallOwnedFxFillNodes(ModelEmitter3880* emitter, ActorModel3880* models, Vec* pos) {
    Particle3880* p;
    u32 i = 0;
    s16 k = 0;

    emitter->base._10 = gGameScene.textures[2];
    emitter->models = models;
    memcpy(&emitter->pos, pos, sizeof(Vec));
    p = emitter->base.particles;
    do {
        if (i < lbl_3_data_26C3C[1]) {
            p->_48 = ++i;
            p->_4D = lbl_3_data_26C3C[0];
            p->_4C = 1;
            p->_4A = lbl_3_data_26C3C[6];
            if (p->_48 == 0) {
                WallBallOwnedFxRespawnNode(emitter, p);
            }
        } else {
            p->_48 = k++;
            p->_4D = lbl_3_data_26C3C[8];
            p->_4C = 2;
            WallBallOwnedFxRespawnBounceNode(emitter, p);
        }
        p->_4E = 0;
        p = p->next;
    } while (p != NULL);
}

// .text:0x00151068 size:0x19C mapped:0x807900FC
void WallBallOwnedFxRespawnNode(ModelEmitter3880* emitter, Particle3880* p) {
    ModelNode* model;
    Mtx mtx;
    Vec v;

    p->_4A = lbl_3_data_26C3C[6];
    model = emitter->models->set->bones[lbl_3_data_26C3C[7]];
    PSMTXIdentity(mtx);
    v.x = model->mtx[0][3];
    v.y = model->mtx[1][3];
    v.z = model->mtx[2][3];
    v.x += (rand() % 100 - 50) / 100.0;
    v.y += (rand() % 150 - 75) / 100.0;
    p->pos.x = v.x;
    p->pos.y = v.y;
    p->pos.z = v.z;
    p->_3C = p->_38 = lbl_3_data_26C3C[2];
    p->color[3] = lbl_3_data_26C3C[4];
}

// .text:0x00150D84 size:0x2E4 mapped:0x8078FE18
void WallBallOwnedFxRespawnBounceNode(ModelEmitter3880* emitter, Particle3880* p) {
    s32* range;
    f32 angle;
    f32 speed;

    p->_4A = lbl_3_data_26C3C[20];
    p->pos.x = emitter->pos.x;
    p->pos.y = -emitter->pos.y;
    p->pos.z = emitter->pos.z;
    range = &lbl_3_data_26C3C[10];
    p->_38 = p->_3C = (range[0] + rand() % (range[1] - range[0])) / 100000.0f;
    range = &lbl_3_data_26C3C[12];
    p->vel.y = (range[0] + rand() % (range[1] - range[0])) / 100000.0f;
    angle = (rand() % 36000) / 100.0;
    angle = 0.017453292f * angle;
    range = &lbl_3_data_26C3C[16];
    speed = (range[0] + rand() % (range[1] - range[0])) / 100000.0f;
    p->vel.x = speed * cosf_kludge(angle);
    p->vel.z = speed * sinf_kludge(angle);
    range = &lbl_3_data_26C3C[18];
    p->_1C.x = 57.29578f * ((range[0] + rand() % (range[1] - range[0])) / 100000.0f);
    p->_1C.x *= (rand() % 2) * -2 + 1;
    p->color[0] = p->color[1] = p->color[2] = p->color[3] = 0xFF;
}

// .text:0x00150940 size:0x444 mapped:0x8078F9D4
BOOL WallBallOwnedFxUpdate(Emitter3880* emitter) {
    ModelEmitter3880* self = (ModelEmitter3880*)emitter;
    Particle3880* p;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    if (self->models->_6C == 0) {
        return FALSE;
    }
    ParticleListSortDepth(&self->base);
    p = self->base.particles;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    do {
        if (p->_4A != 0) {
            if (p->_4C == 1) {
                WallBallOwnedFxDrawNode(self, p);
            } else if (p->_4C == 2) {
                WallBallOwnedFxDrawBounceNode(self, p);
            }
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x001504EC size:0x454 mapped:0x8078F580
void WallBallOwnedFxDrawNode(ModelEmitter3880* emitter, Particle3880* p) {
    s32 alpha;
    s32 step;
    f32 grow;

    if (p->_48 != 0) {
        p->_48--;
        if (p->_48 == 0) {
            WallBallOwnedFxRespawnNode(emitter, p);
        }
    } else {
        ParticleSetQuadSize(p->_38, p->_3C);
        ParticleDrawQuad(p, emitter->base._10);
        alpha = p->color[3];
        if (lbl_3_data_26C3C[6] / p->_4A < 2) {
            grow = lbl_3_data_26C3C[3] / 100000.0f / (lbl_3_data_26C3C[6] / 2);
            step = lbl_3_data_26C3C[5] / (lbl_3_data_26C3C[6] / 2);
        } else {
            grow = -(lbl_3_data_26C3C[3] / 100000.0f) / (lbl_3_data_26C3C[6] / 2);
            step = -lbl_3_data_26C3C[5] / (lbl_3_data_26C3C[6] / 2);
        }
        alpha += step;
        if (alpha > 255) {
            alpha = 255;
        } else if (alpha < 0) {
            alpha = 0;
        }
        p->color[3] = alpha;
        p->_38 += grow;
        p->_3C = p->_38;
        p->_4A--;
        if (p->_4A == 0) {
            WallBallOwnedFxRespawnNode(emitter, p);
        }
    }
}

// .text:0x00150120 size:0x3CC mapped:0x8078F1B4
void WallBallOwnedFxDrawBounceNode(ModelEmitter3880* emitter, Particle3880* p) {
    if (p->_48 != 0) {
        p->_48--;
        return;
    }
    ParticleSetQuadSizeRot(p->_38, p->_3C, p->_1C.x);
    ParticleDrawQuad(p, emitter->base._10);
    p->pos.x += p->vel.x;
    p->pos.y -= p->vel.y;
    p->pos.z += p->vel.z;
    if (p->pos.y > 0.0f) {
        p->pos.y = 0.0f;
        p->vel.y = -p->vel.y * (lbl_3_data_26C3C[15] / 100000.0f);
    }
    if (--p->_4A == 0) {
        WallBallOwnedFxRespawnBounceNode(emitter, p);
    }
}

// .text:0x001500C8 size:0x58 mapped:0x8078F15C
void WallBallOwnedFxClear(void) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_WALL_BALL_OWNED);
    Particle3880* p;

    if (emitter != NULL) {
        p = emitter->particles;
        do {
            p->_4A = 0;
            p->_48 = 0;
            p->_4C = 0;
            p = p->next;
        } while (p != NULL);
    }
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_WALL_BALL_OWNED);
}

// .text:0x00150070 size:0x58 mapped:0x8078F104
void WallBallOwnedFxClearUnused(void) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_WALL_BALL_OWNED);
    Particle3880* p;

    if (emitter != NULL) {
        p = emitter->particles;
        do {
            p->_4A = 0;
            p->_48 = 0;
            p->_4C = 0;
            p = p->next;
        } while (p != NULL);
    }
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_WALL_BALL_OWNED);
}

// .text:0x00150010 size:0x60 mapped:0x8078F0A4
void StarDashFxStart(s8 index) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES ||
        g_Minigame.GameMode_MiniGame != MINI_GAME_ID_STAR_DASH || index > 4 || index < 0) {
        return;
    }
    StarDashFxCreate(index);
}

// .text:0x0014F930 size:0x6E0 mapped:0x8078E9C4
void StarDashFxCreate(s8 index) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_STAR_DASH);

    if (emitter != NULL) {
        StarDashFxResetNodes(emitter, index);
    } else {
        emitter = ParticleGroupCreate(StarDashFxUpdate, 0x80, 0, lbl_3_data_26C94[1], 1, PARTICLE_GROUP_KIND_STAR_DASH);
        if (emitter != NULL) {
            StarDashFxInitNodes(emitter);
            StarDashFxResetNodes(emitter, index);
        }
    }
}

// .text:0x0014F8D0 size:0x60 mapped:0x8078E964
void StarDashFxInitNodes(Emitter3880* emitter) {
    Particle3880* p;
    u32 i;

    emitter->_10 = gGameScene.textures[2];
    i = 0;
    p = emitter->particles;
    do {
        p->_4F = 0;
        p->_4D = lbl_3_data_26C94[0];
        p->_4E = 0;
        p->_4C = i++ / 18 + 1;
        p = p->next;
    } while (p != NULL);
}

// .text:0x0014F5A4 size:0x32C mapped:0x8078E638
void StarDashFxResetNodes(Emitter3880* emitter, s8 index) {
    Particle3880* p;
    u32 i;

    i = 0;
    p = emitter->particles;
    do {
        if (p->_4C == index + 1) {
            p->_4A = lbl_3_data_26C94[7];
            p->color[3] = lbl_3_data_26C94[5];
            p->_38 = p->_3C = lbl_3_data_26C94[2] / 100000.0f;
            p->_48 = p->_4A / 18.0f * i;
            if (p->_48 == 0) {
                StarDashFxPlaceNode(p);
            }
            p->color[0] = p->color[1] = p->color[2] = 0xFF;
            i++;
            p->_34 = 0.0f;
        }
        p = p->next;
    } while (p != NULL);
}

// .text:0x0014F544 size:0x60 mapped:0x8078E5D8
void StarDashFxResetNode(Particle3880* p) {
    p->_4A = lbl_3_data_26C94[7];
    p->color[3] = lbl_3_data_26C94[5];
    p->_38 = p->_3C = lbl_3_data_26C94[2] / 100000.0f;
}

// .text:0x0014F3CC size:0x178 mapped:0x8078E460
void StarDashFxScatterNode(Particle3880* p) {
    Vec offset = { 0.0f, 0.0f, 0.0f };
    f32 drop = p->_4C < 5 ? 1.25f : 0.5f;
    s16 spreadX = p->_4C < 5 ? 20000 : 10000;
    s16 spreadY = p->_4C < 5 ? 20000 : 10000;

    offset.x += (rand() % spreadX - spreadX / 2) / 10000.0f;
    offset.y += (rand() % spreadY - spreadY / 2) / 10000.0f;
    p->pos.x = offset.x;
    p->pos.y = offset.y - drop;
    p->pos.z = offset.z;
}

// .text:0x0014ED24 size:0x6A8 mapped:0x8078DDB8
BOOL StarDashFxUpdate(Emitter3880* emitter) {
    Particle3880* p;
    s32 alpha;

    ParticleListSortDepth(emitter);
    p = emitter->particles;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    do {
        if (p->_4A != 0) {
            if (p->_48 <= 0) {
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
                ParticleSetQuadSize(p->_38, p->_3C);
                ParticleDrawQuad(p, emitter->_10);
                if (lbl_3_data_26C94[7] / p->_4A < 2) {
                    alpha = p->color[3];
                    alpha += lbl_3_data_26C94[6] / (lbl_3_data_26C94[7] / 2);
                    if (alpha > lbl_3_data_26C94[6]) {
                        alpha = lbl_3_data_26C94[6];
                    }
                    p->color[3] = alpha;
                    p->_38 += (lbl_3_data_26C94[3] - lbl_3_data_26C94[2]) / 100000.0f / (lbl_3_data_26C94[7] / 2);
                    p->_3C = p->_38;
                } else {
                    alpha = p->color[3];
                    alpha -= lbl_3_data_26C94[6] / (lbl_3_data_26C94[7] / 2);
                    if (alpha < lbl_3_data_26C94[5]) {
                        alpha = lbl_3_data_26C94[5];
                    }
                    p->color[3] = alpha;
                    p->_38 += (lbl_3_data_26C94[4] - lbl_3_data_26C94[3]) / 100000.0f / (lbl_3_data_26C94[7] / 2);
                    p->_3C = p->_38;
                }
                p->_4A--;
                if (p->_4A == 0) {
                    StarDashFxResetNode(p);
                    StarDashFxPlaceNode(p);
                }
            } else {
                p->_48--;
                if (p->_48 == 0) {
                    StarDashFxPlaceNode(p);
                }
            }
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x0014EAF4 size:0x230 mapped:0x8078DB88
void StarDashFxPlaceNode(Particle3880* p) {
    Vec offset = { 0.0f, 0.0f, 0.0f };

    if (p->_4C == 5) {
        offset.x += (rand() % 10000 - 5000) / 10000.0f;
        offset.y += (rand() % 10000 - 5000) / 10000.0f;
        p->pos.x = offset.x;
        p->pos.y = offset.y - 0.5f;
        p->pos.z = offset.z;
    } else {
        p->pos.x = p->pos.y = p->pos.z = 0.0f;
    }
    StarDashFxPlaceOnPlayer(p);
}

// .text:0x0014E9F0 size:0x104 mapped:0x8078DA84
void StarDashFxPlaceOnPlayer(Particle3880* p) {
    Vec offset;
    u8 kind;

    if (p->_4C < 5) {
        kind = lbl_3_data_26CB8[(u32)rand() % 23];
        offset.x = offset.y = offset.z = 0.0f;
        if (!ModelPartTransformPoint(p->_4C - 1, kind, &offset)) {
            memset(&offset, 0, sizeof(Vec));
            ModelPartTransformPoint(p->_4C - 1, 4, &offset);
        }
    } else {
        offset.x = g_Minigame._6E8;
        offset.y = -g_Minigame._6EC;
        offset.z = g_Minigame._6F0;
    }
    p->pos.x += offset.x;
    p->pos.y += offset.y;
    p->pos.z += offset.z;
}

// .text:0x0014E988 size:0x68 mapped:0x8078DA1C
void StarDashFxStop(s8 index) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_STAR_DASH);
    Particle3880* p;

    if (emitter != NULL) {
        p = emitter->particles;
        do {
            if (p->_4C == index + 1) {
                p->_4A = 0;
            }
            p = p->next;
        } while (p != NULL);
    }
}

// .text:0x0014E920 size:0x68 mapped:0x8078D9B4
void StarDashFxStopUnused(s8 index) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_STAR_DASH);
    Particle3880* p;

    if (emitter != NULL) {
        p = emitter->particles;
        do {
            if (p->_4C == index + 1) {
                p->_4A = 0;
            }
            p = p->next;
        } while (p != NULL);
    }
}

static inline void clearPlayerParticles(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        StarDashFxStop(i);
    }
}

// .text:0x0014E894 size:0x8C mapped:0x8078D928
void StarDashFxFreeAll(void) {
    clearPlayerParticles();
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_STAR_DASH);
}

// .text:0x0014E810 size:0x84 mapped:0x8078D8A4
void StarDashFxFreeAllUnused(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        StarDashFxStopUnused(i);
    }
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_STAR_DASH);
}

// .text:0x0014E7C0 size:0x50 mapped:0x8078D854
void StarDashSmokeFxSpawn(Vec* pos) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_STAR_DASH && pos != NULL) {
        FxSmokeSpawn(pos);
    }
}

// .text:0x0014E234 size:0x58C mapped:0x8078D2C8
void FxSmokeSpawn(Vec* pos) {
    EmitterSlot3880 tmp;
    Emitter3880* emitter;
    Emitter3880* added;
    Particle3880* last;

    emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_SMOKE);
    if (emitter != NULL) {
        added = ParticleNodesAlloc(&tmp.base, lbl_3_data_26CD0[1], 1);
        if (added == NULL) {
            return;
        }
        FxSmokeFillNodes(added, pos);
        for (last = emitter->particles; last->next != NULL; last = last->next) {}
        last->next = added->particles;
        emitter->count += added->count;
    } else {
        emitter = ParticleGroupCreate(FxSmokeListUpdate, 0x80, 0, lbl_3_data_26CD0[1], 1, PARTICLE_GROUP_KIND_SMOKE);
        if (emitter != NULL) {
            FxSmokeFillNodes(emitter, pos);
        }
    }
}

// .text:0x0014DF6C size:0x2C8 mapped:0x8078D000
void FxSmokeFillNodes(Emitter3880* emitter, Vec* pos) {
    Particle3880* p;

    p = emitter->particles;
    { int d; d = 1; }
    { int d; d = 1; }
    { int d; d = 1; }
    emitter->_10 = gGameScene.textures[2];
    do {
        p->_4D = lbl_3_data_26CD0[0];
        p->_4E = 0;
        p->pos.x = pos->x + (rand() % 1000 - 500) / 1000.0f;
        p->pos.y = -(0.75f + pos->y);
        p->pos.z = pos->z + (rand() % 1000 - 500) / 1000.0f;
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = lbl_3_data_26CD0[9] / 100000.0f;
        p->vel.y += (rand() % (s32)(1000.0f * (p->vel.y / 2)) - 1000.0f * (p->vel.y / 4)) / 1000.0f;
        p->color[0] = p->color[1] = p->color[2] = 0xFF;
        p->color[3] = lbl_3_data_26CD0[6];
        p->_1C.x = (rand() % 1000 + 500) / 1000.0f;
        p->_38 = p->_3C = lbl_3_data_26CD0[3] / 100000.0f * p->_1C.x;
        p->_4A = lbl_3_data_26CD0[2];
        p->_48 = 0;
        p = p->next;
    } while (p != NULL);
}

// .text:0x0014DD04 size:0x268 mapped:0x8078CD98
BOOL FxSmokeListUpdate(Emitter3880* emitter) {
    Particle3880* p;
    Particle3880** link;
    Particle3880* last;
    s32 alive = 0;
    s32 alpha;
    s32 step;
    f32 grow;

    p = emitter->particles = ZSortList(emitter->particles, emitter->count);
    link = &emitter->particles;
    last = NULL;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    do {
        if (p->_4A != 0) {
            ParticleSetQuadSize(p->_38, p->_3C);
            ParticleDrawQuad(p, emitter->_10);
            p->pos.y -= p->vel.y;
            p->vel.y -= lbl_3_data_26CD0[10] / 100000.0f;
            alpha = p->color[3];
            if (lbl_3_data_26CD0[2] / p->_4A < 2) {
                grow = p->_1C.x * ((lbl_3_data_26CD0[4] - lbl_3_data_26CD0[3]) / 100000.0f / (lbl_3_data_26CD0[2] / 2));
                step = (lbl_3_data_26CD0[7] - lbl_3_data_26CD0[6]) / (lbl_3_data_26CD0[2] / 2);
            } else {
                grow = p->_1C.x * ((lbl_3_data_26CD0[5] - lbl_3_data_26CD0[4]) / 100000.0f / (lbl_3_data_26CD0[2] / 2));
                step = (lbl_3_data_26CD0[8] - lbl_3_data_26CD0[7]) / (lbl_3_data_26CD0[2] / 2);
            }
            p->_38 += grow;
            p->_3C = p->_38;
            alpha += step;
            if (alpha < 0) {
                alpha = 0;
            } else if (alpha > 255) {
                alpha = 255;
            }
            p->color[3] = alpha;
            p->_4A--;
            if (p->_4A == 0) {
                *link = p->next;
                if (last != NULL) {
                    last->next = p;
                }
                last = p;
                p->next = NULL;
                emitter->count--;
            } else {
                link = &p->next;
                alive++;
            }
        }
    } while ((p = *link) != NULL);
    return alive == 0;
}

// .text:0x0014DCE0 size:0x24 mapped:0x8078CD74
void FxSmokeFree(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_SMOKE);
}

// .text:0x0014DC80 size:0x60 mapped:0x8078CD14
void BarrelBatterBarrelFxStart(s8 barrel) {
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES ||
        g_Minigame.GameMode_MiniGame != MINI_GAME_ID_BARREL_BATTER || barrel >= 15 || barrel < 0) {
        return;
    }
    BarrelBatterBarrelFxCreate(barrel);
}

// .text:0x0014D710 size:0x570 mapped:0x8078C7A4
// The else branch writes BarrelBatterBarrelFxFillNodes's body out: called there, that copy swaps its particle
// and count registers.
void BarrelBatterBarrelFxCreate(s8 barrel) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_BARREL_BATTER_BARREL);

    if (emitter != NULL) {
        BarrelBatterBarrelFxFillNodes(emitter, barrel);
    } else {
        emitter = ParticleGroupCreate(BarrelBatterBarrelFxUpdate, 0xF0, 0, lbl_3_data_26D00[2], 1, PARTICLE_GROUP_KIND_BARREL_BATTER_BARREL);
        if (emitter != NULL) {
            u8 index;
            s32 n;
            Particle3880* p;

            BarrelBatterBarrelFxInitNodes(emitter);
            index = barrel;
            n = 0;
            p = emitter->particles;
            do {
                if (p->_44 == 0 && p->_4A == 0) {
                    if (n < 3) {
                        p->_44 = 1;
                        p->_45 = index;
                        p->_46 = 0xFF;
                        p->_4D = lbl_3_data_26D00[0];
                        p->_38 = p->_3C = lbl_3_data_26D00[4];
                        p->color[3] = lbl_3_data_26D00[7];
                        BarrelBatterBarrelFxPlaceAtBarrel(p);
                        p->_4A = lbl_3_data_26D00[17];
                        p->_48 = 0;
                    } else {
                        p->_44 = 2;
                        p->_45 = index;
                        p->_46 = (n - 3) / 5;
                        p->_4D = lbl_3_data_26D00[1];
                        p->_38 = p->_3C = lbl_3_data_26D00[11];
                        p->color[3] = lbl_3_data_26D00[14];
                        p->_48 = ((n - 3) % 5) * 4 + 1;
                        p->_4A = lbl_3_data_26D00[18];
                    }
                    p->color[0] = p->color[1] = p->color[2] = 0xFF;
                    n++;
                }
                p = p->next;
            } while (p != NULL && n < 43);
        }
    }
}

// .text:0x0014D6D4 size:0x3C mapped:0x8078C768
void BarrelBatterBarrelFxInitNodes(Emitter3880* emitter) {
    Particle3880* p;

    emitter->_10 = gGameScene.textures[2];
    p = emitter->particles;
    do {
        p->_46 = 0;
        p->_45 = 0;
        p->_44 = 0;
        p->_4A = 0;
        p->_4E = 0;
        p = p->next;
    } while (p != NULL);
}

// .text:0x0014D44C size:0x288 mapped:0x8078C4E0
void BarrelBatterBarrelFxFillNodes(Emitter3880* emitter, s32 barrel) {
    u8 index = barrel;
    Particle3880* p;
    s32 n;

    n = 0;
    p = emitter->particles;
    do {
        if (p->_44 == 0 && p->_4A == 0) {
            if (n < 3) {
                p->_44 = 1;
                p->_45 = index;
                p->_46 = 0xFF;
                p->_4D = lbl_3_data_26D00[0];
                p->_38 = p->_3C = lbl_3_data_26D00[4];
                p->color[3] = lbl_3_data_26D00[7];
                BarrelBatterBarrelFxPlaceAtBarrel(p);
                p->_4A = lbl_3_data_26D00[17];
                p->_48 = 0;
            } else {
                p->_44 = 2;
                p->_45 = index;
                p->_46 = (n - 3) / 5;
                p->_4D = lbl_3_data_26D00[1];
                p->_38 = p->_3C = lbl_3_data_26D00[11];
                p->color[3] = lbl_3_data_26D00[14];
                p->_48 = ((n - 3) % 5) * 4 + 1;
                p->_4A = lbl_3_data_26D00[18];
            }
            p->color[0] = p->color[1] = p->color[2] = 0xFF;
            n++;
        }
        p = p->next;
    } while (p != NULL && n < 43);
}

// .text:0x0014D318 size:0x134 mapped:0x8078C3AC
void BarrelBatterBarrelFxPlaceAtBarrel(Particle3880* p) {
    VecXYZ* barrel = &g_Minigame.barrels[p->_45].currentPos;

    p->pos.x = barrel->x;
    p->pos.y = -(barrel->y + lbl_3_data_21770[3] / 2);
    p->pos.z = barrel->z;
    p->pos.x += (rand() % 100 - 50) / 100.0;
    p->pos.y += (rand() % 100 - 50) / 100.0;
}

// .text:0x0014D2C0 size:0x58 mapped:0x8078C354
void BarrelBatterBarrelFxFollowBone(Particle3880* p) {
    ModelSlot* actor = &gModelSystem._0068->slots[p->_45 + 16];
    ModelNode* model = actor->node->bones[p->_46];

    p->pos.x = model->mtx[0][3];
    p->pos.y = model->mtx[1][3];
    p->pos.z = model->mtx[2][3];
}

// .text:0x0014CECC size:0x3F4 mapped:0x8078BF60
BOOL BarrelBatterBarrelFxUpdate(Emitter3880* emitter) {
    Particle3880* p;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    ParticleListSortDepth(emitter);
    p = emitter->particles;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    do {
        if (p->_44 != 0 && p->_4A != 0) {
            if (p->_48 <= 0) {
                if (p->_44 == 1) {
                    BarrelBatterBarrelFxDrawGlow(emitter, p);
                } else {
                    if (p->_48 == 0) {
                        BarrelBatterBarrelFxFollowBone(p);
                    }
                    BarrelBatterBarrelFxDrawSmoke(emitter, p);
                }
                p->_4A--;
                if (p->_4A == 0) {
                    BarrelBatterBarrelFxResetNode(p);
                }
            }
            p->_48--;
        }
        p = p->next;
    } while (p != NULL);
    return FALSE;
}

// .text:0x0014CD40 size:0x18C mapped:0x8078BDD4
void BarrelBatterBarrelFxDrawGlow(Emitter3880* emitter, Particle3880* p) {
    s32 alpha;
    s32 step;
    f32 grow;

    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    ParticleSetQuadSize(p->_38, p->_3C);
    ParticleDrawQuad(p, emitter->_10);
    alpha = p->color[3];
    if (-p->_48 < lbl_3_data_26D00[3]) {
        grow = lbl_3_data_26D00[5] / 100000.0f / lbl_3_data_26D00[3];
        step = lbl_3_data_26D00[8] / lbl_3_data_26D00[3];
    } else {
        grow = (lbl_3_data_26D00[6] - lbl_3_data_26D00[5]) / 100000.0f / (lbl_3_data_26D00[17] - lbl_3_data_26D00[3]);
        step = (lbl_3_data_26D00[9] - lbl_3_data_26D00[8]) / (lbl_3_data_26D00[17] - lbl_3_data_26D00[3]);
    }
    alpha += step;
    if (alpha > 255) {
        alpha = 255;
    } else if (alpha < 0) {
        alpha = 0;
    }
    p->color[3] = alpha;
    p->color[0] = p->color[1] = p->color[2] = p->color[3];
    p->_38 += grow;
    p->_3C = p->_38;
}

// .text:0x0014CBB4 size:0x18C mapped:0x8078BC48
void BarrelBatterBarrelFxDrawSmoke(Emitter3880* emitter, Particle3880* p) {
    s32 alpha;
    s32 step;
    f32 grow;

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    ParticleSetQuadSize(p->_38, p->_3C);
    ParticleDrawQuad(p, emitter->_10);
    alpha = p->color[3];
    if (-p->_48 < lbl_3_data_26D00[10]) {
        grow = lbl_3_data_26D00[12] / 100000.0f / lbl_3_data_26D00[10];
        step = lbl_3_data_26D00[15] / lbl_3_data_26D00[10];
    } else {
        grow = (lbl_3_data_26D00[13] - lbl_3_data_26D00[12]) / 100000.0f / (lbl_3_data_26D00[18] - lbl_3_data_26D00[10]);
        step = (lbl_3_data_26D00[16] - lbl_3_data_26D00[15]) / (lbl_3_data_26D00[18] - lbl_3_data_26D00[10]);
    }
    alpha += step;
    if (alpha > 255) {
        alpha = 255;
    } else if (alpha < 0) {
        alpha = 0;
    }
    p->color[3] = alpha;
    p->color[0] = p->color[1] = p->color[2] = p->color[3];
    p->_38 += grow;
    p->_3C = p->_38;
}

// .text:0x0014CB28 size:0x8C mapped:0x8078BBBC
void BarrelBatterBarrelFxStop(s8 index) {
    if (index >= 15 || index < 0) {
        return;
    }
    BarrelBatterBarrelFxClearId(index);
}

// .text:0x0014CAB4 size:0x74 mapped:0x8078BB48
void BarrelBatterBarrelFxClearId(s8 index) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_BARREL_BATTER_BARREL);
    Particle3880* p;

    if (emitter != NULL) {
        p = emitter->particles;
        do {
            if (p->_45 == index) {
                BarrelBatterBarrelFxResetNode(p);
            }
            p = p->next;
        } while (p != NULL);
    }
}

// .text:0x0014CA98 size:0x1C mapped:0x8078BB2C
void BarrelBatterBarrelFxResetNode(Particle3880* p) {
    p->_44 = 0;
    p->_45 = 0xFF;
    p->_4A = 0;
    p->_4C = 0;
}

// .text:0x0014CA00 size:0x98 mapped:0x8078BA94
void BarrelBatterBarrelFxFreeAll(void) {
    u32 i;

    for (i = 0; i < 15; i++) {
        BarrelBatterBarrelFxClearId(i);
    }
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_BARREL_BATTER_BARREL);
}

// .text:0x0014C904 size:0xFC mapped:0x8078B998
void ChainChompSprintChompFxCreate(void) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_CHAINCHOMP_SPRINT) {
        ChainChompSprintChompFxCreateGroup();
    }
}

// .text:0x0014C830 size:0xD4 mapped:0x8078B8C4
void ChainChompSprintChompFxCreateGroup(void) {
    Emitter3880* emitter = ParticleGroupCreate(ChainChompSprintChompFxUpdate, 0x80, 0, lbl_3_data_26D5C[1], 1, PARTICLE_GROUP_KIND_CHAIN_CHOMP_SPRINT_CHOMP);

    if (emitter != NULL) {
        ChainChompSprintChompFxInitNode(emitter);
    }
}

// .text:0x0014C79C size:0x94 mapped:0x8078B830
void ChainChompSprintChompFxInitNode(Emitter3880* emitter) {
    Particle3880* p;

    emitter->_10 = gGameScene.textures[2];
    p = emitter->particles;
    p->_4D = lbl_3_data_26D5C[0];
    p->_4E = 0;
    p->_4A = lbl_3_data_26D5C[2];
    p->_38 = p->_3C = lbl_3_data_26D5C[4] / 100000.0f;
    p->color[3] = lbl_3_data_26D5C[7];
    p->color[0] = p->color[1] = p->color[2] = 0xFF;
}

// .text:0x0014C4C8 size:0x2D4 mapped:0x8078B55C
BOOL ChainChompSprintChompFxUpdate(Emitter3880* emitter) {
    Particle3880* p;
    s32 alpha;
    s32 step;
    f32 grow;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    p = emitter->particles;
    if (p->_4A != 0) {
        GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
        ChainChompSprintChompFxPlaceNode(p);
        ParticleSetQuadSize(p->_38, p->_3C);
        ParticleDrawQuad(p, emitter->_10);
        alpha = p->color[3];
        if (lbl_3_data_26D5C[2] - lbl_3_data_26D5C[3] < p->_4A) {
            grow = (lbl_3_data_26D5C[5] - lbl_3_data_26D5C[4]) / 100000.0f / lbl_3_data_26D5C[3];
            step = (lbl_3_data_26D5C[8] - lbl_3_data_26D5C[7]) / lbl_3_data_26D5C[3];
        } else {
            grow = (lbl_3_data_26D5C[6] - lbl_3_data_26D5C[5]) / 100000.0f / (lbl_3_data_26D5C[2] - lbl_3_data_26D5C[3]);
            step = (lbl_3_data_26D5C[9] - lbl_3_data_26D5C[8]) / (lbl_3_data_26D5C[2] - lbl_3_data_26D5C[3]);
        }
        alpha += step;
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha > 255) {
            alpha = 255;
        }
        p->_38 += grow;
        p->_3C = p->_38;
        p->color[3] = alpha;
        p->color[0] = p->color[1] = p->color[2] = p->color[3];
        p->_4A--;
    } else {
        return TRUE;
    }
    return FALSE;
}

// .text:0x0014C3BC size:0x10C mapped:0x8078B450
void ChainChompSprintChompFxPlaceNode(Particle3880* p) {
    Vec offset;
    Mtx rot;

    PSVECScale(&lbl_3_data_26D50, 0.75f, &offset);
    PSMTXRotRad(rot, 'Y', shortAngleToRad(g_Minigame._1AF8));
    PSMTXMultVec(rot, &offset, &offset);
    p->pos.x = g_Minigame._1AE0 + offset.x + lbl_3_data_26D5C[5] / 100000.0f / 2.0f;
    p->pos.y = offset.y - (g_Minigame._1AE4 + lbl_3_data_26D5C[5] / 100000.0f / 2.0f);
    p->pos.z = g_Minigame._1AE8 + offset.z;
}

// .text:0x0014C398 size:0x24 mapped:0x8078B42C
void ParticleFreeKind21(void) {
    ParticleGroupFreeKind(0x21);
}

// .text:0x0014C348 size:0x50 mapped:0x8078B3DC
void WallBallPosFxSpawn(Vec* pos, u8 big) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_WALLBALL && pos != NULL) {
        WallBallPosFxCreate(pos, big);
    }
}

// .text:0x0014BECC size:0x47C mapped:0x8078AF60
void WallBallPosFxCreate(Vec* pos, u8 big) {
    EmitterSlot3880 tmp;
    Emitter3880* emitter;
    Emitter3880* added;
    Particle3880* last;

    emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_WALL_BALL_POS);
    if (emitter != NULL) {
        added = ParticleNodesAlloc(&tmp.base, lbl_3_data_26D88[1], 1);
        WallBallPosFxFillNodes(added, pos, big);
        for (last = emitter->particles; last->next != NULL; last = last->next) {}
        last->next = added->particles;
        emitter->count += added->count;
    } else {
        emitter = ParticleGroupCreate(WallBallPosFxUpdate, 0x80, 0, lbl_3_data_26D88[1], 1, PARTICLE_GROUP_KIND_WALL_BALL_POS);
        if (emitter != NULL) {
            WallBallPosFxFillNodes(emitter, pos, big);
        }
    }
}

// .text:0x0014BCB0 size:0x21C mapped:0x8078AD44
void WallBallPosFxFillNodes(Emitter3880* emitter, Vec* pos, u8 big) {
    Particle3880* p;
    s32* cfg;
    u32 count;
    f32 f;
    f32 spread;
    f32 deg;
    s32 r;
    f64 delta;
    f32 radius = 2.0f;

    emitter->_10 = gGameScene.textures[2];
    count = 0;
    p = emitter->particles;
    cfg = big ? lbl_3_data_26DC4 : lbl_3_data_26D88;
    do {
        if (p->_4A == 0) {
            p->_4D = cfg[0];
            p->_4E = 0;
            p->_4A = cfg[2];
            p->_38 = p->_3C = cfg[4] / 100000.0f;
            p->color[3] = cfg[10];
            p->color[0] = cfg[7];
            p->color[1] = cfg[8];
            p->color[2] = cfg[9];
            r = rand();
            deg = 180.0 / cfg[1] * count;
            f = r / 32767.0f;
            delta = f - 0.5;
            delta = 2.0 * delta;
            spread = radius * delta;
            f = 0.017453292f * deg;
            p->pos.x = pos->x + spread * cosf_kludge(f);
            p->pos.y = pos->y - spread * sinf_kludge(f) - 1.0;
            p->pos.z = pos->z;
            p->_4F = big;
            count++;
        }
        p = p->next;
    } while (p != NULL && count < lbl_3_data_26D88[1]);
}

// .text:0x0014BA40 size:0x270 mapped:0x8078AAD4
BOOL WallBallPosFxUpdate(Emitter3880* emitter) {
    Particle3880* p;
    Particle3880** link;
    Particle3880* removed;
    Particle3880* last;
    s32* cfg;
    s32 total;
    s32 fade;
    s32 alive = 0;
    s32 alpha;
    s32 step;
    f32 grow;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    p = emitter->particles = ZSortList(emitter->particles, emitter->count);
    link = &emitter->particles;
    last = NULL;
    removed = NULL;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    do {
        if (p->_4A != 0) {
            cfg = !p->_4F ? lbl_3_data_26D88 : lbl_3_data_26DC4;
            total = cfg[2];
            fade = cfg[3];
            ParticleSetQuadSize(p->_38, p->_3C);
            ParticleDrawQuad(p, emitter->_10);
            alpha = p->color[3];
            if (total - p->_4A < fade) {
                grow = (cfg[5] - cfg[4]) / fade / 100000.0f;
                step = (cfg[11] - cfg[10]) / fade;
            } else {
                grow = (cfg[6] - cfg[5]) / (total - fade) / 100000.0f;
                step = (cfg[12] - cfg[11]) / (total - fade);
            }
            alpha += step;
            if (alpha > 255) {
                alpha = 255;
            }
            if (alpha < 0) {
                alpha = 0;
            }
            p->color[3] = alpha;
            p->_38 += grow;
            p->_3C = p->_38;
            p->_4A--;
            if (p->_4A == 0) {
                *link = p->next;
                if (last != NULL) {
                    last->next = p;
                } else {
                    removed = p;
                }
                last = p;
                p->next = NULL;
                emitter->count--;
            } else {
                link = &p->next;
                alive++;
            }
        }
    } while ((p = *link) != NULL);
    if (removed != NULL) {
        p = removed;
        do {
            p->_4C = 0;
            p->_48 = 0;
        } while ((p = p->next) != NULL);
        ParticleNodesFree(removed);
    }
    return alive == 0;
}

// .text:0x0014B9F0 size:0x50 mapped:0x8078AA84
void WallBallPosFxFree(void) {
    Emitter3880* emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_WALL_BALL_POS);
    Particle3880* p;

    if (emitter != NULL) {
        p = emitter->particles;
        do {
            p->_4A = 0;
            p = p->next;
        } while (p != NULL);
    }
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_WALL_BALL_POS);
}

// .text:0x0014B9A0 size:0x50 mapped:0x8078AA34
void BarrelBatterLauncherChargeFx(u32 duration, Vec* pos) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER && pos != NULL) {
        BarrelBatterLauncherChargeFxCreate(duration, pos);
    }
}

// .text:0x0014B92C size:0x74 mapped:0x8078A9C0
void BarrelBatterLauncherChargeFxCreate(u32 duration, Vec* pos) {
    Emitter3880* emitter = ParticleGroupCreate(BarrelBatterChargeFxUpdate, 0x80, 0, lbl_3_data_26E24[2], 1, PARTICLE_GROUP_KIND_BARREL_BATTER_CHARGE);

    if (emitter != NULL) {
        BarrelBatterChargeFxInit((PathEmitter3880*)emitter, duration, pos);
    }
}

// .text:0x0014B53C size:0x3F0 mapped:0x8078A5D0
void BarrelBatterChargeFxInit(PathEmitter3880* emitter, u32 duration, Vec* pos) {
    Vec diff;
    f32 dist;
    f32 dist2;
    Particle3880* p;
    s32 i = 0;

    emitter->_18 = *pos;
    emitter->base._10 = gGameScene.textures[2];
    emitter->_34 = duration;
    emitter->_36 = duration;
    PSVECSubtract(&lbl_3_data_26E00[0], &lbl_3_data_26E00[1], &diff);
    dist = PSVECMag(&diff);
    PSVECSubtract(&lbl_3_data_26E00[1], &lbl_3_data_26E00[2], &diff);
    dist2 = PSVECMag(&diff);
    emitter->_30 = dist / ((dist2 + dist) / duration);
    BarrelBatterChargeFxMove(emitter);
    p = emitter->base.particles;
    do {
        p->_4D = lbl_3_data_26E24[0];
        p->_4E = 0;
        p->_48 = i * (emitter->_34 / (f32)lbl_3_data_26E24[2]);
        p->color[0] = p->color[1] = p->color[2] = 0xFF;
        p->_4A = lbl_3_data_26E24[1];
        if (p->_48 == 0) {
            BarrelBatterChargeFxInitNode(emitter, p);
        }
        p = p->next;
        i++;
    } while (p != NULL);
}

// .text:0x0014B3F4 size:0x148 mapped:0x8078A488
void BarrelBatterChargeFxMove(PathEmitter3880* emitter) {
    Vec* from;
    Vec* to;
    f32 t;
    f32 height;

    if ((f32)(emitter->_34 - emitter->_36) < emitter->_30) {
        from = &lbl_3_data_26E00[0];
        to = &lbl_3_data_26E00[1];
        t = (emitter->_34 - emitter->_36) / emitter->_30;
    } else {
        from = &lbl_3_data_26E00[1];
        to = &lbl_3_data_26E00[2];
        t = (emitter->_34 - emitter->_36) / (emitter->_34 - emitter->_30);
    }
    height = GetMinigameModelScale();
    emitter->_24.x = emitter->_18.x + height * (from->x * (1.0f - t) + to->x * t);
    emitter->_24.y = emitter->_18.y + height * (from->y * (1.0f - t) + to->y * t);
    emitter->_24.z = emitter->_18.z + height * (from->z * (1.0f - t) + to->z * t);
}

// .text:0x0014B248 size:0x1AC mapped:0x8078A2DC
void BarrelBatterChargeFxInitNode(PathEmitter3880* emitter, Particle3880* p) {
    f32 angle;
    f32 dist;
    Vec offset;

    p->_38 = p->_3C = lbl_3_data_26E24[3] / 100000.0f;
    p->color[3] = lbl_3_data_26E24[5];
    angle = rand() % 360;
    angle = 0.017453292f * angle;
    dist = (rand() % 200u) / 1000.0;
    offset.x = dist * cosf_kludge(angle);
    offset.y = dist * sinf_kludge(angle);
    offset.z = 0.0f;
    p->pos.x = emitter->_24.x + offset.x;
    p->pos.y = emitter->_24.y + offset.y;
    p->pos.z = emitter->_24.z + offset.z;
    p->_4A = lbl_3_data_26E24[1];
}

// .text:0x0014AC40 size:0x608 mapped:0x80789CD4
BOOL BarrelBatterChargeFxUpdate(Emitter3880* emitter) {
    PathEmitter3880* self = (PathEmitter3880*)emitter;
    Particle3880* p;
    s32 step;
    s32 alpha;
    f32 grow;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    ParticleListSortDepth(&self->base);
    p = self->base.particles;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
    if (gSystem._28 == 0) {
        BarrelBatterChargeFxMove(self);
        self->_36--;
    }
    step = (lbl_3_data_26E24[6] - lbl_3_data_26E24[5]) / lbl_3_data_26E24[1] * 2;
    grow = 2.0f * ((lbl_3_data_26E24[4] - lbl_3_data_26E24[3]) / 100000.0f / lbl_3_data_26E24[1]);
    do {
        if (p->_4A != 0) {
            if (p->_48 > 0) {
                p->_48--;
                if (p->_48 == 0) {
                    BarrelBatterChargeFxInitNode(self, p);
                }
            } else {
                ParticleSetQuadSize(p->_38, p->_3C);
                ParticleDrawQuad(p, self->base._10);
                alpha = p->color[3];
                if (lbl_3_data_26E24[1] / p->_4A < 2) {
                    grow = fabs(grow);
                    step = fabs(step);
                } else {
                    grow = -1.0 * fabs(grow);
                    step = -1.0 * fabs(step);
                }
                alpha += step;
                if (alpha > 255) {
                    alpha = 255;
                }
                if (alpha < 0) {
                    alpha = 0;
                }
                p->_38 += grow;
                p->_3C = p->_38;
                p->color[3] = alpha;
                p->_4A--;
                if (p->_4A == 0) {
                    BarrelBatterChargeFxInitNode(self, p);
                }
            }
        }
        p = p->next;
    } while (p != NULL);
    return self->_36 == 0;
}

// .text:0x0014AC1C size:0x24 mapped:0x80789CB0
void BarrelBatterChargeFxFree(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_BARREL_BATTER_CHARGE);
}

// .text:0x0014A90C size:0x310 mapped:0x807899A0
void BarrelBatterLauncherBurstFx(Vec* pos) {
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES &&
        g_Minigame.GameMode_MiniGame == MINI_GAME_ID_BARREL_BATTER && pos != NULL) {
        BarrelBatterBurstFxCreate(pos);
    }
}

// .text:0x0014A62C size:0x2E0 mapped:0x807896C0
void BarrelBatterBurstFxCreate(Vec* pos) {
    Emitter3880* emitter = ParticleGroupCreate(BarrelBatterBurstFxUpdate, 0x80, 0, lbl_3_data_26E40[1], 1, PARTICLE_GROUP_KIND_BARREL_BATTER_BURST);

    if (emitter != NULL) {
        BarrelBatterBurstFxFillNodes(emitter, pos);
    }
}

// .text:0x0014A37C size:0x2B0 mapped:0x80789410
void BarrelBatterBurstFxFillNodes(Emitter3880* emitter, Vec* pos) {
    Particle3880* p;
    u32 i;
    f32 angle;

    emitter->_10 = gGameScene.textures[2];
    p = emitter->particles;
    i = 0;
    do {
        p->_4D = lbl_3_data_26E40[0];
        p->_4E = 0;
        p->_4A = lbl_3_data_26E40[2];
        p->_48 = 0;
        p->pos.x = pos->x;
        p->pos.y = -pos->y;
        p->pos.z = pos->z;
        angle = 360 / lbl_3_data_26E40[1] * i;
        angle = 0.017453292f * angle;
        p->pos.x += lbl_3_data_26E40[3] * cosf_kludge(angle) / 100000.0f;
        p->pos.y += lbl_3_data_26E40[3] * sinf_kludge(angle) / 100000.0f;
        p->_38 = p->_3C = lbl_3_data_26E40[5] / 100000.0f;
        p->color[0] = p->color[1] = p->color[2] = 0xFF;
        p->color[3] = lbl_3_data_26E40[9];
        p->vel.x = 0.0f;
        p->vel.y = lbl_3_data_26E40[12] - rand() % lbl_3_data_26E40[13];
        p->vel.y /= 100000.0f;
        p->vel.y *= (rand() % 2) * -2 + 1;
        p->vel.z = lbl_3_data_26E40[6] - rand() % lbl_3_data_26E40[7];
        p->vel.z /= 100000.0f;
        i++;
        p = p->next;
    } while (p != NULL);
}

// .text:0x0014A188 size:0x1F4 mapped:0x8078921C
BOOL BarrelBatterBurstFxUpdate(Emitter3880* emitter) {
    Particle3880* p;
    s32 alpha;
    s32 alive = 0;
    s32 step;
    f32 grow;

    if (gSystem._28 != 0) {
        return FALSE;
    }
    ParticleListSortDepth(emitter);
    p = emitter->particles;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    do {
        if (p->_4A != 0) {
            alpha = p->color[3];
            ParticleSetQuadSizeRot(p->_38, p->_3C, p->vel.x);
            ParticleDrawQuad(p, emitter->_10);
            if (lbl_3_data_26E40[2] - p->_4A < lbl_3_data_26E40[4]) {
                grow = (p->vel.z - lbl_3_data_26E40[5] / 100000.0f) / lbl_3_data_26E40[4];
                step = (lbl_3_data_26E40[10] - lbl_3_data_26E40[9]) / lbl_3_data_26E40[4];
            } else {
                grow = (lbl_3_data_26E40[8] / 100000.0f + p->vel.z) / (lbl_3_data_26E40[2] - lbl_3_data_26E40[4]);
                step = (lbl_3_data_26E40[11] - lbl_3_data_26E40[10]) / (lbl_3_data_26E40[2] - lbl_3_data_26E40[4]);
            }
            alpha += step;
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 255) {
                alpha = 255;
            }
            p->color[3] = alpha;
            p->_38 += grow;
            p->_3C = p->_38;
            p->vel.x += p->vel.y;
            if (--p->_4A != 0) {
                alive++;
            }
        }
        p = p->next;
    } while (p != NULL);
    return alive == 0;
}

// .text:0x0014A164 size:0x24 mapped:0x807891F8
void BarrelBatterBurstFxFree(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_BARREL_BATTER_BURST);
}

// .text:0x0014A070 size:0xF4 mapped:0x80789104
void ConfettiFxSetPlayers(s32* values, s32 count) {
    u32 i;

    lbl_3_bss_B85C[0] = -1;
    lbl_3_bss_B85C[1] = -1;
    lbl_3_bss_B85C[2] = -1;
    lbl_3_bss_B85C[3] = -1;
    if (count > 4 || count == 0 || values == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        lbl_3_bss_B85C[i] = values[i];
    }
}

// .text:0x00149BA8 size:0x4C8 mapped:0x80788C3C
void ConfettiFxSpawnForPlayers(void) {
    PlayerEmitter3880* emitter;
    u32 i;
    s8 player;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_MINIGAMES &&
        g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        lbl_3_data_26E7C[5] = 930000;
    } else {
        lbl_3_data_26E7C[5] = 750000;
    }
    for (i = 0; i < 4; i++) {
        player = lbl_3_bss_B85C[i];
        if (player > -1) {
            emitter = (PlayerEmitter3880*)ParticleGroupCreate(ConfettiFxUpdate, 0x80, 0, lbl_3_data_26E7C[0], 1, PARTICLE_GROUP_KIND_MINIGAME_CONFETTI);
            if (emitter != NULL) {
                emitter->player = player;
                ConfettiFxInitNodes(emitter);
            }
        }
    }
}

// .text:0x0014975C size:0x44C mapped:0x807887F0
void ConfettiFxSpawn(s8 player) {
    PlayerEmitter3880* emitter = (PlayerEmitter3880*)ParticleGroupCreate(ConfettiFxUpdate, 0x80, 0, lbl_3_data_26E7C[0], 1, PARTICLE_GROUP_KIND_MINIGAME_CONFETTI);

    if (emitter != NULL) {
        emitter->player = player;
        ConfettiFxInitNodes(emitter);
    }
}

// .text:0x00149340 size:0x41C mapped:0x807883D4
void ConfettiFxInitNodes(PlayerEmitter3880* emitter) {
    Particle3880* p = emitter->base.particles;
    u32 i = 0;

    do {
        p->_4A = i;
        p->_38 = lbl_3_data_26E7C[3] / 100000.0f;
        p->_3C = lbl_3_data_26E7C[4] / 100000.0f;
        ConfettiFxRespawnNode(emitter, p);
        p->_48 = (i % 5 * (lbl_3_data_26E7C[0] / 5) + rand() % (lbl_3_data_26E7C[0] / 5)) * 2;
        i++;
        p = p->next;
    } while (p != NULL);
}

// .text:0x00148FD0 size:0x370 mapped:0x80788064
void ConfettiFxRespawnNode(PlayerEmitter3880* emitter, Particle3880* p) {
    u8 base = lbl_3_data_26E7C[6];
    u8 span = 0xFF - lbl_3_data_26E7C[6];
    ModelActor* player = gModelSystem.actors[emitter->player];
    f32 angle;
    s32 range;

    p->pos.x = 0.0f;
    p->pos.y = -(lbl_3_data_26E7C[5] / 100000.0f + player->pos.y);
    p->pos.z = 0.0f;
    angle = scaleValue(15.0f, (lbl_3_data_26E7C[0] / 2 - p->_4A) / (lbl_3_data_26E7C[0] / 2.0f));
    ConfettiFxSetNodeVelocity(p, angle);
    p->_1C.x = p->_1C.y = p->_1C.z = 0.0f;
    range = 1000.0f * (lbl_3_data_26E7C[2] / 100000.0f);
    p->_28 = (rand() % range) / 1000.0f;
    p->_2C = (rand() % range) / 1000.0f;
    p->_30 = (rand() % range) / 1000.0f;
    p->color[3] = p->_47 = 0xFF;
    p->color[1] = base + rand() % span;
    p->color[2] = base + rand() % span;
    p->_44 = base + rand() % span;
    p->_45 = base + rand() % span;
    p->_46 = base + rand() % span;
    p->_4C = 0;
}

// .text:0x00148EF0 size:0xE0 mapped:0x80787F84
void ConfettiFxSetNodeVelocity(Particle3880* p, f32 angle) {
    f32 rad = 0.017453292f * angle;
    f32 s = sinf_kludge(rad);
    f32 c = cosf_kludge(rad);

    p->vel.x = s * lbl_3_data_26E7C[1] / 100000.0f;
    p->vel.y = c * lbl_3_data_26E7C[1] / 100000.0f;
    p->vel.z = 0.0f;
}

// .text:0x0014841C size:0xAD4 mapped:0x807874B0
BOOL ConfettiFxUpdate(Emitter3880* emitter) {
    PlayerEmitter3880* self = (PlayerEmitter3880*)emitter;
    Particle3880* p = self->base.particles;
    ModelActor* player = gModelSystem.actors[self->player];

    ConfettiFxSetupGX();
    do {
        if (p->_48 <= 0) {
            ConfettiFxLoadNodeMtx(self, p);
            DrawTwoSidedQuad(p);
            PSVECAdd(&p->vel, &p->pos, &p->pos);
            PSVECAdd((Vec*)&p->_28, &p->_1C, &p->_1C);
            if (RandOneInFive() != 0) {
                Vec up = { 0.0f, 1.0f, 0.0f };
                Vec dir;
                f32 angle;
                f32 jitter;

                memcpy(&dir, &p->vel, sizeof(Vec));
                PSVECNormalize(&dir, &dir);
                angle = 57.29578f * (f32)acos(PSVECDotProduct(&up, &dir));
                if (dir.x < 0.0f) {
                    angle *= -1.0f;
                }
                jitter = 20.0 * (2.0 * (rand() / 32767.0f - 0.5));
                if (fabs(angle + jitter) > 20.0) {
                    angle = 20.0 * (fabs(angle) / angle);
                } else {
                    angle = angle + jitter;
                }
                ConfettiFxSetNodeVelocity(p, angle);
                p->_4C++;
            }
            if (-p->pos.y - p->_3C < player->pos.y) {
                ConfettiFxRespawnNode(self, p);
            }
        } else {
            p->_48--;
        }
        p = p->next;
    } while (p != NULL);
    ConfettiFxRestoreGX();
    return FALSE;
}

// .text:0x001483D4 size:0x48 mapped:0x80787468
u8 RandOneInFive(void) {
    return rand() % 5 == 0;
}

// .text:0x00148254 size:0x180 mapped:0x807872E8
void ConfettiFxLoadNodeMtx(PlayerEmitter3880* emitter, Particle3880* p) {
    Vec pos;
    Mtx mtx;
    Control control;
    f32 halfW = p->_38 / 2;
    f32 halfH = p->_3C / 2;
    ModelActor* player = gModelSystem.actors[emitter->player];

    lbl_3_bss_B860[0].x = -halfW;
    lbl_3_bss_B860[0].y = -halfH;
    lbl_3_bss_B860[1].x = halfW;
    lbl_3_bss_B860[1].y = -halfH;
    lbl_3_bss_B860[2].x = halfW;
    lbl_3_bss_B860[2].y = halfH;
    lbl_3_bss_B860[3].x = -halfW;
    lbl_3_bss_B860[3].y = halfH;
    PSMTXInverse(GetCamera(0)->view, mtx);
    mtx[0][1] = mtx[1][0] = mtx[1][2] = mtx[2][1] = 0.0f;
    mtx[1][1] = 1.0f;
    pos.x = p->pos.x;
    pos.y = p->pos.y;
    pos.z = p->pos.z;
    PSMTXMultVecSR(mtx, &pos, &pos);
    control.type = 0;
    CTRLSetRotation(&control, p->_1C.x, p->_1C.y, p->_1C.z);
    CTRLSetTranslation(&control, player->pos.x + pos.x, -player->pos.y + pos.y, player->pos.z + pos.z);
    CTRLBuildMatrix(&control, mtx);
    PSMTXConcat(GetCamera(0)->view, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

// .text:0x001480E0 size:0x174 mapped:0x80787174
void DrawTwoSidedQuad(Particle3880* p) {
    s32 i;

    GXSetCullMode(GX_CULL_BACK);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(lbl_3_bss_B860[i].x, lbl_3_bss_B860[i].y, lbl_3_bss_B860[i].z);
        GXColor1u32(*(u32*)p->color);
    }
    GXSetCullMode(GX_CULL_FRONT);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        GXPosition3f32(lbl_3_bss_B860[i].x, lbl_3_bss_B860[i].y, lbl_3_bss_B860[i].z);
        GXColor1u32(*(u32*)&p->_44);
    }
}

// .text:0x00147F94 size:0x14C mapped:0x80787028
void ConfettiFxSetupGX(void) {
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

// .text:0x00147E20 size:0x174 mapped:0x80786EB4
void ConfettiFxRestoreGX(void) {
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetCullMode(GX_CULL_NONE);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXLoadPosMtxImm(GetCamera(0)->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
}

// .text:0x00147DFC size:0x24 mapped:0x80786E90
void ParticleFreeKind25(void) {
    ParticleGroupFreeKind(PARTICLE_GROUP_KIND_MINIGAME_CONFETTI);
}

// .text:0x00147CFC size:0x100 mapped:0x80786D90
void ThrownBallTrailSpawn(Vec* pos) {
    EmitterSlot3880 tmp;
    Emitter3880* emitter;
    Emitter3880* added;
    Particle3880* last;

    if (pos == NULL) {
        return;
    }
    emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_THROWN_BALL_TRAIL);
    if (emitter != NULL) {
        added = ParticleNodesAlloc(&tmp.base, lbl_3_data_26E9C[2] + lbl_3_data_26E9C[12], 1);
        if (added == NULL) {
            return;
        }
        ThrownBallTrailInit(added, pos);
        for (last = emitter->particles; last->next != NULL; last = last->next) {}
        last->next = added->particles;
        emitter->count += added->count;
    } else {
        emitter = ParticleGroupCreate(ThrownBallTrailDraw, 0x80, 0, lbl_3_data_26E9C[2] + lbl_3_data_26E9C[12], 1, PARTICLE_GROUP_KIND_THROWN_BALL_TRAIL);
        if (emitter != NULL) {
            ThrownBallTrailInit(emitter, pos);
        }
    }
}

// .text:0x00147C00 size:0xFC mapped:0x80786C94
void ThrownBallTrailSpawnUnchecked(Vec* pos) {
    EmitterSlot3880 tmp;
    Emitter3880* emitter;
    Emitter3880* added;
    Particle3880* last;

    emitter = ParticleGroupFindKind(NULL, PARTICLE_GROUP_KIND_THROWN_BALL_TRAIL);
    if (emitter != NULL) {
        added = ParticleNodesAlloc(&tmp.base, lbl_3_data_26E9C[2] + lbl_3_data_26E9C[12], 1);
        if (added == NULL) {
            return;
        }
        ThrownBallTrailInit(added, pos);
        for (last = emitter->particles; last->next != NULL; last = last->next) {}
        last->next = added->particles;
        emitter->count += added->count;
    } else {
        emitter = ParticleGroupCreate(ThrownBallTrailDraw, 0x80, 0, lbl_3_data_26E9C[2] + lbl_3_data_26E9C[12], 1, PARTICLE_GROUP_KIND_THROWN_BALL_TRAIL);
        if (emitter != NULL) {
            ThrownBallTrailInit(emitter, pos);
        }
    }
}

// .text:0x00147778 size:0x488 mapped:0x8078680C
void ThrownBallTrailInit(Emitter3880* emitter, Vec* pos) {
    s16 frame;
    Particle3880* p;
    u32 i = 0;
    u8 count = lbl_3_data_26E9C[2];
    u8 count2 = lbl_3_data_26E9C[12];
    f64 angle;

    if (pos->y > 0.0f) {
        pos->y *= -1.0f;
    }
    frame = 0;
    emitter->_10 = gGameScene.textures[2];
    p = emitter->particles;
    do {
        if (i < count) {
            p->_4C = 1;
            p->vel.x = i == 0 ? 3.0f : 1.5f;
            p->_4A = lbl_3_data_26E9C[1];
            p->_38 = p->_3C = lbl_3_data_26E9C[4] / 100000.0f * p->vel.x;
            p->color[3] = lbl_3_data_26E9C[7];
            memcpy(&p->pos, pos, sizeof(Vec));
            if (i != 0) {
                angle = 0.01745329238474369 * (360.0 / count) * (i - 1);
                p->pos.x += 1.5f * cosf_kludge(angle);
                p->pos.y += 1.5f * sinf_kludge(angle);
                p->pos.x += 0.5 * (rand() / 32767.0f - 1.0);
                p->pos.y += 0.5 * (rand() / 32767.0f - 1.0);
            }
            p->_4D = lbl_3_data_26E9C[0];
            p->_48 = frame;
        } else {
            p->_4C = 2;
            p->_4A = lbl_3_data_26E9C[11];
            p->_38 = p->_3C = lbl_3_data_26E9C[14] / 100000.0f;
            p->color[3] = lbl_3_data_26E9C[17];
            memcpy(&p->pos, pos, sizeof(Vec));
            angle = 0.01745329238474369 * (360.0 / count2) * (u8)(i - count);
            p->pos.x += 2.5f * cosf_kludge(angle);
            p->pos.y += 2.5f * sinf_kludge(angle);
            p->pos.x += 0.20000000298023224 * (2.0 * (rand() / 32767.0f - 0.5));
            p->pos.y += 0.2f * (-1.0f * (rand() / 32767.0f));
            p->_4D = lbl_3_data_26E9C[10];
            p->_48 = 5;
        }
        p->color[0] = p->color[1] = p->color[2] = 0xFF;
        frame += 2;
        i++;
        p->_4E = 0;
        p = p->next;
    } while (p != NULL);
}

static inline s32 fn_3_ParamBase(u8 kind) {
    s32 base = 10;
    if (kind == 1) {
        base = 0;
    }
    return base;
}

// .text:0x0014737C size:0x3FC mapped:0x80786410
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
#endif
BOOL ThrownBallTrailDraw(Emitter3880* emitter) {
    Particle3880* p;
    Particle3880** link;
    Particle3880* last;
    s32 alive = 0;
    s32 grow;
    s32 life;
    s32 alpha;
    s32 step;
    s32 startAlpha;
    f32 scale;
    f32 size;

    p = emitter->particles = ZSortList(emitter->particles, emitter->count);
    link = &emitter->particles;
    last = NULL;
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    do {
        if (p->_4A != 0) {
            if (p->_48 <= 0) {
                s32 field;
                s32 alphaBase;

                grow = p->_4C == 1 ? lbl_3_data_26E9C[3] : lbl_3_data_26E9C[13];
                life = p->_4C == 1 ? lbl_3_data_26E9C[1] : lbl_3_data_26E9C[11];
                if (p->_4C == 1) {
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
                } else {
                    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                }
                ParticleSetQuadSize(p->_38, p->_3C);
                ParticleDrawQuad(p, emitter->_10);
                alpha = p->color[3];
                scale = p->_4C == 1 ? p->vel.x : 1.0f;
                if (grow > life - p->_4A) {
                    s32 base;
                    f32 endSize;

                    base = fn_3_ParamBase(p->_4C);
                    field = 10;
                    if (p->_4C == 1) {
                        field = 0;
                    }
                    endSize = lbl_3_data_26E9C[field + 5];
                    field = base * sizeof(s32);
                    field = ((const s32*)((const u8*)&lbl_3_data_26E9C + field))[4];
                    size = scale * ((endSize / 100000.0f - field / 100000.0f) / grow);
                    alphaBase = 10;
                    if (p->_4C == 1) {
                        alphaBase = 0;
#ifdef __MWERKS__
                        {
                            BOOL firstRow = alphaBase < 1;
                            (void)firstRow;
                        }
#endif
                    }
                    alphaBase *= sizeof(s32);
                    startAlpha = ((const s32*)((const u8*)&lbl_3_data_26E9C + alphaBase))[7];
                    step = (lbl_3_data_26E9C[fn_3_ParamBase(p->_4C) + 8] - startAlpha) / grow;
#ifdef __MWERKS__
                    {
                        BOOL secondRow = alphaBase != 0;
                        (void)secondRow;
                    }
#endif
                } else {
                    s32 base = 10;

                    if (p->_4C == 1) {
                        base = 0;
                    }
                    size = scale * ((lbl_3_data_26E9C[fn_3_ParamBase(p->_4C) + 6] / 100000.0f -
                                     lbl_3_data_26E9C[base + 5] / 100000.0f) / (life - grow));
                    startAlpha = lbl_3_data_26E9C[fn_3_ParamBase(p->_4C) + 8];
                    step = (lbl_3_data_26E9C[fn_3_ParamBase(p->_4C) + 9] - startAlpha) / (life - grow);
                }
#ifdef __MWERKS__
                /* Keep the two index registers distinct through particle removal. */
                field = 0;
                alphaBase = 0;
#endif
                alpha += step;
                if (alpha < 0) {
                    alpha = 0;
                } else if (alpha > 255) {
                    alpha = 255;
                }
                p->_3C = p->_38 = p->_38 + size;
                p->color[3] = alpha;
                p->pos.y -= p->_4C == 1 ? 0.0f : 0.05f;
                p->_4A--;
                if (p->_4A == 0) {
#ifdef __MWERKS__
                    {
                        BOOL hasField = field != 0;
                        BOOL hasAlpha = alphaBase != 0;
                        (void)hasField;
                        (void)hasAlpha;
                    }
#endif
                    *link = p->next;
                    if (last != NULL) {
                        last->next = p;
                    }
                    last = p;
                    p->next = NULL;
                    emitter->count--;
                } else {
                    link = &p->next;
                    alive++;
                }
            } else {
                p->_48--;
                link = &p->next;
                alive++;
            }
        }
    } while ((p = *link) != NULL);
    return alive == 0;
}
#ifdef __MWERKS__
#pragma pop
#endif
