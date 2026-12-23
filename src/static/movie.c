#include "static/movie.h"
#include "static/movie_stream.h"
#include "static/dvd_work.h"
#include "static/graphic.h"
#include "HVQM4/hvqm4dec.h"
#include "Dolphin/ai.h"
#include "Dolphin/ar.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/mtx.h"
#include "static/dvdsys.h"
#include "static/static_800ACF14.h"
#include "string.h"

typedef struct MovieFrame {
    /* 0x0 */ u8* buf;
    /* 0x4 */ u32 number;
    /* 0x8 */ u8 state;
} MovieFrame; // size: 0xC

typedef struct MovieBlockHeader {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u32 _04;
    /* 0x08 */ u32 videoRecords;
    /* 0x0C */ u32 audioRecords;
    /* 0x10 */ u32 _10;
} MovieBlockHeader;

typedef struct MovieRecordHeader {
    /* 0x00 */ u16 kind;
    /* 0x02 */ u16 type;
    /* 0x04 */ u32 size;
} MovieRecordHeader;

typedef struct MoviePlayer {
    /* 0x000 */ u8 _000[0x18];
    /* 0x018 */ u32 blockCount;
    /* 0x01C */ u32 frameCount;
    /* 0x020 */ u32 _020;
    /* 0x024 */ u32 frameDuration;
    /* 0x028 */ u32 videoBufferSize;
    /* 0x02C */ u8 _02C[0x30 - 0x2C];
    /* 0x030 */ u32 audioBufferSize;
    /* 0x034 */ u8 videoHeader[8];
    /* 0x03C */ u8 channels;
    /* 0x03D */ u8 _03D[3];
    /* 0x040 */ u32 sampleRate;
    /* 0x044 */ u8 _044[0x60 - 0x44];
    /* 0x060 */ MovieBlockHeader block;
    /* 0x074 */ u8 _074[0x80 - 0x74];
    /* 0x080 */ MovieRecordHeader record;
    /* 0x088 */ u8 _088[0xA0 - 0x88];
    /* 0x0A0 */ VideoInfo video;
    /* 0x0AC */ u8 _0AC[0xC0 - 0xAC];
    /* 0x0C0 */ HVQM4AudioChannel audio[2];
    /* 0x0F0 */ AssetLoadInstructions* header;
    /* 0x0F4 */ MovieFrame frames[6];
    /* 0x13C */ MovieFrame* queue[6];
    /* 0x154 */ u8* audioStart;
    /* 0x158 */ u8* audioRead;
    /* 0x15C */ u8* audioEnd;
    /* 0x160 */ u8* audioWrite;
    /* 0x164 */ u8* videoData;
    /* 0x168 */ u8* audioData;
    /* 0x16C */ u8* textures[2];
    /* 0x174 */ s32 textureIndex;
    /* 0x178 */ u32 blockIndex;
    /* 0x17C */ u32 firstFrame;
    /* 0x180 */ u32 currentFrame;
    /* 0x184 */ u32 decodedFrames;
    /* 0x188 */ u32 decodeTime;
    /* 0x18C */ u32 videoRecords;
    /* 0x190 */ u32 audioRecords;
    /* 0x198 */ OSTime pausedTime;
    /* 0x1A0 */ OSTime startTime;
    /* 0x1A8 */ u64 audioBytes;
    /* 0x1B0 */ u16 dispWidth;
    /* 0x1B2 */ u16 dispHeight;
    /* 0x1B4 */ s16 dispY;
    /* 0x1B6 */ s16 dispX;
    /* 0x1B8 */ u8 format;
    /* 0x1B9 */ u8 playMode;
    /* 0x1BA */ u8 flags;
    /* 0x1BB */ u8 dspRate;
    /* 0x1BC */ u8 decoding;
} MoviePlayer;

const char lbl_800E7B50[] = "YUV->RGB Conv SrcAddr is NULL!!\n";
const char lbl_800E7B74[] = "YUV->RGB Conv DstAddr is NULL!!\n";
const char lbl_800E7B98[] = "sNp_MovDecodeThread()::ERR!! broken file.\n";
const char lbl_800E7BC4[] = "sNp_MovStreamThread()::ERR!! broken file.\n";
const char lbl_800E7BF0[] = "HVQM4 1.3";
const char lbl_800E7BFC[] = "sNp_MovStreamThread()::ERR!! Invalid version.\n";
const char lbl_800E7C2C[] = "sNp_MovStreamThread()::ERR!! Invalid audio samples per second \n";
const char lbl_800E7C6C[] = "sNp_MovStreamThread()::ERR!! failed to allocate the working buffer\n";

typedef struct MovieDrawEntry {
    u32 next;
    void (*draw)(void);
} MovieDrawEntry;

typedef struct MovieColorTable {
    s16 y[256];
    s16 redV[256];
    s16 greenV[256];
    s16 greenU[256];
    s16 blueU[256];
    u8 clamp[1536];
} MovieColorTable;

extern GXTexObj lbl_803C78A4;

u16 lbl_801101C0[128] = {
    0, 2, 8, 18, 32, 50, 73, 99, 130, 164, 203, 245,
    292, 343, 398, 457, 520, 587, 658, 733, 812, 895, 983, 1074,
    1170, 1269, 1373, 1481, 1592, 1708, 1828, 1952, 2080, 2212, 2348, 2488,
    2632, 2781, 2933, 3090, 3250, 3415, 3583, 3756, 3933, 4114, 4298, 4487,
    4680, 4877, 5079, 5284, 5493, 5706, 5924, 6145, 6371, 6600, 6834, 7072,
    7313, 7559, 7809, 8063, 8321, 8583, 8849, 9119, 9394, 9672, 9954, 10241,
    10531, 10826, 11125, 11427, 11734, 12045, 12360, 12679, 13002, 13329, 13660, 13995,
    14335, 14678, 15025, 15377, 15732, 16092, 16456, 16823, 17195, 17571, 17951, 18335,
    18723, 19115, 19511, 19911, 20316, 20724, 21136, 21553, 21974, 22398, 22827, 23260,
    23696, 24137, 24582, 25031, 25484, 25941, 26402, 26868, 27337, 27810, 28288, 28769,
    29255, 29744, 30238, 30736, 31238, 31744, 32254, 32768,
};

