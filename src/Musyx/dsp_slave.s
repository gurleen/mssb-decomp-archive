# MusyX audio task, reconstructed from the GYQE01 dspSlave program.
# The CPU loads it into DSP instruction RAM at word 0. Both IRAM and DRAM
# use word addresses. DMA lengths are in bytes.
#
# See hw_dolphin.c for the task vectors, hw_dspctrl.c for the command list
# and musyx_priv.h for voice parameters. The instruction mnemonics and
# operand conventions follow the Dolphin emulator DSP disassembler.

.include "macros.inc"

# GC DSP instruction subset encoded for GNU as. The PowerPC assembler emits
# the big-endian instruction words directly, including both halves of each
# parallel instruction. No DSP assembler or prebuilt microcode is needed.
.set regno, 0
.irp reg, ar0, ar1, ar2, ar3, ix0, ix1, ix2, ix3, wr0, wr1, wr2, wr3, st0, st1, st2, st3
    .set \reg, regno
    .set regno, regno + 1
.endr
.irp reg, ac0.h, ac1.h, cr, sr, prod.l, prod.m1, prod.h, prod.m2
    .set \reg, regno
    .set regno, regno + 1
.endr
.irp reg, ax0.l, ax1.l, ax0.h, ax1.h, ac0.l, ac1.l, ac0.m, ac1.m
    .set \reg, regno
    .set regno, regno + 1
.endr

# Whole (paired) registers in arithmetic instructions
.set acc0, 32
.set acc1, 33
.set ax0, 34
.set ax1, 35

# Use DSP word addresses for jumps, loop boundaries and function pointers.
# BLOOP and BLOOPI point to the last instruction executed on each pass.
.macro iram target:req
    .short (\target - dspSlave) / 2
.endm

.macro branch name, op
    .macro \name target:req
        .short \op
        iram \target
    .endm
.endm
branch jl,    0x0291
branch jg,    0x0292
branch jle,   0x0293
branch jnz,   0x0294
branch jz,    0x0295
branch jlnz,  0x029c
branch jmp,   0x029f
branch call,  0x02bf

.macro jmpr reg
    .short 0x170f + (\reg << 5)
.endm
.macro callr reg
    .short 0x171f + (\reg << 5)
.endm
.macro ret
    .short 0x02df
.endm
.macro rti
    .short 0x02ff
.endm
.macro ifc
    .short 0x0277
.endm
.macro halt
    .short 0x0021
.endm
.macro nop
    .short 0
.endm
.macro loop reg
    .short 0x0040 + \reg
.endm
.macro loopi count
    .short 0x1000 + \count
.endm
.macro bloop reg, last
    .short 0x0060 + \reg
    iram \last
.endm
.macro bloopi count, last
    .short 0x1100 + \count
    iram \last
.endm

# Register, memory and short address (CR page) operations
.macro dar reg
    .short 0x0004 + \reg
.endm
.macro mrr dst, src
    .short 0x1c00 + (\dst << 5) + \src
.endm
.macro lri dst, value
    .short 0x0080 + \dst, \value
.endm
.macro lri_iram dst, target
    .short 0x0080 + \dst
    iram \target
.endm
.macro lris dst, value
    .short 0x0800 + ((\dst - ax0.l) << 8) + ((\value) & 255)
.endm
.macro lr dst, addr
    .short 0x00c0 + \dst, \addr
.endm
.macro sr addr, src
    .short 0x00e0 + \src, \addr
.endm
.macro si addr, value
    .short 0x1600 + ((\addr) & 255), \value
.endm
.macro lrs dst, addr
    .short 0x2000 + ((\dst - ax0.l) << 8) + ((\addr) & 255)
.endm
.macro srs addr, src
    .short 0x2c00 + ((\src - ac0.l) << 8) + ((\addr) & 255)
.endm
.macro ilrr dst, ptr
    .short 0x0210 + ((\dst - ac0.m) << 8) + \ptr
.endm
.macro load_indirect name, op
    .macro \name dst, ptr
        .short \op + (\ptr << 5) + \dst
    .endm
.endm
load_indirect lrr,  0x1800
load_indirect lrrd, 0x1880
load_indirect lrri, 0x1900
load_indirect lrrn, 0x1980

.macro store_indirect name, op
    .macro \name ptr, src
        .short \op + (\ptr << 5) + \src
    .endm
.endm
store_indirect srr,  0x1a00
store_indirect srrd, 0x1a80
store_indirect srri, 0x1b00

# Status bits, shift counts and immediates
.macro sbclr bit
    .short 0x1200 + \bit
.endm
.macro sbset bit
    .short 0x1300 + \bit
.endm
.macro shift name, op, sign=1
    .macro \name dst, count
        .short \op + ((\dst - acc0) << 8) + ((\sign * \count) & 63)
    .endm
.endm
shift lsl, 0x1400
shift lsr, 0x1440, -1
shift asl, 0x1480
shift asr, 0x14c0, -1

.macro addis dst, value
    .short 0x0400 + ((\dst - ac0.m) << 8) + ((\value) & 255)
.endm
.macro cmpis dst, value
    .short 0x0600 + ((\dst - ac0.m) << 8) + ((\value) & 255)
.endm
.macro immediate name, op
    .macro \name dst, value
        .short \op + ((\dst - ac0.m) << 8), \value
    .endm
.endm
immediate addi,  0x0200
immediate andi,  0x0240
immediate andf,  0x02a0
immediate andcf, 0x02c0

# The optional last operand of an ALU instruction is a simultaneous move.
# For example, "clr acc0, l ax0.h, ar1" reads through AR1 while clearing ACC0.
.macro alu word, move, args:vararg
    .ifb \move
        .short \word
    .else
        parallel_\move \word, \args
    .endif
.endm
.macro parallel_mv word, dst, src
    .short \word + 0x10 + ((\dst - ax0.l) << 2) + (\src - ac0.l)
.endm
.macro parallel_s word, ptr, src
    .short \word + 0x20 + ((\src - ac0.l) << 3) + \ptr
.endm
.macro parallel_l word, dst, ptr
    .short \word + 0x40 + ((\dst - ax0.l) << 3) + \ptr
.endm
.macro parallel_ln word, dst, ptr
    parallel_l (\word + 4), \dst, \ptr
.endm
.macro parallel_ls word, dst, src
    .short \word + 0x80 + ((\dst - ax0.l) << 4) + (\src - ac0.m)
.endm
.macro parallel_sl word, src, dst
    parallel_ls (\word + 2), \dst, \src
.endm
.macro parallel_slm word, src, dst
    parallel_ls (\word + 10), \dst, \src
.endm
.macro parallel_ld word, dst0, dst1, ptr
    .short \word + 0xc0 + ((\dst0 - ax0.l) << 4) + ((\dst1 - ax1.l) << 3) + \ptr
.endm
.macro parallel_ldax word, dst, ptr
    .short \word + 0xc3 + ((\dst - ax0) << 4) + (\ptr << 5)
.endm
.macro parallel_ldaxn word, dst, ptr
    parallel_ldax (\word + 4), \dst, \ptr
.endm

# ALU instructions with zero, one or two independently encoded registers
.macro control name, op
    .macro \name move:vararg
        alu \op, \move
    .endm
.endm
control nx,    0x8000
control cmp,   0x8200
control clrp,  0x8400
control m2,    0x8a00
control m0,    0x8b00
control clr15, 0x8c00
control set15, 0x8d00
control set16, 0x8e00
control set40, 0x8f00

.macro unary name, op, base=acc0, bit=8
    .macro \name reg:req, move:vararg
        alu (\op + ((\reg - \base) << \bit)), \move
    .endm
.endm
unary addp,  0x4e00
unary movp,  0x6e00
unary incm,  0x7400, ac0.m
unary inc,   0x7600
unary decm,  0x7800, ac0.m
unary dec,   0x7a00
unary neg,   0x7c00
unary clr,   0x8100, acc0, 11
unary asr16, 0x9100, acc0, 11
unary abs,   0xa100, acc0, 11
unary tst,   0xb100, acc0, 11
unary lsl16, 0xf000

.macro binary name, op, lhs, rhs, a=8, b=9
    .macro \name dst:req, src:req, move:vararg
        alu (\op + ((\dst - \lhs) << \a) + ((\src - \rhs) << \b)), \move
    .endm
.endm
binary andr,    0x3400, ac0.m, ax0.h
binary addr,    0x4000, acc0, ax0.l
binary addax,   0x4800, acc0, ax0
binary subr,    0x5000, acc0, ax0.l
binary movax,   0x6800, acc0, ax0
binary addaxl,  0x7000, acc0, ax0.l
binary cmpaxh,  0xc100, acc0, ax0.h, 11, 12
binary addpaxz, 0xf800, acc0, ax0, 9, 8

.macro add dst, src, move:vararg
    .if (\dst ^ \src) != 1
        .error "add requires opposite accumulators"
    .endif
    alu (0x4c00 + ((\dst - acc0) << 8)), \move
.endm

# Two halves of a single AX register, or the selected halves of AX0 and AX1
.macro mul lo, hi, move:vararg
    .if \hi != (\lo + 2)
        .error "mul uses both halves of one AX register"
    .endif
    alu (0x9000 + ((\lo - ax0.l) << 11)), \move
.endm
.macro mulmv lo, hi, dst, move:vararg
    .if \hi != (\lo + 2)
        .error "mulmv uses both halves of one AX register"
    .endif
    alu (0x9600 + ((\lo - ax0.l) << 11) + ((\dst - acc0) << 8)), \move
.endm
.macro madd lo, hi, move:vararg
    .if \hi != (\lo + 2)
        .error "madd uses both halves of one AX register"
    .endif
    alu (0xf200 + ((\lo - ax0.l) << 8)), \move
