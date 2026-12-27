#include "../game/ov004_core.h"

int Ov004_ReadMenuReturn(void) {
    ConnectScene *scene = &gOv004_Scene;
    int isPressed = 0;
    int x, y;

    if (scene->fade != 0) {
        return isPressed;
    }
    if (scene->step != STEP_MENU) {
        return isPressed;
    }
    if (scene->decided != 0) {
        return isPressed;
    }
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetPoint(&x, &y);
        if (x >= 228 && x < 254 && y >= 2 && y < 30) {
            isPressed = 1;
            if (Touch_IsReleased() != 0) {
                Wireless_RequestReset();
                scene->isLeaving = isPressed;
                scene->nextScreen = SCREEN_LIST;
                Sound_PlayEffect(SOUND_RETURN, -1, 0, isPressed);
            }
        }
    } else if ((gKeys.pressed & KEY_B) && scene->decided == 0) {
        isPressed = 1;
        Wireless_RequestReset();
        scene->isLeaving = isPressed;
        scene->nextScreen = SCREEN_LIST;
        Sound_PlayEffect(SOUND_RETURN, -1, 0, isPressed);
    }
    return isPressed;
}
