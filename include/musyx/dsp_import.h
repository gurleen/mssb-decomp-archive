#ifndef _MUSYX_DSP_IMPORT
#define _MUSYX_DSP_IMPORT

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

extern char dspSlave[0x1EC0];
extern u16 dspSlaveLength;

#ifdef __cplusplus
}
#endif

#endif // _MUSYX_DSP_IMPORT