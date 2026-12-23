#include "static/challenge_missions.h"
#include "static/pause_menu.h"
#include "static/mission_tables.h"
#include "static/text_state.h"
#include "static/character.h"
#include "static/text.h"
#include "static/task_queue.h"
#include "static/spani_default.h"
#include "static/menu_sprites.h"

u8 lbl_803CB8F0[8] = { CHAR_ID_MARIO, CHAR_ID_PEACH, CHAR_ID_WARIO, CHAR_ID_DK, CHAR_ID_YOSHI, CHAR_ID_BOWSER };

// .text:0x8006CF6C size:0xB8
void ChallengeOrderOverlayInitTask(void) {
    void* task = gCurrentTask;
    s32 i;

    gPauseMenu.pause._33 = 0;
    SlotTaskCreate(task, lbl_801075A8);
    for (i = 0; i < 4; i++) {
        gPauseMenu.pause.overlayTexts[i] = TextCreateForObject(task, i + 2, 0, 0, i + 0x1C1, 0);
        gText.boxes[gPauseMenu.pause.overlayTexts[i]].alignX = 1;
    }
    gCurrentTask->func = ChallengeOrderOverlayTask;
}

// .text:0x8006CEBC size:0xB0
void ChallengeOrderOverlayTask(void* frameArgs) {
    void* task = gCurrentTask;
    s32 i;

    if (gPauseMenu.pause._33 != 0) {
        gPauseMenu.pause._33 = 0;
        for (i = 0; i < 4; i++) {
            TextClearSlot(gPauseMenu.pause.overlayTexts[i]);
        }
        TextReleaseTaskRefs(task);
        SlotTaskRelease(task);
        RemoveQueue();
    }
    if (gPauseMenu.pause._31 == 0) {
        gPauseMenu.pause._31 = 1;
        gPauseMenu.pause._32 = 1;
    }
}

// .text:0x8006CDC0 size:0xFC
s32 StarMissionCountDone(s32 index) {
    StarMissionCompletionTracker* tr = &starMissionCompletionTracker;
    ChallengeTrackingStruct* ch;
    s32 count;
    s32 i;

    if (gCharInfoTable[index].isBase == 0) {
        return 0;
    }
    count = 0;
    ch = &tr->characters[index];
    for (i = 0; i < 10; i++) {
        if (ch->inGameMissionTracker[i].starMissionStatus < 0) {
            count++;
        }
    }
    return count;
}

// .text:0x8006CCA4 size:0x11C
s32 ChallengeCharStarLevel(s32 index) {
    ChallengeTrackingStruct* ch = &starMissionCompletionTracker.characters[index];
    s32 count;
    s32 i;

    if (gCharInfoTable[index].isBase == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < 10; i++) {
            if (ch->inGameMissionTracker[i].starMissionStatus < 0) {
                count++;
            }
        }
    }
    return lbl_8010B444[ch->variantClassification][count];
}

static inline int countEarnedStars(int index) {
    int i;
    int count;

    if (gCharInfoTable[index].isBase == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < 10; i++) {
            if (challengeStarRelatedInd(index, i) != 0) {
                count++;
            }
        }
    }
    return count;
}

// .text:0x8006CBE4 size:0xC0
s32 ChallengeCharPendingStarLevel(int index) {
    ChallengeTrackingStruct* ch = &starMissionCompletionTracker.characters[index];

    return lbl_8010B444[ch->variantClassification][countEarnedStars(index)];
}

// .text:0x8006CAC8 size:0x11C
f32 ChallengeCharStatBonus(s32 index) {
    ChallengeTrackingStruct* ch = &starMissionCompletionTracker.characters[index];
    s32 count;
    s32 i;

    if (gCharInfoTable[index].isBase == 0) {
        count = 0;
    } else {
        count = 0;
        for (i = 0; i < 10; i++) {
            if (ch->inGameMissionTracker[i].starMissionStatus < 0) {
                count++;
            }
        }
    }
    return lbl_8010B4B4[ch->variantClassification][count];
}

// .text:0x8006CA9C size:0x2C
f32 ChallengeOpponentStatBonus(void) {
    return lbl_8010B590[starMissionCompletionTracker._4415][starMissionCompletionTracker._4422];
}

static inline s8 requiredScoutFlags(const ChallengeTrackingStruct* ch, u32 index) {
    return ch->scoutFlagPointer->flags.flat[index];
}

