#ifndef __GAME_STADIUM_VISIBILITY_H_
#define __GAME_STADIUM_VISIBILITY_H_

#include "Dolphin/mtx.h"

#ifdef __MWERKS__
// Keep MWCC from combining the first two depth stores with the other corners.
static inline volatile Vec* stadiumDepthCorners(Vec* corners) {
    return (volatile Vec*)(size_t)corners;
}
#else
static inline Vec* stadiumDepthCorners(Vec* corners) {
    return corners;
}
#endif

#endif // !__GAME_STADIUM_VISIBILITY_H_
