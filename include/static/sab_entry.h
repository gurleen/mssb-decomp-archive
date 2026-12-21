#ifndef __STATIC_SAB_ENTRY_H_
#define __STATIC_SAB_ENTRY_H_

#include "mssbTypes.h"
#include "static/static_8000BA3C.h"

#define SAB_ENTRY_COUNT 20

typedef struct SabEntry {
    /* 0x00 */ Mtx mtx;
    /* 0x30 */ void* data; // SAB file or offsets to the texture and SAB sections
    /* 0x34 */ TexFile* texture;
    /* 0x38 */ SabFile* file;
} SabEntry; // size: 0x3C

extern SabEntry lbl_803C4BE0[SAB_ENTRY_COUNT];

#endif // !__STATIC_SAB_ENTRY_H_