// YUV conversion uses quarter units. The clipping table removes the luma
// bias and rounds to the nearest 8-bit component.
MovieColorTable lbl_801102C0 = {
    {
        182, 186, 191, 195, 200, 205, 209, 214, 219, 223, 228, 233, 237, 242, 247, 251,
        256, 261, 265, 270, 275, 279, 284, 289, 293, 298, 303, 307, 312, 317, 321, 326,
        330, 335, 340, 344, 349, 354, 358, 363, 368, 372, 377, 382, 386, 391, 396, 400,
        405, 410, 414, 419, 424, 428, 433, 438, 442, 447, 452, 456, 461, 466, 470, 475,
        479, 484, 489, 493, 498, 503, 507, 512, 517, 521, 526, 531, 535, 540, 545, 549,
        554, 559, 563, 568, 573, 577, 582, 587, 591, 596, 601, 605, 610, 615, 619, 624,
        628, 633, 638, 642, 647, 652, 656, 661, 666, 670, 675, 680, 684, 689, 694, 698,
        703, 708, 712, 717, 722, 726, 731, 736, 740, 745, 750, 754, 759, 764, 768, 773,
        777, 782, 787, 791, 796, 801, 805, 810, 815, 819, 824, 829, 833, 838, 843, 847,
        852, 857, 861, 866, 871, 875, 880, 885, 889, 894, 899, 903, 908, 912, 917, 922,
        926, 931, 936, 940, 945, 950, 954, 959, 964, 968, 973, 978, 982, 987, 992, 996,
        1001, 1006, 1010, 1015, 1020, 1024, 1029, 1034, 1038, 1043, 1048, 1052, 1057, 1061, 1066, 1071,
        1075, 1080, 1085, 1089, 1094, 1099, 1103, 1108, 1113, 1117, 1122, 1127, 1131, 1136, 1141, 1145,
        1150, 1155, 1159, 1164, 1169, 1173, 1178, 1183, 1187, 1192, 1197, 1201, 1206, 1210, 1215, 1220,
        1224, 1229, 1234, 1238, 1243, 1248, 1252, 1257, 1262, 1266, 1271, 1276, 1280, 1285, 1290, 1294,
        1299, 1304, 1308, 1313, 1318, 1322, 1327, 1332, 1336, 1341, 1346, 1350, 1355, 1359, 1364, 1369,
    },
    {
        -817, -811, -804, -798, -792, -785, -779, -772, -766, -760, -753, -747, -741, -734, -728, -721,
        -715, -709, -702, -696, -689, -683, -677, -670, -664, -658, -651, -645, -638, -632, -626, -619,
        -613, -606, -600, -594, -587, -581, -575, -568, -562, -555, -549, -543, -536, -530, -523, -517,
        -511, -504, -498, -492, -485, -479, -472, -466, -460, -453, -447, -440, -434, -428, -421, -415,
        -409, -402, -396, -389, -383, -377, -370, -364, -358, -351, -345, -338, -332, -326, -319, -313,
        -306, -300, -294, -287, -281, -275, -268, -262, -255, -249, -243, -236, -230, -223, -217, -211,
        -204, -198, -192, -185, -179, -172, -166, -160, -153, -147, -140, -134, -128, -121, -115, -109,
        -102, -96, -89, -83, -77, -70, -64, -57, -51, -45, -38, -32, -26, -19, -13, -6,
        0, 6, 13, 19, 26, 32, 38, 45, 51, 57, 64, 70, 77, 83, 89, 96,
        102, 109, 115, 121, 128, 134, 140, 147, 153, 160, 166, 172, 179, 185, 192, 198,
        204, 211, 217, 223, 230, 236, 243, 249, 255, 262, 268, 275, 281, 287, 294, 300,
        306, 313, 319, 326, 332, 338, 345, 351, 358, 364, 370, 377, 383, 389, 396, 402,
        409, 415, 421, 428, 434, 440, 447, 453, 460, 466, 472, 479, 485, 492, 498, 504,
        511, 517, 523, 530, 536, 543, 549, 555, 562, 568, 575, 581, 587, 594, 600, 606,
        613, 619, 626, 632, 638, 645, 651, 658, 664, 670, 677, 683, 689, 696, 702, 709,
        715, 721, 728, 734, 741, 747, 753, 760, 766, 772, 779, 785, 792, 798, 804, 811,
    },
    {
        416, 413, 410, 407, 403, 400, 397, 393, 390, 387, 384, 380, 377, 374, 371, 367,
        364, 361, 358, 354, 351, 348, 345, 341, 338, 335, 332, 328, 325, 322, 319, 315,
        312, 309, 306, 302, 299, 296, 293, 289, 286, 283, 280, 276, 273, 270, 267, 263,
        260, 257, 254, 250, 247, 244, 241, 237, 234, 231, 228, 224, 221, 218, 215, 211,
        208, 205, 202, 198, 195, 192, 189, 185, 182, 179, 176, 172, 169, 166, 163, 159,
        156, 153, 150, 146, 143, 140, 137, 133, 130, 127, 124, 120, 117, 114, 111, 107,
        104, 101, 98, 94, 91, 88, 85, 81, 78, 75, 72, 68, 65, 62, 59, 55,
        52, 49, 46, 42, 39, 36, 33, 29, 26, 23, 20, 16, 13, 10, 7, 3,
        0, -3, -7, -10, -13, -16, -20, -23, -26, -29, -33, -36, -39, -42, -46, -49,
        -52, -55, -59, -62, -65, -68, -72, -75, -78, -81, -85, -88, -91, -94, -98, -101,
        -104, -107, -111, -114, -117, -120, -124, -127, -130, -133, -137, -140, -143, -146, -150, -153,
        -156, -159, -163, -166, -169, -172, -176, -179, -182, -185, -189, -192, -195, -198, -202, -205,
        -208, -211, -215, -218, -221, -224, -228, -231, -234, -237, -241, -244, -247, -250, -254, -257,
        -260, -263, -267, -270, -273, -276, -280, -283, -286, -289, -293, -296, -299, -302, -306, -309,
        -312, -315, -319, -322, -325, -328, -332, -335, -338, -341, -345, -348, -351, -354, -358, -361,
        -364, -367, -371, -374, -377, -380, -384, -387, -390, -393, -397, -400, -403, -407, -410, -413,
    },
    {
        200, 199, 197, 196, 194, 192, 191, 189, 188, 186, 185, 183, 181, 180, 178, 177,
        175, 174, 172, 170, 169, 167, 166, 164, 163, 161, 160, 158, 156, 155, 153, 152,
        150, 149, 147, 145, 144, 142, 141, 139, 138, 136, 135, 133, 131, 130, 128, 127,
        125, 124, 122, 120, 119, 117, 116, 114, 113, 111, 109, 108, 106, 105, 103, 102,
        100, 99, 97, 95, 94, 92, 91, 89, 88, 86, 84, 83, 81, 80, 78, 77,
        75, 74, 72, 70, 69, 67, 66, 64, 63, 61, 59, 58, 56, 55, 53, 52,
        50, 48, 47, 45, 44, 42, 41, 39, 38, 36, 34, 33, 31, 30, 28, 27,
        25, 23, 22, 20, 19, 17, 16, 14, 13, 11, 9, 8, 6, 5, 3, 2,
        0, -2, -3, -5, -6, -8, -9, -11, -13, -14, -16, -17, -19, -20, -22, -23,
        -25, -27, -28, -30, -31, -33, -34, -36, -38, -39, -41, -42, -44, -45, -47, -48,
        -50, -52, -53, -55, -56, -58, -59, -61, -63, -64, -66, -67, -69, -70, -72, -74,
        -75, -77, -78, -80, -81, -83, -84, -86, -88, -89, -91, -92, -94, -95, -97, -99,
        -100, -102, -103, -105, -106, -108, -109, -111, -113, -114, -116, -117, -119, -120, -122, -124,
        -125, -127, -128, -130, -131, -133, -135, -136, -138, -139, -141, -142, -144, -145, -147, -149,
        -150, -152, -153, -155, -156, -158, -160, -161, -163, -164, -166, -167, -169, -170, -172, -174,
        -175, -177, -178, -180, -181, -183, -185, -186, -188, -189, -191, -192, -194, -196, -197, -199,
    },
    {
        -1033, -1025, -1017, -1009, -1001, -993, -985, -977, -969, -961, -952, -944, -936, -928, -920, -912,
        -904, -896, -888, -880, -872, -864, -856, -848, -839, -831, -823, -815, -807, -799, -791, -783,
        -775, -767, -759, -751, -743, -735, -726, -718, -710, -702, -694, -686, -678, -670, -662, -654,
        -646, -638, -630, -622, -613, -605, -597, -589, -581, -573, -565, -557, -549, -541, -533, -525,
        -517, -509, -500, -492, -484, -476, -468, -460, -452, -444, -436, -428, -420, -412, -404, -396,
        -387, -379, -371, -363, -355, -347, -339, -331, -323, -315, -307, -299, -291, -283, -274, -266,
        -258, -250, -242, -234, -226, -218, -210, -202, -194, -186, -178, -170, -161, -153, -145, -137,
        -129, -121, -113, -105, -97, -89, -81, -73, -65, -57, -48, -40, -32, -24, -16, -8,
        0, 8, 16, 24, 32, 40, 48, 57, 65, 73, 81, 89, 97, 105, 113, 121,
        129, 137, 145, 153, 161, 170, 178, 186, 194, 202, 210, 218, 226, 234, 242, 250,
        258, 266, 274, 283, 291, 299, 307, 315, 323, 331, 339, 347, 355, 363, 371, 379,
        387, 396, 404, 412, 420, 428, 436, 444, 452, 460, 468, 476, 484, 492, 500, 509,
        517, 525, 533, 541, 549, 557, 565, 573, 581, 589, 597, 605, 613, 622, 630, 638,
        646, 654, 662, 670, 678, 686, 694, 702, 710, 718, 726, 735, 743, 751, 759, 767,
        775, 783, 791, 799, 807, 815, 823, 831, 839, 848, 856, 864, 872, 880, 888, 896,
        904, 912, 920, 928, 936, 944, 952, 961, 969, 977, 985, 993, 1001, 1009, 1017, 1025,
    },
    {
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
        1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 6, 6,
        6, 6, 7, 7, 7, 7, 8, 8, 8, 8, 9, 9, 9, 9, 10, 10, 10, 10, 11, 11,
        11, 11, 12, 12, 12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16,
        16, 16, 17, 17, 17, 17, 18, 18, 18, 18, 19, 19, 19, 19, 20, 20, 20, 20, 21, 21,
        21, 21, 22, 22, 22, 22, 23, 23, 23, 23, 24, 24, 24, 24, 25, 25, 25, 25, 26, 26,
        26, 26, 27, 27, 27, 27, 28, 28, 28, 28, 29, 29, 29, 29, 30, 30, 30, 30, 31, 31,
        31, 31, 32, 32, 32, 32, 33, 33, 33, 33, 34, 34, 34, 34, 35, 35, 35, 35, 36, 36,
        36, 36, 37, 37, 37, 37, 38, 38, 38, 38, 39, 39, 39, 39, 40, 40, 40, 40, 41, 41,
        41, 41, 42, 42, 42, 42, 43, 43, 43, 43, 44, 44, 44, 44, 45, 45, 45, 45, 46, 46,
        46, 46, 47, 47, 47, 47, 48, 48, 48, 48, 49, 49, 49, 49, 50, 50, 50, 50, 51, 51,
        51, 51, 52, 52, 52, 52, 53, 53, 53, 53, 54, 54, 54, 54, 55, 55, 55, 55, 56, 56,
        56, 56, 57, 57, 57, 57, 58, 58, 58, 58, 59, 59, 59, 59, 60, 60, 60, 60, 61, 61,
        61, 61, 62, 62, 62, 62, 63, 63, 63, 63, 64, 64, 64, 64, 65, 65, 65, 65, 66, 66,
        66, 66, 67, 67, 67, 67, 68, 68, 68, 68, 69, 69, 69, 69, 70, 70, 70, 70, 71, 71,
        71, 71, 72, 72, 72, 72, 73, 73, 73, 73, 74, 74, 74, 74, 75, 75, 75, 75, 76, 76,
        76, 76, 77, 77, 77, 77, 78, 78, 78, 78, 79, 79, 79, 79, 80, 80, 80, 80, 81, 81,
        81, 81, 82, 82, 82, 82, 83, 83, 83, 83, 84, 84, 84, 84, 85, 85, 85, 85, 86, 86,
        86, 86, 87, 87, 87, 87, 88, 88, 88, 88, 89, 89, 89, 89, 90, 90, 90, 90, 91, 91,
        91, 91, 92, 92, 92, 92, 93, 93, 93, 93, 94, 94, 94, 94, 95, 95, 95, 95, 96, 96,
        96, 96, 97, 97, 97, 97, 98, 98, 98, 98, 99, 99, 99, 99, 100, 100, 100, 100, 101, 101,
        101, 101, 102, 102, 102, 102, 103, 103, 103, 103, 104, 104, 104, 104, 105, 105, 105, 105, 106, 106,
        106, 106, 107, 107, 107, 107, 108, 108, 108, 108, 109, 109, 109, 109, 110, 110, 110, 110, 111, 111,
        111, 111, 112, 112, 112, 112, 113, 113, 113, 113, 114, 114, 114, 114, 115, 115, 115, 115, 116, 116,
        116, 116, 117, 117, 117, 117, 118, 118, 118, 118, 119, 119, 119, 119, 120, 120, 120, 120, 121, 121,
        121, 121, 122, 122, 122, 122, 123, 123, 123, 123, 124, 124, 124, 124, 125, 125, 125, 125, 126, 126,
        126, 126, 127, 127, 127, 127, 128, 128, 128, 128, 129, 129, 129, 129, 130, 130, 130, 130, 131, 131,
        131, 131, 132, 132, 132, 132, 133, 133, 133, 133, 134, 134, 134, 134, 135, 135, 135, 135, 136, 136,
        136, 136, 137, 137, 137, 137, 138, 138, 138, 138, 139, 139, 139, 139, 140, 140, 140, 140, 141, 141,
        141, 141, 142, 142, 142, 142, 143, 143, 143, 143, 144, 144, 144, 144, 145, 145, 145, 145, 146, 146,
        146, 146, 147, 147, 147, 147, 148, 148, 148, 148, 149, 149, 149, 149, 150, 150, 150, 150, 151, 151,
        151, 151, 152, 152, 152, 152, 153, 153, 153, 153, 154, 154, 154, 154, 155, 155, 155, 155, 156, 156,
        156, 156, 157, 157, 157, 157, 158, 158, 158, 158, 159, 159, 159, 159, 160, 160, 160, 160, 161, 161,
        161, 161, 162, 162, 162, 162, 163, 163, 163, 163, 164, 164, 164, 164, 165, 165, 165, 165, 166, 166,
        166, 166, 167, 167, 167, 167, 168, 168, 168, 168, 169, 169, 169, 169, 170, 170, 170, 170, 171, 171,
        171, 171, 172, 172, 172, 172, 173, 173, 173, 173, 174, 174, 174, 174, 175, 175, 175, 175, 176, 176,
        176, 176, 177, 177, 177, 177, 178, 178, 178, 178, 179, 179, 179, 179, 180, 180, 180, 180, 181, 181,
        181, 181, 182, 182, 182, 182, 183, 183, 183, 183, 184, 184, 184, 184, 185, 185, 185, 185, 186, 186,
        186, 186, 187, 187, 187, 187, 188, 188, 188, 188, 189, 189, 189, 189, 190, 190, 190, 190, 191, 191,
        191, 191, 192, 192, 192, 192, 193, 193, 193, 193, 194, 194, 194, 194, 195, 195, 195, 195, 196, 196,
        196, 196, 197, 197, 197, 197, 198, 198, 198, 198, 199, 199, 199, 199, 200, 200, 200, 200, 201, 201,
        201, 201, 202, 202, 202, 202, 203, 203, 203, 203, 204, 204, 204, 204, 205, 205, 205, 205, 206, 206,
        206, 206, 207, 207, 207, 207, 208, 208, 208, 208, 209, 209, 209, 209, 210, 210, 210, 210, 211, 211,
        211, 211, 212, 212, 212, 212, 213, 213, 213, 213, 214, 214, 214, 214, 215, 215, 215, 215, 216, 216,
        216, 216, 217, 217, 217, 217, 218, 218, 218, 218, 219, 219, 219, 219, 220, 220, 220, 220, 221, 221,
        221, 221, 222, 222, 222, 222, 223, 223, 223, 223, 224, 224, 224, 224, 225, 225, 225, 225, 226, 226,
        226, 226, 227, 227, 227, 227, 228, 228, 228, 228, 229, 229, 229, 229, 230, 230, 230, 230, 231, 231,
        231, 231, 232, 232, 232, 232, 233, 233, 233, 233, 234, 234, 234, 234, 235, 235, 235, 235, 236, 236,
        236, 236, 237, 237, 237, 237, 238, 238, 238, 238, 239, 239, 239, 239, 240, 240, 240, 240, 241, 241,
        241, 241, 242, 242, 242, 242, 243, 243, 243, 243, 244, 244, 244, 244, 245, 245, 245, 245, 246, 246,
        246, 246, 247, 247, 247, 247, 248, 248, 248, 248, 249, 249, 249, 249, 250, 250, 250, 250, 251, 251,
        251, 251, 252, 252, 252, 252, 253, 253, 253, 253, 254, 254, 254, 254, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
    },
};

