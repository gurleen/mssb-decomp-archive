#include "static/static_8005268C.h"
#include "C3/frustum.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "math.h"
#include "string.h"

extern struct CamTask {
    /* 0x00 */ void (*func)(void);
}* gCurrentTask;
extern void makeLookAtMatrix(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target);
extern void ViewMtxApplyAspect(Mtx src, Mtx dst);
extern void SpaniSetZoom(f32 zoom);
s32 gCurrentCamera;
SetCameraSetupHook_parameter gCameraSetupHook;

s32 gNumScreenViews = 1;

static void resetCameraOffsets(void);
static f32 frustumHalfWidth(f32 scale);

// .text:0x80052F98 size:0x238
void possiblyTransitionBlackScreen(void) {
    camera_803c639c_s* cam;
    s32 i;
    f32 scale;

    gNumScreenViews = 1;
    for (i = 0; i < 2; i++) {
        cam = &gCameras.cams[i];
        cam->eye.x = 0.0f;
        cam->eye.y = -1.0f;
        cam->eye.z = -5.0f;
        cam->target.x = 0.0f;
        cam->target.y = -1.0f;
        cam->target.z = -4.0f;
        cam->Up.x = 0.0f;
        cam->Up.y = 1.0f;
        cam->Up.z = 0.0f;
        cam->zoom = 1.0f;
        scale = 1.0f / cam->zoom;
        C_MTXFrustum(cam->proj, -0.175f * scale, 0.175f * scale, frustumHalfWidth(scale), -0.25f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
    }
    lbl_803C60BC._00.x = 0.0f;
    lbl_803C60BC._00.y = -1.0f;
    lbl_803C60BC._00.z = 0.0f;
    lbl_803C60BC._0C.x = 0.0f;
    lbl_803C60BC._0C.y = -1.0f;
    lbl_803C60BC._0C.z = 1.0f;
    lbl_803C60BC._24 = -3.1415927f;
    resetCameraOffsets();
    lbl_803C60BC._3C = 1;
    lbl_803C60BC._3D = 0;
    gCameraSetupHook = 0;
    gCurrentTask->func = SetupCameras;
}

// .text:0x80052D70 size:0x228
void ResetCameras(void) {
    camera_803c639c_s* cam;
    s32 i;
    f32 scale;

    gNumScreenViews = 1;
    for (i = 0; i < 2; i++) {
        cam = &gCameras.cams[i];
        cam->eye.x = 0.0f;
        cam->eye.y = -1.0f;
        cam->eye.z = -5.0f;
        cam->target.x = 0.0f;
        cam->target.y = -1.0f;
        cam->target.z = -4.0f;
        cam->Up.x = 0.0f;
        cam->Up.y = 1.0f;
        cam->Up.z = 0.0f;
        cam->zoom = 1.0f;
        scale = 1.0f / cam->zoom;
        C_MTXFrustum(cam->proj, -0.175f * scale, 0.175f * scale, frustumHalfWidth(scale), -0.25f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
    }
    lbl_803C60BC._00.x = 0.0f;
    lbl_803C60BC._00.y = -1.0f;
    lbl_803C60BC._00.z = 0.0f;
    lbl_803C60BC._0C.x = 0.0f;
    lbl_803C60BC._0C.y = -1.0f;
    lbl_803C60BC._0C.z = 1.0f;
    lbl_803C60BC._24 = -3.1415927f;
    resetCameraOffsets();
    lbl_803C60BC._3C = 1;
    lbl_803C60BC._3D = 0;
    gCameraSetupHook = 0;
}

// .text:0x80052968 size:0x408
void SetupCameras(void) {
    camera_803c639c_s* cam;
    MtxPtr view1;
    MtxPtr view0;
    f32 scale;

    if (gNumScreenViews == 1) {
        if (gCameraSetupHook != NULL) {
            gCameraSetupHook(&gCameras.cams[0]);
        }
        makeLookAtMatrix(gCameras.cams[0].view, &gCameras.cams[0].eye, &gCameras.cams[0].Up, &gCameras.cams[0].target);
        scale = 1.0f / gCameras.cams[0].zoom;
        C_MTXFrustum(gCameras.cams[0].proj, -0.175f * scale, 0.175f * scale, frustumHalfWidth(scale), -0.25f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
        ViewMtxApplyAspect(gCameras.cams[0].view, gCameras.cams[0].view);
        scale = 1.0f / gCameras.cams[0].zoom;
        C_MTXFrustum(gCameras.cams[0].proj, -0.175f * scale, 0.175f * scale, frustumHalfWidth(scale), -0.25f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
    } else if (gNumScreenViews == 2) {
        if (gCameraSetupHook != NULL) {
            gCameraSetupHook(&gCameras.cams[1]);
        }
        cam = &gCameras.cams[1];
        view1 = cam->view;
        makeLookAtMatrix(view1, &cam->eye, &cam->Up, &cam->target);
        scale = 1.0f / gCameras.cams[1].zoom;
        C_MTXFrustum(cam->proj, -0.175f * scale, 0.175f * scale, frustumHalfWidth(scale), -0.25f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
        ViewMtxApplyAspect(view1, view1);
        scale = 1.0f / gCameras.cams[1].zoom;
        C_MTXFrustum(cam->proj, -0.175f * scale, 0.175f * scale, 0.375f * scale, -0.125f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(1, -240.0f * scale, 240.0f * scale, -160.0f * scale, 160.0f * scale, -512.0f, -1.0f, 1280.0f);
        if (gCameraSetupHook != NULL) {
            gCameraSetupHook(&gCameras.cams[0]);
        }
        view0 = gCameras.cams[0].view;
        makeLookAtMatrix(view0, &gCameras.cams[0].eye, &gCameras.cams[0].Up, &gCameras.cams[0].target);
        scale = 1.0f / gCameras.cams[0].zoom;
        C_MTXFrustum(gCameras.cams[0].proj, -0.175f * scale, 0.175f * scale, frustumHalfWidth(scale), -0.25f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -320.0f * scale, 320.0f * scale, -512.0f, -1.0f, 1280.0f);
        ViewMtxApplyAspect(view0, view0);
        scale = 1.0f / gCameras.cams[0].zoom;
        C_MTXFrustum(gCameras.cams[0].proj, -0.175f * scale, 0.175f * scale, 0.125f * scale, -0.375f * scale, 1.0f, 512.0f);
        CullViewSetFrustum(0, -240.0f * scale, 240.0f * scale, -160.0f * scale, 160.0f * scale, -512.0f, -1.0f, 1280.0f);
    }
    memcpy(gCameras.cams2, gCameras.cams, sizeof(gCameras.cams));
    SpaniSetZoom(gCameras.cams[0].zoom);
}

// .text:0x800528C0 size:0xA8
void WorldToScreen(f32 x, f32 y, f32 z, s16* screenX, s16* screenY) {
    Vec v;
    f32 halfWidth = 320.0f;
    f32 halfHeight = 224.0f;

    v.x = x;
    v.y = y;
    v.z = z;
    PSMTXMultVec(gCameras.cams[0].view, &v, &v);
    PSMTX44MultVec(gCameras.cams[0].proj, &v, &v);
    *screenX = v.x * halfWidth + halfWidth;
    *screenY = -v.y * halfHeight + halfHeight;
}

// .text:0x800528B4 size:0xC
void ClearCameraSetupHook(void) {
    gCameraSetupHook = 0;
}

// .text:0x800528AC size:0x8
void SetCameraSetupHook(SetCameraSetupHook_parameter arg) {
    gCameraSetupHook = arg;
}

// .text:0x800527C4 size:0xE8
s32 IsPointInView(Vec* pos) {
    Vec v;

    v.x = pos->x;
    v.y = -fabs(pos->y);
    v.z = pos->z;
    PSMTXMultVec(gCameras.cams[0].view, &v, &v);
    PSMTX44MultVec(gCameras.cams[0].proj, &v, &v);
    return !((v.x > 1.0f) | (v.x < -1.0f) | (v.y > 1.0f) | (v.y < -1.0f) | (v.z > 0.0f) | (v.z < -1.0f));
}

// .text:0x800527BC size:0x8
s32 GetNumScreenViews(void) {
    return gNumScreenViews;
}

// .text:0x80052798 size:0x24
void SetNumScreenViews(s32 mode) {
    if (mode < 1) {
        mode = 1;
    } else if (mode > 2) {
        mode = 2;
    }
    gNumScreenViews = mode;
}

// .text:0x80052768 size:0x30
camera_803c639c_s* fn_80052768_getCamera(int idx) {
    if (idx < 0) {
        idx = 0;
    } else if (idx >= 2) {
        idx = 1;
    }
    return &gCameras.cams[idx];
}

// .text:0x80052734 size:0x34
camera_803c639c_s* GetCameraSnapshot(s32 idx) {
    if (idx < 0) {
        idx = 0;
    } else if (idx >= 2) {
        idx = 1;
    }
    return &gCameras.cams2[idx];
}

// .text:0x80052694 size:0xA0
void SetCurrentCamera(s32 idx) {
    if (idx < 0) {
        idx = 0;
    } else if (idx >= 2) {
        idx = 1;
    }
    gCurrentCamera = idx;
    GXSetProjection(gCameras.cams2[idx].proj, GX_PERSPECTIVE);
    if (gNumScreenViews == 1) {
        GXSetScissor(0, 0, 640, 448);
    } else if (gNumScreenViews == 2) {
        GXSetScissor(idx * 320, 0, 320, 448);
    }
}

// .text:0x8005268C size:0x8
s32 GetCurrentCamera(void) {
    return gCurrentCamera;
}

// GC/2.6 emits these two constants before the projection tests and inlines both helpers.
static f32 frustumHalfWidth(f32 scale) {
    return 0.25f * scale;
}

static void resetCameraOffsets(void) {
    lbl_803C60BC._28 = 0.0f;
    lbl_803C60BC._2C = 0.0f;
}
