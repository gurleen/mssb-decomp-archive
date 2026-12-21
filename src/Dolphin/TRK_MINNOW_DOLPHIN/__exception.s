.include "macros.inc"

.section .init, "ax"
.balign 4

# MetroTRK copies these handlers to their offsets in the low-memory vector
# table. Keep each slot at its byte offset even if a preceding handler changes.
.macro trk_dispatch vector
    mtspr 0x111, r2
    mtspr 0x112, r3
    mtspr 0x113, r4
    mfsrr0 r2
    mfsrr1 r4
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r3, TRKInterruptHandler@h
    ori r3, r3, TRKInterruptHandler@l
    mtsrr0 r3
    li r3, \vector
    rfi
.endm

.macro trk_vector vector
    .org \vector
    trk_dispatch \vector
.endm

# TLB misses can arrive with the alternate set of general registers active.
.macro trk_miss vector
    .org \vector
    mtspr 0x111, r2
    mfcr r2
    mtspr 0x112, r2
    mfmsr r2
    andis. r2, r2, 2
    beq 1f
    mfmsr r2
    xoris r2, r2, 2
    sync
    mtmsr r2
    sync
    mtspr 0x111, r2
1:
    mfspr r2, 0x112
    mtcrf 0xff, r2
    mfspr r2, 0x111
    trk_dispatch \vector
.endm

.fn __TRK_interrupt_vectors, local
.sym gTRKInterruptVectorTable, global
    .asciz "Metrowerks Target Resident Kernel for PowerPC"

    .org 0x0100
    b __TRK_reset

    .org 0x0200
    mtspr 0x111, r2
    mfsrr0 r2
    icbi 0, r2
    mfdar r2
    dcbi 0, r2
    mfspr r2, 0x111
    trk_dispatch 0x0200

    trk_vector 0x0300
    trk_vector 0x0400
    trk_vector 0x0500
    trk_vector 0x0600
    trk_vector 0x0700
    trk_vector 0x0800
    trk_vector 0x0900
    trk_vector 0x0C00
    trk_vector 0x0D00
    trk_vector 0x0E00

    # Vectors 0x0F00 and 0x0F20 share a slot.
    .org 0x0F00
    b .L_dispatch_f00
    trk_vector 0x0F20
.L_dispatch_f00:
    trk_dispatch 0x0F00

    trk_miss 0x1000
    trk_miss 0x1100
    trk_miss 0x1200
    trk_vector 0x1300
    trk_vector 0x1400
    trk_vector 0x1600
    trk_vector 0x1700
    trk_vector 0x1C00
    trk_vector 0x1D00
    trk_vector 0x1E00
    trk_vector 0x1F00
.endfn __TRK_interrupt_vectors

.global gTRKInterruptVectorTableEnd
gTRKInterruptVectorTableEnd:
