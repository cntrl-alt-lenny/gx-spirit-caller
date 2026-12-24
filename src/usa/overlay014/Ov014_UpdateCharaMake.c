#include "../game/ov014_core.h"

/* Second step: one frame of the menu and the character. */
int Ov014_UpdateCharaMake(void) {
    int menuDone, playerDone;
    int done;

    if (gOv014_Scene.nameFirst != 0) {
        return 1;
    }
    menuDone = Ov014_UpdateMenu(&gOv014_Menu);
    playerDone = Ov014_UpdatePlayer(&gOv014_Player);
    Ov014_AddMenuSprites(&gOv014_Menu);
    Ov014_AddPlayerSprites(&gOv014_Player);
    done = (menuDone != 0 && playerDone != 0) ? 1 : 0;
    if (done) {
        gOv014_Scene.step = STEP_UPDATE;
    }
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    return done;
}
