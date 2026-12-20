#ifndef __UNKNOWN_HOMES_GAME_H_
#define __UNKNOWN_HOMES_GAME_H_

#include "mssbTypes.h"
#include "game/play_types.h"
#include "Dolphin/pad.h"

#define SQRT2_LINKAGE extern
#include "math.h"
#include "Dolphin/mtx.h"

#define SINF(x) ((f32)sin(x))
#define COSF(x) ((f32)cos(x))
#define ATAN2F(y, x) ((f32)atan2((y), (x)))
#define ABS(x) ((x) < 0 ? -(x) : (x))

#define BATTER_MAX_CHARGE (1.f)
#define BATTER_MIN_CHARGE (0.f)
#define PLAYERS_PER_TEAM (9)
#define TEAMS_PER_GAME (2)

#define VEC_ADD(dst, a, b)  \
(dst)->x = (a)->x + (b)->x; \
(dst)->y = (a)->y + (b)->y; \
(dst)->z = (a)->z + (b)->z

#define VEC_SUB(dst, a, b)  \
(dst)->x = (a)->x - (b)->x; \
(dst)->y = (a)->y - (b)->y; \
(dst)->z = (a)->z - (b)->z

#define VEC_SCALE(dst, src, scale) \
(dst)->x = (src)->x * (scale); \
(dst)->y = (src)->y * (scale); \
(dst)->z = (src)->z * (scale)

#define VEC_MULT(dst, a, b) \
(dst)->x = (a)->x * (b)->x; \
(dst)->y = (a)->y * (b)->y; \
(dst)->z = (a)->z * (b)->z

#define VEC_COPY(dst, src) \
(dst)->x = (src)->x; \
(dst)->y = (src)->y; \
(dst)->z = (src)->z

#define VEC_DISTANCE(a, b) \
dolsqrtf2(                 \
    SQ((a)->x - (b)->x) +  \
    SQ((a)->y - (b)->y) +  \
    SQ((a)->z - (b)->z))

#define VEC_DISTANCE_XZ(a, b) \
dolsqrtf2(                 \
    SQ((a)->x - (b)->x) +  \
    SQ((a)->z - (b)->z))
    
#define VEC_LENGTH(a) \
dolsqrtf2(                 \
    SQ((a)->x) +  \
    SQ((a)->y) +  \
    SQ((a)->z))

#define VEC_LENGTH_XZ(a) \
dolsqrtf2(                 \
    SQ((a)->x) +  \
    SQ((a)->z))

typedef struct _VecXZ {
    f32 x, z;
} VecXZ;

typedef struct _VecXYZ {
    f32 x, y, z;
} VecXYZ;

typedef struct _Orientationf {
    s16 yaw, pitch, roll;
} Orientationf;

typedef struct _InMemBatterType {
    /*0x00*/ VecXZ batterPos;
    /*0x08*/ VecXYZ batPosition; // with x offset
    artificial_padding(0x08, 0x24, VecXYZ);
    /*0x24*/ VecXYZ hitContactPos;
    /*0x30*/ f32 rightNiceThreshold[4];
    /*0x40*/ f32 contactQualityAbsolute;
    /*0x44*/ f32 contactQuality;
    /*0x48*/ f32 predictedPitchXWhenBallReachesBatter;
    /*0x4C*/ VecXYZ batPosition2;
    /*0x58*/ f32 chargeUp;
    /*0x5C*/ f32 chargeDown;
    /*0x60*/ s16 rosterID;
    /*0x62*/ E(s16, CHAR_ID) charID;
    /*0x64*/ s16 charIDForScoutFlagMission;
    /*0x66*/ s16 framesSinceStartOfSwing;
    /*0x68*/ s16 frameSwung;
    /*0x6A*/ s16 framesBuntHeld;
    // min Frames Until Can Swing Again: [0]slap [1]charge/Star
    /*0x6C*/ s16 frameDelay[2];
    /*0x70*/ s16 frameFullyCharged;
    /*0x72*/ s16 frameChargeDownBegins;
    /*0x74*/ s16 chargeFrames;
    /*0x76*/ s16 _76;
    /*0x78*/ u8 aiControlledInd;
    /*0x79*/ u8 aiLevel;
    /*0x7A*/ u8 easyBatting;
    /*0x7B*/ E(u8, BATTING_HAND) batterHand;
    /*0x7C*/ u8 hitPower_raw[2];
    /*0x7E*/ u8 contactSize_raw[2];
    /*0x80*/ u8 hitPower_capped[2];
    /*0x82*/ u8 contactSize_capped[2];
    /*0x84*/ u8 buntingContactSize;
    /*0x85*/ u8 trajectoryPushPull;
    /*0x86*/ u8 trajectoryHighLow;
    /*0x87*/ u8 captainStarHitPitch;
    /*0x88*/ E(u8, REGULAR_STAR_SWING) noncaptainStarSwing;
    /*0x89*/ E(u8, CHARACTER_CLASS) characterClass;
    /*0x8A*/ bool trimmedBat;
    /*0x8B*/ E(u8, BAT_CONTACT_TYPE) hitGeneralType;
    /*0x8C*/ u8 _8C;
    /*0x8D*/ u8 swingInd;
    /*0x8E*/ u8 isBunting;
    /*0x8F*/ E(u8, BUNT_STATUS) buntStatus;
    /*0x90*/ u8 missedBuntStatus;
    /*0x91*/ u8 contactMadeInd;
    /*0x92*/ E(u8, HIT_CONTACT_TYPE) contactType;
    /*0x93*/ u8 hitByPitch;
    /*0x94*/ E(u8, HIT_TRAJECTORY) hitTrajectory;
    /*0x95*/ u8 _95; // always0_cutHitPowerInHalf
    /*0x96*/ u8 _96;
    /*0x97*/ u8 displayContactSprite; // displays nice/perfect on screen
    /*0x98*/ u8 _98;
    /*0x99*/ E(u8, DID_SWING_TYPE) missSwingOrBunt;
    /*0x9A*/ u8 noSwingAnimationInd;
    /*0x9B*/ u8 Stored_Frame_SwingContact_SinceMiss;
    /*0x9C*/ u8 _9C;
    /*0x9D*/ E(u8, CHARGE_SWING_STAGE) chargeStatus;
    /*0x9E*/ bool isFullyCharged;
    /*0x9F*/ u8 countUpUntilChargeEnables;
    /*0xA0*/ bool didNonCaptainStarSwingConnect;
    /*0xA1*/ bool isStarSwing;
    /*0xA2*/ E(u8, CAPTAIN_STAR_TYPE) captainStarSwingActivated;
    /*0xA3*/ u8 lightFireballStunID;
    /*0xA4*/ u8 starSwing_starsHaveBeenSpent;
    /*0xA5*/ bool moonShotInd;
    /*0xA6*/ u8 beginningOfABAnimationOccuring;
    /*0xA7*/ u8 batterIsBeingCentredInd;
    /*0xA8*/ u8 invisibleBallForPeachStarHit;
    /*0xA9*/ E(u8, STICK_SIDEWAYS_INPUT) inputDirection;
    /*0xAA*/ u8 chemLinksOnBase;
    /*0xAB*/ u8 runnersOnBase;
    /*0xAC*/ E(s8, HIT_TYPE) hitType;
    /*0xAD*/ E(u8, BALL_HITTABLE) isBallInHittableZone;
    /*0xAE*/ u8 swingMissThatWasHittable;
    /*0xAF*/ E(u8, REGULAR_STAR_SWING) nonCaptainStarSwingActivated;
} InMemBatterType; // size: 0xb0

typedef struct _InMemRunnerType {
    /*0x000*/ VecXYZ position;
    /*0x00C*/ VecXYZ positionStored;
    /*0x018*/ VecXYZ velocity;
    /*0x024*/ VecXYZ velocityStored;
    /*0x030*/ f32 runningAngle;
    /*0x034*/ f32 angleToBall;
    /*0x038*/ f32 distanceFromBall;
    /*0x03C*/ VecXYZ currentBaseCoordinates;
    /*0x048*/ VecXYZ nextBaseCoordinates;
    /*0x054*/ f32 slidingAdjustment_backwards; // 0.03f
    /*0x058*/ f32 slidingAdjustment_forwards;  // 0.03f
    /*0x05C*/ f32 percentFromCurrentBase_slideAdj;
    /*0x060*/ f32 percentTowardsNextBase_slideAdj;
    /*0x064*/ f32 fractionalBasesRan;
    /*0x068*/ f32 percentTowardsNextBase;
    /*0x06C*/ f32 calculatedLengthOfCurrentBaseline;
    /*0x070*/ f32 fractionOfCalculatedBaselineRan;
    /*0x074*/ f32 distToCurrentBase;
    /*0x078*/ f32 distToNextBase;
    /*0x07C*/ f32 fractionalBasesRan_stored;
    /*0x080*/ f32 percentTowardsNextBase_stored;
    /*0x084*/ f32 groundVelocity[4];
    /*0x094*/ f32 acceleration;
    /*0x098*/ f32 baseAcceleration;                        // between 0.005 and 0.01
    /*0x09C*/ f32 baseAccelerationWhileChaingingDirection; // 0.005
    /*0x0A0*/ f32 maximumBaseVelocity;
    /*0x0A4*/ f32 percentRanPerFrame_slideAdj;
    /*0x0A8*/ f32 velocityPercent_stamAdj;
    /*0x0AC*/ f32 accelerationPercent_stamAdj;
    /*0x0B0*/ f32 roundingStrengthPercent;                    // unsure
    /*0x0B4*/ f32 overrun1B_someDistConst_proportionPerFrame; // maybe
    /*0x0B8*/ f32 overrun1B_somePositionControl;
    /*0x0BC*/ f32 leadoffDistancePercent;
    /*0x0C0*/ f32 mashVeloAdjustment;
    /*0x0C4*/ f32 maxMashVeloAdjustment; // 0.02
    /*0x0C8*/ f32 mashPercent;
    /*0x0CC*/ f32 percentAddedPerMash;                  // 0.2
    /*0x0D0*/ f32 stamina_MashPercentTakenAwayPerFrame; // 0.2
    /*0x0D4*/ f32 staminaMult;
    /*0x0D8*/ f32 accelerationStaminaEffect;
    /*0x0DC*/ f32 accelerationStaminaEffectWhileChangingDirection;
    /*0x0E0*/ s16 rosterID;
    /*0x0E2*/ s16 charID;
    /*0x0E4*/ s16 unused_starMissionCharID;
    /*0x0E6*/ s16 baseStandingOn;
    /*0x0E8*/ s16 baseStandingOn_Stored;
    /*0x0EA*/ s16 framesToNextBase;
    /*0x0EC*/ s16 framesToPreviousBase; // maybe
    /*0x0EE*/ E(s16, FORCE_OUT_TYPE) forceOutCd;
    /*0x0F0*/ E(s16, PREVENT_PASSING_TYPE) restrictedMovementCodes;
    /*0x0F2*/ E(s16, PREVENT_PASSING_TYPE) restrictedMovementCodes_stored;
    /*0x0F4*/ s16 framesSinceOut;
    /*0x0F6*/ s16 stamina;
    /*0x0F8*/ s16 baseNumberEarned_NotIncludingFieldersChoice;
    /*0x0FA*/ s16 timeStandingOnBase;
    /*0x0FC*/ s16 pitcherWhoLetRunnerOnBase;
    /*0x0FE*/ s16 baseReachedAtTimeOfThrow;
    /*0x100*/ s16 actionFrames_countUp;
    /*0x102*/ s16 actionFrames_countDown;
    /*0x104*/ s16 overrunBaseFrames_countUp;
    /*0x106*/ s16 overrunBaseFrames_countDown;
    /*0x108*/ s16 runningToDugoutFrameCounter;
    /*0x10A*/ s16 framesToReachDugout; // maybe
    /*0x10C*/ s16 leadoffDurationFrames;
    /*0x10E*/ s16 leadOffTotalFrameCountDown;
    /*0x110*/ s16 _110;
    /*0x112*/ s16 framesSinceLastDirectionChange;
    /*0x114*/ s16 slideHomeFrames_CountDown;
    /*0x116*/ s16 framesSinceStealStarted;
    /*0x118*/ s16 _118;
    /*0x11A*/ u8 unused_batterHandednessForCCS; // maybe
    /*0x11B*/ u8 aIStrength0Special3Weak;
    /*0x11C*/ E(u8, BATTING_HAND) battingHand;
    /*0x11D*/ u8 weight;
    /*0x11E*/ E(u8, CHARACTER_CLASS) characterClass;
    /*0x11F*/ u8 _11f;
    /*0x120*/ u8 speed;
    /*0x121*/ u8 _121; // 10
    /*0x122*/ u8 delayBeforeStartingToRun;
    /*0x123*/ E(u8, RUNNER_STATUS) runnerOnFieldOrOutOrScored;
    /*0x124*/ u8 startingBase_baseAchieved;
    /*0x125*/ u8 currentBase;
    /*0x126*/ u8 nextBase;
    /*0x127*/ u8 baseRunningTowards;
    /*0x128*/ E(u8, TAG_UP_TYPE) tagUpInd;
    /*0x129*/ u8 batterStayInBattersBoxReason;
    /*0x12A*/ u8 unused_AIRelated;
    /*0x12B*/ u8 relatedToRunnerPos;
    /*0x12C*/ u8 outType;
    /*0x12D*/ u8 forcedToAdvanceInd; // maybe
    /*0x12E*/ s8 unused_someBaseNum;
    /*0x12F*/ s8 baseOfFailedBodyCheck; // maybe
    /*0x130*/ u8 tagType;               // 1=Running 2=Sliding
    /*0x131*/ u8 runnerDidntReachOnError;
    /*0x132*/ u8 isEligibleToScore; // maybe
    /*0x133*/ u8 leadOffStatus;
    /*0x134*/ u8 unused_const_1;
    /*0x135*/ u8 runningDirectionDesired;
    /*0x136*/ u8 nextDirectionBeingProcessed;
    /*0x137*/ u8 runningDirectionCode;
    /*0x138*/ u8 runnerDirectionCode_stored;
    /*0x139*/ u8 offsetFromNormalRunningPathInd; // maybe
    /*0x13A*/ u8 actionCode;
    /*0x13B*/ u8 actionInForwardDirectionInd;
    /*0x13C*/ u8 actionStage;
    /*0x13D*/ u8 forceOutType_unsed;
    /*0x13E*/ u8 baseRoundingState;
    /*0x13F*/ u8 overrun1st_doneChecking;
    /*0x140*/ u8 overRun1BStage;
    /*0x141*/ u8 overrunning1BIndicator;
    /*0x142*/ u8 overrunBaseStage;
    /*0x143*/ u8 offsetPositionForRoundingInd;
    /*0x144*/ u8 roundingInitiaializedInd;
    /*0x145*/ u8 runningToDugoutInd;
    /*0x146*/ u8 runningToDugoutStage;
    /*0x147*/ u8 turnaroundCode;
    /*0x148*/ u8 turningAroundInd; // maybe
    /*0x149*/ u8 newButtonThisFrame_forMashPurposes;
    /*0x14A*/ u8 framesSinceLastMash;
    /*0x14B*/ u8 FramesUntilNotSprinting;        // 6?
    /*0x14C*/ u8 someCollisionCheck;             // maybe
    /*0x14D*/ u8 furthestBaseForcedToGoToOnWalk; // steal related
    /*0x14E*/ u8 stealingStatus;
    /*0x14F*/ u8 framesSinceStealInput;
    /*0x150*/ u8 someCountdown_unused;
    /*0x151*/ s8 _151;
    /*0x152*/ u8 miniGamePlayerNum;
    /*0x153*/ u8 scoredOnGRD; // maybe
} InMemRunnerType;            // size: 0x154

typedef struct _CoordAndDist {
    VecXYZ pos;
    f32 dist;
} CoordAndDist;

typedef struct {
    /*0x000*/ VecXYZ startOfWallJumpChecksMaybe[33];
    artificial_padding(0, 0x198, VecXYZ[33]);
    /*0x198*/ VecXYZ velocity;
    /*0x1A4*/ VecXYZ acceleration;
    /*0x1B0*/ f32 gravity; // 0.00275f
    /*0x1B4*/ f32 threeFrameLookback[2];
    /*0x1BC*/ f32 twoFrameLookback[2];
    /*0x1C4*/ f32 throwYAtSelectedFuturePoint;
    /*0x1C8*/ VecXZ ballLandingSpotOrHeldSpot;
    /*0x1D0*/ f32 hitLandingSpotDistFromHome;
    /*0x1D4*/ CoordAndDist futureCoordsAndDist[360];
} pastAndFutureCoordsWallJumpRelated;

typedef struct _matchShorts {
    /*0x00*/ s16 framesAfterReceivingThrow; // unsure
    /*0x02*/ s16 ballAndFielderOnBaseFrames;
    /*0x04*/ s16 ballOverWallFrames;
    /*0x06*/ Orientationf ballSpinAngle;
    /*0x0C*/ s16 _0C;
    /*0x0E*/ s16 framesSinceFoulCalled;
    /*0x10*/ s16 framesSinceLastThrow; // unsure
    /*0x12*/ s16 framesOnGround;
    /*0x14*/ s16 bananaHitStartFrame;
    /*0x16*/ s16 bananaHitEndFrame;
    /*0x18*/ s16 garlicHitFramesUntilHitGroundForSplit;
    /*0x1A*/ s16 garlicHitFramesSinceSplit;
    /*0x1C*/ s16 framesInsidePlant;
} matchShorts;

typedef enum{
    /* 0x0*/ BALL_STATE_HIT,
    /* 0x1*/ BALL_STATE_HELD,
    /* 0x2*/ BALL_STATE_THROWN,
    /* 0x3*/ BALL_STATE_LOOSE,
} BallStateE;

