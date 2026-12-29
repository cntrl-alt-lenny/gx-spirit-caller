#include "ov004_wifi_task.h"

/* Exchanges the decks again for the next duel of a match. */
void Ov004_ExchangeForNextDuel(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        char *text = GameText_Get(TEXT_WAITING_FOR_OPPONENT);

        Ov004_OpenDialog(&gOv004_Dialog, text, DIALOG_NO_BUTTON);
        if (Dwc_GetLocalPlayerId() != 0) {
            Ov004_SendPlayerDataWifi(PACKET_PLAYER);
        }
    }
    if (Dwc_GetPlayerCount() < 2) {
        SetState(task, WIFI_ERROR);
        return;
    }
    if (gOv004_Scene.answer == 0) {
        return;
    }
    Ov004_CloseDialog(&gOv004_Dialog);
    Ov004_WaitThenGoTo(task, WIFI_LEAVE_FOR_DUEL_OR_DECK, 120);
}
