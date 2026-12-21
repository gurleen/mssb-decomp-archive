#include "static/model_work.h"
#include "static/static_80023B90.h"
#include "static/scene.h"

// The scene fader follows the model state in the main executable.
SceneState lbl_8037169C;
ModelWork lbl_8036E548;
ModelActor lbl_8036C4FC[13];

// MWLD includes the actor backup and model state in the size of the
// first common allocation. Four bytes after the lights remain unidentified.
#ifdef __MWERKS__
__declspec(export) u8 lbl_8036735C[sizeof(lbl_8036C4FC) + sizeof(lbl_8036E548)];
__declspec(export)
#endif
u8 lbl_80367358[4];
LightPos lbl_80367318[4];
