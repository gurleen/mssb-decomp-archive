#include "C3/charPipeline.h"
#include "stl/math.h"
#include "mssbTypes.h"

s32 lbl_803CC1E8;

void CTRLSetScale(Control *control, f32 x, f32 y, f32 z) {
    control->type |= CTRL_SCALE;
    control->type &= ~(CTRL_MTX);
    control->controlParams.srt.s.x = x;
    control->controlParams.srt.s.y = y;
    control->controlParams.srt.s.z = z;
}

void CTRLSetRotation(Control *control, f32 x, f32 y, f32 z) {
    control->type |= CTRL_ROT_EULER;
    control->type &= ~(CTRL_ROT_QUAT);
    control->type &= ~(CTRL_MTX);
    control->controlParams.srt.r.x = x;
    control->controlParams.srt.r.y = y;
    control->controlParams.srt.r.z = z;
}

void CTRLSetQuat(Control *control, f32 x, f32 y, f32 z, f32 w) {
    control->type |= CTRL_ROT_QUAT;
    control->type &= ~(CTRL_ROT_EULER);
    control->type &= ~(CTRL_MTX);
    control->controlParams.srt.r.x = x;
    control->controlParams.srt.r.y = y;
    control->controlParams.srt.r.z = z;
    control->controlParams.srt.r.w = w;
}

void CTRLSetTranslation(Control *control, f32 x, f32 y, f32 z) {
    control->type |= CTRL_TRANS;
    control->type &= ~(CTRL_MTX);
    control->controlParams.srt.t.x = x;
    control->controlParams.srt.t.y = y;
    control->controlParams.srt.t.z = z;
}

void CTRLSetMatrix(Control *control, MtxPtr m) {
    control->type = CTRL_MTX;
    PSMTXCopy(m, control->controlParams.m);
}

void CTRLGetScale(Control *control, f32 *x, f32 *y, f32 *z) {
    *x = control->controlParams.srt.s.x;
    *y = control->controlParams.srt.s.y;
    *z = control->controlParams.srt.s.z;
}

void CTRLGetRotation(Control *control, f32 *x, f32 *y, f32 *z) {
    *x = control->controlParams.srt.r.x;
    *y = control->controlParams.srt.r.y;
    *z = control->controlParams.srt.r.z;
}

void CTRLGetQuat(Control *control, f32 *x, f32 *y, f32 *z, f32 *w) {
    *x = control->controlParams.srt.r.x;
    *y = control->controlParams.srt.r.y;
    *z = control->controlParams.srt.r.z;
    *w = control->controlParams.srt.r.w;
}

void CTRLGetTranslation(Control *control, f32 *x, f32 *y, f32 *z) {
    *x = control->controlParams.srt.t.x;
    *y = control->controlParams.srt.t.y;
    *z = control->controlParams.srt.t.z;
}

