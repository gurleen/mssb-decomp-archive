#include "static/selection_state.h"
#include "static/voice_state.h"
#include "static/static_8005268C.h"
#include "static/static_80062578.h"

// MWCC emits these globals in reverse declaration order. The first object
// in each of three common groups has extra space. See docs/common_bss.md.
TeamSelection gTeamPicks;
LoopSounds gLoopSounds;
PadLock gPadStep;
PadLockCounts lbl_803C663C;
CameraSet gCameras;
CameraCtrl lbl_803C60BC;
CrowdState gCharSelectGrid;
VoiceState gMessageWindow;
ModeSelect lbl_803C5F04;
ModeFlags lbl_803C5EF8;
ModeCursors lbl_803C5EE0;