u8 lbl_801112C0[0x20] ATTRIBUTE_ALIGN(32) = {
    GX_QUADS, 0, 4,
    0, 0, 0,
    1, 1, 0,
    2, 1, 1,
    3, 0, 1,
};

MovieDrawEntry lbl_801112E0[2] = {
    { 0, MovieDrawFrame },
    { 0, MovieDrawFrame },
};

static u8 lbl_802FC8A0[0x2000] ATTRIBUTE_ALIGN(32);
static u8 lbl_802FB8A0[0x1000] ATTRIBUTE_ALIGN(32);
static OSMessageQueue lbl_802FB870;
static OSMessage lbl_802FB850[8];
static OSThread lbl_802FB538;
static OSThread lbl_802FB220;
static Mtx44 lbl_802FB1E0;
static u8 lbl_802F93E0[2][0xF00] ATTRIBUTE_ALIGN(32);
static s16 lbl_802F93C0[16] ATTRIBUTE_ALIGN(32);
static s16 lbl_802F93A0[16] ATTRIBUTE_ALIGN(32);

GXTexFmt lbl_803CBAD8[2] = { GX_TF_RGB565, GX_TF_RGBA8 };
u8 lbl_803CBAE0 = 100;
u16 lbl_803CBAE2 = 160;
u16 lbl_803CBAE4 = 640;

