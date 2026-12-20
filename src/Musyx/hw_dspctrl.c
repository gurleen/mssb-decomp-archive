#include "musyx/musyx_priv.h"
#include "Dolphin/OS/OSUtil.h"

#ifdef _DEBUG
static u32 dbgActiveVoicesMax = 0;
#endif

extern u8 salFrame;
extern u8 salAuxFrame;

DSPstudioinfo dspStudio[8];

static u32 dspARAMZeroBuffer = 0;

u16* dspCmdLastLoad = NULL;

u16* dspCmdLastBase = NULL;

u16 dspCmdLastSize = 0;

u16* dspCmdCurBase = NULL;

u16* dspCmdMaxPtr = NULL;

u16* dspCmdPtr = NULL;

u16 dspCmdFirstSize = 0;

u16* dspCmdList = NULL;

u32 dspCompressorOn = FALSE;

u32 dspHRTFOn = FALSE;

s16* dspHrtfHistoryBuffer = NULL;

long* dspSurround = NULL;

s16* dspITDBuffer = NULL;

DSPvoice* dspVoice = NULL;

SND_MESSAGE_CALLBACK salMessageCallback = NULL;

u32 salInitDspCtrl(u8 numVoices, u8 numStudios, u32 defaultStudioDPL2) {
  u32 i;      // r31
  u32 j;      // r27
  u32 itdPtr; // r28

  salNumVoices = numVoices;
  salMaxStudioNum = numStudios;

  MUSY_ASSERT(salMaxStudioNum <= SAL_MAX_STUDIONUM);
  dspARAMZeroBuffer = aramGetZeroBuffer();
  if ((dspCmdList = salMallocPhysical(1024 * sizeof(u16))) != NULL) {
    MUSY_DEBUG("Allocated dspCmdList.\n\n");
    if ((dspSurround = salMallocPhysical(160 * sizeof(long))) != NULL) {
      MUSY_DEBUG("Allocated surround buffer.\n\n");
      memset(dspSurround, 0, 160 * sizeof(long));
      DCFlushRange(dspSurround, 160 * sizeof(long));
      if ((dspVoice = salMalloc(salNumVoices * sizeof(DSPvoice))) != NULL) {
        MUSY_DEBUG("Allocated HW voice array.\n\n");
        if ((dspITDBuffer = salMallocPhysical(salNumVoices * 64)) != NULL) {
          MUSY_DEBUG("Allocated ITD buffers for voice array.\n\n");
          DCInvalidateRange(dspITDBuffer, salNumVoices * 64);
          itdPtr = (u32)dspITDBuffer;
          for (i = 0; i < salNumVoices; ++i) {
            MUSY_DEBUG("Initializing voice %d...\n", i);
            dspVoice[i].state = 0;
            dspVoice[i].postBreak = 0;
            dspVoice[i].startupBreak = 0;
            dspVoice[i].lastUpdate.pitch = 0xff;
            dspVoice[i].lastUpdate.vol = 0xff;
            dspVoice[i].lastUpdate.volA = 0xff;
            dspVoice[i].lastUpdate.volB = 0xff;
            dspVoice[i].pb = salMallocPhysical(sizeof(_PB));
            memset(dspVoice[i].pb, 0, sizeof(_PB));
            dspVoice[i].patchData = salMallocPhysical(0x80);
            dspVoice[i].pb->currHi = ((u32)dspVoice[i].pb >> 16);
            dspVoice[i].pb->currLo = (u16)dspVoice[i].pb;
            dspVoice[i].pb->update.dataHi = ((u32)dspVoice[i].patchData >> 16);
            dspVoice[i].pb->update.dataLo = ((u16)dspVoice[i].patchData);
            dspVoice[i].pb->itd.bufferHi = ((u32)itdPtr >> 16);
            dspVoice[i].pb->itd.bufferLo = ((u16)itdPtr);
            dspVoice[i].itdBuffer = (void*)itdPtr;
            itdPtr += 0x40;
            dspVoice[i].virtualSampleID = 0xFFFFFFFF;
            DCStoreRangeNoSync(dspVoice[i].pb, sizeof(_PB));

            for (j = 0; j < 5; ++j) {
              dspVoice[i].changed[j] = 0;
            }
          }

          MUSY_DEBUG("All voices initialized.\n\n");

          for (i = 0; i < salMaxStudioNum; ++i) {
            MUSY_DEBUG("Initializing studio %d...\n", i);
            dspStudio[i].state = 0;
            if ((dspStudio[i].spb = (_SPB*)salMallocPhysical(sizeof(_SPB))) == NULL) {
              return FALSE;
            }

            if ((dspStudio[i].main[0] = (void*)salMallocPhysical(0x3c00)) == NULL) {
              return FALSE;
            }

            memset(dspStudio[i].main[0], 0, 0x3c00);
            DCFlushRangeNoSync(dspStudio[i].main[0], 0x3c00);
            dspStudio[i].main[1] = dspStudio[i].main[0] + 0x1e0;
            dspStudio[i].auxA[0] = dspStudio[i].main[1] + 0x1e0;
            dspStudio[i].auxA[1] = dspStudio[i].auxA[0] + 0x1e0;
            dspStudio[i].auxA[2] = dspStudio[i].auxA[1] + 0x1e0;
            dspStudio[i].auxB[0] = dspStudio[i].auxA[2] + 0x1e0;
            dspStudio[i].auxB[1] = dspStudio[i].auxB[0] + 0x1e0;
            dspStudio[i].auxB[2] = dspStudio[i].auxB[1] + 0x1e0;
            memset(dspStudio[i].spb, 0, sizeof(_SPB));
            dspStudio[i].hostDPopSum.l = dspStudio[i].hostDPopSum.r = dspStudio[i].hostDPopSum.s =
                0;
            dspStudio[i].hostDPopSum.lA = dspStudio[i].hostDPopSum.rA =
                dspStudio[i].hostDPopSum.sA = 0;
            dspStudio[i].hostDPopSum.lB = dspStudio[i].hostDPopSum.rB =
                dspStudio[i].hostDPopSum.sB = 0;
            DCFlushRangeNoSync(dspStudio[i].spb, sizeof(_SPB));
          }
          MUSY_DEBUG("All studios are initialized.\n\n");
          salActivateStudio(
              0, 1, defaultStudioDPL2 != FALSE ? SND_STUDIO_TYPE_RESERVED0 : SND_STUDIO_TYPE_STD);
          MUSY_DEBUG("Default studio is active.\n\n");
          if ((dspHrtfHistoryBuffer = salMallocPhysical(0x100)) == NULL) {
            return FALSE;
          }

          salInitHRTFBuffer();
          return TRUE;
        }
      }
    }
  }

  return FALSE;
}

void salInitHRTFBuffer() {
  memset(dspHrtfHistoryBuffer, 0, 0x100);
  DCFlushRangeNoSync(dspHrtfHistoryBuffer, 0x100);
}

u32 salExitDspCtrl() {
  u8 i; // r31
  salFree(dspHrtfHistoryBuffer);

  for (i = 0; i < salNumVoices; ++i) {
    salFree(dspVoice[i].pb);
    salFree(dspVoice[i].patchData);
  }

  for (i = 0; i < salMaxStudioNum; ++i) {
    salFree(dspStudio[i].spb);
    salFree(dspStudio[i].main[0]);
  }

  salFree(dspITDBuffer);
  salFree(dspVoice);
  salFree(dspSurround);
  salFree(dspCmdList);
  return TRUE;
}

