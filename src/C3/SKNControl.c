#include "C3/SKNControl.h"
#include "string.h"
#include "Dolphin/PPCArch.h"


typedef struct TexHeaderEntry {
    /* 0x00 */ u16 id;
    /* 0x02 */ u8 _02[2];
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u8 _0C[0x20 - 0x0C];
} TexHeaderEntry; // size: 0x20

// .text:0x800BF074 size:0x130
void SKNLoadFile(sHdr* hdr) {
    SK1List* sk1;
    u32 i;
    SK2List* sk2;
    SKAccList* skAcc;

    if (hdr->sk1ListArray) {
        hdr->sk1ListArray = (SK1List*)((u32)hdr->sk1ListArray + (u32)hdr);
    }
    if (hdr->sk2ListArray) {
        hdr->sk2ListArray = (SK2List*)((u32)hdr->sk2ListArray + (u32)hdr);
    }
    if (hdr->skAccListArray) {
        hdr->skAccListArray = (SKAccList*)((u32)hdr->skAccListArray + (u32)hdr);
    }
    if (hdr->flushIndices) {
        hdr->flushIndices = (void*)((u32)hdr->flushIndices + (u32)hdr);
    }
    for (i = 0; i < hdr->numSk1List; i++) {
        sk1 = &hdr->sk1ListArray[i];
        sk1->vertSrc = (void*)((u32)sk1->vertSrc + (u32)hdr);
    }
    for (i = 0; i < hdr->numSk2List; i++) {
        sk2 = &hdr->sk2ListArray[i];
        sk2->vertSrc = (void*)((u32)sk2->vertSrc + (u32)hdr);
        sk2->weights = (void*)((u32)sk2->weights + (u32)hdr);
    }
    for (i = 0; i < hdr->numSkAccList; i++) {
        skAcc = &hdr->skAccListArray[i];
        skAcc->vertSrc = (void*)((u32)skAcc->vertSrc + (u32)hdr);
        skAcc->weights = (void*)((u32)skAcc->weights + (u32)hdr);
        skAcc->vertIndices = (void*)((u32)skAcc->vertIndices + (u32)hdr);
    }
    SKNInit();
}

#ifdef __MWERKS__ // clang-format off
// .text:0x800BF1A4 size:0x1C
asm void SKNFlushByIndex1(register u16* indices, register u32 count, register void* base) {
    nofralloc
    mtctr r4
    subi r3, r3, 0x2
L_800BF1AC:
    lhzu r6, 0x2(r3)
    mulli r7, r6, 0x18
    dcbf r7, r5
    bdnz L_800BF1AC
    blr
}

// .text:0x800BF1C0 size:0x28
asm void SKNFlushByIndex2(register u16* indices, register u32 count, register void* base) {
    nofralloc
    mtctr r4
    subi r3, r3, 0x2
L_800BF1C8:
    lhzu r6, 0x2(r3)
    add r7, r6, r6
    add r6, r7, r6
    add r6, r6, r6
    add r6, r6, r6
    dcbf r6, r5
    bdnz L_800BF1C8
    blr
}

// .text:0x800BF1E8 size:0x1C
asm void SKNBzero32B(register void* base, register u32 size) {
    nofralloc
    li r0, 0x0
    srwi r4, r4, 5
    mtctr r4
L_800BF1F4:
    dcbz r0, r3
    addi r3, r3, 0x20
    bdnz L_800BF1F4
    blr
}
#else
void SKNFlushByIndex1(u16* indices, u32 count, void* base) {
    for (; count != 0; count--) {
        DCFlushRange((u8*)base + *indices++ * 0x18, 0x18);
    }
}

void SKNFlushByIndex2(u16* indices, u32 count, void* base) {
    for (; count != 0; count--) {
        DCFlushRange((u8*)base + *indices++ * 0xC, 0xC);
    }
}

void SKNBzero32B(void* base, u32 size) {
    memset(base, 0, size & ~0x1F);
}
#endif // clang-format on

#ifdef __MWERKS__
#define LOCKED_CACHE 0xE0000000
#else
static u8 lockedCache[0x4000] __attribute__((aligned(32)));
#define LOCKED_CACHE lockedCache
#endif

// .text:0x800BF204 size:0xA4
void SKNInit(void) {
    if (!(PPCMfhid2() & 0x10000000)) {
        DCInvalidateRange((void*)LOCKED_CACHE, 0x4000);
        LCEnable();
    }
    lbl_803CB724[0] = (void*)LOCKED_CACHE;
    lbl_803CB724[1] = (void*)(LOCKED_CACHE + 0x1000);
    lbl_803CB724[2] = (void*)(LOCKED_CACHE + 0x2000);
    lbl_803CB724[3] = (void*)(LOCKED_CACHE + 0x3000);
    lbl_803CB6FC.buffers[0].src = (s16*)LOCKED_CACHE;
    lbl_803CB6FC.buffers[0].indices = (u16*)(LOCKED_CACHE + 0x1000);
    lbl_803CB6FC.buffers[0].weights = (u8*)(LOCKED_CACHE + 0x1800);
    lbl_803CB6FC.buffers[1].src = (s16*)(LOCKED_CACHE + 0x2000);
    lbl_803CB6FC.buffers[1].indices = (u16*)(LOCKED_CACHE + 0x3000);
    lbl_803CB6FC.buffers[1].weights = (u8*)(LOCKED_CACHE + 0x3800);
    GQRSetup5(8, 4, 8, 4);
}

// Each locked-cache buffer holds vertices in place. Two-bone batches use
// the next buffer for weights. GQR6 reads s16 components and GQR7 reads f32.
static inline void skinSingle(SK1List* list, u8 buffer, char* positions, u32 bytes, BOOL floatVertices) {
    s16* data = (s16*)(list->vertSrcOffset + (u32)lbl_803CB724[buffer]);

    if (floatVertices) {
        SKN1Vecs16Norms16(list->m, data, data, list->count);
    } else {
        SKN1Vecs16Norms16NoTouch(list->m, data, data, list->count);
    }
    LCStoreData((void*)((u32)list->vertDst + (u32)positions), lbl_803CB724[buffer], bytes);
}

