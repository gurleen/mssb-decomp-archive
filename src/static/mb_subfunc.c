#include "static/mb_subfunc.h"
#include "static/menu_transition.h"
#include "static/team_setup.h"
#include "static/roster_copy.h"
#include "static/minigame_records.h"
#include "static/dvd_stream.h"
#include "static/character.h"
#include "static/game_options.h"
#include "static/mission_state.h"
#include "static/dvdsys.h"
#include "static/text_state.h"
#include "static/save_state.h"
#include "static/lineup.h"
#include "static/orderchange.h"
#include "static/record_scores.h"
#include "Dolphin/os.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "static/sound_bank.h"
#include "static/selection_state.h"
#include "static/dvd_work.h"

// Only the stream slots are referenced in this 0x518-byte allocation.
struct {
    /* 0x000 */ StreamEntry entries[16];
    /* 0x500 */ u8 _500[0x18];
} lbl_802E4CE8;

MenuTransition lbl_803CBD24 ATTRIBUTE_ALIGN(4);
u8 lbl_803CBD20;
u8 lbl_803CBD1F;
u8 lbl_803CBD1E;
u8 lbl_803CBD1D;
u8 lbl_803CBD1C;
s16 lbl_803CBD1A;
u8 lbl_803CBD19;
u8 lbl_803CBD18;

u8 lbl_80108DB8[33] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x18, 0x1B, 0x1C, 0x21, 0x25, 0x26, 0x27, 0x28, 0x29, 0x30, 0x11 };
u8 lbl_80108DDC[22] = { 0x16, 0x17, 0x19, 0x1A, 0x1D, 0x1E, 0x1F, 0x20, 0x22, 0x23, 0x24, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x31, 0x32, 0x33, 0x34, 0x35 };
s16 lbl_80108DF4[33] = { 0x1C4, 0x1C5, 0x1CA, 0x1CB, 0x1C6, 0x1C7, 0x1CC, 0x1DE, 0x1DF, 0x1CE, 0x1C8, 0x1C9, 0x1DB, 0x1D4, 0x1D6, 0x1D5, 0x1DD, 0x1CD, 0x1D0, 0x1CF, 0x1DC, 0x1D1, 0x1D2, 0x1E1, 0x1D3, 0x1E3, 0x1D7, 0x1D8, 0x1E2, 0x1D9, 0x1DA, 0x1E0, 0x1E5 };
s16 gSoundEffectIds[69] = { 0x284, 0x285, 0x286, 0x287, 0x288, 0x289, 0x28A, 0x28B, 0x28C, 0x28D, 0x28E, 0x28F, 0x290, 0x291, 0x292, 0x293, 0x294, 0x295, 0x296, 0x297, 0x298, 0x299, 0x29A, 0x29B, 0x29C, 0x29D, 0x29E, 0x29F, 0x2A0, 0x2A1, 0x2A2, 0x2A3, 0x2A4, 0x2A5, 0x2A6, 0x2A7, 0x2A8, 0x2A9, 0x2AA, 0x2AB, 0x2AC, 0x2AD, 0x2AE, 0x2AF, 0x2B0, 0x2B1, 0x2B2, 0x2B3, 0x2B4, 0x2B5, 0x2B6, 0x2B7, 0x2B8, 0x2B9, 0x2BA, 0x2BB, 0x2BC, 0x2BD, 0x2BE, 0x2BF, 0x2C0, 0x2C1, 0x2C2, 0x2C3, 0x2C4, 0x2C5, 0x2C6, 0x2C7, 0x2C8 };
u8 lbl_80108EC4[12] = { 0x00, 0x04, 0x0A, 0x02, 0x06, 0x09, 0x01, 0x05, 0x0B, 0x03, 0x11, 0x13 };
u8 lbl_80108ED0[12] = { 0x00, 0x01, 0x04, 0x05, 0x06, 0x11, 0x0A, 0x0B, 0x02, 0x03, 0x09, 0x13 };
s16 gCharVariantGroups[9][5] = {
    { 0xC, 0x2A, -1, -1, -1 },
    { 0xD, 0x1D, 0x1E, 0x1F, 0x20 },
    { 0x14, 0x2B, -1, -1, -1 },
    { 0x10, 0x2C, 0x2D, 0x2E, 0x2F },
    { 0x15, 0x16, 0x17, -1, -1 },
    { 0x18, 0x19, 0x1A, -1, -1 },
    { 0x21, 0x22, 0x23, 0x24, -1 },
    { 0x30, 0x31, 0x32, 0x33, -1 },
    { 0x1B, 0x34, 0x35, -1, -1 },
};
// Two groups of four per captain, in the order of lbl_80108ED0.
static u16 lbl_80108F38[24][4] = {
    { 0x1, 0x12, 0x15, 0x18 },
    { 0x4, 0x6, 0x9, 0x2 },
    { 0x5, 0x3, 0xB, 0x8 },
    { 0x9, 0xD, 0xE, 0x25 },
    { 0x5, 0xD, 0xF, 0x1C },
    { 0x0, 0x7, 0x9, 0x13 },
    { 0x4, 0xF, 0x18, 0x27 },
    { 0xA, 0x11, 0x26, 0x27 },
    { 0x11, 0x10, 0x7, 0x8 },
    { 0xE, 0x25, 0x14, 0x29 },
    { 0x6, 0x10, 0xC, 0x28 },
    { 0x0, 0x1, 0x4, 0xD },
    { 0xB, 0x21, 0x25, 0x26 },
    { 0x9, 0x2, 0x13, 0x1B },
    { 0xA, 0x25, 0x21, 0x30 },
    { 0x0, 0x1, 0xA, 0x1C },
    { 0x3, 0x27, 0x28, 0xC },
    { 0x6, 0x9, 0x26, 0x12 },
    { 0x27, 0x6, 0x11, 0xE },
    { 0x0, 0x11, 0x7, 0xF },
    { 0x13, 0x30, 0x1B, 0x1B },
    { 0xA, 0xB, 0x1B, 0x26 },
    { 0x3, 0x28, 0x10, 0xE },
    { 0x3, 0x27, 0x7, 0x8 },
};
u8 lbl_80108FF8[50] = { 0x15, 0x16, 0x17, 0xFF, 0xFF, 0x18, 0x19, 0x1A, 0xFF, 0xFF, 0x0D, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0xFF, 0x0C, 0x2A, 0xFF, 0xFF, 0xFF, 0x14, 0x2B, 0xFF, 0xFF, 0xFF, 0x10, 0x2C, 0x2D, 0x2E, 0x2F, 0x0E, 0xFF, 0xFF, 0xFF, 0xFF, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0x29, 0xFF, 0xFF, 0xFF, 0xFF };
u8 lbl_8010902C[12] = { 0x00, 0x00, 0x03, 0x00, 0x02, 0x00, 0x01, 0x03, 0x01, 0x02, 0x01, 0x01 };
u8 lbl_80109038[9] = { 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x0A, 0x0B, 0x11 };
u32 lbl_80109044[4] = { 0x0, 0xB4, 0x8E98000, 0xB4 };
u8 lbl_80109054[2][4][5] = {
    {
        { 0x02, 0x05, 0x04, 0x03, 0x08 },
        { 0x03, 0x04, 0x05, 0x02, 0x06 },
        { 0x00, 0x01, 0x08, 0x06, 0x07 },
        { 0x01, 0x02, 0x00, 0x07, 0x04 },
    },
    {
        { 0x04, 0x03, 0x01, 0x02, 0x05 },
        { 0x01, 0x02, 0x04, 0x06, 0x08 },
        { 0x07, 0x06, 0x08, 0x05, 0x03 },
        { 0x03, 0x05, 0x07, 0x04, 0x06 },
    },
};

