#include "static/model_bone_flip.h"
#include "Dolphin/mtx.h"
#include "C3/skinning.h"
#include "static/UnknownHomes_Static.h"
#include "math.h"

s32 lbl_803CB890 = 1;

// .text:0x800638B4 size:0x18
s32 InstallBoneCallback(void* arg0, Actor** owner) {
    (*owner)->_94 = DKFlipBoneCallback;
    return 0;
}

// .text:0x800637DC size:0xD8
BOOL DKFlipBoneCallback(sBone* bone, sBone* other, MtxPtr m, f32 weight) {
    switch (bone->boneID) {
    case 0x47:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&other->animationCtrl, m, 0);
        return 1;
    case 0x40:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrixFlipTrans(&other->animationCtrl, m, 4);
        return 1;
    case 0x41:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&other->animationCtrl, m, 1);
        return 1;
    }
    return 0;
}

// .text:0x800637D4 size:0x8
s32 BoneCallbackNone(void* arg0, Actor** owner) {
    return 0;
}

// .text:0x800637BC size:0x18
s32 BoneInstallFlipCallback(void* arg0, Actor** owner) {
    (*owner)->_94 = ParatroopaFlipBoneCallback;
    return 0;
}

// .text:0x80063718 size:0xA4
BOOL ParatroopaFlipBoneCallback(sBone* bone, sBone* other, MtxPtr m, f32 weight) {
    switch (bone->boneID) {
    case 0x4A:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrixFlipFixed(&other->animationCtrl, m, lbl_803CB890);
        return 1;
    case 0x4B:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrixFlipFixed(&other->animationCtrl, m, lbl_803CB890);
        return 1;
    }
    return 0;
}

// .text:0x800633AC size:0x36C
void CTRLBuildMatrixFlipFixed(Control* ctrl, Mtx m, s32 flip) {
    Mtx rot;
    Mtx scale;
    Mtx scaleQuat;
    Mtx invQuat;
    Mtx result;
    Mtx mirror;
    Mtx flipMtx;
    f32 theta;
    f32 s;
    f32 c;
    f32 t;

    if (ctrl->type & CTRL_MTX) {
        PSMTXCopy(ctrl->controlParams.m, m);
        return;
    }
    PSMTXScale(mirror, 1.0f, -1.0f, 1.0f);
    PSMTXIdentity(flipMtx);
    if (flip & 1) {
        PSMTXRotRad(flipMtx, 'X', 3.1415927f);
    }
    if (flip & 2) {
        PSMTXRotRad(flipMtx, 'Y', 3.1415927f);
    }
    if (flip & 4) {
        PSMTXRotRad(flipMtx, 'Z', 3.1415927f);
    }
    PSMTXIdentity(m);
    PSMTXIdentity(rot);
    PSMTXIdentity(scale);
    PSMTXIdentity(scaleQuat);
    PSMTXIdentity(invQuat);
    PSMTXIdentity(result);
    if (ctrl->type & CTRL_ROT_QUAT) {
        PSMTXQuat(rot, &ctrl->controlParams.srt.r);
    } else if (ctrl->type & CTRL_ROT_EULER) {
        if (0.0f != ctrl->controlParams.srt.r.x) {
            theta = 0.0174532925f * ctrl->controlParams.srt.r.x;
            s = sinf_kludge(theta);
            c = cosf_kludge(theta);
            rot[0][0] = 1.0f;
            rot[0][1] = 0.0f;
            rot[0][2] = 0.0f;
            rot[0][3] = 0.0f;
            rot[1][0] = 0.0f;
            rot[1][1] = c;
            rot[1][2] = -s;
            rot[1][3] = 0.0f;
            rot[2][0] = 0.0f;
            rot[2][1] = s;
            rot[2][2] = c;
            rot[2][3] = 0.0f;
        }
        if (0.0f != ctrl->controlParams.srt.r.y) {
            theta = 0.0174532925f * ctrl->controlParams.srt.r.y;
            s = sinf_kludge(theta);
            c = cosf_kludge(theta);
            rot[0][0] = c;
            rot[0][1] = rot[2][1] * s;
            rot[0][2] = rot[2][2] * s;
            rot[2][0] = -s;
            rot[2][1] = rot[2][1] * c;
            rot[2][2] = rot[2][2] * c;
        }
        if (0.0f != ctrl->controlParams.srt.r.z) {
            theta = 0.0174532925f * ctrl->controlParams.srt.r.z;
            s = sinf_kludge(theta);
            c = cosf_kludge(theta);
            rot[1][0] = rot[0][0] * s;
            rot[0][0] = rot[0][0] * c;
            t = rot[1][1];
            rot[1][1] = (rot[0][1] * s) + (rot[1][1] * c);
            rot[0][1] = (rot[0][1] * c) - (t * s);
            // The final subtraction reads the output matrix, which was initialized to identity.
            t = m[1][2];
            rot[1][2] = (rot[0][2] * s) + (rot[1][2] * c);
            rot[0][2] = (rot[0][2] * c) - (t * s);
        }
    }
    if (ctrl->type & CTRL_SCALE) {
        scale[0][0] = ctrl->controlParams.srt.s.x;
        scale[1][1] = ctrl->controlParams.srt.s.y;
        scale[2][2] = ctrl->controlParams.srt.s.z;
        if (ctrl->type & CTRL_SCALE_QUAT) {
            PSMTXQuat(scaleQuat, &ctrl->controlParams.q);
            PSMTXInverse(scaleQuat, invQuat);
        }
    }
    if (ctrl->type & CTRL_TRANS) {
        rot[0][3] = ctrl->controlParams.srt.t.x;
        rot[1][3] = ctrl->controlParams.srt.t.y;
        rot[2][3] = ctrl->controlParams.srt.t.z;
    }
    PSMTXConcat(result, flipMtx, result);
    PSMTXConcat(invQuat, result, result);
    PSMTXConcat(scale, result, result);
    PSMTXConcat(scaleQuat, result, result);
    PSMTXConcat(rot, result, result);
    PSMTXConcat(result, mirror, result);
    PSMTXConcat(mirror, result, result);
    PSMTXCopy(result, m);
}

