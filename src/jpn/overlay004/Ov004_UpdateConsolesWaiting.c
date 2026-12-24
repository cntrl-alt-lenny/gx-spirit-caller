#include "../game/ov004_core.h"

/* While this console waits, the list shows nobody but the player. */
void Ov004_UpdateConsolesWaiting(void) {
    ConnectScene *scene = &gOv004_Scene;
    int i;

    scene->pressed = 0;
    scene->isReturnPressed = 0;
    scene->requestPressed = -1;
    if (scene->slide <= 256) {
        return;
    }
    scene->list[0].kind = ROW_SELF;
    scene->list[0].language = gSave.nameLanguage;
    scene->list[0].looks = gSave.looks;
    strcpy((char *)scene->list[0].name.text, data_021058a9);
    for (i = 1; i < LIST_ROWS; i++) {
        scene->list[i].kind = ROW_EMPTY;
    }
    scene->scroll = 0;
    switch (scene->step) {
    case STEP_WAIT:
        if (scene->isOpponentKnown != 0) {
            ++scene->step;
            return;
        }
        if (scene->slide != 512) {
            return;
        }
        scene->pressed = Ov004_ReadConsolesWaitButton();
        scene->isReturnPressed = Ov004_ReadConsolesReturn();
        return;
    case STEP_REQUEST:
        if (Wireless_IsConnected() == 0) {
            scene->isOpponentKnown = 0;
            --scene->step;
            return;
        }
        if (scene->slide == 512 && scene->requestFrames == 5) {
            Ov004_ReadRequestButtons();
        }
        return;
    }
}
