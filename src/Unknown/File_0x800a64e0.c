#include "Unknown/File_0x800a64e0.h"
#include "Dolphin/os.h"

#define LZSS_FLAG_SIZE 1
#define LZSS_BYTE_SIZE 8
#define LZSS_MINIMUM_REPETITION_SIZE 2

/*================================================================================*/

#define STRUCT_OFFSET(structName, memberField) \
    (size_t)(&((structName *)NULL)->memberField)

/*================================================================================*/

void SetReadParameters(AssetLoadInstructions *instructions, void *pCompressedData, void *pOutData, BOOL readInSegments)
{
    uint segmentSize;

    gDataDecompressorValues.RepetitionSize = instructions->compressionConstants >> 8;
    gDataDecompressorValues.LookBackSize = instructions->compressionConstants & 0xff;
    gDataDecompressorValues.CachedBytesToRead = gDataDecompressorValues.BytesToRead = instructions->originalDiskSize;

    if (!readInSegments)
    {
        segmentSize = ALIGN_NEXT(instructions->compressedSize, 32);
        gDataDecompressorValues.segmentCount = -1;
    }
    else
    {
        segmentSize = 0x20000;
        gDataDecompressorValues.segmentCount = 0;
    }

    // Set the top of the and bottom of the write to the same output
    gDataDecompressorValues.DataWriteBottom = pOutData;
    gDataDecompressorValues.DataWriteTop =  pOutData;
    gDataDecompressorValues.DataReadBottom = gDataDecompressorValues.CachedDataReadBottom = pCompressedData;

    gDataDecompressorValues.DataReadTop = (u8 *)pCompressedData + segmentSize;
    gDataDecompressorValues.error = 0;
    gDataDecompressorValues.ReadOffset = 0;
    gDataDecompressorValues.BitsInBuffer = 0;
    gDataDecompressorValues.bitBuffer = 0;
    gDataDecompressorValues.compressedFlag = instructions->compressionFlag;
    gDataDecompressorValues.ShouldWriteDataFlag = TRUE;
    OSResumeThread(&gDataDecompressorValues.t);
    return;
}

/*================================================================================*/

static u8 lbl_802E9F80[0x1000];

void StartThreadForReadingFromDisk(void)
{
    OSCreateThread(&gDataDecompressorValues.t, ReadDataFromDisk, NULL, lbl_802E9F80 + sizeof(lbl_802E9F80),
                   sizeof(lbl_802E9F80), 0x1f, OS_THREAD_ATTR_DETACH);
    OSResumeThread(&gDataDecompressorValues.t);
}

/*================================================================================*/

void *ReadDataFromDisk(void *unused)
{
    OSInitSemaphore(gDataDecompressorValues.s, 3);
    while (1)
    {
        gDataDecompressorValues.ShouldWriteDataFlag = FALSE;
        OSSuspendThread(&gDataDecompressorValues.t);

        switch (gDataDecompressorValues.compressedFlag - 1)
        {
        case 0:
            DecompressDiskData();
            break;
        }
    }
}

/*================================================================================*/

#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#endif
void DecompressDiskData(void)
{
    register DataVars *v;
    u32 lookBack;
    u8 *dst;
    u32 value;
    size_t word;
    register u32 repetition;
    u8 *top;

#ifdef __MWERKS__
    // The original forms both halves of the address in the saved register.
    asm {
        lis v, gDataDecompressorValues@ha
        addi v, v, gDataDecompressorValues@l
    }
#else
    v = &gDataDecompressorValues;
#endif
    while (TRUE)
    {
        if (ReadBits(LZSS_FLAG_SIZE))
        {
            value = ReadBits(LZSS_BYTE_SIZE);
            word = (size_t)v->DataWriteTop;
            v->DataWriteTop = (u8*)word + 1;
            *(u8*)word = value;
            v->BytesToRead--;
        }
        else
        {
            lookBack = ReadBits(v->LookBackSize) + 1;
            repetition = ReadBits(v->RepetitionSize) + LZSS_MINIMUM_REPETITION_SIZE;

            // r5 holds the byte count here and the source address in the copy loop.
            word = v->BytesToRead;
            v->BytesToRead = (int)word - repetition;
            top = v->DataWriteTop;
            dst = v->DataWriteBottom;
#ifdef __MWERKS__
            if ((v->BytesToRead < 0) | ((u32)top - lookBack < (u32)dst))
#else
            if (v->BytesToRead < 0 || lookBack > (u32)(top - dst))
#endif
                break;

            // Each byte can refer to one just written by this same run.
#ifdef __MWERKS__
            asm { mtctr repetition }
            dst = v->DataWriteTop;
            asm { loop: }
#else
            dst = v->DataWriteTop;
            do
            {
#endif
                word = (size_t)(dst - lookBack);
                *dst = *(u8*)word;
                dst++;
#ifdef __MWERKS__
            // MWCC drops the three dead writes but saves r27 through r31.
            asm {
                bdnz loop
                li r30, 0
                li r29, 0
                li r28, 0
            }
#else
            } while (--repetition);
#endif
            v->DataWriteTop = dst;
        }

        if (!v->BytesToRead)
            return;
    }

    v->error = 1;
}
#ifdef __MWERKS__
#pragma pop
#endif