typedef struct _InMemBallType {
    /*0x0000*/ VecXYZ AtBat_Contact_BallPos;
    /*0x000C*/ VecXYZ offsetWhilePickedUpHistory[4];
    /*0x003C*/ VecXYZ pastCoordinates[27];
    /*0x0180*/ pastAndFutureCoordsWallJumpRelated physicsSubstruct;
    /*0x19D4*/ f32 maxYOfHit;
    /*0x19D8*/ VecXZ ballWillHitBallPos;
    /*0x19E0*/ f32 wallAndBallIntersectionDistFromHome;
    /*0x19E4*/ f32 _19E4;
    /*0x19E8*/ f32 _19E8;
    /*0x19EC*/ VecXYZ throwDestination;
    /*0x19F8*/ VecXZ throwTarget;
    /*0x1A00*/ f32 ballDistanceFromHome;
    /*0x1A04*/ f32 ballDistanceFromBase[4];
    /*0x1A14*/ f32 ballVelocity;
    /*0x1A18*/ VecXZ ballVelocityPercent;
    /*0x1A20*/ f32 ballHitGrroundDistanceFromHome;
    /*0x1A24*/ f32 distLandingSpotToMound;
    /*0x1A28*/ f32 groundYForBounces;
    /*0x1A2C*/ VecXZ landingSpotLocation;
    /*0x1A34*/ VecXZ throwStartingLocation;
    /*0x1A3C*/ VecXYZ deadballLastLoc;
    /*0x1A48*/ f32 someYCoord;
    /*0x1A4C*/ f32 throwDistance;
    /*0x1A50*/ VecXZ ballPickedUpCaught;
    /*0x1A58*/ f32 ballEnergy;
    /*0x1A5C*/ f32 hittingAddedGravityFactor;
    /*0x1A60*/ VecXZ savedVelocity;
    /*0x1A68*/ VecXYZ warioStarHitCoords[15];
    /*0x1B1C*/ VecXZ peachDaisyStarHitFielderLoc;
    /*0x1B24*/ VecXZ unused_garlicHitRelated;
    /*0x1B2C*/ VecXYZ diveCatchLocationOffset;
    /*0x1B38*/ VecXYZ fielderActionCatchCoords;
    /*0x1B44*/ s32 collisionCode;
    /*0x1B48*/ s32 maybeCollisionRelated; // collisionCode of the previous frame
    /*0x1B4C*/ s32 StaticRandomInt1;
    /*0x1B50*/ s32 StaticRandomInt2;
    /*0x1B54*/ u32 StaticRandomInt1_prePitch;
    /*0x1B58*/ s16 airResistance; // 40
    /*0x1B5A*/ s16 _1B58;
    /*0x1B5C*/ s16 frameBallWillHitWall; // unused
    /*0x1B5E*/ s16 hangtimeOfHit;
    /*0x1B60*/ s16 framesUntilBallHitsGround;
    /*0x1B62*/ s16 framesUntilThrowReachesDest;
    /*0x1B64*/ s16 totalFramesAtPlay;
    /*0x1B66*/ s16 framesSinceHit; // +100 For Pickoff
    /*0x1B68*/ s16 pitchHangtimeCounter;
    /*0x1B6A*/ s16 postPitchResultCounter;
    /*0x1B6C*/ s16 framesSinceThrowStarted;
    /*0x1B6E*/ s16 timeSinceBallPickedUp;
    /*0x1B70*/ s16 framesSincePickOff;
    /*0x1B72*/ s16 framesSinceBallHitGroundOrWasCaught;
    /*0x1B74*/ s16 framesSinceLastBounce;
    /*0x1B76*/ s16 framesSinceBallHitWall;
    /*0x1B78*/ s16 fielderWBallIndex;
    /*0x1B7A*/ E(s16, BALL_RESULT_TYPE) AtBat_ContactResult;
    /*0x1B7C*/ s16 fairBallInd;
    /*0x1B7E*/ s16 fielderAboutToGetBall_hasBall;
    /*0x1B80*/ sAng ballAngleFromHome;
    /*0x1B82*/ sAng ballTravelAngle;
    /*0x1B84*/ s16 landingSpotAngle;
    /*0x1B86*/ s16 baseBallAndFielderAreOn;
    /*0x1B88*/ s16 _1B88; // -1
    /*0x1B8A*/ s16 fielderBeingThrownTo;
    /*0x1B8C*/ s16 ballBounceState; // unsure
    /*0x1B8E*/ s16 fielderWithBallIndexStored;
    /*0x1B90*/ s16 fielderWithBallIndexStored2;
    /*0x1B92*/ s16 fielderWhoGotLastOut; // unsure
    /*0x1B94*/ s16 throwingFielder;      // unsure, Maybe Cut off Related
    /*0x1B96*/ s16 collisionRelated;
    /*0x1B98*/ s16 _1B98; // unused_frameHitGetsAboveY=1.3
    /*0x1B9A*/ s16 Hit_VerticalAngle;
    /*0x1B9C*/ sAng Hit_HorizontalAngle;
    /*0x1B9E*/ s16 Hit_HorizontalPower; // bODBasePoints
    /*0x1BA0*/ matchShorts matchFramesAndBallAngle;
    /*0x1BBE*/ u8 ballZoneAwayFromHome;
    /*0x1BBF*/ u8 landingSpotZoneAwayFromHome;
    /*0x1BC0*/ u8 _1BC0; // seeminglyAlways1_ballCollideWallRelated;
    /*0x1BC1*/ u8 someCollisionVariable;
    /*0x1BC2*/ u8 thrownBallHasHitGround;
    /*0x1BC3*/ u8 hitClassification1;
    /*0x1BC4*/ u8 hitClassification2;
    /*0x1BC5*/ u8 hitClassification3;
    /*0x1BC6*/ u8 ballInitialHitDoneInd;
    /*0x1BC7*/ u8 howFoulTheBallWillBe;
    /*0x1BC8*/ u8 always0_fairFoulRelated;
    /*0x1BC9*/ E(u8, BallStateE) ballState;
    /*0x1BCA*/ u8 ballIsLooseInd_unused;
    /*0x1BCB*/ u8 IsAntichemistryThrow;
    /*0x1BCC*/ u8 hitWallInd;
    /*0x1BCD*/ u8 homeRunClassification;
    /*0x1BCE*/ u8 lineDriveThroughPitcherInd;
    /*0x1BCF*/ u8 maybeBuntInd;
    /*0x1BD0*/ u8 groundRuleDoubleInd; // unsure
    /*0x1BD1*/ u8 deadBallReason;
    /*0x1BD2*/ u8 deadBallRBIsAddedInd;
    /*0x1BD3*/ u8 maybebuntOn2Strikes;
    /*0x1BD4*/ u8 ballOnMoundInd;
    /*0x1BD5*/ u8 throwHasLastedEstimatedNOfFrames;
    /*0x1BD6*/ u8 framesOnGroundUntilPickedUp;
    /*0x1BD7*/ u8 numberOfThrowsDuringPlay;
    /*0x1BD8*/ u8 numFieldersWhoHandledBallDuringPlay;
    /*0x1BD9*/ u8 numThrowsDuringPlay;
    /*0x1BDA*/ u8 bobbleLocation_1fair_2foul;
    /*0x1BDB*/ u8 _1BDB;
    /*0x1BDC*/ u8 homeRunInd;
    /*0x1BDD*/ s8 ballZoneWhenCaught;
    /*0x1BDE*/ u8 ballStoppingCode1ReallySlow2Stopped;
    /*0x1BDF*/ u8 _1BDF;
    /*0x1BE0*/ u8 throwTimeEstimatesCompleteInd;
    /*0x1BE1*/ u8 looseBall_codeForHowLongUntilSomeoneWillGetIt; // unsure
    /*0x1BE2*/ u8 ballZoneFromHomeAtStartOfThrow;
    /*0x1BE3*/ u8 looseBall_5FrameCountdown;
    /*0x1BE4*/ u8 ballIsRollingIndicator;
    /*0x1BE5*/ u8 inAirOrBefore2ndBounceOrLowBallEnergy;
    /*0x1BE6*/ u8 hardHitIndicator;
    /*0x1BE7*/ u8 currentStarSwing;
    /*0x1BE8*/ u8 currentStarSwing2;
    /*0x1BE9*/ u8 directionOfBananaHit;
    /*0x1BEA*/ u8 knockoutProcessedFlag;
    /*0x1BEB*/ u8 warioWaluGarlicIsActive;
    /*0x1BEC*/ u8 warioWaluStarHitDirection;
    /*0x1BED*/ u8 autoFielderAvoidDropSpotForPeachesStarHit;
    /*0x1BEE*/ u8 bODQualifyingHitInd;
    /*0x1BEF*/ u8 fielderActionOccuring;
    /*0x1BF0*/ u8 catchAnimationTotalFrames;
    /*0x1BF1*/ u8 someCollisionInd;
    /*0x1BF2*/ u8 hitNoteBlockInd;
    /*0x1BF3*/ u8 pauseBallMovementWhenInPlant;
    /*0x1BF4*/ u8 ballCughtByPlantInd;
    /*0x1BF5*/ u8 frameCountdownAfterLeavingPlant;
} InMemBallType; // size: 0x1BF8

typedef enum {
    /* 0x0 */ PITCHER_ACTION_STATE_NONE,
    /* 0x0 */ PITCHER_ACTION_STATE_TRANSITION = PITCHER_ACTION_STATE_NONE,
    /* 0x1 */ PITCHER_ACTION_STATE_PRE_PITCH,
    /* 0x2 */ PITCHER_ACTION_STATE_WINDUP,
    /* 0x3 */ PITCHER_ACTION_STATE_IN_AIR,
    /* 0x4 */ PITCHER_ACTION_STATE_NO_CONTACT,
    /* 0x5 */ PITCHER_ACTION_STATE_HIT,
    /* 0x6 */ PITCHER_ACTION_STATE_POST_HIT,
    /* 0x7 */ PITCHER_ACTION_STATE_HIT_BY_PITCH,
} PITCHER_ACTION_STATE;

typedef struct _InMemPitcherType {
    /*0x000*/ VecXYZ ballCurrentPosition;
    /*0x00C*/ VecXYZ ballLastPosition;
    /*0x018*/ VecXYZ ballVelocity;
    /*0x024*/ f32 pitchStartingPosition_AIMaxCurve; // unsure
    /*0x028*/ f32 eggBallBounceYHeight;             // unsure
    /*0x02C*/ f32 frontOfPlateZ;                    // unsure
    /*0x030*/ VecXYZ _30;
    /*0x03C*/ f32 _3C[6];
    /*0x054*/ VecXZ estimatedEndingPos;
    /*0x05C*/ f32 pitchCurveVeloV1;
    /*0x060*/ f32 _60;
    /*0x064*/ f32 pitchCurveVeloV2;
    /*0x068*/ f32 _68;
    /*0x06C*/ VecXZ pitcherCoord;
    /*0x074*/ VecXZ centerOfStrikeZone;
    /*0x07C*/ f32 strikeZoneLeft;
    /*0x080*/ f32 strikeZoneRight;
    union {
        struct {
    /*0x084*/ f32 beginningOfStrikeCheckZ; // 1.05
    /*0x088*/ f32 endingOfStrikeCheckZ;    // 0.5
        };
    /*0x084*/ f32 strikeCheckZ[2];
    };
    /*0x08C*/ VecXZ pitcher;
    /*0x094*/ VecXYZ pitchRelease;
    /*0x0A0*/ f32 pitchLinearInterpolateX;
    /*0x0A4*/ f32 pitchLinearInterpolateY;
    /*0x0A8*/ f32 frontOfPlateZ2;
    /*0x0AC*/ f32 pitchSpeedScaler;
    /*0x0B0*/ f32 pitchZ_whenAirResistanceStarts;
    /*0x0B4*/ f32 airResistance_veloAdj;
    /*0x0B8*/ f32 moundZ; // 18.44
    /*0x0BC*/ f32 decelerationFactor;
    /*0x0C0*/ f32 verticalOffsetParabolaMidpoint;
    /*0x0C4*/ f32 verticalGlobalParabolicVelo;
    /*0x0C8*/ f32 pitchY_parabolicAdjustment;
    /*0x0CC*/ f32 horizontalOffsetParabolaMidpoint;
    /*0x0D0*/ f32 horizontalGlobalParabolicVelo;
    /*0x0D4*/ f32 pitchX_parabolicAdjustment;
    /*0x0D8*/ f32 pitchXPosition;  // unsure
    /*0x0DC*/ f32 pitchXPosition2; // unsure
    /*0x0E0*/ f32 pitchChargeUp;
    /*0x0E4*/ f32 pitchChargeUpAnimationProportion; // unsure
    /*0x0E8*/ VecXYZ starPitchPositionAdjustment;
    /*0x0F4*/ VecXYZ _F4;
    /*0x100*/ f32 bulletPitchLoopAngleRadians;
    /*0x104*/ f32 _104;
    /*0x108*/ f32 eggBallBounceZLoc;
    /*0x10C*/ f32 _10C[3];
    /*0x118*/ s16 rosterID;
    /*0x11A*/ E(s16, CHAR_ID) charID;
    /*0x11C*/ s16 scoutFlagRelated;
    /*0x11E*/ s16 pitchTotalTimeCounter;
    /*0x120*/ s16 currentStateFrameCounter;
    /*0x122*/ s16 frameWhenUnhittable;
    /*0x124*/ s16 _122;
    /*0x126*/ s16 windupCountdownUntilBallReleased;
    /*0x128*/ s16 pitchWindUpCountDown;
    /*0x12A*/ s16 curvePitchWindupFrames;
    /*0x12C*/ s16 _12C;
    /*0x12E*/ s16 pickOffLoc; // 4noThrow/5Steal;
    /*0x130*/ s16 framesSinceAtBatEnded;
    /*0x132*/ s16 framesUntilBallReachesBatterZ;
    /*0x134*/ s16 framesUntilPitchGetsToBatter;
    /*0x136*/ s16 unknownFrameCounter;
    /*0x138*/ s16 framesSinceFirstEggBounce;
    /*0x13A*/ s16 ballBouncePeakZ;
    /*0x13C*/ s16 warioWaluStarHasPlayedSound;
    /*0x13E*/ E(u8, PITCHER_ACTION_STATE) pitcherActionState;
    /*0x13F*/ u8 AIInd; // unsure
    /*0x140*/ u8 aiLevel;
    /*0x141*/ u8 handedness;
    /*0x142*/ u8 curveBallSpeed;
    /*0x143*/ u8 fastBallSpeed;
    /*0x144*/ u8 cursedBallStat;
    /*0x145*/ u8 curveControlStat;
    /*0x146*/ u8 curveStat;
    /*0x147*/ u8 captainStarPitch;
    /*0x148*/ u8 nonCaptainStarPitch;
    /*0x149*/ E(u8, CHARACTER_CLASS) charClass;
    /*0x14A*/ u8 pitchSpeed;
    /*0x14B*/ u8 calced_cursedBall;
    /*0x14C*/ u8 calced_curveControl;
    /*0x14D*/ u8 calced_curve;
    /*0x14E*/ u8 strikeOutOrWalk;
    /*0x14F*/ u8 strikeZoneProcessNumber;
    /*0x150*/ u8 specialPitchTypeCode;
    /*0x151*/ u8 frameBallCanStartBeingControlled; // unsure
    /*0x152*/ u8 pitchInAirInd;
    /*0x153*/ u8 cancelParabolicAdjustmentInd;
    /*0x154*/ u8 pitchDidntResultInLiveBallInd;
    /*0x155*/ u8 framesUntilUnhittable;
    /*0x156*/ u8 calledStrikeInd;
    /*0x157*/ u8 strikeInd;
    /*0x158*/ u8 miniGameRelated;
    /*0x159*/ u8 nPitchesThisAB;
    /*0x15A*/ u8 nPickoffAttempts;
    /*0x15B*/ u8 _15B;
    /*0x15C*/ u8 _15C;
    /*0x15D*/ u8 _15D;
    /*0x15E*/ u8 pitchDeliveryAnimationPlaying;
    /*0x15F*/ u8 ChargePitchType;
    /*0x160*/ u8 framesAHeldForChargePitches;
    /*0x161*/ u8 TypeOfPitch;
    /*0x162*/ u8 ballHaloTrainInd_unused;
    /*0x163*/ u8 overChargeInd;
    /*0x164*/ u8 starPitchInd;
    /*0x165*/ u8 starPitchType;
    /*0x166*/ u8 warioWaluStarAnimationStage;
    /*0x167*/ u8 warioWaluStarPitchRightLeft;
    /*0x168*/ u8 peachDaisyStarAnimationOn;
    /*0x169*/ u8 peachDaisyAnimationHappened;
    /*0x16A*/ u8 anyCurveInput;
    /*0x16B*/ u8 bulletPitchStageCode;
    /*0x16C*/ u8 bulletPitchFrameCounter;
    /*0x16D*/ u8 bulletPitchLoopFrames;
    /*0x16E*/ u8 bulletPitchLoopStartingFrame;
    /*0x16F*/ u8 _16F;
    /*0x170*/ u8 _170;
    /*0x171*/ u8 eggBallBounceNumber;
    /*0x172*/ u8 pitcherOffCenter;
    /*0x173*/ u8 playStartOfGameAnimation; // unsure
    /*0x174*/ u8 nonCaptainStarPitchTriggeredType;
    /*0x175*/ u8 walkedInRunInd;
    /*0x176*/ u8 unused_pitcherIsFielder; // unsure
} InMemPitcherType;                       // size: 0x178

extern InMemPitcherType g_Pitcher;
extern InMemBallType g_Ball;
extern InMemRunnerType g_Runners[4];
extern InMemBatterType g_Batter;

extern VecXYZ maybeInitialBatPos;
extern f32 charSizeMultipliers[NUM_CHOOSABLE_CHARACTERS][2];

#define FRAME_COUNT_HIT_WINDOW 15

// 0 is slap, 1 is charge
extern s16 hittableFrameInd[2][FRAME_COUNT_HIT_WINDOW];
/*
= {
    { // slap
        false, false, true, true, // frames 0-3
        true, true, true, true,   // frames 4-7
        true, true, true, false,  // frames 8-11
        false, false, false,      // frames 12-14
    },
    { // charge/star
        false, false, false, true, // frames 0-3
        true, true, true, true,    // frames 4-7
        true, true, false, false,  // frames 8-11
        false, false, false,       // frames 12-14
    },
};
*/

// indexed by trimmed bat
typedef struct _BatNearFarReach {
    f32 near, far;
} BatNearFarReach;

extern BatNearFarReach batContactRange[2];
/*
= {
    // full-length bat
    { -0.85f, 0.15f },
    // trimmed bat
    { -0.35f, 0.35f },
}
*/

typedef struct _HitFloats {
    /*0x00*/ f32 minStarHitVelo;
    /*0x04*/ f32 DKStarAngleDelta;
    /*0x08*/ f32 DKStarHangtimePercentStart;
    /*0x0C*/ f32 DKStarHangtimePercentEnd;
    /*0x10*/ f32 eggVeloMaintainedOnBounce;
    /*0x14*/ f32 bulletStarEnergyMultiplier;
    /*0x18*/ f32 garlicSpreadLower;
    /*0x1C*/ f32 garlicSpreadUpper;
    /*0x20*/ f32 overChargeLerpBtwnSlapAndChargePower;
    /*0x24*/ f32 regularBoxSpeedMult;
    /*0x28*/ f32 centeringBoxSpeedMult;
    /*0x2C*/ f32 moonshotMult;
} HitFloats;

extern HitFloats g_hitFloats;
/*
 = {
    0.05f,  // minStarHitVelo
    0.008f, // DKStarAngleDelta
    0.25f,  // DKStarHangtimePercentStart
    0.95f,  // DKStarHangtimePercentEnd
    0.8f,   // eggVeloMaintainedOnBounce
    4.f,    // bulletStarEnergyMultiplier
    0.2f,   // garlicSpreadLower
    0.3f,   // garlicSpreadUpper
    0.5f,   // overChargeLerpBtwnSlapAndChargePower
    1.f,    // regularBoxSpeedMult
    3.f,    // centeringBoxSpeedMult
    1.5f    // moonshotMult
};
*/

