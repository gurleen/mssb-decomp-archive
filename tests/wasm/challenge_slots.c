// Build the model lists and timers with the WebAssembly compiler's struct layout.
#include "../challenge/rep_0610.c"

Unk8036E548 gModelSystem;
static Unk0060 model = { ._34 = { {0}, {0}, {0} } };
static Unk0060 destination = { ._34 = { {0} } };
static UnkList0610 lists[4];
static UnkNode0610 nodes[3][3];
static UnkNode0610* links[3][3];
static AnimSub timers[2];

UnkList0610* listAddress(int index) {
    return &lists[index];
}

AnimSub* timerAddress(int index) {
    return &timers[index];
}

void setup(int character, int hand, int mode, int first, int second, int masks, int cancel) {
    Unk8036E548Actor* actor = &gModelSystem._0C04[0];
    lbl_1_bss_30B8 = cancel;
    lbl_1_bss_5F73 = 0;
    lbl_1_bss_5F69 = hand;
    lbl_1_bss_68FC._40[0] = character;
    lbl_1_bss_6940[0]._44 = mode;
    lbl_1_bss_67B8[1] = first ? &timers[0] : NULL;
    lbl_1_bss_67B8[2] = second ? &timers[1] : NULL;
    gModelSystem._0060 = &destination;
    destination._34[0]._00 = &lists[3];
    lbl_1_bss_5F7C[0] = &model;
    actor->_25A = 0xFF;
    for (int i = 0; i < 120; i++) {
        actor->_162[i] = 0x1200 + 3 * i;
    }
    for (int i = 0; i < 3; i++) {
        model._34[i]._00 = &lists[i];
        lists[i]._06 = 3;
        lists[i]._18 = links[i];
        for (int j = 0; j < 3; j++) {
            links[i][j] = &nodes[i][j];
            nodes[i][j]._14 = masks & (1 << (3 * i + j)) ? actor : NULL;
        }
    }
}

int side(void) {
    return gModelSystem._0C04[0]._25A;
}

int cancelled(void) {
    return lbl_1_bss_30B8;
}
