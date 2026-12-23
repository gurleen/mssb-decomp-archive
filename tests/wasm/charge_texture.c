// Give the isolated charge routine its actor, two slots and one queued task.
#include "../game/rep_1F58.c"

__typeof__(lbl_8036E548) lbl_8036E548;
__typeof__(lbl_3_common_bss_35154) lbl_3_common_bss_35154;
SceneGlobals lbl_80366158;
void* lbl_803CC1B8;
u8 lbl_803CBBC0;
static UnkActor1F58 actor;
static UnkTrailTask trail;

u8* texture(void) { return lbl_3_bss_9D40; }
UnkSlot* slots(void) { return lbl_3_data_17260; }
UnkTrailTask* task(void) { return &trail; }

void setup(int id, int slot, int timer, int flagged, int mode) {
    lbl_80366158._28 = mode == 1;
    lbl_8036E548._2C50[id] = mode == 2 ? NULL : &actor;
    lbl_3_data_17260[1 - slot].id = -1;
    lbl_3_data_17260[slot].id = mode == 3 ? -1 : id;
    lbl_3_data_17260[slot].timer = timer;
    lbl_3_data_17260[slot]._1C = -1.0f;
    lbl_3_common_bss_35154._477[slot] = flagged;
    lbl_3_data_174A0[0] = lbl_3_data_174A0[1] = NULL;
    actor._05C = NULL;
}

int flags(int slot) {
    return lbl_3_common_bss_35154._477[slot] | ((actor._05C == StadiumFxStarSwingTevHook) << 1);
}
