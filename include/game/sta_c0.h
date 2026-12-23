#ifndef __GAME_sta_c0_H_
#define __GAME_sta_c0_H_

#include "mssbTypes.h"

struct StaC0Obj;

void StaC0AmbientSoundUpdate(void);
void StaC0CrowdUpdate(void);
void StaC0LiveAnimUpdate(struct StaC0Obj* obj);
void StaC0PlayAnimUpdate(struct StaC0Obj* obj);
void StaC0WarpTevSetup(void);
void StaC0ScrollTextureUpdate(struct StaC0Obj* obj);
void StaC0BuildWarpTexture(void);
void StaC0Setup(void** files);

#endif // !__GAME_sta_c0_H_