u8 lbl_803CB8D0[8] = { 3, 2, 1 };

// .text:0x800698F8 size:0x170
s32 CharSoundGroupIndex(s32 charId) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (lbl_80108DB8[i] == charId) {
            if (i == 17 && gGameSetup._48AE != 0) {
                i = 32;
            }
            gGameSetup._48AE = 0;
            return i;
        }
    }
    if (i == 32) {
        for (i = 0; i < 22; i++) {
            if (lbl_80108DDC[i] == charId) {
                switch (i) {
                case 0:
                case 1:
                    charId = CHAR_ID_PIANTA_BLUE;
                    break;
                case 2:
                case 3:
                    charId = CHAR_ID_PIANTA_RED;
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                    charId = CHAR_ID_TOAD_RED;
                    break;
                case 8:
                case 9:
                case 10:
                    charId = CHAR_ID_NOKI_RED;
                    break;
                case 11:
                    charId = CHAR_ID_KOOPA_GREEN;
                    break;
                case 12:
                    charId = CHAR_ID_PARATROOPA_RED;
                    break;
                case 13:
                case 14:
                case 15:
                case 16:
                    charId = CHAR_ID_SHYGUY_RED;
                    break;
                case 17:
                case 18:
                case 19:
                    charId = CHAR_ID_TOAD_GREEN;
                    break;
                case 20:
                case 21:
                    charId = CHAR_ID_PIANTA_YELLOW;
                    break;
                }
                gGameSetup._48AE = 0;
                return charId;
            }
        }
        if (i == 22) {
            OSPanic("mb_subfunc.c", 149, "The character doesn't exist");
        }
    }
    OSPanic("mb_subfunc.c", 153, "//OZ \x96\xdf\x82\xe8\x92l\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\n");
    return 0;
}

// .text:0x80069854 size:0xA4
void TeamLocateCaptains(void) {
    s32 team;
    s32 i;

    for (team = 0; team < 2; team++) {
        for (i = 0; i < 9; i++) {
            if (gGameSetup.captains[team] == inMemRoster[team][i].stats.CharID) {
                gGameSetup.captainSlots[team] = i;
            }
        }
    }
}

// .text:0x800697B0 size:0xA4
s32 TextLoadMenuTableStep(void) {
    switch (lbl_803CBD24.fontLoadStep) {
    case 0:
        gText.fonts[1] = ARAMTransfer((AssetLoadInstructions*)lbl_80109044, NULL, 1, 0);
        lbl_803CBD24.fontLoadStep++;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            FixupOffsetTable(gText.fonts[1]);
            lbl_803CBD24.fontLoadStep = 0;
            return 0;
        }
        break;
    }
    return 1;
}

static inline void sortChemistrySlot(s8* list, s32 j) {
    s32 k;
    s8 tmp;

    for (k = 0; k < 10; k++) {
        if (list[j] > list[k]) {
            tmp = list[j];
            list[j] = list[k];
            list[k] = tmp;
        }
    }
}

// In both callers of BuildRosterChemistryPartners the compiler hoists the chemistry row address.
// Keep that form separate from the out-of-line routine, which indexes the row per player.
static inline void buildTeamChemistry(u8 team) {
    s8 list[10];
    s32 i;
    u8* values;
    s32 j;
    u8 chem;
    s16 id;

#ifndef __MWERKS__
    // The original fills nine slots and compares ten. Keep the extra slot out of the sort.
    list[9] = 0x7F;
#endif
    for (i = 0; i < 9; i++) {
        values = inMemRoster[team][i].stats.chemistryById;
        for (j = 0; j < 9; j++) {
            id = inMemRoster[(s32)team][j].stats.CharID;
            chem = values[id];
            if (chem < 90 || chem == 100) {
                list[j] = -1;
            } else {
                list[j] = inMemRoster[(s32)team][j].stats.CharID;
            }
        }
        for (j = 0; j < 9; j++) {
            sortChemistrySlot(list, j);
        }
        memcpy(gGameSetup._47F9[(s32)team][i], list, 9);
    }
}

