#include "game/UnknownHomes_Game.h"
#include "menus/scene_storage.h"
#include "C3/frustum.h"
#define REP_HEADER_DATA repHeaderData_2_DE0
#include "header_rep_data.h"
#include "menus/rep_0DE0.h"
#include "menus/camera.h"
#include "static/UnknownHomes_Static.h"
#include "C3/control.h"
#include "Dolphin/gx.h"
#include "Dolphin/mtx.h"
#include "Dolphin/vec.h"
#include "string.h"
#include "menus/rep_08E8.h"
#include "static/static_80021188.h"
#include "static/model.h"
#include "static/graphic.h"

typedef struct LITObj {
    /* 0x00 */ u8 _00[0xC0];
} LITObj; // size: 0xC0

// One of the scene's objects in lbl_8036E548's array at 0x2D94
typedef struct Obj0DE0 {
    /* 0x00 */ void (*_00)(s32 index);
    /* 0x04 */ Vec _04;
    /* 0x10 */ Vec _10;
    /* 0x1C */ u8 _1C[0x26 - 0x1C];
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} Obj0DE0; // size: 0x28

typedef struct TexFrame0DE0 {
    /* 0x00 */ s16 _00;
    /* 0x02 */ u8 _02[0x20 - 0x02];
} TexFrame0DE0; // size: 0x20

typedef struct TexAnim0DE0 {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ TexFrame0DE0* _0C;
} TexAnim0DE0;

typedef struct Material0DE0 {
    /* 0x00 */ u8 _00[0x8];
    /* 0x08 */ TexAnim0DE0* _08;
} Material0DE0;

typedef struct Bone0DE0 {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ Material0DE0* _14;
} Bone0DE0;

typedef struct Actor0DE0 {
    /* 0x00 */ u8 _00[0x18];
    /* 0x18 */ Bone0DE0** _18;
} Actor0DE0;

typedef struct Model0DE0 {
    /* 0x00 */ Actor0DE0* _00;
    /* 0x04 */ u8 _04[0x10 - 0x04];
    /* 0x10 */ Control control;
    /* 0x54 */ u8 _54[0x6C - 0x54];
    /* 0x6C */ u8 _6C;
    /* 0x6D */ u8 _6D[0x90 - 0x6D];
} Model0DE0; // size: 0x90

typedef struct ModelTable0DE0 {
    /* 0x00 */ u16 count;
    /* 0x04 */ Mtx _04;
    /* 0x34 */ Model0DE0 models[1];
} ModelTable0DE0;

typedef struct ActorFiles0DE0 {
    /* 0x0 */ void* layout;
    /* 0x4 */ void* geo;
    /* 0x8 */ void* tex;
} ActorFiles0DE0; // size: 0xC

typedef struct Scene0DE0 {
    /* 0x0000 */ u8 _0000[0x68];
    /* 0x0068 */ ModelTable0DE0* _0068;
    /* 0x006C */ u8 _006C[0xAC - 0x6C];
    /* 0x00AC */ LITObj* _00AC[4];
    /* 0x00BC */ u8 _00BC[0x2D94 - 0xBC];
    /* 0x2D94 */ Obj0DE0* _2D94;
    /* 0x2D98 */ u8 _2D98[0x2D9C - 0x2D98];
    /* 0x2D9C */ u32* _2D9C;
    union {
        /* 0x2DA0 */ void* _2DA0[15];
        /* 0x2DA0 */ ActorFiles0DE0 files[5];
    };
    /* 0x2DDC */ u8 _2DDC[0x3078 - 0x2DDC];
    /* 0x3078 */ u16 _3078;
    /* 0x307A */ u8 _307A;
} Scene0DE0;

extern Scene0DE0 lbl_8036E548;
extern Scene0DE0* lbl_2_bss_340140;

typedef struct CameraPose0DE0 {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec target;
} CameraPose0DE0; // size: 0x18

