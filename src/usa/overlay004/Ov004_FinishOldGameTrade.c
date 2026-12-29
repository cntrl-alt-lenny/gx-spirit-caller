#include "../game/ov004_core.h"

/* Only a completed trade costs points and removes the card from both lists.
 * Both answers clear the selections. Refusing also goes back one step. */
void Ov004_FinishOldGameTrade(int isDone) {
    ConnectScene *scene = &gOv004_Scene;
    int player, i;

    if (isDone) {
        int card = scene->cards[PLAYER_OPPONENT][scene->selectedCard[PLAYER_OPPONENT]];

        gSave.points -= OLD_GAME_PRICE(card);
        Card_Give(card, 1);
        Card_SetOldGameTradeMark(card, 1);
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
        Save_Write();
        Ov004_ShowCard(0);
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_OLD_GAME_HELP), DIALOG_AT_ONCE);
        scene->cardCount[PLAYER_SELF]--;
        scene->cardCount[PLAYER_OPPONENT]--;
        for (player = 0; player < PLAYERS; player++) {
            for (i = scene->selectedCard[player]; i < CARD_COUNT(scene, player); i++) {
                int *place = TRADE_CARD(scene, player, i);

                place[0] = place[1];
                Ov004_LoadTradeCard(i + player * TRADE_CARDS, place[0]);
            }
        }
        scene->step = STEP_TRADE;
    } else {
        scene->step--;
    }
    scene->hasSelected[PLAYER_SELF] = 0;
    scene->hasSelected[PLAYER_OPPONENT] = 0;
    scene->hasAgreed[PLAYER_SELF] = 0;
    scene->hasAgreed[PLAYER_OPPONENT] = 0;
    scene->selectedCard[PLAYER_SELF] = 0;
    scene->selectedCard[PLAYER_OPPONENT] = 0;
}