static inline void skinPair(SK2List* list, u8 buffer, char* positions, u32 blocks, BOOL floatVertices) {
    s16* data = (s16*)(list->vertSrcOffset + (u32)lbl_803CB724[buffer]);

    if (floatVertices) {
        SKN2Vecs16Norms16NoTouch(list->m0, list->m1, lbl_803CB724[buffer + 1], data, data, list->count);
    } else {
        SKN2Vecs16Norms16Gqr6(list->m0, list->m1, lbl_803CB724[buffer + 1], data, data, list->count);
    }
    LCStoreBlocks((void*)((u32)list->vertDst + (u32)positions), lbl_803CB724[buffer], blocks);
}

// .text:0x800BF2A8 size:0x5F4
void SKNItLockedCache(sBone** bones, sHdr* hdr, char* positionArray) {
    u32 i;
    u16 size[2]; // Bytes for the one-bone lists, 32-byte blocks for the two-bone lists
    SK1List* sk1;
    SK2List* sk2;
    SKAccList* skAcc;
    u32 length;

    GQRSetup6(hdr->posNrmShift, 7, hdr->posNrmShift, 7);
    if (hdr->numSk1List) {
        sk1 = hdr->sk1ListArray;
        length = sk1->vertSrcOffset + sk1->count * 0xC;
        LCLoadData(lbl_803CB724[0], sk1->vertSrc, length);
        size[0] = length;
        for (i = 0; i < hdr->numSk1List - 1; i++) {
            length = hdr->sk1ListArray[i + 1].vertSrcOffset + hdr->sk1ListArray[i + 1].count * 0xC;
            LCLoadData(lbl_803CB724[((i + 1) & 1) * 2], hdr->sk1ListArray[i + 1].vertSrc, length);
            size[(i + 1) & 1] = length;
            sk1 = &hdr->sk1ListArray[i];
            PSMTXReorder(bones[sk1->boneIndex]->skinMtx, (f32(*)[3])sk1->m);
            LCQueueWait(1);
            skinSingle(sk1, (i & 1) * 2, positionArray, size[i & 1], FALSE);
        }
        sk1 = &hdr->sk1ListArray[i];
        PSMTXReorder(bones[sk1->boneIndex]->skinMtx, (f32(*)[3])sk1->m);
        skinSingle(sk1, (i & 1) * 2, positionArray, size[i & 1], FALSE);
    }

    if (hdr->numSk2List) {
        u32 bytes;
        u8 buffer;

        bytes = hdr->sk2ListArray->vertSrcOffset + hdr->sk2ListArray->count * 0xC;
        size[0] = SKNLC2TouchData(0, hdr->sk2ListArray->vertSrc, bytes);
        SKNLC2TouchData(1, hdr->sk2ListArray->weights, hdr->sk2ListArray->count * 2);
        for (i = 0; i < hdr->numSk2List - 1; i++) {
            sk2 = &hdr->sk2ListArray[i];
            bytes = hdr->sk2ListArray[i + 1].vertSrcOffset + hdr->sk2ListArray[i + 1].count * 0xC;
            size[(i + 1) & 1] = SKNLC2TouchData(((i + 1) & 1) * 2, hdr->sk2ListArray[i + 1].vertSrc, bytes);
            buffer = ((i + 1) & 1) * 2;
            SKNLC2TouchData(buffer + 1, hdr->sk2ListArray[i + 1].weights, hdr->sk2ListArray[i + 1].count * 2);
            PSMTXReorder(bones[sk2->bone0Index]->skinMtx, (f32(*)[3])sk2->m0);
            PSMTXReorder(bones[sk2->bone1Index]->skinMtx, (f32(*)[3])sk2->m1);
            LCQueueWait(2);
            skinPair(sk2, (i & 1) * 2, positionArray, size[i & 1], FALSE);
        }
        sk2 = &hdr->sk2ListArray[i];
        PSMTXReorder(bones[sk2->bone0Index]->skinMtx, (f32(*)[3])sk2->m0);
        PSMTXReorder(bones[sk2->bone1Index]->skinMtx, (f32(*)[3])sk2->m1);
        LCQueueWait(0);
        skinPair(sk2, (i & 1) * 2, positionArray, size[i & 1], FALSE);
    }

    if (hdr->numSkAccList) {
        if (hdr->skBzeroSize) {
            SKNBzero32B((char*)((u32)hdr->skBzeroBase + (u32)positionArray), (hdr->skBzeroSize + 0x1F) & 0x07FFFFFF);
        }
        skAcc = hdr->skAccListArray;
        SKNLCAccTouchData(0, skAcc->vertSrc, skAcc->vertIndices, skAcc->weights, skAcc->count, 0xC);
        LCQueueWait(0);
        for (i = 0; i < hdr->numSkAccList - 1; i++) {
            SKNLCAccTouchData((i + 1) & 1, hdr->skAccListArray[i + 1].vertSrc,
                              hdr->skAccListArray[i + 1].vertIndices, hdr->skAccListArray[i + 1].weights,
                              hdr->skAccListArray[i + 1].count, 0xC);
            skAcc = &hdr->skAccListArray[i];
            PSMTXReorder(bones[skAcc->boneIndex]->skinMtx, (f32(*)[3])skAcc->m);
            SKNAccVecs16Norms16Iu162(skAcc->m, skAcc->count, lbl_803CB6FC.buffers[i & 1].src,
                                     (s16*)((u32)skAcc->vertDst + (u32)positionArray),
                                     lbl_803CB6FC.buffers[i & 1].indices, lbl_803CB6FC.buffers[i & 1].weights);
        }
        skAcc = &hdr->skAccListArray[i];
        PSMTXReorder(bones[skAcc->boneIndex]->skinMtx, (f32(*)[3])skAcc->m);
        SKNAccVecs16Norms16Iu162(skAcc->m, skAcc->count, lbl_803CB6FC.buffers[i & 1].src,
                                 (s16*)((u32)skAcc->vertDst + (u32)positionArray),
                                 lbl_803CB6FC.buffers[i & 1].indices, lbl_803CB6FC.buffers[i & 1].weights);
        DCStoreRange((char*)((u32)hdr->skBzeroBase + (u32)positionArray), (hdr->skBzeroSize + 0x1F) & 0x07FFFFFF);
        if (hdr->flushCount) {
            SKNFlushByIndex2(hdr->flushIndices, hdr->flushCount, (char*)((u32)hdr->skAccListArray->vertDst + (u32)positionArray));
        }
    }
}