.endm
binary mulx,  0xa000, ax0.l, ax1.l, 11, 10
binary maddx, 0xe000, ax0.l, ax1.l, 8, 7
.macro cross_mul name, op
    .macro \name x, y, dst, move:vararg
        alu (\op + ((\x - ax0.l) << 11) + ((\y - ax1.l) << 10) + ((\dst - acc0) << 8)), \move
    .endm
.endm
cross_mul mulxac, 0xa400
cross_mul mulxmv, 0xa600

# DSP peripheral registers
.set ADPCM_COEFFS, 0xffa0
.set DSCR, 0xffc9
.set DSBL, 0xffcb
.set DSPA, 0xffcd
.set DSMAH, 0xffce
.set DSMAL, 0xffcf
.set FORMAT, 0xffd1
.set ACSAH, 0xffd4
.set ACSAL, 0xffd5
.set ACEAH, 0xffd6
.set ACEAL, 0xffd7
.set ACCAH, 0xffd8
.set ACCAL, 0xffd9
.set PRED_SCALE, 0xffda
.set YN1, 0xffdb
.set YN2, 0xffdc
.set ACDSAMP, 0xffdd
.set GAIN, 0xffde
.set DIRQ, 0xfffb
.set DMBH, 0xfffc
.set DMBL, 0xfffd
.set CMBH, 0xfffe
.set CMBL, 0xffff

# DSP DRAM map. Each studio bus holds 160 signed 32-bit samples per channel.
.set MAIN_L,       0x0000
.set MAIN_R,       0x0140
.set MAIN_S,       0x0280
.set PATCHES,      0x03c0
.set AUX_A_L,      0x0400
.set AUX_A_R,      0x0540
.set AUX_A_S,      0x0680
.set AUX_B_L,      0x07c0
.set AUX_B_R,      0x0900
.set AUX_B_S,      0x0a40

# _PB from musyx_priv.h. Each 16-bit field occupies one word.
.set PB,           0x0b80
.set PB_NEXT_HI,   PB + 0x00
.set PB_NEXT_LO,   PB + 0x01
.set PB_CURR_HI,   PB + 0x02
.set PB_CURR_LO,   PB + 0x03
.set PB_SRC,       PB + 0x04
.set PB_COEFS,     PB + 0x05
.set PB_MIXER,     PB + 0x06
.set PB_STATE,     PB + 0x07
.set PB_LOOP_TYPE, PB + 0x08
.set VOL_MAIN_L,   PB + 0x09
.set VOL_MAIN_R,   PB + 0x0b
.set VOL_AUX_A_L,  PB + 0x0d
.set VOL_AUX_A_R,  PB + 0x0f
.set VOL_AUX_B_L,  PB + 0x11
.set VOL_AUX_B_R,  PB + 0x13
.set VOL_AUX_B_S,  PB + 0x15
.set VOL_MAIN_S,   PB + 0x17
.set VOL_AUX_A_S,  PB + 0x19
.set PB_ITD,       PB + 0x1b
.set PB_ITD_HI,    PB + 0x1c
.set PB_ITD_LO,    PB + 0x1d
.set PB_SHIFT_L,   PB + 0x1e
.set PB_SHIFT_R,   PB + 0x1f
.set PB_TARGET_L,  PB + 0x20
.set PB_TARGET_R,  PB + 0x21
.set PB_UPDATES,   PB + 0x22
.set PB_PATCH_HI,  PB + 0x27
.set PB_PATCH_LO,  PB + 0x28
.set POP_MAIN_L,   PB + 0x29
.set POP_AUX_A_L,  PB + 0x2a
.set POP_AUX_B_L,  PB + 0x2b
.set POP_MAIN_R,   PB + 0x2c
.set POP_AUX_A_R,  PB + 0x2d
.set POP_AUX_B_R,  PB + 0x2e
.set POP_MAIN_S,   PB + 0x2f
.set POP_AUX_A_S,  PB + 0x30
.set POP_AUX_B_S,  PB + 0x31
.set PB_VOLUME,    PB + 0x32
.set PB_DELTA,     PB + 0x33
.set PB_LOOP,      PB + 0x37
.set PB_FORMAT,    PB + 0x38
.set PB_SAMPLE_HI, PB + 0x3d
.set PB_SAMPLE_LO, PB + 0x3e
.set PB_PRED,      PB + 0x50
.set PB_YN1,       PB + 0x51
.set PB_YN2,       PB + 0x52
.set PB_LAST,      PB + 0x59
.set PB_LOOP_PRED, PB + 0x5a
.set PB_LOOP_YN1,  PB + 0x5b
.set PB_LOOP_YN2,  PB + 0x5c
.set PB_LPF,       PB + 0x5d
.set PB_LPF_YN1,   PB + 0x5e
.set PB_LPF_A0,    PB + 0x5f
.set PB_LOOP_CNT,  PB + 0x61

# Command queue, delay line, resampling buffer and per-task state
.set COMMANDS,     0x0c00
.set ITD_HISTORY,  0x0cc0
.set VOICE_DATA,   0x0ce0
.set SRC_PHASES,   0x0d80
.set SUBFRAMES,    0x0e04
.set PATCH_PTR,    0x0e05
.set CMD_PTR,      0x0e07
.set PTR_MAIN_L,   0x0e08
.set PTR_MAIN_R,   0x0e09
.set PTR_MAIN_S,   0x0e0a
.set PTR_AUX_A_L,  0x0e0b
.set PTR_AUX_A_R,  0x0e0c
.set PTR_AUX_A_S,  0x0e0d
.set PTR_AUX_B_L,  0x0e0e
.set PTR_AUX_B_R,  0x0e0f
.set PTR_AUX_B_S,  0x0e10
.set MIX_MAIN,     0x0e14
.set SRC_FUNC,     0x0e15
.set SRC_COEFS,    0x0e16
.set TEMP0,        0x0e17
.set TEMP1,        0x0e18
.set TEMP2,        0x0e19
.set FIR_POS,     0x0e1b
.set ITD_SAVE,     0x0e1c
.set INPUT_HI,     0x0e1d
.set INPUT_LO,     0x0e1e
.set VOICE_L,      0x0e40
.set VOICE_R,      0x0e41
.set VOICE_WRITE,  0x0e42
.set VOICE_READ,   0x0e43
.set COMP_LEVEL,   0x0e44
.set COMP_RETURN,  0x0e45
.set MIX_AUX_A,    0x0e46
.set MIX_AUX_B,    0x0e47
.set WORK,         0x0e48
.set FIR_HISTORY, 0x0e80
.set FIR_OUTPUT,  0x0f00

.set DMA_READ,     0
.set DMA_WRITE,    1
.set DMA_BUSY,     4
.set MAIL_FULL,    0x8000

.section .data, "aw"
.balign 32
.obj dspSlave, global

# Routines in the DSP instruction ROM
.set .Lrom_boot, dspSlave + 2 * 0x8000
.set .Lrom_switch, dspSlave + 2 * 0x80b5
.set .Lrom_mix_pair, dspSlave + 2 * 0x80e7
.set .Lrom_mix_one, dspSlave + 2 * 0x81f9
.set .Lrom_ramp_pair, dspSlave + 2 * 0x8282
.set .Lrom_ramp_one, dspSlave + 2 * 0x845d

# Each interrupt vector occupies two instruction words.
    nop
    nop
    jmp       .Lexception1
    jmp       .Lexception2
    jmp       .Lexception3
    jmp       .Lexception4
    jmp       .Lsample_end
    jmp       .Lexception6
    jmp       .Lexception7

.Linit:
    sbset     2
    sbset     3
    sbclr     4
    sbset     5
    sbset     6
    set16
    clr15
    m0
    lri       cr, 0xff
    clr       acc0
    clr       acc1
    lri       ac0.m, FIR_HISTORY
    sr        FIR_POS, ac0.m
    clr       acc0
    sr        0xe31, ac0.m
    si        DMBH, 0xdcd1
    si        DMBL, 0
    si        DIRQ, 1

.Lwait_init:
    lrs       ac0.m, DMBH
    andf      ac0.m, MAIL_FULL
    jlnz      .Lwait_init
    jmp       .Lread_commands

.Lresume:
    sbset     2
    sbset     3
    sbclr     4
    sbset     5
    sbset     6
    set16
    clr15
    m0
    lri       cr, 0xff
    si        DMBH, 0xdcd1
    si        DMBL, 1
    si        DIRQ, 1

.Lwait_resume:
    lrs       ac0.m, DMBH
    andf      ac0.m, MAIL_FULL
    jlnz      .Lwait_resume

# hw_dolphin.c sends a size tagged 0xbabe followed by the DMA address.
.Lread_commands:
    set16
    clr       acc0
    clr       acc1
    lri       ac1.m, 0xbabe

.Lwait_command_header:
    lrs       ac0.m, CMBH
    andcf     ac0.m, MAIL_FULL
    jlnz      .Lwait_command_header
    cmp
    jnz       .Lwait_command_header
    lrs       ax1.h, CMBL
    clr       acc0

.Lwait_command_address:
    lrs       ac0.m, CMBH
    andcf     ac0.m, MAIL_FULL
    jlnz      .Lwait_command_address
    lrs       ac1.m, CMBL
    andi      ac0.m, 0x7fff
    srs       DSMAH, ac0.m
    srs       DSMAL, ac1.m
    si        DSPA, COMMANDS
    clr       acc0
    srs       DSCR, ac0.m
    mrr       ac1.m, ax1.h
    srs       DSBL, ac1.m
    call      .Lwait_dma
    lri       ar0, COMMANDS

