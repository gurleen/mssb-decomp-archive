#include "challenge/work.h"
#include "challenge/sound.h"

// MWCC emits BSS in reverse declaration order. The unreferenced spans
// are separate from the records accessed by the Challenge code.
#ifdef __MWERKS__
#define KEEP_STORAGE __declspec(export)
#else
#define KEEP_STORAGE
#endif

AnimClip lbl_1_common_bss_4C6F8[5];
#ifdef __MWERKS__
// The first common allocation includes the size of the five clips.
KEEP_STORAGE u8 lbl_1_common_bss_4C6D0[sizeof(lbl_1_common_bss_4C6F8)];
#endif
AnimSub lbl_1_common_bss_4BC30[85];
KEEP_STORAGE u8 lbl_1_common_bss_49AC8[0x2168];
ChallengeSoundMenu lbl_1_common_bss_49A78;
ChallengeSoundState lbl_1_common_bss_49994;
ChallengeEmitterParams lbl_1_common_bss_49980;
ChallengeListenerParams lbl_1_common_bss_49970;
KEEP_STORAGE u8 lbl_1_common_bss_476A8[0x22C8];
ChallengeFlags lbl_1_common_bss_47698;