void CTRLBuildMatrix(Control *control, Mtx m) {
    f32 nRad;
    f32 nSin;
    f32 nCos;
    f32 temp;

    Mtx a, b, c, d, e;

    if (control->type & CTRL_MTX) {
        PSMTXCopy(control->controlParams.m, m);
        return;
    }
    PSMTXIdentity(m);
    PSMTXIdentity(a);
    PSMTXIdentity(b);
    PSMTXIdentity(c);
    PSMTXIdentity(d);
    PSMTXIdentity(e);
    if (control->type & CTRL_ROT_QUAT) {
        PSMTXQuat(a, &control->controlParams.srt.r);
    } else if (control->type & CTRL_ROT_EULER) {
        if (0.0f != control->controlParams.srt.r.x) {
            nRad = 0.0174532925f * control->controlParams.srt.r.x;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = 1.0f;
            a[0][1] = 0.0f;
            a[0][2] = 0.0f;
            a[0][3] = 0.0f;
            a[1][0] = 0.0f;
            a[1][1] = nCos;
            a[1][2] = -nSin;
            a[1][3] = 0.0f;
            a[2][0] = 0.0f;
            a[2][1] = nSin;
            a[2][2] = nCos;
            a[2][3] = 0.0f;
        }
        if (0.0f != control->controlParams.srt.r.y) {
            nRad = 0.0174532925f * control->controlParams.srt.r.y;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = nCos;
            a[0][1] = a[2][1] * nSin;
            a[0][2] = a[2][2] * nSin;
            a[2][0] = -nSin;
            a[2][1] = a[2][1] * nCos;
            a[2][2] = a[2][2] * nCos;
        }
        if (0.0f != control->controlParams.srt.r.z) {
            nRad = 0.0174532925f * control->controlParams.srt.r.z;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[1][0] = a[0][0] * nSin;
            a[0][0] = a[0][0] * nCos;
            temp = a[1][1];
            a[1][1] = (a[0][1] * nSin) + (a[1][1] * nCos);
            a[0][1] = (a[0][1] * nCos) - (temp * nSin);
            temp = m[1][2];
            a[1][2] = (a[0][2] * nSin) + (a[1][2] * nCos);
            a[0][2] = (a[0][2] * nCos) - (temp * nSin);
        }
    }
    
    if (control->type & CTRL_SCALE) {
        b[0][0] = control->controlParams.srt.s.x;
        b[1][1] = control->controlParams.srt.s.y;
        b[2][2] = control->controlParams.srt.s.z;
        if (control->type & CTRL_SCALE_QUAT) {
            PSMTXQuat(c, (Quaternion*)&control->controlParams.q);
            PSMTXInverse(c,d);
        }
    }
    if (control->type & CTRL_TRANS) {
        a[0][3] = control->controlParams.srt.t.x;
        a[1][3] = control->controlParams.srt.t.y;
        a[2][3] = control->controlParams.srt.t.z;
    }

    PSMTXConcat(d,e,e);
    PSMTXConcat(b,e,e);
    PSMTXConcat(c,e,e);
    PSMTXConcat(a,e,e);
    PSMTXCopy(e, m);
}

static Mtx flipY = {{1, 0, 0, 0}, {0, -1, 0, 0}, {0, 0, 1, 0}};

static Mtx flipX = {{-1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}};

void CTRLBuildMatrix_FlipY(Control *control, Mtx m) {
    f32 nRad;
    f32 nSin;
    f32 nCos;
    f32 temp;

    Mtx a, b, c, d, e;

    if (control->type & CTRL_MTX) {
        PSMTXCopy(control->controlParams.m, m);
        return;
    }
    PSMTXIdentity(m);
    PSMTXIdentity(a);
    PSMTXIdentity(b);
    PSMTXIdentity(c);
    PSMTXIdentity(d);
    PSMTXIdentity(e);
    if (control->type & CTRL_ROT_QUAT) {
        PSMTXQuat(a, &control->controlParams.srt.r);
    } else if (control->type & CTRL_ROT_EULER) {
        if (0.0f != control->controlParams.srt.r.x) {
            nRad = 0.0174532925f * control->controlParams.srt.r.x;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = 1.0f;
            a[0][1] = 0.0f;
            a[0][2] = 0.0f;
            a[0][3] = 0.0f;
            a[1][0] = 0.0f;
            a[1][1] = nCos;
            a[1][2] = -nSin;
            a[1][3] = 0.0f;
            a[2][0] = 0.0f;
            a[2][1] = nSin;
            a[2][2] = nCos;
            a[2][3] = 0.0f;
        }
        if (0.0f != control->controlParams.srt.r.y) {
            nRad = 0.0174532925f * control->controlParams.srt.r.y;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = nCos;
            a[0][1] = a[2][1] * nSin;
            a[0][2] = a[2][2] * nSin;
            a[2][0] = -nSin;
            a[2][1] = a[2][1] * nCos;
            a[2][2] = a[2][2] * nCos;
        }
        if (0.0f != control->controlParams.srt.r.z) {
            nRad = 0.0174532925f * control->controlParams.srt.r.z;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[1][0] = a[0][0] * nSin;
            a[0][0] = a[0][0] * nCos;
            temp = a[1][1];
            a[1][1] = (a[0][1] * nSin) + (a[1][1] * nCos);
            a[0][1] = (a[0][1] * nCos) - (temp * nSin);
            temp = m[1][2];
            a[1][2] = (a[0][2] * nSin) + (a[1][2] * nCos);
            a[0][2] = (a[0][2] * nCos) - (temp * nSin);
        }
    }
    
    if (control->type & CTRL_SCALE) {
        b[0][0] = control->controlParams.srt.s.x;
        b[1][1] = control->controlParams.srt.s.y;
        b[2][2] = control->controlParams.srt.s.z;
        if (control->type & CTRL_SCALE_QUAT) {
            PSMTXQuat(c, (Quaternion*)&control->controlParams.q);
            PSMTXInverse(c,d);
        }
    }
    if (control->type & CTRL_TRANS) {
        a[0][3] = control->controlParams.srt.t.x;
        a[1][3] = control->controlParams.srt.t.y;
        a[2][3] = control->controlParams.srt.t.z;
    }

    PSMTXConcat(d,e,e);
    PSMTXConcat(b,e,e);
    PSMTXConcat(c,e,e);
    PSMTXConcat(a,e,e);

    PSMTXConcat(e, flipY, e);
    PSMTXConcat(flipY, e, e);

    PSMTXCopy(e, m);
}

