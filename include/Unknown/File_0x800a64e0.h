#ifndef __UNKNOWN_FILE_0X800A64E0_H_
#define __UNKNOWN_FILE_0X800A64E0_H_

#include "types.h"
#include "Dolphin/os.h"

typedef struct AssetLoadInstructions {
    u32 compressionConstants;
    struct {
        u8 compressionFlag : 2;
        u8 unused : 2;
        u32 originalDiskSize : 28;
    };
    u32 diskLocation;
    u32 compressedSize;
} AssetLoadInstructions;

typedef struct DataVars {
    /* 0x000 */ OSThread t;
    /* 0x318 */ u8 _318[0x320 - 0x318];
    /* 0x320 */ OSSemaphore s[2];
    /* 0x338 */ int BytesToRead;
    /* 0x33C */ u32 CachedBytesToRead;
    /* 0x340 */ volatile int ReadOffset;
    /* 0x344 */ u32 bitBuffer;
    /* 0x348 */ u8* volatile DataWriteBottom;
    /* 0x34C */ u8* DataReadBottom;
    /* 0x350 */ u8* CachedDataReadBottom;
    /* 0x354 */ u8* DataReadTop;
    /* 0x358 */ u8* volatile DataWriteTop;
    /* 0x35C */ void* _35C;
    /* 0x360 */ volatile s8 segmentCount;
    /* 0x361 */ u8 BitsInBuffer;
    /* 0x362 */ u8 LookBackSize;
    /* 0x363 */ u8 RepetitionSize;
    /* 0x364 */ s8 error;
    /* 0x365 */ s8 compressedFlag;
    /* 0x366 */ u8 ShouldWriteDataFlag;
} DataVars;

extern DataVars gDataDecompressorValues;

void SetReadParameters(AssetLoadInstructions* instructions, void* compressed, void* out, BOOL readInSegments);
void StartThreadForReadingFromDisk(void);
void* ReadDataFromDisk(void* unused);
void DecompressDiskData(void);
u32 ReadBits(u32 bits);

#endif
