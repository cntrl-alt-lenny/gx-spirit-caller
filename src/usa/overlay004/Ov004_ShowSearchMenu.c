#include "../game/ov004_core.h"

void Ov004_ShowSearchMenu(int isShown) {
    ConnectScene *scene = &gOv004_Scene;
    int step = scene->step;

    if (isShown != 0) {
        if (step < STEP_SEARCH_COMING) {
            scene->cursor = -1;
            scene->step = STEP_SEARCH_COMING;
        }
        scene->chosen = 0;
        return;
    }
    if (step == STEP_SEARCH_OFF) {
        return;
    }
    scene->step = STEP_SEARCH_GOING;
    scene->transition = 0;
}