/*================================================================================*/

u32 ReadBits(u32 bits)
{
    u32 bitsNeededToRead;
    int interrupts;
    u8 bitsForNextBuffer;
    u32 toReturn;

    if (gDataDecompressorValues.BitsInBuffer >= bits)
    {
        // we have enough bits in the buffer, just cycle them out
        gDataDecompressorValues.BitsInBuffer -= bits;
        // push out the top bits, and then move back to just hold the bottom bits, worse than a mask? maybe faster for cpu
        toReturn = gDataDecompressorValues.bitBuffer << (32 - bits) >> (32 - bits);
        gDataDecompressorValues.bitBuffer >>= bits;
    }
    else
    {
        // not enough bits, figure out how many we need
        bitsNeededToRead = bits - gDataDecompressorValues.BitsInBuffer;
        // the bits left in our buffer will be the top bits of our value
        toReturn = gDataDecompressorValues.bitBuffer << bitsNeededToRead;

        // make sure we have valid data?
        while (!gDataDecompressorValues.ReadOffset && !gDataDecompressorValues.segmentCount)
        {
            // nop
        }

        // Disc words are big-endian, with the low bits consumed first.
#ifdef __MWERKS__
        gDataDecompressorValues.bitBuffer = *(u32 *)&gDataDecompressorValues.DataReadBottom[gDataDecompressorValues.ReadOffset];
#else
        {
            const u8 *word = gDataDecompressorValues.DataReadBottom + gDataDecompressorValues.ReadOffset;
            gDataDecompressorValues.bitBuffer = ((u32)word[0] << 24) | ((u32)word[1] << 16) |
                                                ((u32)word[2] << 8) | word[3];
        }
#endif
        // how many bits our next buffer will hold after we remove the rest of the current data
        bitsForNextBuffer = 32 - bitsNeededToRead;
        // push out most of the new bits, and be left with bottom bits of the buffer
        // `or` it into the result
        toReturn |= (gDataDecompressorValues.bitBuffer << bitsForNextBuffer) >> bitsForNextBuffer;

        // update the bit variables
        gDataDecompressorValues.BitsInBuffer = bitsForNextBuffer;
        // cycle out the used bits
        gDataDecompressorValues.bitBuffer >>= bitsNeededToRead;
        // update the read offset
        gDataDecompressorValues.ReadOffset += sizeof(u32);

        // if we've read a full 32Kb
        if (gDataDecompressorValues.ReadOffset == 0x8000)
        {
            // update the read offset by moving the bottom pointer
            gDataDecompressorValues.ReadOffset = 0;
            gDataDecompressorValues.DataReadBottom += 0x8000;
            // If we've read too far, reset the pointer to the bottom of the array
            if (gDataDecompressorValues.DataReadBottom == gDataDecompressorValues.DataReadTop)
            {
                gDataDecompressorValues.DataReadBottom = gDataDecompressorValues.CachedDataReadBottom;
            }
            // signal a thread to update the cache of data to read
            interrupts = OSDisableInterrupts();
            gDataDecompressorValues.segmentCount--;
            OSSignalSemaphore(&gDataDecompressorValues.s[0]);
            OSRestoreInterrupts(interrupts);
        }
    }
    return toReturn;
}

/*================================================================================*/