// With direct DVD streaming both entries deliberately point at readPtr.
// Only the ARAM staging buffer tests for a write position ahead of the reader.
u32* lbl_803CBAE8[2] = { (u32*)&lbl_803C6CF8.readPtr, &lbl_803C7A00.readPos };
u32* lbl_803CBAF0[2] = { (u32*)&lbl_803C6CF8.readPtr, &lbl_803C7A00.writePos };
u32* lbl_803CBAF8[2] = { (u32*)&lbl_803C6CF8.streamDone, &lbl_803C7A00.available };
s16* lbl_803CBB00[2] = { lbl_802F93C0, lbl_802F93A0 };
void (*lbl_803CBB08[2])(u8* src, u32* dst, s32 width, s32 height) = { YUV2RGB_, YUV2RGB };

s32 lbl_803CC1A4;
u32 lbl_803CC1A0;
s32 lbl_803CC19C;
s32 lbl_803CC198;
u8 lbl_803CC194;
void (*lbl_803CC190)(u32 frame);
void (*lbl_803CC18C)(void);
s32 lbl_803CC188;
f32 lbl_803CC184;
u8 lbl_803CC182;
u8 lbl_803CC181;
u8 lbl_803CC180;
u8 lbl_803CC17F;
u8 lbl_803CC17E;
u8 lbl_803CC17D;
u8 lbl_803CC17C;
u32 lbl_803CC178;
u8* lbl_803CC174;
MoviePlayer* lbl_803CC170;

const GXColor lbl_803CCEE8 = { 255, 255, 255, 255 };

#define ALIGN32(x) (((x) + 31) & ~31)

// .text:0x800AF9B4 size:0x23C
// Copy from the DVD buffer or the ARAM staging buffer. Only return whole
// cache lines to the producer, keeping the partial line for the next read.
s32 MovieStreamRead(u8* dest, u32 size) {
    u32 first;
    u32 consumed;
    u8* src;
    u8* wrap;
    u32 offset;
    BOOL enabled;

    if (lbl_803CC1A0 + size > lbl_803CC1A4) {
        return 0;
    }
    while (*lbl_803CBAF8[lbl_803CC181] < size) {
        if (!MovieRingBusy() && lbl_803CC181) {
            MovieRingFill();
        } else if (!lbl_803CC181) {
            OSSleepThread(&lbl_803C7420.retraceQueue);
        }
        if (lbl_803CC17C) {
            return 0;
        }
        if (lbl_803CC170 != NULL && lbl_803CC170->flags == 4) {
            return 0;
        }
    }

    enabled = OSDisableInterrupts();
    offset = lbl_803CC1A0 & 31;
    if (*lbl_803CBAE8[lbl_803CC181] < *lbl_803CBAF0[lbl_803CC181]) {
        src = (u8*)*lbl_803CBAE8[lbl_803CC181] + offset;
        first = (u8*)*lbl_803CBAF0[lbl_803CC181] - src;
        wrap = NULL;
    } else {
        src = (u8*)*lbl_803CBAE8[lbl_803CC181] + offset;
        first = lbl_803CC174 + lbl_803CC178 - src;
        wrap = lbl_803CC174;
    }
    OSRestoreInterrupts(enabled);
    if (size < first) {
        memcpy(dest, src, size);
    } else {
        memcpy(dest, src, first);
        memcpy(dest + first, wrap, size - first);
    }

    consumed = ((lbl_803CC1A0 + size) & ~31) - (lbl_803CC1A0 & ~31);
    if (consumed != 0) {
        if (lbl_803CC181) {
            MovieRingConsume(consumed);
        } else {
            DvdStreamConsume(consumed);
        }
        if (lbl_803CC181) {
            s32 space = lbl_803C7A00.size - lbl_803C7A00.available;
            s32 remaining = lbl_803CC1AC - lbl_803C79D4.bytesRead;

            if (space > 0) {
                if (remaining > space) {
                    MovieRingRefill(space & ~31);
                } else if (lbl_803CC1AC > lbl_803C79D4.bytesRead) {
                    MovieRingRefill(remaining);
                }
            }
            if (lbl_803C79D4.bytesWritten < lbl_803CC1AC) {
                MovieRingStoreFromDvd(consumed);
            }
        }
    }
    lbl_803CC1A0 += size;
    return 1;
}

// Slots 0 and 1 hold the reference frames. I and P pictures rotate them,
// while B pictures borrow any free slot among the remaining four.
// .text:0x800AF5FC size:0x3B8
s32 MovieSyncFrame(MoviePlayer* player, u32 type, u32 number) {
    u32 delay;
    u32 current;
    u8 i;
    u8 found;
    MovieFrame* tmp;

    if (player->decodedFrames != 0) {
        delay = player->decodeTime / player->decodedFrames / player->frameDuration;
    } else {
        delay = 0;
    }
    if (player->playMode & 1) {
        current = player->audioBytes != 0
                      ? player->audioBytes * 1000000 / (player->sampleRate * 4) / player->frameDuration
                      : 0;
    } else {
        current = player->pausedTime != 0
                      ? OSTicksToMicroseconds(OSGetTime() - player->pausedTime) / player->frameDuration
                      : 0;
    }
    delay = current != 0 ? delay + 1 : 0;
    switch (type) {
    case 0x10:
    case 0x20:
        found = 0;
        for (i = 2; i < 6; i++) {
            if (player->queue[i]->state != 1 || current > player->queue[i]->number) {
                tmp = player->queue[i];
                player->queue[i] = player->queue[0];
                player->queue[0] = player->queue[1];
                player->queue[1] = tmp;
                found = 1;
                break;
            }
        }
        if (!found) {
            return 2;
        }
        player->queue[1]->state = 0;
        if (current + delay > number + player->firstFrame) {
            return 3;
        }
        if (type == 0x10) {
            HVQM4DecodeIpic(&player->video, player->videoData, player->queue[1]->buf);
        } else {
            if (player->queue[0]->state == 0) {
                return 3;
            }
            HVQM4DecodePpic(&player->video, player->videoData, player->queue[1]->buf, player->queue[0]->buf);
        }
        player->queue[1]->number = number + player->firstFrame;
        if (player->flags == 4) {
            return 0;
        }
        player->queue[1]->state = 1;
        break;
    case 0x30:
        if (player->queue[0]->state == 0) {
            return 3;
        }
        if (player->queue[1]->state == 0) {
            return 3;
        }
        if (current + delay > number + player->firstFrame) {
            return 3;
        }
        for (i = 2; i < 6; i++) {
            if (player->queue[i]->state != 1 || current > player->queue[i]->number) {
                player->queue[i]->state = 0;
                HVQM4DecodeBpic(&player->video, player->videoData, player->queue[i]->buf,
                            player->queue[0]->buf, player->queue[1]->buf);
                player->queue[i]->number = number + player->firstFrame;
                if (player->flags == 4) {
                    return 0;
                }
                player->queue[i]->state = 1;
                return 0;
            }
        }
        return 2;
    default:
        return 1;
    }
    return 0;
}