// .text:0x8006C9D8 size:0xC4
void ChallengeAwardRecruits(void) {
    StarMissionCompletionTracker* tr = &starMissionCompletionTracker;
    s32 i;
    s32 row = tr->_4415 * 6;
    s32 index = row + tr->_441C;

    for (i = 0; i < 54; i++) {
        ChallengeTrackingStruct* ch = &tr->characters[i];

        if (ch->recruitmentStatus != CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            if (ch->scoutFlagsAchieved == requiredScoutFlags(ch, index) && requiredScoutFlags(ch, index) != 0) {
                if ((s32)tr->opponentCaptain == CHAR_ID_BOWSERJR) {
                    if (ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM) {
                        ch->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
                        tr->_444D[i] = 1;
                    }
                } else if (ch->recruitmentStatus != CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM && ch->challengeCaptain == tr->_441E) {
                    ch->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_RECRUITED;
                    tr->_444D[i] = 1;
                }
            }
        }
    }
}

// .text:0x8006C7C4 size:0x214
void starMissionRelated2(void) {
    s32 found[6];
    StarMissionCompletionTracker* tr = &starMissionCompletionTracker;
    ChallengeTrackingStruct* ch;
    s32 j;
    s32 i;
    s32 team = tr->_441C;

    for (j = 0; j < 6; j++) {
        found[j] = 0;
    }
    for (i = 0; i < 54; i++) {
        ch = &tr->characters[i];
        for (j = 0; j < 6; j++) {
            if (i == lbl_803CB8F0[j] && ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED && team != j) {
                found[j] = 1;
            }
        }
    }

    // The original checks the last character visited before scanning a team.
    for (j = 0; j < 6; j++) {
        if (found[j] != 0 && ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED) {
            for (i = 0; i < 54; i++) {
                ch = &tr->characters[i];
                if (ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED && ch->challengeCaptain == j) {
                    ch->recruitmentStatus = CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM;
                }
            }
        }
    }
}

// .text:0x8006C79C size:0x28
BOOL ChallengeCharOwned(s32 index) {
    ChallengeTrackingStruct* ch = &starMissionCompletionTracker.characters[index];

    return ch->recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED;
}

// .text:0x8006C6C4 size:0xD8
s32 ChallengeCountOwned(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 54; i++) {
        if (starMissionCompletionTracker.characters[i].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            count++;
        }
    }
    return count;
}

// .text:0x8006C5CC size:0xF8
BOOL ChallengeCountActive(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 54; i++) {
        if (starMissionCompletionTracker.characters[i].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED && starMissionCompletionTracker.characters[i].challengeCaptain != CHALLENGE_CAPTAIN_BOWSER) {
            count++;
        }
    }
    return count >= 28;
}

// .text:0x8006C48C size:0x140
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void ChallengeUpdateShownMissions(void) {
    int i;
    int k;
    int type;
    int need;
    int minLevel;
    int level = starMissionCompletionTracker._4415;

    for (i = 0; i < 54; i++) {
        if (gCharInfoTable[i].isBase == 1 && starMissionCompletionTracker.characters[i].recruitmentStatus == CHALLENGE_RECRUITMENT_CD_RECRUITED) {
            for (k = 0; k < 10; k++) {
                type = lbl_8010A768[gCharInfoTable[i].set][k].type;
                need = lbl_8010A768[gCharInfoTable[i].set][k].count;
                minLevel = lbl_8010A768[gCharInfoTable[i].set][k].level;
                if (type == 0) {
                    starMissionCompletionTracker.characters[i].inGameMissionTracker[k].shownOnPauseMenu = 1;
                }
#ifdef __MWERKS__
                // Keep the mission difficulty in r22 across the earned-star checks.
                {
                    BOOL firstLevel = minLevel == 1;
                    (void)firstLevel;
                }
#endif
                if (challengeStarRelatedInd(i, k) != 0) {
                    starMissionCompletionTracker.characters[i].inGameMissionTracker[k].shownOnPauseMenu = 1;
                }
                if (type == 1) {
                    if (countEarnedStars(i) >= need && level >= minLevel) {
                        starMissionCompletionTracker.characters[i].inGameMissionTracker[k].shownOnPauseMenu = 1;
                    }
                }
            }
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif
