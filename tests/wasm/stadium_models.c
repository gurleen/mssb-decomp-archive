// Provide storage for the stadium loader and the callbacks it installs.
#include "../game/sta_c5.c"

__typeof__(lbl_8036E548) lbl_8036E548;
__typeof__(g_d_GameSettings) g_d_GameSettings;
__typeof__(g_Ball) g_Ball;
__typeof__(g_Fielders) g_Fielders;
__typeof__(g_FieldingLogic) g_FieldingLogic;
__typeof__(g_GameLogic) g_GameLogic;
__typeof__(gameInitOptions) gameInitOptions;
__typeof__(lbl_3_common_bss_350E4) lbl_3_common_bss_350E4;
__typeof__(lbl_3_data_81DC) lbl_3_data_81DC;
__typeof__(lbl_3_data_8404) lbl_3_data_8404;
__typeof__(lbl_3_data_84B8) lbl_3_data_84B8;
__typeof__(lbl_803C5090) lbl_803C5090;
__typeof__(lbl_803CBBC0) lbl_803CBBC0;

_Static_assert(sizeof(StaC5Draw) == 0xE8, "draw stride");
_Static_assert(sizeof(StaC5Model) == 0x90, "model stride");

static void* files[54];
static u8 counters[10];

void** setup(int mode, int pitchers, int balls, int obstacles) {
    int i;

    g_d_GameSettings.GameModeSelected = mode;
    lbl_3_bss_B218 = lbl_3_bss_B219 = lbl_3_bss_B21A = 0;
    lbl_3_bss_B21B = lbl_3_bss_B21C = lbl_3_bss_B21D = 0;
    lbl_3_bss_B21E = lbl_3_bss_B21F = lbl_3_bss_B220 = 0;
    lbl_3_common_bss_350E4._64 = 0;
    for (i = 0; i < 6; i++) {
        lbl_3_data_1B8FC[i].type = i < pitchers ? 0 : 6;
        lbl_3_data_1B884[i].type = i < balls ? 1 : 6;
        lbl_3_data_1B9A4[i].type = i < obstacles ? 2 : 6;
        lbl_3_data_1B9A4[i]._12 = 1;
    }
    // The loaders record these file handles without dereferencing them.
    for (i = 0; i < 54; i++) {
        files[i] = (void*)(0x100000 + i * 32);
    }
    return files;
}

u8* result(void) {
    counters[0] = lbl_3_bss_B218;
    counters[1] = lbl_3_bss_B219;
    counters[2] = lbl_3_bss_B21A;
    counters[3] = lbl_3_bss_B21B;
    counters[4] = lbl_3_bss_B21C;
    counters[5] = lbl_3_bss_B21D;
    counters[6] = lbl_3_bss_B21E;
    counters[7] = lbl_3_bss_B21F;
    counters[8] = lbl_3_bss_B220;
    counters[9] = lbl_3_common_bss_350E4._6D;
    return counters;
}
