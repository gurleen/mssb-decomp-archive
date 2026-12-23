#include "HVQM4/hvqm4dec.h"

// Signed step index adjustment and quantization steps for IMA ADPCM.
s32 lbl_80117FE0[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8,
};

s32 lbl_80118020[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17,
    19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118,
    130, 143, 157, 173, 190, 209, 230, 253, 279, 307,
    337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
    876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066,
    2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358,
    5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
    15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

// .text:0x800DFDD4 size:0x6B4
void DecodeImaAdpcmFrames(u8* src, u8* dst, s32 channels, u32 type, u32 samples, HVQM4AudioChannel* state) {
    s32 delta[2];
    s32 step[2];
    s32 sample[2];
    s32 index[2];
    s32 high;
    s32 code;
    s32 i;

    if (src != NULL) {
        // The first record of each block stores one predictor per channel.
        if (type == 1) {
            for (i = 0; i < channels; i++) {
                u8 hi = *src++;
                u8 lo = *src++;
                state[i].sample = (hi << 8) | (lo & 0x80);
                state[i].stepIndex = lo & 0x7F;
            }
            // Initial samples wrap only after passing the end pointer.
            // Subsequent samples below wrap on equality as well.
            for (i = channels - 1; i >= 0; i--) {
                *(s16*)dst = state[i].sample;
                dst += 2;
                if (state[i].end != NULL && dst > state[i].end) {
                    dst = state[i].start;
                }
            }
            samples--;
        }
        high = 1;
    } else {
        return;
    }
    for (i = 0; i < channels; i++) {
        sample[i] = state[i].sample;
        index[i] = state[i].stepIndex;
    }
    while (samples != 0) {
        for (i = 0; i < channels; i++) {
            if (high) {
                code = *src >> 4;
            } else {
                code = *src++ & 0xF;
            }
            step[i] = lbl_80118020[index[i]];
            delta[i] = step[i] >> 3;
            if (code & 1) {
                delta[i] += step[i] >> 2;
            }
            if (code & 2) {
                delta[i] += step[i] >> 1;
            }
            if (code & 4) {
                delta[i] += step[i];
            }
            if (code & 8) {
                delta[i] = -delta[i];
            }
            sample[i] += delta[i];
            if (sample[i] > 32767) {
                sample[i] = 32767;
            } else if (sample[i] < -32768) {
                sample[i] = -32768;
            }
            index[i] += lbl_80117FE0[code];
            if (index[i] < 0) {
                index[i] = 0;
            } else if (index[i] > 88) {
                index[i] = 88;
            }
            high ^= 1;
        }
        for (i = channels - 1; i >= 0; i--) {
            if (channels == 2) {
                *(s16*)dst = (s16)sample[i];
                dst += 2;
            } else {
                *(s16*)dst = (s16)sample[i];
                *(s16*)(dst + 2) = (s16)sample[i];
                dst += 4;
            }
            if (state[i].end != NULL && dst >= state[i].end) {
                dst = state[i].start;
            }
        }
        for (i = 0; i < channels; i++) {
            state[i].src = src;
            state[i].nibble = (u8)high;
            state[i].dst = dst;
            state[i].sample = (s16)sample[i];
            state[i].stepIndex = (u8)index[i];
        }
        samples--;
    }
}