void CTRLBuildMatrix_FlipX(Control *control, Mtx m) {
    f32 nRad;
    f32 nSin;
    f32 nCos;
    f32 temp;

    Mtx a, b, c, d, e;

    if (control->type & CTRL_MTX) {
        PSMTXCopy(control->controlParams.m, m);
        return;
    }
    PSMTXIdentity(m);
    PSMTXIdentity(a);
    PSMTXIdentity(b);
    PSMTXIdentity(c);
    PSMTXIdentity(d);
    PSMTXIdentity(e);
    if (control->type & CTRL_ROT_QUAT) {
        PSMTXQuat(a, &control->controlParams.srt.r);
    } else if (control->type & CTRL_ROT_EULER) {
        if (0.0f != control->controlParams.srt.r.x) {
            nRad = 0.0174532925f * control->controlParams.srt.r.x;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = 1.0f;
            a[0][1] = 0.0f;
            a[0][2] = 0.0f;
            a[0][3] = 0.0f;
            a[1][0] = 0.0f;
            a[1][1] = nCos;
            a[1][2] = -nSin;
            a[1][3] = 0.0f;
            a[2][0] = 0.0f;
            a[2][1] = nSin;
            a[2][2] = nCos;
            a[2][3] = 0.0f;
        }
        if (0.0f != control->controlParams.srt.r.y) {
            nRad = 0.0174532925f * control->controlParams.srt.r.y;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = nCos;
            a[0][1] = a[2][1] * nSin;
            a[0][2] = a[2][2] * nSin;
            a[2][0] = -nSin;
            a[2][1] = a[2][1] * nCos;
            a[2][2] = a[2][2] * nCos;
        }
        if (0.0f != control->controlParams.srt.r.z) {
            nRad = 0.0174532925f * control->controlParams.srt.r.z;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[1][0] = a[0][0] * nSin;
            a[0][0] = a[0][0] * nCos;
            temp = a[1][1];
            a[1][1] = (a[0][1] * nSin) + (a[1][1] * nCos);
            a[0][1] = (a[0][1] * nCos) - (temp * nSin);
            temp = m[1][2];
            a[1][2] = (a[0][2] * nSin) + (a[1][2] * nCos);
            a[0][2] = (a[0][2] * nCos) - (temp * nSin);
        }
    }
    
    if (control->type & CTRL_SCALE) {
        b[0][0] = control->controlParams.srt.s.x;
        b[1][1] = control->controlParams.srt.s.y;
        b[2][2] = control->controlParams.srt.s.z;
        if (control->type & CTRL_SCALE_QUAT) {
            PSMTXQuat(c, (Quaternion*)&control->controlParams.q);
            PSMTXInverse(c,d);
        }
    }
    if (control->type & CTRL_TRANS) {
        a[0][3] = control->controlParams.srt.t.x;
        a[1][3] = control->controlParams.srt.t.y;
        a[2][3] = control->controlParams.srt.t.z;
    }

    PSMTXConcat(d,e,e);
    PSMTXConcat(b,e,e);
    PSMTXConcat(c,e,e);
    PSMTXConcat(a,e,e);

    PSMTXConcat(e, flipX, e);
    PSMTXConcat(flipX, e, e);

    PSMTXCopy(e, m);
}

