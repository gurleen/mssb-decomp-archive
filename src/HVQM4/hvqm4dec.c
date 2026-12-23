#include "HVQM4/hvqm4dec.h"

typedef struct HuffTree {
    /* 0x000 */ s32 next_node;
    /* 0x004 */ s32 root;
    /* 0x008 */ s16 array[2][0x200];
} HuffTree; // size: 0x808

typedef struct BitBuffer {
    /* 0x00 */ u8* ptr;
    /* 0x04 */ u8* start;
    /* 0x08 */ u32 size;
    /* 0x0C */ u8 value;
    /* 0x0D */ u8 bit;
} BitBuffer; // size: 0x10

typedef struct BitBufferWithTree {
    /* 0x00 */ BitBuffer buf;
    /* 0x10 */ HuffTree* tree;
} BitBufferWithTree;

typedef struct BlockData {
    /* 0x0 */ u8 value;
    // Low nibble selects the basis count or raw pixels (6). Bit 4 skips
    // the correction. Bits 5 and 6 select intra, previous or next.
    /* 0x1 */ u8 type;
} BlockData;

typedef struct StackState {
    /* 0x00 */ s32 plane_idx;
    /* 0x04 */ BlockData* line_prev;
    /* 0x08 */ BlockData* line_curr;
    /* 0x0C */ BlockData* line_next;
    /* 0x10 */ BlockData next;
    /* 0x12 */ BlockData curr;
    /* 0x14 */ u8 value_prev;
} StackState;

// A macroblock covers 8 x 8 luma pixels. Each plane lists the offsets of
// its 4 x 4 blocks in the padded descriptor grid and in the output image.
typedef struct Plane {
    /* 0x00 */ BlockData* padded;
    /* 0x04 */ BlockData* first;
    /* 0x08 */ u16 block_width;
    /* 0x0A */ u16 block_height;
    /* 0x0C */ u16 block_stride;
    /* 0x0E */ u16 padded_rows;
    /* 0x10 */ u16 blk_offs[4];
    /* 0x18 */ s32 pix_offs[4];
    /* 0x28 */ u16 width;
    /* 0x2A */ u16 height;
    /* 0x2C */ s32 size;
    /* 0x30 */ u8 h_shift;
    /* 0x31 */ u8 v_shift;
    /* 0x32 */ u8 blocks_x;
    /* 0x33 */ u8 blocks_y;
    /* 0x34 */ u8 block_count;
    /* 0x35 */ u8 pad[3];
} Plane; // size: 0x38

// Per-plane cursors used by both passes over a predicted frame.
typedef struct MCPlane {
    /* 0x00 */ s32 basis_run;
    /* 0x04 */ s32 dc;
    /* 0x08 */ BlockData* block;
    /* 0x0C */ BlockData* block_row;
    /* 0x10 */ u8* dst_row;
    /* 0x14 */ u8* dst;
    /* 0x18 */ u8* ref;
    /* 0x1C */ u8* prev;
    /* 0x20 */ u8* next;
    /* 0x24 */ u16 x_step;
    /* 0x28 */ s32 y_step;
    /* 0x2C */ s32 block_step;
    /* 0x30 */ s32 row_step;
} MCPlane; // size: 0x34

typedef struct VideoState {
    /* 0x0000 */ Plane planes[3];
    /* 0x00A8 */ HuffTree trees[6];
    /* 0x30D8 */ BitBufferWithTree dc_values[3];
    /* 0x3114 */ BitBufferWithTree dc_rle[3];
    /* 0x3150 */ BitBufferWithTree basis_scale[3];
    /* 0x318C */ BitBufferWithTree basis_num[2];
    /* 0x31B4 */ BitBufferWithTree basis_num_run[2];
    /* 0x31DC */ BitBuffer fixvl[3];
    /* 0x320C */ BitBufferWithTree mv_h;
    /* 0x3220 */ BitBufferWithTree mv_v;
    /* 0x3234 */ BitBufferWithTree mcb_proc;
    /* 0x3248 */ BitBufferWithTree mcb_type;
    /* 0x325C */ u16 nest_stride;
    /* 0x325E */ u16 nest_height;
    /* 0x3260 */ u8 is_landscape;
    /* 0x3261 */ u8 nest_data[0x3CC6 - 0x3261];
    /* 0x3CC6 */ s16 dc_max;
    /* 0x3CC8 */ s16 dc_min;
    /* 0x3CCA */ u8 basis_shift;
    /* 0x3CCB */ u8 dc_shift;
    /* 0x3CCC */ u8 mv_h_shift[2];
    /* 0x3CCE */ u8 mv_v_shift[2];
} VideoState; // size: 0x3CD0

// A change of prediction mode selects one of the other two modes.
const s32 lbl_800E82D8[2][3] = {
    { 1, 2, 0 },
    { 2, 0, 1 },
};

static u8 lbl_80328DA0[0x200];
static s32 lbl_80328FA0[16];
static s32 lbl_80328FE0[512];

s32 lbl_803CC3FC;
s32 lbl_803CC3F8;

static inline u8 getBit(BitBuffer* buf) {
    u8 bit;
    if (buf->bit == 0) {
        buf->value = *buf->ptr++;
        buf->bit = 0x80;
    }
    bit = buf->value & buf->bit;
    buf->bit >>= 1;
    return bit;
}

// .text:0x800E0488 size:0x360
void HVQInitTables(void) {
    int i;
    int n;

    for (i = 0, n = -128; i < 512; i++, n++) {
        lbl_80328DA0[i] = n < 0 ? 0 : n > 255 ? 255 : n;
    }
    lbl_80328FA0[0] = 0;
    for (i = 1; i < 16; i++) {
        lbl_80328FA0[i] = (4096 / (i << 4)) << 4;
    }
    lbl_80328FE0[0] = 0;
    for (i = 1; i < 512; i++) {
        lbl_80328FE0[i] = 4096 / i;
    }
}

// .text:0x800E07E8 size:0x11C
void HVQSetPlaneDesc(VideoInfo* info, s32 plane_idx, u8 h_samp, u8 v_samp) {
    Plane* plane = &info->state->planes[plane_idx];

    plane->h_shift = (h_samp == 2) ? 1 : 0;
    plane->width = info->width >> plane->h_shift;
    plane->v_shift = (v_samp == 2) ? 1 : 0;
    plane->height = info->height >> plane->v_shift;
    plane->size = plane->width * plane->height;
    plane->blocks_x = 2 >> plane->h_shift;
    plane->blocks_y = 2 >> plane->v_shift;
    plane->block_count = plane->blocks_x * plane->blocks_y;
    plane->block_width = info->width / (h_samp * 4);
    plane->block_height = info->height / (v_samp * 4);
    plane->block_stride = plane->block_width + 2;
    plane->padded_rows = plane->block_height + 2;
    plane->blk_offs[0] = 0;
    plane->blk_offs[3] = 1;
    plane->blk_offs[2] = (plane->blk_offs[1] = plane->block_stride) + 1;
    plane->pix_offs[0] = 0;
    plane->pix_offs[3] = 4;
    plane->pix_offs[2] = (plane->pix_offs[1] = plane->width * 4) + 4;
}

