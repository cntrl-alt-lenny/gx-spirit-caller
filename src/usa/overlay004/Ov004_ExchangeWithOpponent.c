#include "../game/ov004_setup_state.h"
#include "ov004_wifi_task.h"

#define WIFI_TIME 144000                    /* 40 minutes, in frames */
/* The values that ov003_core.h names */
#define CONTROL_PLAYER 0                    /* gDuelPlayerControls: this console */
#define CONTROL_REMOTE 2                    /* the other console */
#define FIRST_PLAYER_WINNER 2               /* gSharedState.firstPlayer: rock, paper, scissors */

/* Prepares the duel, and exchanges the decks. */
void Ov004_ExchangeWithOpponent(WifiTask *task) {
    int isNew;

    isNew = TakeIsNew(task);
    if (isNew) {
        int me;

        gWifiExchangeStarted = 1;
        me = Dwc_GetLocalPlayerId() ? 1 : 0;
        gSharedState.player = me;
        gDuelPlayerControls[me] = CONTROL_PLAYER;
        gDuelPlayerControls[1 - me] = CONTROL_REMOTE;
        gSharedState.duelStep = 0;
        gSharedState.duelType = gOv004_Scene.settings[SEARCH_DUEL_TYPE];
        gSharedState.timedDuel = 1;
        gSharedState.timeLimit = gSharedState.duelType == 0 ? -1 : WIFI_TIME;
        gSharedState.deckIds[0] = 0;
        gSharedState.deckIds[1] = 0;
        gSharedState.duelists[0] = 0;
        gSharedState.duelists[1] = 0;
        gSharedState.firstPlayer = FIRST_PLAYER_WINNER;
        gSharedState_NameLanguages[me] = gSave.nameLanguage;
        strcpy(gSharedState_PlayerNames[me], gSave.name);
        Duel_SetDeck(me, &gSave.namedDeck);
        if (Dwc_GetLocalPlayerId() != 0) {
            Ov004_SendPlayerDataWifi(PACKET_PLAYER);
        }
    }
    if (Dwc_GetPlayerCount() < 2) {
        SetState(task, WIFI_ERROR);
        return;
    }
    if (gOv004_Scene.answer == ANSWER_NONE) {
        return;
    }
    Ov004_WaitThenGoTo(task, WIFI_LEAVE_FOR_DUEL_OR_DECK, 120);
}