typedef struct _HitShorts {
    /*0x00*/ s16 frameChargeDownEnds;
    /*0x02*/ s16 framesUntilChargeIsEnabled;
    /*0x04*/ s16 _04;
    /*0x06*/ s16 framesOnGroundBeforeCheckingMinStarVelo;
    /*0x08*/ s16 fireballStunFrames;
    /*0x0A*/ s16 unused_alternateFireballStunFrames;
    /*0x0C*/ s16 NEggBounces;
    /*0x0E*/ s16 _0C;
    /*0x10*/ s16 framesBeforeGroundWhenGarlicSplits;
    /*0x12*/ s16 invisibleBallStartFrame[2]; // star swings 11 and 12
    /*0x16*/ s16 invisibleBallEndFrame[2];
    /*0x1A*/ s16 regularHitGamePause;
    /*0x1C*/ s16 captainStarHitGamePause;
    /*0x1E*/ s16 moonshotGamePause;
} HitShorts;

extern HitShorts g_hitShorts;
/*
= {
    180, // frameChargeDownEnds
    12,  // framesUntilChargeIsEnabled
    6,   // _04
    3,   // framesOnGroundBeforeCheckingMinStarVelo
    90,  // fireballStunFrames
    60,  // unused_alternateFireballStunFrames
    2,   // NEggBounces
    30,  // _0C
    120, // framesBeforeGroundWhenGarlicSplits
    {1, 1},     // invisibleBallStartFrame
    {160, 160}, // invisibleBallEndFrame
    1,   // regularHitGamePause
    50,  // captainStarHitGamePause
    50   // moonshotGamePause
};
*/

typedef struct _GameControlOptions {
    /*0x000*/ bool autoRunning;
    /*0x001*/ bool autoFielding;
    /*0x002*/ bool dropSpot;
    /*0x003*/ bool _3;
    /*0x004*/ bool easyBatting;
    /*0x005*/ bool _5;
    /*0x006*/ bool _6;
} GameControlOptions; // size: 0x7

// Per-team options read from 0x7, two bytes ahead of controlOptions.
typedef struct _GameTeamOptions {
    /*0x000*/ u8 _0;
    /*0x001*/ u8 _1;
    /*0x002*/ u8 _2[5];
} GameTeamOptions; // size: 0x7

typedef struct _GameInitOptions {
    /*0x000*/ u8 inningSetting;
    /*0x001*/ u8 _1;
    /*0x002*/ u8 _2;
    /*0x003*/ u8 _3;
    /*0x004*/ u8 starSkillsSetting;
    /*0x005*/ u8 runsNeededForMercy;
    /*0x006*/ u8 _6;
    union {
        struct {
            /*0x007*/ u8 _7;
            /*0x008*/ u8 _8;
            /*0x009*/ GameControlOptions controlOptions[4];
        };
        /*0x007*/ GameTeamOptions teamOptions[4]; // per team, from 0x7
    };
    /*0x025*/ u8 _25;
    /*0x026*/ u8 _26;
    /*0x027*/ u8 _27;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 _29;
    /*0x02A*/ s16 _2A;
    /*0x02C*/ s16 _2C;
    /*0x02E*/ s16 _2E;
    /*0x030*/ s16 _30;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
    /*0x034*/ u8 _34;
    /*0x035*/ u8 _35;
    /*0x036*/ u8 _36;
    /*0x037*/ u8 _37;
    /*0x038*/ u8 _38;
    /*0x039*/ u8 _39;
    /*0x03A*/ u8 _3A;
    /*0x03B*/ u8 _3B;
    /*0x03C*/ u8 _3C;
    /*0x03D*/ u8 _3D;
    /*0x03E*/ u8 _3E;
    /*0x03F*/ u8 _3F;
    /*0x040*/ u8 _40;
    /*0x041*/ u8 _41;
    /*0x042*/ u8 _42;
    /*0x043*/ u8 _43;
    /*0x044*/ u8 _44;
    /*0x045*/ u8 _45;
    /*0x046*/ u8 _46;
    /*0x047*/ u8 _47;
    /*0x048*/ u8 _48;
    /*0x049*/ u8 _49;
    /*0x04A*/ u8 _4A;
    /*0x04B*/ u8 _4B;
    /*0x04C*/ u8 _4C;
    /*0x04D*/ u8 _4D;
    /*0x04E*/ u8 _4E;
    /*0x04F*/ u8 _4F;
    /*0x050*/ u8 _50;
    /*0x051*/ u8 _51;
    /*0x052*/ u8 _52;
    /*0x053*/ u8 _53;
    /*0x054*/ u8 _54;
    /*0x055*/ u8 _55;
    /*0x056*/ u8 _56;
    /*0x057*/ u8 _57;
    /*0x058*/ u8 _58;
    /*0x059*/ u8 _59;
    /*0x05A*/ u8 _5A;
    /*0x05B*/ u8 _5B;
    /*0x05C*/ u8 _5C;
    /*0x05D*/ u8 _5D;
    /*0x05E*/ u8 _5E;
    /*0x05F*/ u8 _5F;
} GameInitOptions; // size: 0x60

extern GameInitOptions gameInitOptions;

typedef enum {
    INPUT_BUTTON_LEFT = PAD_BUTTON_LEFT,
    INPUT_BUTTON_RIGHT = PAD_BUTTON_RIGHT,
    INPUT_BUTTON_DOWN = PAD_BUTTON_DOWN,
    INPUT_BUTTON_UP = PAD_BUTTON_UP,
    INPUT_TRIGGER_Z = PAD_TRIGGER_Z,
    INPUT_TRIGGER_R = PAD_TRIGGER_R,
    INPUT_TRIGGER_L = PAD_TRIGGER_L,
    INPUT_BUTTON_A = PAD_BUTTON_A,
    INPUT_BUTTON_B = PAD_BUTTON_B,
    INPUT_BUTTON_X = PAD_BUTTON_X,
    INPUT_BUTTON_Y = PAD_BUTTON_Y,
    INPUT_BUTTON_MENU = PAD_BUTTON_MENU,
    INPUT_BUTTON_START = PAD_BUTTON_START,
} INPUT_BUTTON;

typedef struct _InputStruct {
    /*0x00*/ sAng controlStickAngle;
    /*0x02*/ s16 controlStickMagnitude;
    /*0x04*/ E(u16, INPUT_BUTTON) buttonInput;
    /*0x06*/ E(u16, INPUT_BUTTON) newButtonInput; // pressed this frame
    /*0x08*/ E(u16, INPUT_BUTTON) _08; // repeat
    /*0x0A*/ s8 right_left;
    /*0x0B*/ s8 up_down;
    /*0x0C*/ u8 rightTriggerDistance;
    /*0x0D*/ u8 leftTriggerDistance;
    /*0x0E*/ u8 _0E;
    /*0x0F*/ u8 _0F; // padding
} InputStruct;        // size: 0x10

typedef enum _PRACTICE_TYPE {
    PRACTICE_TYPE_PITCHING,
    PRACTICE_TYPE_BATTING,
    PRACTICE_TYPE_FIELDING,
    PRACTICE_TYPE_BASERUNNING,
    PRACTICE_TYPE_FREEPLAY
} PRACTICE_TYPE;

typedef enum _PRACTICE_STATE {
    PRACTICE_STATE_0,
    PRACTICE_STATE_1,
    PRACTICE_STATE_2,
    PRACTICE_STATE_3,
    PRACTICE_STATE_4,
    PRACTICE_STATE_5,
    PRACTICE_STATE_6,
    PRACTICE_STATE_7,
    PRACTICE_STATE_8
    /*
        0_switchToTopMenu4/switchToSubMenu+loadfield,goTo1/newAB?=0,
        1_/checkSomething,delay,goTo2=1,
        2_changeScene,goTo3/subMenuControl=2,
        3_delay30Frames,goTo4/switchToField,goTo4=3,
        4_mainMenuControl/loadPracticeOnField=4,
        5_checkSomething,goTo6/returnToTopMenu,goTo6=5,
        6_setPracticeConsts,goTo0/returnToTopMenu2,goTo7=6,
        7_exitToMenuQuestion/returnToTopMenu3,goTo0=7,
        8_exitToMainMenu=8
    */
} PRACTICE_STATE;

typedef enum _TUTORIAL_STATE {
    TUTORIAL_STATE_0,
    TUTORIAL_STATE_1,
    TUTORIAL_STATE_2,
    TUTORIAL_STATE_3,
    /*
        menu/na=0,
        givingInstruction=1,
        transitionToPlayerControl=2,
        playerHasControl=3
    */
} TUTORIAL_STATE;

typedef struct _PracticeStruct {
    /*0x000*/ InputStruct inputs[2];
    /*0x020*/ s16* commandList; // unsure
    /*0x024*/ int homeAway;
    artificial_padding(0x24, 0x140, int);
    /*0x140*/ u16 totalFrames;
    /*0x142*/ u16 framesInCurrTransitionState;
    /*0x144*/ u16 framesSincePracticeMenuDefaultTransition;
    /*0x146*/ u16 practiceMenu_framesOnCurrMenuScreen;
    /*0x148*/ u16 frames_sinceMovedToFromMenu;
    /*0x14A*/ frame_t _14A;
    /*0x14C*/ frame_t frames_sinceTimeCalled;
    /*0x14E*/ frame_t frames_onPauseScreen;
    /*0x150*/ frame_t frames_onPauseScreen2; // used For Allowing Cursor To Move
    /*0x152*/ frame_t _152;                  // count To 60 then Set Hit Vars For Fielding Practice
    /*0x154*/ frame_t _154;
    /*0x156*/ frame_t _156;
    /*0x158*/ frame_t _158;
    /*0x15A*/ frame_t someCharID1;
    /*0x15C*/ frame_t someCharID2;
    /*0x15E*/ frame_t someCharID3;
    /*0x160*/ frame_t someCharID4;
    /*0x162*/ frame_t framesOnAllInstructions; // unsure
    /*0x164*/ frame_t _164;
    /*0x166*/ frame_t framesOnCurrInstruction;
    /*0x168*/ frame_t laukituTextChannelIndex;
    /*0x16A*/ frame_t lakituTextIndex;
    /*0x16C*/ frame_t lakituTextIndex_stored;
    /*0x16E*/ frame_t diagramTextChannelIndex;
    /*0x170*/ frame_t diagramTitleTextIndex;
    /*0x172*/ frame_t diagramTitleTextIndex_stored;
    /*0x174*/ frame_t cpuCommandDuration;
    /*0x176*/ frame_t maybeInputResetCountdown;
    union {
        struct {
            /*0x178*/ frame_t maybePreviousInput;
            /*0x17A*/ frame_t _17A;
            /*0x17C*/ frame_t cpu_inputDuration;
            /*0x17E*/ frame_t _17E;
        };
        struct {
            /*0x178*/ u16 cpuInput[2];        // per team
            /*0x17C*/ s16 cpuInputDuration[2]; // per team
        };
    };
    /*0x180*/ frame_t practice_hitHorizontalPower;
    /*0x182*/ frame_t practice_hitVerticalAngle;
    /*0x184*/ frame_t practice_hitHorizontalAngle;
    /*0x186*/ frame_t _186;
    /*0x188*/ frame_t _188;
    /*0x18A*/ s16 maybeCommandData[4]; // unsure
    /*0x192*/ u8 _192;
    /*0x193*/ E(u8, PRACTICE_TYPE) practiceType_2;
    /*0x194*/ u8 practiceLevel;
    /*0x195*/ E(u8, PRACTICE_STATE) practiceState;
    /*0x196*/ E(u8, TUTORIAL_STATE) tutorialState;
    /*0x197*/ u8 _197;
    /*0x198*/ E(u8, PRACTICE_TYPE) practiceType_1;
    /*0x199*/ E(u8, PRACTICE_TYPE) practiceType;
    /*0x19A*/ u8 subMenuCursor;
    artificial_padding(0x19a, 0x19c, u8);
    /*0x19C*/ u8 _19C;
    /*0x19D*/ u8 _19D;
    /*0x19E*/ u8 pauseMenuLoading; // unsure
    /*0x19F*/ u8 _19F;
    artificial_padding(0x19f, 0x1a1, u8);
    /*0x1A1*/ u8 aIEnabled;
    /*0x1A2*/ u8 practiceBatterHandedness; // unsure
    /*0x1A3*/ u8 freePracticeInd_writeOnly;
    /*0x1A4*/ u8 _1A4;
    /*0x1A5*/ u8 _1A5;
    /*0x1A6*/ u8 _1A6;
    /*0x1A7*/ u8 _1A7;
    /*0x1A8*/ u8 _1A8;
    /*0x1A9*/ u8 _1A9;
    /*0x1AA*/ u8 transitioningIndicator; // unsure
    /*0x1AB*/ u8 _1AB[4];
    /*0x1AF*/ u8 returnToPracticeMenuState;
    /*0x1B0*/ u8 _1B0;
    /*0x1B1*/ u8 _1B1;
    /*0x1B2*/ u8 _1B2[4][4];
    /*0x1C2*/ s8 instructionNumber;
    /*0x1C3*/ u8 readyToMoveToNextInstruction; // unsure
    /*0x1C4*/ u8 practice_runner_countInputForMashing;
    /*0x1C5*/ u8 practice_fielding_enableSprinting;
    /*0x1C6*/ u8 _1C6;
    /*0x1C7*/ u8 _1C7;
    /*0x1C8*/ u8 guidedPracticeCompletionRelated;
    /*0x1C9*/ u8 guidedPracticeCompletionRelated2;
    /*0x1CA*/ u8 guidedPracticeCounter;
    /*0x1CB*/ u8 _1CB;
    /*0x1CC*/ u8 currentMessageDoneTyping;
    /*0x1CD*/ u8 commandIndex;
    /*0x1CE*/ u8 allInstructionsComplete;
    /*0x1CF*/ u8 instructionComplete_readyToAdvance;
    /*0x1D0*/ u8 allowPlayToEndIndicator;
    /*0x1D1*/ u8 maybeControlFlag1;
    /*0x1D2*/ u8 textRelatedIndicator;
    /*0x1D3*/ u8 maybeControlFlag2;
    /*0x1D4*/ u8 loadingGuidedPractice; // unsure
    /*0x1D5*/ u8 _1D5;
    /*0x1D6*/ u8 practiceLevel_2;
    /*0x1D7*/ u8 _1D7;
    /*0x1D8*/ u8 _1D8;
    /*0x1D9*/ u8 _1D9;
    /*0x1DA*/ u8 _1DA;
    /*0x1DB*/ u8 _1DB;
    /*0x1DC*/ u8 _1DC;
    /*0x1DD*/ u8 _1DD;
    /*0x1DE*/ u8 _1DE;
    /*0x1DF*/ u8 _1DF;
    /*0x1E0*/ u8 _1E0;
    /*0x1E1*/ u8 hitVariablesSetIndicator;
    /*0x1E2*/ u8 _1E2;
    /*0x1E3*/ u8 aiBuntIndicator; // unsure
    /*0x1E4*/ u8 _1E4;
    /*0x1E5*/ u8 _1E5;
    /*0x1E6*/ u8 _1E6;
    /*0x1E7*/ u8 _1E7;
    /*0x1E8*/ u8 _1E8;
    /*0x1E9*/ u8 _1E9;
    /*0x1EA*/ u8 _1EA;
    /*0x1EB*/ u8 _1EB;
    /*0x1EC*/ u8 _1EC;
    /*0x1ED*/ u8 _1ED;
    /*0x1EE*/ u8 _1EE;
    /*0x1EF*/ u8 rosterID; // unsure
} PracticeStruct;          // size: 0x1f0

extern PracticeStruct g_Practice;

#define ACTIVE_TUTORIAL() (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE && g_Practice.instructionNumber >= 0)

extern u8 buntPower[5][2];

extern VecXYZ s_ballCurveData[2];
/*
 =
{
    {
        0.5f, 0.001f, 0.003f
    },
    {
        0.25f, 0.006f, 0.008f
    }
}
*/

extern const f32 contactQual; // = 100.f;

#define ANG4K_DEG(v) (s16)((v) * (360.f / 4096.f))
#define ANG4K_RAD(v) (s16)((v) * ((2.f * PI) / 4096.f))

typedef enum _FIELDING_ABILITY {
    FIELDING_ABILITY_WALL_SPLAT,
    FIELDING_ABILITY_WALL_JUMP,
    FIELDING_ABILITY_WALL_CLAMBER,
    FIELDING_ABILITY_SLIDING_CATCH,
    FIELDING_ABILITY_LASER,
    FIELDING_ABILITY_QUICK_THROW,
    FIELDING_ABILITY_SUPER_JUMP,
    FIELDING_ABILITY_MAGICAL_CATCH,
    FIELDING_ABILITY_TONGUE_CATCH,
    FIELDING_ABILITY_SUCTION,
    FIELDING_ABILITY_SUPER_CATCH,
    FIELDING_ABILITY_BALL_DASH,
    FIELDING_ABILITY_BODY_CHECK,
    FIELDING_ABILITY_SUPER_CURVE,
} FIELDING_ABILITY;

typedef enum _GAME_STATUS {
    /* 0x00 */ GAME_STATUS_DEFAULT,
    /* 0x01 */ GAME_STATUS_AT_BAT,
    /* 0x02 */ GAME_STATUS_LIVE_BALL,
    /* 0x03 */ GAME_STATUS_INNING_TRANSITION,
    /* 0x04 */ GAME_STATUS_LOAD_GAME,
    /* 0x05 */ GAME_STATUS_GAME_START_MOVIE,
    /* 0x06 */ GAME_STATUS_TRANSITION_TO_MINIGAME_START,
    /* 0x07 */ GAME_STATUS_TRANSITION_PREPARE_NEXT_PLAY,
    /* 0x08 */ GAME_STATUS_TRANSITION,
    /* 0x09 */ GAME_STATUS_END_OF_GAME, // unsure
    /* 0x0A */ GAME_STATUS_0xA,
    /* 0x0B */ GAME_STATUS_PAUSED,
    /* 0x0C */ GAME_STATUS_0xC,
    /* 0x0D */ GAME_STATUS_HOW_TO_PLAY_SCREEN,
    /* 0x0E */ GAME_STATUS_MVP_END_GAME,
    /* 0x0F */ GAME_STATUS_TRANSITION_MINIGAME_POSTGAME,
    /* 0x10 */ GAME_STATUS_0x10,
    /* 0x11 */ GAME_STATUS_0x11,
    /* 0x12 */ GAME_STATUS_0x12,
    /* 0x13 */ GAME_STATUS_HOMERUN_END,
    /* 0x14 */ GAME_STATUS_HOMERUN_LAP,
    /* 0x15 */ GAME_STATUS_BATTER_CELEBRATION, // post replay
    /* 0x16 */ GAME_STATUS_STAR_CHANCE_VS,
    /* 0x17 */ GAME_STATUS_CHAMPIONSHIP,
    /* 0x18 */ GAME_STATUS_0x18,
    /* 0x19 */ GAME_STATUS_MINIGAME_NEW_ROUND,             // unsure
    /* 0x1A */ GAME_STATUS_TRANSITION_MINIGAME_TO_BATTING, // unsure
    /* 0x1B */ GAME_STATUS_0x1B,
    /* 0x1C */ GAME_STATUS_MINIGAME_SELECT,
    /* 0x1D */ GAME_STATUS_TOY_STADIUM_LOAD,
    /* 0x1E */ GAME_STATUS_TOY_STADIUM_CHARACTER_SELECT,
    /* 0x1F */ GAME_STATUS_0x1F,
    /* 0x20 */ GAME_STATUS_0x20,
    /* 0x21 */ GAME_STATUS_MINIGAME_READY,
    /* 0x22 */ GAME_STATUS_MINIGAME_POST_MENU,
    /* 0x23 */ GAME_STATUS_0x23,
    /* 0x24 */ GAME_STATUS_0x24,
    /* 0x25 */ GAME_STATUS_0x25,
    /* 0x26 */ GAME_STATUS_0x26,
    /* 0x27 */ GAME_STATUS_0x27,
} GAME_STATUS;