// A short read can leave the decoder waiting for a record header (1)
// or its payload (2). Keep the stage until the record is consumed.
// .text:0x800AF1A8 size:0x454
s32 MovieReadChunk(MoviePlayer* player) {
    u32 size;
    u32 type;
    u16 kind;
    u32 number;
    u32 samples;
    OSTime start;
    u8* end;

    switch (lbl_803CC180) {
    case 0:
        if (player->videoRecords == player->block.videoRecords && player->audioRecords == player->block.audioRecords) {
            player->firstFrame += player->block.videoRecords;
            player->blockIndex++;
            if (player->blockIndex < player->blockCount) {
                if (player->flags == 4) {
                    return 0;
                }
                if (*lbl_803CBAF8[lbl_803CC181] < sizeof(player->block)) {
                    player->firstFrame -= player->block.videoRecords;
                    player->blockIndex--;
                    return 2;
                }
                if (!MovieStreamRead((u8*)&player->block, sizeof(player->block))) {
                    return 2;
                }
                if (player->flags == 4) {
                    return 0;
                }
                player->videoRecords = player->audioRecords = 0;
            } else {
                return 3;
            }
        }
        lbl_803CC180++;
        // fall through
    case 1:
        if (*lbl_803CBAF8[lbl_803CC181] < sizeof(player->record)) {
            return 1;
        }
        if (!MovieStreamRead((u8*)&player->record, sizeof(player->record))) {
            return 2;
        }
        if (player->flags == 4) {
            return 0;
        }
        lbl_803CC180++;
        // fall through
    case 2:
        size = player->record.size;
        kind = player->record.kind;
        type = player->record.type;
        if (*lbl_803CBAF8[lbl_803CC181] < size) {
            return 1;
        }
        switch (kind) {
        case 1:
            if (player->flags == 4) {
                return 0;
            }
            if (!MovieStreamRead(player->videoData, 4)) {
                return 2;
            }
            number = *(u32*)player->videoData;
            if (player->flags == 4) {
                return 0;
            }
            if (!MovieStreamRead(player->videoData, size - 4)) {
                return 2;
            }
            if (player->flags == 4) {
                return 0;
            }
retry:
            start = OSGetTime();
            if (player->flags == 4) {
                return 0;
            }
            switch (MovieSyncFrame(player, type, number)) {
            case 0:
                if (player->flags == 4) {
                    return 0;
                }
                player->decodeTime += OSTicksToMicroseconds(OSGetTime() - start);
                player->decodedFrames++;
                break;
            case 1:
                return 1;
            case 2:
                goto retry;
            case 3:
                break;
            }
            player->videoRecords++;
            break;
        case 0:
            if (player->flags == 4) {
                return 0;
            }
            if (!MovieStreamRead(player->audioData, 4)) {
                return 2;
            }
            samples = *(u32*)player->audioData;
            if (player->flags == 4) {
                return 0;
            }
            if (!MovieStreamRead(player->audioData, size - 4)) {
                return 2;
            }
            if (player->flags == 4) {
                return 0;
            }
            end = player->audioWrite + samples * 4;
            do {
                if (end >= player->audioEnd) {
                    end -= player->audioEnd - player->audioRead;
                }
            } while (player->audioWrite < player->audioRead && end >= player->audioRead);
            if (player->flags == 4) {
                return 0;
            }
            DecodeImaAdpcmFrames(player->audioData, player->audioWrite, player->channels, type, samples, player->audio);
            end = player->audio[player->channels - 1].dst;
            if (player->flags == 4) {
                return 0;
            }
            player->audioWrite = end;
            player->audioRecords++;
            break;
        default:
            return 2;
        }
        break;
    }
    lbl_803CC180 = 0;
    return 0;
}

static inline void updateFrameNumber(MoviePlayer* player) {
    OSTime ticks = OSGetTime() - player->pausedTime;

    if (player->playMode & 1) {
        player->currentFrame = (OSTicksToMicroseconds(ticks) + player->audioBytes * 1000000 / (player->sampleRate * 4)) /
                               player->frameDuration;
    } else {
        player->currentFrame = OSTicksToMicroseconds(ticks) / player->frameDuration;
    }
}

static inline void resetPlayback(MoviePlayer* player) {
    player->audioBytes = 0;
    player->pausedTime = 0;
    player->decodedFrames = 0;
    player->decodeTime = 0;
    player->audioRecords = 0;
    player->videoRecords = 0;
    player->firstFrame = 0;
    player->blockIndex = 0;
    player->audioRead = player->audioWrite = player->audioStart;
}

