#include "../game/ov004_core.h"

static inline _Bool IsOpen(void) {
    return gOv004_Dialog.state != DIALOG_CLOSED;
}

int Ov004_RunFriends(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->screen == scene->nextScreen) {
        if (IsOpen() == 0) {
            if (scene->isWaiting != 0) {
                Ov004_UpdateFriendsWaiting();
                Ov004_ShowFriendsStatus(STATUS_WAITING);
            } else {
                Ov004_ReadFriends();
            }
        }
    }
    Ov004_DrawFriends();
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 0, 0, 2, 31);
    Ov004_DrawFriendsButton();
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 228, 3, 2, scene->isReturnPressed);
    Ov004_PulsePalette(DB_OBJ_PALETTE(1) + 12, &scene->cursorPalette[12], 4, 0x00600100);
    return 0;
}