void CTRLBuildMatrix_Flip(Control *control, Mtx m, u32 r5) {
    f32 nRad;
    f32 nSin;
    f32 nCos;
    f32 temp;

    Mtx a, b, c, d, e, f;

    if (control->type & CTRL_MTX) {
        PSMTXCopy(control->controlParams.m, m);
        return;
    }

    PSMTXIdentity(f);

    if (r5 & 1)
    {
        f[0][0] = -1.0;
    }
    if (r5 & 2)
    {
        f[1][1] = -1.0;
    }
    if (r5 & 4)
    {
        f[2][2] = -1.0;
    }

    PSMTXIdentity(m);
    PSMTXIdentity(a);
    PSMTXIdentity(b);
    PSMTXIdentity(c);
    PSMTXIdentity(d);
    PSMTXIdentity(e);
    if (control->type & CTRL_ROT_QUAT) {
        PSMTXQuat(a, &control->controlParams.srt.r);
    } else if (control->type & CTRL_ROT_EULER) {
        if (0.0f != control->controlParams.srt.r.x) {
            nRad = 0.0174532925f * control->controlParams.srt.r.x;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = 1.0f;
            a[0][1] = 0.0f;
            a[0][2] = 0.0f;
            a[0][3] = 0.0f;
            a[1][0] = 0.0f;
            a[1][1] = nCos;
            a[1][2] = -nSin;
            a[1][3] = 0.0f;
            a[2][0] = 0.0f;
            a[2][1] = nSin;
            a[2][2] = nCos;
            a[2][3] = 0.0f;
        }
        if (0.0f != control->controlParams.srt.r.y) {
            nRad = 0.0174532925f * control->controlParams.srt.r.y;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[0][0] = nCos;
            a[0][1] = a[2][1] * nSin;
            a[0][2] = a[2][2] * nSin;
            a[2][0] = -nSin;
            a[2][1] = a[2][1] * nCos;
            a[2][2] = a[2][2] * nCos;
        }
        if (0.0f != control->controlParams.srt.r.z) {
            nRad = 0.0174532925f * control->controlParams.srt.r.z;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            a[1][0] = a[0][0] * nSin;
            a[0][0] = a[0][0] * nCos;
            temp = a[1][1];
            a[1][1] = (a[0][1] * nSin) + (a[1][1] * nCos);
            a[0][1] = (a[0][1] * nCos) - (temp * nSin);
            temp = m[1][2];
            a[1][2] = (a[0][2] * nSin) + (a[1][2] * nCos);
            a[0][2] = (a[0][2] * nCos) - (temp * nSin);
        }
    }
    
    if (control->type & CTRL_SCALE) {
        b[0][0] = control->controlParams.srt.s.x;
        b[1][1] = control->controlParams.srt.s.y;
        b[2][2] = control->controlParams.srt.s.z;
        if (control->type & CTRL_SCALE_QUAT) {
            PSMTXQuat(c, (Quaternion*)&control->controlParams.q);
            PSMTXInverse(c,d);
        }
    }
    if (control->type & CTRL_TRANS) {
        a[0][3] = control->controlParams.srt.t.x;
        a[1][3] = control->controlParams.srt.t.y;
        a[2][3] = control->controlParams.srt.t.z;
    }

    PSMTXConcat(d,e,e);
    PSMTXConcat(b,e,e);
    PSMTXConcat(c,e,e);
    PSMTXConcat(a,e,e);

    PSMTXConcat(e, f, e);
    PSMTXConcat(f, e, e);

    PSMTXCopy(e, m);
}

