#include "../game/ov004_core.h"

/* The button in the upper right corner of the lower screen, or the Y Button. */
void Ov004_ReadNextPage(void) {
    ConnectScene *scene = &gOv004_Scene;
    int startX, startY, x, y;

    if (!CardText_Update()) {
        return;
    }
    if (!CardText_IsEnabled()) {
        return;
    }
    if (!CardText_HasMore()) {
        return;
    }
    if (gKeys.pressed & KEY_Y) {
        scene->pressedPart = 1;
        CardText_TurnPage();
        return;
    }
    if (Touch_IsHeld() == 0 && Touch_IsReleased() == 0) {
        return;
    }
    Touch_GetStartPoint(&startX, &startY);
    Touch_GetPoint(&x, &y);
    if (!(startY < 20 && y < 20)) {
        return;
    }
    if (!(startX >= 227 && x >= 227)) {
        return;
    }
    scene->pressedPart = 1;
    if (Touch_IsReleased() == 0) {
        return;
    }
    CardText_TurnPage();
}