static inline BOOL startPlayback(MoviePlayer* player) {
    BOOL enabled;

    if (!MovieStreamRead((u8*)&player->block, sizeof(player->block))) {
        OSPanic("movie.c", 853, lbl_800E7B98);
        return FALSE;
    }
    if ((player->playMode & 1) && player->dspRate == 0xFF) {
        player->playMode &= ~1;
    }
    enabled = OSDisableInterrupts();
    resetPlayback(player);
    player->flags = 9;
    lbl_803CC180 = 0;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

static inline BOOL rewindMovie(MoviePlayer* player) {
    s32 i;

    for (i = 0; i < 6; i++) {
        player->frames[i].state = 0;
    }
    lbl_803CC1A0 = 0;
    if (!lbl_803CC181) {
        DvdStreamStart(player->header, lbl_803CC174, lbl_803CC178);
    } else {
        MovieRingReset();
        lbl_803CC174 = lbl_803C7A00.data;
    }
    if (!MovieStreamRead((u8*)player, 0x44)) {
        return FALSE;
    }
    return startPlayback(player);
}

// At the end of a stream the decoder checks the mode before reading the
// clock. The display path takes one timestamp before checking the mode.
static inline void updateLastFrame(MoviePlayer* player) {
    if (player->playMode & 1) {
        player->currentFrame = (OSTicksToMicroseconds(OSGetTime() - player->pausedTime) +
                                player->audioBytes * 1000000 / (player->sampleRate * 4)) / player->frameDuration;
    } else {
        player->currentFrame = OSTicksToMicroseconds(OSGetTime() - player->pausedTime) / player->frameDuration;
    }
}

// .text:0x800AED34 size:0x474
void* MovDecodeThread(void* arg) {
    MoviePlayer* player;

    OSSuspendThread(&lbl_802FB220);
    lbl_803CC17E = 1;
    for (;;) {
        if (lbl_803CC17C) {
            break;
        }
        if (lbl_803CC170 == NULL || !(lbl_803CC170->flags & 1)) {
            continue;
        }
        player = lbl_803CC170;
        player->decoding = 1;
        lbl_803CC19C = MovieReadChunk(player);
        switch (lbl_803CC19C) {
        case 1:
            break;
        case 2:
            OSPanic("movie.c", 637, lbl_800E7B98);
            player->flags = 4;
            player->decoding = 0;
            break;
        case 3:
            if (player->playMode & 2) {
                do {
                    updateLastFrame(player);
                    if (lbl_803CC17C) {
                        goto done;
                    }
                } while (player->currentFrame < player->frameCount);
                if (!rewindMovie(player)) {
                    player->flags = 4;
                    lbl_803CC170 = NULL;
                }
            } else {
                do {
                    updateLastFrame(player);
                    if (lbl_803CC17C) {
                        goto done;
                    }
                } while (player->currentFrame < player->frameCount);
                lbl_803CC170 = NULL;
                player->flags = 4;
            }
            break;
        }
        player->decoding = 0;
    }
done:
    lbl_803CC17E = 0;
    return NULL;
}

// .text:0x800AED24 size:0x10
s32 MovieThreadsIdle(void) {
    return lbl_803CC19C == 0;
}

// .text:0x800AEB18 size:0x20C
s32 MovStreamThread(MoviePlayer* player) {
    s32 i;

    lbl_803CC1A0 = 0;
    DvdStreamStart(player->header, lbl_803CC174, lbl_803CC178);
    if (lbl_803CC181) {
        MovieRingInit(-1, 0x10000);
        lbl_803CC174 = lbl_803C7A00.data;
        lbl_803CC178 = lbl_803C7A00.size;
    }
    if (!MovieStreamRead((u8*)player, 0x44)) {
        OSPanic("movie.c", 749, lbl_800E7BC4);
        return 0;
    }
    if (strncmp(lbl_800E7BF0, (char*)player, strlen(lbl_800E7BF0)) != 0) {
        // The original runs an empty loop over the header before reporting the error.
        for (i = 0x44; i > 0; i--) {
        }
        OSPanic("movie.c", 768, lbl_800E7BFC);
        return 0;
    }
    player->dspRate = 0xFF;
    if (player->sampleRate != 0) {
        if (player->sampleRate == 48042) {
            if (AIGetDSPSampleRate() != 1) {
                OSPanic("movie.c", 779, lbl_800E7C2C);
                return 0;
            }
            player->dspRate = 1;
        } else if (player->sampleRate == 32028) {
            if (AIGetDSPSampleRate() != 0) {
                OSPanic("movie.c", 787, lbl_800E7C2C);
                return 0;
            }
            player->dspRate = 0;
        } else {
            OSPanic("movie.c", 794, lbl_800E7C2C);
            return 0;
        }
    }
    HVQM4InitSeqObj(&player->video, player->videoHeader);
    if (!HVQM4BuffSize(&player->video)) {
        OSPanic("movie.c", 804, lbl_800E7C6C);
        return 0;
    }
    player->dispWidth = player->video.width;
    player->dispHeight = player->video.height;
    player->dispY = (480 - player->dispHeight) >> 1;
    player->dispX = (640 - player->dispWidth) >> 1;
    return 1;
}

// .text:0x800AE8B8 size:0x260
void* sNp_MovDecodeThread(void* arg) {
    OSMessage msg;
    MoviePlayer* player;
    s32 i;

    for (;;) {
        OSReceiveMessage(&lbl_802FB870, &msg, OS_MESSAGE_BLOCK);
        player = lbl_803CC170;
        switch ((s32)msg) {
        case 0:
            if (!MovStreamThread(player)) {
                OSSendMessage(&lbl_802FB870, (OSMessage)0, OS_MESSAGE_BLOCK);
            } else {
                lbl_803CC17D = 1;
            }
            break;
        case 1:
            startPlayback(player);
            break;
        case 2:
            player->flags = 4;
            while (player->decoding) {
                OSSleepThread(&lbl_803C7420.retraceQueue);
            }
            if (!lbl_803CC181) {
                DvdStreamStop();
                while (lbl_803C6CF8.transfer.idle != 1) {
                }
            }
            for (i = 0; i < 6; i++) {
                player->frames[i].state = 0;
            }
            resetPlayback(player);
            lbl_803CC170 = NULL;
            if (lbl_803CC181) {
                MovieRingFreeAram();
            }
            break;
        case 3:
            lbl_803CC182 = 0;
            lbl_803CC17D = 0;
            break;
        case 4:
            lbl_803CC182 = 0;
            AIRegisterDMACallback(lbl_803CC18C);
            lbl_803CC18C = NULL;
            while (lbl_803CC17E) {
                OSSleepThread(&lbl_803C7420.retraceQueue);
            }
            lbl_803CC17F = 0;
            return NULL;
        }
    }
}

static inline void mixAudio(s16* out) {
    u8 volume = lbl_803CBAE0;
    u8 flags;
    MoviePlayer* player = lbl_803CC170;
    u32 size = lbl_803CBAE4;
    s16 sample;
    u32 i;
    u8* src;
    s16* dst;
    u32 offset;

    if (player != NULL && ((flags = player->flags) & 1) && !(flags & 8) && (player->playMode & 1)) {
        src = player->audioRead;
        if (src >= player->audioWrite || (src + size <= player->audioWrite && !(flags & 2))) {
            dst = out;
            offset = 0;
            for (i = 0; i < size / 2; i++) {
                if (src + offset > player->audioEnd) {
                    src = player->audioStart - offset;
                }
                sample = *(s16*)(src + offset);
                offset += 2;
                *dst += (s16)((sample & 0x8000) + (((sample * lbl_801101C0[volume & 0x7F]) >> 15) & 0x7FFF));
                dst++;
            }
            player->audioRead += size;
            player->audioBytes += size;
            player->pausedTime = OSGetTime();
            if (player->audioRead >= player->audioEnd) {
                player->audioRead = player->audioStart + (player->audioRead - player->audioEnd);
            }
        }
    }
}

// .text:0x800AE5B8 size:0x300
void MovieAudioDmaCallback(void) {
    s16* buf;
    s16* dma;
    BOOL enabled;

    lbl_803CC18C();
    lbl_803CC188 ^= 1;
    buf = (s16*)lbl_802F93E0[lbl_803CC188];
    dma = OSPhysicalToCached(AIGetDMAStartAddr());
    if (dma != NULL) {
        enabled = OSEnableInterrupts();
        DCInvalidateRange(dma, lbl_803CBAE4);
        mixAudio(dma);
        DCFlushRange(dma, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    } else {
        AIInitDMA((u32)buf, lbl_803CBAE4);
        enabled = OSEnableInterrupts();
        memset(buf, 0, lbl_803CBAE4);
        mixAudio(buf);
        DCFlushRange(buf, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    }
}

// Four luma samples share a chroma pair. Each pass fills two rows of a
// 4x4 GX tile. RGBA8 stores alpha/red and green/blue in separate halves.
// WebAssembly reads the tiles from linear memory without the GX cache flushes.
#define PACK_MOVIE_RGB565(table, y, red, green, blue)                    \
    ((((table)->clamp[(y) + (red)] & 0xF8) << 8) |                     \
     (((table)->clamp[(y) + (green)] & 0xFC) << 3) |                   \
     (((table)->clamp[(y) + (blue)] & 0xF8) >> 3))
#define PACK_MOVIE_AR(table, y0, y1, red)                                \
    (((table)->clamp[(y0) + (red)] << 16) | 0xFF00FF00 |               \
     (table)->clamp[(y1) + (red)])
#define PACK_MOVIE_GB(table, y0, y1, green, blue)                        \
    (((u32)(table)->clamp[(y0) + (green)] << 24) |                      \
     ((table)->clamp[(y0) + (blue)] << 16) |                            \
     ((table)->clamp[(y1) + (green)] << 8) | (table)->clamp[(y1) + (blue)])

// Preserve the original addressing and register assignments in the conversion loops.
#ifdef __MWERKS__
#pragma push
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
#endif

// .text:0x800AE298 size:0x320
void YUV2RGB_(u8* src, u32* dst, s32 width, s32 height) {
    MovieColorTable* table = &lbl_801102C0;
    void* nil = NULL;
    u32* row;
    u8* bottom;
    u8* u;
    u8* v;
    s32 lumaSize;
    s32 chromaSize;
    s32 left;
    u8 offset;
    u8 sampleU;
    u8 sampleV;
    s32 red;
    s32 green;
    s32 blue;
    s32 y0;
    s32 y1;
    u16 color0;

    if (src == nil) {
        OSReport(lbl_800E7B50);
        for (;;) {
        }
    }
    if (dst == nil) {
        OSReport(lbl_800E7B74);
        for (;;) {
        }
    }

    bottom = src + width;
    chromaSize = (width >> 1) * (height >> 1);
    lumaSize = width * height;
    u = src + lumaSize;
    v = u + chromaSize;
    left = width;

    do {
        offset = 0;
        row = dst;
        do {
            dst = row;
            do {
                sampleU = *u++;
                sampleV = *v++;
                red = table->redV[sampleV];
                green = table->greenV[sampleV] + table->greenU[sampleU];
                blue = table->blueU[sampleU];
                y0 = table->y[src[0]];
                y1 = table->y[src[1]];
                color0 = PACK_MOVIE_RGB565(table, y0, red, green, blue);
                dst[offset] = ((u32)color0 << 16) | PACK_MOVIE_RGB565(table, y1, red, green, blue);

                y0 = table->y[bottom[0]];
                y1 = table->y[bottom[1]];
                color0 = PACK_MOVIE_RGB565(table, y0, red, green, blue);
                dst[offset + 2] = ((u32)color0 << 16) | PACK_MOVIE_RGB565(table, y1, red, green, blue);

                sampleU = *u++;
                sampleV = *v++;
                red = table->redV[sampleV];
                green = table->greenV[sampleV] + table->greenU[sampleU];
                blue = table->blueU[sampleU];
                y0 = table->y[src[2]];
                y1 = table->y[src[3]];
                color0 = PACK_MOVIE_RGB565(table, y0, red, green, blue);
                dst[offset + 1] = ((u32)color0 << 16) | PACK_MOVIE_RGB565(table, y1, red, green, blue);

                y0 = table->y[bottom[2]];
                y1 = table->y[bottom[3]];
                color0 = PACK_MOVIE_RGB565(table, y0, red, green, blue);
                dst[offset + 3] = ((u32)color0 << 16) | PACK_MOVIE_RGB565(table, y1, red, green, blue);
                src += 4;
                bottom += 4;

#ifndef __wasm__
                if (offset == 4) {
                    __dcbf(dst, 0);
                }
#endif
                dst += 8;
            } while ((left -= 4) > 0);
            src = bottom;
            bottom += width;
            left = width;
        } while ((offset += 4) <= 4);
    } while ((height -= 4) > 0);
#ifndef __wasm__
    PPCSync();
#endif
}

// .text:0x800ADF60 size:0x338
void YUV2RGB(u8* src, u32* dst, s32 width, s32 height) {
    MovieColorTable* table = &lbl_801102C0;
    void* nil = NULL;
    u32* row;
    u8* bottom;
    u8* u;
    u8* v;
    s32 left;
    u8 offset;
    u8 sampleU;
    u8 sampleV;
    s32 red;
    s32 green;
    s32 blue;
    s32 y0;
    s32 y1;

    if (src == nil) {
        OSReport(lbl_800E7B50);
        for (;;) {
        }
    }
    if (dst == nil) {
        OSReport(lbl_800E7B74);
        for (;;) {
        }
    }

    bottom = src + width;
    u = src + width * height;
    v = u + (width >> 1) * (height >> 1);
    left = width;

    do {
        offset = 0;
        row = dst;
        do {
            dst = row;
            do {
                sampleU = *u++;
                sampleV = *v++;
                red = table->redV[sampleV];
                green = table->greenV[sampleV] + table->greenU[sampleU];
                blue = table->blueU[sampleU];
                y0 = table->y[src[0]];
                y1 = table->y[src[1]];
                src += 2;
                dst[offset] = PACK_MOVIE_AR(table, y0, y1, red);
                dst[offset + 8] = PACK_MOVIE_GB(table, y0, y1, green, blue);

                y0 = table->y[bottom[0]];
                y1 = table->y[bottom[1]];
                bottom += 2;
                dst[offset + 2] = PACK_MOVIE_AR(table, y0, y1, red);
                dst[offset + 10] = PACK_MOVIE_GB(table, y0, y1, green, blue);

                sampleU = *u++;
                sampleV = *v++;
                red = table->redV[sampleV];
                green = table->greenV[sampleV] + table->greenU[sampleU];
                blue = table->blueU[sampleU];
                y0 = table->y[src[0]];
                y1 = table->y[src[1]];
                src += 2;
                dst[offset + 1] = PACK_MOVIE_AR(table, y0, y1, red);
                dst[offset + 9] = PACK_MOVIE_GB(table, y0, y1, green, blue);

                y0 = table->y[bottom[0]];
                y1 = table->y[bottom[1]];
                bottom += 2;
                dst[offset + 3] = PACK_MOVIE_AR(table, y0, y1, red);
                dst[offset + 11] = PACK_MOVIE_GB(table, y0, y1, green, blue);

#ifndef __wasm__
                if (offset == 4) {
                    __dcbf(dst, 0);
                    __dcbf(dst + 8, 0);
                }
#endif
                dst += 16;
            } while ((left -= 4) > 0);
            src = bottom;
            bottom += width;
            left = width;
        } while ((offset += 4) <= 4);
    } while ((height -= 4) > 0);
#ifndef __wasm__
    PPCSync();
#endif
}

#ifdef __MWERKS__
#pragma pop
#endif

#undef PACK_MOVIE_RGB565
#undef PACK_MOVIE_AR
#undef PACK_MOVIE_GB

// .text:0x800ADD70 size:0x1F0
void MovieDrawFrame(void) {
    f32 proj[7];
    Mtx mtx;
    MoviePlayer* player;
    s16* verts;

    player = lbl_803CC170;
    if (player != NULL) {
        GXGetProjectionv(proj);
        GXSetProjection(lbl_802FB1E0, GX_ORTHOGRAPHIC);
        GXInvalidateTexAll();
        GXLoadTexObj(&lbl_803C78A4, GX_TEXMAP0);
        GXInvalidateVtxCache();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
        lbl_803CC194 ^= 1;
        verts = lbl_803CBB00[lbl_803CC194];
        verts[0] = verts[9] = player->dispX;
        verts[1] = verts[4] = player->dispY;
        verts[3] = verts[6] = player->dispX + player->dispWidth - 1;
        verts[7] = verts[10] = player->dispY + player->dispHeight - 1;
        verts[2] = verts[5] = verts[8] = verts[11] = lbl_803CC184;
        DCFlushRange(verts, 0x18);
        GXSetArray(GX_VA_POS, verts, 6);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanMatColor(GX_COLOR0A0, lbl_803CCEE8);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXCallDisplayList(lbl_801112C0, 0x20);
        GXSetProjectionv(proj);
    }
}

// .text:0x800ADC40 size:0x130
void MovieInit(void* buffer, u32 size) {
    if (!lbl_803CC17F) {
        lbl_803CC174 = buffer;
        lbl_803CC178 = size;
        if (AIGetDSPSampleRate() == 1) {
            lbl_803CBAE2 = 240;
            lbl_803CBAE4 = 960;
        } else {
            lbl_803CBAE2 = 160;
            lbl_803CBAE4 = 640;
        }
        HVQM4InitDecoder();
        lbl_803CC170 = NULL;
        lbl_803CC17C = 0;
        lbl_803CC190 = NULL;
        lbl_803CC180 = 0;
        lbl_803CC18C = AIRegisterDMACallback(MovieAudioDmaCallback);
        C_MTXOrtho(lbl_802FB1E0, 0.0f, 480.0f, 0.0f, 640.0f, -0.0f, -16777216.0f);
        OSInitMessageQueue(&lbl_802FB870, lbl_802FB850, 8);
        OSCreateThread(&lbl_802FB538, sNp_MovDecodeThread, NULL, lbl_802FB8A0 + sizeof(lbl_802FB8A0),
                       sizeof(lbl_802FB8A0), 20, OS_THREAD_ATTR_DETACH);
        OSCreateThread(&lbl_802FB220, MovDecodeThread, NULL, lbl_802FC8A0 + sizeof(lbl_802FC8A0),
                       sizeof(lbl_802FC8A0), 31, OS_THREAD_ATTR_DETACH);
        OSResumeThread(&lbl_802FB538);
        OSResumeThread(&lbl_802FB220);
        lbl_803CC17F = 1;
    }
}

// .text:0x800ADBFC size:0x44
void MovieQuit(void) {
    if (lbl_803CC17F != 0) {
        lbl_803CC17C = 1;
        OSSendMessage(&lbl_802FB870, (OSMessage)4, OS_MESSAGE_NOBLOCK);
    }
}

// .text:0x800ADB04 size:0xF8
s32 MovieOpen(AssetLoadInstructions* header, MoviePlayer* player, u8 arg2, u8 stream) {
    s32 i;

    if (MovieIsOpen()) {
        return 0;
    }
    lbl_803CC181 = stream;
    lbl_803CC170 = player;
    player->header = header;
    lbl_803CC1A4 = header->compressedSize;
    if (lbl_803CC181 != 0) {
        lbl_803CC1AC = lbl_803CC1A4;
        if (lbl_803C7A00.data != NULL) {
            HeapFreeLow(lbl_803C7A00.data);
        }
    }
    for (i = 0; i < 6; i++) {
        lbl_803CC170->queue[i] = &lbl_803CC170->frames[i];
    }
    lbl_803CC170->format = arg2;
    if (lbl_803CC17E == 0) {
        OSResumeThread(&lbl_802FB220);
    }
    OSSendMessage(&lbl_802FB870, (OSMessage)0, OS_MESSAGE_NOBLOCK);
    return 1;
}

// .text:0x800ADAFC size:0x8
s32 MovieIsOpen(void) {
    return lbl_803CC17D;
}

// .text:0x800AD9F4 size:0x108
void MovieClose(MoviePlayer* player) {
    if (player != NULL) {
        if (player->flags & 3) {
            if (!MovieIsStopped(player)) {
                OSSendMessage(&lbl_802FB870, (OSMessage)2, OS_MESSAGE_NOBLOCK);
            }
        }
        OSSendMessage(&lbl_802FB870, (OSMessage)3, OS_MESSAGE_NOBLOCK);
    }
}

// .text:0x800AD95C size:0x98
void MoviePlay(MoviePlayer* player, u8 arg) {
    if (player != NULL) {
        if (player->flags == 0 || player->flags == 4) {
            player->playMode = arg;
            OSSendMessage(&lbl_802FB870, (OSMessage)1, OS_MESSAGE_NOBLOCK);
        } else if (player->flags & 2) {
            player->flags = 1;
            player->pausedTime += OSGetTime() - player->startTime;
        }
    }
}

// .text:0x800AD914 size:0x48
void MoviePause(MoviePlayer* player) {
    if (player->flags & 1) {
        player->flags = 2;
        player->startTime = OSGetTime();
    }
}

// .text:0x800AD830 size:0xE4
void MovieStop(MoviePlayer* player) {
    if (!MovieIsStopped(player)) {
        OSSendMessage(&lbl_802FB870, (OSMessage)2, OS_MESSAGE_NOBLOCK);
    }
}

// .text:0x800AD780 size:0xB0
s32 MovieIsStopped(MoviePlayer* player) {
    u32 status = MovieGetState(player);

    if (status == 0) {
        return 1;
    }
    if (status == 4 && lbl_803CC170 == NULL) {
        return 1;
    }
    return 0;
}

static inline u32 movieChromaArea(const VideoInfo* info) {
    return (u32)info->h_samp * info->v_samp;
}

#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
// .text:0x800AD6BC size:0xC4
u32 MovieGetBufferSize(MoviePlayer* player) {
    u32 size;
    u32 textureSize;
    u32 videoSize;

    textureSize = ALIGN32(((u32)player->video.width * player->video.height) << (player->format + 1));
    videoSize = player->videoBufferSize;
    size = ALIGN32(videoSize);
    size += textureSize * 2;
    size += ALIGN32(player->audioBufferSize);
    size += lbl_803CBAE4 * ((ALIGN32(player->audioBufferSize) + lbl_803CBAE4 - 1) / lbl_803CBAE4) * 0x1C;
    size += ALIGN32(((u32)player->video.width * player->video.height) *
                    (movieChromaArea(&player->video) + 2) / movieChromaArea(&player->video)) * 6;
    size += ALIGN32(HVQM4BuffSize(&player->video));
    return size;
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x800AD500 size:0x1BC
void MovieSetBuffer(MoviePlayer* player, u8* buf) {
    u32 blocks;
    u32 pixels;
    u32 texSize;
    u16 width;
    u16 height;
    u8 a;
    u8 b;
    u32 blockSize;
    u32 sample;
    u32 frameSize;
    s32 i;

    width = player->video.width;
    height = player->video.height;
    a = player->video.h_samp;
    b = player->video.v_samp;
    blocks = lbl_803CBAE4 * ((ALIGN32(player->audioBufferSize) + lbl_803CBAE4 - 1) / lbl_803CBAE4);
    pixels = width * height;
    blockSize = blocks * 0x1C;
    texSize = pixels << (player->format + 1);

    HVQM4SetBuffer(&player->video, (struct VideoState*)buf);
    player->textures[0] = buf + ALIGN32(HVQM4BuffSize(&player->video));
    player->textures[1] = player->textures[0] + ALIGN32(texSize);
    memset(player->textures[0], 0, ALIGN32(texSize) * 2);
    GXInitTexObj(&lbl_803C78A4, player->textures[0], width, height, lbl_803CBAD8[player->format],
                 GX_CLAMP, GX_CLAMP, GX_FALSE);
    player->textureIndex = 0;
    player->videoData = player->textures[1] + ALIGN32(texSize);
    player->audioData = player->videoData + ALIGN32(player->videoBufferSize);
    memset(player->audioData, 0, blockSize);
    sample = a * b;
    player->audio[0].start = player->audio[1].start = player->audioStart =
        player->audioData + ALIGN32(player->audioBufferSize);
    player->audioRead = player->audioWrite = player->audioStart;
    player->audio[0].end = player->audio[1].end = player->audioEnd = player->frames[0].buf =
        player->audioStart + blockSize;
    frameSize = ALIGN32(pixels * (sample + 2) / sample);
    for (i = 1; i < 6; i++) {
        player->frames[i].buf = player->frames[i - 1].buf + frameSize;
    }
}

// .text:0x800AD490 size:0x70
u32 MovieGetState(MoviePlayer* player) {
    u8 flags;
    s8 error;

    if (player == NULL) {
        return 0xC0000000;
    }
    flags = player->flags;
    if (flags & 4) {
        return 4;
    }
    error = lbl_803C6CF8.driveStatus;
    switch (error) {
    case 0:
        break;
    case -1:
        return 0xA0000000;
    default:
        return error | 0x80000000;
    }
    if (flags & 2) {
        return flags & 0x12;
    }
    if (flags & 1) {
        return 1;
    }
    return 0;
}

// .text:0x800AD070 size:0x420
void MovieUpdateFrameTask(void) {
    MoviePlayer* player;
    u32 status;
    u8 i;
    MovieFrame* frame;
    u16 width;
    u16 height;
    u32* dst;

    if (!lbl_803CC17F) {
        return;
    }
    player = lbl_803CC170;
    if (player == NULL) {
        return;
    }
    if (!(player->playMode & 1) && !(player->flags & 0x10) && (s32)lbl_803C6CF8.driveStatus == 5) {
        MoviePause(player);
        player->flags |= 0x10;
    }
    status = MovieGetState(player);
    if (status == 0x12 || status == 0x80000003) {
        MoviePlay(player, player->playMode);
    }
    if (player->flags & 1) {
        if (player->flags & 8) {
            for (i = 0; i < 6; i++) {
                if (player->frames[i].state != 1) {
                    goto draw;
                }
            }
            if (player->playMode & 1) {
                player->audioBytes = 0;
            } else {
                player->pausedTime = OSGetTime();
            }
            player->flags = 1;
        }
        updateFrameNumber(player);
        for (i = 0, frame = player->frames; i < 6; i++, frame++) {
            if (frame->state == 1 && player->currentFrame == frame->number) {
                frame->state = 2;
                width = player->video.width;
                height = player->video.height;
                player->textureIndex ^= 1;
                dst = (u32*)player->textures[player->textureIndex];
                lbl_803CBB08[player->format](frame->buf, dst, width, height);
                GXInitTexObj(&lbl_803C78A4, dst, width, height, lbl_803CBAD8[player->format],
                             GX_CLAMP, GX_CLAMP, GX_FALSE);
                lbl_803CC182 = 1;
            }
        }
    }
draw:
    if (lbl_803CC182) {
        if (lbl_803CC190 != NULL) {
            lbl_803CC190(player->currentFrame);
        } else {
            GraphicAddToDrawList(0, &lbl_801112E0[lbl_803CC198]);
            lbl_803CC198 ^= 1;
        }
    }
}