void CTRLBuildInverseMatrix(Control *control, Mtx m) {
    f32 nRad;
    f32 nSin;
    f32 nCos;
    f32 temp;
    Quaternion q;

    if (control->type & CTRL_MTX) {
        PSMTXInverse(control->controlParams.m, m);
        return;
    }
    if (control->type & CTRL_ROT_QUAT) {
        q.x = -control->controlParams.srt.r.x;
        q.y = -control->controlParams.srt.r.y;
        q.z = -control->controlParams.srt.r.z;
        q.w = -control->controlParams.srt.r.w;
        PSMTXQuat(m, &q);
    } else if (control->type & CTRL_ROT_EULER) {
        if (0.0f != control->controlParams.srt.r.z) {
            nRad = 0.0174532925f * -control->controlParams.srt.r.x;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            m[0][0] = nCos;
            m[0][1] = -nSin;
            m[0][2] = 0.0f;
            m[0][3] = 0.0f;
            m[1][0] = nSin;
            m[1][1] = nCos;
            m[1][2] = 0.0f;
            m[1][3] = 0.0f;
            m[2][0] = 0.0f;
            m[2][1] = 0.0f;
            m[2][2] = 1.0f;
            m[2][3] = 0.0f;
        } else {
            PSMTXIdentity(m);
        }
        if (0.0f != control->controlParams.srt.r.y) {
            nRad = 0.0174532925f * -control->controlParams.srt.r.y;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            m[2][0] = m[0][0] * -nSin;
            m[2][1] = m[0][1] * -nSin;
            m[2][2] = nCos;
            m[0][0] = m[0][0] * nCos;
            m[0][1] = m[0][1] * nCos;
            m[0][2] = nSin;
        }
        if (0.0f != control->controlParams.srt.r.x) {
            nRad = 0.0174532925f * -control->controlParams.srt.r.x;
            nSin = sinf_kludge(nRad);
            nCos = cosf_kludge(nRad);
            m[1][2] = m[2][2] * -nSin;
            m[2][2] = m[2][2] * nCos;
            temp = m[1][0];
            m[1][0] = (m[1][0] * nCos) - (m[2][0] * nSin);
            m[2][0] = (m[2][0] * nCos) + (temp * nSin);
            temp = m[1][1];
            m[1][1] = (m[1][1] * nCos) - (m[2][1] * nSin);
            m[2][1] = (m[2][1] * nCos) + (temp * nSin);
        }
    } else {
        PSMTXIdentity(m);
    }
    if (control->type & CTRL_TRANS) {
        if ((control->type & CTRL_ROT_QUAT) || (control->type & CTRL_ROT_EULER)) {
            m[0][3] = -((m[0][2] * control->controlParams.srt.t.z) + ((m[0][0] * control->controlParams.srt.t.x) + (m[0][1] * control->controlParams.srt.t.y)));
            m[1][3] = -((m[1][2] * control->controlParams.srt.t.z) + ((m[1][0] * control->controlParams.srt.t.x) + (m[1][1] * control->controlParams.srt.t.y)));
            m[2][3] = -((m[2][2] * control->controlParams.srt.t.z) + ((m[2][0] * control->controlParams.srt.t.x) + (m[2][1] * control->controlParams.srt.t.y)));
        } else {
            m[0][3] = -control->controlParams.srt.t.x;
            m[1][3] = -control->controlParams.srt.t.y;
            m[2][3] = -control->controlParams.srt.t.z;
        }
    }
    if (control->type & CTRL_SCALE) {
        q.x = 1.0f / control->controlParams.srt.s.x;
        q.y = 1.0f / control->controlParams.srt.s.y;
        q.z = 1.0f / control->controlParams.srt.s.z;
        m[0][0] *= q.x;
        m[0][1] *= q.x;
        m[0][2] *= q.x;
        m[0][3] *= q.x;
        m[1][0] *= q.y;
        m[1][1] *= q.y;
        m[1][2] *= q.y;
        m[1][3] *= q.y;
        m[2][0] *= q.z;
        m[2][1] *= q.z;
        m[2][2] *= q.z;
        m[2][3] *= q.z;
    }
}

