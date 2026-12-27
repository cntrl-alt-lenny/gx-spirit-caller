#include "game/scene.h"

void Scene_StartNext(void) {
    gSharedState.mode++;
    data_02102c60.callback = Scene_RequestByMode(gSharedState.mode);
    gSharedState.step = 0;
    gSharedState.part = 0;
    gSharedState.unkb74 = 0;
    gSharedState.unkb78 = 0;
}