void salActivateStudio(u8 studio, u32 isMaster, SND_STUDIO_TYPE type) {
  memset(dspStudio[studio].main[0], 0, 0x3c00);
  DCFlushRangeNoSync(dspStudio[studio].main[0], 0x3c00);
  memset(dspStudio[studio].spb, 0, sizeof(_SPB));
  dspStudio[studio].hostDPopSum.l = dspStudio[studio].hostDPopSum.r =
      dspStudio[studio].hostDPopSum.s = 0;
  dspStudio[studio].hostDPopSum.lA = dspStudio[studio].hostDPopSum.rA =
      dspStudio[studio].hostDPopSum.sA = 0;
  dspStudio[studio].hostDPopSum.lB = dspStudio[studio].hostDPopSum.rB =
      dspStudio[studio].hostDPopSum.sB = 0;

  DCFlushRangeNoSync(dspStudio[studio].spb, sizeof(_SPB));
  memset(dspStudio[studio].auxA[0], 0, 0x780);
  DCFlushRangeNoSync(dspStudio[studio].auxA[0], 0x780);
  memset(dspStudio[studio].auxB[0], 0, 0x780);
  DCFlushRangeNoSync(dspStudio[studio].auxB[0], 0x780);
  dspStudio[studio].voiceRoot = NULL;
  dspStudio[studio].alienVoiceRoot = NULL;
  dspStudio[studio].state = 1;
  dspStudio[studio].isMaster = isMaster;
  dspStudio[studio].numInputs = 0;
  dspStudio[studio].type = type;
  dspStudio[studio].auxAHandler = dspStudio[studio].auxBHandler = NULL;
}

u16 dspSRCCycles[3][3] = {
    {2990, 2990, 1115},
    {3300, 3300, 1115},
    {3700, 3700, 1115},
};

static const u16 dspMixerCycles[] = {
    0, 760, 760, 1470, 760, 1520, 1520, 2230,
    0, 1265, 1265, 2470, 1265, 2530, 2530, 3735,
#ifndef __MWERKS__
    /* The two aux lookups use five bits. On GYQE01 the next 16 words
     * overlap pbOffsets, alignment padding and the start of the MIDI defaults.
     * Keep those costs independent of the host linker's data layout. */
    10, 12, 24, 14, 16, 26, 18, 20, 22, 0, 0, 0, 0, 0, 0, 127,
#endif
};

void salDeactivateStudio(u8 studio) { dspStudio[studio].state = 0; }

static u32 salCheckVolErrorAndResetDelta(u16* dsp_vol, u16* dsp_delta, u16* last_vol, u16 targetVol,
                                  u16* resetFlags, u16 resetMask) {
  s16 d; // r31
  s16 x; // r30

  if (targetVol != *last_vol) {
    d = (s16)targetVol - (s16)*last_vol;
    if ((s16)d >= 32 && (s16)d < 160) {
      x = (s16)d >> 5;
      if ((s16)x < 5) {
        resetFlags[x] |= resetMask;
      }

      *dsp_delta = 1;
      *last_vol += (x << 5);
      return 1;
    }

    if (-32 >= (s16)d && -160 < (s16)d) {
      x = -(s16)d >> 5;
      if (x < 5) {
        resetFlags[x] |= resetMask;
      }
      *dsp_delta = 0xFFFF;
      *last_vol -= x << 5;
      return 1;
    }

    if (targetVol == 0 && (s16)d > -32) {
      *dsp_vol = *last_vol = 0;
    }
  }

  *dsp_delta = 0;
  return 0;
}

static void sal_setup_dspvol(u16* dsp_delta, u16* last_vol, u16 vol) {
  *dsp_delta = ((s16)vol - (s16)*last_vol) / 160;
  *last_vol += (s16)*dsp_delta * 160;
}

static void sal_update_hostplayinfo(DSPvoice* dsp_vptr) {
  u32 old_lo; // r30
  u32 pitch;  // r31

  if (dsp_vptr->smp_info.loopLength != 0) {
    return;
  }
  if (dsp_vptr->pb->srcSelect != 2) {
    pitch = dsp_vptr->playInfo.pitch << 5;

  } else {
    pitch = 0x200000;
  }

  old_lo = dsp_vptr->playInfo.posLo;
  dsp_vptr->playInfo.posLo += pitch * 0x10000;

  if (old_lo > dsp_vptr->playInfo.posLo) {
    dsp_vptr->playInfo.posHi += (pitch >> 16) + 1;
  } else {
    dsp_vptr->playInfo.posHi += (pitch >> 16);
  }
}

static void AddDpop(long* sum, s16 delta) {
  *sum += (int)delta;
  *sum = (*sum > 0x7fffff) ? 0x7fffff : (*sum < -0x7fffff ? -0x7fffff : *sum);
}

static void DoDepopFade(long* dspStart, s16* dspDelta, long* hostSum) {
  if (*hostSum <= -160) {
    *dspDelta = (*hostSum <= -3200) ? 0x14 : (s16)(-*hostSum / 160);
  } else if (*hostSum >= 160) {
    *dspDelta = (*hostSum >= 3200) ? -0x14 : (s16)(-*hostSum / 160);
  } else {
    *dspDelta = 0;
  }

  *dspStart = *hostSum;
  *hostSum += *dspDelta * 160;
}

static void HandleDepopVoice(DSPstudioinfo* stp, DSPvoice* dsp_vptr) {
  _PB* pb; // r31
  dsp_vptr->postBreak = 0;
  dsp_vptr->pb->state = 0;
  pb = dsp_vptr->pb;
  if ((pb->mixerCtrl & 0x0001) != 0) {
    AddDpop(&stp->hostDPopSum.l, pb->dpop.aL);
  }
  if ((pb->mixerCtrl & 0x0002) != 0) {
    AddDpop(&stp->hostDPopSum.r, pb->dpop.aR);
  }
  if ((pb->mixerCtrl & 0x0004) != 0) {
    AddDpop(&stp->hostDPopSum.s, pb->dpop.aS);
  }
  if ((pb->mixerCtrl & 0x0010) != 0) {
    AddDpop(&stp->hostDPopSum.lA, pb->dpop.aAuxAL);
  }
  if ((pb->mixerCtrl & 0x0020) != 0) {
    AddDpop(&stp->hostDPopSum.rA, pb->dpop.aAuxAR);
  }
  if ((pb->mixerCtrl & 0x0080) != 0) {
    AddDpop(&stp->hostDPopSum.sA, pb->dpop.aAuxAS);
  }
  if ((pb->mixerCtrl & 0x0200) != 0) {
    AddDpop(&stp->hostDPopSum.lB, pb->dpop.aAuxBL);
  }
  if ((pb->mixerCtrl & 0x0400) != 0) {
    AddDpop(&stp->hostDPopSum.rB, pb->dpop.aAuxBR);
  }
  if ((pb->mixerCtrl & 0x1000) != 0) {
    AddDpop(&stp->hostDPopSum.sB, pb->dpop.aAuxBS);
  }
}

static void SortVoices(DSPvoice** voices, long l, long r) {
  long i;        // r28
  long last;     // r29
  DSPvoice* tmp; // r27

  if (l >= r) {
    return;
  }

  tmp = voices[l];
  voices[l] = voices[(l + r) / 2];
  voices[(l + r) / 2] = tmp;
  last = l;
  i = l + 1;

  for (; i <= r; ++i) {
    if (voices[i]->prio < voices[l]->prio) {
      last += 1;
      tmp = voices[last];
      voices[last] = voices[i];
      voices[i] = tmp;
    }
  }

  tmp = voices[l];
  voices[l] = voices[last];
  voices[last] = tmp;
  SortVoices(voices, l, last - 1);
  SortVoices(voices, last + 1, r);
}