// .text:0x800E0904 size:0x3C4
s16 HVQReadTree(HuffTree* tree, BitBuffer* buf) {
    s16 scaled;

    if (getBit(buf)) {
        s32 idx = tree->next_node++;
        tree->array[0][idx] = HVQReadTree(tree, buf);
        tree->array[1][idx] = HVQReadTree(tree, buf);
        return idx;
    } else {
        s16 value = getBit(buf) ? 128 : 0;
        s16 v;
        value |= getBit(buf) ? 64 : 0;
        value |= getBit(buf) ? 32 : 0;
        value |= getBit(buf) ? 16 : 0;
        value |= getBit(buf) ? 8 : 0;
        value |= getBit(buf) ? 4 : 0;
        value |= getBit(buf) ? 2 : 0;
        value |= getBit(buf) ? 1 : 0;
        v = value;
        if (lbl_803CC3F8 && value > 0x7F) {
            v -= 0x100;
        }
        scaled = (u32)v << lbl_803CC3FC;
        tree->array[0][value] = scaled;
        return value;
    }
}

// .text:0x800E0CC8 size:0x98
s16 MvHuffDecode(BitBufferWithTree* bt) {
    BitBuffer* buf = &bt->buf;
    HuffTree* tree = bt->tree;
    s16 node = tree->root;
    u8 bit;

    while (node >= 0x100) {
        bit = getBit(buf);
        if (bit) {
            node = tree->array[1][node];
        } else {
            node = tree->array[0][node];
        }
    }
    return tree->array[0][node];
}

// The block reader and basis routines inline this traversal. Other paths
// call the standalone decoder above. Sharing a wrapper changes its registers.
static inline s16 readHuffman(BitBufferWithTree* bt) {
    BitBuffer* buf = &bt->buf;
    HuffTree* tree = bt->tree;
    s16 node = tree->root;

    while (node >= 0x100) {
        if (getBit(buf)) {
            node = tree->array[1][node];
        } else {
            node = tree->array[0][node];
        }
    }
    return tree->array[0][node];
}

// .text:0x800E0D60 size:0x354
void HVQDecodeBasisCounts(VideoState* state) {
    int run;
    BlockData* y;
    int rows;
    int width;
    BitBufferWithTree* values;
    BitBufferWithTree* runs;
    int x;
    s16 value;
    int chromaWidth;
    BitBufferWithTree* chromaValues;
    BitBufferWithTree* chromaRuns;
    int chromaRun;
    int chromaRows;
    BlockData* u;
    BlockData* v;
    int chromaX;
    int border = 2;
    int mask = 0xF;
    s16 chroma;
    Plane* luma = &state->planes[0];

    values = &state->basis_num[0];
    runs = &state->basis_num_run[0];
    y = luma->first;
    width = luma->block_width;
    rows = luma->block_height;
    run = 0;
    for (; rows > 0; rows--) {
        for (x = width; x > 0; x--) {
            if (run == 0) {
                value = readHuffman(values);
                if (value == 0) {
                    run = readHuffman(runs);
                }
                y->type = value;
                y++;
            } else {
                y->type = 0;
                y++;
                run--;
            }
        }
        y += border;
    }

    chromaValues = &state->basis_num[1];
    chromaRuns = &state->basis_num_run[1];
    u = state->planes[1].first;
    v = state->planes[2].first;
    chromaWidth = state->planes[1].block_width;
    chromaRows = state->planes[1].block_height;
    chromaRun = 0;
    for (; chromaRows > 0; chromaRows--) {
        for (chromaX = chromaWidth; chromaX > 0; chromaX--) {
            if (chromaRun == 0) {
                chroma = readHuffman(chromaValues);
                if (chroma == 0) {
                    chromaRun = readHuffman(chromaRuns);
                }
                {
                    s32 cb = chroma & mask;
                    s32 cr = (chroma >> 4) & mask;
                    (u++)->type = cb;
                    (v++)->type = cr;
                }
            } else {
                u->type = 0;
                v->type = 0;
                chromaRun--;
                u++;
                v++;
            }
        }
        u += border;
        v += border;
    }
}

// Endpoint symbols extend a DC difference with another signed value.
static inline s32 readDC(VideoState* state, BitBufferWithTree* stream) {
    s16 max = state->dc_max;
    s16 min = state->dc_min;
    s32 sum = 0;
    s16 value;

    do {
        value = MvHuffDecode(stream);
        sum += value;
    } while (min >= value || value >= max);
    return sum;
}