.Ldispatch:
    set16
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    tst       acc0
    jl        .Lbad_command
    lris      ax0.h, 0x13
    cmpaxh    acc0, ax0.h
    jg        .Lbad_command
    lri_iram  ac1.m, .Lcommand_table
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac0.m, ar3
    mrr       ar3, ac0.m
    jmpr      ar3

.Lbad_return:
    si        DMBH, 0xfbad
    si        DMBL, 0x8080
    halt

.Lbad_command:
    si        DMBH, 0xbaad
    srs       DMBL, ac0.m
    halt

# Scan both main channels for a sample over the threshold. COMP_LEVEL
# selects a row of 160 gains, with the release rows after 11 attack rows.
.Lcmd_compress:
    set15
    set40
    m2
    clr       acc1
    clr       acc0,                l ac1.l, ar0
    lri       ax0.l, 0
    lri       ax1.l, 1
    lri       ar1, MAIN_L
    lrri      ac0.m, ar1
    lrri      ac0.l, ar1
    bloopi    160, .Llast_peak
    abs       acc0
    cmp                            l ac0.m, ar1
    ifc
    mrr       ax0.l, ax1.l
    lrri      ac0.l, ar1
    abs       acc0
    cmp                            l ac0.m, ar1
    ifc
    mrr       ax0.l, ax1.l

.Llast_peak:
    lrri      ac0.l, ar1
    mrr       ac0.m, ax0.l
    tst       acc0
    jnz       .Lattack_gain
    lr        ac0.m, COMP_LEVEL
    tst       acc0
    jnz       .Lrelease_gain
    lrri      ac0.l, ar0
    lrri      ac0.l, ar0
    lrri      ac0.l, ar0
    sr        COMP_RETURN, ar0
    jmp       .Lcompress_done

.Lrelease_gain:
    m0
    dec       acc0
    sr        COMP_LEVEL, ac0.m
    clrp
    lri       ax1.l, 0x140
    mrr       ax0.l, ac0.m
    mulx      ax0.l, ax1.l
    lrri      ac0.m, ar0
    lrri      ac0.m, ar0
    lrri      ac0.l, ar0
    sr        COMP_RETURN, ar0
    lri       ax0.h, 0
    lri       ax0.l, 11*0x140
    addp      acc0
    addax     acc0, ax0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    lri       ac0.m, WORK
    srs       DSPA, ac0.m
    lris      ac0.m, 0
    srs       DSCR, ac0.m
    lri       ac0.m, 0x140
    srs       DSBL, ac0.m
    jmp       .Lapply_gain

.Lattack_gain:
    m0
    lr        ax0.l, COMP_LEVEL
    lri       ax1.l, 0x140
    mulx      ax0.l, ax1.l
    lrri      ac0.m, ar0
    sr        COMP_LEVEL, ac0.m
    lrri      ac0.m, ar0
    lrri      ac0.l, ar0
    sr        COMP_RETURN, ar0
    addp      acc0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    lri       ac0.m, WORK
    srs       DSPA, ac0.m
    lris      ac0.m, 0
    srs       DSCR, ac0.m
    lri       ac0.m, 0x140
    srs       DSBL, ac0.m

.Lapply_gain:
    call      .Lwait_dma
    m2                             l ax1.l, ar0
    .irp channel, MAIN_L, MAIN_R
        lri       ar3, WORK
        lri       ar0, \channel
        lri       ar1, \channel
        lrri      ax1.l, ar3
        lrri      ax0.h, ar1
        mulx      ax0.h, ax1.l,        l ax0.l, ar1
        mulxmv    ax0.l, ax1.l, acc0,  l ax1.l, ar3
        lsl16     acc0,                l ax0.h, ar1
        mulxac    ax0.h, ax1.l, acc0,  l ax0.l, ar1
        asr16     acc0
        bloopi    80, 1f
        mulxmv    ax0.l, ax1.l, acc1,  sl ac0.m, ax1.l
        lsl16     acc1,                l ax0.h, ar1
        mulxac    ax0.h, ax1.l, acc1,  s ar0, ac0.l
        asr16     acc1,                l ax0.l, ar1
        mulxmv    ax0.l, ax1.l, acc0,  sl ac1.m, ax1.l
        lsl16     acc0,                l ax0.h, ar1
        mulxac    ax0.h, ax1.l, acc0,  s ar0, ac1.l
1:
        asr16     acc0,                l ax0.l, ar1
    .endr

.Lcompress_done:
    lr        ar0, COMP_RETURN
    jmp       .Ldispatch

.Lcmd_load_studio:
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    set16                          l ac1.m, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac1.m
    lri       ac0.m, WORK
    srs       DSPA, ac0.m
    lris      ac0.m, 0
    srs       DSCR, ac0.m
    lri       ac0.m, 0x40
    srs       DSBL, ac0.m
    lri       ar1, WORK
    lri       ar2, MAIN_L
    lri       ax1.h, 0x9f
    lri       ax0.h, 0x140
    clr       acc0
    clr       acc1
    set40
    call      .Lwait_dma

# A studio supplies a signed starting sample and a delta for each channel.
# Clear a silent channel in one pass or accumulate the decaying tail.
.macro depop_channel parallel_load
    lrri      ac0.m, ar1
    lrri      ac0.l, ar1
    .if \parallel_load
        tst   acc0, l ac1.m, ar1
    .else
        tst   acc0
        lrri  ac1.m, ar1
    .endif
    jnz       1f
    loop      ax0.h
    srri      ar2, ac0.m
    jmp       3f
1:
    asr16     acc1
    srri      ar2, ac0.m
    srri      ar2, ac0.l
    bloop     ax1.h, 2f
    add       acc0, acc1
    srri      ar2, ac0.m
2:
    srri      ar2, ac0.l
3:
.endm
    .rept 3
        depop_channel 0
    .endr
    .irp bus, AUX_A_L, AUX_B_L
        lri   ar2, \bus
        .rept 3
            depop_channel 1
        .endr
    .endr
    jmp       .Ldispatch

.Lcmd_mix_input:
    lri       ix1, 0xffff
    clr       acc0,                l ax0.h, ar0
    clr       acc1,                l ax0.l, ar0
    set16                          l ax1.l, ar0
    sr        TEMP0, ax0.h
    sr        TEMP1, ax0.l
    lri       ar1, MAIN_L
    call      .Lmix_input
    lr        ax0.h, TEMP0
    lr        ax0.l, TEMP1
    clr       acc1,                l ax1.l, ar0
    lri       ar1, AUX_A_L
    call      .Lmix_input
    lr        ax0.h, TEMP0
    lr        ax0.l, TEMP1
    clr       acc1,                l ax1.l, ar0
    lri       ar1, AUX_B_L
    call      .Lmix_input
    jmp       .Ldispatch

.Lcmd_mix_master:
    lri       ix2, AUX_B_L
    call      .Lsum_studio
    jmp       .Ldispatch

.Lcmd_store_studio:
    clr       acc0
    set16
    lrri      ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, MAIN_L
    si        DSCR, DMA_WRITE
    si        DSBL, 0x780
    call      .Lwait_dma
    jmp       .Ldispatch

# Expand the previous surround frame to L/R and clear the surround buffer.
# For matrix surround the left channel starts with the opposite polarity.
.macro expand_surround invert
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    set16                          l ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, WORK
    si        DSCR, DMA_READ
    clr       acc1
    lris      ac1.l, 0x20
    srs       DSBL, ac1.l
    add       acc0, acc1
    mrr       ix0, ar0
    lri       ar0, MAIN_S
    lri       ar1, MAIN_L
    lri       ar2, MAIN_R
    lri       ar3, WORK
    lris      ax0.h, 0
1:
    lrs       ac1.m, DSCR
    andf      ac1.m, DMA_BUSY
    jlnz      1b
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, WORK+16
    si        DSCR, DMA_READ
    si        DSBL, 0x260
    lri       ac1.m, 0xa0
    set40
    bloop     ac1.m, 2f
    lrri      ac0.m, ar3
    srri      ar0, ax0.h
    lrri      ac0.l, ar3
    srri      ar0, ax0.h
    srri      ar2, ac0.m
    .if \invert
        neg   acc0, s ar2, ac0.l
    .else
        srri  ar2, ac0.l
    .endif
    srri      ar1, ac0.m
2:
    srri      ar1, ac0.l
    mrr       ar0, ix0
    jmp       .Ldispatch
.endm

.Lcmd_surround:
    expand_surround 1

.Lcmd_load_commands:
    set16                          l ac0.m, ar0
    clr       acc1,                l ac0.l, ar0
    lrri      ac1.m, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, COMMANDS
    si        DSCR, DMA_READ
    addis     ac1.m, 3
    andi      ac1.m, 0xfff0
    srs       DSBL, ac1.m
    call      .Lwait_dma
    lri       ar0, COMMANDS
    jmp       .Ldispatch

.Lcmd_set_voice_list:
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    set16                          l ac1.m, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac1.m