// .text:0x800BF89C size:0x5F4
void SKNIt(sBone** bones, sHdr* hdr, char* positionArray) {
    u32 i;
    u16 size[2]; // Bytes for the one-bone lists, 32-byte blocks for the two-bone lists
    SK1List* sk1;
    SK2List* sk2;
    SKAccList* skAcc;
    u32 length;

    GQRSetup7(hdr->posNrmShift, 0, hdr->posNrmShift, 0);
    if (hdr->numSk1List) {
        sk1 = hdr->sk1ListArray;
        length = sk1->vertSrcOffset + sk1->count * 0x18;
        LCLoadData(lbl_803CB724[0], sk1->vertSrc, length);
        size[0] = length;
        for (i = 0; i < hdr->numSk1List - 1; i++) {
            length = hdr->sk1ListArray[i + 1].vertSrcOffset + hdr->sk1ListArray[i + 1].count * 0x18;
            LCLoadData(lbl_803CB724[((i + 1) & 1) * 2], hdr->sk1ListArray[i + 1].vertSrc, length);
            size[(i + 1) & 1] = length;
            sk1 = &hdr->sk1ListArray[i];
            PSMTXReorder(bones[sk1->boneIndex]->skinMtx, (f32(*)[3])sk1->m);
            LCQueueWait(1);
            skinSingle(sk1, (i & 1) * 2, positionArray, size[i & 1], TRUE);
        }
        sk1 = &hdr->sk1ListArray[i];
        PSMTXReorder(bones[sk1->boneIndex]->skinMtx, (f32(*)[3])sk1->m);
        skinSingle(sk1, (i & 1) * 2, positionArray, size[i & 1], TRUE);
    }

    if (hdr->numSk2List) {
        u32 bytes;
        u8 buffer;

        bytes = hdr->sk2ListArray->vertSrcOffset + hdr->sk2ListArray->count * 0x18;
        size[0] = SKNLC2TouchData(0, hdr->sk2ListArray->vertSrc, bytes);
        SKNLC2TouchData(1, hdr->sk2ListArray->weights, hdr->sk2ListArray->count * 2);
        for (i = 0; i < hdr->numSk2List - 1; i++) {
            sk2 = &hdr->sk2ListArray[i];
            bytes = hdr->sk2ListArray[i + 1].vertSrcOffset + hdr->sk2ListArray[i + 1].count * 0x18;
            size[(i + 1) & 1] = SKNLC2TouchData(((i + 1) & 1) * 2, hdr->sk2ListArray[i + 1].vertSrc, bytes);
            buffer = ((i + 1) & 1) * 2;
            SKNLC2TouchData(buffer + 1, hdr->sk2ListArray[i + 1].weights, hdr->sk2ListArray[i + 1].count * 2);
            PSMTXReorder(bones[sk2->bone0Index]->skinMtx, (f32(*)[3])sk2->m0);
            PSMTXReorder(bones[sk2->bone1Index]->skinMtx, (f32(*)[3])sk2->m1);
            LCQueueWait(2);
            skinPair(sk2, (i & 1) * 2, positionArray, size[i & 1], TRUE);
        }
        sk2 = &hdr->sk2ListArray[i];
        PSMTXReorder(bones[sk2->bone0Index]->skinMtx, (f32(*)[3])sk2->m0);
        PSMTXReorder(bones[sk2->bone1Index]->skinMtx, (f32(*)[3])sk2->m1);
        LCQueueWait(0);
        skinPair(sk2, (i & 1) * 2, positionArray, size[i & 1], TRUE);
    }

    if (hdr->numSkAccList) {
        if (hdr->skBzeroSize) {
            SKNBzero32B((char*)((u32)hdr->skBzeroBase + (u32)positionArray), (hdr->skBzeroSize + 0x1F) & 0x07FFFFFF);
        }
        skAcc = hdr->skAccListArray;
        SKNLCAccTouchData(0, skAcc->vertSrc, skAcc->vertIndices, skAcc->weights, skAcc->count, 0x18);
        LCQueueWait(0);
        for (i = 0; i < hdr->numSkAccList - 1; i++) {
            SKNLCAccTouchData((i + 1) & 1, hdr->skAccListArray[i + 1].vertSrc,
                              hdr->skAccListArray[i + 1].vertIndices, hdr->skAccListArray[i + 1].weights,
                              hdr->skAccListArray[i + 1].count, 0x18);
            skAcc = &hdr->skAccListArray[i];
            PSMTXReorder(bones[skAcc->boneIndex]->skinMtx, (f32(*)[3])skAcc->m);
            SKNAccVecs16Norms16Iu161(skAcc->m, skAcc->count, lbl_803CB6FC.buffers[i & 1].src,
                                     (s16*)((u32)skAcc->vertDst + (u32)positionArray),
                                     lbl_803CB6FC.buffers[i & 1].indices, lbl_803CB6FC.buffers[i & 1].weights);
        }
        skAcc = &hdr->skAccListArray[i];
        PSMTXReorder(bones[skAcc->boneIndex]->skinMtx, (f32(*)[3])skAcc->m);
        SKNAccVecs16Norms16Iu161(skAcc->m, skAcc->count, lbl_803CB6FC.buffers[i & 1].src,
                                 (s16*)((u32)skAcc->vertDst + (u32)positionArray),
                                 lbl_803CB6FC.buffers[i & 1].indices, lbl_803CB6FC.buffers[i & 1].weights);
        DCStoreRange((char*)((u32)hdr->skBzeroBase + (u32)positionArray), (hdr->skBzeroSize + 0x1F) & 0x07FFFFFF);
        if (hdr->flushCount) {
            SKNFlushByIndex1(hdr->flushIndices, hdr->flushCount, (char*)((u32)hdr->skAccListArray->vertDst + (u32)positionArray));
        }
    }
}