// .text:0x800E10B4 size:0x114
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
void IpicDcvDec(VideoState* state) {
    struct {
        int planeIndex;
        s32 stride;
    } scan;
    BlockData* curr;
    BlockData* prev;
    s32 rle;
    int value;
    s32 width;
    s32 x;
    s32 y;
    s16 delta;
    int above;
    u8 sample;

    for (scan.planeIndex = 0; scan.planeIndex < 3; scan.planeIndex++) {
        Plane* plane = &state->planes[scan.planeIndex];
        width = plane->block_width;
        curr = plane->first;
        y = plane->block_height;
        scan.stride = plane->block_stride;
        rle = 0;

        for (; y > 0; y--) {
            value = (prev = curr - scan.stride)->value;

            for (x = width; x > 0; x--, curr++) {
                if (rle == 0) {
#ifdef __MWERKS__
                    // This discarded test keeps the plane index in r15 across both reads.
                    (void)(width > 0);
#endif
                    delta = readDC(state, &state->dc_values[scan.planeIndex]);
                    if (delta == 0) {
                        rle = MvHuffDecode(&state->dc_rle[scan.planeIndex]);
                    }
                } else {
                    delta = 0;
                    rle--;
                }
                // Predict the next block from this sample and the one above it.
                above = (++prev)->value;
                sample = curr->value = (u8)(value + delta);
                value = (above + sample + 1) >> 1;
            }
            curr += 2;
        }
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x800E11C8 size:0x3A4
void HVQMakeNest(VideoState* state, s32 x, s32 y) {
    int stride = state->planes[0].block_stride;
    int width = state->planes[0].block_width;
    int height = state->planes[0].block_height;
    BlockData* src = state->planes[0].first + (x + y * stride);
    int cols;
    int rows;
    int padCols;
    u8* row;
    int mirrorCols;
    u8* dst;
    int mirrorRows;
    int padRows;
    int j;
    s32 i;

    // Reflect a short plane at most once, then zero-fill the rest of the nest.
    if (width < state->nest_stride) {
        cols = width;
        if ((mirrorCols = state->nest_stride - width) > width) {
            mirrorCols = width;
        }
        padCols = state->nest_stride - (cols + mirrorCols);
    } else {
        cols = state->nest_stride;
        padCols = 0;
        mirrorCols = 0;
    }
    if (height < state->nest_height) {
        rows = height;
        if ((mirrorRows = state->nest_height - height) > height) {
            mirrorRows = height;
        }
        padRows = state->nest_height - (rows + mirrorRows);
    } else {
        rows = state->nest_height;
        padRows = 0;
        mirrorRows = 0;
    }
    dst = &state->nest_data[0];
    for (i = rows; i > 0; i--) {
        BlockData* ptr = src;
        for (j = cols; j > 0; --j) {
            *dst++ = ((ptr++)->value >> 4) & 0xF;
        }
        for (j = mirrorCols; j > 0; j--) {
            *dst++ = ((--ptr)->value >> 4) & 0xF;
        }
        for (j = padCols; j > 0; j--) {
            *dst++ = 0;
        }
        src += stride;
    }
    row = dst - state->nest_stride;
    for (i = mirrorRows; i > 0; i--) {
        u8* ptr = row;
        for (j = state->nest_stride; j > 0; j--) {
            *dst++ = *ptr++;
        }
        row -= state->nest_stride;
    }
    for (i = padRows; i > 0; i--) {
        for (j = state->nest_stride; j > 0; j--) {
            *dst++ = 0;
        }
    }
}

// .text:0x800E156C size:0x19C
void WeightImBlock(u8* dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right) {
    s32 tmb;
    s32 lmr;
    s32 vph;
    s32 vmh;
    s32 v8;
    s32 tpl;
    s32 tpr;
    s32 bpr;
    s32 bpl;
    s32 tml;
    s32 tmr;
    s32 v2;
    s32 bml;
    s32 bmr;

    // The saturation table starts at -128. Add half a unit before rounding.
    v8 = ((value + 0x80) << 3) + 4;
    v2 = value * 2;
    tmb = top - bottom;
    lmr = left - right;
    vph = tmb + lmr;
    vmh = tmb - lmr;
    tpl = top + left - v2;
    tpr = top + right - v2;
    bpl = left + bottom - v2;
    bpr = bottom + right - v2;
    tml = top - left;
    tmr = top - right;
    bml = bottom - left;
    bmr = bottom - right;

    dst[0] = lbl_80328DA0[(tpl + (v8 + vph)) >> 3];
    dst[1] = lbl_80328DA0[(tml + (v8 + vph)) >> 3];
    dst[2] = lbl_80328DA0[(tmr + (v8 + vmh)) >> 3];
    dst[3] = lbl_80328DA0[(tpr + (v8 + vmh)) >> 3];
    dst += stride;
    dst[0] = lbl_80328DA0[((v8 + vph) - tml) >> 3];
    dst[1] = lbl_80328DA0[(v8 - bpr) >> 3];
    dst[2] = lbl_80328DA0[(v8 - bpl) >> 3];
    dst[3] = lbl_80328DA0[((v8 + vmh) - tmr) >> 3];
    dst += stride;
    dst[0] = lbl_80328DA0[((v8 - vmh) - bml) >> 3];
    dst[1] = lbl_80328DA0[(v8 - tpr) >> 3];
    dst[2] = lbl_80328DA0[(v8 - tpl) >> 3];
    dst[3] = lbl_80328DA0[((v8 - vph) - bmr) >> 3];
    dst += stride;
    dst[0] = lbl_80328DA0[(bpl + (v8 - vmh)) >> 3];
    dst[1] = lbl_80328DA0[(bml + (v8 - vmh)) >> 3];
    dst[2] = lbl_80328DA0[(bmr + (v8 - vph)) >> 3];
    dst[3] = lbl_80328DA0[(bpr + (v8 - vph)) >> 3];
}

// The I-frame nest already stores nibbles. A prediction uses the high
// nibble of each pixel in the reference image instead.
#define NEST_VALUE(p) (*(p))
#define PIXEL_VALUE(p) ((*(p) >> 4) & 0xF)
#define SAMPLE_BASIS(i, value)                         \
    do {                                               \
        if ((basis[i] = (value)) > max) {              \
            max = basis[i];                            \
        }                                              \
        if (basis[i] < min) {                          \
            min = basis[i];                            \
        }                                              \
    } while (0)
#define SAMPLE_ROW(i, read)                            \
    do {                                               \
        row += delta;                                  \
        p = row;                                       \
        SAMPLE_BASIS(i, read(p));                      \
        SAMPLE_BASIS((i) + 1, read(p += step));        \
        SAMPLE_BASIS((i) + 2, read(p += step));        \
        SAMPLE_BASIS((i) + 3, read(p += step));        \
    } while (0)

// .text:0x800E1708 size:0x4AC
s32 GetAotBasis(VideoState* state, u8* basis, s32* bits, u8* row, u32 nest_stride, s32 plane_idx) {
    u8 hi = *state->fixvl[plane_idx].ptr++;
    u16 code = (hi << 8) | *state->fixvl[plane_idx].ptr++;
    u8* p;
    u32 step;
    u32 delta;
    u8 min;
    u8 max;

    if (state->is_landscape) {
        row += ((code >> 6) & 31) * nest_stride + (code & 63);
        step = 1 << ((code >> 11) & 1);
        delta = nest_stride << ((code >> 12) & 1);
    } else {
        row += (code & 63) * nest_stride + ((code >> 6) & 31);
        step = 1 << ((code >> 12) & 1);
        delta = nest_stride << ((code >> 11) & 1);
    }

    min = max = basis[0] = NEST_VALUE(row);
    p = row;
    SAMPLE_BASIS(1, NEST_VALUE(p += step));
    SAMPLE_BASIS(2, NEST_VALUE(p += step));
    SAMPLE_BASIS(3, NEST_VALUE(p += step));
    SAMPLE_ROW(4, NEST_VALUE);
    SAMPLE_ROW(8, NEST_VALUE);
    SAMPLE_ROW(12, NEST_VALUE);

    *bits += readHuffman(&state->basis_scale[plane_idx]);
    if (code & 0x8000) {
        return (*bits + ((code >> 13) & 3)) * -lbl_80328FA0[max - min];
    }
    return (*bits + ((code >> 13) & 3)) * lbl_80328FA0[max - min];
}



// .text:0x800E1BB4 size:0x4EC
s32 GetMCAotBasis(VideoState* state, u8* basis, s32* bits, u8* row, u32 nest_stride, s32 plane_idx) {
    u8 hi = *state->fixvl[plane_idx].ptr++;
    u16 code = (hi << 8) | *state->fixvl[plane_idx].ptr++;
    u8* p;
    u32 step;
    u32 delta;
    u8 min;
    u8 max;

    if (state->is_landscape) {
        row += ((code >> 6) & 31) * nest_stride + (code & 63);
        step = 1 << ((code >> 11) & 1);
        delta = nest_stride << ((code >> 12) & 1);
    } else {
        row += (code & 63) * nest_stride + ((code >> 6) & 31);
        step = 1 << ((code >> 12) & 1);
        delta = nest_stride << ((code >> 11) & 1);
    }

    min = max = basis[0] = PIXEL_VALUE(row);
    p = row;
    SAMPLE_BASIS(1, PIXEL_VALUE(p += step));
    SAMPLE_BASIS(2, PIXEL_VALUE(p += step));
    SAMPLE_BASIS(3, PIXEL_VALUE(p += step));
    SAMPLE_ROW(4, PIXEL_VALUE);
    SAMPLE_ROW(8, PIXEL_VALUE);
    SAMPLE_ROW(12, PIXEL_VALUE);

    *bits += readHuffman(&state->basis_scale[plane_idx]);
    if (code & 0x8000) {
        return (*bits + ((code >> 13) & 3)) * -lbl_80328FA0[max - min];
    }
    return (*bits + ((code >> 13) & 3)) * lbl_80328FA0[max - min];
}



#undef SAMPLE_ROW
#undef SAMPLE_BASIS
#undef PIXEL_VALUE
#undef NEST_VALUE

// .text:0x800E20A0 size:0x270
s32 GetAotSum(VideoState* state, s32* result, u8 count, u8* nest, u32 nest_stride, s32 plane_idx) {
    s32 bits;
    u8 basis[16];
    s32 sum;

    bits = 0;

    result[0] = result[1] = result[2] = result[3] = result[4] = result[5] = result[6] = result[7] = result[8] =
        result[9] = result[10] = result[11] = result[12] = result[13] = result[14] = result[15] = 0;
    while (count--) {
        s32 factor = GetAotBasis(state, basis, &bits, nest, nest_stride, plane_idx);
        result[0] += factor * basis[0];
        result[1] += factor * basis[1];
        result[2] += factor * basis[2];
        result[3] += factor * basis[3];
        result[4] += factor * basis[4];
        result[5] += factor * basis[5];
        result[6] += factor * basis[6];
        result[7] += factor * basis[7];
        result[8] += factor * basis[8];
        result[9] += factor * basis[9];
        result[10] += factor * basis[10];
        result[11] += factor * basis[11];
        result[12] += factor * basis[12];
        result[13] += factor * basis[13];
        result[14] += factor * basis[14];
        result[15] += factor * basis[15];
    }
    sum = result[0] + result[1] + result[2] + result[3] + result[4] + result[5] + result[6] + result[7] + result[8] +
          result[9] + result[10] + result[11] + result[12] + result[13] + result[14] + result[15];
    return sum >> 4;
}

// .text:0x800E2310 size:0x270
s32 GetMCAotSum(VideoState* state, s32* result, u8 count, u8* nest, u32 nest_stride, s32 plane_idx) {
    s32 bits;
    u8 basis[16];
    s32 sum;

    bits = 0;

    result[0] = result[1] = result[2] = result[3] = result[4] = result[5] = result[6] = result[7] = result[8] =
        result[9] = result[10] = result[11] = result[12] = result[13] = result[14] = result[15] = 0;
    while (count--) {
        s32 factor = GetMCAotBasis(state, basis, &bits, nest, nest_stride, plane_idx);
        result[0] += factor * basis[0];
        result[1] += factor * basis[1];
        result[2] += factor * basis[2];
        result[3] += factor * basis[3];
        result[4] += factor * basis[4];
        result[5] += factor * basis[5];
        result[6] += factor * basis[6];
        result[7] += factor * basis[7];
        result[8] += factor * basis[8];
        result[9] += factor * basis[9];
        result[10] += factor * basis[10];
        result[11] += factor * basis[11];
        result[12] += factor * basis[12];
        result[13] += factor * basis[13];
        result[14] += factor * basis[14];
        result[15] += factor * basis[15];
    }
    sum = result[0] + result[1] + result[2] + result[3] + result[4] + result[5] + result[6] + result[7] + result[8] +
          result[9] + result[10] + result[11] + result[12] + result[13] + result[14] + result[15];
    return sum >> 4;
}

static inline void readPixelRow(BitBuffer* buf, u8* dst) {
    dst[0] = *buf->ptr++;
    dst[1] = *buf->ptr++;
    dst[2] = *buf->ptr++;
    dst[3] = *buf->ptr++;
}

static inline void readPixels(BitBuffer* buf, u8* dst, s32 stride) {
    s32 row;
    s32 col;
    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            dst[col] = *buf->ptr++;
        }
        dst += stride;
    }
}

