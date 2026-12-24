/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "ov004_wifi_task.h"

extern int data_0219b1fc;
#define WIFI_TIME 144000                    /* 40 minutes, in frames */

/* Prepares the duel, and exchanges the decks. */
void Ov004_ExchangeWithOpponent(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        int me;

        data_0219b1fc = 1;
        me = func_02046a58() ? 1 : 0;
        gSharedState.player = me;
        data_02104c0c[me] = 0;
        data_02104c0c[1 - me] = 2;
        gSharedState.duelStep = 0;
        gSharedState.duelType = gOv004_Scene.settings[SEARCH_DUEL_TYPE];
        gSharedState.timedDuel = 1;
        gSharedState.timeLimit = gSharedState.duelType == 0 ? -1 : WIFI_TIME;
        gSharedState.unkbc4[0] = 0;
        gSharedState.unkbc4[1] = 0;
        gSharedState.unkbbc[0] = 0;
        gSharedState.unkbbc[1] = 0;
        gSharedState.firstPlayer = 2;
        data_02104b98[me] = gSave.nameLanguage;
        strcpy(data_02104b9a[me], data_021058a9);
        Duel_SetDeck(me, data_0210596c);
        if (func_02046a58() != 0) {
            Ov004_SendPlayerDataWifi(PACKET_PLAYER);
        }
    }
    if (func_02046a74() < 2) {
        SetState(task, WIFI_ERROR);
        return;
    }
    if (gOv004_Scene.answer == 0) {
        return;
    }
    Ov004_WaitThenGoTo(task, WIFI_LEAVE_FOR_DUEL, 120);
}
