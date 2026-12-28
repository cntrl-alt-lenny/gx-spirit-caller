#include "../game/scene.h"

/* From some scene modes, goes back to the saved scene at once and returns 1. */
int Scene_ReturnToPrevious(void) {
    SharedState *shared = &gSharedState;

    switch (shared->mode) {
    case 22:
    case 28:
    case 32:
    case 52:
    case 54:
        shared->mode = Scene_Pop();
        gSceneCallback.callback = Scene_RequestByMode(shared->mode);
        Scene_SetFunction(Scene_Run);
        shared->unkb68 = 0;
        return 1;
    }
    return 0;
}