// .text:0x800E2580 size:0x318
void IntraAotBlock(VideoState* state, u8* dst, s32 stride, u8 value, u8 type, s32 plane_idx) {
    s32 result[16];
    s32 shift;
    s32 mean;

    if (type == 6) {
        BitBuffer* buf = &state->fixvl[plane_idx];
        u8* row = dst;
        s32 i;
        for (i = 0; i != 4; i++) {
            readPixelRow(buf, row);
            row += stride;
        }
        return;
    }
    shift = state->basis_shift;
    mean = ((value + 0x80) << shift) -
           GetAotSum(state, result, type, state->nest_data, state->nest_stride, plane_idx);
    dst[0] = lbl_80328DA0[(result[0] + mean) >> shift];
    dst[1] = lbl_80328DA0[(result[1] + mean) >> shift];
    dst[2] = lbl_80328DA0[(result[2] + mean) >> shift];
    dst[3] = lbl_80328DA0[(result[3] + mean) >> shift];
    dst += stride;
    dst[0] = lbl_80328DA0[(result[4] + mean) >> shift];
    dst[1] = lbl_80328DA0[(result[5] + mean) >> shift];
    dst[2] = lbl_80328DA0[(result[6] + mean) >> shift];
    dst[3] = lbl_80328DA0[(result[7] + mean) >> shift];
    dst += stride;
    dst[0] = lbl_80328DA0[(result[8] + mean) >> shift];
    dst[1] = lbl_80328DA0[(result[9] + mean) >> shift];
    dst[2] = lbl_80328DA0[(result[10] + mean) >> shift];
    dst[3] = lbl_80328DA0[(result[11] + mean) >> shift];
    dst += stride;
    dst[0] = lbl_80328DA0[(result[12] + mean) >> shift];
    dst[1] = lbl_80328DA0[(result[13] + mean) >> shift];
    dst[2] = lbl_80328DA0[(result[14] + mean) >> shift];
    dst[3] = lbl_80328DA0[(result[15] + mean) >> shift];
}

// .text:0x800E2898 size:0x144
void IpicBlockDec(VideoState* state, u8* dst, s32 stride, StackState* stack) {
    if (stack->curr.type == 0) {
        u8 value = stack->curr.value;
        u8 top = (stack->line_prev->type & 0x77) ? value : stack->line_prev->value;
        u8 bottom = (stack->line_next->type & 0x77) ? value : stack->line_next->value;
        u8 right = (stack->next.type & 0x77) ? value : stack->next.value;
        WeightImBlock(dst, stride, value, top, bottom, stack->value_prev, right);
        stack->value_prev = value;
    } else if (stack->curr.type == 8) {
        u8 value = stack->curr.value;
        u8* p;
        dst[0] = dst[1] = dst[2] = dst[3] = value;
        p = dst + stride;
        p[0] = p[1] = p[2] = p[3] = value;
        p += stride;
        p[0] = p[1] = p[2] = p[3] = value;
        p += stride;
        p[0] = p[1] = p[2] = p[3] = value;
        stack->value_prev = value;
    } else {
        IntraAotBlock(state, dst, stride, stack->curr.value, stack->curr.type, stack->plane_idx);
        stack->value_prev = stack->next.value;
    }
    stack->line_prev++;
    stack->line_next++;
}

// .text:0x800E29DC size:0xD4
void IpicLineDec(VideoState* state, u8* dst, s32 stride, StackState* stack, s32 count) {
    stack->next = *stack->line_curr;
    stack->value_prev = stack->line_curr->value;
    for (count--; count > 0; count--) {
        stack->curr = stack->next;
        stack->next = *++stack->line_curr;
        IpicBlockDec(state, dst, stride, stack);
        dst += 4;
    }
    stack->curr = stack->next;
    stack->line_curr += 3;
    IpicBlockDec(state, dst, stride, stack);
    stack->line_prev += 2;
    stack->line_next += 2;
}

// .text:0x800E2AB0 size:0xDC
void IpicPlaneDec(VideoState* state, s32 plane_idx, u8* dst) {
    Plane* plane;
    BlockData** start;
    s32 i;
    s32 stride4;
    s32 stride;
    s32 width;
    BlockData* row;
    s32 blocks;
    StackState stack;
    u16 pixelWidth;

    plane = state->planes + plane_idx;
    start = &plane->first;
    width = plane->block_width;
    blocks = plane->block_stride;
    // MWCC keeps a copy of the pixel width across calls to the line decoder.
    stride = pixelWidth = state->planes[plane_idx].width;
    stride4 = 4 * plane->width;
    stack.plane_idx = plane_idx;
    row = *start;
    stack.line_prev = row;
    stack.line_curr = row;
    stack.line_next = row + blocks;
    IpicLineDec(state, dst, stride, &stack, width);
    dst += stride4;
    stack.line_prev = *start;
    for (i = plane->block_height - 2; i > 0; i--) {
        IpicLineDec(state, dst, stride, &stack, width);
        dst += stride4;
    }
    stack.line_next = stack.line_curr;
    IpicLineDec(state, dst, stride, &stack, width);
}

