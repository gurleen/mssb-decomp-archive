#include "game/UnknownHomes_Game.h"
#include "C3/frustum.h"
#include "header_rep_data.h"
#include "menus/rep_10C0.h"
#include "menus/camera.h"
#include "menus/work.h"
#include "menus/rep_08E8.h"
#include "menus/rep_0B08.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/pad.h"
#include "Dolphin/vec.h"
#include "string.h"
#include "static/model.h"

// A camera preset: position, target, angles and zoom
typedef struct CameraPreset10C0 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec target;
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1C;
    /* 0x20 */ f32 _20;
} CameraPreset10C0; // size: 0x24

extern CameraPreset10C0 lbl_2_data_38E0[20];
extern CameraBlend10C0 lbl_2_data_3BB0[3];

extern void makeLookAtMatrix(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target);

// .text:0x000021D8 size:0x18
void fn_2_94854(s32 arg0) {
    lbl_2_bss_1A824C->_197849 = arg0;
}

// .text:0x00002060 size:0x178
void fn_2_946DC(s32 index) {
    lbl_2_bss_1A824C->_197668._00 = lbl_2_data_3BB0[index]._00;
    lbl_2_bss_1A824C->_197668._04 = lbl_2_data_3BB0[index]._04;
    lbl_2_bss_1A824C->_197668._08 = lbl_2_data_3BB0[index]._08;
    lbl_2_bss_1A824C->_197668._0C = lbl_2_data_3BB0[index]._0C;
    lbl_2_bss_1A824C->_197668._10 = lbl_2_data_3BB0[index]._10;
    lbl_2_bss_1A824C->_197668._14 = lbl_2_data_3BB0[index]._14;
    lbl_2_bss_1A824C->_197620.x = lbl_2_bss_1A81D4.withZoom.pos.x;
    lbl_2_bss_1A824C->_197620.y = lbl_2_bss_1A81D4.withZoom.pos.y;
    lbl_2_bss_1A824C->_197620.z = lbl_2_bss_1A81D4.withZoom.pos.z;
    lbl_2_bss_1A824C->_19762C.x = lbl_2_bss_1A81D4.withZoom.pos.x + 0.00001f;
    lbl_2_bss_1A824C->_19762C.y = lbl_2_bss_1A81D4.withZoom.pos.y + 0.00001f;
    lbl_2_bss_1A824C->_19762C.z = lbl_2_bss_1A81D4.withZoom.pos.z + 0.00001f;
    lbl_2_bss_1A824C->_197638.x = lbl_2_bss_1A81D4.withZoom.target.x + 0.00001f;
    lbl_2_bss_1A824C->_197638.y = lbl_2_bss_1A81D4.withZoom.target.y + 0.00001f;
    lbl_2_bss_1A824C->_197638.z = lbl_2_bss_1A81D4.withZoom.target.z + 0.00001f;
    lbl_2_bss_1A824C->_197644.x = lbl_2_bss_1A81D4.withZoom.target.x + 0.00002f;
    lbl_2_bss_1A824C->_197644.y = lbl_2_bss_1A81D4.withZoom.target.y + 0.00002f;
    lbl_2_bss_1A824C->_197644.z = lbl_2_bss_1A81D4.withZoom.target.z + 0.00002f;
}

// .text:0x00001FB8 size:0xA8
void fn_2_94634(s32 index) {
    lbl_2_bss_1A824C->_197668._00 = lbl_2_data_3BB0[index]._00;
    lbl_2_bss_1A824C->_197668._04 = lbl_2_data_3BB0[index]._04;
    lbl_2_bss_1A824C->_197668._08 = lbl_2_data_3BB0[index]._08;
    lbl_2_bss_1A824C->_197668._0C = lbl_2_data_3BB0[index]._0C;
    lbl_2_bss_1A824C->_197668._10 = lbl_2_data_3BB0[index]._10;
    lbl_2_bss_1A824C->_197668._14 = lbl_2_data_3BB0[index]._14;
    if (index == 0) {
        lbl_2_bss_1A824C->_197855 = 0;
    } else {
        lbl_2_bss_1A824C->_197855 = 1;
    }
}

// .text:0x00001FA0 size:0x18
void fn_2_9461C(s32 arg0) {
    lbl_2_bss_1A824C->_19774A = arg0;
}