// .text:0x80068838 size:0xF78
void ChallengeBuildRosters(void) {
    s8 pool[54];
    u8 n;
    s32 i;
    s32 j;
    s32 k;
    s32 slot;
    u8 color;
    s16 id;
    u8 r;
    CharacterStats* dst;

    n = 0;
    memset(pool, -1, sizeof(pool));
    for (i = 0; i < 54; i++) {
        if ((s32)starMissionCompletionTracker.characters[i].recruitmentStatus == 2) {
            if (MarkCharVariantGroup(0, i, 1)) {
                for (j = 0; j < 9; j++) {
                    if (i == gCharVariantGroups[j][0]) {
                        break;
                    }
                }
                if (j == 9) {
                    continue;
                }
            }
            pool[n++] = i;
        }
    }
    gGameSetup.captains[1] = CHAR_ID_BOWSERJR;
    if (starMissionCompletionTracker._4445 != 0) {
        for (i = 0; i < 12; i++) {
            if (starMissionCompletionTracker._441D == lbl_80108EC4[i]) {
                color = i;
                break;
            }
        }
        for (i = 0; i < 2; i++) {
            for (slot = 0; slot < 9; slot++) {
                if (i == 0) {
                    id = gGameSetup.lineups[color][0][slot];
                } else {
                    id = gGameSetup.lineups[11][0][slot];
                }
                dst = &inMemRoster[i][slot];
                copyRosterEntry(dst, &gGameSetup.chars[(u8)(id / 9)][(u8)(id % 9)]);
                gTeamPicks.character[i][slot] = id;
            }
        }
        RankCharactersByCaptainChemistry(0);
        RankCharactersByCaptainChemistry(1);
        unsure_FillRosterPositions(1);
        characterSelectScreen(1);
        for (i = 0; i < 9; i++) {
            starMissionCompletionTracker.slots[i].charId = inMemRoster[0][i].stats.CharID;
            starMissionCompletionTracker.slots[i].battingSlot = lbl_80354720[0][i].battingSlot;
            starMissionCompletionTracker.slots[i].position = lbl_80354720[0][i].position;
            starMissionCompletionTracker.slots[i]._4 =
                inMemRoster[0][i].stats.BattingStance +
                inMemRoster[0][i].stats.FieldingArm * 2;
        }
    } else {
        for (i = 0; i < 2; i++) {
            for (slot = 0; slot < 9; slot++) {
                if (i == 0) {
                    id = starMissionCompletionTracker.slots[slot].charId;
                } else {
                    id = gGameSetup.lineups[11][0][slot];
                    if (id != 0x13 && n != 0) {
                        do {
                            r = RandRangeInclusive(0, n - 1);
                            id = pool[r];
                        } while (id == -1);
                        pool[r] = -1;
                        gGameSetup._4757[id] = 1;
                        for (j = 0; j < n - 1; j++) {
                            for (k = j + 1; k < n; k++) {
                                if (pool[j] == -1) {
                                    s8 tmp = pool[j];
                                    pool[j] = pool[k];
                                    pool[k] = tmp;
                                }
                            }
                        }
                        n--;
                    }
                }
                dst = &inMemRoster[i][slot];
                copyRosterEntry(dst, &gGameSetup.chars[(u8)(id / 9)][(u8)(id % 9)]);
                if (i == 0) {
                    lbl_80354720[i][slot].rosterIndex = slot;
                    lbl_80354720[i][slot].battingSlot = *(s8*)&starMissionCompletionTracker.slots[slot].battingSlot;
                    lbl_80354720[i][slot].position = starMissionCompletionTracker.slots[slot].position;
                    inMemRoster[i][slot].stats.FieldingArm = starMissionCompletionTracker.slots[slot]._4 / 2;
                    inMemRoster[i][slot].stats.BattingStance = starMissionCompletionTracker.slots[slot]._4 % 2;
                }
                gTeamPicks.character[i][slot] = id;
            }
            if (i != 0) {
                unsure_FillRosterPositions(1);
                characterSelectScreen(1);
            }
        }
        RankCharactersByCaptainChemistry(0);
        RankCharactersByCaptainChemistry(1);
    }
    buildTeamChemistry(0);
    TeamLocateCaptains();
    GameSetPlayerPorts();
    TeamLocateCaptains();
    TeamComputeNameIndex(0);
    TeamComputeNameIndex(1);
}

// .text:0x8006877C size:0xBC
void PlayStreamTrack(u8 index) {
    if (gSoundSystem._398 != 0) {
        SetStreamVolume(lbl_800E88A4[index][0], lbl_800E88A4[index][0]);
        if (index == 12) {
            StreamSetLoop(0);
        } else {
            StreamSetLoop(2);
        }
        StreamAdd(&lbl_800E87B4[index], &lbl_8034E478[index], 0, NULL);
        StreamCommandSync(4);
        StreamCommandSync(1);
    }
}

// .text:0x80068720 size:0x5C
void StreamSlotRemove(u8 index) {
    if (gSoundSystem._398 != 0) {
        StreamCommandSync(3);
        StreamRemove(&lbl_802E4CE8.entries[index]);
    }
}

