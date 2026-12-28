#include <nitro/g3.h>

#include "../game/script_objects.h"

int Script_SetClearColour(ScriptCamera *camera) {
    G3X_SetClearColor(camera->clearColour, camera->clearAlpha, 0x7fff, 0x3f, 0);
    return 1;
}