// .text:0x00001F88 size:0x18
void fn_2_94604(s32 arg0) {
    lbl_2_bss_1A824C->_197856 = arg0;
}

// .text:0x000015E8 size:0x9A0
void fn_2_93C64(void) {
    Mtx44 proj;
    Vec v;
    Vec offset;
    Vec target;
    MenuZoomView* camera;
    u8 idx;

    camera = &lbl_2_bss_1A81D4.withZoom;
    idx = lbl_2_bss_1A824C->_197849;
    if (lbl_2_bss_1A824C->_197856 == 1) {
        memcpy(&v, &lbl_2_data_38E0[idx].pos, sizeof(Vec));
        fn_2_68DE8(lbl_2_bss_1A824C->_19774A, &offset);
        PSVECAdd(&offset, &v, &v);
        memcpy(&camera->pos, &v, sizeof(Vec));
    } else {
        memcpy(&v, &lbl_2_data_38E0[idx].pos, sizeof(Vec));
        memcpy(&camera->pos, &v, sizeof(Vec));
    }
    if (lbl_2_bss_1A824C->_197848 == 0) {
        if (camera->pos.x <= -10.0f) {
            camera->pos.x = -10.0f;
        }
        if (camera->pos.x >= 11.0f) {
            camera->pos.x = 11.0f;
        }
        if (camera->pos.z <= -50.0f) {
            camera->pos.z = -50.0f;
        }
        if (camera->pos.z >= -22.0f) {
            camera->pos.z = -22.0f;
        }
        memcpy(&lbl_2_bss_1A824C->_197650, &camera->pos, sizeof(Vec));
    }
    memcpy(&lbl_2_bss_1A824C->_197608, &camera->pos, sizeof(Vec));
    lbl_2_bss_1A824C->_197620.x = lbl_2_bss_1A824C->_197608.x;
    lbl_2_bss_1A824C->_197620.y = lbl_2_bss_1A824C->_197608.y;
    lbl_2_bss_1A824C->_197620.z = lbl_2_bss_1A824C->_197608.z;
    lbl_2_bss_1A824C->_19762C.x = lbl_2_bss_1A824C->_197608.x + 0.00001f;
    lbl_2_bss_1A824C->_19762C.y = lbl_2_bss_1A824C->_197608.y + 0.00001f;
    lbl_2_bss_1A824C->_19762C.z = lbl_2_bss_1A824C->_197608.z + 0.00001f;
    if (lbl_2_bss_1A824C->_19774A != -1) {
        fn_2_68DE8(lbl_2_bss_1A824C->_19774A, &target);
    } else {
        memcpy(&target, &lbl_2_data_38E0[idx].target, sizeof(Vec));
    }
    memcpy(&lbl_2_bss_1A824C->_19765C, &target, sizeof(Vec));
    if (lbl_2_bss_1A824C->_197848 == 0) {
        if (target.x <= -10.0f) {
            target.x = -10.0f;
        } else if (target.x >= 11.0f) {
            target.x = 11.0f;
        } else {
            lbl_2_bss_1A824C->_19765C.x = target.x;
        }
        if (target.z <= -24.0f) {
            target.z = -24.0f;
        } else if (target.z >= 8.0f) {
            target.z = 8.0f;
        } else {
            lbl_2_bss_1A824C->_19765C.z = target.z;
        }
    }
    memcpy(&lbl_2_bss_1A824C->_197614, &target, sizeof(Vec));
    lbl_2_bss_1A824C->_197638.x = lbl_2_bss_1A824C->_197614.x + 0.00001f;
    lbl_2_bss_1A824C->_197638.y = lbl_2_bss_1A824C->_197614.y + 0.00001f;
    lbl_2_bss_1A824C->_197638.z = lbl_2_bss_1A824C->_197614.z + 0.00001f;
    lbl_2_bss_1A824C->_197644.x = lbl_2_bss_1A824C->_197614.x + 0.00002f;
    lbl_2_bss_1A824C->_197644.y = lbl_2_bss_1A824C->_197614.y + 0.00002f;
    lbl_2_bss_1A824C->_197644.z = lbl_2_bss_1A824C->_197614.z + 0.00002f;
    fn_2_927C8(&camera->pos, &target);
    memcpy(&lbl_2_bss_1A824C->_197614, &target, sizeof(Vec));
    fn_2_92CB0();
    memcpy(&camera->pos, &lbl_2_bss_1A824C->_197608, sizeof(Vec));
    memcpy(&camera->target, &lbl_2_bss_1A824C->_197614, sizeof(Vec));
    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    fn_800B806C(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);
    camera->_58 = 0;
    camera->_38 = 0.0f;
    camera->_30 = lbl_2_data_38E0[idx]._18;
    camera->_32 = lbl_2_data_38E0[idx]._1C;
    camera->zoom = lbl_2_data_38E0[idx]._20;
}

