#include "Dolphin/os.h"
#include "C3/charPipeline.h"
#include "stl/math.h"

void GetData(u8 type, void *src, f32 *dst, u8 count, f32 scale);
void Squad(Quaternion *p, Quaternion *a, Quaternion *b, Quaternion *q, Quaternion *d, f32 t);

// Quaternion keys are s16 fractions of 1/16384, ease values likewise.
f32 lbl_803CBB48 = 1.0f / 16384.0f;
f32 lbl_803CBB4C = 1.0f / 16384.0f;
u8 lbl_803CBB50 = GX_S16;
u8 lbl_803CBB51 = GX_S16;

static inline f32 sinF(f32 x) {
    return sin(x);
}

static inline f32 acosF(f32 x) {
    return acos(x);
}

static inline void QuatBlend(Quaternion *p, Quaternion *q, Quaternion *r, f32 sclp, f32 sclq) {
    r->x = sclp * p->x + sclq * q->x;
    r->y = sclp * p->y + sclq * q->y;
    r->z = sclp * p->z + sclq * q->z;
    r->w = sclp * p->w + sclq * q->w;
}

// Direct interpolation uses a volatile store to x for opposite keys.
// Applying the same store in Squad spills its intermediate quaternions.
#define DEFINE_QUAT_SLERP(name, output)                                                             \
static inline void name(Quaternion *p, Quaternion *q, Quaternion *r, f32 t) {                       \
    f32 angle;                                                                                      \
    f32 omega;                                                                                      \
    f32 sinom;                                                                                      \
    f32 sclp;                                                                                       \
    f32 sclq;                                                                                       \
                                                                                                    \
    angle = p->x * q->x + p->y * q->y + p->z * q->z + p->w * q->w;                                  \
    if ((1.0f + angle) > 0.000001f) {                                                               \
        if ((1.0f - angle) > 0.000001f) {                                                           \
            omega = acosF(angle);                                                                   \
            angle = t * omega;                                                                      \
            sinom = 1.0f / sinF(omega);                                                             \
            sclp = sinom * sinF(omega - angle);                                                     \
            sclq = sinom * sinF(angle);                                                             \
        } else {                                                                                    \
            sclp = 1.0f - t;                                                                        \
            sclq = t;                                                                               \
        }                                                                                           \
        QuatBlend(p, q, r, sclp, sclq);                                                             \
    } else {                                                                                        \
        (output)->x = -q->y;                                                                        \
        r->y = q->x;                                                                                \
        r->z = -q->w;                                                                               \
        r->w = q->z;                                                                                \
        angle = 1.5707964f * t;                                                                     \
        sclp = sinF(1.5707964f - angle);                                                            \
        sclq = sinF(angle);                                                                         \
        QuatBlend(p, r, r, sclp, sclq);                                                             \
    }                                                                                               \
}

DEFINE_QUAT_SLERP(QuatSlerp, r)
DEFINE_QUAT_SLERP(QuatSlerpDirect, (volatile Quaternion *)r)
#undef DEFINE_QUAT_SLERP

static inline f32 getFrameT(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame) {
    f32 t = 0.0f;
    f32 dt = animPipe->time - currentFrame->time;

    if (dt == t) {
        return t;
    }
    if (nextFrame->time > currentFrame->time) {
        return dt / (nextFrame->time - currentFrame->time);
    }
    if (animPipe->currentTrack->animTime >= currentFrame->time) {
        return 1.0f;
    }
    return dt / (animPipe->currentTrack->animTime - currentFrame->time);
}

// With deferred inlining these three definitions set the order of the
// interpolation constants before the conversion doubles in GetData.
static void WrapEulerKeys(f32 *cur, f32 *next);
static f32 CubicTangentWeight(f32 tSquared);
static f32 EaseT(f32 t, f32 a, f32 b);

