#include "static/static_8004157C.h"
#include "static/team_setup.h"
#include "static/roster_copy.h"
#include "static/mission_state.h"
#include "static/UnknownHomes_Static.h"
#include "static/mb_subfunc.h"
#include "string.h"
#include "static/selection_state.h"

extern f32 starMissionMenu(s16 charId);
extern f32 fn_8006CA9C(void);

extern s16 lbl_80108EDC[9][5];
extern s8 lbl_80108FF8[10][5];

static inline BOOL HasEmptySlot(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[1][i] == 0x36) {
            return TRUE;
        }
    }
    return FALSE;
}

u16 lbl_803CBCC0;

// .text:0x8004207C size:0x51C
static inline u8 ScaleStat(f32 scale, u8 value) {
    s32 scaled = scale * value;

    return scaled > 100 ? 100 : scaled;
}

void capApplicationFunction(void) {
    CharacterStats* player;
    s32 team;
    s32 i;
    s32 k;
    f32 scale;
    u8 bonus = 0;
    s32 delta = 0;
    s8 kind;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            player = &inMemRoster[team][i];
            if (team == 0) {
                scale = (100.0f + starMissionMenu(player->stats.CharID)) / 100.0f;
            } else {
                scale = (100.0f + fn_8006CA9C()) / 100.0f;
            }
            player->stats.SlapContactSize = ScaleStat(scale, player->stats.SlapContactSize);
            player->stats.ChargeContactSize = ScaleStat(scale, player->stats.ChargeContactSize);
            player->stats.SlapHitPower = ScaleStat(scale, player->stats.SlapHitPower);
            player->stats.ChargeHitPower = ScaleStat(scale, player->stats.ChargeHitPower);
            player->stats.BuntingContactSize = ScaleStat(scale, player->stats.BuntingContactSize);
            player->stats.Speed = ScaleStat(scale, player->stats.Speed);
            player->stats.ThrowingArm = ScaleStat(scale, player->stats.ThrowingArm);
            player->stats.CurveBallSpeed += 10;
            if (player->stats.CurveBallSpeed > 200) {
                player->stats.CurveBallSpeed = 200;
            }
            player->stats.FastBallSpeed += 10;
            if (player->stats.FastBallSpeed > 200) {
                player->stats.FastBallSpeed = 200;
            }
            player->stats.Curve = ScaleStat(scale, player->stats.Curve);
            player->stats.curveControl = ScaleStat(scale, player->stats.curveControl);
            if (team == 0) {
                bonus = starMissionCompletionTracker.capBonus;
                // the chemistry table is read as bytes from the entry's start
                for (k = 0; k < 0x36; k++) {
                    ((u8*)player)[0x3B + k] += bonus * 5;
                    if (((u8*)player)[0x3B + k] > 100) {
                        ((u8*)player)[0x3B + k] = 100;
                    }
                }
            }
            switch (bonus) {
            case 0:
                delta = -1;
                break;
            case 1:
                delta = 0;
                break;
            case 2:
                delta = 1;
                break;
            case 3:
                kind = starMissionCompletionTracker.characters[player->stats.CharID].variantClassification;
                if (kind == 0 || kind == 1) {
                    delta = 2;
                } else {
                    delta = 1;
                }
                break;
            case 4:
                kind = starMissionCompletionTracker.characters[player->stats.CharID].variantClassification;
                if (kind == 0) {
                    delta = 3;
                } else if (kind == 1) {
                    delta = 2;
                } else {
                    delta = 1;
                }
                break;
            }
            player->stats.BattingStatBar += delta;
            if (player->stats.BattingStatBar > 10) {
                player->stats.BattingStatBar = 10;
            }
            player->stats.PitchingStatBar += delta;
            if (player->stats.PitchingStatBar > 10) {
                player->stats.PitchingStatBar = 10;
            }
            player->stats.RunningStatBar += delta;
            if (player->stats.RunningStatBar > 10) {
                player->stats.RunningStatBar = 10;
            }
            player->stats.FieldingStatBar += delta;
            if (player->stats.FieldingStatBar > 10) {
                player->stats.FieldingStatBar = 10;
            }
        }
    }
}

