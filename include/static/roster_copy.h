#ifndef __STATIC_ROSTER_COPY_H_
#define __STATIC_ROSTER_COPY_H_

#include "static/character_stats.h"
#include "string.h"

// Keep both pointer types identical for MWCC to inline the copy.
// Team setup leaves bytes 0x1E-1F, 0x72-73 and 0x9E-9F in the destination untouched.
static inline void copyRosterEntry(CharacterStats* dst, CharacterStats* src) {
    memcpy(dst->stats.PitchData, src->stats.PitchData, sizeof(dst->stats.PitchData));
    dst->stats.CharID = src->stats.CharID;
    dst->stats.FieldingArm = src->stats.FieldingArm;
    dst->stats.BattingStance = src->stats.BattingStance;
    memcpy(dst->stats.ContactSize, src->stats.ContactSize, sizeof(dst->stats.ContactSize));
    memcpy(dst->stats.HitPower, src->stats.HitPower, sizeof(dst->stats.HitPower));
    dst->stats.BuntingContactSize = src->stats.BuntingContactSize;
    dst->stats.HitTrajectoryPushPull = src->stats.HitTrajectoryPushPull;
    dst->stats.HitTrajectoryHighLow = src->stats.HitTrajectoryHighLow;
    dst->stats.Speed = src->stats.Speed;
    dst->stats.ThrowingArm = src->stats.ThrowingArm;
    dst->stats.CharacterClass = src->stats.CharacterClass;
    dst->stats.Weight = src->stats.Weight;
    dst->stats.Captain = src->stats.Captain;
    dst->stats.CaptainStarHitPitch = src->stats.CaptainStarHitPitch;
    memcpy(dst->stats.NonCaptainStars, src->stats.NonCaptainStars, sizeof(dst->stats.NonCaptainStars));
    dst->stats.FieldingStats = src->stats.FieldingStats;
    memcpy(dst->stats.StatBars, src->stats.StatBars, sizeof(dst->stats.StatBars));
    memcpy(dst->stats.chemistryById, src->stats.chemistryById, sizeof(dst->stats.chemistryById));
    dst->stats.BytesAfterChemistry[0] = src->stats.BytesAfterChemistry[0];
    dst->UnusedShorts[0] = src->UnusedShorts[0];
    dst->UnusedShorts[1] = src->UnusedShorts[1];
    dst->UnusedShorts[2] = src->UnusedShorts[2];
    dst->UnusedShorts[3] = src->UnusedShorts[3];
    dst->UnusedShorts[4] = src->UnusedShorts[4];
    dst->UnusedShorts[5] = src->UnusedShorts[5];
    dst->UnusedShorts[6] = src->UnusedShorts[6];
    dst->UnusedShorts[7] = src->UnusedShorts[7];
    dst->UnusedShorts[8] = src->UnusedShorts[8];
    dst->UnusedShorts[9] = src->UnusedShorts[9];
    dst->UnusedShorts[10] = src->UnusedShorts[10];
    dst->UnusedShorts[11] = src->UnusedShorts[11];
    dst->UnusedShorts[12] = src->UnusedShorts[12];
    dst->UnusedShorts[13] = src->UnusedShorts[13];
    dst->UnusedShorts[14] = src->UnusedShorts[14];
    dst->UnusedShorts[15] = src->UnusedShorts[15];
    dst->UnusedShorts[16] = src->UnusedShorts[16];
    dst->UnusedShorts[17] = src->UnusedShorts[17];
    dst->UnusedShorts[18] = src->UnusedShorts[18];
    dst->UnusedShorts[19] = src->UnusedShorts[19];
    dst->UnusedShorts[20] = src->UnusedShorts[20];
}

#endif // !__STATIC_ROSTER_COPY_H_