// .text:0x8006862C size:0xF4
s32 StreamFadeOutStep(u32 frames, u8 target) {
    u8 vol = GetStreamVolume() >> 8;

    if (lbl_803CBD18 == 0) {
        lbl_803CBD20 = vol / (frames / 60);
        if (lbl_803CBD20 > 60) {
            lbl_803CBD20 = 60;
        }
        lbl_803CBD18 = 1;
    }
    if (lbl_803CBD19 % (60 / lbl_803CBD20) == 0) {
        vol--;
        lbl_803CBD19 = 0;
    }
    if (vol <= target || frames == 1) {
        lbl_803CBD19 = 0;
        lbl_803CBD1A = 0;
        lbl_803CBD20 = 0;
        lbl_803CBD18 = 0;
        return 0;
    }
    SetStreamVolume(vol, vol);
    lbl_803CBD19++;
    return 1;
}

// .text:0x80068514 size:0x118
s32 StreamFadeInStep(u32 frames, u8 target) {
    lbl_803CBD1F = GetStreamVolume() >> 8;
    if (lbl_803CBD1F >= target) {
        lbl_803CBD1F = target;
        return 0;
    }
    if (lbl_803CBD1C == 0) {
        lbl_803CBD1E = target / (frames / 60);
        if (lbl_803CBD1E > 60) {
            lbl_803CBD1E = 60;
        }
        lbl_803CBD1C = 1;
    }
    if (lbl_803CBD1D % (60 / lbl_803CBD1E) == 0) {
        lbl_803CBD1D = 0;
        lbl_803CBD1F++;
    }
    if (lbl_803CBD1F >= target) {
        lbl_803CBD1D = 0;
        lbl_803CBD1E = 0;
        lbl_803CBD1C = 0;
        SetStreamVolume(target, target);
        return 0;
    }
    SetStreamVolume(lbl_803CBD1F, lbl_803CBD1F);
    lbl_803CBD1D++;
    return 1;
}

// .text:0x800684A4 size:0x70
void PickRandomCaptains(void) {
    s32* ids = gGameSetup.captains;

    ids[0] = lbl_80108EC4[RandRangeInclusive(0, 12)];
    do {
        ids[1] = lbl_80108EC4[RandRangeInclusive(0, 12)];
    } while (ids[0] == ids[1]);
}

// .text:0x80067F70 size:0x534
void TeamFillCpuRoster(u8 team) {
    s32 n;
    s8 pool[54];
    s32 cap;
    s32 i;
    s32 j;
    s32 k;
    s8 pick;
    s8 idx;
    s16 v;

    cap = gGameSetup.captains[team];
    gTeamPicks.character[team][0] = cap;
    RankCharactersByCaptainChemistry(team);
    memset(pool, -1, sizeof(pool));
    for (i = 0; i < 54; i++) {
        if (gGameSetup._4757[gGameSetup._478D[team][i]] == 0) {
            pool[i] = gGameSetup._478D[team][i];
        }
    }
    for (n = 1; n < 9; n++) {
        for (i = 0; i < 54; i++) {
            for (j = i; j < 54; j++) {
                if (pool[i] == -1 && pool[j] != -1) {
                    s8 tmp = pool[i];
                    pool[i] = pool[j];
                    pool[j] = tmp;
                    break;
                }
            }
        }
        do {
            idx = RandRangeInclusive(0, 19);
            pick = pool[idx];
        } while (pick == -1);
        pool[idx] = -1;
        gGameSetup._4757[pick] = 1;
        MarkCharVariantGroup(0, pick, 1);
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 5; j++) {
                if (pick == gCharVariantGroups[i][j]) {
                    pick = gCharVariantGroups[i][0];
                    for (k = 0; k < 5; k++) {
                        v = gCharVariantGroups[i][k];
                        if (v != -1) {
                            for (j = 0; j < 54; j++) {
                                if (pool[j] == v) {
                                    pool[j] = -1;
                                }
                            }
                        }
                    }
                    goto found;
                }
            }
        }
    found:
        gTeamPicks.character[team][n] = pick;
        gTeamPicks.chemistry[team][n] = gGameSetup.chars[pick / 9][pick % 9].stats.chemistryById[cap];
    }
    for (i = 0; i < 9; i++) {
        lbl_80354720[team][i].position = i;
        lbl_80354720[team][i].battingSlot = i;
        lbl_80354720[team][i].rosterIndex = i;
    }
    RateTeamChemistry(team);
}

// .text:0x80067C48 size:0x328
void RankCharactersByCaptainChemistry(u8 team) {
    u8 ids[54];
    u8 chem[54];
    s32 i;
    s32 j;
    u8 best;
    u8 t2;
    u8 t;
    s32 cap = gGameSetup.captains[team];
    s32 col = cap % 9;
    s32 row = cap / 9;

    for (i = 0; i < 54; i++) {
        chem[i] = gGameSetup.chars[row][col].stats.chemistryById[i];
        ids[i] = i;
    }
    for (i = 0; i < 54; i++) {
        best = chem[i];
        for (j = i + 1; j < 54; j++) {
            if (best < chem[j]) {
                t = chem[i];
                best = chem[j];
                t2 = ids[i];
                chem[i] = chem[j];
                ids[i] = ids[j];
                chem[j] = t;
                ids[j] = t2;
            }
        }
    }
    for (i = 0; i < 54; i++) {
        gGameSetup._478D[team][i] = ids[i];
    }
}