// .text:0x800415A8 size:0xAD4
void FillEmptyRosterSlots(void) {
    u8 start = 0;
    s32 i;
    s32 k;
    s32 m;
    s16 j = 0;
    s16 id;
    u8 found;
    u8 count = 0;

    for (i = 0; i < 9; i++) {
        if (lbl_803C6724.character[1][i] == 0x36) {
            found = 1;
        }
    }
    if (found) {
        for (i = 0; i < 9; i++) {
            for (j = 1; j < 5; j++) {
                id = GetCharVariant(lbl_803C6724.character[1][i], j);
                if (id == -1) {
                    break;
                }
                for (k = 0; k < 9; k++) {
                    if (lbl_803C6724.character[1][k] == 0x36 && id != -1) {
                        for (m = 0; m < 9; m++) {
                            if (lbl_803C6724.character[1][m] == id) {
                                count++;
                            }
                        }
                        if (count < 2) {
                            lbl_803C6724.character[1][k] = id;
                            lbl_8034E9A0._4757[id] = 1;
                        }
                        count = 0;
                        break;
                    }
                }
            }
        }
        if (!HasEmptySlot()) {
            goto copy;
        }
    loop2:
        j = 1;
        for (i = start; i < 0x36; i++) {
            if (starMissionCompletionTracker.characters[i].recruitmentStatus == 2) {
                id = GetCharVariant(i, j);
                for (k = 0; k < 9; k++) {
                    if (id == lbl_803C6724.character[1][k]) {
                        j++;
                        if (j > 5) {
                            j = 1;
                            goto next2;
                        }
                        id = GetCharVariant(i, j);
                    }
                }
                if (id != -1) {
                    for (m = 0; m < 9; m++) {
                        if (id == lbl_80108EDC[m][0]) {
                            id = -1;
                        }
                    }
                }
                start = i;
                if (id != -1) {
                    break;
                }
            }
        next2:;
        }
        if (i == 0x36) {
            start = 0;
        } else {
            for (k = 0; k < 9; k++) {
                if (lbl_803C6724.character[1][k] == 0x36) {
                    lbl_803C6724.character[1][k] = id;
                    lbl_8034E9A0._4757[id] = 1;
                    goto loop2;
                }
            }
            if (!HasEmptySlot()) {
                goto copy;
            }
        }
    loop3:
        for (i = start; i < 0x36; i++) {
            if (starMissionCompletionTracker.characters[i].recruitmentStatus == 1 && lbl_8034E9A0._4757[i] == 0) {
                for (m = 0; m < 10; m++) {
                    if (i == lbl_80108FF8[m][0]) {
                        if (m < 7) {
                            if (lbl_8034E9A0._4757[lbl_80108FF8[m][0]] == 0) {
                                id = GetCharVariant(i, 0);
                            } else {
                                id = -1;
                            }
                        } else {
                            id = i;
                        }
                        break;
                    }
                }
                if (m == 10) {
                    id = -1;
                }
                if (id != -1) {
                    start = i;
                    break;
                }
            }
        }
        if (i != 0x36) {
            for (k = 0; k < 9; k++) {
                if (lbl_803C6724.character[1][k] == 0x36) {
                    lbl_803C6724.character[1][k] = id;
                    lbl_8034E9A0._4757[id] = 1;
                    goto loop3;
                }
            }
            if (!HasEmptySlot()) {
                goto copy;
            }
        }
        count = 0;
        for (i = count; i < 9; i++) {
            for (j = 1; j < 5; j++) {
                id = GetCharVariant(lbl_803C6724.character[1][i], j);
                if (id == -1) {
                    break;
                }
                for (k = 0; k < 9; k++) {
                    if (lbl_803C6724.character[1][k] == 0x36 && id != -1) {
                        for (m = 0; m < 9; m++) {
                            if (lbl_803C6724.character[1][m] == id) {
                                count++;
                            }
                        }
                        if (count < 4) {
                            lbl_803C6724.character[1][k] = id;
                            lbl_8034E9A0._4757[id] = 1;
                        }
                        count = 0;
                        break;
                    }
                }
            }
        }
    }
copy:
    for (i = 0; i < 9; i++) {
        id = lbl_803C6724.character[1][i];
        copyRosterEntry(&inMemRoster[1][i], &lbl_8034E9A0.chars[id / 9][id % 9]);
    }
}

// .text:0x800415A0 size:0x8
void SetWaitFrames(u16 frames) {
    lbl_803CBCC0 = frames;
}

// .text:0x8004157C size:0x24
u16 TickWaitFrames(void) {
    if (lbl_803CBCC0 != 0) {
        lbl_803CBCC0--;
        return 1;
    }
    return 0;
}