# The list command loads the first voice and returns to the dispatcher.
# Processing a linked voice instead continues straight into its subframes.
.macro fetch_voice next
    si        DSPA, PB
    si        DSCR, DMA_READ
    si        DSBL, 0xc4
    lri       ar2, PTR_MAIN_L
    .irp channel, MAIN_L, MAIN_R, MAIN_S, AUX_A_L, AUX_A_R, AUX_A_S, AUX_B_L, AUX_B_R, AUX_B_S
        lri   ac1.m, \channel
        srri  ar2, ac1.m
    .endr
    call      .Lwait_dma
    lr        ac0.m, PB_PATCH_HI
    lr        ac1.m, PB_PATCH_LO
    srs       DSMAH, ac0.m
    srs       DSMAL, ac1.m
    si        DSPA, PATCHES
    si        DSCR, DMA_READ
    si        DSBL, 0x80

    # Select the sample rate converter, filter coefficients and three mixers.
    clr       acc0
    clr       acc1
    lr        ac0.m, PB_SRC
    lri_iram  ac1.m, .Lsrc_table
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac0.m, ar3
    sr        SRC_FUNC, ac0.m
    lr        ac0.m, PB_COEFS
    lri_iram  ac1.m, .Lcoeff_table
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac0.m, ar3
    sr        SRC_COEFS, ac0.m
    lr        ac0.m, PB_MIXER
    lri       ax0.h, 0xf
    lri_iram  ac1.m, .Lmix_main_table
    andr      ac0.m, ax0.h
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac0.m, ar3
    sr        MIX_MAIN, ac0.m
    lr        ac0.m, PB_MIXER
    lri       ax0.h, 0x1f
    lri_iram  ac1.m, .Lmix_aux_a_table
    asr       acc0, 4
    andr      ac0.m, ax0.h
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac0.m, ar3
    sr        MIX_AUX_A, ac0.m
    lr        ac0.m, PB_MIXER
    lri_iram  ac1.m, .Lmix_aux_b_table
    asr       acc0, 9
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac0.m, ar3
    sr        MIX_AUX_B, ac0.m

    # Voices with interaural time delay need 32 samples of history.
    clr       acc0
    lr        ac0.m, PB_ITD
    tst       acc0
    jz        1f
    clr       acc1
    lr        ac1.m, PB_SHIFT_L
    addi      ac1.m, ITD_HISTORY
    sr        VOICE_L, ac1.m
    lr        ac1.m, PB_SHIFT_R
    addi      ac1.m, ITD_HISTORY
    sr        VOICE_R, ac1.m
    lri       ac1.m, VOICE_DATA
    sr        VOICE_WRITE, ac1.m
    sr        VOICE_READ, ac1.m
    call      .Lwait_dma
    lr        ac0.m, PB_ITD_HI
    srs       DSMAH, ac0.m
    lr        ac0.m, PB_ITD_LO
    srs       DSMAL, ac0.m
    si        DSPA, ITD_HISTORY
    si        DSCR, DMA_READ
    si        DSBL, 0x40
    call      .Lwait_dma
    .if \next
        lr   ar0, CMD_PTR
        jmp  .Lcmd_process_voices
    .else
        jmp  .Ldispatch
    .endif
1:
    lri       ac1.m, VOICE_DATA
    sr        VOICE_WRITE, ac1.m
    sr        VOICE_L, ac1.m
    sr        VOICE_R, ac1.m
    sr        VOICE_READ, ac1.m
    call      .Lwait_dma
    .if \next
        lr   ar0, CMD_PTR
        jmp  .Lcmd_process_voices
    .else
        jmp  .Ldispatch
    .endif
.endm
    fetch_voice 0

# Five 32-sample subframes per voice. Each subframe starts with the
# parameter updates (word offset, new value) from the host.
.Lcmd_process_voices:
    set16
    sr        CMD_PTR, ar0
    lri       ar0, PB_UPDATES
    lri       ar1, PATCHES
    lris      ac0.m, 5
    sr        SUBFRAMES, ac0.m
    clr       acc1

.Lupdate_voice:
    clr       acc0,                l ax0.h, ar0
    lri       ac1.m, PB
    bloop     ax0.h, .Lapply_patch
    lrri      ac0.m, ar1
    add       acc0, acc1,          l ax1.l, ar1
    mrr       ar2, ac0.m

.Lapply_patch:
    srr       ar2, ax1.l
    lri       ar3, PATCH_PTR
    srri      ar3, ar1
    srri      ar3, ar0
    lr        ac0.m, PB_STATE
    cmpis     ac0.m, 1
    jz        .Lactive_voice
    jmp       .Ladvance_voice

.Lactive_voice:
    lr        ac0.m, VOICE_WRITE
    sr        ITD_SAVE, ac0.m
    lr        ar3, SRC_FUNC
    callr     ar3
    set16
    m2
    clr       acc0
    clr       acc1

    # Build the envelope in WORK, then scale each sample in place.
    lr        ac0.m, PB_DELTA
    lr        ac1.m, PB_VOLUME
    mrr       ax0.l, ac1.m
    add       acc1, acc0
    asl       acc0, 1
    set15                          mv ax1.h, ac0.m
    mrr       ac0.m, ax0.l
    lri       ax0.l, 0x8000
    lri       ar0, WORK
    mulx      ax0.l, ax1.h,        s ar0, ac0.m
    .rept 15
        mulxac    ax0.l, ax1.h, acc0,  s ar0, ac1.m
        mulxac    ax0.l, ax1.h, acc1,  s ar0, ac0.m
    .endr
    mulxac    ax0.l, ax1.h, acc0,  s ar0, ac1.m
    sr        PB_VOLUME, ac0.m
    set40
    lri       ar0, WORK
    lr        ar1, VOICE_READ
    mrr       ar3, ar1
    lrri      ax0.h, ar1
    lrri      ax0.l, ar0
    mul       ax0.l, ax0.h,        l ax1.h, ar1
    lrri      ax1.l, ar0
    .rept 15
        mulmv     ax1.l, ax1.h, acc0,  l ax0.h, ar1
        nx                             ls ax0.l, ac0.m
        mulmv     ax0.l, ax0.h, acc1,  l ax1.h, ar1
        nx                             ls ax1.l, ac1.m
    .endr
    mulmv     ax1.l, ax1.h, acc0
    movp      acc1,                s ar3, ac0.m
    srri      ar3, ac1.m
    clr       acc0

    # Optional one-pole low-pass filter. YN1 carries over between subframes.
    lr        ac0.m, PB_LPF
    tst       acc0
    jz        .Lmix_voice
    set15
    set40
    m2
    lr        ar0, VOICE_READ
    lr        ar1, VOICE_READ
    lri       ar3, PB_LPF_A0
    lri       ix3, 0xffff
    lr        ac0.m, PB_LPF_YN1
    nx                             ld ax0.h, ax1.l, ar1
    mulx      ax0.h, ax1.l,        ln ax1.l, ar3
    mrr       ax0.h, ac0.m
    maddx     ax0.h, ax1.l,        ld ax0.h, ax1.l, ar1
    mulxmv    ax0.h, ax1.l, acc0,  ln ax1.l, ar3
    mrr       ax0.h, ac0.m
    maddx     ax0.h, ax1.l,        ld ax0.h, ax1.l, ar1
    bloopi    15, .Llast_lpf_pair
    mulxmv    ax0.h, ax1.l, acc1,  slm ac0.m, ax1.l
    mrr       ax0.h, ac1.m
    maddx     ax0.h, ax1.l,        ld ax0.h, ax1.l, ar1
    mulxmv    ax0.h, ax1.l, acc0,  slm ac1.m, ax1.l
    mrr       ax0.h, ac0.m

.Llast_lpf_pair:
    maddx     ax0.h, ax1.l,        ld ax0.h, ax1.l, ar1
    mulxmv    ax0.h, ax1.l, acc1,  slm ac0.m, ax1.l
    srri      ar0, ac1.m
    sr        PB_LPF_YN1, ac1.m

.Lmix_voice:
    lr        ar3, MIX_MAIN
    m2
    callr     ar3
    lr        ar3, MIX_AUX_A
    m2
    callr     ar3
    lr        ar3, MIX_AUX_B
    m2
    callr     ar3
    clr       acc0
    lr        ac0.m, PB_ITD
    tst       acc0
    jz        .Lskip_itd
    lr        ac0.m, VOICE_WRITE
    sr        VOICE_READ, ac0.m

    # Move each delay tap by at most one sample per subframe.
    .irp side, L, R
        clr       acc0
        clr       acc1
        lr        ac0.m, PB_SHIFT_\side
        lr        ac1.m, PB_TARGET_\side
        cmp
        jle       1f
        decm      ac0.m
        jmp       2f
1:
        jz        2f
        incm      ac0.m
2:
        sr        PB_SHIFT_\side, ac0.m
        lr        ac1.m, VOICE_READ
        addis     ac1.m, -32
        add       acc0, acc1
        sr        VOICE_\side, ac0.m
    .endr
    jmp       .Ladvance_voice

.Lskip_itd:
    lr        ac0.m, VOICE_WRITE
    sr        VOICE_L, ac0.m
    sr        VOICE_R, ac0.m
    sr        VOICE_READ, ac0.m

.Ladvance_voice:
    clr       acc0
    set16
    clrp
    clr       acc1
    mrr       prod.m2, ac0.m
    lris      ac0.m, 0x40
    mrr       prod.m1, ac0.m
    lri       ar3, PTR_MAIN_L
    mrr       ar0, ar3
    mrr       ac1.m, prod.m1
    lrri      ax0.h, ar0
    addpaxz   acc0, ax0,           l ax1.h, ar0
    .rept 3
        addpaxz   acc1, ax1,           ls ax0.h, ac0.m
        addpaxz   acc0, ax0,           ls ax1.h, ac1.m
    .endr
    addpaxz   acc1, ax1,           ls ax0.h, ac0.m
    addpaxz   acc0, ax0,           s ar3, ac1.m
    srri      ar3, ac0.m
    lri       ar3, SUBFRAMES
    clr       acc0
    clr       acc1,                l ac0.m, ar3
    lrri      ar1, ar3
    lrri      ar0, ar3
    decm      ac0.m
    sr        SUBFRAMES, ac0.m
    jnz       .Lupdate_voice
    set16
    clr       acc0
    lr        ac0.m, PB_ITD
    tst       acc0
    jz        .Lstore_voice
    lr        ac0.m, PB_ITD_HI
    lr        ac0.l, PB_ITD_LO
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    clr       acc0
    lr        ac0.m, ITD_SAVE
    srs       DSPA, ac0.m
    si        DSCR, DMA_WRITE
    si        DSBL, 0x40
    call      .Lwait_dma

