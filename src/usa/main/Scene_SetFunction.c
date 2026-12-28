#include "../game/scene.h"

/* Sets the function the main loop runs each frame and clears the step counters. */
void Scene_SetFunction(SceneStep scene) {
    gSharedState.scene = scene;
    gSharedState.step = 0;
    gSharedState.part = 0;
    gSharedState.unkb74 = 0;
    gSharedState.unkb78 = 0;
}