#ifdef __MWERKS__ // clang-format off
// .text:0x800BFE90 size:0x10C
asm void SKN1Vecs16Norms16(register Mtx34 m, register s16* srcBase, register s16* dstBase, register u32 count) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    subi r6, r6, 0x1
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    mtctr r6
    psq_l f0, 0x0(r3), 0, 0
    subi r4, r4, 0x8
    psq_l f1, 0x8(r3), 1, 0
    subi r5, r5, 0x4
    psq_l f6, 0x24(r3), 0, 0
    psq_lu f8, 0x8(r4), 0, 7
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f9, 0x8(r4), 0, 7
    ps_madds0 f11, f0, f8, f6
    psq_l f2, 0xc(r3), 0, 0
    ps_madds0 f12, f1, f8, f7
    psq_l f3, 0x14(r3), 1, 0
    ps_muls1 f13, f0, f9
    psq_lu f10, 0x8(r4), 0, 7
    ps_muls1 f14, f1, f9
    psq_l f5, 0x20(r3), 1, 0
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_l f4, 0x18(r3), 0, 0
    ps_madds0 f13, f2, f10, f13
    psq_lu f8, 0x8(r4), 0, 7
    ps_madds0 f14, f3, f10, f14
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    psq_lu f9, 0x8(r4), 0, 7
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_lu f10, 0x8(r4), 0, 7
L_800BFF20:
    ps_madds0 f11, f0, f8, f6
    psq_stu f15, 0x4(r5), 0, 7
    ps_madds0 f12, f1, f8, f7
    psq_stu f16, 0x8(r5), 1, 7
    ps_muls1 f13, f0, f9
    psq_stu f17, 0x4(r5), 0, 7
    ps_muls1 f14, f1, f9
    psq_stu f18, 0x8(r5), 1, 7
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_lu f8, 0x8(r4), 0, 7
    ps_madds0 f13, f2, f10, f13
    ps_madds0 f14, f3, f10, f14
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    psq_lu f9, 0x8(r4), 0, 7
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_lu f10, 0x8(r4), 0, 7
    bdnz L_800BFF20
    psq_stu f15, 0x4(r5), 0, 7
    psq_stu f16, 0x8(r5), 1, 7
    psq_stu f17, 0x4(r5), 0, 7
    psq_stu f18, 0x8(r5), 1, 7
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    addi r1, r1, 0x40
    blr
}

// .text:0x800BFF9C size:0x10C
asm void SKN1Vecs16Norms16NoTouch(register Mtx34 m, register s16* srcBase, register s16* dstBase, register u32 count) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f14, 0x8(r1)
    stfd f15, 0x10(r1)
    subi r6, r6, 0x1
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    mtctr r6
    psq_l f0, 0x0(r3), 0, 0
    subi r4, r4, 0x4
    psq_l f1, 0x8(r3), 1, 0
    subi r5, r5, 0x2
    psq_l f6, 0x24(r3), 0, 0
    psq_lu f8, 0x4(r4), 0, 6
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f9, 0x4(r4), 0, 6
    ps_madds0 f11, f0, f8, f6
    psq_l f2, 0xc(r3), 0, 0
    ps_madds0 f12, f1, f8, f7
    psq_l f3, 0x14(r3), 1, 0
    ps_muls1 f13, f0, f9
    psq_lu f10, 0x4(r4), 0, 6
    ps_muls1 f14, f1, f9
    psq_l f5, 0x20(r3), 1, 0
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_l f4, 0x18(r3), 0, 0
    ps_madds0 f13, f2, f10, f13
    psq_lu f8, 0x4(r4), 0, 6
    ps_madds0 f14, f3, f10, f14
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    psq_lu f9, 0x4(r4), 0, 6
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_lu f10, 0x4(r4), 0, 6
L_800C002C:
    ps_madds0 f11, f0, f8, f6
    psq_stu f15, 0x2(r5), 0, 6
    ps_madds0 f12, f1, f8, f7
    psq_stu f16, 0x4(r5), 1, 6
    ps_muls1 f13, f0, f9
    psq_stu f17, 0x2(r5), 0, 6
    ps_muls1 f14, f1, f9
    psq_stu f18, 0x4(r5), 1, 6
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_lu f8, 0x4(r4), 0, 6
    ps_madds0 f13, f2, f10, f13
    ps_madds0 f14, f3, f10, f14
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    psq_lu f9, 0x4(r4), 0, 6
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_lu f10, 0x4(r4), 0, 6
    bdnz L_800C002C
    psq_stu f15, 0x2(r5), 0, 6
    psq_stu f16, 0x4(r5), 1, 6
    psq_stu f17, 0x2(r5), 0, 6
    psq_stu f18, 0x4(r5), 1, 6
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    addi r1, r1, 0x40
    blr
}

