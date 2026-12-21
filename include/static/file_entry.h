#ifndef __STATIC_FILE_ENTRY_H_
#define __STATIC_FILE_ENTRY_H_

#include "types.h"

typedef struct FileEntry {
    /* 0x00 */ char* path;
    /* 0x04 */ u32 size;
    /* 0x08 */ u32 offset;
    /* 0x0C */ u32 storedSize;
} FileEntry; // size: 0x10

s32 ConvertPathToEntryNum(FileEntry* file);

#endif // !__STATIC_FILE_ENTRY_H_
