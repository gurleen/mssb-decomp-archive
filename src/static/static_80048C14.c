#include "static/static_80048C14.h"
#include "Dolphin/gx.h"
#include "string.h"
#include "static/UnknownHomes_Static.h"

// GX performance counters: the latest reading, and the lowest and highest since the last reset
typedef struct GXMetrics {
    /* 0x00 */ u32 cur[11];
    /* 0x2C */ u32 min[11];
    /* 0x58 */ u32 max[11];
} GXMetrics; // size: 0x84

GXPerf0 gPerf0Metrics[] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18,
    19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
};
GXPerf1 gPerf1Metrics[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22,
};

GXMetrics gPerfCounters;

s32 gPerfResetFrames = 1;
s32 gPerfCounterSel[2] = { 0, 0 };

u32 gPerfMeterOn;

static inline void ResetMetrics(void) {
    memset(gPerfCounters.max, 0, sizeof(gPerfCounters.max));
    memset(gPerfCounters.min, 0xFF, sizeof(gPerfCounters.min));
    gPerfResetFrames = 300;
}

// .text:0x80048EA8 size:0x10
s32 PerfMeterGetCounter(s32 which) {
    return gPerfCounterSel[which];
}

// .text:0x80048E00 size:0xA8
s32 PerfMeterSelectCounter(s32 which, s32 value) {
    s32 count = 35;

    if (which != 0) {
        count = 23;
    }
    if (value >= count) {
        value = 0;
    } else if (value < 0) {
        value = count - 1;
    }
    if (value != gPerfCounterSel[which]) {
        gPerfCounterSel[which] = value;
        ResetMetrics();
    }
    return value;
}

// .text:0x80048D4C size:0xB4
void PerfMeterBeginFrame(void) {
    if (gPerfMeterOn != 0) {
        GXSetGPMetric(gPerf0Metrics[gPerfCounterSel[0]], gPerf1Metrics[gPerfCounterSel[1]]);
        GXClearGPMetric();
        if (gPerf0Metrics[gPerfCounterSel[0]] == GX_PERF0_CLOCKS) {
            GXReadGP0Metric();
        }
        if (gPerf1Metrics[gPerfCounterSel[1]] == GX_PERF1_CLOCKS) {
            GXReadGP1Metric();
        }
        GXSetVCacheMetric(GX_VC_ALL);
        GXClearVCacheMetric();
        GXClearPixMetric();
    }
}

// .text:0x80048C28 size:0x124
void PerfMeterEndFrame(void) {
    s32 i;

    if (gPerfMeterOn != 0) {
        GXSetDrawSync(0xABCD);
        while (GXReadDrawSync() != 0xABCD) {
        }
        GXReadGPMetric(&gPerfCounters.cur[0], &gPerfCounters.cur[1]);
        GXReadVCacheMetric(&gPerfCounters.cur[2], &gPerfCounters.cur[3], &gPerfCounters.cur[4]);
        GXReadPixMetric(&gPerfCounters.cur[5], &gPerfCounters.cur[6], &gPerfCounters.cur[7], &gPerfCounters.cur[8],
                        &gPerfCounters.cur[9], &gPerfCounters.cur[10]);
        if (--gPerfResetFrames == 0) {
            ResetMetrics();
        }
        i = 11;
        while (i-- != 0) {
            if (gPerfCounters.min[i] > gPerfCounters.cur[i]) {
                gPerfCounters.min[i] = gPerfCounters.cur[i];
            }
            if (gPerfCounters.max[i] < gPerfCounters.cur[i]) {
                gPerfCounters.max[i] = gPerfCounters.cur[i];
            }
        }
    }
}

// .text:0x80048C1C size:0xC
// Only the early return is left; whatever followed it compiled to nothing
void PerfMeterDraw(void) {
    if (gPerfMeterOn == 0) {
        return;
    }
}

// .text:0x80048C14 size:0x8
void PerfMeterEnable(u32 enable) {
    gPerfMeterOn = enable;
}
