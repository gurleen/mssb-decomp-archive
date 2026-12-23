#include "static/lookat.h"
#include "Dolphin/mtx.h"
#include "C3/control.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "math.h"
#include "static/model_work.h"
#include "C3/act.h"
#include "C3/actor.h"
#include "C3/skinning.h"

// .text:0x80026134 size:0x2C8
void TurnBoneToPoint(s32 index, Vec* target)
{
    Control ctrl;
    Mtx m;
    Vec fwd = { 0.0f, 0.0f, 1.0f };
    Vec dir;
    Vec axis;
    Quaternion q;
    Quaternion q2;
    ModelActor* fielder = gModelSystem.actors[index];
    ModelActor* actor;
    ModelNode** ref;
    Actor* model;
    sBone* bone;
    sBone* parent;
    int boneIndex;
    f32 angle;
    f32 angle2;
    f32 s;

    if (fielder != NULL) {
        actor = fielder;
        ref = &gModelSystem._0060->slots[fielder->_255].node;
    } else {
        actor = &gModelSystem.actorData[index];
        ref = &gModelSystem._0060->slots[index].node;
    }
    model = (Actor*)*ref;
    boneIndex = actor->joints[9];
    if (boneIndex != 0xFFFF) {
        bone = model->boneArray[boneIndex];
        memcpy(&ctrl, &bone->animationCtrl, sizeof(Control));
        parent = (sBone*)bone->branch.Parent;
        PSMTXInverse(bone->forwardMtx, m);
        PSMTXMultVec(m, target, &dir);
        dir.x = 0.0f;
        PSVECNormalize(&dir, &dir);
        angle = acos(PSVECDotProduct(&fwd, &dir));
        if (angle < 0.000001f) {
            axis.x = 1.0f;
        } else {
            PSVECCrossProduct(&fwd, &dir, &axis);
        }
        if (angle > 1.256637f) {
            angle = 1.256637f;
        }
        angle /= 2;
        q.x = axis.x * sin(angle);
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = cos(angle);
        CTRLSetQuat(&ctrl, q.x, q.y, q.z, q.w);
        CTRLBuildMatrix(&ctrl, m);
        PSMTXConcat(parent->forwardMtx, m, m);
        PSMTXInverse(m, m);
        PSMTXMultVec(m, target, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECCrossProduct(&fwd, &dir, &axis);
        angle2 = acos(PSVECDotProduct(&fwd, &dir));
        if (angle2 > 0.94247776f) {
            angle2 = 0.94247776f;
        }
        angle = angle2 / 2;
        s = sin(angle);
        q2.w = cos(angle);
        q2.x = axis.x * s;
        q2.y = axis.y * s;
        q2.z = axis.z * s;
        PSQUATMultiply(&q, &q2, &q);
        CTRLSetQuat(&bone->animationCtrl, q.x, q.y, q.z, q.w);
        ACTBuildBoneMatrices(model, bone);
    }
}

// .text:0x80026130 size:0x4
// The challenge scene calls this after TurnBoneToPoint. The retail body is empty.
void TurnBoneToPointPostStub(s32 index, void* data, f32 arg2)
{
}