typedef struct StateEntry0DE0 {
    /* 0x0 */ s32 _0;
    /* 0x4 */ void (*_4)(void);
} StateEntry0DE0; // size: 0x8

extern u8 lbl_803CBBC0;

extern void TeamSelectModelsAnimate(ModelTable0DE0* table, Mtx view);
extern void LITXForm(LITObj* light, Mtx view);
extern void LITAlloc(LITObj** light);
extern void LITInitAttn(LITObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
extern void LITInitPos(LITObj* light, f32 x, f32 y, f32 z);
extern void LITInitColor(LITObj* light, GXColor color);
extern void LITInitDir(LITObj* light, f32 nx, f32 ny, f32 nz);
extern void ActorObjectDraw(Model0DE0* model, Mtx mtx);
extern void LoadActorLayout(void* layout);
extern void convertGeometryAndSknHeader(void* geo, void* skn);
extern void haveActLayoutPointToGeoHeader(void* layout, void* geo);
extern void convertTextureHeader(void* tex);
extern void GEOSetTexPalette(void* geo, void* tex);
extern void makeLookAtMatrix(Mtx m, const Vec* camPos, const Vec* camUp, const Vec* target);
extern void ActorObjectCreate(ModelTable0DE0* table, u16 first, u16 last, void* model, void* anim, s32 arg5);
extern void ActorObjectSetDrawArgs(Model0DE0* model, s32 count, ...);
extern ModelTable0DE0* ActorObjectInitTable(u16 count);

// Each scene's objects: { file index, frame row, animated }
static s16 lbl_2_data_2E608[4][30][3] = {
    {
        { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 },
        { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 },
        { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 },
        { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 },
    },
    {
        { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 },
        { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 },
        { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 },
        { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 },
    },
    {
        { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 },
        { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 },
        { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 },
        { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 },
        { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 },
    },
    {
        { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 }, { 0, 0, 1 },
        { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 }, { 1, 1, 1 },
        { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 }, { 2, 2, 1 },
        { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 },
        { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 }, { 4, 0, 0 },
    },
};
static s16 lbl_2_data_2E8D8[5] = { 1, 1, 1, 10, 11 };
static s16 lbl_2_data_2E8E4[5] = { 8, 8, 8, 4, 7 };
static s16 lbl_2_data_2E8F0[5][8] = {
    { 8, 9, 10, 11, 4, 12, 6, 7 },
    { 0, 1, 2, 3, 4, 5, 6, 7 },
    { 13, 14, 15, 16, 4, 17, 6, 7 },
};
static s8 lbl_2_data_2E940[4] = { 20, 24, 25, 30 };

CameraPose0DE0 lbl_2_data_2E944[4] = {
    { { 1.1f, -10.47f, -0.56f }, { 1.1f, -9.47f, -0.52f } },
    { { 1.34f, -11.88f, -0.65f }, { 1.34f, -10.88f, -0.61f } },
    { { 1.25f, -11.83f, -0.7f }, { 1.25f, -10.83f, -0.66f } },
    { { 1.32f, -11.88f, -0.69f }, { 1.32f, -10.88f, -0.65f } },
};
u8 lbl_2_data_2E9A4[0x10] = {
    0x00, 0x00, 0x04, 0x0B, 0x40, 0x02, 0x04, 0xC0, 0x19, 0x1C, 0x18, 0x00, 0x00, 0x01, 0x3F, 0xCC,
};
StateEntry0DE0 lbl_2_data_2E9B4[2] = {
    { 2, MenuViewDrawModels },
    { 2, MenuViewDrawModels },
};
Vec lbl_2_data_2E9C4 = { 0.0f, 0.0f, 0.0f };
Vec lbl_2_data_2E9D0 = { 0.0f, 0.0f, 0.0f };
Vec lbl_2_data_2E9DC = { -1.5707964f, 0.0f, 0.0f };
Vec lbl_2_data_2E9E8 = { 0.0f, 0.0f, 0.0f };

u8 lbl_2_bss_B2A8[0x10];
u8 lbl_2_bss_B2A5;
u8 lbl_2_bss_B2A4;
f32 lbl_2_bss_B2A0;
f32 lbl_2_bss_B29C;
u8 lbl_2_bss_B298[4];

static inline void placeInGrid(s32 i, Vec* pos, s32 columns, f32 dx, f32 dz) {
    f32 x = i % columns;
    f32 z = i / columns;

    CTRLSetTranslation(&lbl_2_bss_340140->_0068->models[i].control, pos->x + x * dx, pos->y, pos->z - z * dz);
}

// .text:0x0008782C size:0x16C
void MenuViewLoadActorLayouts(void) {
    u32* base;
    int i;
    int j;

    lbl_2_bss_340140->_3078 = 0;
    base = lbl_2_bss_340140->_2D9C;
    for (i = 0; i < 15; i++) {
        lbl_2_bss_340140->_2DA0[i] = (u8*)base + base[i];
    }
    j = i + 1;
    lbl_2_bss_34009C._64 = (u8*)base + base[j];
    j = i + 2;
    lbl_2_bss_34009C._68 = (u8*)base + base[j];
    for (i = 0; i < 5; i++) {
        void* layout = lbl_2_bss_340140->files[i].layout;
        void* geo = lbl_2_bss_340140->files[i].geo;
        void* tex = lbl_2_bss_340140->files[i].tex;

        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        GEOSetTexPalette(geo, tex);
    }
    convertTextureHeader(lbl_2_bss_34009C._64);
    convertTextureHeader(lbl_2_bss_34009C._68);
}

// .text:0x00087654 size:0x1D8
void MenuViewCreateModels(void* arg0, s32 start, s32 count, void* anim, s32 arg5) {
    s32 i;
    s32 j;
    s32 k;
    s32 file;
    s32 row;
    s32 animated;
    s16* frames;
    TexAnim0DE0* tex;

    for (i = start; i < start + count; i++) {
        file = lbl_2_data_2E608[lbl_2_bss_33FBF5][i][0];
        row = lbl_2_data_2E608[lbl_2_bss_33FBF5][i][1];
        animated = lbl_2_data_2E608[lbl_2_bss_33FBF5][i][2];
        ActorObjectCreate(lbl_2_bss_340140->_0068, i, i, lbl_2_bss_340140->files[file].layout, anim, arg5);
        ActorObjectSetDrawArgs(&lbl_2_bss_340140->_0068->models[i], 4, lbl_2_bss_340140->_00AC[0], lbl_2_bss_340140->_00AC[1],
                    lbl_2_bss_340140->_00AC[2], lbl_2_bss_340140->_00AC[3]);
        CTRLSetTranslation(&lbl_2_bss_340140->_0068->models[i].control, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&lbl_2_bss_340140->_0068->models[i].control, -90.0f, 0.0f, 0.0f);
        if (animated != 0) {
            for (j = 0; j < lbl_2_data_2E8D8[file]; j++) {
                frames = lbl_2_data_2E8F0[row];
                tex = lbl_2_bss_340140->_0068->models[i]._00->_18[j]->_14->_08;
                for (k = 0; k < lbl_2_data_2E8E4[file]; k++) {
                    tex->_0C[k + 1]._00 = j + frames[k];
                }
            }
        }
    }
}

// .text:0x00087350 size:0x304
void MenuViewInitModelTableClear(void) {
    s32 i;

    MenuViewInitModelTable();
    for (i = 0; i < lbl_2_bss_340140->_3078; i++) {
        lbl_2_bss_340140->_2D94[i]._04.x = 0.0f;
        lbl_2_bss_340140->_2D94[i]._04.y = 0.0f;
        lbl_2_bss_340140->_2D94[i]._04.z = 0.0f;
        lbl_2_bss_340140->_2D94[i]._10.x = 0.0f;
        lbl_2_bss_340140->_2D94[i]._10.y = 0.0f;
        lbl_2_bss_340140->_2D94[i]._10.z = 0.0f;
        lbl_2_bss_340140->_2D94[i]._26 = 0;
        lbl_2_bss_340140->_2D94[i]._00 = NULL;
        lbl_2_bss_340140->_0068->models[i]._6C = 0;
    }
}

// .text:0x00087118 size:0x238
void MenuViewInitModelTable(void) {
    lbl_2_bss_340140->_3078 = lbl_2_data_2E940[lbl_2_bss_33FBF5];
    lbl_2_bss_340140->_2D94 = _OSAllocFromHeap(32, lbl_2_bss_340140->_3078 * sizeof(Obj0DE0));
    lbl_2_bss_340140->_0068 = ActorObjectInitTable(lbl_2_bss_340140->_3078);
    MenuViewCreateModels(NULL, 0, lbl_2_bss_340140->_3078, NULL, 0);
}

// .text:0x00087114 size:0x4
void fn_2_87114(void) {}

// .text:0x000870D4 size:0x40
void fn_2_870D4(f32 x) {
    if (x) {
        lbl_2_bss_340140->_307A = 3;
    } else {
        lbl_2_bss_340140->_307A = 0;
    }
}

// .text:0x00086FEC size:0xE8
void MenuViewFrame(void) {
    Mtx44 proj;

    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    MenuLightsTransform();
    MenuViewUpdateModelFacing();
    UpdateMenuCamera(&lbl_2_bss_1A81D4.compact);
    PSMTXCopy(lbl_2_bss_1A81D4.compact.mtx, fn_80052768_getCamera(0)->view);
    GraphicAddToDrawList(0, &lbl_2_data_2E9B4[lbl_803CBBC0]);
    TeamSelectModelsAnimate(lbl_2_bss_340140->_0068, fn_80052768_getCamera(0)->view);
}

// .text:0x00086F40 size:0xAC
void MenuViewDrawModels(void) {
    Model0DE0* model;
    ModelTable0DE0* table;
    s32 i;

    for (i = 0; i < lbl_8036E548._0068->count; i++) {
        table = lbl_8036E548._0068;
        model = &table->models[i];
        if (model->_00 != NULL && table->models[i]._6C != 0) {
            if (lbl_8036E548._2D94[i]._00 != NULL) {
                lbl_8036E548._2D94[i]._00(i);
            }
            ActorObjectDraw(model, fn_80052768_getCamera(0)->view);
        }
    }
}

// .text:0x00086DCC size:0x174
void MenuViewLoadCameraPreset(void) {
    Mtx44 proj;

    lbl_2_bss_B2A5 = 0;
    lbl_2_bss_B2A4 = 0;
    lbl_2_bss_1A81D4.compact.pos.x = lbl_2_data_2E944[lbl_2_bss_33FBF5].pos.x;
    lbl_2_bss_1A81D4.compact.pos.y = lbl_2_data_2E944[lbl_2_bss_33FBF5].pos.y;
    lbl_2_bss_1A81D4.compact.pos.z = lbl_2_data_2E944[lbl_2_bss_33FBF5].pos.z;
    lbl_2_bss_1A81D4.compact.target.x = lbl_2_data_2E944[lbl_2_bss_33FBF5].target.x;
    lbl_2_bss_1A81D4.compact.target.y = lbl_2_data_2E944[lbl_2_bss_33FBF5].target.y;
    lbl_2_bss_1A81D4.compact.target.z = lbl_2_data_2E944[lbl_2_bss_33FBF5].target.z;
    C_MTXFrustum(proj, -0.175f, 0.175f, 0.25f, -0.25f, 1.0f, 512.0f);
    GXSetProjection(proj, GX_PERSPECTIVE);
    CullViewSetFrustum(0, -240.0f, 240.0f, -320.0f, 320.0f, -512.0f, -1.0f, 1280.0f);
    lbl_2_bss_1A81D4.compact._54 = 0;
    lbl_2_bss_1A81D4.compact._38 = 0.0f;
    lbl_2_bss_1A81D4.compact._30 = 0xC19F;
    lbl_2_bss_1A81D4.compact._32 = 0;
}

// .text:0x00086A80 size:0x34C
void MenuViewLightsInit(void) {
    GXColor white = { 255, 255, 255, 255 };
    GXColor blue = { 0, 0, 255, 255 };
    GXColor red = { 255, 0, 0, 255 };
    GXColor unused = { 255, 255, 255, 255 };

    LITAlloc(&lbl_2_bss_340140->_00AC[0]);
    LITAlloc(&lbl_2_bss_340140->_00AC[1]);
    LITAlloc(&lbl_2_bss_340140->_00AC[2]);
    LITAlloc(&lbl_2_bss_340140->_00AC[3]);

    LITInitAttn(lbl_2_bss_340140->_00AC[0], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(lbl_2_bss_340140->_00AC[0], 5.0f, 0.0f, 5.0f);
    LITInitDir(lbl_2_bss_340140->_00AC[0], 0.0f, 0.0f, 0.0f);
    LITInitColor(lbl_2_bss_340140->_00AC[0], red);
    LITInitDir(lbl_2_bss_340140->_00AC[0], -5.0f, 0.0f, -5.0f);

    LITInitAttn(lbl_2_bss_340140->_00AC[1], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(lbl_2_bss_340140->_00AC[1], -5.0f, 5.0f, 0.0f);
    LITInitDir(lbl_2_bss_340140->_00AC[1], 0.0f, 0.0f, 0.0f);
    LITInitColor(lbl_2_bss_340140->_00AC[1], blue);

    LITInitAttn(lbl_2_bss_340140->_00AC[2], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(lbl_2_bss_340140->_00AC[2], 0.0f, 0.0f, 5.0f);
    LITInitDir(lbl_2_bss_340140->_00AC[2], 0.0f, 0.0f, 0.0f);
    LITInitColor(lbl_2_bss_340140->_00AC[2], white);

    LITInitAttn(lbl_2_bss_340140->_00AC[3], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    LITInitPos(lbl_2_bss_340140->_00AC[3], 0.0f, 0.0f, -5.0f);
    LITInitDir(lbl_2_bss_340140->_00AC[3], 0.0f, 0.0f, 0.0f);
    LITInitColor(lbl_2_bss_340140->_00AC[3], white);
}

// .text:0x00086A0C size:0x74
void MenuViewLightsTransform(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        LITXForm(lbl_2_bss_340140->_00AC[i], fn_80052768_getCamera(0)->view);
    }
}

// .text:0x000869B4 size:0x58
void MenuViewClearModelStates(void) {
    s32 i;

    for (i = 0; i < lbl_2_bss_340140->_3078; i++) {
        Obj0DE0* obj = &lbl_2_bss_340140->_2D94[i];

        obj->_04.x = 0.0f;
        obj->_04.y = 0.0f;
        obj->_04.z = 0.0f;
        obj->_10.x = 0.0f;
        obj->_10.y = 0.0f;
        obj->_10.z = 0.0f;
    }
}

// .text:0x000868C8 size:0xEC
void MenuViewUpdateFirstModelFacing(void) {
    Vec pos;
    Vec delta;
    Obj0DE0* obj = lbl_2_bss_340140->_2D94;

    memcpy(&pos, &obj->_04, sizeof(Vec));
    PSVECSubtract(&pos, &lbl_2_data_2E9D0, &delta);
    delta.x *= -1.0f;
    delta.z *= -1.0f;
    if (delta.x != 0.0f || delta.z != 0.0f) {
        lbl_2_bss_B29C = MenuAtan2Safe(delta.z, delta.x);
    }
    memcpy(&lbl_2_data_2E9D0, &obj->_04, sizeof(Vec));
    obj->_04.x = pos.x;
    obj->_04.y = pos.y;
    obj->_04.z = pos.z;
    obj->_10.x = lbl_2_data_2E9C4.x;
    obj->_10.y = lbl_2_bss_B29C;
    obj->_10.z = lbl_2_data_2E9C4.z;
}

// .text:0x00086470 size:0x458
void MenuViewUpdateModelFacing(void) {
    Vec pos;
    Vec delta;
    Obj0DE0* obj;
    s32 i;

    for (i = 0; i < lbl_2_bss_340140->_3078; i++) {
        obj = &lbl_2_bss_340140->_2D94[i];
        memcpy(&pos, &obj->_04, sizeof(Vec));
        PSVECSubtract(&pos, &lbl_2_data_2E9E8, &delta);
        delta.x *= -1.0f;
        delta.z *= -1.0f;
        if (delta.x != 0.0f || delta.z != 0.0f) {
            lbl_2_bss_B2A0 = MenuAtan2Safe(delta.z, delta.x);
        }
        memcpy(&lbl_2_data_2E9E8, &obj->_04, sizeof(Vec));
        obj->_04.x = pos.x;
        obj->_04.y = pos.y;
        obj->_04.z = pos.z;
        obj->_10.x = lbl_2_data_2E9DC.x;
        obj->_10.y = lbl_2_data_2E9DC.y;
        obj->_10.z = lbl_2_data_2E9DC.z;
        if (lbl_2_bss_33FBF5 == 0) {
            placeInGrid(i, &pos, 5, 0.79f, 0.614f);
        } else if (lbl_2_bss_33FBF5 == 1) {
            placeInGrid(i, &pos, 6, 0.75f, 0.69f);
        } else if (lbl_2_bss_33FBF5 == 2) {
            placeInGrid(i, &pos, 5, 0.89f, 0.544f);
        } else {
            placeInGrid(i, &pos, 6, 0.742f, 0.542f);
        }
        CTRLSetRotation(&lbl_2_bss_340140->_0068->models[i].control, 57.295776f * lbl_2_data_2E9DC.x,
                        57.295776f * lbl_2_data_2E9DC.y, 57.295776f * lbl_2_data_2E9DC.z);
        lbl_2_bss_340140->_0068->models[i]._6C = lbl_2_bss_33FBF0[i];
    }
}

// .text:0x00085D6C size:0x704
void UpdateMenuCamera(MenuView* camera) {
    switch (lbl_2_bss_B2A5) {
    case 0:
        MenuCameraViewInitOrbit(camera);
        break;
    case 1:
        MenuCamPadOrbit(camera);
        break;
    case 2:
        MenuCameraViewPadOrbit(camera);
        break;
    }
    ViewMtxApplyAspect(camera->mtx, camera->mtx);
}

// .text:0x00085AC0 size:0x2AC
void MenuCamPadOrbit(MenuView* camera) {
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec angles;
    Vec dir = { 0.0f, 0.0f, 1.0f };
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    f32 c;
    f32 s;

    if (!(lbl_803C77B8[0].held & PAD_TRIGGER_Z)) {
        camera->_30 -= lbl_803C77B8[0].sticks.substickY;
        camera->_32 += lbl_803C77B8[0].sticks.substickX;
        camera->_34 = lbl_803C77B8[0].sticks.stickX / -256.0f;
        camera->_38 = lbl_803C77B8[0].sticks.stickY / 256.0f;
        camera->pos.y += lbl_803C77B8[0].analog.triggerRight / 1024.0f;
        camera->pos.y -= lbl_803C77B8[0].analog.triggerLeft / 1024.0f;
    }
    angles.x = camera->_30;
    angles.y = camera->_32;
    angles.z = 0.0f;
    PSVECScale(&angles, 0.0000958738f, &angles);
    PSMTXRotRad(rotX, 'X', angles.x);
    PSMTXRotRad(rotY, 'Y', angles.y);
    s = rotY[0][2];
    c = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &dir, &camera->target);
    camera->pos.x += camera->_38 * s - camera->_34 * c;
    camera->pos.z += camera->_38 * c + camera->_34 * s;
    camera->target.x += camera->pos.x;
    camera->target.y += camera->pos.y;
    camera->target.z += camera->pos.z;
    makeLookAtMatrix(camera->mtx, &camera->pos, &up, &camera->target);
}

// .text:0x000858A4 size:0x21C
void MenuCameraViewPadOrbit(MenuView* camera) {
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec angles;
    Vec dir = { 0.0f, 0.0f, 1.0f };
    Mtx rotX;
    Mtx rotY;
    Mtx rot;

    if (!(lbl_803C77B8[0].held & PAD_TRIGGER_Z)) {
        camera->_30 -= lbl_803C77B8[0].sticks.substickY;
        camera->_32 += lbl_803C77B8[0].sticks.substickX;
        camera->_38 += lbl_803C77B8[0].sticks.stickY / 256.0f;
        camera->target.y += lbl_803C77B8[0].analog.triggerRight / 1024.0f;
        camera->target.y -= lbl_803C77B8[0].analog.triggerLeft / 1024.0f;
    }
    angles.x = camera->_30;
    angles.y = camera->_32;
    angles.z = 0.0f;
    PSVECScale(&angles, 0.0000958738f, &angles);
    PSMTXRotRad(rotX, 'X', angles.x);
    PSMTXRotRad(rotY, 'Y', angles.y);
    PSMTXConcat(rotX, rotY, rot);
    dir.z = -camera->_38;
    PSMTXMultVec(rot, &dir, &dir);
    PSVECAdd(&dir, &camera->target, &camera->pos);
    PSMTXMultVec(rot, &up, &dir);
    makeLookAtMatrix(camera->mtx, &camera->pos, &dir, &camera->target);
}

// .text:0x0008563C size:0x268
void MenuCameraViewInitOrbit(MenuView* camera) {
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec angles;
    Vec dir = { 0.0f, 0.0f, 1.0f };
    Mtx rotX;
    Mtx rotY;
    Mtx rot;
    f32 c;
    f32 s;

    camera->_30 = 0xC19F;
    camera->_32 = 0;
    camera->_34 = 0.0f;
    camera->_38 = 0.0f;
    angles.x = camera->_30;
    angles.y = camera->_32;
    angles.z = 0.0f;
    PSVECScale(&angles, 0.0000958738f, &angles);
    PSMTXRotRad(rotX, 'X', angles.x);
    PSMTXRotRad(rotY, 'Y', angles.y);
    s = rotY[0][2];
    c = rotY[0][0];
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &dir, &camera->target);
    camera->pos.x += camera->_38 * s - camera->_34 * c;
    camera->pos.z += camera->_38 * c + camera->_34 * s;
    camera->target.x += camera->pos.x;
    camera->target.y += camera->pos.y;
    camera->target.z += camera->pos.z;
    camera->pos.x = lbl_2_data_2E944[lbl_2_bss_33FBF5].pos.x;
    camera->pos.y = lbl_2_data_2E944[lbl_2_bss_33FBF5].pos.y;
    camera->pos.z = lbl_2_data_2E944[lbl_2_bss_33FBF5].pos.z;
    camera->target.x = lbl_2_data_2E944[lbl_2_bss_33FBF5].target.x;
    camera->target.y = lbl_2_data_2E944[lbl_2_bss_33FBF5].target.y;
    camera->target.z = lbl_2_data_2E944[lbl_2_bss_33FBF5].target.z;
    makeLookAtMatrix(camera->mtx, &camera->pos, &up, &camera->target);
}
