#include "game/object_model.h"
#include "game/ov021_core.h"

int Ov021_UpdateScripts(void) {
    ScriptPlayer_Update();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Update();
    }
    return 1;
}
