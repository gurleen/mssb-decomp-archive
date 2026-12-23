#include "static/scene.h"
#include "static/sprite_buffer.h"
#include "static/text_state.h"

// MWCC emits .bss in reverse declaration order.
TextState gText;
u16 lbl_80366218[0x480];
SpriteBuffer gSpriteQuad;
SceneGlobals gSystem;
