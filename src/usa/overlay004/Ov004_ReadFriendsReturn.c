#include "../game/ov004_core.h"

int Ov004_ReadFriendsReturn(void) {
    ConnectScene *scene = &gOv004_Scene;
    int isPressed = 0;
    int x, y, startY;

    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        Touch_GetStartPoint(&x, &startY);
        Touch_GetPoint(&x, &y);
        if (startY < 32 && y < 30 && x >= 228 && x < 254) {
            isPressed = 1;
            if (Touch_IsReleased() != 0) {
                scene->nextScreen = isPressed;          /* SCREEN_MENU */
                Sound_PlayEffect(SOUND_RETURN, -1, 0, isPressed);
            }
        }
    } else if (gKeys.pressed & KEY_B) {
        isPressed = 1;
        scene->nextScreen = isPressed;
        Sound_PlayEffect(SOUND_RETURN, -1, 0, isPressed);
    }
    return isPressed;
}
