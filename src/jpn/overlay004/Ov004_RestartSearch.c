#include "../game/ov004_core.h"

/* After a request that led to nothing. */
void Ov004_RestartSearch(void) {
    ConnectScene *scene = &gOv004_Scene;
    unsigned short *map;
    int isDialogOpen;

    scene->pressed = 0;
    scene->isReturnPressed = 0;
    if (Wh_GetState() != 0) {
        Wireless_Search();
        Wireless_SetActivity(LINK_NOTHING);
    } else {
        Wireless_RequestStop();
    }
    isDialogOpen = gOv004_Dialog.state ? 1 : 0;
    if (isDialogOpen == 0) {
        if (Wh_GetState() != 0) {
            scene->step = STEP_LOOK;
        } else {
            scene->nextScreen = SCREEN_LEAVE;
        }
        PLAY_SOUND(SOUND_RETURN);
    }
    if (scene->requestFrames == 0) {
        return;
    }
    map = G2S_GetBG2ScrPtr();
    MIi_CpuClearFast(0, map + REQUEST_MAP / sizeof(*map), REQUEST_MAP_SIZE);
    scene->requestFrames = 0;
    scene->isOpponentKnown = 0;
}
