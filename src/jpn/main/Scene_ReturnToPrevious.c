#include "../game/scene.h"

int Scene_ReturnToPrevious(void) {
    SharedState *shared = &gSharedState;

    switch (shared->mode) {
    case 0x16:
    case 0x1c:
    case 0x20:
    case 0x34:
    case 0x36:
        shared->mode = Scene_Pop();
        data_02102b80.callback = Scene_RequestByMode(shared->mode);
        Scene_SetFunction(Scene_Run);
        shared->unkb68 = 0;
        return 1;
    }
    return 0;
}