// Keep the common coefficients outside the loop and the endpoint loads inside it.
#define BEZIER3(dst, start, startTangent, endTangent, end, time)                                      \
    do {                                                                                              \
        int i_;                                                                                       \
        f32 t_ = (time);                                                                              \
        f32 tt_ = t_ * t_;                                                                            \
        f32 s_ = 1.0f - t_;                                                                           \
        f32 ttt_ = t_ * tt_;                                                                          \
        f32 k1_ = 3.0f * t_;                                                                          \
                                                                                                      \
        for (i_ = 0; i_ < 3; i_++) {                                                                  \
            f32 c0_ = (startTangent)[i_];                                                             \
            f32 c1_ = (endTangent)[i_];                                                               \
            f32 p0_ = (start)[i_];                                                                    \
            f32 p1_ = (end)[i_];                                                                      \
            f32 k2_ = CubicTangentWeight(tt_);                                                        \
            f32 endTerm_ = ttt_ * p1_;                                                                \
                                                                                                      \
            (dst)[i_] = s_ * (k2_ * (c1_ + p1_) + s_ * (s_ * p0_ + k1_ * (c0_ + p0_))) + endTerm_;    \
        }                                                                                             \
    } while (0)

static inline int getCompSize(u8 type) {
    switch (type) {
    case GX_U8:
    case GX_S8:
        return 1;
    case GX_U16:
    case GX_S16:
        return 2;
    case GX_F32:
        return 4;
    default:
        return 0;
    }
}
void DoQuatAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame);
void DoEulerAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame);
void DoScaleAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame, u8 flag);
void DoTranslationAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame);

// .text:0x800B79A0 size:0x30
void ANIMBind(struct ANIMPipe *animPipe, Control *control, struct ANIMAnimTrack *animTrack, f32 time) {
    if (animTrack != NULL) {
        control->type = 0;
        animPipe->control = control;
        animPipe->currentTrack = animTrack;
        animPipe->time = time;
        animPipe->_04 = time;
        animPipe->replaceHierarchyCtrl = animTrack->replaceHierarchyCtrl;
        animPipe->_14 = 0;
    }
}

// .text:0x800B7718 size:0x288
void ANIMTick(struct ANIMPipe *animPipe, u8 flag) {
    KeyFrame *frame;
    KeyFrame *currentFrame;
    KeyFrame *nextFrame;
    f32 scale;

    if (animPipe == NULL || animPipe->currentTrack == NULL) {
        return;
    }
    ANIMGetKeyFrameFromTrack(animPipe->currentTrack, animPipe->time, &currentFrame, &nextFrame, &animPipe->_14);
    if (animPipe->currentTrack->animType & 0x10) {
        frame = currentFrame;
        scale = 1.0f / (1 << (animPipe->currentTrack->quantizeInfo & 0xF));
        ((f32 *)frame->setting)[0] *= scale;
        ((f32 *)frame->setting)[1] *= scale;
        ((f32 *)frame->setting)[2] *= scale;
        ((f32 *)frame->setting)[3] *= scale;
        ((f32 *)frame->setting)[4] *= scale;
        ((f32 *)frame->setting)[5] *= scale;
        ((f32 *)frame->setting)[6] *= scale;
        ((f32 *)frame->setting)[7] *= scale;
        ((f32 *)frame->setting)[8] *= scale;
        ((f32 *)frame->setting)[9] *= scale;
        ((f32 *)frame->setting)[10] *= scale;
        ((f32 *)frame->setting)[11] *= scale;
        CTRLSetMatrix(animPipe->control, (MtxPtr)frame->setting);
        return;
    }
    if (animPipe->currentTrack->animType & 2) {
        DoScaleAnimation(animPipe, currentFrame, nextFrame, flag);
    }
    if (animPipe->currentTrack->animType & 8) {
        DoQuatAnimation(animPipe, currentFrame, nextFrame);
    } else if (animPipe->currentTrack->animType & 4) {
        DoEulerAnimation(animPipe, currentFrame, nextFrame);
    }
    if (animPipe->currentTrack->animType & 1) {
        DoTranslationAnimation(animPipe, currentFrame, nextFrame);
    }
    animPipe->_04 = animPipe->time;
    if (animPipe->_17 == 1) {
        animPipe->time += animPipe->speed;
        if (animPipe->time > animPipe->currentTrack->animTime) {
            if (animPipe->_18 != 0) {
                animPipe->time -= animPipe->currentTrack->animTime;
            } else {
                animPipe->time = animPipe->currentTrack->animTime;
            }
        }
    } else {
        animPipe->time -= animPipe->speed;
        if (animPipe->time < 0.0f) {
            if (animPipe->_18 != 0) {
                animPipe->time = animPipe->time + animPipe->currentTrack->animTime;
            } else {
                animPipe->time = 0.0f;
            }
        }
    }
}