// .text:0x800C00A8 size:0x220
asm void SKN2Vecs16Norms16NoTouch(register Mtx34 m0, register Mtx34 m1, register u8* wtBase, register s16* srcBase, register s16* dstBase, register u32 count) {
    nofralloc
    stwu r1, -0xa0(r1)
    stfd f14, 0x8(r1)
    subi r9, r8, 0x1
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    stfd f19, 0x30(r1)
    stfd f20, 0x38(r1)
    stfd f21, 0x40(r1)
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    stfd f24, 0x58(r1)
    stfd f25, 0x60(r1)
    stfd f26, 0x68(r1)
    stfd f27, 0x70(r1)
    mtctr r9
    psq_l f0, 0x0(r3), 0, 0
    subi r6, r6, 0x8
    psq_l f1, 0x8(r3), 1, 0
    subi r7, r7, 0x4
    psq_l f6, 0x24(r3), 0, 0
    subi r5, r5, 0x2
    psq_lu f8, 0x8(r6), 0, 7
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f9, 0x8(r6), 0, 7
    psq_lu f27, 0x2(r5), 0, 5
    ps_madds0 f15, f0, f8, f6
    psq_l f2, 0xc(r3), 0, 0
    ps_madds0 f16, f1, f8, f7
    psq_l f3, 0x14(r3), 1, 0
    ps_muls1 f17, f0, f9
    psq_lu f10, 0x8(r6), 0, 7
    ps_muls1 f18, f1, f9
    psq_l f5, 0x20(r3), 1, 0
    ps_madds1 f15, f2, f8, f15
    psq_l f19, 0x0(r4), 0, 0
    ps_madds1 f16, f3, f8, f16
    psq_l f4, 0x18(r3), 0, 0
    ps_madds0 f17, f2, f10, f17
    psq_l f20, 0x8(r4), 1, 0
    ps_madds0 f18, f3, f10, f18
    psq_l f21, 0xc(r4), 0, 0
    ps_madds0 f15, f4, f9, f15
    psq_l f22, 0x14(r4), 1, 0
    ps_madds0 f16, f5, f9, f16
    psq_l f23, 0x18(r4), 0, 0
    ps_madds1 f17, f4, f10, f17
    psq_l f24, 0x20(r4), 1, 0
    ps_madds1 f18, f5, f10, f18
    psq_l f25, 0x24(r4), 0, 0
    ps_muls0 f15, f15, f27
    psq_l f26, 0x2c(r4), 1, 0
    ps_muls0 f16, f16, f27
    ps_muls0 f17, f17, f27
    ps_muls0 f18, f18, f27
    ps_madds0 f11, f19, f8, f25
    ps_madds0 f12, f20, f8, f26
    ps_muls1 f13, f19, f9
    ps_muls1 f14, f20, f9
    ps_madds1 f11, f21, f8, f11
    ps_madds1 f12, f22, f8, f12
    ps_madds0 f13, f21, f10, f13
    psq_lu f8, 0x8(r6), 0, 7
    ps_madds0 f14, f22, f10, f14
    ps_madds0 f11, f23, f9, f11
    ps_madds0 f12, f24, f9, f12
    ps_madds1 f13, f23, f10, f13
    ps_madds1 f14, f24, f10, f14
    psq_lu f9, 0x8(r6), 0, 7
    ps_madds1 f11, f11, f27, f15
    ps_madds1 f12, f12, f27, f16
    ps_madds1 f13, f13, f27, f17
    psq_lu f10, 0x8(r6), 0, 7
    ps_madds1 f14, f14, f27, f18
L_800C01D4:
    ps_madds0 f15, f0, f8, f6
    psq_stu f11, 0x4(r7), 0, 7
    ps_madds0 f16, f1, f8, f7
    psq_stu f12, 0x8(r7), 1, 7
    ps_muls1 f17, f0, f9
    psq_stu f13, 0x4(r7), 0, 7
    ps_muls1 f18, f1, f9
    psq_stu f14, 0x8(r7), 1, 7
    ps_madds1 f15, f2, f8, f15
    ps_madds1 f16, f3, f8, f16
    ps_madds0 f17, f2, f10, f17
    ps_madds0 f18, f3, f10, f18
    ps_madds0 f15, f4, f9, f15
    ps_madds0 f16, f5, f9, f16
    psq_lu f27, 0x2(r5), 0, 5
    ps_madds1 f17, f4, f10, f17
    ps_madds1 f18, f5, f10, f18
    ps_muls0 f15, f15, f27
    ps_muls0 f16, f16, f27
    ps_muls0 f17, f17, f27
    ps_muls0 f18, f18, f27
    ps_madds0 f11, f19, f8, f25
    ps_madds0 f12, f20, f8, f26
    ps_muls1 f13, f19, f9
    ps_muls1 f14, f20, f9
    ps_madds1 f11, f21, f8, f11
    ps_madds1 f12, f22, f8, f12
    ps_madds0 f13, f21, f10, f13
    psq_lu f8, 0x8(r6), 0, 7
    ps_madds0 f14, f22, f10, f14
    ps_madds0 f11, f23, f9, f11
    ps_madds0 f12, f24, f9, f12
    ps_madds1 f13, f23, f10, f13
    ps_madds1 f14, f24, f10, f14
    psq_lu f9, 0x8(r6), 0, 7
    ps_madds1 f11, f11, f27, f15
    ps_madds1 f12, f12, f27, f16
    ps_madds1 f13, f13, f27, f17
    psq_lu f10, 0x8(r6), 0, 7
    ps_madds1 f14, f14, f27, f18
    bdnz L_800C01D4
    psq_stu f11, 0x4(r7), 0, 7
    psq_stu f12, 0x8(r7), 1, 7
    psq_stu f13, 0x4(r7), 0, 7
    psq_stu f14, 0x8(r7), 1, 7
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    lfd f24, 0x58(r1)
    lfd f25, 0x60(r1)
    lfd f26, 0x68(r1)
    lfd f27, 0x70(r1)
    addi r1, r1, 0xa0
    blr
}