extern u16 dspCompressorTable[];

enum {
  DSP_LOAD_STUDIO = 0,
  DSP_MIX_INPUT = 1,
  DSP_SET_VOICE_LIST = 2,
  DSP_PROCESS_VOICES = 3,
  DSP_AUX_A = 4,
  DSP_AUX_B = 5,
  DSP_STORE_STUDIO = 6,
  DSP_MIX_MASTER = 9,
  DSP_LOAD_COMMANDS = 13,
  DSP_OUTPUT = 14,
  DSP_END = 15,
  DSP_AUX_B_DPL2 = 16,
  DSP_SURROUND = 17,
  DSP_COMPRESS = 18
};

/* The update stream addresses 16-bit words within a voice parameter block. */
enum {
  PB_STATE = 7,
  PB_VOLUME = 0x32,
  PB_DELTA = 0x33,
  PB_RATIO_HI = 0x53,
  PB_RATIO_LO = 0x54
};

/* The enable bits and the volume ramp bit are independent for each bus. */
#define SetMixerChannels(pb, delta, vol, channels, ramp)                   \
  do {                                                                     \
    if ((delta) != 0) {                                                    \
      (pb)->mixerCtrl |= (channels) | (ramp);                              \
    } else if ((vol) != 0) {                                               \
      (pb)->mixerCtrl |= (channels);                                       \
    } else {                                                               \
      (pb)->mixerCtrl &= ~(channels);                                      \
    }                                                                      \
  } while (0)

#define CheckMixerChannels(pb, active, channels, ramp)                     \
  do {                                                                     \
    if ((active) == 0) {                                                   \
      (pb)->mixerCtrl &= ~(channels);                                      \
    } else {                                                               \
      (pb)->mixerCtrl |= (ramp);                                           \
    }                                                                      \
  } while (0)

/* A seekable sample has one history record per 14-sample ADPCM frame. */
typedef struct {
  s16 yn2;
  s16 yn1;
  u8 ps;
} ADPCMblock;

#define DSP_CMD_ADDR(offset, addr)                                         \
  do {                                                                     \
    dspCmdPtr[offset] = (u32)(addr) >> 16;                                 \
    dspCmdPtr[(offset) + 1] = (u16)(addr);                                 \
  } while (0)

/* Each transfer holds 192 words, including a link to the next transfer.
 * The length in a link is filled in once that next transfer is complete. */
#define ReserveCommand(words)                                              \
  do {                                                                     \
    u16 size;                                                              \
    if (dspCmdPtr + (words) > dspCmdMaxPtr - 4) {                          \
      dspCmdPtr[0] = DSP_LOAD_COMMANDS;                                    \
      DSP_CMD_ADDR(1, dspCmdMaxPtr);                                       \
      size = ((u32)(dspCmdPtr + 4) - (u32)dspCmdCurBase + 3) & ~3;         \
      if (dspCmdLastLoad != NULL) {                                        \
        dspCmdLastLoad[3] = size;                                          \
        DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);                \
      } else {                                                             \
        dspCmdFirstSize = size;                                            \
      }                                                                    \
      dspCmdLastLoad = dspCmdPtr;                                          \
      dspCmdLastSize = size;                                               \
      dspCmdLastBase = dspCmdCurBase;                                      \
      dspCmdCurBase = dspCmdPtr = dspCmdMaxPtr;                            \
      dspCmdMaxPtr += 192;                                                 \
    }                                                                      \
  } while (0)