// .text:0x800B71C0 size:0x558
void DoQuatAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame) {
    u8 type;
    int stride;
    u32 offset;
    u32 mode;
    f32 t;
    f32 easeIn;
    f32 easeOut;
    Quaternion out;
    Quaternion cur;
    Quaternion next;
    Quaternion curTangent;
    Quaternion nextTangent;

    type = animPipe->currentTrack->quantizeInfo >> 4;
    stride = getCompSize(type) * 3;
    offset = 0;
    if (animPipe->currentTrack->animType & 2) {
        offset = getCompSize(type) * 3;
        if (animPipe->currentTrack->animType & 0x20) {
            offset += getCompSize(type) * 4;
        }
    }
    GetData(lbl_803CBB50, currentFrame->setting + offset, (f32 *)&cur, 4, lbl_803CBB48);
    GetData(lbl_803CBB50, nextFrame->setting + offset, (f32 *)&next, 4, lbl_803CBB48);
    t = getFrameT(animPipe, currentFrame, nextFrame);
    offset = 0;
    if (animPipe->currentTrack->animType & 2) {
        mode = (animPipe->currentTrack->interpolationType >> 2) & 3;
        if (mode == 2) {
            offset = stride * 2;
        }
        if (mode == 3) {
            offset = stride * 2 + 4;
        }
    }
    switch ((animPipe->currentTrack->interpolationType >> 4) & 7) {
    case 5:
        GetData(lbl_803CBB51, nextFrame->interpolation + offset + 0x10, &easeIn, 1, lbl_803CBB4C);
        GetData(lbl_803CBB51, currentFrame->interpolation + offset + 0x12, &easeOut, 1, lbl_803CBB4C);
        t = EaseT(t, easeOut, easeIn);
    case 4:
        GetData(lbl_803CBB50, currentFrame->interpolation + offset + 8, (f32 *)&curTangent, 4, lbl_803CBB48);
        GetData(lbl_803CBB50, nextFrame->interpolation + offset, (f32 *)&nextTangent, 4, lbl_803CBB48);
        Squad(&cur, &curTangent, &nextTangent, &next, &out, t);
        break;
    case 6:
        QuatSlerpDirect(&cur, &next, &out, t);
        break;
    case 0:
        out.x = cur.x;
        out.y = cur.y;
        out.z = cur.z;
        out.w = cur.w;
        break;
    default:
        OSPanic("animPipe.c", 225, "Unknown pInterpolation pSetting!");
        break;
    }
    CTRLSetQuat(animPipe->control, out.x, out.y, out.z, out.w);
}

