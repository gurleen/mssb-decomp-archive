#include "game/ball_trail_fx.h"
#include "static/scene.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "Dolphin/mtx.h"
#include "game/effects_state.h"
#include "static/particle.h"

typedef struct {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04[15];
} TrailParams3C28; // size: 0x40

TrailParams3C28 lbl_3_data_27C98[3] = {
    { 0, { 4, 6, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFFFF00, 0, 50000, 20000 } },
    { 0, { 4, 6, 110000, 1000, 90000, 40, 1, 102000, 101000, 100, 10000000, 0xFFFFFF00, 0, 50000, 20000 } },
    { 0, { 4, 6, 150000, 1000, 90000, 40, 1, 102000, 101000, 100, 2000000, 0xFFFFFF00, 0, 50000, 20000 } },
};

// .text:0x0015F574 size:0xD4 mapped:0x8079E608
void PitchFxSpawnTrail(void) {
    Vec dir;
    s32 state;

    if (g_GameLogic.bOD_framesInLiveBallScene >= 0) {
        state = 2;
    } else {
        state = g_Ball.framesSinceHit > 0;
    }

    PSVECSubtract(&gStadiumFx._44C, &gStadiumFx._440, &dir);
    if (PSVECMag(&dir)) {
        lbl_3_data_27C98[state]._00 = (s32)gStadiumFx._004;
        if (gSystem._28 == 0) {
            ParticleSpawnKind5Directed(&gStadiumFx._440, &dir, (struct EffectParams*)&lbl_3_data_27C98[state]);
        }
    }
}