.Lstore_voice:
    clr       acc0
    clr       acc1
    lr        ac0.m, PB_CURR_HI
    lr        ac1.m, PB_CURR_LO
    srs       DSMAH, ac0.m
    srs       DSMAL, ac1.m
    si        DSPA, PB
    si        DSCR, DMA_WRITE
    si        DSBL, 0xc4
    call      .Lwait_dma
    clr       acc0
    lr        ac0.m, PB_NEXT_HI
    lr        ac0.l, PB_NEXT_LO
    tst       acc0
    jnz       .Lload_next_voice
    lr        ar0, CMD_PTR
    jmp       .Ldispatch

.Lload_next_voice:
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    fetch_voice 1

.macro aux_return bus
    set16
    lri       ix2, \bus
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    mrr       ac0.m, ix2
    srs       DSPA, ac0.m
    si        DSCR, DMA_WRITE
    si        DSBL, 0x780
    call      .Lwait_dma
    call      .Lsum_studio
    jmp       .Ldispatch
.endm

.Lcmd_aux_a:
    aux_return AUX_A_L

.Lcmd_aux_b:
    aux_return AUX_B_L

# Save surround for the next frame. Interleave R/L as signed 16-bit
# samples and start one 128-byte output transfer per subframe.
.Lcmd_output:
    clr15
    m2
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac1.m, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac1.m
    si        DSPA, MAIN_S
    si        DSCR, DMA_WRITE
    si        DSBL, 0x280
    set40                          l ax0.h, ar0
    clr       acc0,                l ax0.l, ar0
    lri       ar1, AUX_A_L
    lri       ar3, MAIN_L
    lri       ar2, MAIN_R
    lri       ax1.l, 0x80
    call      .Lwait_dma
    bloopi    5, .Llast_output_block
    mrr       ax1.h, ar1
    bloopi    32, .Llast_stereo_pair
    clr       acc1,                l ac0.m, ar2
    lrri      ac0.l, ar2
    lsl16     acc0,                l ac1.m, ar3
    lrri      ac1.l, ar3
    lsl16     acc1,                s ar1, ac0.m

.Llast_stereo_pair:
    clr       acc0,                s ar1, ac1.m
    clr       acc1
    movax     acc0, ax0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    mrr       ac1.m, ax1.h
    srs       DSPA, ac1.m
    lris      ac1.m, 1
    srs       DSCR, ac1.m
    mrr       ac1.m, ax1.l
    srs       DSBL, ac1.m
    addaxl    acc0, ax1.l
    mrr       ax0.h, ac0.m
    mrr       ax0.l, ac0.l

.Llast_output_block:
    clr       acc0

.Lwait_output:
    lrs       ac0.m, DSCR
    andf      ac0.m, DMA_BUSY
    jlnz      .Lwait_output
    jmp       .Ldispatch

.Lcmd_skip11:
    jmp       .Ldispatch

.Lcmd_skip12:
    jmp       .Ldispatch

.Lcmd_skip10:
    jmp       .Ldispatch

# Yield to the DSP task scheduler in Dolphin/dsp/dsp_task.c.
.Lcmd_end:
    si        DMBH, 0xdcd1
    si        DMBL, 2
    si        DIRQ, 1
    jmp       .Lread_task
    jmp       .Lread_commands

.Lsum_studio:
    set16
    lrri      ac1.m, ar0
    lrri      ac1.l, ar0
    mrr       ax0.h, ac1.m
    mrr       ax0.l, ac1.l
    srs       DSMAH, ac1.m
    srs       DSMAL, ac1.l
    clr       acc1
    mrr       ac1.l, ix2
    srs       DSPA, ac1.l
    lris      ac0.m, 0
    srs       DSCR, ac0.m
    clr       acc0
    lri       ac0.l, 0xc0
    srs       DSBL, ac0.l
    mrr       ix1, ar0
    lri       ar1, WORK
    addax     acc0, ax0
    srri      ar1, ac0.m
    srri      ar1, ac0.l
    lris      ax1.h, 0
    lri       ax1.l, 0x60
    addax     acc1, ax1
    srri      ar1, ac1.l
    lri       ar1, WORK
    mrr       ar0, ix2
    lri       ar3, MAIN_L
    mrr       ar2, ar3

.Lwait_studio:
    lrs       ac1.m, DSCR
    andf      ac1.m, DMA_BUSY
    jlnz      .Lwait_studio
    bloopi    9, .Llast_studio_block
    set16
    lrri      ax0.h, ar1
    lrri      ax0.l, ar1
    movax     acc1, ax0
    srs       DSMAH, ac1.m
    srs       DSMAL, ac1.l
    clr       acc1
    lrri      ac1.l, ar1
    srs       DSPA, ac1.l
    si        DSCR, DMA_READ
    clr       acc0
    lri       ac0.l, 0xc0
    srs       DSBL, ac0.l
    lri       ar1, WORK
    addax     acc0, ax0
    srri      ar1, ac0.m
    srri      ar1, ac0.l
    lris      ax1.h, 0
    lris      ax1.l, 0x60
    addax     acc1, ax1
    srri      ar1, ac1.l
    lri       ar1, WORK
    set40

# Add signed 32-bit samples in pairs, writing the previous sum through AR2.
# 'pairs' includes the last pair drained after the hardware loop.
.macro sum_samples source, pairs
    nx                             ld ax0.h, ax1.h, \source
    nx                             ld ax0.l, ax1.l, \source
    movax     acc0, ax1
    addax     acc0, ax0
    bloopi    (\pairs - 1), 1f
    nx                             ld ax0.h, ax1.h, \source
    nx                             ld ax0.l, ax1.l, \source
    movax     acc1, ax1,           s ar2, ac0.m
    addax     acc1, ax0,           s ar2, ac0.l
    nx                             ld ax0.h, ax1.h, \source
    nx                             ld ax0.l, ax1.l, \source
    movax     acc0, ax1,           s ar2, ac1.m
1:
    addax     acc0, ax0,           s ar2, ac1.l
    nx                             ld ax0.h, ax1.h, \source
    nx                             ld ax0.l, ax1.l, \source
    movax     acc1, ax1,           s ar2, ac0.m
    addax     acc1, ax0,           s ar2, ac0.l
.endm
    sum_samples ar0, 24
    srri      ar2, ac1.m
.Llast_studio_block:
    srri      ar2, ac1.l

    sum_samples ar0, 24
    srri      ar2, ac1.m
    srri      ar2, ac1.l
    mrr       ar0, ix1
    ret

.Lmix_input:
    set16
    lri       ax1.h, WORK
    lri       ac1.l, 0xc0
    call      .Lstart_input_dma
    addax     acc1, ax0
    sr        INPUT_HI, ac1.m
    sr        INPUT_LO, ac1.l
    clr       acc1
    call      .Lwait_dma
    bloopi    4, .Llast_input_block
    lr        ax0.h, INPUT_HI
    lr        ax0.l, INPUT_LO
    lri       ax1.h, WORK+0x60
    lri       ac1.l, 0xc0
    call      .Lstart_input_dma
    addax     acc1, ax0
    sr        INPUT_HI, ac1.m
    sr        INPUT_LO, ac1.l
    lri       ar3, WORK
    call      .Lmix_input_block
    clr       acc1
    lr        ax0.h, INPUT_HI
    lr        ax0.l, INPUT_LO
    lri       ax1.h, WORK
    lri       ac1.l, 0xc0
    call      .Lstart_input_dma
    addax     acc1, ax0
    sr        INPUT_HI, ac1.m
    sr        INPUT_LO, ac1.l
    lri       ar3, WORK+0x60
    call      .Lmix_input_block
    nop
    nop
    set16

.Llast_input_block:
    clr       acc1
    lr        ax0.h, INPUT_HI
    lr        ax0.l, INPUT_LO
    lri       ax1.h, WORK+0x60
    lri       ac1.l, 0xc0
    call      .Lstart_input_dma
    addax     acc1, ax0
    lri       ar3, WORK
    call      .Lmix_input_block
    lri       ar3, WORK+0x60
    call      .Lmix_input_block
    ret

.Lstart_input_dma:
    set16
    sr        DSMAH, ax0.h
    sr        DSMAL, ax0.l
    sr        DSPA, ax1.h
    si        DSCR, DMA_READ
    srs       DSBL, ac1.l
    ret

.Lmix_input_block:
    set40
    set15
    m2
    lrri      ax0.h, ar3
    lrri      ax0.l, ar3
    mulx      ax0.l, ax1.l
    mulxmv    ax0.h, ax1.l, acc0
    bloopi    48, .Llast_input_sample
    asr16     acc0,                l ac1.m, ar1
    addp      acc0,                ln ac1.l, ar1
    lrri      ax0.h, ar3
    add       acc1, acc0,          l ax0.l, ar3
    mulx      ax0.l, ax1.l,        s ar1, ac1.m

.Llast_input_sample:
    mulxmv    ax0.h, ax1.l, acc0,  s ar1, ac1.l
    ret

.Lwait_dma:
    lrs       ac0.m, DSCR
    andf      ac0.m, DMA_BUSY
    jlnz      .Lwait_dma
    ret

.Lwait_incoming:
    lrs       ac0.m, CMBH
    andcf     ac0.m, MAIL_FULL
    jlnz      .Lwait_incoming
    ret

.Lwait_outgoing:
    lrs       ac0.m, DMBH
    andf      ac0.m, MAIL_FULL
    jlnz      .Lwait_outgoing
    ret

