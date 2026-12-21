#ifndef __HEADER_REP_DATA_H_
#define __HEADER_REP_DATA_H_

#include <types.h>

// A weak first object keeps MWCC from pooling the following constants.
// Each unit needs a distinct name or the linker coalesces these tables.
#if defined(REP_HEADER_DATA) && defined(__MWERKS__)
__declspec(weak) const f32 REP_HEADER_DATA[] = {
#else
static const f32 repHeaderData[] = {
#endif
    1.f, 1.5707964f, 1.f, -1.f, 4.712389f, 3.1415927f, -1.f, 0.f, -1.f, 1.f,
    1.f, 1.5707964f, 1.f, -1.f, 4.712389f, 3.1415927f, -1.f, 0.f, -1.f, 1.f,
};

#endif // !__HEADER_REP_DATA_H_
