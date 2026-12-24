#include "ov004_wifi_task.h"

#define CANCELLED_FRAMES 120

/* "You cancelled." goes away by itself, or with the A Button. */
void Ov004_SayCancelled(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        char *text = GameText_Get(TEXT_CANCELLED);
        ConnectScene *scene;
        int screen;

        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_NO_BUTTON);
        scene = &gOv004_Scene;
        screen = scene->screen;
        if (screen == SCREEN_LIST) {
            scene->chosen = -1;
        }
    }
    if (task->frame < CANCELLED_FRAMES) {
        if ((gKeys.pressed & KEY_A) == 0) {
            return;
        }
    }
    Ov004_CloseDialog(&gOv004_Dialog);
    Ov004_ClosePanel(PLAYER_SELF);
    SetState(task, WIFI_SEARCH_MENU);
}