// .text:0x80063028 size:0x384
void CTRLBuildMatrixFlipTrans(Control* ctrl, Mtx m, s32 flip) {
    Mtx trans;
    Mtx rot;
    Mtx scale;
    Mtx scaleQuat;
    Mtx invQuat;
    Mtx result;
    Mtx mirror;
    Mtx flipMtx;
    f32 theta;
    f32 s;
    f32 c;
    f32 t;

    if (ctrl->type & CTRL_MTX) {
        PSMTXCopy(ctrl->controlParams.m, m);
        return;
    }
    PSMTXScale(mirror, 1.0f, -1.0f, 1.0f);
    PSMTXIdentity(flipMtx);
    if (flip & 1) {
        PSMTXRotRad(flipMtx, 'X', 3.1415927f);
    }
    if (flip & 2) {
        PSMTXRotRad(flipMtx, 'Y', 3.1415927f);
    }
    if (flip & 4) {
        PSMTXRotRad(flipMtx, 'Z', 3.1415927f);
    }
    PSMTXIdentity(m);
    PSMTXIdentity(trans);
    PSMTXIdentity(rot);
    PSMTXIdentity(scale);
    PSMTXIdentity(scaleQuat);
    PSMTXIdentity(invQuat);
    PSMTXIdentity(result);
    if (ctrl->type & CTRL_ROT_QUAT) {
        PSMTXQuat(rot, &ctrl->controlParams.srt.r);
    } else if (ctrl->type & CTRL_ROT_EULER) {
        if (0.0f != ctrl->controlParams.srt.r.x) {
            theta = 0.0174532925f * ctrl->controlParams.srt.r.x;
            s = sinf_kludge(theta);
            c = cosf_kludge(theta);
            rot[0][0] = 1.0f;
            rot[0][1] = 0.0f;
            rot[0][2] = 0.0f;
            rot[0][3] = 0.0f;
            rot[1][0] = 0.0f;
            rot[1][1] = c;
            rot[1][2] = -s;
            rot[1][3] = 0.0f;
            rot[2][0] = 0.0f;
            rot[2][1] = s;
            rot[2][2] = c;
            rot[2][3] = 0.0f;
        }
        if (0.0f != ctrl->controlParams.srt.r.y) {
            theta = 0.0174532925f * ctrl->controlParams.srt.r.y;
            s = sinf_kludge(theta);
            c = cosf_kludge(theta);
            rot[0][0] = c;
            rot[0][1] = rot[2][1] * s;
            rot[0][2] = rot[2][2] * s;
            rot[2][0] = -s;
            rot[2][1] = rot[2][1] * c;
            rot[2][2] = rot[2][2] * c;
        }
        if (0.0f != ctrl->controlParams.srt.r.z) {
            theta = 0.0174532925f * ctrl->controlParams.srt.r.z;
            s = sinf_kludge(theta);
            c = cosf_kludge(theta);
            rot[1][0] = rot[0][0] * s;
            rot[0][0] = rot[0][0] * c;
            t = rot[1][1];
            rot[1][1] = (rot[0][1] * s) + (rot[1][1] * c);
            rot[0][1] = (rot[0][1] * c) - (t * s);
            // The final subtraction reads the output matrix, which was initialized to identity.
            t = m[1][2];
            rot[1][2] = (rot[0][2] * s) + (rot[1][2] * c);
            rot[0][2] = (rot[0][2] * c) - (t * s);
        }
    }
    if (ctrl->type & CTRL_SCALE) {
        scale[0][0] = ctrl->controlParams.srt.s.x;
        scale[1][1] = ctrl->controlParams.srt.s.y;
        scale[2][2] = ctrl->controlParams.srt.s.z;
        if (ctrl->type & CTRL_SCALE_QUAT) {
            PSMTXQuat(scaleQuat, &ctrl->controlParams.q);
            PSMTXInverse(scaleQuat, invQuat);
        }
    }
    if (ctrl->type & CTRL_TRANS) {
        trans[0][3] = ctrl->controlParams.srt.t.x;
        trans[1][3] = ctrl->controlParams.srt.t.y;
        trans[2][3] = ctrl->controlParams.srt.t.z;
    }
    PSMTXConcat(result, flipMtx, result);
    PSMTXConcat(invQuat, result, result);
    PSMTXConcat(scale, result, result);
    PSMTXConcat(scaleQuat, result, result);
    PSMTXConcat(rot, mirror, rot);
    PSMTXConcat(mirror, rot, rot);
    PSMTXConcat(rot, result, result);
    PSMTXConcat(trans, result, result);
    PSMTXCopy(result, m);
}
