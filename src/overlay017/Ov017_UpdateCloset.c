#include "game/ov017_core.h"

/* Second step, once a frame: both screens and their sprites. */
int Ov017_UpdateCloset(void) {
    int menuDone = Ov017_UpdateMenu(&gOv017_Menu);
    int done = Ov017_UpdatePlayer(&gOv017_Player);

    Ov017_AddMenuSprites(&gOv017_Menu);
    Ov017_AddPlayerSprites(&gOv017_Player);
    done = (menuDone != 0 && done != 0);
    func_02005e20(ENGINE_MAIN);
    func_02005e20(ENGINE_SUB);
    func_02005ca0(ENGINE_MAIN);
    func_02005ca0(ENGINE_SUB);
    return done;
}