// .text:0x0000157C size:0x6C
void fn_2_93BF8(MenuZoomView* camera) {
    switch (lbl_2_bss_1A824C->_197845) {
    case 0:
        fn_2_932DC(camera);
        break;
    case 1:
        fn_2_92F2C(camera);
        break;
    }
    fn_80011640(camera->mtx, camera->mtx);
}

// .text:0x00000C60 size:0x91C
void fn_2_932DC(MenuZoomView* camera) {
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec forward = { 0.0f, 0.0f, 1.0f };
    Vec v;
    Vec offset;
    Vec target;
    f32 cosY;
    f32 sinY;
    s32 idx;

    idx = lbl_2_bss_1A824C->_197849;
    camera->_30 = lbl_2_data_38E0[idx]._18;
    camera->_32 = lbl_2_data_38E0[idx]._1C;
    camera->_34 = 0.0f;
    camera->_38 = 0.0f;
    v.x = camera->_30;
    v.y = camera->_32;
    v.z = 0.0f;
    PSVECScale(&v, 0.0000958738f, &v);
    PSMTXRotRad(rotX, 'X', v.x);
    PSMTXRotRad(rotY, 'Y', v.y);
    sinY = rotY[0][2];
    cosY = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &forward, &camera->target);
    camera->pos.x += camera->_38 * sinY - camera->_34 * cosY;
    camera->pos.z += camera->_38 * cosY + camera->_34 * sinY;
    camera->target.x += camera->pos.x;
    camera->target.y += camera->pos.y;
    camera->target.z += camera->pos.z;
    if (lbl_2_bss_1A824C->_197856 == 1) {
        memcpy(&v, &lbl_2_data_38E0[idx].pos, sizeof(Vec));
        fn_2_68DE8(lbl_2_bss_1A824C->_19774A, &offset);
        PSVECAdd(&offset, &v, &v);
        memcpy(&camera->pos, &v, sizeof(Vec));
    } else {
        memcpy(&v, &lbl_2_data_38E0[idx].pos, sizeof(Vec));
        memcpy(&camera->pos, &v, sizeof(Vec));
    }
    if (lbl_2_bss_1A824C->_197848 == 0) {
        if (camera->pos.x <= -10.0f) {
            camera->pos.x = -10.0f;
        }
        if (camera->pos.x >= 11.0f) {
            camera->pos.x = 11.0f;
        }
        if (camera->pos.z <= -50.0f) {
            camera->pos.z = -50.0f;
        }
        if (camera->pos.z >= -22.0f) {
            camera->pos.z = -22.0f;
        }
    }
    memcpy(&lbl_2_bss_1A824C->_197608, &camera->pos, sizeof(Vec));
    if (lbl_2_bss_1A824C->_19774A != -1) {
        fn_2_68DE8(lbl_2_bss_1A824C->_19774A, &target);
    } else {
        memcpy(&target, &lbl_2_data_38E0[idx].target, sizeof(Vec));
    }
    if (lbl_2_bss_1A824C->_197848 == 0) {
        if (target.x <= -10.0f) {
            target.x = -10.0f;
        } else if (target.x >= 11.0f) {
            target.x = 11.0f;
        } else {
            lbl_2_bss_1A824C->_19765C.x = target.x;
        }
        if (target.z <= -24.0f) {
            target.z = -24.0f;
        } else if (target.z >= 8.0f) {
            target.z = 8.0f;
        } else {
            lbl_2_bss_1A824C->_19765C.z = target.z;
        }
    }
    memcpy(&lbl_2_bss_1A824C->_197614, &target, sizeof(Vec));
    fn_2_927C8(&camera->pos, &target);
    memcpy(&lbl_2_bss_1A824C->_197614, &target, sizeof(Vec));
    fn_2_92CB0();
    memcpy(&camera->pos, &lbl_2_bss_1A824C->_197608, sizeof(Vec));
    memcpy(&camera->target, &lbl_2_bss_1A824C->_197614, sizeof(Vec));
    camera->zoom = lbl_2_data_38E0[idx]._20;
    makeLookAtMatrix(camera->mtx, &camera->pos, &up, &camera->target);
}

