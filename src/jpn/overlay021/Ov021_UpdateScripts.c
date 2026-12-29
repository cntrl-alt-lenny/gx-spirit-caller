#include "../game/object_model.h"
#include "../game/ov021_core.h"

/* Object3d_Update  moves the animations of the 3D objects on */

int Ov021_UpdateScripts(void) {
    ScriptPlayer_Update();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Update();
    }
    return 1;
}