// .text:0x800C02C8 size:0x220
asm void SKN2Vecs16Norms16Gqr6(register Mtx34 m0, register Mtx34 m1, register u8* wtBase, register s16* srcBase, register s16* dstBase, register u32 count) {
    nofralloc
    stwu r1, -0xa0(r1)
    stfd f14, 0x8(r1)
    subi r9, r8, 0x1
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    stfd f17, 0x20(r1)
    stfd f18, 0x28(r1)
    stfd f19, 0x30(r1)
    stfd f20, 0x38(r1)
    stfd f21, 0x40(r1)
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    stfd f24, 0x58(r1)
    stfd f25, 0x60(r1)
    stfd f26, 0x68(r1)
    stfd f27, 0x70(r1)
    mtctr r9
    psq_l f0, 0x0(r3), 0, 0
    subi r6, r6, 0x4
    psq_l f1, 0x8(r3), 1, 0
    subi r7, r7, 0x2
    psq_l f6, 0x24(r3), 0, 0
    subi r5, r5, 0x2
    psq_lu f8, 0x4(r6), 0, 6
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f9, 0x4(r6), 0, 6
    psq_lu f27, 0x2(r5), 0, 5
    ps_madds0 f15, f0, f8, f6
    psq_l f2, 0xc(r3), 0, 0
    ps_madds0 f16, f1, f8, f7
    psq_l f3, 0x14(r3), 1, 0
    ps_muls1 f17, f0, f9
    psq_lu f10, 0x4(r6), 0, 6
    ps_muls1 f18, f1, f9
    psq_l f5, 0x20(r3), 1, 0
    ps_madds1 f15, f2, f8, f15
    psq_l f19, 0x0(r4), 0, 0
    ps_madds1 f16, f3, f8, f16
    psq_l f4, 0x18(r3), 0, 0
    ps_madds0 f17, f2, f10, f17
    psq_l f20, 0x8(r4), 1, 0
    ps_madds0 f18, f3, f10, f18
    psq_l f21, 0xc(r4), 0, 0
    ps_madds0 f15, f4, f9, f15
    psq_l f22, 0x14(r4), 1, 0
    ps_madds0 f16, f5, f9, f16
    psq_l f23, 0x18(r4), 0, 0
    ps_madds1 f17, f4, f10, f17
    psq_l f24, 0x20(r4), 1, 0
    ps_madds1 f18, f5, f10, f18
    psq_l f25, 0x24(r4), 0, 0
    ps_muls0 f15, f15, f27
    psq_l f26, 0x2c(r4), 1, 0
    ps_muls0 f16, f16, f27
    ps_muls0 f17, f17, f27
    ps_muls0 f18, f18, f27
    ps_madds0 f11, f19, f8, f25
    ps_madds0 f12, f20, f8, f26
    ps_muls1 f13, f19, f9
    ps_muls1 f14, f20, f9
    ps_madds1 f11, f21, f8, f11
    ps_madds1 f12, f22, f8, f12
    ps_madds0 f13, f21, f10, f13
    psq_lu f8, 0x4(r6), 0, 6
    ps_madds0 f14, f22, f10, f14
    ps_madds0 f11, f23, f9, f11
    ps_madds0 f12, f24, f9, f12
    ps_madds1 f13, f23, f10, f13
    ps_madds1 f14, f24, f10, f14
    psq_lu f9, 0x4(r6), 0, 6
    ps_madds1 f11, f11, f27, f15
    ps_madds1 f12, f12, f27, f16
    ps_madds1 f13, f13, f27, f17
    psq_lu f10, 0x4(r6), 0, 6
    ps_madds1 f14, f14, f27, f18
L_800C03F4:
    ps_madds0 f15, f0, f8, f6
    psq_stu f11, 0x2(r7), 0, 6
    ps_madds0 f16, f1, f8, f7
    psq_stu f12, 0x4(r7), 1, 6
    ps_muls1 f17, f0, f9
    psq_stu f13, 0x2(r7), 0, 6
    ps_muls1 f18, f1, f9
    psq_stu f14, 0x4(r7), 1, 6
    ps_madds1 f15, f2, f8, f15
    ps_madds1 f16, f3, f8, f16
    ps_madds0 f17, f2, f10, f17
    ps_madds0 f18, f3, f10, f18
    ps_madds0 f15, f4, f9, f15
    ps_madds0 f16, f5, f9, f16
    psq_lu f27, 0x2(r5), 0, 5
    ps_madds1 f17, f4, f10, f17
    ps_madds1 f18, f5, f10, f18
    ps_muls0 f15, f15, f27
    ps_muls0 f16, f16, f27
    ps_muls0 f17, f17, f27
    ps_muls0 f18, f18, f27
    ps_madds0 f11, f19, f8, f25
    ps_madds0 f12, f20, f8, f26
    ps_muls1 f13, f19, f9
    ps_muls1 f14, f20, f9
    ps_madds1 f11, f21, f8, f11
    ps_madds1 f12, f22, f8, f12
    ps_madds0 f13, f21, f10, f13
    psq_lu f8, 0x4(r6), 0, 6
    ps_madds0 f14, f22, f10, f14
    ps_madds0 f11, f23, f9, f11
    ps_madds0 f12, f24, f9, f12
    ps_madds1 f13, f23, f10, f13
    ps_madds1 f14, f24, f10, f14
    psq_lu f9, 0x4(r6), 0, 6
    ps_madds1 f11, f11, f27, f15
    ps_madds1 f12, f12, f27, f16
    ps_madds1 f13, f13, f27, f17
    psq_lu f10, 0x4(r6), 0, 6
    ps_madds1 f14, f14, f27, f18
    bdnz L_800C03F4
    psq_stu f11, 0x2(r7), 0, 6
    psq_stu f12, 0x4(r7), 1, 6
    psq_stu f13, 0x2(r7), 0, 6
    psq_stu f14, 0x4(r7), 1, 6
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    lfd f24, 0x58(r1)
    lfd f25, 0x60(r1)
    lfd f26, 0x68(r1)
    lfd f27, 0x70(r1)
    addi r1, r1, 0xa0
    blr
}

