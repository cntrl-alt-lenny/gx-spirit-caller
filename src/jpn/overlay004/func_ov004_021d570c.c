#include "ov004_wifi_task.h"

/* Returns to the menu when A is pressed. */
void Ov004_WaitThenGoToMenu(WifiTask *task) {
    TakeIsNew(task);
    if (!(gKeys.pressed & KEY_A)) {
        return;
    }
    SetState(task, WIFI_SEARCH_MENU);
}