void salBuildCommandList(s16* dest, u32 delay) {
  /* Volume deltas in L, R, S order for main, aux A and aux B. */
  static const u16 pbOffsets[9] = {10, 12, 24, 14, 16, 26, 18, 20, 22};
  static DSPvoice* voices[64];
  DSPstudioinfo* other;
  u8 studio;
  DSPvoice* voice;
  DSPvoice* following;
  u8 st;
  DSPvoice* dsp_vptr;
  s32 i;
  u8 subframe;
  u32 end;
  u32 block;
  u32 current;
  u32 base;
  u32 cycles;
  u16* patch;
  u16 lastDelta;
  s32 oldDelta;
  _PB* pb;
  _PB* lastPB;
  u32 done;
  DSPstudioinfo* stp;
  u32 loop;
  DSPvoice* next;
  _SPB* spb;
  u32 numVoices;
  u32 j;
  u32 newVoice;
  u32 haveVoices;
  u8 auxFrame;
  u16 resetFlags[5];
  u16 start, delta;
  u8 master;
  u16 size;

  dspCmdLastLoad = NULL;
  dspCmdCurBase = dspCmdPtr = dspCmdList;
  dspCmdMaxPtr = dspCmdCurBase + 192;
  /* The delay is measured in microseconds since the audio DMA interrupt. */
  if (delay < 200) {
    cycles = 10430;
  } else {
    cycles = 10430 + (delay - 200) * (OS_BUS_CLOCK / 400 / 5000);
  }
  if (dspHRTFOn) {
    cycles += 45000;
  }
  if (dspCompressorOn) {
    cycles += 3000;
  }

  resetFlags[0] = 0;
  for (studio = 0; studio < salMaxStudioNum; ++studio) {
    stp = &dspStudio[studio];
    if (stp->state != 1) {
      continue;
    }

    for (dsp_vptr = stp->voiceRoot; dsp_vptr != NULL; dsp_vptr = next) {
      next = dsp_vptr->next;
      if (dsp_vptr->postBreak || (dsp_vptr->changed[0] & 0x20)) {
        HandleDepopVoice(stp, dsp_vptr);
        if (dsp_vptr->virtualSampleID != 0xFFFFFFFF) {
          salSynthSendMessage(dsp_vptr, 3);
        }
        if (dsp_vptr->state != 1 || dsp_vptr->startupBreak) {
          salDeactivateVoice(dsp_vptr);
          dsp_vptr->startupBreak = 0;
        }
      }
    }
    for (dsp_vptr = stp->alienVoiceRoot; dsp_vptr != NULL; dsp_vptr = dsp_vptr->nextAlien) {
      HandleDepopVoice(stp, dsp_vptr);
    }
    stp->alienVoiceRoot = NULL;

    ReserveCommand(3);
    dspCmdPtr[0] = DSP_LOAD_STUDIO;
    DSP_CMD_ADDR(1, stp->spb);
    dspCmdPtr += 3;
    cycles += 11362;
    for (i = 0; (u32)i < stp->numInputs; ++i) {
      ReserveCommand(6);
      dspCmdPtr[0] = DSP_MIX_INPUT;
      DSP_CMD_ADDR(1, dspStudio[stp->in[i].studio].main[salFrame ^ 1]);
      dspCmdPtr[3] = stp->in[i].vol;
      dspCmdPtr[4] = stp->in[i].volA;
      dspCmdPtr[5] = stp->in[i].volB;
      dspCmdPtr += 6;
      cycles += 10573;
    }

    lastPB = NULL;
    numVoices = 0;
    for (dsp_vptr = stp->voiceRoot; dsp_vptr != NULL; dsp_vptr = dsp_vptr->next) {
      voices[numVoices] = dsp_vptr;
      ++numVoices;
    }
    /* Mix higher priorities first while there is time left in the frame. */
    SortVoices(voices, 0, numVoices - 1);
    haveVoices = FALSE;
    for (i = numVoices; i > 0; --i) {
      dsp_vptr = voices[i - 1];
      if (dsp_vptr->state == 0) {
        continue;
      }

      pb = dsp_vptr->pb;
      resetFlags[1] = 0;
      resetFlags[2] = 0;
      resetFlags[3] = 0;
      resetFlags[4] = 0;
      if (dsp_vptr->state == 1) {
        dsp_vptr->virtualSampleID = 0xFFFFFFFF;
        dsp_vptr->pb->ve.currentDelta = 0x8000;
        if (adsrSetup(&dsp_vptr->adsr)) {
          salSynthSendMessage(dsp_vptr, 0);
          salDeactivateVoice(dsp_vptr);
          continue;
        }

        dsp_vptr->virtualSampleID = 0xFFFFFFFF;
        switch (dsp_vptr->smp_info.compType) {
        case 5:
        case 6:
          dsp_vptr->vSampleInfo.loopBufferLength = 0;
          dsp_vptr->virtualSampleID = salSynthSendMessage(dsp_vptr, 2);
          if (dsp_vptr->vSampleInfo.loopBufferLength == 0) {
            salSynthSendMessage(dsp_vptr, 1);
            salDeactivateVoice(dsp_vptr);
            continue;
          }
          break;
        }
        pb->src.currentAddressFrac = 0;
        for (j = 0; j < 4; ++j) {
          pb->src.last_samples[j] = 0;
        }
        if (dsp_vptr->flags & 0x80000000) {
          memset(dsp_vptr->itdBuffer, 0, 64);
          DCFlushRange(dsp_vptr->itdBuffer, 64);
          pb->itd.targetShiftL = dsp_vptr->itdShiftL;
          pb->itd.shiftL = dsp_vptr->itdShiftL;
          pb->itd.targetShiftR = dsp_vptr->itdShiftR;
          pb->itd.shiftR = dsp_vptr->itdShiftR;
          pb->itd.flag = 1;
        } else {
          pb->itd.flag = 0;
        }

        /* ADPCM addresses count nibbles. Each 16-nibble block holds a
         * two-nibble header and 14 samples. PCM addresses count samples. */
        switch (dsp_vptr->smp_info.compType) {
        case 0:
        case 4:
        case 5: {
          SNDADPCMinfo* info;
          pb->addr.format = 0;
          pb->adpcm.gain = 0;
          info = dsp_vptr->smp_info.extraData;
          pb->adpcm.yn2 = 0;
          pb->adpcm.yn1 = 0;
          pb->adpcm.pred_scale = info->initialPS;
          for (j = 0; j < 8; ++j) {
            pb->adpcm.a[j][0] = info->coefTab[j][0];
            pb->adpcm.a[j][1] = info->coefTab[j][1];
          }
          base = (u32)dsp_vptr->smp_info.addr * 2;
          current = base + 2;
          dsp_vptr->playInfo.posLo = 0;
          dsp_vptr->playInfo.posHi = 0;
          if (dsp_vptr->smp_info.compType == 4 || dsp_vptr->smp_info.compType == 5) {
            pb->loopType = 1;
          } else {
            pb->adpcmLoop.loop_yn2 = info->loopY0;
            pb->adpcmLoop.loop_yn1 = info->loopY1;
            pb->adpcmLoop.loop_pred_scale = info->loopPS;
            pb->loopType = 0;
          }
          break;
        }
        case 1: {
          SNDADPCMinfo* info;
          ADPCMblock* blocks;
          u32 frame;
          pb->addr.format = 0;
          pb->adpcm.gain = 0;
          frame = (dsp_vptr->smp_info.offset + 13) / 14;
          info = dsp_vptr->smp_info.extraData;
          blocks = (ADPCMblock*)(info + 1);
          pb->adpcm.yn2 = blocks[frame].yn2;
          pb->adpcm.yn1 = blocks[frame].yn1;
          pb->adpcm.pred_scale = blocks[frame].ps;
          pb->adpcmLoop.loop_yn2 = info->loopY0;
          pb->adpcmLoop.loop_yn1 = info->loopY1;
          pb->adpcmLoop.loop_pred_scale = info->loopPS;
          current = frame * 16 + 2;
          for (j = 0; j < 8; ++j) {
            pb->adpcm.a[j][0] = info->coefTab[j][0];
            pb->adpcm.a[j][1] = info->coefTab[j][1];
          }
          base = (u32)dsp_vptr->smp_info.addr * 2;
          current = base + current;
          dsp_vptr->playInfo.posHi = frame * 14;
          dsp_vptr->playInfo.posLo = 0;
          break;
        }
        case 3:
          pb->addr.format = 0x19;
          pb->adpcm.gain = 0x100;
          for (j = 0; j < 8; ++j) {
            pb->adpcm.a[j][0] = 0;
            pb->adpcm.a[j][1] = 0;
          }
          current = dsp_vptr->smp_info.offset;
          base = (u32)dsp_vptr->smp_info.addr;
          current += base;
          dsp_vptr->playInfo.posHi = dsp_vptr->smp_info.offset;
          dsp_vptr->playInfo.posLo = 0;
          break;
        case 2:
        case 6:
          pb->addr.format = 0xA;
          pb->adpcm.gain = 0x800;
          for (j = 0; j < 8; ++j) {
            pb->adpcm.a[j][0] = 0;
            pb->adpcm.a[j][1] = 0;
          }
          base = (u32)dsp_vptr->smp_info.addr >> 1;
          current = dsp_vptr->smp_info.offset + base;
          dsp_vptr->playInfo.posHi = dsp_vptr->smp_info.offset;
          dsp_vptr->playInfo.posLo = 0;
          if (dsp_vptr->smp_info.compType == 6) {
            pb->loopType = 1;
          }
          break;
        }

        pb->addr.currentAddressHi = current >> 16;
        pb->addr.currentAddressLo = (u16)current;
        dsp_vptr->currentAddr = current;
        /* The last sample address is inclusive. Streaming voices can wrap
         * into a second buffer before the host observes streamLoopCnt. */
        if (dsp_vptr->smp_info.loopLength != 0) {
          u32 loopAddr, endAddr, sample, offset;
          pb->addr.loopFlag = 1;
          switch (dsp_vptr->smp_info.compType) {
          case 0:
          case 1:
          case 4:
            offset = dsp_vptr->smp_info.loop;
            loopAddr = (offset - offset / 14 * 14) + (base + offset / 14 * 16 + 2);
            sample = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
            endAddr = sample + ((base + sample / 14 * 16 + 2) - sample / 14 * 14);
            break;
          case 5:
            loopAddr = (u32)dsp_vptr->vSampleInfo.loopBufferAddr * 2 + 2;
            sample = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength - 1;
            endAddr = sample + ((base + sample / 14 * 16 + 2) - sample / 14 * 14);
            dsp_vptr->vSampleInfo.inLoopBuffer = 0;
            break;
          case 6:
            loopAddr = (u32)dsp_vptr->vSampleInfo.loopBufferAddr >> 1;
            endAddr = dsp_vptr->smp_info.loop + dsp_vptr->smp_info.loopLength + base - 1;
            dsp_vptr->vSampleInfo.inLoopBuffer = 0;
            break;
          default:
            offset = base + dsp_vptr->smp_info.loop;
            loopAddr = offset;
            endAddr = dsp_vptr->smp_info.loopLength + offset - 1;
            break;
          }
          pb->addr.loopAddressHi = loopAddr >> 16;
          pb->addr.loopAddressLo = (u16)loopAddr;
          pb->addr.endAddressHi = endAddr >> 16;
          pb->addr.endAddressLo = (u16)endAddr;
          pb->streamLoopCnt = 0;
        } else {
          pb->addr.loopFlag = 0;
          switch (dsp_vptr->smp_info.compType) {
          case 0:
          case 1:
          case 4:
          case 5:
            block = (dsp_vptr->smp_info.length - 1) / 14;
            end = ((dsp_vptr->smp_info.length - 1) - block * 14) + (base + block * 16 + 2);
            loop = dspARAMZeroBuffer * 2 + 2;
            break;
          case 3:
            end = base + dsp_vptr->smp_info.length - 1;
            loop = dspARAMZeroBuffer;
            break;
          case 2:
          case 6:
            end = base + dsp_vptr->smp_info.length - 1;
            loop = dspARAMZeroBuffer >> 1;
            break;
          }
          pb->addr.loopAddressHi = loop >> 16;
          pb->addr.loopAddressLo = (u16)loop;
          pb->addr.endAddressHi = end >> 16;
          pb->addr.endAddressLo = (u16)end;
        }

        pb->srcSelect = dsp_vptr->srcTypeSelect;
        pb->coefSelect = dsp_vptr->srcCoefSelect;
        pb->lpf.enabled = dsp_vptr->filterMode != 0;
        if (dsp_vptr->filterMode) {
          pb->lpf.a0 = dsp_vptr->filterA;
          pb->lpf.b0 = dsp_vptr->filterB;
          pb->lpf.yn1 = 0;
        }

        subframe = dsp_vptr->singleOffset;
        pb->state = subframe == 0;
        pb->mix.vL = dsp_vptr->lastVolL = dsp_vptr->volL;
        pb->mix.vR = dsp_vptr->lastVolR = dsp_vptr->volR;
        pb->mix.vS = dsp_vptr->lastVolS = dsp_vptr->volS;
        pb->mix.vAuxAL = dsp_vptr->lastVolLa = dsp_vptr->volLa;
        pb->mix.vAuxAR = dsp_vptr->lastVolRa = dsp_vptr->volRa;
        pb->mix.vAuxAS = dsp_vptr->lastVolSa = dsp_vptr->volSa;
        pb->mixerCtrl = 0;
        if (pb->mix.vL | pb->mix.vR) {
          pb->mixerCtrl |= 0x3;
        }
        if (pb->mix.vAuxAL | pb->mix.vAuxAR) {
          pb->mixerCtrl |= 0x30;
        }
        if (pb->mix.vAuxAS) {
          pb->mixerCtrl |= 0x80;
        }
        pb->mix.vAuxBL = dsp_vptr->lastVolLb = dsp_vptr->volLb;
        pb->mix.vAuxBR = dsp_vptr->lastVolRb = dsp_vptr->volRb;
        pb->mix.vAuxBS = dsp_vptr->lastVolSb = dsp_vptr->volSb;
        pb->mix.vDeltaL = 0;
        pb->mix.vDeltaR = 0;
        pb->mix.vDeltaS = 0;
        pb->mix.vDeltaAuxAL = 0;
        pb->mix.vDeltaAuxAR = 0;
        pb->mix.vDeltaAuxAS = 0;
        pb->mix.vDeltaAuxBL = 0;
        pb->mix.vDeltaAuxBR = 0;
        pb->mix.vDeltaAuxBS = 0;
        if (stp->type == SND_STUDIO_TYPE_STD) {
          if (pb->mix.vAuxBL | pb->mix.vAuxBR) {
            pb->mixerCtrl |= 0x600;
          }
          if (pb->mix.vS) {
            pb->mixerCtrl |= 0x4;
          }
          if (pb->mix.vAuxAS) {
            pb->mixerCtrl |= 0x80;
          }
          if (pb->mix.vAuxBS) {
            pb->mixerCtrl |= 0x1000;
          }
        } else {
          pb->mixerCtrl |= 0x4000;
          if (pb->mix.vAuxBL | pb->mix.vAuxBR) {
            pb->mixerCtrl |= 0x600;
          }
          if (pb->mix.vAuxAS) {
            pb->mixerCtrl |= 0x80;
          }
        }
        newVoice = TRUE;
        dsp_vptr->state = 2;
      } else {
        if (dsp_vptr->smp_info.compType == 4 || dsp_vptr->smp_info.compType == 5) {
          pb->adpcmLoop.loop_pred_scale = dsp_vptr->streamLoopPS;
          if (dsp_vptr->smp_info.compType == 5 && !dsp_vptr->vSampleInfo.inLoopBuffer &&
              pb->streamLoopCnt != 0) {
            block = (dsp_vptr->vSampleInfo.loopBufferLength - 1) / 14;
            end = ((dsp_vptr->vSampleInfo.loopBufferLength - 1) - block * 14) +
                  ((u32)dsp_vptr->vSampleInfo.loopBufferAddr * 2 + block * 16 + 2);
            dsp_vptr->smp_info.addr = dsp_vptr->vSampleInfo.loopBufferAddr;
            pb->addr.endAddressHi = end >> 16;
            pb->addr.endAddressLo = (u16)end;
            dsp_vptr->vSampleInfo.inLoopBuffer = 1;
          }
        } else if (dsp_vptr->smp_info.compType == 6 && !dsp_vptr->vSampleInfo.inLoopBuffer &&
                   pb->streamLoopCnt != 0) {
          end = ((u32)dsp_vptr->vSampleInfo.loopBufferAddr >> 1) +
                (dsp_vptr->vSampleInfo.loopBufferLength - 1);
          dsp_vptr->smp_info.addr = dsp_vptr->vSampleInfo.loopBufferAddr;
          pb->addr.endAddressHi = end >> 16;
          pb->addr.endAddressLo = (u16)end;
          dsp_vptr->vSampleInfo.inLoopBuffer = 1;
        }

        if (!dsp_vptr->smp_info.loopLength &&
            dsp_vptr->playInfo.posHi >= dsp_vptr->smp_info.length) {
          salSynthSendMessage(dsp_vptr, 0);
          salDeactivateVoice(dsp_vptr);
          continue;
        }
        if ((dsp_vptr->changed[0] & 0x10) && adsrSetup(&dsp_vptr->adsr)) {
          salSynthSendMessage(dsp_vptr, 0);
          salDeactivateVoice(dsp_vptr);
          continue;
        }

        if (dsp_vptr->changed[0] & 1) {
          sal_setup_dspvol(&pb->mix.vDeltaL, &dsp_vptr->lastVolL, dsp_vptr->volL);
          sal_setup_dspvol(&pb->mix.vDeltaR, &dsp_vptr->lastVolR, dsp_vptr->volR);
          sal_setup_dspvol(&pb->mix.vDeltaS, &dsp_vptr->lastVolS, dsp_vptr->volS);
          SetMixerChannels(pb, pb->mix.vDeltaL | pb->mix.vDeltaR, pb->mix.vL | pb->mix.vR, 3, 8);
          if (stp->type == SND_STUDIO_TYPE_STD) {
            SetMixerChannels(pb, pb->mix.vDeltaS, pb->mix.vS, 4, 8);
          } else {
            pb->mixerCtrl &= ~4;
          }
        } else {
          if (pb->mixerCtrl & 3) {
            u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vL, &pb->mix.vDeltaL,
                &dsp_vptr->lastVolL, dsp_vptr->volL, resetFlags, 1);
            active |= salCheckVolErrorAndResetDelta(&pb->mix.vR, &pb->mix.vDeltaR,
                &dsp_vptr->lastVolR, dsp_vptr->volR, resetFlags, 2);
            CheckMixerChannels(pb, active | (pb->mix.vL | pb->mix.vR), 3, 8);
          } else {
            pb->mix.vDeltaL = 0;
            pb->mix.vDeltaR = 0;
          }
          if (pb->mixerCtrl & 4) {
            if (stp->type == SND_STUDIO_TYPE_STD) {
              u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vS, &pb->mix.vDeltaS,
                  &dsp_vptr->lastVolS, dsp_vptr->volS, resetFlags, 4);
              CheckMixerChannels(pb, pb->mix.vS | active, 4, 8);
            } else {
              pb->mixerCtrl &= ~4;
            }
          } else {
            pb->mix.vDeltaS = 0;
          }
        }

        if (dsp_vptr->changed[0] & 2) {
          sal_setup_dspvol(&pb->mix.vDeltaAuxAL, &dsp_vptr->lastVolLa, dsp_vptr->volLa);
          sal_setup_dspvol(&pb->mix.vDeltaAuxAR, &dsp_vptr->lastVolRa, dsp_vptr->volRa);
          sal_setup_dspvol(&pb->mix.vDeltaAuxAS, &dsp_vptr->lastVolSa, dsp_vptr->volSa);
          SetMixerChannels(pb, pb->mix.vDeltaAuxAL | pb->mix.vDeltaAuxAR,
                           pb->mix.vAuxAL | pb->mix.vAuxAR, 0x30, 0x40);
          SetMixerChannels(pb, pb->mix.vDeltaAuxAS, pb->mix.vAuxAS, 0x80, 0x100);
        } else {
          if (pb->mixerCtrl & 0x30) {
            u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vAuxAL, &pb->mix.vDeltaAuxAL,
                &dsp_vptr->lastVolLa, dsp_vptr->volLa, resetFlags, 8);
            active |= salCheckVolErrorAndResetDelta(&pb->mix.vAuxAR, &pb->mix.vDeltaAuxAR,
                &dsp_vptr->lastVolRa, dsp_vptr->volRa, resetFlags, 0x10);
            CheckMixerChannels(pb, active | (pb->mix.vAuxAL | pb->mix.vAuxAR), 0x30, 0x40);
          } else {
            pb->mix.vDeltaAuxAL = 0;
            pb->mix.vDeltaAuxAR = 0;
          }
          if (pb->mixerCtrl & 0x80) {
            u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vAuxAS, &pb->mix.vDeltaAuxAS,
                &dsp_vptr->lastVolSa, dsp_vptr->volSa, resetFlags, 0x20);
            CheckMixerChannels(pb, pb->mix.vAuxAS | active, 0x80, 0x100);
          } else {
            pb->mix.vDeltaAuxAS = 0;
          }
        }

        if (dsp_vptr->changed[0] & 4) {
          if (stp->type == SND_STUDIO_TYPE_STD) {
            sal_setup_dspvol(&pb->mix.vDeltaAuxBL, &dsp_vptr->lastVolLb, dsp_vptr->volLb);
            sal_setup_dspvol(&pb->mix.vDeltaAuxBR, &dsp_vptr->lastVolRb, dsp_vptr->volRb);
            sal_setup_dspvol(&pb->mix.vDeltaAuxBS, &dsp_vptr->lastVolSb, dsp_vptr->volSb);
            SetMixerChannels(pb, pb->mix.vDeltaAuxBL | pb->mix.vDeltaAuxBR,
                             pb->mix.vAuxBL | pb->mix.vAuxBR, 0x600, 0x800);
            SetMixerChannels(pb, pb->mix.vDeltaAuxBS, pb->mix.vAuxBS, 0x1000, 0x2000);
          } else {
            sal_setup_dspvol(&pb->mix.vDeltaAuxBL, &dsp_vptr->lastVolLb, dsp_vptr->volLb);
            sal_setup_dspvol(&pb->mix.vDeltaAuxBR, &dsp_vptr->lastVolRb, dsp_vptr->volRb);
            SetMixerChannels(pb, pb->mix.vDeltaAuxBL | pb->mix.vDeltaAuxBR,
                             pb->mix.vAuxBL | pb->mix.vAuxBR | pb->mix.vAuxAS |
                             pb->mix.vDeltaAuxAS, 0x4600, 0x800);
          }
        } else if (stp->type == SND_STUDIO_TYPE_STD) {
          if (pb->mixerCtrl & 0x600) {
            u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vAuxBL, &pb->mix.vDeltaAuxBL,
                &dsp_vptr->lastVolLb, dsp_vptr->volLb, resetFlags, 0x40);
            active |= salCheckVolErrorAndResetDelta(&pb->mix.vAuxBR, &pb->mix.vDeltaAuxBR,
                &dsp_vptr->lastVolRb, dsp_vptr->volRb, resetFlags, 0x80);
            CheckMixerChannels(pb, active | (pb->mix.vAuxBL | pb->mix.vAuxBR), 0x600, 0x800);
          } else {
            pb->mix.vDeltaAuxBL = 0;
            pb->mix.vDeltaAuxBR = 0;
          }
          if (pb->mixerCtrl & 0x1000) {
            u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vAuxBS, &pb->mix.vDeltaAuxBS,
                &dsp_vptr->lastVolSb, dsp_vptr->volSb, resetFlags, 0x100);
            CheckMixerChannels(pb, pb->mix.vAuxBS | active, 0x1000, 0x2000);
          } else {
            pb->mix.vDeltaAuxBS = 0;
          }
        } else {
          if (pb->mixerCtrl & 0x4600) {
            u32 active = salCheckVolErrorAndResetDelta(&pb->mix.vAuxBL, &pb->mix.vDeltaAuxBL,
                &dsp_vptr->lastVolLb, dsp_vptr->volLb, resetFlags, 0x40);
            active |= salCheckVolErrorAndResetDelta(&pb->mix.vAuxBR, &pb->mix.vDeltaAuxBR,
                &dsp_vptr->lastVolRb, dsp_vptr->volRb, resetFlags, 0x80);
            CheckMixerChannels(pb, active | (pb->mix.vAuxBL | pb->mix.vAuxBR), 0x4600, 0x800);
          } else {
            pb->mix.vDeltaAuxBL = 0;
            pb->mix.vDeltaAuxBR = 0;
            pb->mixerCtrl |= 0x4600;
          }
        }

        if (dsp_vptr->changed[0] & 0x200) {
          pb->itd.targetShiftL = dsp_vptr->itdShiftL;
          pb->itd.targetShiftR = dsp_vptr->itdShiftR;
        }
        if (dsp_vptr->changed[0] & 0x100) {
          pb->srcSelect = dsp_vptr->srcTypeSelect;
        }
        if (dsp_vptr->changed[0] & 0x80) {
          pb->coefSelect = dsp_vptr->srcCoefSelect;
        }
        if (dsp_vptr->changed[0] & 0x400) {
          pb->lpf.enabled = dsp_vptr->filterMode != 0;
          pb->lpf.yn1 = 0;
        }
        if ((dsp_vptr->changed[0] & 0x800) && dsp_vptr->filterMode) {
          pb->lpf.a0 = dsp_vptr->filterA;
          pb->lpf.b0 = dsp_vptr->filterB;
        }
        dsp_vptr->currentAddr = ((u32)pb->addr.currentAddressHi << 16) | pb->addr.currentAddressLo;
        subframe = 0;
        newVoice = FALSE;
      }

      /* The DSP applies pairs of parameter offsets and values between
       * successive 32-sample subframes. The first update goes straight to pb. */
      if (dsp_vptr->changed[subframe] & 0x40) {
        adsrRelease(&dsp_vptr->adsr);
      }
      if (dsp_vptr->changed[subframe] & 8) {
        pb->src.ratioHi = dsp_vptr->pitch[subframe] >> 16;
        pb->src.ratioLo = (u16)dsp_vptr->pitch[subframe];
        dsp_vptr->playInfo.pitch = dsp_vptr->pitch[subframe];
      }
      done = adsrHandle(&dsp_vptr->adsr, &pb->ve.currentVolume, &pb->ve.currentDelta);
      lastDelta = pb->ve.currentDelta;
      for (j = 0; j < 5; ++j) {
        pb->update.updNum[j] = 0;
      }
      patch = dsp_vptr->patchData;
      if (subframe != 0) {
        patch[0] = PB_STATE;
        patch[1] = 1;
        patch += 2;
        ++pb->update.updNum[subframe];
      }
      sal_update_hostplayinfo(dsp_vptr);
      for (subframe = (subframe + 1) & 0xff; subframe < 5; ++subframe) {
        if (done) {
          patch[0] = PB_STATE;
          patch[1] = 0;
          patch += 2;
          ++pb->update.updNum[subframe];
          salSynthSendMessage(dsp_vptr, 0);
          salDeactivateVoice(dsp_vptr);
          break;
        }

        if (resetFlags[subframe] != 0) {
          u8 channel;
          for (channel = 0; channel < 9; ++channel) {
            if ((1 << channel) & resetFlags[subframe]) {
              patch[0] = pbOffsets[channel];
              patch[1] = 0;
              patch += 2;
              ++pb->update.updNum[subframe];
            }
          }
        }

        if (dsp_vptr->changed[subframe] & 0x20) {
          adsrStartRelease(&dsp_vptr->adsr, 10);
          dsp_vptr->postBreak = 1;
        } else if (!dsp_vptr->postBreak) {
          if (dsp_vptr->changed[subframe] & 0x40) {
            adsrRelease(&dsp_vptr->adsr);
          }
          if (dsp_vptr->changed[subframe] & 8) {
            patch[0] = PB_RATIO_HI;
            patch[1] = dsp_vptr->pitch[subframe] >> 16;
            patch[2] = PB_RATIO_LO;
            patch[3] = (u16)dsp_vptr->pitch[subframe];
            patch += 4;
            pb->update.updNum[subframe] += 2;
            dsp_vptr->playInfo.pitch = dsp_vptr->pitch[subframe];
          }
        }

        oldDelta = dsp_vptr->adsr.currentDelta;
        done = adsrHandle(&dsp_vptr->adsr, &start, &delta);
        if (lastDelta == delta) {
          if (oldDelta != 0) {
            patch[0] = PB_VOLUME;
            patch[1] = start;
            patch += 2;
            ++pb->update.updNum[subframe];
          }
        } else {
          patch[0] = PB_VOLUME;
          patch[1] = start;
          patch[2] = PB_DELTA;
          patch[3] = delta;
          patch += 4;
          pb->update.updNum[subframe] += 2;
          lastDelta = delta;
        }
        sal_update_hostplayinfo(dsp_vptr);
      }
      if (done) {
        salSynthSendMessage(dsp_vptr, 0);
        salDeactivateVoice(dsp_vptr);
      }
      DCStoreRangeNoSync(dsp_vptr->patchData, (u32)patch - (u32)dsp_vptr->patchData);

      cycles += 1278;
      cycles += dspMixerCycles[pb->mixerCtrl & 0xF];
      cycles += dspMixerCycles[(pb->mixerCtrl >> 4) & 0x1F];
      cycles += dspMixerCycles[(pb->mixerCtrl >> 9) & 0x1F];
      if (pb->lpf.enabled == 1) {
        cycles += 553;
      }
      switch (pb->src.ratioHi) {
      case 0:
      case 1:
        cycles += dspSRCCycles[pb->src.ratioHi][pb->srcSelect];
        break;
      default:
        cycles += dspSRCCycles[2][pb->srcSelect];
        break;
      }
      for (j = 0; j < 5; ++j) {
        cycles += pb->update.updNum[j] * 4;
      }

      /* Over budget. Drop this voice, all lower priorities and any voices
       * in studios that have yet to be processed. */
      if (cycles > OS_BUS_CLOCK / 400) {
        if (!newVoice && !done) {
          HandleDepopVoice(stp, dsp_vptr);
        }
        salDeactivateVoice(dsp_vptr);
        salSynthSendMessage(dsp_vptr, 1);
        for (--i; i > 0; --i) {
          if (voices[i - 1]->state == 2) {
            HandleDepopVoice(stp, voices[i - 1]);
          }
          salDeactivateVoice(voices[i - 1]);
          salSynthSendMessage(voices[i - 1], 1);
        }
        for (st = studio + 1; st < salMaxStudioNum; ++st) {
          other = &dspStudio[st];
          if (other->state == 1) {
            for (voice = other->voiceRoot; voice != NULL; voice = following) {
              following = voice->next;
              if (voice->state == 2) {
                HandleDepopVoice(other, voice);
              }
              salDeactivateVoice(voice);
              salSynthSendMessage(voice, 1);
            }
          }
        }
        break;
      }

      /* Only the first parameter block needs a command. The rest form
       * a linked list that must be flushed after writing each link. */
      if (lastPB == NULL) {
        ReserveCommand(3);
        dspCmdPtr[0] = DSP_SET_VOICE_LIST;
        haveVoices = TRUE;
        DSP_CMD_ADDR(1, pb);
        dspCmdPtr += 3;
      } else {
        lastPB->nextHi = (u32)pb >> 16;
        haveVoices = TRUE;
        lastPB->nextLo = (u16)pb;
        DCFlushRangeNoSync(lastPB, sizeof(_PB));
      }
      lastPB = pb;
    }

    if (haveVoices) {
      ReserveCommand(1);
      *dspCmdPtr++ = DSP_PROCESS_VOICES;
    }
    if (lastPB != NULL) {
      lastPB->nextHi = 0;
      lastPB->nextLo = 0;
      DCFlushRangeNoSync(lastPB, sizeof(_PB));
    }

    auxFrame = (salAuxFrame + 1) % 3;
    if (stp->auxAHandler != NULL) {
      ReserveCommand(5);
      dspCmdPtr[0] = DSP_AUX_A;
      DSP_CMD_ADDR(1, stp->auxA[salAuxFrame]);
      DSP_CMD_ADDR(3, stp->auxA[auxFrame]);
      dspCmdPtr += 5;
    }
    if (stp->type == SND_STUDIO_TYPE_STD) {
      if (stp->auxBHandler != NULL) {
        ReserveCommand(5);
        dspCmdPtr[0] = DSP_AUX_B;
        DSP_CMD_ADDR(1, stp->auxB[salAuxFrame]);
        DSP_CMD_ADDR(3, stp->auxB[auxFrame]);
        dspCmdPtr += 5;
      }
    } else {
      ReserveCommand(5);
      dspCmdPtr[0] = DSP_AUX_B_DPL2;
      DSP_CMD_ADDR(1, stp->auxB[salFrame]);
      DSP_CMD_ADDR(3, stp->auxB[salFrame ^ 1]);
      dspCmdPtr += 5;
    }
    ReserveCommand(3);
    dspCmdPtr[0] = DSP_STORE_STUDIO;
    DSP_CMD_ADDR(1, stp->main[salFrame]);
    dspCmdPtr += 3;

    spb = stp->spb;
    DoDepopFade((s32*)&spb->dpopLHi, (s16*)&spb->dpopLDelta, &stp->hostDPopSum.l);
    DoDepopFade((s32*)&spb->dpopRHi, (s16*)&spb->dpopRDelta, &stp->hostDPopSum.r);
    DoDepopFade((s32*)&spb->dpopSHi, (s16*)&spb->dpopSDelta, &stp->hostDPopSum.s);
    DoDepopFade((s32*)&spb->dpopALHi, (s16*)&spb->dpopALDelta, &stp->hostDPopSum.lA);
    DoDepopFade((s32*)&spb->dpopARHi, (s16*)&spb->dpopARDelta, &stp->hostDPopSum.rA);
    DoDepopFade((s32*)&spb->dpopASHi, (s16*)&spb->dpopASDelta, &stp->hostDPopSum.sA);
    DoDepopFade((s32*)&spb->dpopBLHi, (s16*)&spb->dpopBLDelta, &stp->hostDPopSum.lB);
    DoDepopFade((s32*)&spb->dpopBRHi, (s16*)&spb->dpopBRDelta, &stp->hostDPopSum.rB);
    DoDepopFade((s32*)&spb->dpopBSHi, (s16*)&spb->dpopBSDelta, &stp->hostDPopSum.sB);
    DCFlushRangeNoSync(spb, sizeof(_SPB));
  }

  ReserveCommand(3);
  dspCmdPtr[0] = DSP_SURROUND;
  DSP_CMD_ADDR(1, dspSurround);
  dspCmdPtr += 3;
  for (master = 0; master < salMaxStudioNum; ++master) {
    stp = &dspStudio[master];
    if (stp->state == 1 && stp->isMaster) {
      ReserveCommand(3);
      dspCmdPtr[0] = DSP_MIX_MASTER;
      DSP_CMD_ADDR(1, stp->main[salFrame]);
      dspCmdPtr += 3;
    }
  }

  if (dspCompressorOn) {
    ReserveCommand(5);
    dspCmdPtr[0] = DSP_COMPRESS;
    dspCmdPtr[1] = 0x8000;
    dspCmdPtr[2] = 10;
    DSP_CMD_ADDR(3, dspCompressorTable);
    dspCmdPtr += 5;
  }
  ReserveCommand(5);
  dspCmdPtr[0] = DSP_OUTPUT;
  DSP_CMD_ADDR(1, dspSurround);
  DSP_CMD_ADDR(3, dest);
  dspCmdPtr += 5;
  *dspCmdPtr++ = DSP_END;

  size = ((u32)dspCmdPtr - (u32)dspCmdCurBase + 3) & ~3;
  if (dspCmdLastLoad != NULL) {
    dspCmdLastLoad[3] = size;
    DCStoreRangeNoSync(dspCmdLastBase, dspCmdLastSize);
  } else {
    dspCmdFirstSize = size;
  }
  DCStoreRangeNoSync(dspCmdCurBase, (u32)dspCmdPtr - (u32)dspCmdCurBase);
}

