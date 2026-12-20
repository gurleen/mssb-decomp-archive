#include "C3/frustum.h"
#include "Dolphin/mtxext.h"

typedef struct Frustum {
    /* 0x00 */ Vec corners[8];
    /* 0x60 */ Mtx44 projection;
    /* 0xA0 */ f32 nearZ;
    /* 0xA4 */ f32 farZ;
} Frustum; // size: 0xA8

extern Frustum lbl_803CB1FC[4];

static u8 edges[12][2] = {
    {0, 1}, {1, 2}, {2, 3}, {3, 0},
    {4, 5}, {5, 6}, {6, 7}, {7, 4},
    {0, 4}, {1, 5}, {2, 6}, {3, 7},
};

static u8 faces[6][4] = {
    {0, 3, 7, 4}, {2, 1, 5, 6}, {0, 1, 2, 3},
    {7, 6, 5, 4}, {3, 2, 6, 7}, {0, 4, 5, 1},
};

// .text:0x800B81C0 size:0x29C
s32 fn_800B81C0(Vec* face, Vec* box) {
    Vec v[4];
    Vec cross[4];
    f32 distances[8];
    Vec point;
    u8 sides[8];
    f32 plane;
    f32 d;
    f32 denom;
    f32 t;
    s32 i;
    s32 j;
    s32 negative;
    s32 a;
    s32 b;
    u8 (*idx)[2];

    PSVECSubtract(&face[1], &face[0], &v[0]);
    PSVECSubtract(&face[2], &face[1], &v[1]);
    PSVECCrossProduct(&v[0], &v[1], &v[2]);
    plane = PSVECDotProduct(&v[2], &face[0]);

    {
        Vec* p = box;
        negative = 0;
        i = 0;
        do {
            distances[i] = d = PSVECDotProduct(&v[2], p) - plane;
            sides[i] = ((d < 0.0f) << 3) | ((d > 0.0f) << 2);
            negative |= d < 0.0f;
            p++;
        } while (++i < 8);
    }
    if (!negative) {
        return 0;
    }

    // Only edges with endpoints on opposite sides cross the plane.
    idx = edges;
    i = 0;
    do {
        a = (*idx)[0];
        b = (*idx)[1];
        idx++;
        if ((sides[a] | sides[b]) == 12) {
            denom = distances[a] - distances[b];
            if (denom) {
                t = distances[a] / denom;
                point.x = t * (box[b].x - box[a].x) + box[a].x;
                point.y = t * (box[b].y - box[a].y) + box[a].y;
                point.z = t * (box[b].z - box[a].z) + box[a].z;
                PSVECSubtract(&face[0], &point, &v[0]);
                PSVECSubtract(&face[1], &point, &v[1]);
                PSVECSubtract(&face[2], &point, &v[2]);
                PSVECSubtract(&face[3], &point, &v[3]);
                PSVECCrossProduct(&v[0], &v[1], &cross[0]);
                PSVECCrossProduct(&v[1], &v[2], &cross[1]);
                PSVECCrossProduct(&v[2], &v[3], &cross[2]);
                PSVECCrossProduct(&v[3], &v[0], &cross[3]);
                // The point lies on the face if the four triangles wind consistently.
                for (j = 0; j < 4; j++) {
                    if (PSVECDotProduct(&cross[j], &cross[(j + 1) & 3]) < 0.0f) {
                        goto next;
                    }
                }
                return 1;
            }
        }
    next:
        continue;
    } while (++i < 12);
    return -1;
}