typedef enum _SCENE_ID {
    /* 0 */ SCENE_ID_0,
    /* 1 */ SCENE_ID_AT_BAT,
    /* 2 */ SCENE_ID_LIVE_BALL,
    /* 3 */ SCENE_ID_REPLAY_AT_BAT,
    /* 4 */ SCENE_ID_REPLAY_LIVE_BALL,
} SCENE_ID;

typedef enum _SECONDARY_GAME_MODE {
    /* 0x00 */ SECONDARY_GAME_MODE_NONE, // also exhibition
    /* 0x01 */ SECONDARY_GAME_MODE_TOY_FIELD,
    /* 0x02 */ SECONDARY_GAME_MODE_MINI_GAME_MENU,
    /* 0x03 */ SECONDARY_GAME_MODE_BOBOMB_DERBY,
    /* 0x04 */ SECONDARY_GAME_MODE_WALLBALL,
    /* 0x05 */ SECONDARY_GAME_MODE_BARREL_BATTER,
    /* 0x06 */ SECONDARY_GAME_MODE_CHAINCHOMP_SPRINT,
    /* 0x07 */ SECONDARY_GAME_MODE_PIRANHA_PANIC,
    /* 0x08 */ SECONDARY_GAME_MODE_STAR_DASH,
    /* 0x09 */ SECONDARY_GAME_MODE_0x9,
    /* 0x0A */ SECONDARY_GAME_MODE_PRACTICE_MENU,
    /* 0x0B */ SECONDARY_GAME_MODE_PRACTICE_PITCHING,
    /* 0x0C */ SECONDARY_GAME_MODE_PRACTICE_BATTING,
    /* 0x0D */ SECONDARY_GAME_MODE_PRACTICE_FIELDING,
    /* 0x0E */ SECONDARY_GAME_MODE_PRACTICE_BASERUNNING,
    /* 0x0F */ SECONDARY_GAME_MODE_FREE_BAT_AND_RUNNING,
    /* 0x10 */ SECONDARY_GAME_MODE_FREE_FIELDING,
    /* 0x11 */ SECONDARY_GAME_MODE_RETURN_TO_MENU,
    /* 0x12 */ SECONDARY_GAME_MODE_LOAD_PRACTICE_SCREEN,
} SECONDARY_GAME_MODE;

typedef enum _TRANSITION_CALCULATION_TYPE {
    TRANSITION_CALCULATION_TYPE_0,
    TRANSITION_CALCULATION_TYPE_1,
    TRANSITION_CALCULATION_TYPE_2,
    TRANSITION_CALCULATION_TYPE_3,
    TRANSITION_CALCULATION_TYPE_4,
    TRANSITION_CALCULATION_TYPE_5,
    TRANSITION_CALCULATION_TYPE_6,
    TRANSITION_CALCULATION_TYPE_7,
    TRANSITION_CALCULATION_TYPE_8,
    TRANSITION_CALCULATION_TYPE_9,
    TRANSITION_CALCULATION_TYPE_10,
    TRANSITION_CALCULATION_TYPE_11,
} TRANSITION_CALCULATION_TYPE;

typedef enum _WIN_TYPE {
    WIN_TYPE_0,
    WIN_TYPE_1,
    WIN_TYPE_2,
    WIN_TYPE_3,
    WIN_TYPE_4,
    WIN_TYPE_5,
    WIN_TYPE_6,
} WIN_TYPE;

typedef struct _LogoInfoStruct {
    int ID;
    int variationID;
    int captain;  // unsure
} LogoInfoStruct; // size: 0xC

typedef struct _GameControlsStruct {
    /*0x000*/ int homeTeamInd;
    /*0x004*/ int teamBatting;
    /*0x008*/ int teamFielding;
    /*0x00C*/ int homeTeamBattingInd_fieldingTeam;
    /*0x010*/ int awayTeamBattingInd_battingTeam;
    /*0x014*/ int AIDifficulty0Special3Weak[2];
    /*0x01C*/ int _1C;
    /*0x020*/ int _20;
    /*0x024*/ LogoInfoStruct logo[2];
    /*0x03C*/ int battingOrderAndPositionMapping[2][10][2]; // first Pair Is Pitcher
    /*0x0DC*/ int currentBatterPerTeam[2];
    /*0x0E4*/ u32 runnerAIInd[2];
    /*0x0EC*/ u32 teams[2]; // vague name, unsure
    /*0x0F4*/ s32 Team_CaptainRosterLoc[2];
    /*0x0FC*/ u16 FrameCountOfCurrentPitch;
    /*0x0FE*/ u16 FrameCountOfCurrentAtBat_Copy;
    /*0x100*/ s16 CountdownUntilFade;
    /*0x102*/ s16 _102;
    /*0x104*/ s16 framePlayEnd;
    /*0x106*/ s16 _106;
    /*0x108*/ s16 _108;
    /*0x10A*/ s16 bOD_framesInLiveBallScene;
    /*0x10C*/ s16 frameCountdownAtBeginningOfAtBatLockout;
    /*0x10E*/ u16 scoreBook_teamDisplayed;
    /*0x110*/ u16 scoreBook_batter_pitcherStatsDisplayed;
    /*0x112*/ u16 scoreBook_scrollIndex;
    /*0x114*/ s16 _114;
    /*0x116*/ s16 scoreBook_logoFadeDirectionLeft_Right;
    /*0x118*/ s16 _118;
    /*0x11A*/ s16 _11A;
    /*0x11C*/ s16 _11C;
    /*0x11E*/ E(u8, GAME_STATUS) gameStatus;
    /*0x11F*/ E(u8, GAME_STATUS) gameStatus_prev;
    /*0x120*/ E(u8, SCENE_ID) sceneID;
    /*0x121*/ E(u8, SECONDARY_GAME_MODE) secondaryGameMode;
    /*0x122*/ u8 framesOfExitingToMenu;
    /*0x123*/ u8 _123;
    /*0x124*/ u8 _124;
    /*0x125*/ E(u8, TRANSITION_CALCULATION_TYPE) _125;
    /*0x126*/ u8 homeRunWordAnimationCompletedInd;
    /*0x127*/ u8 EventTriggers_EndOfGame;
    /*0x128*/ u8 _128;
    /*0x129*/ u8 EventTriggers_GameHasStarted; // unsure
    /*0x12A*/ u8 playBatterWalkupAnimation;
    /*0x12B*/ u8 pre_PostMiniGameInd;        // unsure
    /*0x12C*/ u8 minigameLastTurnSuccessInd; // unsure
    /*0x12D*/ u8 hudElementLoadingInd;
    /*0x12E*/ u8 hudLoadingRelated; // unsure
    /*0x12F*/ u8 _12F;
    /*0x130*/ E(u8, WIN_TYPE) winType;
    /*0x131*/ u8 _131[2];
    /*0x133*/ u8 _133[2]; // per team, indexed by teamFielding
    /*0x135*/ u8 _135;
    /*0x136*/ u8 _136;
    /*0x137*/ s8 playOverFadeOutStarted;
    /*0x138*/ u8 playOver;
    /*0x139*/ u8 playOverInd;
    /*0x13A*/ u8 walkOffWinInd; // unsure
    /*0x13B*/ u8 gameOverInd;
    /*0x13C*/ u8 scoutFlag_VsScreenInd;
    /*0x13D*/ u8 _13D;
    /*0x13E*/ u8 _13E[2];
    /*0x140*/ u8 _140[2];
    /*0x142*/ u8 teamAIInd[2];
    /*0x144*/ u8 autoFielding[2];
    /*0x146*/ u8 batterHandedness[2];
    /*0x148*/ u8 battingAIInd[2]; // unsure
    /*0x14A*/ u8 TeamStars[2];
    /*0x14C*/ u8 IsStarChance;
    /*0x14D*/ u8 stadiumStarObtained;
    /*0x14E*/ u8 PauseSimulationFrameCount;
    /*0x14F*/ u8 freeFieldingPracticeInd;
    /*0x150*/ frame_t frame_exitMenuShowing;
    /*0x152*/ frame_t frames_memoryCardWriteOnMVP; // unsure
    /*0x154*/ u8 endGameStage;
    /*0x155*/ u8 rosterLoc_skippingCap; // unsure
    /*0x156*/ u8 _156;
    /*0x157*/ u8 _157;
} GameControlsStruct; // size: 0x158

extern GameControlsStruct g_GameLogic;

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

typedef enum _FIELDING_ABILITIES {
    FIELDING_ABILITIES_WALL_SPLAT = 0x1,
    FIELDING_ABILITIES_WALL_JUMP = 0x2,
    FIELDING_ABILITIES_CLAMBER = 0x4,
    FIELDING_ABILITIES_SLIDING_CATCH = 0x8,
    FIELDING_ABILITIES_LASER = 0x10,
    FIELDING_ABILITIES_QUICK_THROW = 0x20,
    FIELDING_ABILITIES_SUPER_JUMP = 0x40,
    FIELDING_ABILITIES_MAGICAL_CATCH = 0x80,
    FIELDING_ABILITIES_TONGUE_CATCH = 0x100,
    FIELDING_ABILITIES_SUCTION = 0x200,
    FIELDING_ABILITIES_SUPER_CATCH = 0x400,
    FIELDING_ABILITIES_BALL_DASH = 0x800,
    FIELDING_ABILITIES_BODY_CHECK = 0x1000,
    FIELDING_ABILITIES_SUPER_CURVE = 0x2000,
    FIELDING_ABILITIES_UNASSIGNED = 0x4000,
    FIELDING_ABILITIES_UNASSIGNED2 = 0x8000,
} FIELDING_ABILITIES;

typedef struct _starMissionTrackingPair {
    /*0x000*/ E(s8, STAR_MISSION_TRACKING) starMissionStatus;
    /*0x001*/ u8 shownOnPauseMenu;
} starMissionTrackingPair;

// This is pack disabled in ghidra.
typedef struct _ChallengeTrackingStruct {
    /*0x000*/ struct ScoutFlagTable* scoutFlagPointer;
    /*0x004*/ E(u8, CHALLENGE_CAPTAIN) challengeCaptain; // Created by retype action
    /*0x005*/ E(s8, CHARACTER_VARIANT_CLASSIFICATION) variantClassification;
    /*0x006*/ s8 scoutFlagsAchieved;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ starMissionTrackingPair inGameMissionTracker[10];
    /*0x01D*/ starMissionTrackingPair saveFileMissionTracker[10];
    /*0x031*/ E(s8, CHALLENGE_RECRUITMENT_CD) _31;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
} ChallengeTrackingStruct; // size: 0x34

typedef struct _ChemistryTable {
    /*0x000*/ u8 Mario;
    /*0x001*/ u8 Luigi;
    /*0x002*/ u8 DK;
    /*0x003*/ u8 Diddy;
    /*0x004*/ u8 Peach;
    /*0x005*/ u8 Daisy;
    /*0x006*/ u8 Yoshi;
    /*0x007*/ u8 BabyMario;
    /*0x008*/ u8 BabyLuigi;
    /*0x009*/ u8 Bowser;
    /*0x00A*/ u8 Wario;
    /*0x00B*/ u8 Waluigi;
    /*0x00C*/ u8 RedKoopa;
    /*0x00D*/ u8 RedToad;
    /*0x00E*/ u8 Boo;
    /*0x00F*/ u8 Toadette;
    /*0x010*/ u8 RedShyGuy;
    /*0x011*/ u8 Birdo;
    /*0x012*/ u8 Monty;
    /*0x013*/ u8 BowserJr;
    /*0x014*/ u8 RedParatroopa;
    /*0x015*/ u8 BluePianta;
    /*0x016*/ u8 RedPianta;
    /*0x017*/ u8 YellowPianta;
    /*0x018*/ u8 BlueNoki;
    /*0x019*/ u8 RedNoki;
    /*0x01A*/ u8 GreenNoki;
    /*0x01B*/ u8 HammerBro;
    /*0x01C*/ u8 Toadsworth;
    /*0x01D*/ u8 BlueToad;
    /*0x01E*/ u8 YellowToad;
    /*0x01F*/ u8 GreenToad;
    /*0x020*/ u8 PurpleToad;
    /*0x021*/ u8 BlueMagikoopa;
    /*0x022*/ u8 RedMagikoopa;
    /*0x023*/ u8 GreenMagikoopa;
    /*0x024*/ u8 YellowMagikoopa;
    /*0x025*/ u8 KingBoo;
    /*0x026*/ u8 Petey;
    /*0x027*/ u8 Dixie;
    /*0x028*/ u8 Goomba;
    /*0x029*/ u8 Paragoomba;
    /*0x02A*/ u8 GreenKoopa;
    /*0x02B*/ u8 GreenParatroopa;
    /*0x02C*/ u8 BlueShyGuy;
    /*0x02D*/ u8 YellowShyGuy;
    /*0x02E*/ u8 GreenShyGuy;
    /*0x02F*/ u8 BlackShyGuy;
    /*0x030*/ u8 GrayDryBones;
    /*0x031*/ u8 GreenDryBones;
    /*0x032*/ u8 RedDryBones;
    /*0x033*/ u8 BlueDryBones;
    /*0x034*/ u8 FireBro;
    /*0x035*/ u8 BoomerangBro;
} ChemistryTable; // size: 0x36

typedef struct _StatTable {
    /*0x000*/ u8 CurveBallSpeed;
    /*0x001*/ u8 FastBallSpeed;
    /*0x002*/ u8 cursedBall;
    /*0x003*/ u8 Curve;
    /*0x004*/ u8 curveControl;
    /*0x005*/ u8 UnusedBytes[27];
    /*0x020*/ E(u32, FIELDING_ABILITIES) FieldingStats;
    /*0x024*/ s16 CharID;
    /*0x026*/ u8 FieldingArm;
    /*0x027*/ u8 BattingStance;
    /*0x028*/ u8 SlapContactSize;
    /*0x029*/ u8 ChargeContactSize;
    /*0x02A*/ u8 SlapHitPower;
    /*0x02B*/ u8 ChargeHitPower;
    /*0x02C*/ u8 BuntingContactSize;
    /*0x02D*/ u8 HitTrajectoryPushPull;
    /*0x02E*/ u8 HitTrajectoryHighLow;
    /*0x02F*/ u8 Speed;
    /*0x030*/ u8 ThrowingArm;
    /*0x031*/ E(u8, CHARACTER_CLASS) CharacterClass;
    /*0x032*/ u8 Weight;
    /*0x033*/ u8 Captain;
    /*0x034*/ u8 CaptainStarHitPitch;
    /*0x035*/ u8 NonCaptainStarSwing;
    /*0x036*/ u8 NonCaptainStarPitch;
    /*0x037*/ u8 BattingStatBar;
    /*0x038*/ u8 PitchingStatBar;
    /*0x039*/ u8 RunningStatBar;
    /*0x03A*/ u8 FieldingStatBar;
    // The chemistry row begins immediately after the three stat bars.
    union {
        /*0x03B*/ ChemistryTable chemistry;
        /*0x03B*/ u8 chemistryById[54];
    };
    /*0x071*/ u8 BytesAfterChemistry[3];
} StatTable; // size: 0x74

typedef struct _CharacterStats {
    /*0x000*/ StatTable stats;
    /*0x074*/ s16 UnusedShorts[21];
} CharacterStats; // size: 0xA0

extern CharacterStats inMemRoster[TEAMS_PER_GAME][PLAYERS_PER_TEAM];

typedef struct _UnkSimulationRelatedStruct {
    /*0x00*/ u32 randomState;
    /*0x04*/ u8 loadingState;
    /*0x05*/ u8 delaySimulation;
    /*0x06*/ u8 delayFrames;
    /*0x07*/ u8 _07;
    /*0x08*/ u8 _08; // endDemo?
    /*0x09*/ u8 _09;
    // padding 2 bytes
} UnkSimulationRelatedStruct; // size: 0xC

extern UnkSimulationRelatedStruct g_UnkSimulation_31AC0;

// One 0x4508-byte object: code in every module reaches all its fields from this symbol
typedef struct _StarMissionCompletionTracker {
    /*0x0000*/ ChallengeTrackingStruct characters[54]; // indexed by character ID
    /*0x0AF8*/ u8 _0AF8[0x16C2 - 0xAF8];
    /*0x16C2*/ s16 _16C2;
    /*0x16C4*/ u8 _16C4[0x43C0 - 0x16C4];
    /*0x43C0*/ s16 _43C0;
    /*0x43C2*/ u8 _43C2[0x43D6 - 0x43C2];
    /*0x43D6*/ u8 _43D6[54]; // indexed by character ID
    /*0x440C*/ u8 _440C[0x4415 - 0x440C];
    /*0x4415*/ u8 _4415;
    /*0x4416*/ u8 _4416[0x441C - 0x4416];
    /*0x441C*/ u8 _441C;
    /*0x441D*/ u8 _441D;
    /*0x441E*/ u8 _441E;
    /*0x441F*/ u8 _441F[0x44F1 - 0x441F];
    /*0x44F1*/ u8 _44F1;
    /*0x44F2*/ u8 _44F2[0x4508 - 0x44F2];
} StarMissionCompletionTracker; // size: 0x4508

extern StarMissionCompletionTracker starMissionCompletionTracker;

typedef struct _SomeStarDashStruct {
    /*0x000*/ s16 _0[2];
    /*0x004*/ u8 _4[6];
    /*0x00A*/ u8 _pad_A[2]; // 2 bytes of padding for f32 alignment
    /*0x00C*/ f32 _A;
    /*0x00E*/ u8 pad[24];
} SomeStarDashStruct; // size: 0x28

typedef struct _UnkStarDashFloatStruct {
    /*0x000*/ f32 _0;
    /*0x004*/ f32 _4;
    /*0x008*/ f32 _8;
    /*0x00C*/ f32 _C;
    /*0x010*/ f32 _10;
    /*0x014*/ f32 _14;
    /*0x018*/ f32 _18;
    /*0x01C*/ f32 _1C;
    /*0x020*/ s16 _20;
} UnkStarDashFloatStruct; // size: 0x22

typedef struct _MaybeWallBallStruct {
    /*0x000*/ VecXYZ _0;
    /*0x00C*/ VecXYZ _C;
    /*0x018*/ f32 _18;
    /*0x01C*/ f32 _1C;
    /*0x020*/ f32 _20;
    /*0x024*/ s16 _24;
    /*0x026*/ s16 _26;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 coinGenerationCategory;
    /*0x02A*/ u8 wallPos;
    /*0x02B*/ u8 _2B;
} MaybeWallBallStruct; // size: 0x2C