#undef DSP_CMD_ADDR
#undef ReserveCommand
#undef SetMixerChannels
#undef CheckMixerChannels

u32 salSynthSendMessage(DSPvoice* dsp_vptr, u32 mesg) {
  return salMessageCallback == NULL ? FALSE
                                    : salMessageCallback(mesg, dsp_vptr->mesgCallBackUserValue);
}

void salActivateVoice(DSPvoice* dsp_vptr, u8 studio) {
  if (dsp_vptr->state != 0) {
    salDeactivateVoice(dsp_vptr);
    dsp_vptr->changed[0] |= 0x20;
  }

  dsp_vptr->postBreak = 0;
  if ((dsp_vptr->next = dspStudio[studio].voiceRoot) != NULL) {
    dsp_vptr->next->prev = dsp_vptr;
  }

  dsp_vptr->prev = NULL;
  dspStudio[studio].voiceRoot = dsp_vptr;
  dsp_vptr->startupBreak = 0;
  dsp_vptr->state = 1;
  dsp_vptr->studio = studio;
}

void salDeactivateVoice(DSPvoice* dsp_vptr) {
  if (dsp_vptr->state == 0) {
    return;
  }

  if (dsp_vptr->prev != NULL) {
    dsp_vptr->prev->next = dsp_vptr->next;
  } else {
    dspStudio[dsp_vptr->studio].voiceRoot = dsp_vptr->next;
  }

  if (dsp_vptr->next != NULL) {
    dsp_vptr->next->prev = dsp_vptr->prev;
  }

  dsp_vptr->state = 0;
}