// .text:0x800E2B8C size:0x8C
void InitMCPlanes(Plane* plane, MCPlane* mc, u8* dst, u8* prev, u8* next) {
    int i;

    for (i = 0; i < 3; i++) {
        mc->basis_run = 0;
        mc->dc = 0x7F;
        mc->dst_row = dst;
        mc->prev = prev;
        mc->next = next;
        mc->block_row = mc->block = plane->first;
        mc->x_step = 8 >> plane->h_shift;
        mc->y_step = (8 >> plane->v_shift) * plane->width;
        mc->block_step = plane->blocks_x;
        mc->row_step = plane->block_stride * plane->blocks_y;
        mc++;
        dst += plane->size;
        prev += plane->size;
        next += plane->size;
        plane++;
    }
}

// .text:0x800E2C18 size:0x6D0
// Keep the destination in the same register even in the single-row cases.
#ifdef __MWERKS__
#pragma push
#pragma opt_lifetimes off
#endif
void MCCopyHalfPel4x4(u8* dst, s32 dst_stride, u8* src, s32 src_stride, s32 hpel_x, s32 hpel_y) {
    u8* a;
    u8* b;
    u8* d;

    if (hpel_x == 0 && hpel_y == 0) {
        a = src + src_stride;
        d = dst + dst_stride;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        d[0] = a[0];
        d[1] = a[1];
        d[2] = a[2];
        d[3] = a[3];
        a += src_stride;
        d += dst_stride;
        d[0] = a[0];
        d[1] = a[1];
        d[2] = a[2];
        d[3] = a[3];
        a += src_stride;
        d += dst_stride;
        d[0] = a[0];
        d[1] = a[1];
        d[2] = a[2];
        d[3] = a[3];
        return;
    }
    if (hpel_x != 0 && hpel_y == 0) {
        a = src + src_stride;
        d = dst + dst_stride;
        dst[0] = (src[0] + src[1] + 1) >> 1;
        dst[1] = (src[1] + src[2] + 1) >> 1;
        dst[2] = (src[2] + src[3] + 1) >> 1;
        dst[3] = (src[3] + src[4] + 1) >> 1;
        d[0] = (a[0] + a[1] + 1) >> 1;
        d[1] = (a[1] + a[2] + 1) >> 1;
        d[2] = (a[2] + a[3] + 1) >> 1;
        d[3] = (a[3] + a[4] + 1) >> 1;
        a += src_stride;
        d += dst_stride;
        d[0] = (a[0] + a[1] + 1) >> 1;
        d[1] = (a[1] + a[2] + 1) >> 1;
        d[2] = (a[2] + a[3] + 1) >> 1;
        d[3] = (a[3] + a[4] + 1) >> 1;
        a += src_stride;
        d += dst_stride;
        d[0] = (a[0] + a[1] + 1) >> 1;
        d[1] = (a[1] + a[2] + 1) >> 1;
        d[2] = (a[2] + a[3] + 1) >> 1;
        d[3] = (a[3] + a[4] + 1) >> 1;
        return;
    }
    if (hpel_x == 0 && hpel_y != 0) {
        b = src + src_stride;
        d = dst + dst_stride;
        dst[0] = (src[0] + b[0] + 1) >> 1;
        dst[1] = (src[1] + b[1] + 1) >> 1;
        dst[2] = (src[2] + b[2] + 1) >> 1;
        dst[3] = (src[3] + b[3] + 1) >> 1;
        a = b;
        b += src_stride;
        d[0] = (a[0] + b[0] + 1) >> 1;
        d[1] = (a[1] + b[1] + 1) >> 1;
        d[2] = (a[2] + b[2] + 1) >> 1;
        d[3] = (a[3] + b[3] + 1) >> 1;
        a += src_stride;
        b += src_stride;
        d += dst_stride;
        d[0] = (a[0] + b[0] + 1) >> 1;
        d[1] = (a[1] + b[1] + 1) >> 1;
        d[2] = (a[2] + b[2] + 1) >> 1;
        d[3] = (a[3] + b[3] + 1) >> 1;
        a += src_stride;
        b += src_stride;
        d += dst_stride;
        d[0] = (a[0] + b[0] + 1) >> 1;
        d[1] = (a[1] + b[1] + 1) >> 1;
        d[2] = (a[2] + b[2] + 1) >> 1;
        d[3] = (a[3] + b[3] + 1) >> 1;
        return;
    }
    if (hpel_x != 0 && hpel_y != 0) {
        b = src + src_stride;
        d = dst + dst_stride;
        dst[0] = (src[0] + src[1] + b[0] + b[1] + 2) >> 2;
        dst[1] = (src[1] + src[2] + b[1] + b[2] + 2) >> 2;
        dst[2] = (src[2] + src[3] + b[2] + b[3] + 2) >> 2;
        dst[3] = (src[3] + src[4] + b[3] + b[4] + 2) >> 2;
        a = b;
        b += src_stride;
        d[0] = (a[0] + a[1] + b[0] + b[1] + 2) >> 2;
        d[1] = (a[1] + a[2] + b[1] + b[2] + 2) >> 2;
        d[2] = (a[2] + a[3] + b[2] + b[3] + 2) >> 2;
        d[3] = (a[3] + a[4] + b[3] + b[4] + 2) >> 2;
        a += src_stride;
        b += src_stride;
        d += dst_stride;
        d[0] = (a[0] + a[1] + b[0] + b[1] + 2) >> 2;
        d[1] = (a[1] + a[2] + b[1] + b[2] + 2) >> 2;
        d[2] = (a[2] + a[3] + b[2] + b[3] + 2) >> 2;
        d[3] = (a[3] + a[4] + b[3] + b[4] + 2) >> 2;
        a += src_stride;
        b += src_stride;
        d += dst_stride;
        d[0] = (a[0] + a[1] + b[0] + b[1] + 2) >> 2;
        d[1] = (a[1] + a[2] + b[1] + b[2] + 2) >> 2;
        d[2] = (a[2] + a[3] + b[2] + b[3] + 2) >> 2;
        d[3] = (a[3] + a[4] + b[3] + b[4] + 2) >> 2;
    }
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x800E32E8 size:0xC4
void MotionComp(Plane* planes, MCPlane* input, s32 x, s32 y) {
    MCPlane* mc;
    Plane* plane;
    s32 i;
    s32 j;
    s32* offs;
    s32 n;
    s32 sx;
    s32 sy;
    u8* src;

    for (i = 0; i < 3; i++) {
        mc = input + i;
        plane = planes + i;
        sx = x >> (plane->h_shift + 1);
        sy = y >> (plane->v_shift + 1);
        src = &mc->ref[sx + sy * plane->width];
        n = plane->block_count;
        offs = plane->pix_offs;
        for (j = 0; j < n; j++) {
            s32 off = *offs++;
            u8* ref = src + off;
            u8* target = mc->dst + off;
            s32 stride = plane->width;
            MCCopyHalfPel4x4(target, stride, ref, stride, x & 1, y & 1);
        }
    }
}

// .text:0x800E33AC size:0x4B4
void HVQMarkMacroblock(VideoState* state, MCPlane* mc, s32 skip, s32 type) {
    Plane* plane = state->planes;
    int count;
    BlockData* blocks;
    u16* offs;
    u8 flags = (type << 5) | (skip << 4);
    int i;
    BlockData* u;
    int off;
    BlockData* y;
    int j;
    BitBufferWithTree* values;
    BitBufferWithTree* runs;
    BlockData* v;
    s16 value;

    if (skip == 1) {
        for (i = 0; i < 3; i++) {
            count = plane->block_count;
            blocks = mc->block;
            offs = plane->blk_offs;
            for (j = 0; j < count; j++) {
                blocks[*offs++].type = flags;
            }
            mc++;
            plane++;
        }
        return;
    }

    values = &state->basis_num[0];
    runs = &state->basis_num_run[0];
    count = plane->block_count;
    y = mc[0].block;
    offs = plane->blk_offs;
    for (j = 0; j < count; j++) {
        off = *offs++;
        if (mc[0].basis_run == 0) {
            value = readHuffman(values);
            if (value == 0) {
                y[off].type = flags;
                mc[0].basis_run = readHuffman(runs);
            } else {
                y[off].type = flags | value;
            }
        } else {
            y[off].type = flags;
            mc[0].basis_run--;
        }
    }

    plane = &state->planes[1];
    values = &state->basis_num[1];
    runs = &state->basis_num_run[1];
    count = plane->block_count;
    u = mc[1].block;
    v = mc[2].block;
    offs = plane->blk_offs;
    for (j = 0; j < count; j++) {
        off = *offs++;
        if (mc[1].basis_run == 0) {
            value = readHuffman(values);
            if (value == 0) {
                u[off].type = flags;
                v[off].type = flags;
                mc[1].basis_run = readHuffman(runs);
            } else {
                s32 cb = value & 0xF;
                s32 cr = (value >> 4) & 0xF;
                u[off].type = flags | cb;
                v[off].type = flags | cr;
            }
        } else {
            u[off].type = flags;
            v[off].type = flags;
            mc[1].basis_run--;
        }
    }
}

// .text:0x800E3860 size:0x5DC
void PrediAotBlock(VideoState* state, u8* dst, u8* src, s32 stride, u8 count, u8* nest, u32 nest_stride,
                 s32 plane_idx, s32 hpel_x, s32 hpel_y) {
    s32 result[16];
    u8 prediction[16];
    s32 residual[16];
    s32 basisMean;
    s32 max;
    s32 min;
    BitBufferWithTree* stream;
    s32 bias;
    s32 shift;
    s32 mean;
    s32 scale;
    int i;
    int j;

    basisMean = GetMCAotSum(state, result, count - 1, nest, nest_stride, plane_idx);
    MCCopyHalfPel4x4(prediction, 4, src, stride, hpel_x, hpel_y);
    mean = (prediction[0] + prediction[1] + prediction[2] + prediction[3] + prediction[4] + prediction[5] +
            prediction[6] + prediction[7] + prediction[8] + prediction[9] + prediction[10] + prediction[11] +
            prediction[12] + prediction[13] + prediction[14] + prediction[15] + 8) >> 4;

#define RESIDUAL(i)                                         \
    do {                                                    \
        if ((residual[i] = prediction[i] - mean) < min) {   \
            min = residual[i];                              \
        }                                                   \
        if (residual[i] > max) {                            \
            max = residual[i];                              \
        }                                                   \
    } while (0)

    max = min = residual[0] = prediction[0] - mean;
    RESIDUAL(1);
    RESIDUAL(2);
    RESIDUAL(3);
    RESIDUAL(4);
    RESIDUAL(5);
    RESIDUAL(6);
    RESIDUAL(7);
    RESIDUAL(8);
    RESIDUAL(9);
    RESIDUAL(10);
    RESIDUAL(11);
    RESIDUAL(12);
    RESIDUAL(13);
    RESIDUAL(14);
    RESIDUAL(15);
#undef RESIDUAL

    shift = state->basis_shift;
    stream = &state->dc_values[plane_idx];
    bias = (s32)((u32)(readDC(state, stream) >> state->dc_shift) << shift) - basisMean;
    scale = lbl_80328FE0[max - min] * (readDC(state, stream) >> state->dc_shift);
    for (i = 0; i < 16; i++) {
        result[i] += scale * residual[i] + bias;
    }
    for (i = 0, j = 0; i < 4; i++) {
        dst[0] = lbl_80328DA0[prediction[j] + (result[j] >> shift) + 128];
        j++;
        dst[1] = lbl_80328DA0[prediction[j] + (result[j] >> shift) + 128];
        j++;
        dst[2] = lbl_80328DA0[prediction[j] + (result[j] >> shift) + 128];
        j++;
        dst[3] = lbl_80328DA0[prediction[j] + (result[j] >> shift) + 128];
        j++;
        dst += stride;
    }
}

// .text:0x800E3E3C size:0x2A8
void BpicBlockDec(VideoState* state, MCPlane* input, s32 x, s32 y) {
    Plane* plane;
    u8* nest;
    MCPlane* mc;
    s32 i;

    // Basis coordinates in predicted blocks are relative to the luma
    // reference position, with a 32-column and 16-row bias.
    nest = (x >> 1) - 32 + input->ref + ((y >> 1) - 16) * state->planes->width;

    for (i = 0; i < 3; i++) {
        s32 j;
        u8* src;
        u16* boffs;
        s32* poffs;
        s32 n;
        s32 sy;

        mc = input + i;
        plane = state->planes + i;
        boffs = plane->blk_offs;
        poffs = plane->pix_offs;
        sy = y >> (plane->v_shift + 1);
        src = &mc->ref[sy * plane->width + (x >> (plane->h_shift + 1))];
        n = plane->block_count;
        for (j = 0; j < n; j++) {
            int off = *boffs++;
            s32 pos = *poffs++;
            u32 type = mc->block[off].type & 0xF;
            u8* dst = mc->dst + pos;
            if (type == 6) {
                BitBuffer* buf = &state->fixvl[i];
                readPixels(buf, dst, plane->width);
            } else {
                u8* ref = src + pos;
                if (type == 0) {
                    MCCopyHalfPel4x4(dst, plane->width, ref, plane->width, x & 1, y & 1);
                } else {
                    PrediAotBlock(state, dst, ref, plane->width, type, nest, state->planes[0].width, i, x & 1, y & 1);
                }
            }
        }
    }
}

// .text:0x800E40E4 size:0x158
void HVQDrawLayerCells(VideoState* inState, MCPlane* inMc) {
    s32 i;
    BlockData* blocks;
    s32 stride;
    s32 blockStride;
    u16* boffs;
    s32* poffs;
    s32 n;
    s32 j;
    VideoState* state;
    MCPlane* mc = inMc;
    Plane* plane = (state = inState)->planes;

    for (i = 0; i < 3; i++) {
        blocks = mc->block;
        boffs = plane->blk_offs;
        stride = plane->width;
        poffs = plane->pix_offs;
        blockStride = plane->block_stride;
        n = plane->block_count;

        for (j = 0; j < n; j++) {
            u16 off = *boffs++;
            u8* dst = mc->dst + *poffs++;
            BlockData* b = &blocks[off];
            u8 flags = b->type;
            u8 type = flags & 0xF;
            u8 value = b->value;

            if (type == 0) {
                u8 top = (blocks[off - blockStride].type & 0x77) ? value : blocks[off - blockStride].value;
                u8 left = (b[-1].type & 0x77) ? value : b[-1].value;
                u8 right = (b[1].type & 0x77) ? value : b[1].value;
                u8 bottom = (blocks[off + blockStride].type & 0x77) ? value : blocks[off + blockStride].value;
                WeightImBlock(dst, stride, value, top, bottom, left, right);
            } else {
                IntraAotBlock(state, dst, stride, value, type, i);
            }
        }
        mc++;
        plane++;
    }
}

static inline void readRun(BitBufferWithTree* stream, s32* out) {
    s16 part;

    *out = 0;
    do {
        part = MvHuffDecode(stream);
        *out += part;
    } while (part >= 255);
}

static inline void beginMCRow(MCPlane* mc) {
    s32 n;

    for (n = 0; n < 3; n++) {
        MCPlane* scan = &mc[n];
        scan->dst = scan->dst_row;
    }
}

static inline void nextMCBlock(MCPlane* mc) {
    s32 n;

    for (n = 0; n < 3; n++) {
        MCPlane* scan = &mc[n];
        scan->dst += scan->x_step;
        scan->block += scan->block_step;
    }
}

static inline void nextMCRow(MCPlane* mc) {
    s32 n;

    for (n = 0; n < 3; n++) {
        MCPlane* scan = &mc[n];
        scan->dst_row += scan->y_step;
        scan->block = scan->block_row += scan->row_step;
    }
}

// .text:0x800E423C size:0x498
void spread_PB_descMap(VideoInfo* info, MCPlane* mc) {
    struct {
        VideoInfo* info;
        s32 skip;
        int planeIndex;
        MCPlane* cursor;
        Plane* plane;
        BitBufferWithTree* dcStream;
        int count;
        u16* offsets;
        int offset;
        s32 delta;
        s32 dc;
    } scan;
    VideoState* state;
    s32 type;
    s32 skipRun;
    s32 typeRun;
    s32 x;
    s32 y;

    scan.info = info;
    state = scan.info->state;

    // The original reader assumes a type stream and, for inter blocks,
    // a skip stream. The movie player supplies both for P and B frames.
    if (state->mcb_proc.buf.ptr) {
        if (getBit(&state->mcb_proc.buf)) {
            scan.skip = 1;
        } else {
            scan.skip = 0;
        }
        readRun(&state->mcb_proc, &skipRun);
    }
    if (state->mcb_type.buf.ptr) {
        type = getBit(&state->mcb_type.buf) ? 2 : 0;
        type |= getBit(&state->mcb_type.buf) ? 1 : 0;
        readRun(&state->mcb_type, &typeRun);
    }
    for (y = 0; y < scan.info->height; y += 8) {
        beginMCRow(mc);
        for (x = 0; x < scan.info->width; x += 8) {
            if (typeRun == 0) {
                type = lbl_800E82D8[getBit(&state->mcb_type.buf) ? 1 : 0][type];
                readRun(&state->mcb_type, &typeRun);
            }
            typeRun--;
            if (type == 0) {
                scan.cursor = mc;
                scan.plane = state->planes;
                for (scan.planeIndex = 0; scan.planeIndex < 3; scan.planeIndex++) {
                    int j;

                    scan.count = scan.plane->block_count;
                    scan.dcStream = &state->dc_values[scan.planeIndex];
                    scan.offsets = scan.plane->blk_offs;
                    for (j = 0; j < scan.count; j++) {
                        scan.offset = *scan.offsets++;
                        scan.delta = readDC(state, scan.dcStream);
                        scan.dc = scan.cursor->dc + scan.delta;
                        scan.cursor->dc = scan.dc;
                        scan.cursor->block[scan.offset].value = scan.dc;
                    }
                    scan.cursor++;
                    scan.plane++;
                }
                HVQMarkMacroblock(state, mc, 0, type);
            } else {
                mc[0].dc = 127;
                mc[1].dc = 127;
                mc[2].dc = 127;
                if (skipRun == 0) {
                    scan.skip ^= 1;
                    readRun(&state->mcb_proc, &skipRun);
                }
                skipRun--;
                HVQMarkMacroblock(state, mc, scan.skip, type);
            }
            nextMCBlock(mc);
        }
        nextMCRow(mc);
    }
}

static inline void readMotion(BitBufferWithTree* bt, s32 shift, s32* mv) {
    s32 limit = 1 << (shift + 5);
    s32 code = MvHuffDecode(bt);
    u32 delta = (u32)code << shift;
    int i;

    for (i = shift - 1; i >= 0; --i) {
        delta += (!getBit(&bt->buf) ? 0 : 1) << i;
    }
    *mv += (s32)delta;
    if (*mv >= limit) {
        *mv -= limit << 1;
    } else if (*mv < -limit) {
        *mv += limit << 1;
    }
}

// .text:0x800E46D4 size:0x3F4
void BpicPlaneDec(VideoInfo* info, u8* dst, u8* prev, u8* next) {
    VideoState* state = info->state;
    s32 mvX;
    s32 mvY;
    s32 ref;
    s32 x;
    s32 y;
    int i;
    int j;
    u8* frame;
    BlockData* first;
    BlockData* block;
    MCPlane mc[3];

    InitMCPlanes(state->planes, mc, dst, prev, next);
    spread_PB_descMap(info, mc);

    frame = dst;
    for (i = 0; i < 3; i++) {
        mc[i].dst_row = frame;
        first = state->planes[i].first;
        mc[i].block_row = mc[i].block = first;
        frame += state->planes[i].size;
    }

    // Restart the vector predictor whenever the reference frame changes.
    ref = -1;
    for (y = 0; y < info->height; y += 8) {
        beginMCRow(mc);
        for (x = 0; x < info->width; x += 8) {
            u8 flags;
            s32 type;

            block = mc[0].block;
            flags = block->type;
            type = (flags >> 5) & 3;
            if (type == 0) {
                HVQDrawLayerCells(state, mc);
            } else {
                s32 nextRef = type - 1;

                if (nextRef != ref) {
                    ref = nextRef;
                    if (nextRef == 0) {
                        for (j = 0; j < 3; j++) {
                            mc[j].ref = mc[j].prev;
                        }
                    } else {
                        for (j = 0; j < 3; j++) {
                            mc[j].ref = mc[j].next;
                        }
                    }
                    mvY = 0;
                    mvX = 0;
                }

                readMotion(&state->mv_h, state->mv_h_shift[ref], &mvX);
                readMotion(&state->mv_v, state->mv_v_shift[ref], &mvY);

                if (!((flags >> 4) & 1)) {
                    BpicBlockDec(state, mc, (x << 1) + mvX, (y << 1) + mvY);
                } else {
                    MotionComp(state->planes, mc, (x << 1) + mvX, (y << 1) + mvY);
                }
            }
            nextMCBlock(mc);
        }
        nextMCRow(mc);
    }
}

// .text:0x800E4AC8 size:0x20
void HVQM4InitDecoder(void) {
    HVQInitTables();
}

// .text:0x800E4AE8 size:0x34
void HVQM4InitSeqObj(VideoInfo* info, u8* p) {
    info->width = (p[0] << 8) | p[1];
    info->height = (p[2] << 8) | p[3];
    info->h_samp = p[4];
    info->v_samp = p[5];
}

// .text:0x800E4B1C size:0x74
u32 HVQM4BuffSize(VideoInfo* info) {
    int w = info->width / 4;
    int cw = (info->h_samp == 2) ? (w >> 1) : w;
    int h = info->height / 4;
    int ch = (info->v_samp == 2) ? (h >> 1) : h;
    return ((w + 2) * (h + 2) + (cw + 2) * (ch + 2) * 2) * 2 + 0x3CD0;
}

// .text:0x800E4B90 size:0x464
void HVQM4SetBuffer(VideoInfo* info, VideoState* state) {
    BlockData* buf;
    Plane* plane;
    s32 i;

    info->state = state;
    HVQSetPlaneDesc(info, 0, 1, 1);
    HVQSetPlaneDesc(info, 1, info->h_samp, info->v_samp);
    HVQSetPlaneDesc(info, 2, info->h_samp, info->v_samp);
    if ((state->is_landscape = info->width >= info->height)) {
        state->nest_stride = 0x46;
        state->nest_height = 0x26;
    } else {
        state->nest_stride = 0x26;
        state->nest_height = 0x46;
    }
    state->basis_num[0].tree = state->basis_num[1].tree = &state->trees[3];
    state->basis_num_run[0].tree = state->basis_num_run[1].tree = &state->trees[1];
    state->dc_values[0].tree = state->dc_values[1].tree = state->dc_values[2].tree = &state->trees[0];
    state->dc_rle[0].tree = state->dc_rle[1].tree = state->dc_rle[2].tree = &state->trees[1];
    state->basis_scale[0].tree = state->basis_scale[1].tree = state->basis_scale[2].tree = &state->trees[2];
    state->mv_h.tree = state->mv_v.tree = &state->trees[4];
    state->mcb_proc.tree = state->mcb_type.tree = &state->trees[5];

    buf = (BlockData*)(state + 1);
    plane = state->planes;
    for (i = 0; i < 3; i++) {
        BlockData* p;
        s32 j;

        plane->padded = buf;
        plane->first = buf + plane->block_stride + 1;
        buf += plane->block_stride * plane->padded_rows;
        p = plane->padded;
        for (j = plane->block_stride; j > 0; j--) {
            p->value = 0x7F;
            p->type = 0xFF;
            p++;
        }
        p = buf;
        for (j = plane->block_stride; j > 0; j--) {
            p--;
            p->value = 0x7F;
            p->type = 0xFF;
        }
        p = plane->padded + plane->block_stride;
        for (j = plane->padded_rows - 2; j > 0; j--) {
            p->value = 0x7F;
            p->type = 0xFF;
            p += plane->block_stride;
        }
        p = plane->padded + plane->block_stride * 2 - 1;
        for (j = plane->padded_rows - 2; j > 0; j--) {
            p->value = 0x7F;
            p->type = 0xFF;
            p += plane->block_stride;
        }
        plane++;
    }
}

#define READ_BE32(p) (((u32)(p)[0] << 24) | ((u32)(p)[1] << 16) | ((u32)(p)[2] << 8) | (p)[3])

static inline void initBitBuffer(BitBuffer* buf, u8* data) {
    buf->size = READ_BE32(data);
    if (buf->size == 0) {
        buf->ptr = buf->start = NULL;
    } else {
        buf->ptr = buf->start = data + 4;
    }
    buf->bit = 0;
}

static inline void initTree(BitBufferWithTree* bt, s32 isSigned, s32 shift) {
    BitBuffer* buf = &bt->buf;
    HuffTree* tree = bt->tree;

    lbl_803CC3F8 = isSigned;
    lbl_803CC3FC = shift;
    tree->next_node = 0x100;
    if (buf->size) {
        tree->root = HVQReadTree(tree, buf);
    } else {
        tree->root = 0;
    }
}

// The first 13 streams have the same layout in I, P and B frames.
// Offsets are relative to the end of the frame header.
static inline void initFrameStreams(VideoState* state, u8* data, u8* payload, u32 firstOffset) {
    initBitBuffer(&state->basis_num[0].buf, payload + firstOffset);
    initBitBuffer(&state->basis_num_run[0].buf, payload + READ_BE32(data + 0x0C));
    initBitBuffer(&state->basis_num[1].buf, payload + READ_BE32(data + 0x10));
    initBitBuffer(&state->basis_num_run[1].buf, payload + READ_BE32(data + 0x14));
    initBitBuffer(&state->dc_values[0].buf, payload + READ_BE32(data + 0x18));
    initBitBuffer(&state->basis_scale[0].buf, payload + READ_BE32(data + 0x1C));
    initBitBuffer(&state->fixvl[0], payload + READ_BE32(data + 0x20));
    initBitBuffer(&state->dc_values[1].buf, payload + READ_BE32(data + 0x24));
    initBitBuffer(&state->basis_scale[1].buf, payload + READ_BE32(data + 0x28));
    initBitBuffer(&state->fixvl[1], payload + READ_BE32(data + 0x2C));
    initBitBuffer(&state->dc_values[2].buf, payload + READ_BE32(data + 0x30));
    initBitBuffer(&state->basis_scale[2].buf, payload + READ_BE32(data + 0x34));
    initBitBuffer(&state->fixvl[2], payload + READ_BE32(data + 0x38));
}

// .text:0x800E4FF4 size:0x928
void HVQM4DecodeIpic(VideoInfo* info, u8* data, u8* dst) {
    VideoState* state = info->state;
    u8* payload = data + 0x48;
    int i;

    state->basis_shift = data[1];
    initFrameStreams(state, data, payload, READ_BE32(data + 0x08));
    initBitBuffer(&state->dc_rle[0].buf, payload + READ_BE32(data + 0x3C));
    initBitBuffer(&state->dc_rle[1].buf, payload + READ_BE32(data + 0x40));
    initBitBuffer(&state->dc_rle[2].buf, payload + READ_BE32(data + 0x44));

    initTree(&state->basis_num[0], 0, 0);
    initTree(&state->basis_num_run[0], 0, 0);
    initTree(&state->dc_values[0], 1, data[0]);
    initTree(&state->basis_scale[0], 0, 2);
    state->dc_max = 127 << data[0];
    state->dc_min = (u32)-128 << data[0];

    HVQDecodeBasisCounts(state);
    IpicDcvDec(state);
    HVQMakeNest(state, (data[4] << 8) | data[5], (data[6] << 8) | data[7]);
    for (i = 0; i < 3; i++) {
        IpicPlaneDec(state, i, dst);
        dst += state->planes[i].size;
    }
}

// .text:0x800E591C size:0x24
void HVQM4DecodePpic(VideoInfo* info, u8* data, u8* dst, u8* prev) {
    HVQM4DecodeBpic(info, data, dst, prev, dst);
}

// .text:0x800E5940 size:0x9F0
void HVQM4DecodeBpic(VideoInfo* info, u8* data, u8* dst, u8* prev, u8* next) {
    VideoState* state = info->state;
    u8* payload = data + 0x4C;

    state->basis_shift = data[1];
    state->dc_shift = data[0];
    state->mv_h_shift[0] = data[2];
    state->mv_v_shift[0] = data[3];
    state->mv_h_shift[1] = data[4];
    state->mv_v_shift[1] = data[5];
    initFrameStreams(state, data, payload, READ_BE32(data + 0x08));
    initBitBuffer(&state->mv_h.buf, payload + READ_BE32(data + 0x3C));
    initBitBuffer(&state->mv_v.buf, payload + READ_BE32(data + 0x40));
    initBitBuffer(&state->mcb_type.buf, payload + READ_BE32(data + 0x44));
    initBitBuffer(&state->mcb_proc.buf, payload + READ_BE32(data + 0x48));

    initTree(&state->basis_num[0], 0, 0);
    initTree(&state->basis_num_run[0], 0, 0);
    initTree(&state->dc_values[0], 1, data[0]);
    initTree(&state->basis_scale[0], 0, 2);
    initTree(&state->mv_h, 1, 0);
    initTree(&state->mcb_type, 0, 0);
    state->dc_max = 127 << data[0];
    state->dc_min = (u32)-128 << data[0];

    BpicPlaneDec(info, dst, prev, next);
}

#undef READ_BE32
