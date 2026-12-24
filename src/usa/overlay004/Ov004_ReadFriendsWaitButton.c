#include "../game/ov004_core.h"

/* Also with the Y Button, or with the A Button while the player waits. */
int Ov004_ReadFriendsWaitButton(void) {
    ConnectScene *scene = &gOv004_Scene;
    int isPressed = 0;
    int x, y, startY;

    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY < 32 && y < 30 && x >= 36 && x < 193) {
            isPressed = 1;
            scene->cursor = isPressed - 2;
            if (Touch_IsReleased() != 0) {
                Ov004_SwitchFriendsWaiting();
            }
        }
    } else {
        u32 keys = gKeys.pressed;

        if ((keys & KEY_Y) || ((keys & KEY_A) && scene->slide == 512)) {
            isPressed = 1;
            scene->cursor = isPressed - 2;
            Ov004_SwitchFriendsWaiting();
        }
    }
    return isPressed;
}
