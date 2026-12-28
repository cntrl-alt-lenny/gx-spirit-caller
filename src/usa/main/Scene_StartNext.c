#include "../game/scene.h"

/* Moves to the next scene mode: looks up its callback and clears the step counters. */
void Scene_StartNext(void) {
    gSharedState.mode++;
    gSceneCallback.callback = Scene_RequestByMode(gSharedState.mode);
    gSharedState.step = 0;
    gSharedState.part = 0;
    gSharedState.unkb74 = 0;
    gSharedState.unkb78 = 0;
}