// .text:0x800B6E0C size:0x3B4
void DoEulerAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame) {
    f32 cur[3];
    f32 next[3];
    f32 out[3];
    f32 curTangent[3];
    f32 nextTangent[3];
    int stride;
    u8 type;
    int size;
    u32 mode;
    u32 settingOffset;
    u32 interpOffset;
    f32 scale;
    f32 t;
    f32 tt;
    f32 ttt;
    f32 s;
    int i;

    scale = 1.0f / (1 << (animPipe->currentTrack->quantizeInfo & 0xF));
    type = animPipe->currentTrack->quantizeInfo >> 4;
    size = getCompSize(type);
    stride = size * 3;
    settingOffset = 0;
    if (animPipe->currentTrack->animType & 2) {
        settingOffset = stride;
    }
    GetData(type, currentFrame->setting + settingOffset, cur, 3, scale);
    GetData(type, nextFrame->setting + settingOffset, next, 3, scale);
    t = getFrameT(animPipe, currentFrame, nextFrame);
    interpOffset = 0;
    if (animPipe->currentTrack->animType & 2) {
        mode = (animPipe->currentTrack->interpolationType >> 2) & 3;
        if (mode == 2) {
            interpOffset = stride * 2;
        }
        if (mode == 3) {
            interpOffset = stride * 2 + 4;
        }
    }
    switch ((animPipe->currentTrack->interpolationType >> 4) & 7) {
    case 0:
        out[0] = cur[0];
        out[1] = cur[1];
        out[2] = cur[2];
        break;
    case 1:
        s = 1.0f - t;
        for (i = 0; i < 3; i++) {
            WrapEulerKeys(&cur[i], &next[i]);
            out[i] = t * next[i] + s * cur[i];
        }
        break;
    case 2:
        GetData(type, currentFrame->interpolation + interpOffset + stride, curTangent, 3, scale);
        GetData(type, nextFrame->interpolation + interpOffset, nextTangent, 3, scale);
        BEZIER3(out, cur, curTangent, nextTangent, next, t);
        break;
    case 3:
        OSPanic("animPipe.c", 301, "Hermite pInterpolation not yet supported for Euler angles(Hermite\225\342\212\324\202\315\203I\203C\203\211\201[\212p\220\247\214\344\202\305\202\315\203T\203|\201[\203g\202\263\202\352\202\304\202\242\202\334\202\271\202\361)");
        break;
    default:
        OSPanic("animPipe.c", 304, "Unknown pInterpolation pSetting!(\226\242\222m\202\314\225\342\212\324\203^\203C\203v\202\252\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267)");
        break;
    }
    CTRLSetRotation(animPipe->control, out[0], out[1], out[2]);
}

// .text:0x800B63DC size:0xA30
void DoScaleAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame, u8 flag) {
    f32 cur[3];
    f32 next[3];
    f32 out[3];
    f32 curTangent[3];
    f32 nextTangent[3];
    Quaternion curQ = { 0.0f, 0.0f, 0.0f, 1.0f };
    Quaternion nextQ = { 0.0f, 0.0f, 0.0f, 1.0f };
    Quaternion outQ = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 curEase;
    f32 nextEase;
    int stride;
    u8 type;
    f32 scale;
    f32 t;
    f32 tt;
    f32 ttt;
    f32 s;
    f32 h00;
    f32 h01;
    f32 h10;
    f32 h11;
    char *p;
    int i;

    scale = 1.0f / (1 << (animPipe->currentTrack->quantizeInfo & 0xF));
    type = animPipe->currentTrack->quantizeInfo >> 4;
    stride = getCompSize(type) * 3;
    GetData(type, currentFrame->setting, cur, 3, scale);
    GetData(type, nextFrame->setting, next, 3, scale);
    if (animPipe->currentTrack->animType & 0x20) {
        GetData(type, currentFrame->setting + stride, (f32 *)&curQ, 4, scale);
        GetData(type, nextFrame->setting + stride, (f32 *)&nextQ, 4, scale);
    }
    t = getFrameT(animPipe, currentFrame, nextFrame);
    switch ((animPipe->currentTrack->interpolationType >> 2) & 3) {
    case 0:
        out[0] = cur[0];
        out[1] = cur[1];
        out[2] = cur[2];
        if (animPipe->currentTrack->animType & 0x20) {
            outQ.x = curQ.x;
            outQ.y = curQ.y;
            outQ.z = curQ.z;
            outQ.w = curQ.w;
        }
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            out[i] = t * next[i] + (1.0f - t) * cur[i];
        }
        if (animPipe->currentTrack->animType & 0x20) {
            QuatSlerpDirect(&curQ, &nextQ, &outQ, t);
        }
        break;
    case 2:
        GetData(type, currentFrame->interpolation + stride, curTangent, 3, scale);
        GetData(type, nextFrame->interpolation, nextTangent, 3, scale);
        // Scale needs the cubic terms in the loop alongside the tangent loads.
        tt = t * t;
        s = 1.0f - t;
        for (i = 0; i < 3; i++) {
            f32 c0 = curTangent[i];
            f32 c1 = nextTangent[i];
            out[i] = s * (3.0f * tt * (c1 + next[i]) + s * (s * cur[i] + 3.0f * t * (c0 + cur[i])))
                     + t * tt * next[i];
        }
        if (animPipe->currentTrack->animType & 0x20) {
            QuatSlerpDirect(&curQ, &nextQ, &outQ, t);
        }
        break;
    case 3:
        p = currentFrame->interpolation + stride;
        GetData(type, p, curTangent, 3, scale);
        GetData(lbl_803CBB51, p + stride + 2, &curEase, 1, lbl_803CBB4C);
        GetData(type, nextFrame->interpolation, nextTangent, 3, scale);
        GetData(lbl_803CBB51, nextFrame->interpolation + stride * 2, &nextEase, 1, lbl_803CBB4C);
        t = EaseT(t, curEase, nextEase);
        tt = t * t;
        ttt = tt * t;
        h10 = ttt + (t - 2.0f * tt);
        h11 = -tt + ttt;
        for (i = 0; i < 3; i++) {
            h00 = 2.0f * ttt - 3.0f * tt;
            h01 = -h00;
            h00 = 1.0f + h00;
            out[i] = h11 * nextTangent[i] + (h10 * curTangent[i] + (h00 * cur[i] + h01 * next[i]));
        }
        if (animPipe->currentTrack->animType & 0x20) {
            QuatSlerpDirect(&curQ, &nextQ, &outQ, t);
        }
        break;
    default:
        OSPanic("animPipe.c", 424, "Unknown pInterpolation pSetting!(\226\242\222m\202\314\225\342\212\324\203^\203C\203v\202\252\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267)");
        break;
    }
    CTRLSetScale(animPipe->control, out[0], out[1], out[2]);
    CTRL_SetQuatUnk(animPipe->control, outQ.x, outQ.y, outQ.z, outQ.w);
}