.Lwait_outgoing2:
    lrs       ac0.m, DMBH
    andf      ac0.m, MAIL_FULL
    jlnz      .Lwait_outgoing2
    ret

.Lcmd_mono:
    expand_surround 0

# The accelerator registers follow the sample descriptor and ADPCM state
# in the voice parameter block. Copy the 8 coefficient pairs in order.
.macro setup_decoder
    lri       ar2, PB_FORMAT
    .irp reg, FORMAT, ACSAH, ACSAL, ACEAH, ACEAL, ACCAH, ACCAL
        lrri  ac0.m, ar2
        srs   \reg, ac0.m
    .endr
    .set coef, 0
    .rept 16
        lrri  ac0.m, ar2
        srs   ADPCM_COEFFS+coef, ac0.m
        .set coef, coef + 1
    .endr
    .irp reg, GAIN, PRED_SCALE, YN1, YN2
        lrri  ac0.m, ar2
        srs   \reg, ac0.m
    .endr
.endm

.Lsrc_polyphase:
    setup_decoder
    clr15
    m2
    set16
    lr        ax0.l, SRC_COEFS
    lrri      ax1.h, ar2
    lrri      ax1.l, ar2
    clr       acc0
    lrri      ac0.l, ar2
    lri       ar0, WORK
    lrri      ac1.m, ar2
    srri      ar0, ac1.m
    lrri      ac1.m, ar2
    srri      ar0, ac1.m
    lrri      ac1.m, ar2
    srri      ar0, ac1.m
    lrr       ac1.m, ar2
    srri      ar0, ac1.m
    movax     acc1, ax1
    lsl       acc1, 5
    add       acc1, acc0
    lsr       acc1, 2
    mrr       ix0, ac1.m
    mrr       ix1, ac1.l
    addis     ac1.m, -32
    asr16     acc1
    neg       acc1
    mrr       ix2, ac1.l
    clr       acc1
    mrr       ac1.l, ix1
    lsl       acc1, 2
    mrr       ix1, ac1.m
    lri       ax0.h, 0x1fc
    lri       ac0.m, WORK
    lri       ar1, ACDSAMP
    lri       ar3, SRC_PHASES
    bloop     ix0, .Llast_polyphase_load
    lrr       ix3, ar1
    srri      ar0, ix3
    addax     acc0, ax1
    mrr       ac1.m, ac0.l
    lrr       ix3, ar1
    srri      ar0, ix3
    lsr       acc1, 7
    andr      ac1.m, ax0.h
    lrr       ix3, ar1
    srri      ar0, ix3
    addr      acc1, ax0.l
    srri      ar3, ac0.m
    lrr       ix3, ar1
    srri      ar0, ix3
    srri      ar3, ac1.m

.Llast_polyphase_load:
    nop
    bloop     ix1, .Llast_polyphase_extra
    lrr       ix3, ar1
    srri      ar0, ix3
    nop

.Llast_polyphase_extra:
    nop
    dar       ar3
    lrr       ac1.m, ar3
    bloop     ix2, .Llast_polyphase_index
    addax     acc0, ax1,           s ar3, ac1.m
    mrr       ac1.m, ac0.l
    lsr       acc1, 7
    andr      ac1.m, ax0.h,        s ar3, ac0.m

.Llast_polyphase_index:
    addr      acc1, ax0.l
    srri      ar3, ac1.m
    dar       ar0
    .rept 4
        lrrd      ac1.m, ar0
        srrd      ar2, ac1.m
    .endr
    srrd      ar2, ac0.l
    lri       ar2, PB_YN2
    lrs       ac1.m, YN2
    srrd      ar2, ac1.m
    lrs       ac1.m, YN1
    srrd      ar2, ac1.m
    lrs       ac1.m, PRED_SCALE
    srrd      ar2, ac1.m
    lri       ar2, PB_SAMPLE_LO
    lrs       ac1.m, ACCAL
    srrd      ar2, ac1.m
    lrs       ac1.m, ACCAH
    srrd      ar2, ac1.m
    set40
    lr        ar1, VOICE_WRITE
    lri       ar2, SRC_PHASES
    lrri      ar0, ar2
    lrri      ar3, ar2
    nx                             ld ax0.h, ax1.h, ar0
    mulx      ax0.h, ax1.h,        ld ax0.l, ax1.l, ar0
    bloopi    31, .Llast_polyphase_sample
    mulxmv    ax0.l, ax1.l, acc0,  ld ax0.h, ax1.h, ar0
    mulxac    ax0.h, ax1.h, acc0,  ld ax0.h, ax1.h, ar0
    lrri      ar0, ar2
    lrri      ar3, ar2
    mulxac    ax0.h, ax1.h, acc0,  ld ax0.h, ax1.h, ar0
    addp      acc0,                ld ax0.l, ax1.l, ar0

.Llast_polyphase_sample:
    mulx      ax0.h, ax1.h,        s ar1, ac0.m
    mulxmv    ax0.l, ax1.l, acc0,  ld ax0.h, ax1.h, ar0
    mulxac    ax0.h, ax1.h, acc0,  ld ax0.h, ax1.h, ar0
    mulxac    ax0.h, ax1.h, acc0
    addp      acc0
    srri      ar1, ac0.m
    sr        VOICE_WRITE, ar1
    ret

.Lsrc_linear:
    setup_decoder
    clr15
    m2
    set16
    lrri      ax1.h, ar2
    lrri      ax1.l, ar2
    clr       acc0
    lrri      ac0.l, ar2
    lri       ar0, WORK
    lrri      ac1.m, ar2
    lrri      ac1.m, ar2
    lrri      ac1.m, ar2
    srri      ar0, ac1.m
    lrr       ac1.m, ar2
    srri      ar0, ac1.m
    movax     acc1, ax1
    lsl       acc1, 5
    add       acc1, acc0
    lsr       acc1, 2
    mrr       ix0, ac1.m
    mrr       ix1, ac1.l
    addis     ac1.m, -32
    asr16     acc1
    neg       acc1
    mrr       ix2, ac1.l
    clr       acc1
    mrr       ac1.l, ix1
    lsl       acc1, 2
    mrr       ix1, ac1.m
    lri       ax0.h, 0x1fc
    lri       ac0.m, WORK+1
    lri       ar1, ACDSAMP
    lri       ar3, SRC_PHASES
    bloop     ix0, .Llast_linear_load
    lrr       ix3, ar1
    srri      ar0, ix3
    addax     acc0, ax1
    srri      ar3, ac0.m
    lrr       ix3, ar1
    srri      ar0, ix3
    srri      ar3, ac0.l
    nop
    lrr       ix3, ar1
    srri      ar0, ix3
    nop
    nop
    lrr       ix3, ar1
    srri      ar0, ix3
    nop

.Llast_linear_load:
    nop
    bloop     ix1, .Llast_linear_extra
    lrr       ix3, ar1
    srri      ar0, ix3
    nop

.Llast_linear_extra:
    nop
    bloop     ix2, .Llast_linear_index
    addax     acc0, ax1
    srri      ar3, ac0.m

.Llast_linear_index:
    srri      ar3, ac0.l
    dar       ar0
    lrrd      ac1.m, ar0
    srrd      ar2, ac1.m
    lrrd      ac1.m, ar0
    srrd      ar2, ac1.m
    lrrd      ac1.m, ar0
    srrd      ar2, ac1.m
    lrrd      ac1.m, ar0
    srrd      ar2, ac1.m
    srrd      ar2, ac0.l
    lri       ar2, PB_YN2
    lrs       ac1.m, YN2
    srrd      ar2, ac1.m
    lrs       ac1.m, YN1
    srrd      ar2, ac1.m
    lrs       ac1.m, PRED_SCALE
    srrd      ar2, ac1.m
    lri       ar2, PB_SAMPLE_LO
    lrs       ac1.m, ACCAL
    srrd      ar2, ac1.m
    lrs       ac1.m, ACCAH
    srrd      ar2, ac1.m
    set15
    m0
    set40
    lr        ar1, VOICE_WRITE
    lri       ar2, SRC_PHASES
    clr       acc0
    bloopi    32, .Llast_linear_sample
    clr       acc1
    lrri      ar0, ar2
    lrrd      ac0.m, ar0
    lrr       ax1.h, ar0
    lrrn      ax0.h, ar0
    subr      acc0, ax0.h
    mrr       ax0.h, ac0.m
    lrri      ax1.l, ar2
    mulx      ax0.h, ax1.l
    addpaxz   acc1, ax1

.Llast_linear_sample:
    clr       acc0,                s ar1, ac1.m
    sr        VOICE_WRITE, ar1
    ret

.Lsrc_direct:
    setup_decoder
    lr        ar0, VOICE_WRITE
    lri       ar1, ACDSAMP
    bloopi    32, .Llast_direct_sample
    lrr       ix0, ar1
    srri      ar0, ix0
    nop

.Llast_direct_sample:
    nop
    sr        VOICE_WRITE, ar0
    lri       ar2, PB_LAST
    dar       ar0
    .rept 4
        lrrd      ac1.m, ar0
        srrd      ar2, ac1.m
    .endr
    clr       acc1
    srrd      ar2, ac0.l
    lrs       ac1.m, YN2
    sr        PB_YN2, ac1.m
    lrs       ac1.m, YN1
    sr        PB_YN1, ac1.m
    lrs       ac1.m, PRED_SCALE
    sr        PB_PRED, ac1.m
    lrs       ac1.m, ACCAL
    sr        PB_SAMPLE_LO, ac1.m
    lrs       ac1.m, ACCAH
    sr        PB_SAMPLE_HI, ac1.m
    ret

