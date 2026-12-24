#include "../game/ov016_core.h"

/* Second step, once a frame: the menu with its pages, and the sprites. */
int Ov016_UpdateFriendMenu(void) {
    int done = Ov016_UpdateMenu(&gOv016_Menu);

    Ov016_AddMenuSprites(&gOv016_Menu);
    func_02005e04(ENGINE_MAIN);
    func_02005e04(ENGINE_SUB);
    func_02005c84(ENGINE_MAIN);
    func_02005c84(ENGINE_SUB);
    return done;
}