// .text:0x80067B40 size:0x108
u8 MarkCharVariantGroup(s32 arg0, u8 id, u8 value) {
    s32 i;
    s32 j;
    s32 k;

    if (id == -1) {
        return 0;
    }
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            if (id == gCharVariantGroups[i][j]) {
                for (k = 0; k < 5; k++) {
                    if (gCharVariantGroups[i][k] != -1 && value != 2) {
                        gGameSetup._4757[gCharVariantGroups[i][k]] = value;
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}

// .text:0x80067AC8 size:0x78
s16 GetCharVariant(s16 id, s8 slot) {
    s32 i;
    s32 j;

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            if (id == gCharVariantGroups[i][j]) {
                if (slot == -1) {
                    return id;
                }
                return gCharVariantGroups[i][slot];
            }
            if (gCharVariantGroups[i][j] == -1) {
                break;
            }
        }
    }
    return -1;
}

// .text:0x800678CC size:0x1FC
void TeamComputeNameIndex(s32 team) {
    s32 captain;
    s8 color = -1;
    int i;
    u8 rank;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
        if (team == 0) {
            captain = gGameSetup.captains[team] = starMissionCompletionTracker._441D;
        } else {
            captain = gGameSetup.captains[team] = starMissionCompletionTracker.signedOpponentCaptain;
        }
    } else {
        captain = gGameSetup.captains[team];
    }
    for (i = 0; i < 12; i++) {
        if (captain == lbl_80108ED0[i]) {
            color = i;
            break;
        }
    }
    rank = FindCaptainLogoGroup(team, captain);
    if (rank == 0) {
        rank = TeamClassMajority(team, captain);
        if (rank != 0) {
            gGameSetup.logos[team] = rank - 1 + color * 4;
        } else {
            gGameSetup.logos[team] = (color + 1) * 4 - 1;
        }
    } else {
        gGameSetup.logos[team] = rank - 1 + color * 4;
    }
}

static inline s32 findFamily(s32 id) {
    s32 row;
    s32 c;

    for (row = 0; row < 9; row++) {
        for (c = 0; c < 5; c++) {
            if (id == gCharVariantGroups[row][c]) {
                return row;
            }
        }
    }
    return -1;
}

// .text:0x800675C4 size:0x308
u8 FindCaptainLogoGroup(s32 team, s32 captain) {
    s32 found[4];
    s32 n;
    s32 count;
    s32 captainIndex;
    s32 k;
    s32 i;
    s32 row;
    s32 c;

    captainIndex = -1;
    for (k = 0; k < 4; k++) {
        found[k] = 0;
    }
    count = 0;
    for (n = 0; n < 12; n++) {
        if (captain == lbl_80108ED0[n]) {
            captainIndex = n;
            break;
        }
    }
    for (n = 0; n < 2; n++) {
        for (k = 0; k < 4; k++) {
            for (i = 0; i < 9; i++) {
                if (gTeamPicks.character[team][i] == lbl_80108F38[captainIndex * 2 + n][k]) {
                    found[k] = 1;
                    count++;
                }
            }
        }
        if (count == 4) {
            return n + 1;
        }
        for (k = 0; k < 4; k++) {
            if (found[k] != 1) {
                row = findFamily(lbl_80108F38[captainIndex * 2 + n][k]);
                if (row != -1) {
                    for (c = 1; c < 5; c++) {
                        for (i = 0; i < 9; i++) {
                            if (gTeamPicks.character[team][i] == gCharVariantGroups[row][c]) {
                                count++;
                                found[k] = 1;
                                if (count == 4) {
                                    return n + 1;
                                }
                                goto next;
                            }
                        }
                    }
                }
            }
        next:;
        }
        for (k = 0; k < 4; k++) {
            found[k] = 0;
        }
        count = 0;
    }
    return 0;
}

