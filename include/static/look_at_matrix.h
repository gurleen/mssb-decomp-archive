#ifndef __STATIC_LOOK_AT_MATRIX_H_
#define __STATIC_LOOK_AT_MATRIX_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

void makeLookAtMatrix(Mtx m, Vec* camPos, Vec* camUp, Vec* target);

#endif // !__STATIC_LOOK_AT_MATRIX_H_
