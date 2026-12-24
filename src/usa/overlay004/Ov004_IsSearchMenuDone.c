#include "../game/ov004_core.h"

int Ov004_IsSearchMenuDone(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->chosen != 0 || scene->step == STEP_SEARCH_OFF) {
        return 1;
    }
    return 0;
}