// .text:0x000008B0 size:0x3B0
void fn_2_92F2C(MenuZoomView* camera) {
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec angles;
    Vec forward = { 0.0f, 0.0f, 1.0f };
    f32 cosY;
    f32 sinY;

    if (!(lbl_803C77B8[lbl_2_bss_1A824C->_197863].held & PAD_TRIGGER_Z)) {
        camera->_30 -= lbl_803C77B8[lbl_2_bss_1A824C->_197863].sticks.substickY;
        camera->_32 += lbl_803C77B8[lbl_2_bss_1A824C->_197863].sticks.substickX;
        camera->_34 = lbl_803C77B8[lbl_2_bss_1A824C->_197863].sticks.stickX / -256.0f;
        camera->_38 = lbl_803C77B8[lbl_2_bss_1A824C->_197863].sticks.stickY / 256.0f;
        camera->pos.y += lbl_803C77B8[lbl_2_bss_1A824C->_197863].analog.triggerRight / 1024.0f;
        camera->pos.y -= lbl_803C77B8[lbl_2_bss_1A824C->_197863].analog.triggerLeft / 1024.0f;
    }
    if (lbl_803C77B8[lbl_2_bss_1A824C->_197863].repeat & PAD_BUTTON_Y) {
        camera->zoom -= 0.01f;
    } else if (lbl_803C77B8[lbl_2_bss_1A824C->_197863].repeat & PAD_BUTTON_X) {
        camera->zoom += 0.01f;
    }
    angles.x = camera->_30;
    angles.y = camera->_32;
    angles.z = 0.0f;
    PSVECScale(&angles, 0.0000958738f, &angles);
    PSMTXRotRad(rotX, 'X', angles.x);
    PSMTXRotRad(rotY, 'Y', angles.y);
    sinY = rotY[0][2];
    cosY = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &forward, &camera->target);
    camera->pos.x += camera->_38 * sinY - camera->_34 * cosY;
    camera->pos.z += camera->_38 * cosY + camera->_34 * sinY;
    camera->target.x += camera->pos.x;
    camera->target.y += camera->pos.y;
    camera->target.z += camera->pos.z;
    makeLookAtMatrix(camera->mtx, &camera->pos, &up, &camera->target);
}

// .text:0x00000634 size:0x27C
void fn_2_92CB0(void) {
    Vec result;
    Vec prevPos;
    Vec cur;
    Vec prevTarget;
    Vec pos;

    if (lbl_2_bss_1A824C->_197855 != 0) {
        pos.x = lbl_2_bss_1A824C->_197608.x;
        pos.y = lbl_2_bss_1A824C->_197608.y;
        pos.z = lbl_2_bss_1A824C->_197608.z;
        prevPos.x = lbl_2_bss_1A824C->_19762C.x;
        prevPos.y = lbl_2_bss_1A824C->_19762C.y;
        prevPos.z = lbl_2_bss_1A824C->_19762C.z;
        cur.x = pos.x;
        cur.y = pos.y;
        cur.z = pos.z;
        prevTarget.x = lbl_2_bss_1A824C->_197620.x;
        prevTarget.y = lbl_2_bss_1A824C->_197620.y;
        prevTarget.z = lbl_2_bss_1A824C->_197620.z;
        result = fn_2_9267C(prevPos, cur, prevTarget, 0.01f, lbl_2_bss_1A824C->_197668._00,
                            lbl_2_bss_1A824C->_197668._04, lbl_2_bss_1A824C->_197668._08);
        lbl_2_bss_1A824C->_197608.x = result.x;
        lbl_2_bss_1A824C->_197608.y = result.y;
        lbl_2_bss_1A824C->_197608.z = result.z;
        lbl_2_bss_1A824C->_19762C.x = result.x;
        lbl_2_bss_1A824C->_19762C.y = result.y;
        lbl_2_bss_1A824C->_19762C.z = result.z;
        lbl_2_bss_1A824C->_197620.x = pos.x;
        lbl_2_bss_1A824C->_197620.y = pos.y;
        lbl_2_bss_1A824C->_197620.z = pos.z;
    }
}

