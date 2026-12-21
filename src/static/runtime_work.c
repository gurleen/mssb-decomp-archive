#include "static/mcard.h"
#include "static/static_800ACF14.h"
#include "static/movie_stream.h"
#include "static/static_800B0A14.h"
#include "static/sprt.h"
#include "C3/frustum.h"
#include "C3/DisplayObject.h"

// MWCC places globals in reverse order. The three MWCC-only reservations
// reproduce the extra space MWLD gave the first symbol in each group.
// See docs/common_bss.md.
void* lbl_803CB724[4];
SKAccBufferSet lbl_803CB6FC;

GXTexObj lbl_803CB5FC[GX_MAX_TEXMAP];
DOTlutTable lbl_803CB49C;
Frustum lbl_803CB1FC[4];
SprtVtx lbl_803C8A24[510];
QueueTask lbl_803C7A24[64];

MovieBuffer lbl_803C7A00;
MovieRing lbl_803C79D4;
ARQRequest lbl_803C7994[2];
MovieReadQueue lbl_803C78C4;
GXTexObj lbl_803C78A4;

GameHeap lbl_803C7898;
McardState lbl_803C7838;