typedef struct _BB_barrelStruct {
    /*0x000*/ VecXYZ currentPos;
    /*0x00C*/ VecXYZ desiredPos;
    /*0x018*/ VecXYZ posAtStartOfTurn;
    /*0x024*/ f32 velo_bounceUpOnBlowUp;
    /*0x028*/ f32 _28;
    /*0x02C*/ s16 animationCounter;
    /*0x02E*/ s16 delayUntilBlownUp;
    /*0x030*/ u8 barrelState;
    /*0x031*/ u8 barrelColour;
    /*0x032*/ u8 replacingBarrelInd;
    /*0x033*/ u8 pad;
} BB_barrelStruct; // size: 0x34

// One of Star Dash's (rep_3520) four objects, at g_Minigame + 0xBB0
typedef struct Unk3520Obj {
    /* 0x00 */ Vec _0;
    /* 0x0C */ Vec _C;
    /* 0x18 */ Vec _18;
    /* 0x24 */ Vec _24;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ s16 _38;
    /* 0x3A */ s16 _3A;
    /* 0x3C */ s8 _3C;
    /* 0x3D */ u8 _3D;
    /* 0x3E */ u8 _3E;
    /* 0x3F */ u8 _3F;
} Unk3520Obj; // size: 0x40

typedef struct _UnkStructMinigame {
    /*0x000*/ VecXYZ _0;
    /*0x00C*/ VecXYZ _C;
    /*0x018*/ s32 _18;
    /*0x01C*/ s32 _1C;
    /*0x020*/ u8 pad4[28];
    /*0x03C*/ s32 _3C;
    /*0x040*/ u8 _40[4];
    /*0x044*/ VecXYZ _44;
    /*0x050*/ VecXYZ _50;
    /*0x05C*/ VecXYZ _5C;
} UnkStructMinigame; // size: 0x68

typedef struct _MiniGameControlStruct {
    /*0x000*/ s8 characterIndex[4];
    /*0x004*/ u8 _4[4]; // one per player, read by fn_3_126604 (rep_3448)
    /*0x008*/ u8 _8[4];
    /*0x00C*/ u8 cpuControlled[4];
    /*0x010*/ u8 aIStrength[4];
    /*0x014*/ s8 _14[4];
    /*0x018*/ s8 _18[4];
    /*0x01C*/ u8 _1C[4];
    /*0x020*/ u8 _20[4];
    /*0x024*/ u8 _24[4];
    /*0x028*/ s8 _28[4];
} MiniGameControlStruct; // size: 0x2C

typedef struct _MiniGameUnk19E8 {
    /*0x0*/ s8 _0;
    /*0x1*/ s8 _1;
    /*0x2*/ s8 _2;
    /*0x3*/ s8 _3;
    /*0x4*/ s8 _4;
    /*0x5*/ s8 _5;
    /*0x6*/ s8 _6;
    /*0x7*/ s8 _7;
    /*0x8*/ s8 _8;
} MiniGameUnk19E8; // size: 0x9

/*foul	1
caught	2
groundRuleDouble	4
homerun	6	*/
typedef enum _TOY_FIELD_RESULT {
    TOY_FIELD_RESULT_FOUL = 1,
    TOY_FIELD_RESULT_CAUGHT = 2,
    TOY_FIELD_RESULT_GROUND_RULE_DOUBLE = 4,
    TOY_FIELD_RESULT_HOMERUN = 6
} TOY_FIELD_RESULT;

/*None	0
BobOmbDerby	1
WallBall	2
BarrelBatter	3
ChainChompSprint	4
PiranhaPanic	5
StarDash	6
MarioGrandPrix	7	*/

typedef enum _MINI_GAME_ID {
    MINI_GAME_ID_NONE = 0,
    MINI_GAME_ID_BOBOMB_DERBY = 1,
    MINI_GAME_ID_WALLBALL = 2,
    MINI_GAME_ID_BARREL_BATTER = 3,
    MINI_GAME_ID_CHAINCHOMP_SPRINT = 4,
    MINI_GAME_ID_PIRANHA_PANIC = 5,
    MINI_GAME_ID_STAR_DASH = 6,
    MINI_GAME_ID_MARIO_GRAND_PRIX = 7
} MINI_GAME_ID;

/*multiplayer/ChallengeEasy	0
ChallengeNormal	1
challengeHard	2
soloNonChallenge	3	*/
typedef enum _MINIGAME_DIFFICULTY {
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_EASY = 0,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_NORMAL = 1,
    MINIGAME_DIFFICULTY_MULTIPLAYER_CHALLENGE_HARD = 2,
    MINIGAME_DIFFICULTY_SOLO_NON_CHALLENGE = 3
} MINIGAME_DIFFICULTY;

/*calculateNewWalls	0
dropInNewWalls	1
pitchOrWaitingForPitch	2	*/

typedef enum _WALL_BALL_GAME_STATE {
    WALL_BALL_GAME_STATE_CALCULATE_NEW_WALLS = 0,
    WALL_BALL_GAME_STATE_DROP_IN_NEW_WALLS = 1,
    WALL_BALL_GAME_STATE_PITCH_OR_WAITING_FOR_PITCH = 2
} WALL_BALL_GAME_STATE;

// g_Minigame's three entries in this minigame
typedef struct Unk37A8Entry {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ s16 _18;
    /* 0x1A */ s16 _1A;
    /* 0x1C */ s16 _1C;
    /* 0x1E */ s16 _1E;
    /* 0x20 */ s16 _20;
    /* 0x22 */ s16 _22;
    /* 0x24 */ s16 _24;
    /* 0x26 */ s16 _26;
    /* 0x28 */ s16 _28;
    /* 0x2A */ u8 _2A;
    /* 0x2B */ u8 _2B;
    /* 0x2C */ u8 _2C;
    /* 0x2D */ u8 _2D;
    /* 0x2E */ u8 _2E;
    /* 0x2F */ s8 _2F[4];
    /* 0x33 */ u8 _33;
    /* 0x34 */ s8 _34;
    /* 0x35 */ s8 _35;
    /* 0x36 */ u8 _36[0x38 - 0x36];
} Unk37A8Entry; // size: 0x38

// A piranha, 40 of them at g_Minigame._A8
typedef struct Unk37A8Piranha {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec vel;
    /* 0x18 */ f32 _18;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ s16 _20;
    /* 0x22 */ s16 _22;
    /* 0x24 */ u8 _24[0x26 - 0x24];
    /* 0x26 */ u8 active;
    /* 0x27 */ u8 _27;
} Unk37A8Piranha; // size: 0x28

// A CPU player's state, one per player at g_Minigame._1DCC
typedef struct Unk37A8Cpu {
    /* 0x0 */ s16 _0;
    /* 0x2 */ s8 _2;
    /* 0x3 */ s8 _3;
} Unk37A8Cpu; // size: 0x4

// Piranha Panic (rep_37A8)'s layout of MiniGameStruct, a union member over its fields
typedef struct Unk37A8Minigame {
    /* 0x0000 */ Unk37A8Entry _0000[3];
    /* 0x00A8 */ Unk37A8Piranha _00A8[40];
    /* 0x06E8 */ u8 _06E8[0x17C8 - 0x6E8];
    /* 0x17C8 */ s16 _17C8[50];
    /* 0x182C */ u8 _182C[0x193A - 0x182C];
    /* 0x193A */ u8 _193A[100];
    /* 0x199E */ u8 _199E[0x1B34 - 0x199E];
    /* 0x1B34 */ s16 _1B34[4];
    /* 0x1B3C */ s16 _1B3C[4];
    /* 0x1B44 */ s16 _1B44[4];
    /* 0x1B4C */ u8 _1B4C[0x1B50 - 0x1B4C];
    /* 0x1B50 */ s16 _1B50[4];
    /* 0x1B58 */ u8 _1B58[4][10];
    /* 0x1B80 */ u8 _1B80[4];
    /* 0x1B84 */ u8 _1B84[50];
    /* 0x1BB6 */ s8 _1BB6[50];
    /* 0x1BE8 */ s8 _1BE8[50];
    /* 0x1C1A */ u8 _1C1A[50];
    /* 0x1C4C */ u8 _1C4C[50];
    /* 0x1C7E */ s8 _1C7E[4][3];
    /* 0x1C8A */ u8 _1C8A[4];
    /* 0x1C8E */ u8 _1C8E[0x1C9A - 0x1C8E];
    /* 0x1C9A */ u8 _1C9A[4];
    /* 0x1C9E */ u8 _1C9E[4];
    /* 0x1CA2 */ u8 _1CA2[0x1CA9 - 0x1CA2];
    /* 0x1CA9 */ u8 _1CA9[4];
    /* 0x1CAD */ u8 _1CAD[0x1DCC - 0x1CAD];
    /* 0x1DCC */ Unk37A8Cpu _1DCC[4];
} Unk37A8Minigame;


// A spoke's end points, one per player at g_Minigame._1CE8
typedef struct Unk3520Spoke {
    /* 0x00 */ VecXYZ start;
    /* 0x0C */ VecXYZ end;
} Unk3520Spoke; // size: 0x18

// The pieces along the spokes, at g_Minigame._A8
typedef struct Unk3520Piece {
    /* 0x00 */ Vec pos;
    /* 0x0C */ u8 _0C[0x22 - 0xC];
    /* 0x22 */ s16 _22;
    /* 0x24 */ u8 _24[2];
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} Unk3520Piece; // size: 0x28

// The bonus box, at g_Minigame._CB0
typedef struct Unk3520Box {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec vel;
    /* 0x18 */ u8 _18[0x1C - 0x18];
    /* 0x1C */ s16 _1C;
    /* 0x1E */ u8 _1E;
} Unk3520Box; // size: 0x20

// The coin bag, at g_Minigame._B6C
typedef struct Unk3520Bag {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec vel;
    /* 0x18 */ s32 coins[10];
    /* 0x40 */ u8 active;
    /* 0x41 */ u8 _41[3];
} Unk3520Bag; // size: 0x44

// One per player, at g_Minigame._1DCC
typedef struct Unk3520Cpu {
    /* 0x0 */ f32 _0;
    /* 0x4 */ s16 _4;
    /* 0x6 */ u8 _6;
    /* 0x7 */ s8 _7;
} Unk3520Cpu; // size: 0x8

// The CPU players' state, at g_Minigame._1DCC
typedef struct Unk3520Ai {
    /* 0x00 */ Unk3520Cpu cpu[4];
    /* 0x20 */ f32 sin;
    /* 0x24 */ f32 cos;
} Unk3520Ai;

// Star Dash (rep_3520)'s layout of MiniGameStruct, a union member over its fields
typedef struct Unk3520Minigame {
    /* 0x0000 */ u8 _0000[0xA8];
    /* 0x00A8 */ Unk3520Piece pieces[40];
    /* 0x06E8 */ u8 _06E8[0xB6C - 0x6E8];
    /* 0x0B6C */ Unk3520Bag bag;
    /* 0x0BB0 */ Unk3520Obj objs[4];
    /* 0x0CB0 */ Unk3520Box box;
    /* 0x0CD0 */ Vec coinPos[100];
    /* 0x1180 */ Vec coinVel[100];
    /* 0x1630 */ u8 _1630[0x1CE8 - 0x1630];
    /* 0x1CE8 */ Unk3520Spoke spokes[4];
    /* 0x1D48 */ u8 _1D48[0x1DCC - 0x1D48];
    /* 0x1DCC */ Unk3520Ai ai;
} Unk3520Minigame;

