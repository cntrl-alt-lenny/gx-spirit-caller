#include "ov004_wifi_task.h"

/* Returns to the menu when A is pressed. The European version waits until its dialog is closed. */
void Ov004_WaitThenGoToMenu(WifiTask *task) {
    TakeIsNew(task);
    if (!(gKeys.pressed & KEY_A)) {
        return;
    }
    SetState(task, WIFI_SEARCH_MENU);
}
