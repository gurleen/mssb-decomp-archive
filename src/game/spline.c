#include "game/spline.h"
#define REP_HEADER_DATA repHeaderData_3_140
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "static/sub.h"

// .text:0x0000310C size:0x4C8 mapped:0x806421A0
void SplineSample3D(Vec* out, Vec* points, int count, int outCount) {
    f32 timings[2][17];
    f32 curveX[2][17];
    f32 curveYZ[2][17];
    f32 valuesX[17];
    f32 valuesY[17];
    f32 valuesZ[17];
    VecXZ xy;
    VecXZ xz;
    int i;

    for (i = 0; i < count; i++) {
        valuesX[i] = points[i].x;
        valuesY[i] = points[i].y;
        valuesZ[i] = points[i].z;
    }

    ComputeChordSplines(valuesX, valuesY, timings[0], curveX[0], curveYZ[0], count);
    ComputeChordSplines(valuesX, valuesZ, timings[1], curveX[1], curveYZ[1], count);
    for (i = 0; i < outCount; i++) {
        f32 t = (f32)i / (f32)(outCount - 1);
        SplineEval2D(t, &xy, valuesX, valuesY, timings[0], curveX[0], curveYZ[0], count);
        out[i].x = xy.x;
        out[i].y = xy.z;
        SplineEval2D(t, &xz, valuesX, valuesZ, timings[1], curveX[1], curveYZ[1], count);
        out[i].z = xz.z;
    }
}

// .text:0x00002D6C size:0x3A0 mapped:0x80641E00
void SplineSampleRing3D(Vec* out, VecRing* ring, int outCount) {
    f32 timings[2][17];
    f32 curveX[2][17];
    f32 curveYZ[2][17];
    f32 valuesX[17];
    f32 valuesY[17];
    f32 valuesZ[17];
    Vec point;
    VecXZ xy;
    VecXZ xz;
    int count;
    int i;

    if (ring == NULL) {
        return;
    }
    count = ring->count;
    RingBufferPeekNewest(ring, &point);
    i = 0;
    do {
        valuesX[i] = point.x;
        valuesY[i] = point.y;
        valuesZ[i] = point.z;
        i++;
    } while (RingBufferStepBack(ring, &point));

    ComputeChordSplines(valuesX, valuesY, timings[0], curveX[0], curveYZ[0], count);
    ComputeChordSplines(valuesX, valuesZ, timings[1], curveX[1], curveYZ[1], count);
    for (i = 0; i < outCount; i++) {
        f32 t = (f32)i / (f32)(outCount - 1);
        SplineEval2D(t, &xy, valuesX, valuesY, timings[0], curveX[0], curveYZ[0], count);
        out[i].x = xy.x;
        out[i].y = xy.z;
        SplineEval2D(t, &xz, valuesX, valuesZ, timings[1], curveX[1], curveYZ[1], count);
        out[i].z = xz.z;
    }
}

// .text:0x000028E4 size:0x488 mapped:0x80641978
void SplineEvalPoint3D(Vec* out, Vec* points, int count, f32 distance) {
    int i;
    f32 valuesX[17];
    f32 valuesY[17];
    f32 valuesZ[17];
    f32 timings[17];
    f32 curveX[17];
    f32 curveYZ[17];
    VecXZ xy;
    VecXZ xz;

    for (i = 0; i < count; i++) {
        valuesX[i] = points[i].x;
        valuesY[i] = points[i].y;
        valuesZ[i] = points[i].z;
    }

    ComputeChordSplines(valuesX, valuesY, timings, curveX, curveYZ, count);
    SplineEval2D(distance, &xy, valuesX, valuesY, timings, curveX, curveYZ, count);
    out->x = xy.x;
    out->y = xy.z;
    ComputeChordSplines(valuesX, valuesZ, timings, curveX, curveYZ, count);
    SplineEval2D(distance, &xz, valuesX, valuesZ, timings, curveX, curveYZ, count);
    out->z = xz.z;
}