# The mixer field selects one routine per bus. The ROM routines consume
# the volume pair in AR1 and return each channel's final sample for depop.
# Ramping needs WORK for temporary gains. Stereo mixes use IX0 and IX1
# for the right channel. DPL2 uses the undelayed input on both sides.
.macro mix_one input, dest, ramp, save=1
    lr        ar0, \input
    lri       ar1, VOL_\dest
    lr        ar2, PTR_\dest
    .if \ramp
        lri   ar3, WORK
        call  .Lrom_ramp_one
    .else
        mrr   ar3, ar2
        call  .Lrom_mix_one
    .endif
    .if \save
        sr    POP_\dest, ax0.l
    .endif
.endm

.macro mix_pair left, right, bus, ramp
    lr        ar0, \left
    lri       ar1, VOL_\bus\()_L
    lr        ar2, PTR_\bus\()_L
    .if \ramp
        lri   ar3, WORK
    .else
        mrr   ar3, ar2
    .endif
    lr        ix0, \right
    lr        ix1, PTR_\bus\()_R
    .if \ramp
        call  .Lrom_ramp_pair
    .else
        call  .Lrom_mix_pair
    .endif
    sr        POP_\bus\()_L, ax0.l
    sr        POP_\bus\()_R, ax1.h
.endm

# Three entry points for left, right or both
.macro stereo tag, bus, left, right, ramp
.L\tag\()_l:
    mix_one   \left, \bus\()_L, \ramp
    ret
.L\tag\()_r:
    mix_one   \right, \bus\()_R, \ramp
    ret
.L\tag\()_lr:
    mix_pair  \left, \right, \bus, \ramp
    ret
.endm

# Main bus uses a single ramp flag for all three channels.
.macro main_bus tag, ramp
    stereo    \tag, MAIN, VOICE_L, VOICE_R, \ramp
.L\tag\()_s:
    mix_one   VOICE_READ, MAIN_S, \ramp
    ret
.L\tag\()_ls:
    mix_one   VOICE_L, MAIN_L, \ramp
    mix_one   VOICE_READ, MAIN_S, \ramp
    ret
.L\tag\()_rs:
    mix_one   VOICE_R, MAIN_R, \ramp
    mix_one   VOICE_READ, MAIN_S, \ramp
    ret
.L\tag\()_lrs:
    mix_pair  VOICE_L, VOICE_R, MAIN, \ramp
    mix_one   VOICE_READ, MAIN_S, \ramp
    ret
.endm

# Separate surround and stereo ramps on the auxiliary buses. Each surround
# entry handles one channel, then tail-calls the appropriate stereo entry.
.macro with_surround tag, dest, ramp, mode
.L\tag\()_\mode\()_s\ramp:
    mix_one VOICE_READ, \dest, \ramp
    jmp     .L\tag\()_\mode
.endm

.macro aux_bus tag, bus, left, right, dpl=0
    stereo    \tag, \bus, \left, \right, 0
    stereo    \tag\()_ramp, \bus, \left, \right, 1
    .irp ramp, 0, 1
        .if !\dpl
.L\tag\()_s\ramp:
            # AUX B surround-only with a ramp leaves the depop value unchanged.
            mix_one VOICE_READ, \bus\()_S, \ramp, ((PTR_\bus\()_S!=PTR_AUX_B_S)||!\ramp)
            ret
        .endif
        .irp mode, l, r, lr, ramp_l, ramp_r, ramp_lr
            with_surround \tag, \bus\()_S, \ramp, \mode
        .endr
    .endr
.endm

.Lmix_silent:
    ret
main_bus main, 0
main_bus main_ramp, 1
aux_bus a, AUX_A, VOICE_L, VOICE_R
aux_bus b, AUX_B, VOICE_L, VOICE_R
aux_bus dpl, AUX_B, VOICE_READ, VOICE_READ, 1

# Dispatch tables in instruction RAM, indexed with ILRR.
.macro targets list:vararg
    .irp target, \list
        iram .L\target
    .endr
.endm

# Command IDs used by salBuildCommandList in hw_dspctrl.c. Unused slots
# are named for their behavior here. Commands 10, 11 and 12 simply return.
.Lcommand_table:
    targets cmd_load_studio, cmd_mix_input, cmd_set_voice_list, cmd_process_voices
    targets cmd_aux_a, cmd_aux_b, cmd_store_studio, cmd_mono
    targets cmd_fir, cmd_mix_master, cmd_skip10, cmd_skip11
    targets cmd_skip12, cmd_load_commands, cmd_output, cmd_end
    targets cmd_aux_b_dpl2, cmd_surround, cmd_compress, cmd_aux_four

# mixerCtrl bits 0..3 select left, right, surround and the common ramp.
.Lmix_main_table:
    targets mix_silent, main_l, main_r, main_lr
    targets main_s, main_ls, main_rs, main_lrs
    targets mix_silent, main_ramp_l, main_ramp_r, main_ramp_lr
    targets main_ramp_s, main_ramp_ls, main_ramp_rs, main_ramp_lrs

# Each group of five bits selects L, R, ramp L/R, S, ramp S. The extra
# DPL2 bit substitutes stereo inputs, retaining the B surround-only entry.
.macro aux_table tag, surround
    .irp r, 0, 1
        targets mix_silent, \tag\()_l, \tag\()_r, \tag\()_lr
        targets mix_silent, \tag\()_ramp_l, \tag\()_ramp_r, \tag\()_ramp_lr
        targets \surround\()_s\r, \tag\()_l_s\r, \tag\()_r_s\r, \tag\()_lr_s\r
        targets \surround\()_s\r, \tag\()_ramp_l_s\r, \tag\()_ramp_r_s\r, \tag\()_ramp_lr_s\r
    .endr
.endm
.Lmix_aux_a_table:
    aux_table a, a
.Lmix_aux_b_table:
    aux_table b, b
    aux_table dpl, b
.Lsrc_table:
    targets src_polyphase, src_linear, src_direct
.Lcoeff_table:
    # Three banks of 128 four-tap phases in data ROM
    .short 0x1000, 0x1200, 0x1400


# Apply a 128-tap FIR to surround using a circular history buffer.
.Lcmd_fir:
    set16
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, FIR_HISTORY
    si        DSCR, DMA_READ
    si        DSBL, 0x100
    mrr       ax1.h, ac0.m
    mrr       ax1.l, ac0.l
    clr       acc0

.Lwait_fir_history:
    lrs       ac0.m, DSCR
    andf      ac0.m, DMA_BUSY
    jlnz      .Lwait_fir_history
    lrri      ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, MAIN_S
    si        DSCR, DMA_READ
    si        DSBL, 0x280
    mrr       ix0, ar0
    lri       ar0, MAIN_S
    lr        ar1, FIR_POS
    lri       ix1, 0
    lri       wr1, 0x7f
    lri       ar2, FIR_OUTPUT
    lri       ar3, 0x16b4
    mrr       ix3, ar3
    clr       acc0

.Lwait_fir_input:
    lrs       ac0.m, DSCR
    andf      ac0.m, DMA_BUSY
    jlnz      .Lwait_fir_input
    set40
    m2                             l ac1.m, ar0
    clr15                          l ac1.l, ar0
    lsl16     acc1
    srr       ar1, ac1.m
    clrp                           ldax ax0, ar1
    loopi     126
    madd      ax0.l, ax0.h,        ldax ax0, ar1
    madd      ax0.l, ax0.h,        ldaxn ax0, ar1
    madd      ax0.l, ax0.h,        l ac1.m, ar0
    movp      acc0,                l ac1.l, ar0
    lsl16     acc1,                s ar2, ac0.m
    srr       ar1, ac1.m
    bloopi    158, .Llast_fir_sample
    mrr       ar3, ix3
    clrp                           ldax ax0, ar1
    loopi     126
    madd      ax0.l, ax0.h,        ldax ax0, ar1
    madd      ax0.l, ax0.h,        ldaxn ax0, ar1
    madd      ax0.l, ax0.h,        l ac1.m, ar0
    movp      acc0,                l ac1.l, ar0
    lsl16     acc1,                s ar2, ac0.m

.Llast_fir_sample:
    srr       ar1, ac1.m
    mrr       ar3, ix3
    clrp                           ldax ax0, ar1
    loopi     126
    madd      ax0.l, ax0.h,        ldax ax0, ar1
    madd      ax0.l, ax0.h,        ldaxn ax0, ar1
    madd      ax0.l, ax0.h
    movp      acc0
    srri      ar2, ac0.m
    sr        FIR_POS, ar1
    lri       ar0, MAIN_S
    lri       ar3, FIR_OUTPUT
    lri       ar1, MAIN_L
    lri       ar2, MAIN_R
    lri       wr1, 0xffff
    clr       acc1
    clr       acc0
    set40
    bloopi    160, .Llast_fir_mix
    lrri      ac1.m, ar3
    asr16     acc1,                s ar0, ac0.m
    srri      ar0, ac0.m
    srri      ar1, ac1.m
    neg       acc1,                s ar1, ac1.l
    srri      ar2, ac1.m

.Llast_fir_mix:
    srri      ar2, ac1.l
    set16
    mrr       ac0.m, ax1.h
    mrr       ac0.l, ax1.l
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, FIR_HISTORY
    si        DSCR, DMA_WRITE
    si        DSBL, 0x100
    call      .Lwait_dma
    mrr       ar0, ix0
    jmp       .Ldispatch

.Lcmd_aux_b_dpl2:
    set16
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, AUX_B_L
    si        DSCR, DMA_WRITE
    si        DSBL, 0x500
    call      .Lwait_dma
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, AUX_B_L
    si        DSCR, DMA_READ
    clr       acc1
    lris      ac1.l, 0x20
    srs       DSBL, ac1.l
    add       acc0, acc1
    mrr       ix0, ar0
    lri       ar0, AUX_B_L
    lri       ar3, MAIN_L
    mrr       ar2, ar3
    lris      ax0.h, 0