void salReconnectVoice(DSPvoice* dsp_vptr, u8 studio) {
  if (dsp_vptr->state != 0) {
    if (dsp_vptr->prev != NULL) {
      dsp_vptr->prev->next = dsp_vptr->next;
    } else {
      dspStudio[dsp_vptr->studio].voiceRoot = dsp_vptr->next;
    }

    if (dsp_vptr->next != NULL) {
      dsp_vptr->next->prev = dsp_vptr->prev;
    }

    if ((dsp_vptr->next = dspStudio[studio].voiceRoot) != NULL) {
      dsp_vptr->next->prev = dsp_vptr;
    }

    dsp_vptr->prev = NULL;
    dspStudio[studio].voiceRoot = dsp_vptr;
    if (dsp_vptr->state == 2) {
      dsp_vptr->nextAlien = dspStudio[dsp_vptr->studio].alienVoiceRoot;
      dspStudio[dsp_vptr->studio].alienVoiceRoot = dsp_vptr;
    }
  }

  dsp_vptr->studio = studio;
}

u32 salAddStudioInput(DSPstudioinfo* stp, SND_STUDIO_INPUT* desc) {
  if (stp->numInputs < 7) {
    stp->in[stp->numInputs].studio = desc->srcStudio;
    stp->in[stp->numInputs].vol = ((u16)desc->vol << 8) | ((u16)desc->vol << 1);
    stp->in[stp->numInputs].volA = ((u16)desc->volA << 8) | ((u16)desc->volA << 1);
    stp->in[stp->numInputs].volB = ((u16)desc->volB << 8) | ((u16)desc->volB << 1);
    stp->in[stp->numInputs].desc = desc;
    ++stp->numInputs;
    return 1;
  }

  return 0;
}

