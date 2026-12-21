#include "Dolphin/gx.h"
#include "charPipeline/texPalette.h"

// .text:0x80091450 size:0x10
TEXDescriptorPtr TEXGet(TEXPalettePtr pal, u32 id) {
    return &pal->descriptorArray[id];
}
