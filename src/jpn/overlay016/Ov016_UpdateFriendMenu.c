#include "../game/ov016_core.h"

/* Second step, once a frame: the menu with its pages, and the sprites. */
int Ov016_UpdateFriendMenu(void) {
    int done = Ov016_UpdateMenu(&gOv016_Menu);

    Ov016_AddMenuSprites(&gOv016_Menu);
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    return done;
}