// .text:0x800B84AC size:0x348
void CTRLInterpolate(Control* dst, Control* from, Control* to, f32 t) {
    f32 inv = 1.0f - t;
    Quaternion* startRot;
    Quaternion* endRot;
    Quaternion neg;
    f32* endAngle;
    f32* startAngle;
    f32* dstAngle;
    s32 i;

    {
        Quaternion* dstRot;

        // Form the address before the NULL check without accessing a missing source.
        startRot = (Quaternion*)((size_t)from + OFFSET_OF(Control, controlParams.srt.r));
        endRot = &to->controlParams.srt.r;
        dstRot = &dst->controlParams.srt.r;

        if (t >= 1.0f || from == NULL || from->type != to->type) {
            // The original has separate copy paths for scaled and unscaled controls.
            if (to->type & CTRL_SCALE) {
                *dst = *to;
            } else {
                *dst = *to;
            }
            return;
        }

        dst->type = to->type;
        if (from->type & CTRL_ROT_QUAT) {
            if (PSQUATDotProduct(startRot, endRot) >= 0.0f) {
                C_QUATSlerp(startRot, endRot, dstRot, t);
            } else {
                PSQUATScale(startRot, -1.0f, &neg);
                C_QUATSlerp(&neg, endRot, dstRot, t);
            }
        } else if (from->type & CTRL_ROT_EULER) {
            // Wrap the inputs in place so each angle follows the shorter arc.
            endAngle = to->controlParams.srt.euler;
            startAngle = from->controlParams.srt.euler;
            dstAngle = dst->controlParams.srt.euler;
            for (i = 0; i < 3; i++) {
                f32 delta = *startAngle - *endAngle;
                if (delta > 180.0f) {
                    *startAngle -= 360.0f;
                } else if (delta < -180.0f) {
                    *endAngle -= 360.0f;
                }
                *dstAngle = t * *endAngle + inv * *startAngle;
                startAngle++;
                endAngle++;
                dstAngle++;
            }
        } else {
            *dstRot = *endRot;
        }
    }

    if (lbl_803CC1E8 && (from->type & CTRL_SCALE)) {
        dst->controlParams.srt.s.x = to->controlParams.srt.s.x * t + from->controlParams.srt.s.x * inv;
        dst->controlParams.srt.s.y = to->controlParams.srt.s.y * t + from->controlParams.srt.s.y * inv;
        dst->controlParams.srt.s.z = to->controlParams.srt.s.z * t + from->controlParams.srt.s.z * inv;
        dst->controlParams.q.x = to->controlParams.q.x * t + from->controlParams.q.x * inv;
        dst->controlParams.q.y = to->controlParams.q.y * t + from->controlParams.q.y * inv;
        dst->controlParams.q.z = to->controlParams.q.z * t + from->controlParams.q.z * inv;
        dst->controlParams.q.w = to->controlParams.q.w * t + from->controlParams.q.w * inv;
    } else {
        dst->controlParams.srt.s = to->controlParams.srt.s;
        dst->controlParams.q = to->controlParams.q;
    }

    if (from->type & CTRL_TRANS) {
        dst->controlParams.srt.t.x = to->controlParams.srt.t.x * t + from->controlParams.srt.t.x * inv;
        dst->controlParams.srt.t.y = to->controlParams.srt.t.y * t + from->controlParams.srt.t.y * inv;
        dst->controlParams.srt.t.z = to->controlParams.srt.t.z * t + from->controlParams.srt.t.z * inv;
    } else {
        dst->controlParams.srt.t = to->controlParams.srt.t;
    }
}

void CTRL_SetQuatUnk(Control *control, float x, float y, float z, float w)
{
    control->type |= CTRL_SCALE_QUAT;
    control->type &= ~CTRL_MTX;
    control->controlParams.q.x = x;
    control->controlParams.q.y = y;
    control->controlParams.q.z = z;
    control->controlParams.q.w = w;
}

void CTRL_GetQuatUnk(const Control *control, float *x, float *y, float *z, float *w)
{
    *x = control->controlParams.q.x;
    *y = control->controlParams.q.y;
    *z = control->controlParams.q.z;
    *w = control->controlParams.q.w;
}