// .text:0x80067264 size:0x360
u8 TeamClassMajority(s32 team, s32 captain) {
    s32 counts[4];
    s32 attr[2][9];
    s32 i;
    int j;
    s32 color;
    s32 row;
    s32 col;

    for (i = 0; i < 4; i++) {
        counts[i] = 0;
    }
    for (j = 0; j < 9; j++) {
        attr[team][j] = 0;
        row = gTeamPicks.character[team][j] / 9;
        col = gTeamPicks.character[team][j] % 9;
        attr[team][j] = gGameSetup.chars[row][col].stats.CharacterClass;
    }
    for (j = 0; j < 12; j++) {
        if (captain == lbl_80108ED0[j]) {
            color = lbl_8010902C[j];
            break;
        }
    }
    for (i = 0; i < 9; i++) {
        counts[attr[team][i]]++;
    }
    for (i = 0; i < 4; i++) {
        if (counts[color] <= counts[i] && i != color) {
            return 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (counts[j] >= 3 && j == color) {
            return 3;
        }
    }
    return 0;
}

// .text:0x800671FC size:0x68
void PickRandomStadium(void) {
    u8 stadium;

    if (lbl_80361B20[0xF5] != 0) {
        stadium = RandRangeInclusive(0, 5);
    } else {
        do {
            stadium = RandRangeInclusive(0, 5);
        } while (stadium == STADIUM_ID_BOWSERS_CASTLE);
    }
    g_d_GameSettings.StadiumID = stadium;
}

// .text:0x800670A0 size:0x15C
void RateTeamChemistry(u8 team) {
    s32 i;
    s32 sum = 0;
    s32 avg = 0;
    s32 count = 0;
    s8 rank = 0;

    for (i = 0; i < 9; i++) {
        if (gTeamPicks.chemistry[team][i] != 0 && gTeamPicks.character[team][i] != gGameSetup.captains[team]) {
            sum += gTeamPicks.chemistry[team][i];
            count++;
        }
    }
    if (count != 0) {
        avg = sum / count;
    }
    if (avg >= 70) {
        rank = 5;
    } else if (avg <= 69 && avg >= 55) {
        rank = 4;
    } else if (avg <= 54 && avg >= 35) {
        rank = 3;
    } else if (avg <= 34 && avg >= 15) {
        rank = 2;
    } else if (avg <= 14 && avg > 0) {
        rank = 1;
    }
    gGameSetup.stars[team] = rank;
}

// Keep the chemistry byte in the caller so the compiler retains both roster addresses.
static inline void collectChemistryIds(s8* list, CharacterStats* entry, s32 team, u8* chem) {
    s32 j;
    s16 id;

    for (j = 0; j < 9; j++) {
        id = inMemRoster[team][j].stats.CharID;
        *chem = entry->stats.chemistryById[id];
        if (*chem < 90 || *chem == 100) {
            list[j] = -1;
        } else {
            list[j] = inMemRoster[team][j].stats.CharID;
        }
    }
}

// .text:0x80066EAC size:0x1F4
void BuildRosterChemistryPartners(u8 team) {
    s8 list[10];
    s32 i;
    s32 j;
    u8 chem;

#ifndef __MWERKS__
    // The original fills nine slots and compares ten. Keep the extra slot out of the sort.
    list[9] = 0x7F;
#endif
    for (i = 0; i < 9; i++) {
        collectChemistryIds(list, &inMemRoster[team][i], team, &chem);
        for (j = 0; j < 9; j++) {
            sortChemistrySlot(list, j);
        }
        memcpy(gGameSetup._47F9[(s32)team][i], list, 9);
    }
}

// Keep the character ID as a direct array access so the random fallback reads it again.
#define PLACE_FIELDER(ID)                                        \
    do {                                                         \
        s32 choice;                                              \
        u8 randomSlot;                                           \
        for (choice = 0; choice < 5; choice++, pos++) {          \
            if (fielders[*pos] == -1) {                          \
                fielders[*pos] = (ID);                           \
                break;                                           \
            }                                                    \
        }                                                        \
        if (choice == 5) {                                       \
            do {                                                 \
                randomSlot = RandRangeInclusive(0, 8);       \
            } while (fielders[randomSlot] != -1);                \
            fielders[randomSlot] = (ID);                         \
        }                                                        \
    } while (0)

// .text:0x80065DEC size:0x10C0
void characterSelectScreen(u8 team) {
    s8 fielders[9];
    s8 captains[9];
    s8 others[9];
    u8 oldPos[9];
    s16 ids[9];
    s32 i;
    s32 j;
    s32 k;
    u8 n;
    u8 n2;
    u8 isCaptain;
    u8* pos;
    s32 ri;
    s32 id;
    s32 rankIndex;
    s32 rj;

    for (i = 0; i < 9; i++) {
        others[i] = -1;
        captains[i] = -1;
        fielders[i] = -1;
        ids[i] = inMemRoster[team][i].stats.CharID;
        oldPos[i] = gTeamPicks.position[team][i];
    }
    fielders[lbl_80109054[0][inMemRoster[team][0].stats.CharacterClass][0]] = inMemRoster[team][0].stats.CharID;
    n = 0;
    for (i = 1; i < 9; i++) {
        for (k = 0; k < 12; k++) {
            if (lbl_80108EC4[k] == inMemRoster[team][i].stats.CharID) {
                captains[n++] = inMemRoster[team][i].stats.CharID;
            }
        }
    }
    if (captains[0] != -1) {
        if (captains[1] == -1) {
            CharacterStats* player = &gGameSetup.chars[(u8)(captains[0] / 9)][(u8)(captains[0] % 9)];

            pos = lbl_80109054[0][player->stats.CharacterClass];
            PLACE_FIELDER(captains[0]);
        } else {
            for (i = 0; i < 8; i++) {
                if (captains[i] == -1) {
                    break;
                }
                id = inMemRoster[team][captains[i]].stats.CharID;
                for (k = 0; k < 54; k++) {
                    if (gGameSetup._478D[team][k] == id) {
                        ri = k;
                        break;
                    }
                }
                for (j = i + 1; j < 9; j++) {
                    if (captains[j] == -1) {
                        break;
                    }
                    id = captains[j];
                    for (rankIndex = 0; rankIndex < 54; rankIndex++) {
                        if (gGameSetup._478D[team][rankIndex] == id) {
                            rj = rankIndex;
                            break;
                        }
                    }
                    if (ri > rj) {
                        captains[j] = captains[i];
                        captains[i] = id;
                    }
                }
            }
            for (i = 0; i < 9; i++) {
                if (captains[i] == -1) {
                    break;
                }
                pos = lbl_80109054[0][gGameSetup.chars[(u8)(captains[i] / 9)][(u8)(captains[i] % 9)].stats.CharacterClass];
                PLACE_FIELDER(captains[i]);
            }
        }
    }
    n2 = 0;
    for (i = 1; i < 9; i++) {
        isCaptain = 0;
        for (k = 0; k < 12; k++) {
            if (lbl_80108EC4[k] == inMemRoster[team][i].stats.CharID) {
                isCaptain = 1;
            }
        }
        if (isCaptain == 0) {
            others[n2++] = inMemRoster[team][i].stats.CharID;
        }
    }
    for (i = 0; i < 8; i++) {
        if (others[i] == -1) {
            break;
        }
        id = others[i];
        for (k = 0; k < 54; k++) {
            if (gGameSetup._478D[team][k] == id) {
                ri = k;
                break;
            }
        }
        for (j = i + 1; j < 9; j++) {
            if (others[j] == -1) {
                break;
            }
            id = others[j];
            for (rankIndex = 0; rankIndex < 54; rankIndex++) {
                if (gGameSetup._478D[team][rankIndex] == id) {
                    rj = rankIndex;
                    break;
                }
            }
            if (ri > rj) {
                others[j] = others[i];
                others[i] = id;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (others[i] == -1) {
            break;
        }
        pos = lbl_80109054[0][gGameSetup.chars[others[i] / 9][others[i] % 9].stats.CharacterClass];
        PLACE_FIELDER(others[i]);
    }
    for (i = 0; i < 9; i++) {
        copyRosterEntry(&inMemRoster[team][i], &gGameSetup.chars[fielders[i] / 9][fielders[i] % 9]);
        buildTeamChemistry(team);
        lbl_80354720[team][i].rosterIndex = i;
        lbl_80354720[team][i].battingSlot = i;
        for (k = 0; k < 9; k++) {
            if (fielders[i] == ids[k] && ids[k] != -1) {
                ids[k] = -1;
                break;
            }
        }
        lbl_80354720[team][i].position = oldPos[k];
    }
}

#undef PLACE_FIELDER

// .text:0x80064A04 size:0x13E8
void unsure_FillRosterPositions(u8 team) {
    s8 order[9];
    s8 captains[9];
    s8 others[9];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 n;
    u8 n2;
    u8 isCaptain;
    s32 cap;
    s32 ri;
    s32 rj;
    s32 id;
    u8 attr;
    u8 row;
    u8 col;
    u8 bat;
    u8 r;
    u8 ok = 0;

    for (i = 0; i < 9; i++) {
        others[i] = -1;
        captains[i] = -1;
        order[i] = -1;
    }
    cap = gGameSetup.captains[team];
    for (i = 0; i < 9; i++) {
        if (gTeamPicks.character[team][i] == cap) {
            order[i] = 0;
        }
    }
    n = 0;
    for (i = 0; i < 9; i++) {
        for (k = 0; k < 12; k++) {
            if (gTeamPicks.character[team][i] == lbl_80108EC4[k] && cap != gTeamPicks.character[team][i]) {
                captains[n++] = gTeamPicks.character[team][i];
            }
        }
    }
    if (captains[0] != -1) {
        if (captains[1] == -1) {
            row = captains[0] / 9;
            col = captains[0] % 9;
            attr = gGameSetup.chars[row][col].stats.CharacterClass;
            for (i = 0; i < 5; i++) {
                bat = lbl_80109054[1][attr][i];
                for (m = 0; m < 9; m++) {
                    if (order[m] == bat) {
                        break;
                    }
                }
                if (m == 9) {
                    for (m = 0; m < 9; m++) {
                        if (captains[0] == gTeamPicks.character[team][m] && order[m] == -1) {
                            order[m] = bat;
                            goto next_captain;
                        }
                    }
                }
            }
            if (i == 5) {
                do {
                    r = RandRangeInclusive(0, 8);
                    for (m = 0; m < 9; m++) {
                        if (order[m] == r) {
                            ok = 0;
                            break;
                        }
                    }
                    if (m == 9) {
                        ok = 1;
                    }
                } while (ok == 0);
                for (m = 0; m < 9; m++) {
                    if (captains[0] == gTeamPicks.character[team][m]) {
                        order[m] = r;
                        goto next_captain;
                    }
                }
            }
        } else {
            for (i = 0; i < 8; i++) {
                if (captains[i] == -1) {
                    break;
                }
                id = gTeamPicks.character[team][i];
                for (k = 0; k < 54; k++) {
                    if (gGameSetup._478D[team][k] == id) {
                        ri = k;
                        break;
                    }
                }
                for (j = i + 1; j < 9; j++) {
                    if (captains[j] == -1) {
                        break;
                    }
                    id = captains[j];
                    for (k = 0; k < 54; k++) {
                        if (gGameSetup._478D[team][k] == id) {
                            rj = k;
                            break;
                        }
                    }
                    if (ri > rj) {
                        captains[j] = captains[i];
                        captains[i] = id;
                    }
                }
            }
            for (i = 0; i < 9; i++) {
                if (captains[i] == -1) {
                    break;
                }
                row = captains[i] / 9;
                col = captains[i] % 9;
                attr = gGameSetup.chars[row][col].stats.CharacterClass;
                for (k = 0; k < 5; k++) {
                    u8 position = lbl_80109054[1][attr][k];

                    for (m = 0; m < 9; m++) {
                        if (order[m] == position) {
                            break;
                        }
                    }
                    if (m == 9) {
                        for (m = 0; m < 9; m++) {
                            if (captains[i] == gTeamPicks.character[team][m] && order[m] == -1) {
                                order[m] = position;
                                goto next_captain;
                            }
                        }
                    }
                }
                if (k == 5) {
                    do {
                        r = RandRangeInclusive(0, 8);
                        for (m = 0; m < 9; m++) {
                            if (order[m] == r) {
                                ok = 0;
                                break;
                            }
                        }
                        if (m == 9) {
                            ok = 1;
                        }
                    } while (ok == 0);
                    for (m = 0; m < 9; m++) {
                        if (captains[i] == gTeamPicks.character[team][m]) {
                            order[m] = r;
                            break;
                        }
                    }
                }
            next_captain:;
            }
        }
    }
    n2 = 0;
    for (i = 0; i < 9; i++) {
        isCaptain = 0;
        for (k = 0; k < 12; k++) {
            if (gTeamPicks.character[team][i] == lbl_80108EC4[k]) {
                isCaptain = 1;
            }
        }
        if (isCaptain == 0) {
            others[n2++] = gTeamPicks.character[team][i];
        }
    }
    for (i = 0; i < 8; i++) {
        if (others[i] == -1) {
            break;
        }
        id = others[i];
        for (k = 0; k < 54; k++) {
            if (gGameSetup._478D[team][k] == id) {
                ri = k;
                break;
            }
        }
        for (j = i + 1; j < 9; j++) {
            if (others[j] == -1) {
                break;
            }
            id = others[j];
            for (k = 0; k < 54; k++) {
                if (gGameSetup._478D[team][k] == id) {
                    rj = k;
                    break;
                }
            }
            if (ri > rj) {
                others[j] = others[i];
                others[i] = id;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (others[i] == -1) {
            break;
        }
        attr = gGameSetup.chars[others[i] / 9][others[i] % 9].stats.CharacterClass;
        for (k = 0; k < 5; k++) {
            bat = lbl_80109054[1][attr][k];
            for (j = 0; j < 9; j++) {
                if (order[j] == bat) {
                    break;
                }
            }
            if (j == 9) {
                for (j = 0; j < 9; j++) {
                    if (others[i] == gTeamPicks.character[team][j] && order[j] == -1) {
                        order[j] = bat;
                        goto next;
                    }
                }
            }
        }
        if (k != 5) {
            continue;
        }
        do {
            r = RandRangeInclusive(0, 8);
            ok = 1;
            for (j = 0; j < 9; j++) {
                if (order[j] == r) {
                    ok = 0;
                    break;
                }
            }
        } while (ok == 0);
        for (j = 0; j < 9; j++) {
            if (others[i] == gTeamPicks.character[team][j] && order[j] == -1) {
                order[j] = r;
                break;
            }
        }
    next:;
    }
    for (i = 0; i < 9; i++) {
        gTeamPicks.position[team][i] = order[i];
    }
}

// .text:0x800649BC size:0x48
void GamePickHomeAway(void) {
    g_d_GameSettings.home_AwaySetting = RandRangeInclusive(0, 1);
    gameInitOptions.inningSetting = 3;
    gameInitOptions._3 = lbl_803CB8D0[0];
}

// .text:0x8006496C size:0x50
void GameSetPlayerPorts(void) {
    u8* ports = (u8*)gGameSetup.ports;

    g_d_GameSettings.PlayerPorts[0] = ports[0];
    if (g_d_GameSettings._10 == 0) {
        if (ports[0] == 0) {
            g_d_GameSettings.PlayerPorts[1] = 5;
        } else {
            g_d_GameSettings.PlayerPorts[1] = 4;
        }
    } else {
        g_d_GameSettings.PlayerPorts[1] = ports[1];
    }
}

// .text:0x80064918 size:0x54
s32 GetCharacterCardIconFrame(s16 id) {
    switch (id) {
    case 0:
    case 1:
        return 4;
    case 4:
    case 5:
    case 11:
    case 14:
        return 1;
    case 3:
    case 28:
    case 33:
    case 34:
    case 35:
    case 36:
    case 39:
    case 47:
        return 2;
    case 12:
    case 16:
    case 32:
    case 40:
    case 44:
    case 45:
    case 46:
    case 48:
    case 51:
        return 5;
    case 6:
    case 7:
    case 8:
    case 13:
    case 15:
    case 18:
    case 20:
    case 24:
    case 25:
    case 26:
    case 29:
    case 30:
    case 31:
    case 41:
    case 43:
        return 3;
    }
    return 0;
}

// .text:0x8006487C size:0x9C
s32 translateStarSwing(s32 index) {
    switch ((u8)index) {
    case 0:
        return 0x84;
    case 1:
        return 0x86;
    case 2:
        return 0x90;
    case 3:
        return 0x92;
    case 4:
        return 0x98;
    case 5:
        return 0x9A;
    case 6:
        return 0x8C;
    case 7:
        return 0x8E;
    case 8:
        return 0x88;
    case 9:
        return 0x8A;
    case 10:
        return 0x94;
    case 11:
        return 0x96;
    case 12:
        return 0x9D;
    case 13:
        return 0x9E;
    case 14:
        return 0x9F;
    }
    return index;
}

// .text:0x800647E0 size:0x9C
s32 translateStarPitch(s32 index) {
    switch ((u8)index) {
    case 0:
        return 0x85;
    case 1:
        return 0x87;
    case 2:
        return 0x91;
    case 3:
        return 0x93;
    case 4:
        return 0x99;
    case 5:
        return 0x9B;
    case 6:
        return 0x8D;
    case 7:
        return 0x8F;
    case 8:
        return 0x89;
    case 9:
        return 0x8B;
    case 10:
        return 0x95;
    case 11:
        return 0x97;
    case 12:
        return 0xA1;
    case 13:
        return 0xA0;
    case 14:
        return 0xA2;
    }
    return index;
}

// .text:0x80064754 size:0x8C
s8 translateStarPitchHitIndex(u8 index) {
    switch (index) {
    case 0:
        return 6;
    case 1:
        return 7;
    case 2:
        return 10;
    case 3:
        return 11;
    case 4:
        return 14;
    case 5:
        return 15;
    case 6:
        return 16;
    case 7:
        return 17;
    case 8:
        return 12;
    case 9:
        return 13;
    case 10:
        return 8;
    case 11:
        return 9;
    }
    return -1;
}

// .text:0x80064534 size:0x220
void ResetRankingTables(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 5; j++) {
            lbl_803616CC.rows[i][j].score = lbl_800E88C4[i][j].score;
            lbl_803616CC.rows[i][j].tieBreak = lbl_800E88C4[i][j].tieBreak;
            lbl_803616CC.rows[i][j].charId = lbl_800E88C4[i][j].charId;
        }
    }
    for (j = 0; j < 5; j++) {
        lbl_803616CC.first[j].score = lbl_800E8A2C[j].score;
        lbl_803616CC.first[j].tieBreak = lbl_800E8A2C[j].tieBreak;
        lbl_803616CC.first[j].charId = lbl_800E8A2C[j].charId;
    }
    for (j = 0; j < 5; j++) {
        lbl_803616CC.overall[j].score = lbl_800E8A68[j].score;
        lbl_803616CC.overall[j].tieBreak = lbl_800E8A68[j].tieBreak;
        lbl_803616CC.overall[j].charId = lbl_800E8A68[j].charId;
    }
    for (i = 0; i < 32; i++) {
        RankingRowReset(&lbl_803616CC.slots[i]);
        lbl_803616CC.slots[i].charId = lbl_800E869C[i];
    }
}
