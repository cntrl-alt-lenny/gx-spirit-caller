#include "../game/ov004_core.h"

int Ov004_ReadFriendMenuReturn(void) {
    ConnectScene *scene = &gOv004_Scene;
    int isPressed = 0;
    int leaves = 0;

    if (scene->fade != 0) {
        return 0;
    }
    if (scene->step != STEP_MENU) {
        return 0;
    }
    if (scene->decided != 0) {
        return 0;
    }
    if (Touch_IsHeld() != 0 || Touch_IsReleased() != 0) {
        int x, y;

        Touch_GetPoint(&x, &y);
        if (x >= 228 && x < 254 && y >= 2 && y < 30) {
            isPressed = 1;
            if (Touch_IsReleased() != 0) {
                leaves = isPressed;
            }
        }
    } else if (gKeys.pressed & KEY_B) {
        if (scene->decided == 0) {
            isPressed = 1;
            leaves = isPressed;
        }
    }
    if (leaves != 0 && scene->isLeaving == 0) {
        u16 packet[2];
        int one = 1;                    /* also SCREEN_MENU */

        scene->isLeaving = one;
        packet[0] = PACKET_DECIDED;
        packet[1] = (u16)(NO_CHOICE + 1 - one);
        Link_Send(CHANNEL_MENU, packet, sizeof(packet));
        Ov004_SetNextScreen(one);
        Sound_PlayEffect(SOUND_RETURN, -1, 0, one);
    }
    return isPressed;
}
