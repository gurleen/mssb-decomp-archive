#include "static/sprt.h"
#include "string.h"

enum { DEFAULT_LAYER_BYTES = 0x1800 };

// .text:0x80036C88 size:0x3CC
// Fit the menu or gameplay sprite display lists into 0x22800 bytes.
// Returns TRUE when the requested sizes exceeded the space available.
BOOL SprtFitLayerSizes(u32* sizes, u32* out) {
    s32 i;
    s32 total;
    s32 difference;
    s32 remainder;
    s32 smallest;
    s32 index;
    s32 amount;

    memcpy(out, sizes, SPRT_LAYER_COUNT * sizeof(u32));
    total = 0;
    for (i = 0; i < SPRT_LAYER_COUNT; i++) {
        total += sizes[i];
    }
    difference = SPRT_LAYER_COUNT * DEFAULT_LAYER_BYTES - total;
    if (difference < 0) {
        // Shrink the smallest nonempty layer first. The last equal size wins.
        remainder = -difference;
        do {
            smallest = 0x7FFFFFFF;
            for (i = 0; i < SPRT_LAYER_COUNT; i++) {
                s32 size = out[i];

                if (size != 0 && smallest >= size) {
                    index = i;
                    smallest = size;
                }
            }
            amount = out[index];
            if (remainder <= amount) {
                amount = remainder;
            }
            out[index] -= amount;
            remainder -= amount;
        } while (remainder > 0 && amount != 0);
        if (remainder != 0) {
            for (i = 0; i < SPRT_LAYER_COUNT; i++) {
                out[i] = DEFAULT_LAYER_BYTES;
            }
        }
        return TRUE;
    }
    if (difference != 0) {
        s32 j;

        // Give each layer whole 32-byte blocks and put the remainder in layer zero.
        amount = difference / SPRT_LAYER_COUNT / 32 * 32;
        for (j = 0; j < SPRT_LAYER_COUNT; j++) {
            out[j] += amount;
        }
        difference -= amount * SPRT_LAYER_COUNT;
        out[0] += difference;
    }
    return FALSE;
}
