#include "../game/ov004_core.h"

/* While the player waits, the list shows nobody else. */
void Ov004_UpdateFriendsWaiting(void) {
    ConnectScene *scene = &gOv004_Scene;
    int i;

    scene->pressed = 0;
    scene->isReturnPressed = 0;
    scene->requestPressed = -1;
    if (scene->slide > 256) {
        scene->list[0].kind = ROW_SELF;
        scene->list[0].language = gSave.nameLanguage;
        scene->list[0].looks = gSave.looks;
        strcpy((char *)scene->list[0].name.text, data_021058a9);
        for (i = 1; i < LIST_ROWS; i++) {
            scene->list[i].kind = ROW_EMPTY;
        }
        scene->scroll = 0;
        if (scene->slide == 512) {
            scene->pressed = Ov004_ReadFriendsWaitButton();
            scene->isReturnPressed = Ov004_ReadFriendsReturn();
        }
    }
}
