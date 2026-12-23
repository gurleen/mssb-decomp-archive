// Give the isolated charge routine its actor, two slots and one queued task.
#include "../game/star_swing_fx.c"

__typeof__(gModelSystem) gModelSystem;
__typeof__(gStadiumFx) gStadiumFx;
SceneGlobals gSystem;
void* gCurrentTask;
u8 gFrameBufferIndex;
static ModelActor actor;
static StarSwingDrawWork trail;

u8* texture(void) { return lbl_3_bss_9D40; }
StarSwingSlot* slots(void) { return lbl_3_data_17260; }
StarSwingDrawWork* task(void) { return &trail; }

void setup(int id, int slot, int timer, int flagged, int mode) {
    gSystem._28 = mode == 1;
    gModelSystem.actors[id] = mode == 2 ? NULL : &actor;
    lbl_3_data_17260[1 - slot].id = -1;
    lbl_3_data_17260[slot].id = mode == 3 ? -1 : id;
    lbl_3_data_17260[slot].timer = timer;
    lbl_3_data_17260[slot]._1C = -1.0f;
    gStadiumFx._477[slot] = flagged;
    lbl_3_data_174A0[0] = lbl_3_data_174A0[1] = NULL;
    actor._5C = NULL;
}

int flags(int slot) {
    return gStadiumFx._477[slot] | ((actor._5C == StadiumFxStarSwingTevHook) << 1);
}
