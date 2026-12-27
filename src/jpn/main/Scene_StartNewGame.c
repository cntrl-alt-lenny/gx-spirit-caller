#include "../game/scene.h"

void Scene_StartNewGame(void) {
    gSharedState.mode = 6;
    gSharedState.result = 1;
    Scene_Push();
    gSharedState.mode = 3;
}
