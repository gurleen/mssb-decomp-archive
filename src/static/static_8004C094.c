#include "static/static_8004C094.h"
#include "static/static_8004AC00.h"
#include "static/static_8004B284.h"
#include "static/particle.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"

typedef struct EffectParams {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 _0C[13];
    /* 0x40 */ s32 _40;
    /* 0x44 */ s32 _44;
    /* 0x48 */ s32 _48;
    /* 0x4C */ s32 _4C;
} EffectParams; // size: 0x50

typedef struct EffectActor {
    /* 0x000 */ u8 _000[0x252];
    /* 0x252 */ s8 _252;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 _254;
    /* 0x255 */ u8 _255[0x25D - 0x255];
    /* 0x25D */ u8 _25D;
} EffectActor;

static EffectParams lbl_800FC720 = {
    0, 4, 20, { 80000, 30000, 78000, 60, 10, 109000, 101000, 0, 40, 12800000, 0, 0, 0 }, 0xFFFFFF00, 0, 75000, 0,
};

// Timing values use units of 1/100000. Action 0x48 uses the third emitter.
static s32 burstStart[3] = { 500000, 2050000, 200000 };
static s32 burstEnd[3] = { 1100000, 2300000, 500000 };
static s32 burstPeriod[3] = { 450000, 400000, 400000 };
static s32 burstWindow[3] = { 1100000, 2400000, 600000 };
static EffectParams bursts[3] = {
    { 0, 4, 20, { 60000, 20000, 88000, 28, 4, 109000, 101000, 0, 128, 10100000, 0, 0, 0 }, 0xFFFFFF00, 0, 75000, 0 },
    { 0, 4, 20, { 60000, 20000, 88000, 28, 4, 109000, 101000, 0, 128, 10100000, 0, 0, 0 }, 0xFFFFFF00, 0, 75000, 0 },
    { 0, 4, 20, { 60000, 20000, 88000, 28, 4, 109000, 101000, 0, 128, 10100000, 0, 0, 0 }, 0xFFFFFF00, 0, 75000, 0 },
};

EffectParams* lbl_803CB860 = &lbl_800FC720;
u8 lbl_803CB864[2][3] = { { 255, 255, 255 }, { 255, 182, 100 } };

extern BOOL ModelPartTransformPoint(s32 idx, s32 kind, Vec* pos);

static inline u32 effectColor(const u8* rgb) {
    return ((u32)rgb[0] << 24) | (((u32)rgb[1] << 16) & 0xFF0000) | (((u32)rgb[2] << 8) & 0xFF00);
}

// .text:0x8004C510 size:0xE8
void fn_8004C510(void* actor, s32 a, s32 color, f32 t) {
    EffectActor* p = actor;
    Vec pos;

    if (t == 0.0f) {
        fn_80062D94(actor, a, color, t);
        return;
    }
    if (t == lbl_800FBD80[p->_252]) {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        ModelPartTransformPoint(p->_254, 4, &pos);
        pos.y = 0.0f;
        lbl_803CB860->_00 = lbl_803CBD0C;
        lbl_803CB860->_40 = effectColor(lbl_800FC0FC[color]);
        ParticleSpawnKind5(&pos, lbl_803CB860);
    }
}

// .text:0x8004C19C size:0x374
void fn_8004C19C(void* actor, s32 action, s32 color, f32 t) {
    EffectActor* p = actor;
    f32 end;
    f32 start;
    f32 period;
    f32 elapsed;
    Vec pos;
    s32 i;

    if ((p->_252 & 0xFF) == 18) {
        if (action == 0x48) {
            if (t < burstWindow[2] / 100000.0f) {
                p->_25D = 2;
            }
            end = burstEnd[2] / 100000.0f;
            start = burstStart[2] / 100000.0f;
            period = burstPeriod[2] / 100000.0f;
            if (t < end) {
                elapsed = t - start;
                if (elapsed >= 0.0f) {
                    while (elapsed >= period) {
                        elapsed -= period;
                    }
                    if (elapsed == 0.0f) {
                        pos.x = 0.0f;
                        pos.y = 0.0f;
                        pos.z = 0.0f;
                        ModelPartTransformPoint(p->_254, 4, &pos);
                        pos.y = 0.0f;
                        bursts[2]._00 = lbl_803CBD0C;
                        bursts[2]._40 = effectColor(lbl_800FC0FC[color]);
                        ParticleSpawnKind5(&pos, &bursts[2]);
                    }
                }
            }
        } else {
            if (t >= burstWindow[0] / 100000.0f && t < burstWindow[1] / 100000.0f) {
                p->_25D = 2;
            }
            for (i = 0; i < 2; i++) {
                start = burstStart[i] / 100000.0f;
                period = burstPeriod[i] / 100000.0f;
                end = burstEnd[i] / 100000.0f;
                if (!(t >= end)) {
                    elapsed = t - start;
                    if (elapsed >= 0.0f) {
                        while (elapsed >= period) {
                            elapsed -= period;
                        }
                        if (elapsed == 0.0f) {
                            pos.x = 0.0f;
                            pos.y = 0.0f;
                            pos.z = 0.0f;
                            ModelPartTransformPoint(p->_254, 4, &pos);
                            pos.y = 0.0f;
                            bursts[i]._00 = lbl_803CBD0C;
                            bursts[i]._40 = effectColor(lbl_800FC0FC[color]);
                            ParticleSpawnKind5(&pos, &bursts[i]);
                        }
                    }
                }
            }
        }
    }
}

// .text:0x8004C108 size:0x94
void EffectSpawnColoredPuff(Vec* pos, u8 kind) {
    EffectParams params;
    EffectParams* pp = &params;

    if (pos != NULL) {
        memcpy(pp, lbl_803CB860, sizeof(EffectParams));
        params._00 = lbl_803CBD0C;
        params._40 = effectColor(lbl_803CB864[kind]);
        ParticleSpawnKind5(pos, pp);
    }
}

// .text:0x8004C094 size:0x74
void EffectSpawnPuff(Vec* pos) {
    EffectParams params;
    EffectParams* pp = &params;

    if (pos != NULL) {
        memcpy(pp, lbl_803CB860, sizeof(EffectParams));
        params._00 = lbl_803CBD0C;
        params._0C[0] = 120000;
        params._0C[1] = 60000;
        ParticleSpawnKind5(pos, pp);
    }
}