// .text:0x800C04E8 size:0x148
asm void SKNAccVecs16Norms16Iu161(register Mtx34 m, register u16 count, register s16* srcBase, register s16* dstBase, register u16* indices, register u8* weights) {
    nofralloc
    stwu r1, -0xa0(r1)
    subi r7, r7, 0x2
    stfd f14, 0x8(r1)
    lhzu r9, 0x2(r7)
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    add r11, r9, r9
    stfd f17, 0x20(r1)
    add r9, r9, r11
    stfd f18, 0x28(r1)
    add r9, r9, r9
    stfd f19, 0x30(r1)
    add r9, r9, r9
    stfd f20, 0x38(r1)
    add r9, r9, r9
    stfd f21, 0x40(r1)
    add r10, r9, r6
    stfd f22, 0x48(r1)
    subi r8, r8, 0x1
    stfd f23, 0x50(r1)
    mtctr r4
    psq_l f0, 0x0(r3), 0, 0
    subi r5, r5, 0x8
    psq_l f1, 0x8(r3), 1, 0
    psq_l f6, 0x24(r3), 0, 0
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f8, 0x8(r5), 0, 7
    psq_lu f9, 0x8(r5), 0, 7
    psq_l f2, 0xc(r3), 0, 0
    psq_l f3, 0x14(r3), 1, 0
    psq_lu f10, 0x8(r5), 0, 7
    psq_l f5, 0x20(r3), 1, 0
    psq_l f4, 0x18(r3), 0, 0
L_800C056C:
    ps_madds0 f11, f0, f8, f6
    psq_lu f23, 0x1(r8), 1, 5
    ps_madds0 f12, f1, f8, f7
    ps_muls1 f13, f0, f9
    psq_l f19, 0x0(r10), 0, 7
    ps_muls1 f14, f1, f9
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_l f20, 0x8(r10), 1, 7
    ps_madds0 f13, f2, f10, f13
    ps_madds0 f14, f3, f10, f14
    psq_l f21, 0xc(r10), 0, 7
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    lhzu r9, 0x2(r7)
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_l f22, 0x14(r10), 1, 7
    ps_madds0 f19, f15, f23, f19
    psq_lu f8, 0x8(r5), 0, 7
    ps_madds0 f20, f16, f23, f20
    psq_lu f9, 0x8(r5), 0, 7
    ps_madds0 f21, f17, f23, f21
    psq_lu f10, 0x8(r5), 0, 7
    ps_madds0 f22, f18, f23, f22
    add r11, r9, r9
    psq_st f19, 0x0(r10), 0, 7
    add r9, r9, r11
    psq_st f20, 0x8(r10), 1, 7
    add r9, r9, r9
    psq_st f21, 0xc(r10), 0, 7
    add r9, r9, r9
    psq_st f22, 0x14(r10), 1, 7
    add r9, r9, r9
    dcbst r0, r10
    add r10, r9, r6
    bdnz L_800C056C
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    addi r1, r1, 0xa0
    blr
}

// .text:0x800C0630 size:0x140
asm void SKNAccVecs16Norms16Iu162(register Mtx34 m, register u16 count, register s16* srcBase, register s16* dstBase, register u16* indices, register u8* weights) {
    nofralloc
    stwu r1, -0xa0(r1)
    subi r7, r7, 0x2
    stfd f14, 0x8(r1)
    lhzu r9, 0x2(r7)
    stfd f15, 0x10(r1)
    stfd f16, 0x18(r1)
    add r11, r9, r9
    stfd f17, 0x20(r1)
    add r9, r9, r11
    stfd f18, 0x28(r1)
    add r9, r9, r9
    stfd f19, 0x30(r1)
    add r9, r9, r9
    stfd f20, 0x38(r1)
    add r10, r9, r6
    stfd f21, 0x40(r1)
    subi r8, r8, 0x1
    stfd f22, 0x48(r1)
    stfd f23, 0x50(r1)
    mtctr r4
    psq_l f0, 0x0(r3), 0, 0
    subi r5, r5, 0x4
    psq_l f1, 0x8(r3), 1, 0
    psq_l f6, 0x24(r3), 0, 0
    psq_l f7, 0x2c(r3), 1, 0
    psq_lu f8, 0x4(r5), 0, 6
    psq_lu f9, 0x4(r5), 0, 6
    psq_l f2, 0xc(r3), 0, 0
    psq_l f3, 0x14(r3), 1, 0
    psq_lu f10, 0x4(r5), 0, 6
    psq_l f5, 0x20(r3), 1, 0
    psq_l f4, 0x18(r3), 0, 0
L_800C06B0:
    ps_madds0 f11, f0, f8, f6
    psq_lu f23, 0x1(r8), 1, 5
    ps_madds0 f12, f1, f8, f7
    ps_muls1 f13, f0, f9
    psq_l f19, 0x0(r10), 0, 6
    ps_muls1 f14, f1, f9
    ps_madds1 f11, f2, f8, f11
    ps_madds1 f12, f3, f8, f12
    psq_l f20, 0x4(r10), 1, 6
    ps_madds0 f13, f2, f10, f13
    ps_madds0 f14, f3, f10, f14
    psq_l f21, 0x6(r10), 0, 6
    ps_madds0 f15, f4, f9, f11
    ps_madds0 f16, f5, f9, f12
    lhzu r9, 0x2(r7)
    ps_madds1 f17, f4, f10, f13
    ps_madds1 f18, f5, f10, f14
    psq_l f22, 0xa(r10), 1, 6
    ps_madds0 f19, f15, f23, f19
    psq_lu f8, 0x4(r5), 0, 6
    ps_madds0 f20, f16, f23, f20
    psq_lu f9, 0x4(r5), 0, 6
    ps_madds0 f21, f17, f23, f21
    psq_lu f10, 0x4(r5), 0, 6
    ps_madds0 f22, f18, f23, f22
    add r11, r9, r9
    psq_st f19, 0x0(r10), 0, 6
    add r9, r9, r11
    psq_st f20, 0x4(r10), 1, 6
    add r9, r9, r9
    psq_st f21, 0x6(r10), 0, 6
    add r9, r9, r9
    psq_st f22, 0xa(r10), 1, 6
    dcbst r0, r10
    add r10, r9, r6
    bdnz L_800C06B0
    lfd f14, 0x8(r1)
    lfd f15, 0x10(r1)
    lfd f16, 0x18(r1)
    lfd f17, 0x20(r1)
    lfd f18, 0x28(r1)
    lfd f19, 0x30(r1)
    lfd f20, 0x38(r1)
    lfd f21, 0x40(r1)
    lfd f22, 0x48(r1)
    lfd f23, 0x50(r1)
    addi r1, r1, 0xa0
    blr
}
#else
// The matrices are transposed by PSMTXReorder: three basis vectors, then the translation. Each vertex is a position
// followed by a normal. GQR5 scales the u8 weights by 1/256 and GQR6 holds the s16 fraction bits.
// The console fuses each multiply and add, so the low bits of these results can differ.
static void transformVertex(f32* m, const f32* in, f32 weight, f32* out) {
    int i;

    for (i = 0; i < 3; i++) {
        out[i] += (m[i] * in[0] + m[3 + i] * in[1] + m[6 + i] * in[2] + m[9 + i]) * weight;
        out[3 + i] += (m[i] * in[3] + m[3 + i] * in[4] + m[6 + i] * in[5]) * weight;
    }
}

