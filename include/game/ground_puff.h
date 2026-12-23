#ifndef __GAME_GROUND_PUFF_H_
#define __GAME_GROUND_PUFF_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

struct Emitter4090;

void PlayGroundPuffSound(u8 fielder);
BOOL GroundPuffUpdate(struct Emitter4090* emitter);
void InitGroundPuffParticles(Vec* pos, struct Emitter4090* emitter, s32 n);
void SpawnGroundPuff(Vec* pos, u8 fielder);
bool IsPlayerNearGround(u8 player, f32 height);
void TrySpawnGroundPuff(u8 fielder);

#endif // !__GAME_GROUND_PUFF_H_
