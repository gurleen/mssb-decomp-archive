#include "static/record_scores.h"
#include "static/scene.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"

f32 lbl_801093E8[6] = { 0.29f, 3.3f, 0.3f, 20.0f, 9.1f, 8.3f };
s16 lbl_80109400[8] = { 7000, 6500, 6000, 5500, 5000, 4000, 0, 0 };
s16 lbl_80109410[8] = { 999, 9999, 9999, 9999, 99, 999, 999, 0 };

s16 lbl_803CB8E0[4] = { 999, 600, 200, 0 };
s16 lbl_803CB8E8 = 15;
typedef void (*StatCallback)(void* arg0, s32 arg1, s32 arg2, f32 arg3);

StatCallback lbl_803CBD3C;
StatCallback lbl_803CBD38;

// .text:0x8006C488 size:0x4
void fn_8006C488(void) {
}

// .text:0x8006C444 size:0x44
void RunEffectSlot7Hook(void* arg0, s32 arg1, s32 arg2, f32 arg3) {
    if (gSystem._28 != 1 && lbl_803CBD3C != NULL) {
        lbl_803CBD3C(arg0, arg1, arg2, arg3);
    }
}

// .text:0x8006C43C size:0x8
void SetEffectSlot7Hook(StatCallback callback) {
    lbl_803CBD3C = callback;
}

// .text:0x8006C3F8 size:0x44
void RunEffectSlot8Hook(void* arg0, s32 arg1, s32 arg2, f32 arg3) {
    if (gSystem._28 != 1 && lbl_803CBD38 != NULL) {
        lbl_803CBD38(arg0, arg1, arg2, arg3);
    }
}

// .text:0x8006C3F0 size:0x8
void SetEffectSlot8Hook(StatCallback callback) {
    lbl_803CBD38 = callback;
}

// .text:0x8006C398 size:0x58
void RankingRowReset(StatBlock* block) {
    u32 i;

    memset(block, 0, sizeof(StatBlock));
    i = 0;
    do {
        block->order[i] = i + 1;
    } while (++i < 6);
    block->rank = 3;
}

// .text:0x8006C2B4 size:0xE4
void ComputeRecordScores(StatTotals* out, StatBlock* block) {
    u32 i;
    s16 v;
    s16 bonus;

    i = 0;
    do {
        u8 kind = block->order[i];

        v = block->ratings[kind - 1];
        if (v > lbl_80109410[kind]) {
            v = lbl_80109410[kind];
        }
        v = v * lbl_801093E8[kind - 1];
        if (v > 999) {
            v = 999;
        }
        out->stats[kind - 1] = v;
    } while (++i < 6);
    bonus = lbl_803CB8E0[block->rank];
    if (bonus > 999) {
        bonus = 999;
    }
    out->rankBonus = bonus;
    bonus = block->_13 * lbl_803CB8E8;
    if (bonus > 999) {
        bonus = 999;
    }
    out->bonus = bonus;
}

// .text:0x8006C268 size:0x4C
s16 StatsTotal(StatTotals* totals) {
    s16 total = 0;
    u32 i;

    i = 0;
    do {
        total += totals->stats[i];
    } while (++i < 6);
    total += totals->rankBonus;
    total += totals->bonus;
    if (total > 9999) {
        total = 9999;
    }
    return total;
}

// .text:0x8006C13C size:0x12C
s16 ComputeRecordTotal(StatBlock* block) {
    StatTotals totals;

    ComputeRecordScores(&totals, block);
    return StatsTotal(&totals);
}

// .text:0x8006C100 size:0x3C
u8 FindThresholdIndex(s16 value) {
    u32 i;

    i = 0;
    do {
        if (value >= lbl_80109400[i]) {
            return i;
        }
    } while (++i < 7);
    return 6;
}