// .text:0x800B806C size:0x154
void fn_800B806C(s32 index, f32 top, f32 bottom, f32 left, f32 right, f32 nearZ, f32 farZ, f32 focal) {
    f32 inv;

    lbl_803CB1FC[index].nearZ = nearZ;
    lbl_803CB1FC[index].farZ = farZ;

    lbl_803CB1FC[index].projection[0][0] = 2.0f * focal / (right - left);
    lbl_803CB1FC[index].projection[0][1] = 0.0f;
    lbl_803CB1FC[index].projection[0][2] = 0.0f;
    lbl_803CB1FC[index].projection[0][3] = 0.0f;
    lbl_803CB1FC[index].projection[1][0] = 0.0f;
    lbl_803CB1FC[index].projection[1][1] = 2.0f * focal / (bottom - top);
    lbl_803CB1FC[index].projection[1][2] = 0.0f;
    lbl_803CB1FC[index].projection[1][3] = 0.0f;
    lbl_803CB1FC[index].projection[2][0] = 0.0f;
    lbl_803CB1FC[index].projection[2][1] = 0.0f;
    lbl_803CB1FC[index].projection[2][2] = (farZ + nearZ) / (farZ - nearZ);
    lbl_803CB1FC[index].projection[2][3] = -2.0f * (farZ * nearZ) / (farZ - nearZ);
    lbl_803CB1FC[index].projection[3][0] = 0.0f;
    lbl_803CB1FC[index].projection[3][1] = 0.0f;
    lbl_803CB1FC[index].projection[3][2] = 1.0f;
    lbl_803CB1FC[index].projection[3][3] = 0.0f;

    inv = 1.0f / focal;
    left *= inv;
    right *= inv;
    top *= inv;
    bottom *= inv;

    lbl_803CB1FC[index].corners[0].x = lbl_803CB1FC[index].corners[4].x = left * farZ;
    lbl_803CB1FC[index].corners[3].x = lbl_803CB1FC[index].corners[7].x = left * nearZ;
    lbl_803CB1FC[index].corners[1].x = lbl_803CB1FC[index].corners[5].x = right * farZ;
    lbl_803CB1FC[index].corners[2].x = lbl_803CB1FC[index].corners[6].x = right * nearZ;
    lbl_803CB1FC[index].corners[0].y = lbl_803CB1FC[index].corners[1].y = top * farZ;
    lbl_803CB1FC[index].corners[2].y = lbl_803CB1FC[index].corners[3].y = top * nearZ;
    lbl_803CB1FC[index].corners[4].y = lbl_803CB1FC[index].corners[5].y = bottom * farZ;
    lbl_803CB1FC[index].corners[6].y = lbl_803CB1FC[index].corners[7].y = bottom * nearZ;
    lbl_803CB1FC[index].corners[0].z = lbl_803CB1FC[index].corners[1].z =
        lbl_803CB1FC[index].corners[4].z = lbl_803CB1FC[index].corners[5].z = farZ;
    lbl_803CB1FC[index].corners[2].z = lbl_803CB1FC[index].corners[3].z =
        lbl_803CB1FC[index].corners[6].z = lbl_803CB1FC[index].corners[7].z = nearZ;
}

// Check both sets of faces. A box edge can pierce a frustum face and vice versa.
static inline s32 testFrustumFaces(Vec* eye, s32 index) {
    Vec face[4];
    s32 result;
    s32 combined;
    u8 (*idx)[4];
    s32 viewFaces;
    s32 boxFaces;

    viewFaces = 6;
    idx = faces;
    combined = 0;
    do {
        face[0] = lbl_803CB1FC[index].corners[(*idx)[0]];
        face[1] = lbl_803CB1FC[index].corners[(*idx)[1]];
        face[2] = lbl_803CB1FC[index].corners[(*idx)[2]];
        face[3] = lbl_803CB1FC[index].corners[(*idx)[3]];
        idx++;
        result = fn_800B81C0(face, eye);
        if (result > 0) {
            return 1;
        }
        combined |= result;
    } while (--viewFaces);
    if (combined == 0) {
        return 2;
    }

    boxFaces = 6;
    idx = faces;
    combined = 0;
    do {
        face[0] = eye[(*idx)[0]];
        face[1] = eye[(*idx)[1]];
        face[2] = eye[(*idx)[2]];
        face[3] = eye[(*idx)[3]];
        idx++;
        result = fn_800B81C0(face, lbl_803CB1FC[index].corners);
        if (result > 0) {
            return 1;
        }
        combined |= result;
    } while (--boxFaces);
    if (combined == 0) {
        return 2;
    }
    return 0;
}

// .text:0x800B7D3C size:0x330
s32 fn_800B7D3C(s32 index, Vec* corners, Mtx mtx) {
    Vec eye[8];
    Vec screen[8];
    Frustum* f;
    f32 nearZ, farZ;
    u8 mask;
    s32 i;
    u8 all;
    u8 any;

    PSMTXMultVecArray(mtx, corners, eye, 8);
    f = &lbl_803CB1FC[index];
    PSMTX44MultVecArray(f->projection, eye, screen, 8);
    // Use eye-space depth before the perspective divide. The other four planes use projected x and y.
    nearZ = f->nearZ;
    farZ = f->farZ;
    all = 0x3F;
    any = 0;
    i = 0;
    do {
        f32 x, y, z;

        x = screen[i].x;
        mask = (x < -1.0f);
        mask |= ((x > 1.0f) << 1);
        y = screen[i].y;
        mask |= ((y < -1.0f) << 2);
        mask |= ((y > 1.0f) << 3);
        z = eye[i].z;
        mask |= ((z < nearZ) << 4);
        mask |= ((z > farZ) << 5);
        if (!mask) {
            return 1;
        }
        all &= mask;
        any |= mask;
    } while (++i < 8);

    if ((all & 0x30U) == 0x10 || (all & 0x30U) == 0x20) {
        return 0;
    }
    // Projection can reverse the x/y comparisons across the camera plane.
    if (!(any & 0x20)) {
        if ((all & 3U) == 1 || (all & 3U) == 2) {
            return 0;
        }
        if ((all & 12U) == 4 || (all & 12U) == 8) {
            return 0;
        }
    }

    return testFrustumFaces(eye, index);
}
