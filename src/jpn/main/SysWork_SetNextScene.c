#include "../game/scene.h"
#include "../game/system_calls.h"

void SysWork_SetNextScene(int scene) {
    SAVED_SYSTEM()->event.nextScene = scene;
}
