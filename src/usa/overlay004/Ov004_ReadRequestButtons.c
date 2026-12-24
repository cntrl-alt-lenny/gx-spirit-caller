#include "../game/ov004_core.h"

/* "Accept" is on the left, "Refuse" on the right. The cursor is 0 or 1 here. */
void Ov004_ReadRequestButtons(void) {
    ConnectScene *scene = &gOv004_Scene;
    int x, y, startY;

    scene->requestPressed = 0;
    if (scene->cursor < 0) {
        scene->cursor = 0;
    }
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY < 32) {
            return;
        }
        y += scene->scroll;
        if (y < 99 || y >= 123) {
            return;
        }
        if (x >= 9 && x < 112) {
            scene->requestPressed = 1;
            scene->cursor = 0;
            if (Touch_IsReleased() != 0) {
                Ov004_AcceptRequest();
            }
        }
        if (x >= 117 && x < 220) {
            scene->requestPressed = 2;
            scene->cursor = 1;
            if (Touch_IsReleased() != 0) {
                Ov004_RefuseRequest();
            }
        }
    } else {
        if (scene->cursor == 0 && (gKeys.pressed & KEY_A)) {
            scene->requestPressed = 1;
            Ov004_AcceptRequest();
        } else if ((gKeys.pressed & KEY_B) ||
                   (scene->cursor == 1 && (gKeys.pressed & KEY_A))) {
            scene->requestPressed = 2;
            scene->cursor = 1;
            Ov004_RefuseRequest();
        } else if (gKeys.pressed & KEY_LEFT) {
            scene->cursor = 0;
        } else if (gKeys.pressed & KEY_RIGHT) {
            scene->cursor = 1;
        }
    }
}