// .text:0x000025E0 size:0x304 mapped:0x80641674
void running_roundBasePosition(f32 frame, VecXZ* outPos, VecXZ* points, int count) {
    int i;
    f32 valuesX[17];
    f32 valuesZ[17];
    f32 timings[17];
    f32 curveX[17];
    f32 curveZ[17];
    for (i = 0; i < count; i++) {
        valuesX[i] = points[i].x;
        valuesZ[i] = points[i].z;
    }
    ComputeChordSplines(valuesX, valuesZ, timings, curveX, curveZ, count);
    SplineEval2D(frame, outPos, valuesX, valuesZ, timings, curveX, curveZ, count);
}

// .text:0x00001B24 size:0xABC mapped:0x80640BB8
void ComputeChordSplines(f32* valuesX, f32* valuesZ, f32* timings, f32* curveX, f32* curveZ, int count) {
    s32 i;

    timings[0] = 0.f;
    for (i = 1; i < count; i++) {
        f32 x = valuesX[i] - valuesX[i - 1];
        f32 z = valuesZ[i] - valuesZ[i - 1];
        timings[i] = timings[i - 1] + dolsqrtf2(SQ(x) + SQ(z));
    }
    for (i = 1; i < count; i++) {
        timings[i] /= timings[count - 1];
    }

    SplineSecondDerivatives(timings, valuesX, curveX, count);
    SplineSecondDerivatives(timings, valuesZ, curveZ, count);
}

// .text:0x000019B0 size:0x174 mapped:0x80640A44
void SplineEval2D(f32 distance, VecXZ* out, const f32* valuesX, const f32* valuesZ, const f32* endLengths,
                const f32* curvatureX, const f32* curvatureZ, int keyCount) {
    out->x = SplineInterpolate(distance, endLengths, valuesX, curvatureX, keyCount);
    out->z = SplineInterpolate(distance, endLengths, valuesZ, curvatureZ, keyCount);
}

// .text:0x0000155C size:0x454 mapped:0x806405F0
void SplineSecondDerivatives(f32* timings, f32* values, f32* curve, int count) {
    int i;
    float sp98[17];
    float spd4[17];
    curve[0] = 0.f;
    curve[count - 1] = 0.f;
    {
        // s32 i;
        for (i = 0; i < count - 1; i++) {
            sp98[i] = timings[i + 1] - timings[i];
            spd4[i + 1] = (values[i + 1] - values[i]) / sp98[i];
        }
    }
    
    curve[1] = (spd4[2] - spd4[1]) - (sp98[0] * curve[0]);
    spd4[1] = 2.f * (timings[2] - timings[0]);
    {
        // int i;   
        for (i = 1; i < count - 2; i++) {
            f32 f = (sp98[i] / spd4[i]);
            curve[i + 1] = (spd4[i + 2] - spd4[i + 1]) - (f * curve[i]);
            spd4[i + 1] = (2.f * (timings[i + 2] - timings[i])) - (f * sp98[i]);
        }
    }

    curve[count - 2] -= (sp98[count - 2] * curve[count - 1]);

    {
        // int i;
        for (i = count - 2; i > 0; i--) {
            curve[i] = (curve[i] - sp98[i] * curve[i + 1]) / spd4[i];
        }
    }
}

// .text:0x000014A4 size:0xB8 mapped:0x80640538
f32 SplineInterpolate(f32 distance, const f32* endLengths, const f32* values, const f32* curvature, int keyCount) {
    int segment = 0;
    int end = keyCount - 1;
    while (segment < end) {
        int half = (segment + end) / 2;
        if (endLengths[half] < distance) {
            segment = half + 1;
        } else {
            end = half;
        }
    }
    if (segment > 0) {
        segment--;
    }
    
    {
        f32 localTime = distance - endLengths[segment];
        f32 intervalLength = endLengths[segment + 1] - endLengths[segment];
        // One expression: a separate variable for the linear term emits 2.0f before 3.0f in .rodata.
        return values[segment] + localTime * (localTime * (3.0f * curvature[segment] + (localTime * (curvature[segment + 1] - curvature[segment])) / intervalLength)
                                              + ((values[segment + 1] - values[segment]) / intervalLength - intervalLength * (2.0f * curvature[segment] + curvature[segment + 1])));
    }
}
