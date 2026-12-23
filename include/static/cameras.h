#ifndef __STATIC_CAMERAS_H_
#define __STATIC_CAMERAS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "static/UnknownHomes_Static.h"

typedef struct CameraSet {
    /* 0x000 */ CameraView cams[2];
    /* 0x150 */ CameraView cams2[2];
} CameraSet;

typedef struct CameraCtrl {
    /* 0x00 */ Vec _00;
    /* 0x0C */ Vec _0C;
    /* 0x18 */ u8 _18[0x24 - 0x18];
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2C;
    /* 0x30 */ u8 _30[0x3C - 0x30];
    /* 0x3C */ u8 _3C;
    /* 0x3D */ u8 _3D;
#ifdef __MWERKS__
    // MWLD includes the following CameraSet in the first common allocation.
    /* 0x3E */ u8 _3E[2];
    /* 0x40 */ u8 reserved[sizeof(CameraSet)];
#endif
} CameraCtrl;

extern CameraSet gCameras;
extern CameraCtrl lbl_803C60BC;

s32 GetCurrentCamera(void);
void SetCurrentCamera(s32 idx);
CameraView* GetCameraSnapshot(s32 idx);
void SetNumScreenViews(s32 mode);
s32 GetNumScreenViews(void);
s32 IsPointInView(Vec* pos);
void ClearCameraSetupHook(void);
void WorldToScreen(f32 x, f32 y, f32 z, s16* screenX, s16* screenY);
void SetupCameras(void);
void ResetCameras(void);
void possiblyTransitionBlackScreen(void);

#endif // !__STATIC_CAMERAS_H_
