#ifndef __STATIC_MISSION_STATE_H_
#define __STATIC_MISSION_STATE_H_

#include "mssbTypes.h"

typedef enum _CHALLENGE_CAPTAIN {
    CHALLENGE_CAPTAIN_MARIO,
    CHALLENGE_CAPTAIN_PEACH,
    CHALLENGE_CAPTAIN_WARIO,
    CHALLENGE_CAPTAIN_DK,
    CHALLENGE_CAPTAIN_YOSHI,
    CHALLENGE_CAPTAIN_BOWSER,
} CHALLENGE_CAPTAIN;

typedef enum _CHARACTER_VARIANT_CLASSIFICATION {
    CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_UNIQUE_NON_CAPTAIN,
    CHARACTER_VARIANT_CLASSIFICATION_PRIMARY_VARIANT,
    CHARACTER_VARIANT_CLASSIFICATION_SECONDARY_VARIANT,
} CHARACTER_VARIANT_CLASSIFICATION;

typedef enum _STAR_MISSION_TRACKING {
    STAR_MISSION_TRACKING_NOT_COMPLETED = 0,
    STAR_MISSION_TRACKING_TRACK1_COMPLETION = 1,
    STAR_MISSION_TRACKING_COMPLETED_SAVED = 254,
    STAR_MISSION_TRACKING_COMPLETED_CONDITIONALLY = 255,
} STAR_MISSION_TRACKING;

typedef enum _CHALLENGE_RECRUITMENT_CD {
    CHALLENGE_RECRUITMENT_CD_NOT_RECRUITED,
    CHALLENGE_RECRUITMENT_CD_RECRUITED,
    CHALLENGE_RECRUITMENT_CD_ON_BJ_TEAM,
} CHALLENGE_RECRUITMENT_CD;

// The menu sets scoutFlagPointer from lbl_801094E4 when it loads the roster.
typedef struct ScoutFlagTable {
    /* 0x00 */ s8 captain;
    /* 0x01 */ s8 variant;
    /* 0x02 */ s8 _02;
    /* 0x03 */ s8 _03;
    /* 0x04 */ union {
        s8 byCaptain[4][6]; // difficulty, captain
        s8 flat[4 * 6];
    } flags;
} ScoutFlagTable; // size: 0x1C

typedef struct _starMissionTrackingPair {
    /*0x000*/ E(s8, STAR_MISSION_TRACKING) starMissionStatus;
    /*0x001*/ s8 shownOnPauseMenu;
} starMissionTrackingPair;

typedef struct _ChallengeTrackingStruct {
    /*0x000*/ ScoutFlagTable* scoutFlagPointer;
    /*0x004*/ E(s8, CHALLENGE_CAPTAIN) challengeCaptain;
    /*0x005*/ E(s8, CHARACTER_VARIANT_CLASSIFICATION) variantClassification;
    /*0x006*/ s8 scoutFlagsAchieved;
    /*0x007*/ s8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ starMissionTrackingPair inGameMissionTracker[10];
    /*0x01D*/ starMissionTrackingPair saveFileMissionTracker[10];
    /*0x031*/ E(s8, CHALLENGE_RECRUITMENT_CD) recruitmentStatus;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
} ChallengeTrackingStruct; // size: 0x34

typedef struct MissionRosterSlot {
    /* 0x0 */ s16 charId;
    /* 0x2 */ u8 battingSlot;
    /* 0x3 */ s8 position;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
} MissionRosterSlot; // size: 0x6

// The live Challenge Mode state. SaveBlock copies 0x4508 bytes including the
// table pointers, which the menu rebinds when loading the slot.
typedef struct _StarMissionCompletionTracker {
    /* 0x0000 */ ChallengeTrackingStruct characters[54];
    /* 0x0AF8 */ ChallengeTrackingStruct _0AF8[54];
    /* 0x15F0 */ u8 _15F0;
    /* 0x15F1 */ s8 _15F1[0x14];
    /* 0x1605 */ u8 _1605;
    /* 0x1606 */ s8 _1606;
    /* 0x1607 */ u8 _1607[0x1610 - 0x1607];
    /* 0x1610 */ u8 _1610[0x16C0 - 0x1610];
    /* 0x16C0 */ s16 _16C0;
    /* 0x16C2 */ s16 _16C2;
    /* 0x16C4 */ u8 _16C4[0x40B8 - 0x16C4];
    /* 0x40B8 */ MissionRosterSlot slots[9];
    /* 0x40EE */ u8 _40EE[0x42EC - 0x40EE];
    /* 0x42EC */ s32 capBonus;
    /* 0x42F0 */ u8 _42F0[0x43BC - 0x42F0];
    /* 0x43BC */ s16 _43BC;
    /* 0x43BE */ s16 _43BE;
    /* 0x43C0 */ s16 _43C0;
    /* 0x43C2 */ s8 _43C2[0x14];
    /* 0x43D6 */ u8 _43D6[54];
    /* 0x440C */ u8 _440C[0x4415 - 0x440C];
    /* 0x4415 */ u8 _4415;
    /* 0x4416 */ u8 _4416[0x441B - 0x4416];
    /* 0x441B */ u8 _441B;
    /* 0x441C */ u8 _441C;
    /* 0x441D */ u8 _441D;
    /* 0x441E */ u8 _441E;
    /* 0x441F */ union {
        u8 opponentCaptain;
        s8 signedOpponentCaptain;
    };
    /* 0x4420 */ u8 _4420[0x4422 - 0x4420];
    /* 0x4422 */ u8 _4422;
    /* 0x4423 */ u8 _4423[0x4426 - 0x4423];
    /* 0x4426 */ u8 _4426;
    /* 0x4427 */ u8 _4427[0x4445 - 0x4427];
    /* 0x4445 */ u8 _4445;
    /* 0x4446 */ u8 _4446[0x444D - 0x4446];
    /* 0x444D */ s8 _444D[54];
    /* 0x4483 */ s8 _4483[54];
    /* 0x44B9 */ s8 _44B9[54];
    /* 0x44EF */ s8 _44EF;
    /* 0x44F0 */ s8 _44F0;
    /* 0x44F1 */ u8 _44F1;
    /* 0x44F2 */ u8 _44F2;
    /* 0x44F3 */ u8 _44F3;
    /* 0x44F4 */ s8 _44F4;
    /* 0x44F5 */ u8 _44F5[0x4508 - 0x44F5];
} StarMissionCompletionTracker; // size: 0x4508

extern StarMissionCompletionTracker starMissionCompletionTracker;

int challengeStarRelatedInd(int character, int mission);

#endif // !__STATIC_MISSION_STATE_H_
