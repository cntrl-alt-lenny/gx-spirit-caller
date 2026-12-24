/* JPN: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_DrawFriendsButton(void) {
    ConnectScene *scene = &gOv004_Scene;

    Ov004_DrawSprite(&gOv004_Scene.sprites, ENGINE_SUB, 36, 3, 2, scene->pressed + 9);
    Ov004_DrawFriendsText(50, 10, 0, 3, 128);
    if (scene->cursor >= 0) {
        return;
    }
    Ov004_DrawFriendsCursor(36, 3, 157, 26);
}
