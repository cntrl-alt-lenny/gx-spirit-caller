#include "ov004_wifi_task.h"

/* Also leaves for the deck construction, which the menu offers. */
void Ov004_LeaveForDuelOrDeck(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (!isNew) {
        return;
    }
    Ov004_MergeFriends(0);
    if (gOv004_Scene.chosen == SEARCH_MENU_DECK) {
        Ov004_SetNextScreen(SCREEN_DECK);
    } else {
        Ov004_SetNextScreen(SCREEN_DUEL);
    }
    Task_EndNode(&task->node);
}