typedef struct _MiniGameStruct {
    // The fields below form one struct in a union with Piranha Panic's layout; they keep
    // their indentation so that edits to them stay small
    union {
        struct {
    /*0x000*/ u8 _0;
    /*0x001*/ u8 _1;
    /*0x002*/ u8 _2;
    /*0x003*/ u8 _3;
    /*0x004*/ u8 _4;
    /*0x005*/ u8 _5;
    /*0x006*/ u8 _6;
    /*0x007*/ u8 _7;
    /*0x008*/ u8 _8;
    /*0x009*/ u8 _9;
    /*0x00A*/ u8 _A;
    /*0x00B*/ u8 _B;
    /*0x00C*/ u8 _C;
    /*0x00D*/ u8 _D;
    /*0x00E*/ u8 _E;
    /*0x00F*/ u8 _F;
    /*0x010*/ u8 _10;
    /*0x011*/ u8 _11;
    /*0x012*/ u8 _12;
    /*0x013*/ u8 _13;
    /*0x014*/ u8 _14;
    /*0x015*/ u8 _15;
    /*0x016*/ u8 _16;
    /*0x017*/ u8 _17;
    /*0x018*/ u8 _18;
    /*0x019*/ u8 _19;
    /*0x01A*/ u8 _1A;
    /*0x01B*/ u8 _1B;
    /*0x01C*/ s16 _1C;
    /*0x01E*/ s16 _1E;
    /*0x020*/ u8 _20;
    /*0x021*/ u8 _21;
    /*0x022*/ u8 _22;
    /*0x023*/ u8 _23;
    /*0x024*/ u8 _24;
    /*0x025*/ u8 _25;
    /*0x026*/ u8 _26;
    /*0x027*/ u8 _27;
    /*0x028*/ u8 _28;
    /*0x029*/ u8 _29;
    /*0x02A*/ u8 _2A;
    /*0x02B*/ u8 _2B;
    /*0x02C*/ u8 _2C;
    /*0x02D*/ u8 _2D;
    /*0x02E*/ u8 _2E;
    /*0x02F*/ u8 _2F;
    /*0x030*/ u8 _30;
    /*0x031*/ u8 _31;
    /*0x032*/ u8 _32;
    /*0x033*/ u8 _33;
    /*0x034*/ u8 _34;
    /*0x035*/ u8 _35[3];
    /*0x038*/ f32 _38;
    /*0x03C*/ f32 _3C;
    /*0x040*/ f32 _40[4];
    /*0x050*/ s16 _50;
    /*0x052*/ s16 _52;
    /*0x054*/ s16 _54;
    /*0x056*/ s16 _56;
    /*0x058*/ s16 _58;
    /*0x05A*/ s16 _5A[4];
    /*0x062*/ u8 _62;
    /*0x063*/ u8 _63;
    /*0x064*/ u8 _64;
    /*0x065*/ u8 _65;
    /*0x066*/ u8 _66;
    /*0x067*/ u8 _67;
    /*0x068*/ u8 _68;
    /*0x069*/ u8 _69;
    /*0x06A*/ u8 _6A;
    /*0x06B*/ u8 _6B[5];
    /*0x070*/ u8 _70[26];
    /*0x08A*/ s16 _8A[8];
    /*0x09A*/ u8 _9A[14];
    /*0x0A8*/ f32 _A8;
    /*0x0AC*/ f32 _AC;
    /*0x0B0*/ f32 _B0;
    /*0x0B4*/ f32 _B4;
    /*0x0B8*/ f32 _B8;
    /*0x0BC*/ f32 _BC;
    /*0x0C0*/ f32 _C0;
    /*0x0C4*/ s32 _C4;

    /*0x0CA*/ SomeStarDashStruct _CA;
    /*0x0F2*/ SomeStarDashStruct _F2;
    /*0x11A*/ SomeStarDashStruct _11A;
    /*0x142*/ SomeStarDashStruct _142;
    /*0x16A*/ SomeStarDashStruct _16A;
    /*0x192*/ SomeStarDashStruct _192;
    /*0x1BA*/ SomeStarDashStruct _1BA;
    /*0x1E2*/ SomeStarDashStruct _1E2;
    /*0x20A*/ SomeStarDashStruct _20A;
    /*0x230*/ s16 _230;
    /*0x232*/ s16 _232[2];
    /*0x236*/ u8 _236[2];
    /*0x238*/ UnkStarDashFloatStruct _238;
    /*0x25A*/ SomeStarDashStruct _25A;
    /*0x282*/ SomeStarDashStruct _282;
    /*0x2AA*/ SomeStarDashStruct _2AA;
    /*0x2D2*/ SomeStarDashStruct _2D2;
    /*0x2FA*/ SomeStarDashStruct _2FA;
    /*0x322*/ SomeStarDashStruct _322;
    /*0x34A*/ u8 pad[2];
    /*0x34E*/ u8 _34E[40];
    /*0x376*/ u8 _376[40];
    /*0x39E*/ u8 _39E[40];
    /*0x3C6*/ u8 _3C6[40];
    /*0x3EE*/ u8 _3EE[40];
    /*0x416*/ u8 _416[40];
    /*0x43E*/ u8 _43E[40];
    /*0x466*/ u8 _466[40];
    /*0x48E*/ u8 _48E[40];
    /*0x4B6*/ u8 _4B6[40];
    /*0x4DE*/ u8 _4DE[40];
    /*0x506*/ u8 _506[40];
    /*0x52E*/ u8 _52E[40];
    /*0x556*/ u8 _556[40];
    /*0x57E*/ u8 _57E[40];
    /*0x5A6*/ u8 _5A6[40];
    /*0x5CE*/ u8 _5CE[40];
    /*0x5F6*/ u8 _5F6[40];
    /*0x61E*/ u8 _61E[40];
    /*0x646*/ u8 _646[40];
    /*0x66E*/ u8 _66E[40];
    /*0x696*/ u8 _696[40];
    /*0x6BE*/ u8 _6BE[40];
    /*0x6E6*/ u8 _6E6[2];
    /*0x6E8*/ f32 _6E8;
    /*0x6EC*/ f32 _6EC;
    /*0x6F0*/ f32 _6F0;
    /*0x6F4*/ f32 _6F4;
    /*0x6F8*/ f32 _6F8;
    /*0x6FC*/ f32 _6FC;
    /*0x700*/ f32 _700;
    /*0x704*/ f32 _704;
    /*0x708*/ f32 _708;
    /*0x70C*/ f32 _70C;
    /*0x710*/ f32 _710;
    /*0x714*/ f32 _714;
    /*0x718*/ u8 pad2[12];
    /*0x724*/ s16 _724;
    /*0x726*/ s16 _726;
    /*0x728*/ s16 _728;
    /*0x72A*/ u8 _72A;
    /*0x72B*/ u8 _72B;
    /*0x72C*/ MaybeWallBallStruct wallBallWalls[7];
    /*0x860*/ BB_barrelStruct barrels[15];
    union {
        struct {
    /*0xB6C*/ UnkStructMinigame _B6C;
    /*0xBD4*/ VecXYZ _BD4;
    /*0xBE0*/ f32 _BE0;
    /*0xBE4*/ f32 _BE4;
    /*0xBE8*/ s16 _BE8;
    /*0xBEA*/ s16 _BEA;
    /*0xBEC*/ u8 _BEC;
    /*0xBED*/ u8 _BED;
    /*0xBEE*/ u8 _BEE;
    /*0xBEF*/ u8 _BEF[62];
    /*0xC2D*/ u8 _C2D[7];
    /*0xC34*/ s16 _C34;
    /*0xC36*/ s16 _C36;
    /*0xC38*/ u8 _C38;
    /*0xC39*/ u8 _C39[52];
    /*0xC6D*/ u8 _C6D[64];
    /*0xCAD*/ u8 _CAD;
    /*0xCAE*/ u8 pad4[2];
        };
        // Star Dash (rep_3520) keeps its four objects here, after its coin bag
        struct {
            /*0xB6C*/ u8 _B6C_starDash[0x44];
            /*0xBB0*/ Unk3520Obj starDashObjs[4];
        };
    };
    /*0xCB0*/ f32 _CB0;
    /*0xCB4*/ f32 _CB4;
    /*0xCB8*/ f32 _CB8;
    /*0xCBC*/ f32 _CBC;
    /*0xCC0*/ f32 _CC0;
    /*0xCC4*/ f32 _CC4;
    /*0xCC8*/ f32 _CC8;
    /*0xCCC*/ s16 _CCC;
    /*0xCCE*/ u8 _CCE[2];
    /*0xCD0*/ VecXYZ wallBall_coinCoordinates[100];
    /*0x1180*/ VecXYZ wallBall_coinVelocity[100];
    /*0x1630*/ f32 _1630[15];
    /*0x166C*/ u8 pad10[0x17C0 - 0x166C];
    /*0x17C0*/ u32 _17C0;
    /*0x17C4*/ u32 _17C4;
    /*0x17C8*/ s16 wallBall_coinsVisibleFrameCounter[100];
    /*0x1890*/ s16 miniGameCurrentPoints[4];
    /*0x1898*/ s16 miniGameLatestPoints[4];
    /*0x18A0*/ u16 _18A0;
    // Barrel Batter (rep_31F0) names these two; Chain Chomp Sprint (rep_36D8) indexes them
    union {
        struct {
            /*0x18A2*/ s16 bB_bombBarrelHitInd;
            /*0x18A4*/ s16 bB_bombBarrelID;
        };
        /*0x18A2*/ s16 _18A2[2];
    };
    /*0x18A6*/ s16 _18A6;
    /*0x18A8*/ s16 bODControllerInputAllowedInd;
    /*0x18AA*/ s16 framesSincePanelHit;
    /*0x18AC*/ u8 pad12[12];
    /*0x18B8*/ s16 _18B8;
    /*0x18BA*/ s16 _18BA;
    /*0x18BC*/ s16 minigamePoints_current_Latest[4][2];
    /*0x18CC*/ MiniGameControlStruct minigameControlStruct;
    union {
        struct {
            /*0x18F8*/ s8 minigameFielderIndex[4];
            /*0x18FC*/ s8 _18FC[4];
            /*0x1900*/ s8 _1900[4];
            /*0x1904*/ s8 minigamePlayerSelectedOrder;
        };
        // The Toy Field shadow pass indexes this area by all 13 model slots.
        /*0x18F8*/ s8 shadowActorIndex[13];
    };
    /*0x1905*/ s8 rosterID;
    /*0x1906*/ u8 miniGameNumberOfParticipants;
    /*0x1907*/ u8 _1907;
    /*0x1908*/ s8 _1908;
    /*0x1909*/ u8 multiPlayerInd;
    /*0x190A*/ u8 _190A;
    /*0x190B*/ u8 turnOverStatus;
    /*0x190C*/ u8 turnNumberWithinRound;
    /*0x190D*/ u8 _190D;
    /*0x190E*/ u8 _190E;
    /*0x190F*/ u8 _190F;
    /*0x1910*/ u8 _1910;
    /*0x1911*/ u8 _1911;
    /*0x1912*/ u8 pointsTargetReachedInd;
    /*0x1913*/ u8 _1913;
    // sta_c6 reads these one by one, Toy Field (rep_28A8) loops over _1914_arr
    union {
        struct {
            /*0x1914*/ u8 _1914;
            /*0x1915*/ u8 _1915;
            /*0x1916*/ u8 _1916;
            /*0x1917*/ u8 _1917;
        };
        /*0x1914*/ u8 _1914_arr[4];
    };
    /*0x1918*/ u8 _1918[4];
    /*0x191C*/ s8 _191C[4];
    /*0x1920*/ E(u8, TOY_FIELD_RESULT) toyFieldBallStateResult2;
    /*0x1921*/ u8 _1921;
    /*0x1922*/ u8 _1922;
    /*0x1923*/ u8 minigameRelatedIndex;
    /*0x1924*/ u8 runnerNum;
    /*0x1925*/ u8 _1925;
    /*0x1926*/ u8 toyFieldStateInd_collisionRelated;
    /*0x1927*/ u8 _1927[3];
    /*0x192A*/ u8 _192A[3];
    /*0x192D*/ u8 _192D;
    /*0x192E*/ u8 _192E[3];
    /*0x1931*/ u8 _1931[3];
    /*0x1934*/ u8 _1934;
    /*0x1935*/ s8 _1935[4];
    /*0x1939*/ u8 _1939;
    /*0x193A*/ u8 wallBall_coinsVisibleInd[100];
    /*0x199E*/ u8 _199E;
    /*0x199F*/ u8 panelHitInd;
    /*0x19A0*/ u8 _19A0;
    /*0x19A1*/ u8 _19A1;
    /*0x19A2*/ u8 _19A2;
    /*0x19A3*/ u8 _19A3;
    /*0x19A4*/ bool TF_ballDespawnedInd;
    /*0x19A5*/ u8 _19A5;
    /*0x19A6*/ u8 _19A6;
    /*0x19A7*/ u8 _19A7;
    /*0x19A8*/ u8 challenge_minigame_haven_tWonYetIndicator;
    /*0x19A9*/ u8 _19A9;
    /*0x19AA*/ u8 _19AA;
    /*0x19AB*/ u8 _19AB;
    /*0x19AC*/ f32 lastKnownBallPosX;
    /*0x19B0*/ f32 lastKnownBallPosZ;
    /*0x19B4*/ s16 toyField_selectedTurns;
    /*0x19B6*/ s16 toyField_turnNumber;
    /*0x19B8*/ s16 TF_framesSinceHittingPanel;
    /*0x19BA*/ s16 _19BA;
    /*0x19BC*/ s16 _19BC;
    /*0x19BE*/ u8 _19BE[4][2];
    /*0x19C6*/ s8 _19C6;
    /*0x19C7*/ u8 _19C7;
    /*0x19C8*/ u8 maybeTFCollisionResultState;
    /*0x19C9*/ E(u8, TOY_FIELD_RESULT) toyFieldBallStateResult;
    /*0x19CA*/ u8 toyField_next_CoinsX2_TurnNumber;
    /*0x19CB*/ u8 toyField_pointMultiplier;
    /*0x19CC*/ u8 toyfield_waitFor_CoinsX2_AnimationToEnd;
    /*0x19CD*/ u8 _19CD;
    /*0x19CE*/ u8 _19CE;
    /*0x19CF*/ u8 _19CF;
    /*0x19D0*/ u8 _19D0;
    /*0x19D1*/ u8 _19D1;
    /*0x19D2*/ u16 _19D2[4];
    /*0x19DA*/ s8 _19DA[4];
    /*0x19DE*/ u8 _19DE;
    /*0x19DF*/ u8 _19DF;
    /*0x19E0*/ u8 _19E0;
    /*0x19E1*/ s8 _19E1;
    /*0x19E2*/ u8 _19E2;
    /*0x19E3*/ s8 _19E3;
    /*0x19E4*/ s8 _19E4;
    /*0x19E5*/ u8 _19E5;
    /*0x19E6*/ u8 _19E6;
    /*0x19E7*/ u8 _19E7;
    /*0x19E8*/ MiniGameUnk19E8 _19E8[4];
    /*0x1A0C*/ s8 _1A0C;
    /*0x1A0D*/ u8 _1A0D;
    /*0x1A0E*/ u8 _1A0E;
    /*0x1A0F*/ s8 _1A0F[4];
    /*0x1A13*/ u8 _1A13[4];
    /*0x1A17*/ u8 battingHandedness[9];
    /*0x1A20*/ u8 _1A20;
    /*0x1A21*/ u8 _1A21;
    /*0x1A22*/ u8 _1A22;
    /*0x1A23*/ u8 _1A23;
    /*0x1A24*/ u8 _1A24[2];
    /*0x1A26*/ s16 pointsReqToWin_challenge;
    /*0x1A28*/ s16 someGraphicFrameCountdown;
    /*0x1A2A*/ E(u8, MINI_GAME_ID) GameMode_MiniGame;
    /*0x1A2B*/ E(u8, MINIGAME_DIFFICULTY) soloMinigameDifficulty;
    /*0x1A2C*/ s8 _1A2C;
    /*0x1A2D*/ u8 miniGameTurnCounter;
    /*0x1A2E*/ u8 bB_pitchesRemainingInTurn;
    /*0x1A2F*/ u8 bODRoundStartingNumPitches;
    /*0x1A30*/ u8 pad17[7];
    /*0x1A37*/ u8 _1A37;
    /*0x1A38*/ u8 _1A38;
    /*0x1A39*/ u8 _1A39;
    /*0x1A3A*/ u8 _1A3A;
    /*0x1A3B*/ u8 pauseInd;
    /*0x1A3C*/ u8 _1A3C;
    /*0x1A3D*/ u8 _1A3D;
    /*0x1A3E*/ u8 _1A3E;
    /*0x1A3F*/ u8 _1A3F;
    /*0x1A40*/ u8 _1A40;
    /*0x1A41*/ u8 _1A41;
    /*0x1A42*/ u8 bODRelated;
    /*0x1A43*/ u8 _1A43;
    /*0x1A44*/ u8 _1A44;
    /*0x1A45*/ u8 _1A45;
    /*0x1A46*/ u8 _1A46[2];
    /*0x1A48*/ f32 wallBallSomeXPos;
    /*0x1A4C*/ f32 wallBallSomeZPos;
    /*0x1A50*/ VecXZ wallBallWaitingLocations[4];
    /*0x1A70*/ s16 wallBallPitcherRotationCounter;
    /*0x1A72*/ s16 postBallStoppedCounter;
    /*0x1A74*/ s16 wallBallPitchPower;
    /*0x1A76*/ s16 wallBallPitchPowerRemaining;
    /*0x1A78*/ s16 _1A78;
    /*0x1A7A*/ s16 wallBall_UnknownAlways0;
    /*0x1A7C*/ u8 wallBallSpecialWallPos[2];
    /*0x1A7E*/ u8 wallBallRotatePitchersInd;
    /*0x1A7F*/ E(u8, WALL_BALL_GAME_STATE) wallBallGameState;
    /*0x1A80*/ u8 _1A80;
    /*0x1A81*/ bool ballStoppedBreakingWallsInd;
    /*0x1A82*/ u8 wallIndexTracker[7];
    /*0x1A89*/ u8 wallBall_hitNoteBlock;
    /*0x1A8A*/ u8 wallBall_hitBowserWall;
    /*0x1A8B*/ s8 _1A8B;
    /*0x1A8C*/ u8 _1A8C[2];
    /*0x1A8E*/ s16 bOD_HitPowerOfEachChar[4];
    /*0x1A96*/ u8 _1A96[10];
    /*0x1AA0*/ u8 _1AA0[4][10];
    /*0x1AC8*/ u8 bODRelated2;
    /*0x1AC9*/ u8 barrelBatter_BODPitchSelectionType;
    /*0x1ACA*/ u8 minigamePitchSpeedAdjustment;
    /*0x1ACB*/ u8 bOD_HRStreak;
    /*0x1ACC*/ u8 bODCharacterHRStreakTracker[4][2];
    /*0x1AD4*/ u8 bODRelated3;
    /*0x1AD5*/ u8 bOD_KingBombInd;
    /*0x1AD6*/ u8 bODAngleIndexBasedOnHitPower;
    /*0x1AD7*/ u8 bOD_hitFinishedInd;
    /*0x1AD8*/ u8 _1AD8;
    /*0x1AD9*/ u8 _1AD9;
    /*0x1ADA*/ u8 barrelBatterChargeMeter;
    /*0x1ADB*/ u8 barrelBatter_scoreCalculatedInd;
    /*0x1ADC*/ s8 barrelBatter_hitBarrelID;
    /*0x1ADD*/ u8 barrelBatter_barrelsHit;
    /*0x1ADE*/ u8 _1ADE[2];
    /*0x1AE0*/ f32 _1AE0;
    /*0x1AE4*/ f32 _1AE4;
    /*0x1AE8*/ f32 _1AE8;
    /*0x1AEC*/ f32 _1AEC;
    /*0x1AF0*/ f32 _1AF0;
    /*0x1AF4*/ f32 _1AF4;
    /*0x1AF8*/ s16 _1AF8;
    /*0x1AFA*/ s16 _1AFA;
    /*0x1AFC*/ s16 _1AFC;
    // Chain Chomp Sprint (rep_36D8) indexes _1AFE, _1B08, _1B1A, _1B20 and _1B26
    /*0x1AFE*/ s16 _1AFE[4];
    /*0x1B06*/ s16 _1B06;
    /*0x1B08*/ s16 _1B08[6];
    /*0x1B14*/ s8 _1B14;
    /*0x1B15*/ u8 _1B15[4];
    /*0x1B19*/ u8 _1B19;
    /*0x1B1A*/ u8 _1B1A[6];
    /*0x1B20*/ u8 _1B20[6];
    /*0x1B26*/ s8 _1B26[4][2];
    /*0x1B2E*/ u8 _1B2E;
    /*0x1B2F*/ u8 _1B2F[4];
    /*0x1B33*/ u8 _1B33;
    /*0x1B34*/ s16 _1B34[4]; // per player, read by fn_3_60D80 (rep_E08)
    /*0x1B3C*/ s16 _1B3C;
    /*0x1B3E*/ u8 _1B3E[6];
    /*0x1B44*/ s16 _1B44;
    /*0x1B46*/ u8 _1B46[6];
    /*0x1B4C*/ s16 _1B4C;
    /*0x1B4E*/ s16 _1B4E;
    /*0x1B50*/ s16 _1B50;
    /*0x1B52*/ u8 _1B52[6];
    /*0x1B58*/ u8 _1B58;
    /*0x1B59*/ u8 _1B59;
    /*0x1B5A*/ u8 _1B5A;
    /*0x1B5B*/ u8 _1B5B;
    /*0x1B5C*/ u8 _1B5C;
    /*0x1B5D*/ u8 _1B5D;
    /*0x1B5E*/ u8 _1B5E;
    /*0x1B5F*/ u8 _1B5F;
    /*0x1B60*/ u8 _1B60;
    /*0x1B61*/ u8 _1B61;
    /*0x1B62*/ u8 _1B62[30];
    /*0x1B80*/ u8 _1B80[4];
    /*0x1B84*/ u8 _1B84[1];
    /*0x1B85*/ u8 _1B85[49];
    /*0x1BB6*/ u8 _1BB6;
    /*0x1BB7*/ u8 _1BB7;
    /*0x1BB8*/ u8 _1BB8;
    /*0x1BB9*/ u8 _1BB9;
    /*0x1BBA*/ u8 _1BBA;
    /*0x1BBB*/ u8 _1BBB;
    /*0x1BBC*/ u8 _1BBC;
    /*0x1BBD*/ u8 _1BBD;
    /*0x1BBE*/ u8 _1BBE;
    /*0x1BBF*/ u8 _1BBF;
    /*0x1BC0*/ u8 _1BC0;
    /*0x1BC1*/ u8 _1BC1;
    /*0x1BC2*/ u8 _1BC2;
    /*0x1BC3*/ u8 _1BC3;
    /*0x1BC4*/ u8 _1BC4;
    /*0x1BC5*/ u8 _1BC5;
    /*0x1BC6*/ u8 _1BC6;
    /*0x1BC7*/ u8 _1BC7;
    /*0x1BC8*/ u8 _1BC8;
    /*0x1BC9*/ u8 _1BC9;
    /*0x1BCA*/ u8 _1BCA;
    /*0x1BCB*/ u8 _1BCB;
    /*0x1BCC*/ u8 _1BCC;
    /*0x1BCD*/ u8 _1BCD;
    /*0x1BCE*/ u8 _1BCE;
    /*0x1BCF*/ u8 _1BCF;
    /*0x1BD0*/ u8 _1BD0;
    /*0x1BD1*/ u8 _1BD1;
    /*0x1BD2*/ u8 _1BD2;
    /*0x1BD3*/ u8 _1BD3;
    /*0x1BD4*/ u8 _1BD4;
    /*0x1BD5*/ u8 _1BD5;
    /*0x1BD6*/ u8 _1BD6[18];
    /*0x1BE8*/ u8 _1BE8[50];
    /*0x1C1A*/ u8 _1C1A[50];
    /*0x1C4C*/ u8 _1C4C[50];
    /*0x1C7E*/ u8 _1C7E;
    /*0x1C7F*/ u8 _1C7F;
    /*0x1C80*/ u8 _1C80;
    /*0x1C81*/ u8 _1C81[9];
    /*0x1C8A*/ u8 _1C8A[4];
    /*0x1C8E*/ u8 _1C8E[4];
    /*0x1C92*/ s8 _1C92[8]; // s8: fn_3_60D80 (rep_E08) compares with cmpwi
    // Piranha Panic (rep_37A8) loops over four bytes here; fn_3_53130 indexes them per player
    union {
        struct {
            /*0x1C9A*/ u8 _1C9A;
            /*0x1C9B*/ u8 _1C9B;
            /*0x1C9C*/ s16 _1C9C;
        };
        /*0x1C9A*/ u8 _1C9A_arr[4];
    };
    /*0x1C9E*/ u8 _1C9E;
    /*0x1C9F*/ u8 _1C9F;
    /*0x1CA0*/ u8 _1CA0[2];
    /*0x1CA2*/ u8 _1CA2;
    /*0x1CA3*/ u8 _1CA3;
    /*0x1CA4*/ u8 _1CA4;
    /*0x1CA5*/ u8 _1CA5[4];
    /*0x1CA9*/ u8 _1CA9;
    /*0x1CAA*/ u8 _1CAA;
    /*0x1CAB*/ u8 _1CAB;
    /*0x1CAC*/ u8 _1CAC;
    /*0x1CAD*/ u8 _1CAD[4];
    /*0x1CB1*/ u8 _1CB1[7];
    /*0x1CB8*/ VecXYZ _1CB8[4];
    union {
        struct {
            /*0x1CE8*/ VecXYZ _1CE8;
            /*0x1CF4*/ VecXYZ _1CF4;
            /*0x1D00*/ u8 _1D00[4];
            /*0x1D04*/ VecXYZ _1D04;
            /*0x1D10*/ VecXYZ _1D10;
            /*0x1D1C*/ VecXYZ _1D1C;
            /*0x1D28*/ VecXYZ _1D28;
            /*0x1D34*/ VecXYZ _1D34;
            /*0x1D40*/ f32 _1D40;
            /*0x1D44*/ f32 _1D44;
        };
        // Star Dash (rep_3520) keeps each spoke's start and end points here
        /*0x1CE8*/ VecXYZ starDashSpokes[4][2];
    };
    /*0x1D48*/ f32 _1D48;
    /*0x1D4C*/ f32* starDashRelated_0_5Or1_5;
    /*0x1D50*/ s16 _1D50;
    /*0x1D52*/ s16 _1D52;
    /*0x1D54*/ u16 _1D54;
    /*0x1D56*/ s16 _1D56;
    /*0x1D58*/ s16 _1D58;
    /*0x1D5A*/ s16 _1D5A[4];
    /*0x1D62*/ s16 _1D62;
    /*0x1D64*/ s16 _1D64[4];
    /*0x1D6C*/ u8 _1D6C;
    /*0x1D6D*/ s8 _1D6D;
    /*0x1D6E*/ u8 starDashStunType[4];
    /*0x1D72*/ u8 _1D72;
    /*0x1D73*/ u8 _1D73;
    /*0x1D74*/ s8 playerIDWithPowerup[2];
    /*0x1D76*/ s16 _1D76;
    /*0x1D78*/ u8 _1D78[4];
    /*0x1D7C*/ InputStruct _1D7C[4];
    /*0x1DBC*/ u8 battingCpuInput[4];
    /*0x1DC0*/ u8 runningCpuInput[4];
    /*0x1DC4*/ u8 pitchingCpuInput[4];
    /*0x1DC8*/ u8 fieldingCpuInput[4];
    /*0x1DCC*/ s16 _1DCC;
    // Minigames share these fields: Wall Ball (rep_3290) reads _1DCE, _1DCF and _1DD0,
    // Bob-omb Derby (rep_31F0) _1DCE_s16 and _1DD0_u8
    union {
        struct {
            /*0x1DCE*/ u8 _1DCE;
            /*0x1DCF*/ s8 _1DCF;
        };
        /*0x1DCE*/ s16 _1DCE_s16;
        /*0x1DCE*/ u16 _1DCE_u16; // Barrel Batter (rep_34B0): the CPU's swing buttons
    };
    union {
        /*0x1DD0*/ s8 _1DD0;
        /*0x1DD0*/ u8 _1DD0_u8;
    };
    /*0x1DD1*/ u8 _1DD1;
    /*0x1DD2*/ s8 _1DD2; // Barrel Batter (rep_34B0): sort direction of the CPU's target barrels
    /*0x1DD3*/ u8 _1DD3[0x1DEC - 0x1DD3];
    /*0x1DEC*/ f32 _1DEC;
    /*0x1DF0*/ f32 _1DF0;
    // Bob-omb Derby (rep_31F0) reads _1DF4 to _1DF7, Barrel Batter (rep_34B0) stores _1DF4_s16,
    // rep_3448 keeps one score per player in _1DF4_arr; rep_3448's fn_3_11E364 and Star Dash (rep_3520)
    // keep per-player flags in _1DF4_u8
    union {
        struct {
            /*0x1DF4*/ u8 _1DF4;
            /*0x1DF5*/ u8 _1DF5;
            /*0x1DF6*/ u8 _1DF6;
            /*0x1DF7*/ u8 _1DF7;
            /*0x1DF8*/ u8 _1DF8;
            /*0x1DF9*/ u8 _1DF9[0x1DFC - 0x1DF9];
        };
        /*0x1DF4*/ s16 _1DF4_s16;
        /*0x1DF4*/ s16 _1DF4_arr[4];
        /*0x1DF4*/ u8 _1DF4_u8[8];
    };
    /*0x1DFC*/ u8 _1DFC[4];
    /*0x1E00*/ u8 _1E00;
    /*0x1E01*/ u8 _1E01;
    /*0x1E02*/ u8 _1E02;
    /*0x1E03*/ u8 _1E03;
    /*0x1E04*/ void* _1E04; // a task from fn_800B0A5C_insertQueue
    /*0x1E08*/ u8 _1E08[4][2];
    /*0x1E10*/ s16 _1E10[6];
    /*0x1E1C*/ u8 _1E1C[6];
    /*0x1E22*/ u8 _1E22[4];
    /*0x1E26*/ u8 _1E26[4];
    /*0x1E2A*/ u8 _1E2A;
    /*0x1E2B*/ u8 _1E2B;
        };
        /*0x0000*/ Unk37A8Minigame piranhaPanic;
        /*0x0000*/ Unk3520Minigame starDash;
    };
} MiniGameStruct; // size: 0x1E2C