// .text:0x800B5DA8 size:0x634
void DoTranslationAnimation(struct ANIMPipe *animPipe, KeyFrame *currentFrame, KeyFrame *nextFrame) {
    f32 cur[3];
    f32 next[3];
    f32 out[3];
    f32 curTangent[3];
    f32 nextTangent[3];
    f32 curEase;
    f32 nextEase;
    int stride;
    u8 type;
    u32 offset;
    u32 mode;
    f32 scale;
    f32 t;
    f32 tt;
    f32 ttt;
    f32 s;
    f32 h00;
    f32 h01;
    f32 h11;
    f32 h10;
    char *p;
    int i;

    scale = 1.0f / (1 << (animPipe->currentTrack->quantizeInfo & 0xF));
    type = animPipe->currentTrack->quantizeInfo >> 4;
    stride = getCompSize(type) * 3;
    offset = 0;
    if (animPipe->currentTrack->animType & 2) {
        offset = getCompSize(type) * 3;
        if (animPipe->currentTrack->animType & 0x20) {
            offset += getCompSize(type) * 4;
        }
    }
    if (animPipe->currentTrack->animType & 4) {
        offset += stride;
    }
    if (animPipe->currentTrack->animType & 8) {
        offset += 8;
    }
    GetData(type, currentFrame->setting + offset, cur, 3, scale);
    GetData(type, nextFrame->setting + offset, next, 3, scale);
    t = getFrameT(animPipe, currentFrame, nextFrame);
    offset = 0;
    if (animPipe->currentTrack->animType & 2) {
        mode = (u8)(animPipe->currentTrack->interpolationType >> 2) & 3;
        if (mode == 2) {
            offset = stride * 2;
        }
        if (mode == 3) {
            offset = stride * 2 + 4;
        }
    }
    if (animPipe->currentTrack->animType & 8) {
        mode = (u8)(animPipe->currentTrack->interpolationType >> 4) & 7;
        if (mode == 4) {
            offset += 0x10;
        }
        if (mode == 5) {
            offset += 0x14;
        }
    } else if (animPipe->currentTrack->animType & 4) {
        mode = (u8)(animPipe->currentTrack->interpolationType >> 4) & 7;
        if (mode == 2) {
            offset += stride * 2;
        }
        if (mode == 3) {
            offset += stride * 2 + 4;
        }
    }
    switch (animPipe->currentTrack->interpolationType & 3) {
    case 0:
        out[0] = cur[0];
        out[1] = cur[1];
        out[2] = cur[2];
        break;
    case 1:
        s = 1.0f - t;
        out[0] = t * next[0] + s * cur[0];
        out[1] = t * next[1] + s * cur[1];
        out[2] = t * next[2] + s * cur[2];
        break;
    case 2:
        GetData(type, currentFrame->interpolation + offset + stride, curTangent, 3, scale);
        GetData(type, nextFrame->interpolation + offset, nextTangent, 3, scale);
        BEZIER3(out, cur, curTangent, nextTangent, next, t);
        break;
    case 3:
        p = currentFrame->interpolation + offset + stride;
        GetData(type, p, curTangent, 3, scale);
        GetData(lbl_803CBB51, p + stride + 2, &curEase, 1, lbl_803CBB4C);
        p = nextFrame->interpolation + offset;
        GetData(type, p, nextTangent, 3, scale);
        GetData(lbl_803CBB51, p + stride * 2, &nextEase, 1, lbl_803CBB4C);
        t = EaseT(t, curEase, nextEase);
        tt = t * t;
        ttt = tt * t;
        s = 2.0f * ttt - 3.0f * tt;
        h01 = -s;
        h00 = 1.0f + s;
        h10 = ttt + (t - 2.0f * tt);
        h11 = -tt + ttt;
        for (i = 0; i < 3; i++) {
            out[i] = h11 * nextTangent[i] + (h10 * curTangent[i] + (h00 * cur[i] + h01 * next[i]));
        }
        break;
    default:
        OSPanic("animPipe.c", 546, "Unknown pInterpolation pSetting!(\226\242\222m\202\314\225\342\212\324\203^\203C\203v\202\252\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267)");
        break;
    }
    CTRLSetTranslation(animPipe->control, out[0], out[1], out[2]);
}

