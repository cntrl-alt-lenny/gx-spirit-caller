#include "../game/scene.h"

void Scene_Reset(void) {
    gSave.sceneStack.depth = 0;
    data_02102b80.callback = 0;
    gSharedState.mode = 0;
    Scene_SetFunction(Scene_Run);
}
