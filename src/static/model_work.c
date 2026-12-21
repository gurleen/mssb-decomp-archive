#include "static/model_work.h"
#include "static/static_80023B90.h"
#include "static/scene.h"

// The scene fader follows the model state in the main executable.
SceneState lbl_8037169C;
ModelWork lbl_8036E548;
ModelActor lbl_8036C4FC[13];

// No known references between the four lights and the actor backup.
#ifdef __MWERKS__
__declspec(export)
#endif
u8 lbl_80367358[0x51A4];
LightPos lbl_80367318[4];