static f32 shortVertexScale(void) {
    s32 shift = (gGQR[6] >> 24) & 0x3F;

    if (shift >= 32) {
        return 1.0f * (f32)(1ULL << (64 - shift));
    }
    return 1.0f / (f32)(1ULL << shift);
}

static void loadShortVertex(const s16* src, f32* out) {
    f32 scale = shortVertexScale();
    int i;

    for (i = 0; i < 6; i++) {
        out[i] = src[i] * scale;
    }
}

static void storeShortVertex(const f32* in, s16* dst) {
    f32 scale = shortVertexScale();
    int i;

    for (i = 0; i < 6; i++) {
        f32 value = in[i] / scale;
        dst[i] = value >= 32767.0f ? 32767 : value <= -32768.0f ? -32768 : (s16)value;
    }
}

void SKN1Vecs16Norms16(Mtx34 m, s16* srcBase, s16* dstBase, u32 count) {
    f32* src = (f32*)srcBase;
    f32* dst = (f32*)dstBase;

    for (; count != 0; count--, src += 6, dst += 6) {
        f32 out[6] = { 0 };
        transformVertex((f32*)m, src, 1.0f, out);
        memcpy(dst, out, sizeof(out));
    }
}

void SKN1Vecs16Norms16NoTouch(Mtx34 m, s16* srcBase, s16* dstBase, u32 count) {
    for (; count != 0; count--, srcBase += 6, dstBase += 6) {
        f32 in[6];
        f32 out[6] = { 0 };
        loadShortVertex(srcBase, in);
        transformVertex((f32*)m, in, 1.0f, out);
        storeShortVertex(out, dstBase);
    }
}

void SKN2Vecs16Norms16NoTouch(Mtx34 m0, Mtx34 m1, u8* wtBase, s16* srcBase, s16* dstBase, u32 count) {
    f32* src = (f32*)srcBase;
    f32* dst = (f32*)dstBase;

    for (; count != 0; count--, wtBase += 2, src += 6, dst += 6) {
        f32 out[6] = { 0 };
        transformVertex((f32*)m0, src, wtBase[0] / 256.0f, out);
        transformVertex((f32*)m1, src, wtBase[1] / 256.0f, out);
        memcpy(dst, out, sizeof(out));
    }
}

void SKN2Vecs16Norms16Gqr6(Mtx34 m0, Mtx34 m1, u8* wtBase, s16* srcBase, s16* dstBase, u32 count) {
    for (; count != 0; count--, wtBase += 2, srcBase += 6, dstBase += 6) {
        f32 in[6];
        f32 out[6] = { 0 };
        loadShortVertex(srcBase, in);
        transformVertex((f32*)m0, in, wtBase[0] / 256.0f, out);
        transformVertex((f32*)m1, in, wtBase[1] / 256.0f, out);
        storeShortVertex(out, dstBase);
    }
}

void SKNAccVecs16Norms16Iu161(Mtx34 m, u16 count, s16* srcBase, s16* dstBase, u16* indices, u8* weights) {
    f32* src = (f32*)srcBase;

    for (; count != 0; count--, src += 6) {
        transformVertex((f32*)m, src, *weights++ / 256.0f, (f32*)dstBase + *indices++ * 6);
    }
}

void SKNAccVecs16Norms16Iu162(Mtx34 m, u16 count, s16* srcBase, s16* dstBase, u16* indices, u8* weights) {
    for (; count != 0; count--, srcBase += 6) {
        s16* dst = dstBase + *indices++ * 6;
        f32 in[6];
        f32 out[6];
        loadShortVertex(srcBase, in);
        loadShortVertex(dst, out);
        transformVertex((f32*)m, in, *weights++ / 256.0f, out);
        storeShortVertex(out, dst);
    }
}
#endif // clang-format on

// .text:0x800C0770 size:0x4C
void convertTextureHeader(void* tex) {
    TexHeaderEntry* entry = tex;
    int i;

    for (i = 0; i < ((TexHeaderEntry*)tex)->id; i++) {
        if (entry->_04) {
            entry->_04 = (u32)tex + entry->_04;
        }
        if (entry->_08) {
            entry->_08 = (u32)tex + entry->_08;
        }
        (++entry)->id = i;
    }
}

// .text:0x800C07BC size:0x2D0
void MergeSort(void* base, void* tmp, u32 count, u32 size, s32 (*compare)(const void* a, const void* b)) {
    u32 i;
    u32 j;
    void* src;
    u32 k;
    u32 halfSize;
    u8* base2;
    void* tmp2;
    u32 half;

    if (count > 1) {
        half = count >> 1;
        base2 = (u8*)base;
        base2 += half * size;
        halfSize = half * size;
        tmp2 = (u8*)tmp + halfSize;
        MergeSort(base, tmp, half, size, compare);
        MergeSort(base2, tmp2, count - half, size, compare);
        memcpy(tmp, base, halfSize);
        i = k = 0;
        j = half;
        while (i < half && j < count) {
            if (compare((u8*)tmp + i * size, (u8*)base + j * size) <= 0) {
                src = (u8*)tmp + i++ * size;
            } else {
                src = (u8*)base + j++ * size;
            }
            memcpy((u8*)base + k++ * size, src, size);
        }
        if (i < half) {
            memcpy((u8*)base + k * size, (u8*)tmp + i * size, size * (half - i));
        }
    }
}