// .text:0x800B560C size:0x79C
void GetData(u8 type, void *src, f32 *dst, u8 count, f32 scale) {
    u8 i;

    switch (type) {
    case GX_U8:
        for (i = 0; i < count; i++) {
            dst[i] = scale * ((u8 *)src)[i];
        }
        break;
    case GX_S8:
        for (i = 0; i < count; i++) {
            dst[i] = scale * ((s8 *)src)[i];
        }
        break;
    case GX_U16:
        for (i = 0; i < count; i++) {
            dst[i] = scale * ((u16 *)src)[i];
        }
        break;
    case GX_S16:
        for (i = 0; i < count; i++) {
            dst[i] = scale * ((s16 *)src)[i];
        }
        break;
    case GX_F32:
        for (i = 0; i < count; i++) {
            dst[i] = ((f32 *)src)[i];
        }
        break;
    }
}

static void WrapEulerKeys(f32 *cur, f32 *next) {
    if (*cur - *next > 180.0f) {
        *cur -= 360.0f;
    } else if (*cur - *next < -180.0f) {
        *next -= 360.0f;
    }
}

static f32 CubicTangentWeight(f32 tSquared) {
    return 3.0f * tSquared;
}

static f32 EaseT(f32 t, f32 a, f32 b) {
    f32 sum = a + b;
    f32 k;
    f32 speed;

    if (t == 0.0f || t == 1.0f || sum == 0.0f) {
        return t;
    }
    if (sum > 1.0f) {
        k = 1.0f / sum;
        a *= k;
        b *= k;
        speed = 0.5f - k;
    } else {
        speed = 0.5f - 1.0f / sum;
    }
    if (t < a) {
        return t * (t * (speed / a));
    }
    if (t < 1.0f - b) {
        return speed * (2.0f * t - a);
    }
    k = 1.0f - t;
    return 1.0f - k * (k * (speed / b));
}

// .text:0x800B516C size:0x4A0
void Squad(Quaternion *p, Quaternion *a, Quaternion *b, Quaternion *q, Quaternion *d, f32 t) {
    Quaternion pq;
    Quaternion ab;
    f32 t2;

    t2 = 2.0f * (1.0f - t) * t;
    QuatSlerp(p, q, &pq, t);
    QuatSlerp(a, b, &ab, t);
    QuatSlerp(&pq, &ab, d, t2);
}
