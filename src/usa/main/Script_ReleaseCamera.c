#include "../game/script_objects.h"

extern int Script_FreeCameraMotions(ScriptCamera *);

int Script_ReleaseCamera(ScriptCamera *camera) {
    if (camera->state.pc == 0) {
        return 0;
    }
    camera->state.pc = 0;
    Script_FreeCameraMotions(camera);
    return 1;
}