// .text:0x000003B8 size:0x27C
void fn_2_92A34(Vec* arg0, Vec* pos) {
    Vec result;
    Vec prevPos;
    Vec cur;
    Vec prevTarget;

    if (lbl_2_bss_1A824C->_197855 != 0) {
        pos->x = fn_2_4A18C(pos->x);
        pos->y = fn_2_4A18C(pos->y);
        prevPos.x = lbl_2_bss_1A824C->_197644.x;
        prevPos.y = lbl_2_bss_1A824C->_197644.y;
        prevPos.z = lbl_2_bss_1A824C->_197644.z;
        cur.x = pos->x;
        cur.y = pos->y;
        cur.z = 0.0f;
        prevTarget.x = lbl_2_bss_1A824C->_197638.x;
        prevTarget.y = lbl_2_bss_1A824C->_197638.y;
        prevTarget.z = lbl_2_bss_1A824C->_197638.z;
        result = fn_2_9267C(prevPos, cur, prevTarget, 0.01f, lbl_2_bss_1A824C->_197668._0C,
                            lbl_2_bss_1A824C->_197668._10, lbl_2_bss_1A824C->_197668._14);
        lbl_2_bss_1A824C->_197638.x = pos->x;
        lbl_2_bss_1A824C->_197638.y = pos->y;
        lbl_2_bss_1A824C->_197638.z = 0.0f;
        lbl_2_bss_1A824C->_197644.x = result.x;
        lbl_2_bss_1A824C->_197644.y = result.y;
        lbl_2_bss_1A824C->_197644.z = result.z;
        pos->x = result.x;
        pos->y = result.y;
    }
}

// .text:0x0000014C size:0x26C
void fn_2_927C8(Vec* arg0, Vec* pos) {
    Vec result;
    Vec prevPos;
    Vec cur;
    Vec prevTarget;
    Vec unused;

    if (lbl_2_bss_1A824C->_197855 != 0) {
        memcpy(&unused, pos, sizeof(Vec));
        prevPos.x = lbl_2_bss_1A824C->_197644.x;
        prevPos.y = lbl_2_bss_1A824C->_197644.y;
        prevPos.z = lbl_2_bss_1A824C->_197644.z;
        memcpy(&cur, pos, sizeof(Vec));
        prevTarget.x = lbl_2_bss_1A824C->_197638.x;
        prevTarget.y = lbl_2_bss_1A824C->_197638.y;
        prevTarget.z = lbl_2_bss_1A824C->_197638.z;
        result = fn_2_9267C(prevPos, cur, prevTarget, 0.01f, lbl_2_bss_1A824C->_197668._0C,
                            lbl_2_bss_1A824C->_197668._10, lbl_2_bss_1A824C->_197668._14);
        lbl_2_bss_1A824C->_197638.x = pos->x;
        lbl_2_bss_1A824C->_197638.y = pos->y;
        lbl_2_bss_1A824C->_197638.z = pos->z;
        lbl_2_bss_1A824C->_197644.x = result.x;
        lbl_2_bss_1A824C->_197644.y = result.y;
        lbl_2_bss_1A824C->_197644.z = result.z;
        pos->x = result.x;
        pos->y = result.y;
        pos->z = result.z;
    }
}

// .text:0x00000000 size:0x14C
Vec fn_2_9267C(Vec a, Vec b, Vec c, f32 scale, f32 p2, f32 p3, f32 p4) {
    Vec ab;
    Vec scaled;
    Vec cb;
    f32 dist;
    f32 t;

    PSVECSubtract(&a, &b, &ab);
    dist = PSVECDistance(&a, &b);
    PSVECSubtract(&c, &b, &cb);
    PSVECScale(&cb, scale, &scaled);
    t = p2 * (p4 - dist) + p3 * (PSVECDotProduct(&scaled, &ab) / dist);
    PSVECNormalize(&ab, &ab);
    PSVECScale(&ab, t * scale, &ab);
    PSVECAdd(&a, &ab, &a);
    return a;
}
