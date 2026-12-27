#include "../game/ov004_core.h"

int Ov004_ReadOldGameReturn(void) {
    ConnectScene *scene = &gOv004_Scene;
    int isPressed = 0;
    int x, y;

    if (scene->fade != 0) {
        return isPressed;
    }
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetPoint(&x, &y);
        if (x >= 224 && x < 250 && y >= 164 && y < 190) {
            isPressed = 1;
            if (Touch_IsReleased() != 0) {
                Wireless_RequestReset();
                scene->isLeaving = isPressed;
                scene->nextScreen = SCREEN_LIST;
                Sound_PlayEffect(SOUND_RETURN, -1, 0, isPressed);
            }
        }
    } else if (gKeys.pressed & KEY_B) {
        isPressed = 1;
        Wireless_RequestReset();
        scene->isLeaving = isPressed;
        scene->nextScreen = SCREEN_LIST;
        Sound_PlayEffect(SOUND_RETURN, -1, 0, isPressed);
    }
    return isPressed;
}