unsigned long salRemoveStudioInput(DSPstudioinfo* stp, SND_STUDIO_INPUT* desc) {
  long i; // r31

  for (i = 0; i < stp->numInputs; ++i) {
    if (stp->in[i].desc == desc) {
      for (; i <= stp->numInputs - 2; ++i) {
        stp->in[i] = stp->in[i + 1];
      }
      --stp->numInputs;
      return 1;
    }
  }

  return 0;
}

void salHandleAuxProcessing() {
  u8 st;             // r29
  long* work;        // r30
  DSPstudioinfo* sp; // r31
  SND_AUX_INFO info; // r1+0x8
  sp = &dspStudio[0];
  for (st = 0; st < salMaxStudioNum; ++st, ++sp) {

    if (sp->state != 1) {
      continue;
    }

    if (sp->auxAHandler != NULL) {
      work = sp->auxA[(salAuxFrame + 2) % 3];
      info.data.bufferUpdate.left = work;
      info.data.bufferUpdate.right = work + 0xa0;
      info.data.bufferUpdate.surround = work + 0x140;
      sp->auxAHandler(0, &info, sp->auxAUser);
      DCFlushRangeNoSync(work, 0x780);
    }

    if (sp->type == 0 && sp->auxBHandler != 0) {
      work = sp->auxB[(salAuxFrame + 2) % 3];
      info.data.bufferUpdate.left = work;
      info.data.bufferUpdate.right = work + 0xa0;
      info.data.bufferUpdate.surround = work + 0x140;
      sp->auxBHandler(0, &info, sp->auxBUser);
      DCFlushRangeNoSync(work, 0x780);
    }
  }
}