.Lwait_dpl2:
    lrs       ac1.m, DSCR
    andf      ac1.m, DMA_BUSY
    jlnz      .Lwait_dpl2
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, AUX_B_L+16
    si        DSCR, DMA_READ
    si        DSBL, 0x4e0
    set40
    sum_samples ar0, 80
    srri      ar2, ac1.m
    srri      ar2, ac1.l
    nx                             ld ax0.h, ax1.h, ar0
    nx                             ld ax0.l, ax1.l, ar0
    movax     acc0, ax0
    neg       acc0
    addax     acc0, ax1
    bloopi    79, .Llast_dpl_subtract
    nx                             ld ax0.h, ax1.h, ar0
    nx                             ld ax0.l, ax1.l, ar0
    movax     acc1, ax0,           s ar2, ac0.m
    neg       acc1
    addax     acc1, ax1,           s ar2, ac0.l
    nx                             ld ax0.h, ax1.h, ar0
    nx                             ld ax0.l, ax1.l, ar0
    movax     acc0, ax0,           s ar2, ac1.m
    neg       acc0

.Llast_dpl_subtract:
    addax     acc0, ax1,           s ar2, ac1.l
    nx                             ld ax0.h, ax1.h, ar0
    nx                             ld ax0.l, ax1.l, ar0
    movax     acc1, ax0,           s ar2, ac0.m
    neg       acc1
    addax     acc1, ax1,           s ar2, ac0.l
    srri      ar2, ac1.m
    srri      ar2, ac1.l
    mrr       ar0, ix0
    jmp       .Ldispatch

.Lmix_dpl2:
    set40
    sum_samples ar1, 80
    srri      ar2, ac1.m
    srri      ar2, ac1.l
    set16
    ret

.Lcmd_aux_four:
    set16
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, AUX_A_L
    si        DSCR, DMA_WRITE
    si        DSBL, 0x780
    call      .Lwait_dma
    clr       acc0
    clr       acc1,                l ac0.m, ar0
    lrri      ac0.l, ar0
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSPA, AUX_B_S
    si        DSCR, DMA_WRITE
    si        DSBL, 0x280
    call      .Lwait_dma
    .irp bus, MAIN_L, MAIN_R, AUX_B_L, AUX_B_R
        clr       acc0
        clr       acc1,                l ac0.m, ar0
        lrri      ac0.l, ar0
        srs       DSMAH, ac0.m
        srs       DSMAL, ac0.l
        si        DSPA, WORK
        si        DSCR, DMA_READ
        si        DSBL, 0x280
        lri       ar1, WORK
        lri       ar2, \bus
        lri       ar3, \bus
        call      .Lwait_dma
        call      .Lmix_dpl2
    .endr
    jmp       .Ldispatch

.Lexception1:
    set16
    si        DMBH, 0xecc0
    mrr       ac0.m, st0
    mrr       st0, ac0.m
    srs       DMBL, ac0.m

.Lwait_exception1:
    lrs       ac0.m, DMBH
    andf      ac0.m, MAIL_FULL
    jlnz      .Lwait_exception1
    nop
    nop
    nop
    rti

.Lexception2:
    set16
    sr        TEMP0, ac0.h
    sr        TEMP1, ac0.m
    sr        TEMP2, ac0.l
    mrr       ac0.m, st0
    mrr       st0, ac0.m
    si        DMBH, 0xfeed
    srs       DMBL, ac0.m

.Lwait_exception2:
    lrs       ac0.m, DMBH
    andf      ac0.m, MAIL_FULL
    jlnz      .Lwait_exception2
    lr        ac0.h, TEMP0
    lr        ac0.m, TEMP1
    lr        ac0.l, TEMP2
    nop
    nop
    nop
    nop
    rti

.Lexception3:
    set16
    mrr       st1, ac0.l
    mrr       st1, ac0.m
    clr       acc0
    lr        ac0.m, PB_LOOP
    cmpis     ac0.m, 1
    jz        .Ltest_stream
    lris      ac0.m, 0
    sr        PB_STATE, ac0.m

.Ltest_stream:
    clr       acc0
    lr        ac0.m, PB_LOOP_TYPE
    cmpis     ac0.m, 1
    jz        .Lcount_loop
    clr       acc0
    mrr       ac0.m, st1
    mrr       ac0.l, st1
    rti

.Lcount_loop:
    clr       acc0
    lr        ac0.l, PB_LOOP_CNT
    inc       acc0
    sr        PB_LOOP_CNT, ac0.l
    clr       acc0
    mrr       ac0.m, st1
    mrr       ac0.l, st1
    rti

.Lexception4:
    nop
    nop
    nop
    nop
    nop
    rti

# On an accelerator end interrupt, stop the voice or reload the ADPCM
# loop state. Streaming voices keep the decoder history and count wraps.
.Lsample_end:
    set16
    mrr       st1, ac0.l
    mrr       st1, ac0.m
    clr       acc0
    lr        ac0.m, PB_LOOP
    cmpis     ac0.m, 1
    jz        .Lsample_loop
    lris      ac0.m, 0
    sr        PB_STATE, ac0.m
    mrr       ac0.m, st1
    mrr       ac0.l, st1
    rti

.Lsample_loop:
    clr       acc0
    lr        ac0.m, PB_LOOP_TYPE
    cmpis     ac0.m, 1
    jz        .Lstream_loop
    lr        ac0.m, PB_LOOP_PRED
    srs       PRED_SCALE, ac0.m
    lr        ac0.m, PB_LOOP_YN1
    srs       YN1, ac0.m
    lr        ac0.m, PB_LOOP_YN2
    srs       YN2, ac0.m
    mrr       ac0.m, st1
    mrr       ac0.l, st1
    rti

.Lstream_loop:
    lr        ac0.m, PB_LOOP_PRED
    srs       PRED_SCALE, ac0.m
    lrs       ac0.m, YN1
    srs       YN1, ac0.m
    lrs       ac0.m, YN2
    srs       YN2, ac0.m
    clr       acc0
    lr        ac0.l, PB_LOOP_CNT
    inc       acc0
    sr        PB_LOOP_CNT, ac0.l
    clr       acc0
    mrr       ac0.m, st1
    mrr       ac0.l, st1
    rti

.Lexception6:
    nop
    nop
    nop
    nop
    nop
    rti

.Lexception7:
    nop
    nop
    nop
    nop
    rti

# Replies from the CPU scheduler are indexed by the low mailbox word.
.Ltask_table:
    iram      .Ltask_resume
    iram      .Ltask_switch
    iram      .Ltask_stop
    iram      .Ltask_continue

.Lread_task:
    set16
    clr       acc0
    clr       acc1
    call      .Lwait_mail_0
    lrs       ac1.m, CMBL
    lri_iram  ac0.m, .Ltask_table
    add       acc0, acc1
    mrr       ar3, ac0.m
    ilrr      ac1.m, ar3
    mrr       ar3, ac1.m
    jmpr      ar3
    halt

.Ltask_resume:
    jmp       .Lresume
    halt

.Ltask_switch:
    clr       acc0
    clr       acc1
    call      .Lwait_mail_0
    lrs       ac0.l, CMBL
    call      .Lwait_mail_1
    lrs       ac1.l, CMBL
    call      .Lwait_mail_1
    lrs       ac1.m, CMBL
    srs       DSMAH, ac0.m
    srs       DSMAL, ac0.l
    si        DSCR, DMA_WRITE
    srs       DSPA, ac1.m
    srs       DSBL, ac1.l
    clr       acc0
    clr       acc1
    call      .Lwait_mail_0
    lrs       ac0.l, CMBL
    mrr       ix0, ac0.m
    mrr       ix1, ac0.l
    call      .Lwait_mail_1
    lrs       ac1.l, CMBL
    call      .Lwait_mail_1
    lrs       ac1.m, CMBL
    mrr       ix2, ac1.m
    mrr       ix3, ac1.l
    clr       acc0
    call      .Lwait_mail_0
    lrs       ac0.m, CMBL
    mrr       ar0, ac0.m
    clr       acc1
    call      .Lwait_mail_1
    lrs       ax0.l, CMBL
    mrr       ax0.h, ac1.m
    call      .Lwait_mail_0
    lrs       ax1.l, CMBL
    call      .Lwait_mail_0
    lrs       ax1.h, CMBL

.Lwait_task_transfer:
    lrs       ac0.m, DSCR
    andf      ac0.m, DMA_BUSY
    jlnz      .Lwait_task_transfer
    jmp       .Lrom_switch
    halt

.Ltask_stop:
    jmp       .Lrom_boot
    halt

.Ltask_continue:
    jmp       .Lread_commands
    halt

.Lwait_mail_0:
    lrs       ac0.m, CMBH
    andcf     ac0.m, MAIL_FULL
    jlnz      .Lwait_mail_0
    ret

.Lwait_mail_1:
    lrs       ac1.m, CMBH
    andcf     ac1.m, MAIL_FULL
    jlnz      .Lwait_mail_1
    ret
    nop
    nop
.endobj dspSlave

# hw_dolphin.c installs entry addresses and a fixed IRAM DMA size.
.if (.Linit - dspSlave) != 0x10 * 2
    .error "Unexpected dspSlave init entry point"
.endif
.if (.Lresume - dspSlave) != 0x30 * 2
    .error "Unexpected dspSlave resume entry point"
.endif
.if (. - dspSlave) != 0x1ec0
    .error "Unexpected dspSlave size"
.endif