extern MiniGameStruct g_Minigame;

typedef struct _BatterReachStruct {
    /*0x000*/ f32 HorizontalRangeNear;
    /*0x004*/ f32 HorizontalRangeFar;
    /*0x008*/ f32 VerticalRangeFront;
    /*0x00C*/ f32 VerticalRangeBack;
    /*0x010*/ f32 batOffsetFromBatterX;
    /*0x014*/ f32 batOffsetFromBatterZ;
    /*0x018*/ f32 BoxMoveSpeed;
    /*0x01C*/ f32 PitchingHeight;
    /*0x020*/ f32 TrimmedBat;
} BatterReachStruct; // size: 0x24

extern BatterReachStruct BatterHitbox[54];

extern u32 minigame_checkIfAIInputIs_Algorithmic_Or_ControllerBased(s8);

extern u8 swingSoundFrame[2][4];

extern struct {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    union {
        struct {
            /* 0x0C */ u32 _0C;
            /* 0x10 */ u32 _10;
            /* 0x14 */ u32 _14;
        };
        /* 0x0C */ u32 voices[3]; // m_sound's fn_3_90434 keys them off in a loop
    };
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1C; // written to after sndFXStartEx
    /* 0x20 */ s16 _20;
    /* 0x22 */ s16 _22;
    /* 0x24 */ s16 _24;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _28;
    /* 0x29 */ u8 _29;
    /* 0x2a */ u8 _2A;
    /* 0x2b */ u8 _2B;
    /* 0x2c */ u8 _2C;
    /* 0x2d */ u8 _2D;
    /* 0x2e */ u8 _2E;
    /* 0x2f */ u8 _2F;
    /* 0x30 */ u8 _30;
    /* 0x31 */ u8 _31;
    /* 0x32 */ u8 _32;
    /* 0x33 */ u8 _33;
    /* 0x34 */ u8 _34;
} lbl_3_common_bss_34C58; // size: 0x38

extern InputStruct g_Controls[];

typedef struct {
    /* 0x0 */ s16 _00;
    // A five-entry queue: rep_CC8 fills the first free slot, rep_16B8 shifts it
    union {
        /* 0x2 */ u8 queue[5];
        struct {
            /* 0x2 */ u8 _02;
            /* 0x3 */ u8 _03;
            /* 0x4 */ u8 _04;
            /* 0x5 */ u8 _05;
            /* 0x6 */ u8 _06;
        };
    };
    /* 0x7 */ u8 _07;
    /* 0x8 */ u8 _08;
} lbl_3_common_bss_32718_struct;

extern lbl_3_common_bss_32718_struct g_UnkSound_32718;

extern struct {
    /* 0x0 */ u8 moonShotCost;
    /* 0x1 */ u8 captainStarCost;
    /* 0x2 */ u8 nonCaptain_CaptainStarCost;
    /* 0x3 */ u8 regularStarCost;
} starPowerCosts;

typedef struct {
    /* 0x00 */ f32 aIDifficultyMultiplierArray[2];
    /* 0x08 */ f32 batterAIBoxPosXVelo;
    /* 0x0C */ f32 batterAIBoxPosZVelo;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 boxHorizontalPoint;
    /* 0x24 */ f32 boxVerticalPoint;
    /* 0x28 */ f32 batterAIDesiredXPosInBox;
    /* 0x2C */ f32 batterAIDesiredZPosInBox;
    /* 0x30 */ f32 batterAITrackBallPoorlyOffset;
    /* 0x34 */ f32 aIMoundLocationX;
    /* 0x38 */ f32 aiPitchCurveEndingX;
    /* 0x3C */ f32 _3C;
    /* 0x40 */ s16 AIFrameToBeginPitch;
    /* 0x42 */ u16 _42;
    /* 0x44 */ s16 _44;
    /* 0x46 */ u8 _46;
    /* 0x47 */ u8 _47;
    /* 0x48 */ u8 _48;
    /* 0x49 */ u8 _49;
    /* 0x4A */ u8 aIPitchType;
    /* 0x4B */ u8 aiPitchCurveType;
    /* 0x4C */ s8 aiPitchDirectionInput;
    /* 0x4D */ u8 pitchAIDelayCurveStart;
    /* 0x4E */ u8 nStarPitchesThrownThisAB;
    /* 0x4F */ u8 aIPerfectCharge;
    /* 0x50 */ u8 aIMoundLocationIndex;
    /* 0x51 */ u8 aIPitchDesiredEndingLocIndex;
    /* 0x52 */ u8 aIPitcherPickOffInd;
    /* 0x53 */ u8 always0_AIPickoffRelated;
    /* 0x54 */ u8 pitcherAIPitchDownTheMiddleInd;
    /* 0x55 */ u8 aIBatterDifficulty;
    /* 0x56 */ u8 batterAIPotentialSwingTypeForCurrentPitch;
    /* 0x57 */ u8 batterAIBuntPossibility;
    /* 0x58 */ u8 batterAIBuntInd;
    /* 0x59 */ u8 _59;
    /* 0x5A */ u8 batterAIInd9PrincessStarHit;
    /* 0x5B */ u8 batterAISwingInd;
    /* 0x5C */ u8 batterAI_GuessedPitchLocZone; // unsure
    /* 0x5D */ u8 batterAIZPosition;            // unsure
    /* 0x5E */ u8 batterAIPitchGuessed;
    /* 0x5F */ u8 batterAISwingEarly1OrLate2;
    /* 0x60 */ u8 batterAIInd8_FrameBtwn10And16;
    /* 0x61 */ u8 batterAILeftRightInput; // unsure
    /* 0x62 */ u8 batterAIUpDownInput;    // unsure
    /* 0x63 */ u8 frameToStartSwing;
    /* 0x64 */ u8 someNotAISwingInd;                      // unsure
    /* 0x65 */ u8 aISwingDecisionRelated_noSwingOverride; // unsure
    /* 0x66 */ s8 batterAIABStrat;
    /* 0x67 */ u8 _67;
    /* 0x68 */ u8 aIBatterTrackingCode;
    /* 0x69 */ u8 aIDesiredFrameToSwing;
    /* 0x6A */ u8 batterAIInd10_relatedToBoxPosPrePitch;
    /* 0x6B */ u8 _6B;
    /* 0x6C */ u8 lastPitchFramesUntilPitchGetsToBatter;
    /* 0x6D */ u8 lastPitchType;
    /* 0x6E */ u8 lastPitchBallLocZone;
    /* 0x6F */ u8 lastPitchMoundZone;
    /* 0x70 */ u8 _70;
    /* 0x71 */ u8 starRelated[2]; // star related
    /* 0x73 */ u8 _73;
    /* 0x74 */ u8 _74;
    /* 0x75 */ u8 batterAIStealIndicator;
    /* 0x76 */ u8 batterAIStealingStartFrame;
    /* 0x77 */ u8 _77;
    /* 0x78 */ u8 _78;
    /* 0x79 */ u8 _79[3];
    union {
        struct {
            /* 0x7C */ u8 _7C[4];
            /* 0x80 */ u8 _80[28];
            /* 0x9C */ u8 _9C[8];
            /* 0xA4 */ u8 _A4[8];
            /* 0xAC */ u8 _AC[8];
            /* 0xB4 */ u8 _B4;
            /* 0xB5 */ u8 _B5;
            /* 0xB6 */ u8 _B6;
            /* 0xB7 */ u8 _B7;
            /* 0xB8 */ u8 _B8;
            /* 0xB9 */ u8 _B9;
            /* 0xBA */ u8 _BA;
            /* 0xBB */ u8 _BB;
        };
        // Per-player state of the minigame fielder AI (rep_AC8's fn_3_2DDB4)
        struct {
            /* 0x7C */ VecXZ mgTarget[4];
            /* 0x9C */ s16 mgTimer[4];
            /* 0xA4 */ s16 mgDuration[4];
            /* 0xAC */ s16 mgAngle[4];
            /* 0xB4 */ u8 mgMode[4];
            /* 0xB8 */ u8 mgStep[4];
        };
    };
} AIStruct; // size 0xBC

extern AIStruct g_AiLogic;

extern s16 CaptainStarSwingBattingVerticalAngleRanges[12][5][2];
extern s16 NonCaptainStarSwingBattingVerticalAngleRanges[3][5][2];
extern s16 HitVertTrajRanges[2][5][5][2];
extern s16 bB_launchAngles[2][3];
extern s16 lbl_3_data_54F8[2][2];
typedef struct {
    u8  bottom, low, mid, high, top;
} trajZones;

extern trajZones bODTrajProbabilities[5];
extern trajZones ToyFieldBattingVerticalAngleRanges[3][2][2][5];
extern trajZones BattingVerticalAngleRangeProbabilities[3][2][2][5];

// Per hit type. _0[0..1] are power percentages and _0[2..3] are trajectory
// flags; each pair is indexed [0] with easy batting and [1] without. The code
// indexes _0 as one array (e.g. _0[3 - easyBatting]), and converts the power
// values to float as signed ints.
typedef struct {
    /* 0x00 */ s32 _0[4];
    /* 0x10 */ u32 _10;
} trajOptions_s;

typedef struct Unk3090Spline {
    /* 0x00 */ struct Unk3090CtrlPoint* _00;
    /* 0x04 */ s32 _04;
    /* 0x08 */ s32 _08;
    /* 0x0C */ Vec _0C;
    /* 0x18 */ struct Unk3090Key* _18;
    /* 0x1C */ s32 _1C;
    /* 0x20 */ s32 _20;
    /* 0x24 */ s32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ s32 _30;
    /* 0x34 */ s32 _34;
    /* 0x38 */ s32 _38;
    /* 0x3C */ s32 _3C;
    /* 0x40 */ s32 _40;
    /* 0x44 */ f32 _44;
} Unk3090Spline; // size: 0x48

typedef struct lbl_3_common_bss_DE94_s2 {
    /* 0x0000 */ s32* _0000;
    /* 0x0004 */ s32* _0004;
    /* 0x0008 */ s32 _0008;
    /* 0x000C */ s32 _000C;
    /* 0x0010 */ s32 _0010;
    /* 0x0014 */ s32 _0014;
    /* 0x0018 */ s32 _0018;
    // fn_3_FD51C resets 0x1C to 0x64 as one block
    union {
        struct {
            /* 0x001C */ struct Unk3090CtrlPoint* _001C;
            /* 0x0020 */ s32 _0020;
            /* 0x0024 */ u8 _0024[0x34 - 0x24];
            /* 0x0034 */ struct Unk3090Key* _0034;
            /* 0x0038 */ s32 _0038;
            /* 0x003C */ s32 _003C;
            /* 0x0040 */ u8 _0040[0x44 - 0x40];
            /* 0x0044 */ s32 _0044;
            /* 0x0048 */ u8 _0048[0x64 - 0x48];
        };
        /* 0x001C */ Unk3090Spline _001C_s;
    };
    /* 0x0064 */ Vec _0064;
    /* 0x0070 */ u8 _0070[0x88 - 0x70];
    /* 0x0088 */ Vec _0088;
    /* 0x0094 */ u8 _0094[0x98 - 0x94];
    /* 0x0098 */ Vec* _0098;
    /* 0x009C */ struct Unk3090SrcKey* _009C;
    /* 0x00A0 */ f32 _00A0;
    /* 0x00A4 */ f32 _00A4;
    /* 0x00A8 */ f32 _00A8;
    /* 0x00AC */ Vec _00AC;
    /* 0x00B8 */ Vec _00B8;
    /* 0x00C4 */ Vec _00C4;
    /* 0x00D0 */ Vec _00D0;
    /* 0x00DC */ Vec _00DC;
    /* 0x00E8 */ Vec _00E8;
    /* 0x00F4 */ u8 _00F4[0x100 - 0xF4];
    /* 0x0100 */ f32 _0100;
    /* 0x0104 */ f32 _0104;
    /* 0x0108 */ f32 _0108;
    /* 0x010C */ f32 _010C;
    /* 0x0110 */ f32 _0110;
    /* 0x0114 */ f32 _0114;
    /* 0x0118 */ u32 _0118;
    /* 0x011C */ u32 _011C;
    /* 0x0120 */ s32 _0120;
    /* 0x0124 */ s32 _0124;
    /* 0x0128 */ s32 _0128[512];
    /* 0x0928 */ s32 _0928;
    /* 0x092C */ s32 _092C;
    /* 0x0930 */ u8 _0930[0x934 - 0x930];
    /* 0x0934 */ s32 _0934;
    /* 0x0938 */ s32 _0938;
    /* 0x093C */ s32 _093C;
    /* 0x0940 */ s16 _0940;
    /* 0x0942 */ s16 _0942;
    /* 0x0944 */ s16 _0944;
    /* 0x0946 */ s16 _0946;
    /* 0x0948 */ s16 _0948;
    /* 0x094A */ s16 _094A;
    /* 0x094C */ s16 _094C;
    /* 0x094E */ s16 _094E;
    /* 0x0950 */ s16 _0950;
    /* 0x0952 */ u8 _0952[0x954 - 0x952];
    /* 0x0954 */ s16 _0954;
    /* 0x0956 */ s16 _0956;
    /* 0x0958 */ s16 _0958;
    /* 0x095A */ s16 _095A;
    /* 0x095C */ u8 _095C[0x95E - 0x95C];
    /* 0x095E */ s16 _095E;
    /* 0x0960 */ s16 _0960;
    /* 0x0962 */ s16 _0962;
    /* 0x0964 */ u8 _0964[0x96C - 0x964];
    /* 0x096C */ s16 _096C[4];
    /* 0x0974 */ s16 _0974;
    /* 0x0976 */ s16 _0976;
    /* 0x0978 */ u8 _0978[0x97C - 0x978];
    /* 0x097C */ s16 _097C;
    /* 0x097E */ u8 _097E[0x984 - 0x97E];
    /* 0x0984 */ s16 _0984;
    /* 0x0986 */ s16 _0986;
    /* 0x0988 */ s16 _0988;
    /* 0x098A */ u8 _098A[0x990 - 0x98A];
    /* 0x0990 */ struct Unk3090Track* _0990;
    /* 0x0994 */ u8 _0994[0x99B - 0x994];
    /* 0x099B */ u8 _099B[4];
    /* 0x099F */ u8 _099F;
    /* 0x09A0 */ u8 _09A0[0x9A7 - 0x9A0];
    /* 0x09A7 */ u8 _09A7;
    /* 0x09A8 */ u8 _09A8;
    /* 0x09A9 */ u8 _09A9;
    /* 0x09AA */ u8 _09AA;
    /* 0x09AB */ u8 _09AB;
    /* 0x09AC */ u8 _09AC;
    /* 0x09AD */ u8 _09AD;
    /* 0x09AE */ u8 _09AE;
    /* 0x09AF */ u8 _09AF;
    /* 0x09B0 */ u8 _09B0;
    /* 0x09B1 */ u8 _09B1;
    /* 0x09B2 */ u8 _09B2;
    /* 0x09B3 */ u8 _09B3;
    /* 0x09B4 */ u8 _09B4;
    /* 0x09B5 */ u8 _09B5;
    /* 0x09B6 */ u8 _09B6;
    /* 0x09B7 */ u8 _09B7;
    /* 0x09B8 */ u8 _09B8;
    /* 0x09B9 */ u8 _09B9;
    /* 0x09BA */ u8 _09BA[0x9BC - 0x9BA];
} lbl_3_common_bss_DE94_s2; // size: 0x9BC

typedef struct {
    /* 0x000 */ s16 _0000;
    /* 0x002 */ u16 _0002;
    /* 0x004 */ s16 _0004[3];
    /* 0x00A */ s16 _000A[2];
    /* 0x00E */ s16 _000E;
    /* 0x010 */ s16 _0010;
    /* 0x012 */ u8 _0012;
    /* 0x013 */ u8 _0013;
    /* 0x014 */ u8 _0014;
    /* 0x015 */ u8 _0015;
    artificial_padding(0x15, 0x18, u8);
    /* 0x018 */ VecXYZ _0018;
    /* 0x018 */ VecXYZ _0024;
    /* 0x030 */ VecXYZ _030;
    /* 0x03C */ VecXYZ _03C[10];
    /* 0x0B4 */ VecXYZ _0B4;
    /* 0x0C0 */ f32 _0C0;
    /* 0x0C0 */ VecXYZ _0C4;
    /* 0x0D0 */ f32 _0D0;
    /* 0x0D4 */ f32 _0D4;
    /* 0x0D8 */ f32 _0D8;
    /* 0x0DC */ f32 _0DC;
    /* 0x0E0 */ s16 _0E0;
    /* 0x0E2 */ u8 _0E2;
    /* 0x0E2 */ u8 _0E3;
    /* 0x0E4 */ VecXYZ _0E4;
    /* 0x0F0 */ VecXYZ _0F0;
    /* 0x0FC */ VecXYZ _0FC;
    /* 0x108 */ VecXYZ _108;
    /* 0x114 */ f32 _114;
    /* 0x118 */ s16 _118;
    /* 0x11A */ s16 _11A;
    /* 0x11C */ u8 _11C;
    artificial_padding(0x11C, 0x120, u8);
    // rep_3090 keeps one camera-script block per player here and points lbl_3_common_bss_DE94
    // at the current one; other units name single fields of the blocks
    union {
        struct {
            u8 __0x1b4padding[0x1B4 - 0x120];
            /* 0x1B4 */ void* _1B4;
            artificial_padding(0x1b4, 0xa50, void*);
            /* 0xA50 */ int _A50;
            artificial_padding(0xa50, 0xa72, int);
            /* 0xA72 */ s16 _A72;
            /* 0xA74 */ s16 _A74;
            /* 0xA76 */ s16 _A76;
            /* 0xA78 */ s16 _A78;
            /* 0xA7A */ s16 _A7A;
            /* 0xA7C */ s16 _A7C;
            /* 0xA7E */ s16 _A7E;
            /* 0xA80 */ s16 _A80;
            /* 0xA82 */ s16 _A82;
            /* 0xA84 */ s16 _A84[4];
            /* 0xA8C */ s16 _A8C[4];
            /* 0xA94 */ s16 _A94;
            /* 0xA96 */ s16 _A96;
            /* 0xA98 */ s16 _A98;
            /* 0xA9A */ s16 _A9A;
            /* 0xA9C */ s16 _A9C;
            /* 0xA9E */ s16 _A9E;
            /* 0xAA0 */ s16 _AA0;
            /* 0xAA2 */ s16 _AA2;
            /* 0xAA4 */ s16 _AA4;
            /* 0xAA6 */ s16 _AA6;
            /* 0xAA8 */ u16 _AA8;
            /* 0xAAA */ u16 _AAA;
            /* 0xAAC */ u16 _AAC;
            /* 0xAAE */ u16 _AAE;
            /* 0xAB0 */ void* _AB0;
            /* 0xAB5 */ u8 _AB4;
            /* 0xAB5 */ u8 _AB5;
            /* 0xAB6 */ u8 _AB6;
            /* 0xAB7 */ u8 _AB7;
            /* 0xAB8 */ u8 _AB8;
            /* 0xAB9 */ u8 _AB9;
            /* 0xABA */ u8 _ABA;
            /* 0xABB */ u8 _ABB[4];
            /* 0xABF */ u8 _ABF;
            /* 0xAC0 */ u8 _AC0[4];
            /* 0xAC4 */ u8 _AC4;
            /* 0xAC5 */ u8 _AC5;
            /* 0xAC6 */ u8 _AC6;
            artificial_padding(0xac6, 0xac8, u8);
            /* 0xAC8 */ u8 _AC8;
            /* 0xAC8 */ u8 _AC9;
            /* 0xAC8 */ u8 _ACA;
            artificial_padding(0xaca, 0xad8, u8);
            /* 0xAD8 */ u8 _AD8;
            artificial_padding(0xad8, 0x146c, u8);
            /* 0x146C */ void* _146C;
            u8 __0x14a8padding[0x14A8 - 0x1470];
        };
        /* 0x120 */ lbl_3_common_bss_DE94_s2 _120[2];
    };
    u8 __0x2810padding[0x2810 - 0x14A8];
    /* 0x2810 */ s16 _2810;
    /* 0x2812 */ s16 _2812;
    /* 0x2814 */ s16 _2814;
    /* 0x2816 */ s16 _2816;
    /* 0x2818 */ u8 _2818;
    /* 0x2819 */ u8 _2819;
    /* 0x281A */ u8 _281A;
    /* 0x281C */ VecXYZ _281C;
    /* 0x2828 */ VecXYZ _2828;
    /* 0x2834 */ f32 _2834;
    /* 0x2838 */ s16 _2838;
    /* 0x283A */ s16 _283A;
    /* 0x283C */ s16 _283C;
    /* 0x283E */ u8 _283E;
    /* 0x283F */ u8 _283F;
    /* 0x2840 */ VecXYZ _2840;
    /* 0x284C */ VecXYZ _284C;
    /* 0x2858 */ VecXYZ _2858;
    artificial_padding(0x2860, 0x2870, f32);
    /* 0x2870 */ f32 _2870;
    /* 0x2874 */ f32 _2874;
    /* 0x2878 */ f32 _2878;
    /* 0x287C */ f32 _287C;
    /* 0x2870 */ f32 _2880;
    /* 0x2884 */ VecXYZ _2884;
    /* 0x2890 */ VecXYZ _2890;
    /* 0x289E */ s16 _289C;
    /* 0x289E */ s16 _289E;
    /* 0x28A0 */ s16 _28A0;
    artificial_padding(0x28A0, 0x28a6, s16);
    /* 0x28A6 */ u8 _28A6;
    /* 0x28A7 */ u8 _28A7;
    /* 0x28A8 */ u8 _28A8;
    /* 0x28A9 */ u8 _28A9;
} inMemCamera;

extern inMemCamera *g_pCamera;
extern inMemCamera g_Camera;

typedef struct {
    /* 0x00 */ int strikes;
    /* 0x04 */ int balls;
    /* 0x08 */ int outs;
    /* 0x0C */ int storedOuts;
    /* 0x10 */ int forcedOutToEndInningInd; // unsure
    /* 0x14 */ int allForcedRunnersReachedTheirBaseInd;
    /* 0x18 */ s16 runnerIndexForEachOutThisPitch[3];
    /* 0x1E */ s16 _1E;
    /* 0x20 */ u8 GameControls_StrikeBallBitVector;
    /* 0x21 */ u8 stateRelated;
} inMemStrikes; // size: 0x24

extern inMemStrikes g_Strikes;

typedef struct {
    /* 0x0 */ u8 _0[3];
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
} FieldingLogicFielder; // size 0x6

typedef struct {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ s16 _0C;
    /* 0x0E */ s16 _0E;
    /* 0x10 */ s16 _10;
    /* 0x12 */ s16 _12;
    /* 0x14 */ s16 _14;
    /* 0x16 */ s16 _16;
    /* 0x18 */ s16 _18;
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B;
} FieldingLogicEntry; // size 0x1C

typedef struct {
    /* 0x0 */ s16 _0;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
} FieldingLogic08C;

typedef struct {
    /* 0x000 */ FieldingLogicEntry _000[4];
    /* 0x070 */ FieldingLogicEntry* _070;
    /* 0x074 */ FieldingLogicFielder _074[4];
    /* 0x08C */ FieldingLogic08C* _08C;
    /* 0x090 */ Vec _090;
    /* 0x09C */ u8 _09C[0xAE - 0x9C];
    /* 0x0AE */ s16 _0AE;
    /* 0x0B0 */ s16 _0B0;
    /* 0x0B2 */ s16 _0B2;
    /* 0x0B4 */ s16 _0B4;
    /* 0x0B6 */ s16 _0B6;
    /* 0x0B8 */ s16 _0B8;
    /* 0x0BA */ s16 _0BA;
    /* 0x0BC */ s16 _0BC;
    /* 0x0BE */ s16 _0BE;
    /* 0x0C0 */ s16 _0C0;
    /* 0x0C2 */ s16 _0C2;
    /* 0x0C4 */ s16 _0C4;
    /* 0x0C6 */ s16 _0C6;
    /* 0x0C8 */ s16 _0C8;
    /* 0x0CA */ s16 _0CA;
    /* 0x0CC */ s16 _0CC;
    /* 0x0CE */ s16 _0CE;
    /* 0x0D0 */ s16 _0D0[4];
    /* 0x0D8 */ s16 _0D8;
    /* 0x0DA */ s16 _0DA;
    /* 0x0DC */ s16 _0DC;
    /* 0x0DE */ s16 _0DE;
    /* 0x0E0 */ s16 _0E0;
    /* 0x0E2 */ s16 _0E2;
    /* 0x0E4 */ s16 _0E4;
    /* 0x0E6 */ s16 _0E6;
    /* 0x0E8 */ s16 _0E8;
    /* 0x0EA */ s16 _0EA;
    /* 0x0EC */ s16 _0EC;
    /* 0x0EE */ s16 _0EE;
    /* 0x0F0 */ s16 _0F0;
    /* 0x0F2 */ s16 _0F2;
    /* 0x0F4 */ s16 _0F4;
    /* 0x0F6 */ s16 _0F6;
    /* 0x0F8 */ u8 _0F8[9];
    /* 0x101 */ u8 _101[4];
    /* 0x105 */ u8 playerAtMoundCutoffLocation;
    /* 0x106 */ u8 throwSpeedType;
    /* 0x107 */ u8 _107;
    /* 0x108 */ u8 _108;
    /* 0x109 */ u8 _109;
    /* 0x10A */ u8 _10A;
    /* 0x10B */ u8 _10B;
    /* 0x10C */ u8 _10C;
    /* 0x10D */ u8 _10D;
    /* 0x10E */ u8 _10E;
    /* 0x10F */ u8 _10F;
    /* 0x110 */ u8 _110;
    /* 0x111 */ u8 _111;
    /* 0x112 */ u8 _112;
    /* 0x113 */ u8 _113;
    /* 0x114 */ u8 _114;
    /* 0x115 */ s8 _115;
    /* 0x116 */ u8 _116;
    /* 0x117 */ u8 _117;
    /* 0x118 */ u8 _118;
    /* 0x119 */ u8 _119;
    /* 0x11A */ u8 _11A;
    /* 0x11B */ u8 _11B;
    /* 0x11C */ u8 _11C;
    /* 0x11D */ u8 _11D;
    /* 0x11E */ u8 _11E;
    /* 0x11F */ u8 _11F;
    /* 0x120 */ u8 _120;
    /* 0x121 */ s8 _121;
    /* 0x122 */ u8 _122;
    /* 0x123 */ u8 _123;
    /* 0x124 */ u8 _124;
    /* 0x125 */ s8 _125;
    /* 0x126 */ s8 _126;
    /* 0x127 */ s8 _127;
    /* 0x128 */ u8 _128;
    /* 0x129 */ u8 _129;
    /* 0x12A */ u8 _12A;
    /* 0x12B */ u8 _12B;
    /* 0x12C */ u8 _12C;
    /* 0x12D */ u8 _12D;
    /* 0x12E */ u8 _12E;
    /* 0x12F */ u8 _12F;
    /* 0x130 */ u8 _130;
    /* 0x131 */ u8 _131;
    /* 0x132 */ u8 _132;
    /* 0x133 */ u8 _133;
    /* 0x134 */ s8 _134;
    /* 0x135 */ u8 _135;
    /* 0x136 */ u8 _136;
    /* 0x137 */ u8 _137;
    /* 0x138 */ u8 _138;
    /* 0x139 */ u8 _139;
    /* 0x13A */ u8 _13A;
    /* 0x13B */ u8 _13B;
    /* 0x13C */ u8 _13C;
    /* 0x13D */ u8 _13D;
    /* 0x13E */ u8 _13E;
    /* 0x13F */ u8 _13F;
    /* 0x140 */ u8 _140;
    /* 0x141 */ u8 _141;
    /* 0x142 */ u8 _142;
    /* 0x143 */ u8 _143;
    /* 0x144 */ u8 _144;
    /* 0x145 */ u8 _145;
    /* 0x146 */ u8 _146;
    /* 0x147 */ u8 _147;
    /* 0x148 */ u16 _148;
    /* 0x14A */ u16 _14A;
    /* 0x14C */ u16 _14C;
    /* 0x14E */ u8 _14E;
    /* 0x14F */ u8 _14F;
} g_FieldingLogic_s; // size 0x150

extern g_FieldingLogic_s g_FieldingLogic;

// Copies of the game state that a replay restores
typedef struct {
    /* 0x0000 */ GameControlsStruct gameLogic;
    /* 0x0158 */ inMemStrikes strikes;
    /* 0x017C */ InMemScores scores;
    /* 0x0244 */ InMemBallType ball;
    /* 0x1E3C */ InMemPitcherType pitcher;
    /* 0x1FB4 */ InMemBatterType batter;
    /* 0x2064 */ AIStruct aiLogic;
    /* 0x2120 */ g_FieldingLogic_s fieldingLogic;
    /* 0x2270 */ InMemRunningLogic runningLogic;
    /* 0x2290 */ UnkAC8Fielder fielders[PLAYERS_PER_TEAM];
    /* 0x3838 */ InMemRunnerType runners[4];
    /* 0x3D88 */ u8 _3D88[0x6];
    /* 0x3D8E */ u8 _3D8E[0x4];
    /* 0x3D92 */ u8 _3D92[0xE];
    /* 0x3DA0 */ u8 _3DA0[0x14];
    /* 0x3DB4 */ u8 _3DB4[0x2F4];
    /* 0x40A8 */ u8 _40A8[0x80];
    /* 0x4128 */ u8 _4128[0x2AC];
    /* 0x43D4 */ u8 _43D4[0x21C];
} ReplayState; // size: 0x45F0

typedef struct {
    /* 0x0000 */ f32 _00[7];
    /* 0x001C */ s16 _1C;
    /* 0x001E */ s16 _1E;
    /* 0x0020 */ s16 _20;
    /* 0x0022 */ u8 _22[0x24 - 0x22];
    /* 0x0024 */ s32 playFrameCounter;
    /* 0x0028 */ s16 _28;
    /* 0x002A */ s16 _2A;
    /* 0x002C */ s16 _2C;
    /* 0x002E */ s16 _2E;
    /* 0x0030 */ s16 _30;
    /* 0x0032 */ s16 _32;
    /* 0x0034 */ s16 _34;
    /* 0x0036 */ u8 replayInd;
    /* 0x0037 */ u8 _37;
    /* 0x0038 */ u8 _38;
    /* 0x0039 */ u8 _39;
    /* 0x003A */ u8 _3A;
    /* 0x003B */ u8 _3B;
    /* 0x003C */ u8 _3C;
    /* 0x003D */ u8 _3D;
    /* 0x003E */ u8 _3E;
    /* 0x003F */ u8 _3F[2];
    artificial_padding(0x40, 0x44, u8);
    /* 0x0044 */ ReplayState _44;
} g_Stats_s; // size: 0x4634

// 0x8088a7e4
extern g_Stats_s g_Stats;

typedef struct {
    /* 0x0 */ s16 _0;
    /* 0x2 */ s16 _2;
    /* 0x4 */ s16 _4;
    /* 0x06 */ s16 _06[5];
    /* 0x10 */ s8 _10[5][3];
    /* 0x1F */ s8 _1F;
    /* 0x20 */ s16 _20;
    /* 0x22 */ s8 _22;
    /* 0x23 */ s8 _23;
    /* 0x24 */ u8 _24;
    /* 0x25 */ s8 _25;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
    /* 0x28 */ u8 _28[3];
    /* 0x2B */ u8 _2B[0x32 - 0x2B];
    /* 0x32 */ s16 _32;
    /* 0x34 */ s16 _34;
    /* 0x36 */ u8 _36[5];
    /* 0x3B */ s8 _3B;
    /* 0x3C */ u8 _3C;
    /* 0x3D */ s8 _3D;
    /* 0x3E */ u8 _3E;
    /* 0x3F */ u8 _3F;
    /* 0x40 */ u8 _40;
    /* 0x41 */ u8 _41;
    /* 0x42 */ u8 _42;
    /* 0x43 */ u8 _43;
    /* 0x44 */ s16 _44[2];
    /* 0x48 */ s16 _48[2];
    /* 0x4C */ s16 _4C[2];
    /* 0x50 */ s16 _50[2][2];
    /* 0x58 */ s16 _58[2][2];
    /* 0x60 */ u8 _60;
    /* 0x61 */ u8 _61;
    /* 0x62 */ u8 _62;
    /* 0x63 */ u8 _63[2];
    /* 0x65 */ u8 _65[2];
    /* 0x67 */ u8 _67[2];
    /* 0x69 */ u8 _69[2][10];
    /* 0x7D */ u8 _7D[0x8A - 0x7D];
    /* 0x8A */ u8 _8A;
    /* 0x8B */ u8 _8B;
} lbl_3_common_bss_32A94_s; // size: 0x8C

extern lbl_3_common_bss_32A94_s lbl_3_common_bss_32A94;

typedef struct {
    lbl_3_common_bss_DE94_s2* _0000;
} lbl_3_common_bss_DE94_s; // size: 0x2AF4

extern lbl_3_common_bss_DE94_s lbl_3_common_bss_DE94;

extern trajOptions_s hitTrajOptions[]; 
extern s16 toyFieldHitVertTraj[2][5][5][2];
extern s16 bODHitVertTraj[5][5][2];
extern s16 HitVertTrajRanges[2][5][5][2];

extern BOOL getAnimRelatedCoordinates(int, int, VecXYZ*);
extern u32 playSoundEffect(int);
extern void fn_3_5ED98(void);
extern int RandomIndexFromWeights(u8* weights, int count);
extern void fn_3_FBDAC(int);
extern void fn_3_FBE24(void);

#endif // !__UNKNOWN_HOMES_H_
